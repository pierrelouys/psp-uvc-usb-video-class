#include <stdint.h>
#include <string.h>
#include <pspkernel.h>
#include <pspdisplay.h>
#include <psppower.h>
#include "pspdmacplus.h"
#include "usb.h"
#include "usb_descriptors.h"
#include "log.h"
#include "me_csc.h"

PSP_MODULE_INFO("UVC", PSP_MODULE_KERNEL, 1, 1);
/* Restored from 20261207_224615: its main thread was created with the VFPU attribute. */
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_VFPU);
/*
 * This module runs inside whatever process loads it (the XMB or a game). The
 * newlib default is to claim almost all free user memory on the first malloc,
 * which is harmless in the XMB but starves a game. Bound both the heap and the
 * main thread stack to what this plugin actually needs.
 */
PSP_HEAP_SIZE_KB(0);
PSP_MAIN_THREAD_STACK_SIZE_KB(16);

#define USB_DRIVERNAME "UVC"
#define USB_PRODUCT_ID 0x1337

/* Priority of the thread that reads and sends video; a larger number is a lower priority, so the game
 * (and the audio thread, 0x1C) comes first. */
#define VIDEO_THREAD_PRIORITY 0x1D

/*
 * Replaces the SDK's libc init (weak symbol, meant to be overridden). The
 * default also sets up pthread, stdio descriptors, cwd and timezone before
 * main() in whatever process loads the plugin. The plugin uses none of that:
 * no stdio, no malloc, no locks (its log has its own formatter).
 */
void __libcglue_init(int argc, char *argv[])
{
	(void)argc;
	(void)argv;
}

void __libcglue_deinit(void)
{
}

/* Sony's USB bus driver reports this when the requested state already holds
 * (pspusb.h: PSP_USB_ERROR_ALREADY_DONE). */
#define UVC_USB_ERROR_ALREADY_DONE	0x80243001

#define FRAME_SEND_TIMEOUT_US		1000000
#define FRAME_CANCEL_TIMEOUT_US		200000
#define MODULE_STOP_TIMEOUT_US		1000000
#define REBOOT_STOP_TIMEOUT_US		500000
#define STATS_PERIOD_US			5000000

#define MAX_UVC_VIDEO_FRAME_SIZE	VIDEO_FRAME_SIZE(480, 272)

#define UVC_PAYLOAD_HEADER_SIZE		12
#define UVC_PAYLOAD_SIZE(frame_size)	(UVC_PAYLOAD_HEADER_SIZE + (frame_size))
#define MAX_UVC_PAYLOAD_TRANSFER_SIZE	UVC_PAYLOAD_SIZE(MAX_UVC_VIDEO_FRAME_SIZE)

#define EVENT_STOP_STREAM	(1u << 0)
#define EVENT_FRAME_SENT	(1u << 1)

static const struct uvc_streaming_control uvc_probe_control_setting_default = {
	.bmHint				= 0,
	.bFormatIndex			= FORMAT_INDEX_YUY2,
	.bFrameIndex			= 1,
	.dwFrameInterval		= FPS_TO_INTERVAL(60),
	.wKeyFrameRate			= 0,
	.wPFrameRate			= 0,
	.wCompQuality			= 0,
	.wCompWindowSize		= 0,
	.wDelay				= 0,
	.dwMaxVideoFrameSize		= MAX_UVC_VIDEO_FRAME_SIZE,
	.dwMaxPayloadTransferSize	= MAX_UVC_PAYLOAD_TRANSFER_SIZE,
	.dwClockFrequency		= 0,
	.bmFramingInfo			= 0,
	.bPreferedVersion		= 1,
	.bMinVersion			= 0,
	.bMaxVersion			= 0,
};

static struct uvc_streaming_control uvc_probe_control_setting;

static struct {
	unsigned char buffer[64];
	struct DeviceRequest ep0_req;
} __attribute__((aligned(64))) pending_recv;

static volatile int run = 1;
static volatile int stream;
static volatile SceUID main_thid = -1;
static SceUID uvc_frame_req_evflag = -1;
/*
 * The frame is sent as ONE UVC payload: a 12-byte header, then 480x272 YUY2 pixels, handed to the bus driver as
 * UVC_FRAME_CHUNKS requests. There is no frame store: the chunks are built one at a time in a ring of UVC_RING_N
 * chunk buffers (ring_mem), each of which is queued as soon as it is converted and is reused once the bus driver
 * has given its request back. The pixel stream starts 12 bytes into the payload, so request r is the 15 KB chunk
 * r of the stream: its buffer holds output lines 240 r .. 240 (r + 1) - 1 (the last one also the 3 words behind them).
 * YUY2 is top-down: the rows are sent in framebuffer order (the RGB32 stream was sent flipped). RGBA8888,
 * RGBA5551 and RGB565 are captured (the ME's VME converts them to YUY2: convert8888 / convert5551 / convert565);
 * 4444 is converted by the ME too (its own kernel, tools/yuy2_4444.vmeg.c).
 */
#define UVC_FRAME_W		480
#define UVC_FRAME_H		272
#define UVC_CHUNK_ROWS		8
#define UVC_FRAME_CHUNKS	(UVC_FRAME_H / UVC_CHUNK_ROWS)
#define UVC_CHUNK_DATA_SIZE	(UVC_CHUNK_ROWS * UVC_FRAME_W * UVC_VIDEO_BPP)
#define UVC_CHUNK_SIZE		(UVC_PAYLOAD_HEADER_SIZE + UVC_CHUNK_DATA_SIZE)
#define UVC_FRAME_STRIDE	UVC_CHUNK_DATA_SIZE
#define UVC_RING_N		8				/* chunk buffers = requests in flight */
#define UVC_BUF_SIZE		(UVC_FRAME_STRIDE + 64)	/* a chunk and the line behind it (spill / tail) */
#define UVC_RING_SIZE		(UVC_RING_N * UVC_BUF_SIZE)

_Static_assert(UVC_FRAME_H % UVC_CHUNK_ROWS == 0, "chunks must cover the frame exactly");

/*
 * Layout restored from 20261207_224615: the audio ring is carved out of one block that has the size of the
 * old "tx buffers + ring" block, with the ring behind the two (now unused) tx buffer strides. The frame
 * chunk ring is allocated right after it.
 */
#define TX_BUF_COUNT	0
#define TX_BUF_ALIGN	64
#define TX_BUF_STRIDE	(((UVC_CHUNK_SIZE) + TX_BUF_ALIGN - 1) & ~(TX_BUF_ALIGN - 1))
#define TX_BLOCK_SIZE	(TX_BUF_COUNT * TX_BUF_STRIDE + AUDIO_RING_BYTES + TX_BUF_ALIGN)

static SceUID audio_ring_blk = -1;
static void *audio_ring_mem;	/* AUDIO_RING_BYTES behind the old tx buffer area, or NULL */

/* User-partition figures only: documented user API, no kernel internals. */
/* SysMemForKernel (stubs/SysMemForKernel.S): partition 1 is the kernel partition */
extern unsigned int sceKernelPartitionTotalFreeMemSize(int pid);
extern unsigned int sceKernelPartitionMaxFreeMemSize(int pid);

static void log_user_memory(void)
{
	LOG("kernel partition (1): free %u, largest block %u\n",
	    sceKernelPartitionTotalFreeMemSize(1), sceKernelPartitionMaxFreeMemSize(1));
	LOG("user partition: free %u, largest block %u\n",
	    (unsigned int)sceKernelTotalFreeMemSize(), (unsigned int)sceKernelMaxFreeMemSize());
}

/* User memory is the game's: take it from the top so the bottom, where fixed-address homebrew loads, stays free. */
static int audio_ring_alloc(void)
{
	SceUID blk = sceKernelAllocPartitionMemory(UVC_ALLOC_PARTITION, "uvc_tx", PSP_SMEM_High,
					   TX_BLOCK_SIZE, NULL);
	unsigned char *base;

	if (blk < 0) {
		LOG("audio ring alloc (%u bytes) failed: 0x%08X\n", (unsigned int)TX_BLOCK_SIZE, blk);
		return -1;
	}
	audio_ring_blk = blk;
	base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + TX_BUF_ALIGN - 1) &
				 ~(uintptr_t)(TX_BUF_ALIGN - 1));
	memset(base, 0, TX_BUF_COUNT * TX_BUF_STRIDE);
	audio_ring_mem = base + TX_BUF_COUNT * TX_BUF_STRIDE;
	memset(audio_ring_mem, 0, AUDIO_RING_BYTES);
	LOG("audio ring: %u bytes at %p (block %u bytes, old tx layout)\n", (unsigned int)AUDIO_RING_BYTES,
	    audio_ring_mem, (unsigned int)TX_BLOCK_SIZE);
	return 0;
}

static void audio_ring_free(void)
{
	if (audio_ring_blk >= 0)
		sceKernelFreePartitionMemory(audio_ring_blk);
	audio_ring_blk = -1;
	audio_ring_mem = NULL;
}

#if UVC_DEBUG
/* Host-side time buckets, microseconds summed over the frames of one stats period. */
static struct {
	unsigned int frame, vblank;
} hprof;
#define PF_T(v)		unsigned int v = sceKernelGetSystemTimeLow()
#define PF_ADD(f, v)	(hprof.f += sceKernelGetSystemTimeLow() - (v))
#else
#define PF_T(v)		(void)0
#define PF_ADD(f, v)	(void)0
#endif

static int usb_ep0_req_send(const void *data, unsigned int size)
{
	static struct UsbbdDeviceRequest req;

	req = (struct UsbbdDeviceRequest){
		.endpoint = &endpoints[0],
		.data = (void *)data,
		.size = size,
		.isControlRequest = 0,
		.onComplete = NULL,
		.transmitted = 0,
		.returnCode = 0,
		.next = NULL,
		.unused = NULL,
		.physicalAddress = NULL
	};

	int ret;

	sceKernelDcacheWritebackRange(data, size);

	ret = sceUsbbdReqSend(&req);
	if (ret < 0)
		LOG("EP0 send of %u bytes failed: 0x%08X\n", size, ret);
	return ret;
}

static void usb_ep0_req_recv_on_complete(struct UsbbdDeviceRequest *req);

static int usb_ep0_enqueue_recv_for_req(const struct DeviceRequest *ep0_req)
{
	static struct UsbbdDeviceRequest req;

	pending_recv.ep0_req = *ep0_req;

	req = (struct UsbbdDeviceRequest){
		.endpoint = &endpoints[0],
		.data = (void *)pending_recv.buffer,
		.size = pending_recv.ep0_req.wLength,
		.isControlRequest = 0,
		.onComplete = &usb_ep0_req_recv_on_complete,
		.transmitted = 0,
		.returnCode = 0,
		.next = NULL,
		.unused = NULL,
		.physicalAddress = NULL
	};

	int ret;

	sceKernelDcacheInvalidateRange(pending_recv.buffer, pending_recv.ep0_req.wLength);

	ret = sceUsbbdReqRecv(&req);
	if (ret < 0)
		LOG("EP0 recv of %u bytes failed: 0x%08X\n", pending_recv.ep0_req.wLength, ret);
	return ret;
}

static int uvc_frame_req_init(void)
{
	uvc_frame_req_evflag = sceKernelCreateEventFlag("uvc_frame_req_evflag", 0, 0, NULL);
	if (uvc_frame_req_evflag < 0) {
		return uvc_frame_req_evflag;
	}

	return 0;
}

static int uvc_frame_req_fini(void)
{
	SceUID id = uvc_frame_req_evflag;

	uvc_frame_req_evflag = -1;
	return sceKernelDeleteEventFlag(id);
}

static void uvc_handle_video_streaming_req_recv(const struct DeviceRequest *req)
{
	struct uvc_streaming_control *streaming_control =
		(struct uvc_streaming_control *)pending_recv.buffer;

	switch (req->wValue >> 8) {
	case UVC_VS_PROBE_CONTROL:
		switch (req->bRequest) {
		case UVC_SET_CUR:
			uvc_probe_control_setting.bFormatIndex = streaming_control->bFormatIndex;
			uvc_probe_control_setting.bFrameIndex = streaming_control->bFrameIndex;
			uvc_probe_control_setting.dwFrameInterval = streaming_control->dwFrameInterval;
			LOG("Probe SET_CUR, bFormatIndex: %d, bmFramingInfo: %x\n",
			    uvc_probe_control_setting.bFormatIndex,
			    uvc_probe_control_setting.bmFramingInfo);
			break;
		}
		break;
	case UVC_VS_COMMIT_CONTROL:
		switch (req->bRequest) {
		case UVC_SET_CUR:
			uvc_probe_control_setting.bFormatIndex = streaming_control->bFormatIndex;
			uvc_probe_control_setting.bFrameIndex = streaming_control->bFrameIndex;
			uvc_probe_control_setting.dwFrameInterval = streaming_control->dwFrameInterval;
			LOG("Commit SET_CUR, bFormatIndex: %d, bmFramingInfo: %x\n",
			    uvc_probe_control_setting.bFormatIndex,
			    uvc_probe_control_setting.bmFramingInfo);

			LOG("Start streaming!\n");
			me_csc_stream_restart();
			stream = 1;
			//sceKernelSetEventFlag(uvc_event_flag_id, 1);
			break;
		}
		break;
	}
}

void usb_ep0_req_recv_on_complete(struct UsbbdDeviceRequest *req)
{
	switch (pending_recv.ep0_req.wIndex & 0xFF) {
	case STREAM_INTERFACE:
		uvc_handle_video_streaming_req_recv(&pending_recv.ep0_req);
		break;
	}
}

static void uvc_handle_interface_ctrl_req(const struct DeviceRequest *req)
{
	LOG("  uvc_handle_interface_ctrl_req\n");
}

static void uvc_handle_input_terminal_req(const struct DeviceRequest *req)
{
	LOG("  uvc_handle_input_terminal_req %x, %x\n", req->wValue, req->bRequest);
}

static void uvc_handle_output_terminal_req(const struct DeviceRequest *req)
{
	LOG("  uvc_handle_output_terminal_req\n");
}

static void uvc_handle_video_streaming_req(const struct DeviceRequest *req)
{
	LOG("  uvc_handle_video_streaming_req %x, %x\n", req->wValue, req->bRequest);

	switch (req->wValue >> 8) {
	case UVC_VS_PROBE_CONTROL:
		switch (req->bRequest) {
		case UVC_GET_INFO:
			break;
		case UVC_GET_LEN:
			break;
		case UVC_GET_MIN:
		case UVC_GET_MAX:
		case UVC_GET_DEF:
			LOG("Probe GET_DEF, bFormatIndex: %d, bmFramingInfo: %x\n",
			    uvc_probe_control_setting_default.bFormatIndex,
			    uvc_probe_control_setting_default.bmFramingInfo);
			usb_ep0_req_send(&uvc_probe_control_setting_default,
					 sizeof(uvc_probe_control_setting_default));
			break;
		case UVC_GET_CUR:
			LOG("Probe GET_CUR, bFormatIndex: %d, bmFramingInfo: %x\n",
			    uvc_probe_control_setting.bFormatIndex,
			    uvc_probe_control_setting.bmFramingInfo);
			usb_ep0_req_send(&uvc_probe_control_setting,
					 sizeof(uvc_probe_control_setting));
			break;
		case UVC_SET_CUR:
			usb_ep0_enqueue_recv_for_req(req);
			break;
		}
		break;
	case UVC_VS_COMMIT_CONTROL:
		switch (req->bRequest) {
		case UVC_GET_INFO:
			break;
		case UVC_GET_LEN:
			break;
		case UVC_GET_CUR:
			usb_ep0_req_send(&uvc_probe_control_setting,
					 sizeof(uvc_probe_control_setting));
			break;
		case UVC_SET_CUR:
			usb_ep0_enqueue_recv_for_req(req);
			break;
		}
		break;
	}
}

/*
 * Audio over USB: a USB Audio Class 1.0 isochronous IN endpoint. The host selects alternate setting 1 of the
 * streaming interface when an application opens the device; until then nothing is queued and nothing is
 * captured.
 *
 * What the controller does (read from the firmware, confirmed by captures): an armed request is looked at once,
 * in the next microframe, and completes then whether or not it was sent. It is sent only if the frame number
 * the bus driver wrote into it equals the microframe in which the host's IN token arrives. So the SOF gate in
 * audio.c arms the request only in the microframe before the host's poll microframe, and exactly one request
 * is outstanding at any time (the bus driver never arms a request queued behind another one). A completion
 * happens in the host's poll microframe, a hardware-synchronised anchor: from that callback an alarm sends the
 * next request AUDIO_GATE_UF microframes later, a little early, and the gate holds it until the right
 * microframe. No free-running timer, no spin, about 2 SOF interrupts per millisecond. The host's poll
 * microframe is measured from the controller at the start of every stream. A watchdog restarts the chain
 * (and measures again) if completions stop.
 */
#define AUDIO_SLOTS		2
#define AUDIO_PKT_BUF		(AUDIO_PKT_MAX_FRAMES * AUDIO_FRAME_BYTES)
#define AUDIO_EV_WAKE		(1u << 0)
#define AUDIO_WAIT_US		250000
#define AUDIO_STOP_TIMEOUT_US	500000
#define AUDIO_RETRY_US		100000
#define AUDIO_THREAD_PRIORITY	0x1C
#define AUDIO_THREAD_STACK	(4 * 1024)
/* Microframes after the poll at which the next request is sent. Each microframe earlier costs one more SOF
 * interrupt per millisecond (6: 2 per ms, 5: 3 per ms); 7 leaves almost no slack before the gate's microframe. */
#define AUDIO_GATE_UF		6

_Static_assert(AUDIO_PKT_MAX_FRAMES * AUDIO_FRAME_BYTES <= AUDIO_EP_MAXPACKET,
	       "audio packets must fit the endpoint's wMaxPacketSize");

static SceUID audio_thid = -1;
static SceUID audio_evflag = -1;
static volatile int audio_run;
static volatile int audio_streaming;
static unsigned char audio_pkt[AUDIO_SLOTS][AUDIO_PKT_BUF] __attribute__((aligned(64)));
/* One request per cache-line-aligned slot: the bus driver updates a request in
 * place, so it must not share a cache line with its neighbour. */
struct audio_req_slot {
	struct UsbbdDeviceRequest r;
} __attribute__((aligned(64)));
static struct audio_req_slot audio_req[AUDIO_SLOTS];
static volatile int audio_slot_busy[AUDIO_SLOTS];
static volatile unsigned int audio_done_count;	/* completions seen, the watchdog reads it */
static volatile int audio_meas_phi = -1;	/* the host's poll microframe */
static volatile int audio_gate_run;
static volatile int audio_gate_errs;
static volatile int audio_gate_slot;
/* a restart after a stall keeps the host poll microframe measured before (every measurement within a
 * session gave the same answer, and a new one costs about 50 ms of silence) */
static int audio_phi_reuse;
static SceUID audio_gate_alarm_id = -1;

#if UVC_DEBUG
static struct {
	unsigned int packets;
	unsigned int errors;
} audio_usb_stats;
#define AUSTAT(f)	(audio_usb_stats.f++)
static unsigned int audio_last_done_us;
static unsigned int audio_dt_min = 0xFFFFFFFFu, audio_dt_max, audio_dt_sum, audio_dt_n;
#else
#define AUSTAT(f)	((void)0)
#endif

static void audio_set_alt(int alt)
{
	int on = (alt == AUDIO_ALT_STREAMING);

	if (on == audio_streaming)
		return;
	LOG("Audio streaming %s\n", on ? "on" : "off");
	audio_streaming = on;
	if (audio_evflag >= 0)
		sceKernelSetEventFlag(audio_evflag, AUDIO_EV_WAKE);
}

static void audio_pkt_on_complete(struct UsbbdDeviceRequest *req);

static int audio_submit(int i)
{
	unsigned char *buf = audio_pkt[i];
	/* a fresh millisecond of audio per request, sized by the clock */
	int bytes = audio_pull(buf) * AUDIO_FRAME_BYTES;

	sceKernelDcacheWritebackRange(buf, bytes);
	audio_req[i].r = (struct UsbbdDeviceRequest){
		.endpoint = &endpoints[AUDIO_ENDPOINT_INDEX],
		.data = buf,
		.size = bytes,
		.isControlRequest = 0,
		.onComplete = audio_pkt_on_complete,
		.transmitted = 0,
		.returnCode = 0,
		.next = NULL,
		.unused = NULL,
		.physicalAddress = NULL
	};
	return sceUsbbdReqSend(&audio_req[i].r);
}

static void audio_gate_send(void)
{
	int i = audio_gate_slot;

	if (!audio_gate_run || audio_slot_busy[0] || audio_slot_busy[1])
		return;
	audio_slot_busy[i] = 1;
	if (audio_submit(i) < 0)
		audio_slot_busy[i] = 0;
}

static SceUInt audio_gate_alarm(void *common)
{
	(void)common;
	audio_gate_send();
	return 0;
}

/* Called from the completion of the previous request, which is the host's poll microframe. */
static void audio_gate_schedule(void)
{
	int el = (usbbus_frame_phase() - audio_meas_phi) & 7;	/* microframes since the poll */
	int left = AUDIO_GATE_UF - el;

	if (left <= 0) {					/* the callback itself was late */
		audio_gate_send();
		return;
	}
	audio_gate_alarm_id = sceKernelSetAlarm((SceUInt)(left * 125 - 60 > 100 ? left * 125 - 60 : 100),
						audio_gate_alarm, NULL);
	if (audio_gate_alarm_id < 0)
		audio_gate_send();
}

/* Runs in the bus driver's interrupt, up to once per microframe: keep it minimal. */
static void audio_pkt_on_complete(struct UsbbdDeviceRequest *req)
{
	int idx = (int)(((const unsigned char *)req - (const unsigned char *)audio_req) /
			sizeof(struct audio_req_slot));
	int cancelled = req->returnCode == PSP_USB_RETCODE_CANCELTRANSMISSION ||
			req->returnCode == PSP_USB_RETCODE_CANCEL ||
			req->returnCode == PSP_USB_RETCODE_CANCEL_ALL;
#if UVC_DEBUG
	unsigned int now = sceKernelGetSystemTimeLow();

	if (req->returnCode == 0 && audio_last_done_us != 0) {
		unsigned int dt = now - audio_last_done_us;

		if (dt < audio_dt_min)
			audio_dt_min = dt;
		if (dt > audio_dt_max)
			audio_dt_max = dt;
		audio_dt_sum += dt;
		audio_dt_n++;
	}
	audio_last_done_us = now;
#endif

	if (idx < 0 || idx >= AUDIO_SLOTS)
		return;
	audio_slot_busy[idx] = 0;
	audio_done_count++;
	if (req->returnCode == 0)
		AUSTAT(packets);
	else if (!cancelled)
		AUSTAT(errors);
	if (audio_gate_run && !cancelled) {
		if (req->returnCode == 0)
			audio_gate_errs = 0;
		else
			audio_gate_errs++;
		if (audio_gate_errs < 32) {
			audio_gate_slot = (idx + 1) % AUDIO_SLOTS;
			audio_gate_schedule();
		}
	}
}

/* Take every request back and remove the gate. */
static void audio_gate_stop(void)
{
	int tries;

	audio_gate_run = 0;
	if (audio_gate_alarm_id >= 0) {
		sceKernelCancelAlarm(audio_gate_alarm_id);
		audio_gate_alarm_id = -1;
	}
	sceUsbbdReqCancelAll(&endpoints[AUDIO_ENDPOINT_INDEX]);
	for (tries = 0; tries < 100 && (audio_slot_busy[0] || audio_slot_busy[1]); tries++)
		sceKernelDelayThread(1000);
	if (audio_slot_busy[0] || audio_slot_busy[1])
		LOG("audio: a request never completed after cancel\n");
	audio_slot_busy[0] = audio_slot_busy[1] = 0;
	usbbus_sof_gate(-1);
}

/* Measure the host's poll microframe (no request may be queued), install the gate, send the first request.
 * 0 = running. */
static int audio_gate_start(void)
{
	int phi = -1, n;

	usbbus_target_patch(1, 0);	/* target = frame counter + 1, no interval mask */
	usbbus_ep_log(AUDIO_ENDPOINT_INDEX, "before measuring");
	/* the measurement is sometimes inconclusive (video traffic at stream start): retry until it is clear
	 * rather than using a guessed phase */
	if (audio_phi_reuse && audio_meas_phi >= 0)
		phi = audio_meas_phi;
	for (n = 0; n < 40 && phi < 0 && audio_run && audio_streaming; n++) {
		phi = usbbus_measure_phase(AUDIO_ENDPOINT_INDEX);
		if (phi < 0)
			sceKernelDelayThread(25000);
	}
	audio_meas_phi = phi;
	audio_slot_busy[0] = audio_slot_busy[1] = 0;
	audio_gate_errs = 0;
	if (!audio_run || !audio_streaming)
		return -1;
	if (phi < 0 || usbbus_sof_gate(phi) != 0) {
		usbbus_ep_log(AUDIO_ENDPOINT_INDEX, "measuring failed");
		LOG("audio: no SOF gate (host poll microframe %d)\n", phi);
		return -1;
	}
	LOG("audio: SOF gate (completion-anchored), host poll microframe %d\n", phi);
	audio_gate_run = 1;
	/* the first request; every completion schedules the next */
	audio_gate_slot = 0;
	audio_slot_busy[0] = 1;
	if (audio_submit(0) < 0) {
		audio_slot_busy[0] = 0;
		LOG("audio: first request failed to send\n");
	}
	return 0;
}

/*
 * Runs while the host has the streaming interface open. A watchdog checks every 10 ms that requests are still
 * completing; if they stop (a hung request, a failing send), everything is cancelled, the host's poll
 * microframe is measured again and the chain starts over.
 */
static void audio_stream_session(void)
{
	u32 bits = 0;
	unsigned int seen, idle = 0;
	unsigned int last_restart_us = 0;

	sceKernelPollEventFlag(audio_evflag, AUDIO_EV_WAKE, PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits);
	audio_capture_set_active(1);
	audio_phi_reuse = 0;
	audio_gate_start();
	seen = audio_done_count;

	while (audio_run && audio_streaming && audio_gate_run) {
		SceUInt timeout = 10000;
		int restart = 0;

		bits = 0;
		sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_WAKE, PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR,
				       &bits, &timeout);
		if (audio_done_count != seen) {
			seen = audio_done_count;
			idle = 0;
		} else if (++idle >= 2) {
			restart = 1;
		}
		if (restart && audio_run && audio_streaming) {
			unsigned int now_us = sceKernelGetSystemTimeLow();

			/* two restarts within a second: the phase may really have moved, measure again */
			audio_phi_reuse = (now_us - last_restart_us) >= 1000000u;
			last_restart_us = now_us;
			audio_gate_stop();
			audio_gate_start();
			seen = audio_done_count;
			idle = 0;
		}
	}

	/* get the requests back before their buffers are reused */
	audio_gate_stop();
	audio_capture_set_active(0);
}

static int audio_thread(SceSize args, void *argp)
{
	/* see the comment above usbbus_target_patch() in audio.c */
	usbbus_target_patch(1, 0);
	while (audio_run) {
		u32 bits = 0;
		SceUInt timeout = AUDIO_WAIT_US;

		if (audio_streaming) {
			audio_stream_session();
			/* the gate could not be started: try again shortly */
			if (audio_run && audio_streaming)
				sceKernelDelayThread(AUDIO_RETRY_US);
			continue;
		}
		sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_WAKE,
				       PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits, &timeout);
	}
	return 0;
}

static int audio_usb_start(void)
{
	int ret;

	audio_evflag = sceKernelCreateEventFlag("uvc_audio_evflag", 0, 0, NULL);
	if (audio_evflag < 0) {
		ret = audio_evflag;
		audio_evflag = -1;
		return ret;
	}
	audio_run = 1;
	audio_streaming = 0;
	audio_thid = sceKernelCreateThread("uvc_audio", audio_thread, AUDIO_THREAD_PRIORITY,
					   AUDIO_THREAD_STACK, 0, NULL);
	if (audio_thid < 0) {
		ret = audio_thid;
		audio_thid = -1;
		return ret;
	}
	ret = sceKernelStartThread(audio_thid, 0, NULL);
	if (ret < 0) {
		sceKernelDeleteThread(audio_thid);
		audio_thid = -1;
	}
	return ret;
}

static void audio_usb_stop(void)
{
	SceUID thid = audio_thid;
	SceUID evid = audio_evflag;

	audio_run = 0;
	audio_streaming = 0;
	if (evid >= 0)
		sceKernelSetEventFlag(evid, AUDIO_EV_WAKE);
	if (thid >= 0) {
		SceUInt timeout = AUDIO_STOP_TIMEOUT_US;

		if (sceKernelWaitThreadEnd(thid, &timeout) < 0) {
			LOG("audio thread did not finish; terminating it\n");
			sceKernelTerminateThread(thid);
		}
		sceKernelDeleteThread(thid);
		audio_thid = -1;
	}
	audio_evflag = -1;
	if (evid >= 0)
		sceKernelDeleteEventFlag(evid);
}

static void uvc_handle_video_abort(void)
{
	LOG("uvc_handle_video_abort\n");

	if (stream) {
		stream = 0;

		sceUsbbdClearFIFO(&endpoints[1]);
		sceUsbbdReqCancelAll(&endpoints[1]);
	}
}

static void usb_handle_set_interface(const struct DeviceRequest *req)
{
	LOG("usb_handle_set_interface %x %x\n", req->wIndex, req->wValue);

	/* MAC OS sends Set Interface Alternate Setting 0 command after
	 * stopping to stream. This application needs to stop streaming. */
	if ((req->wIndex == STREAM_INTERFACE) && (req->wValue == 0))
		uvc_handle_video_abort();
	if ((req->wIndex & 0xFF) == AUDIO_STREAM_INTERFACE)
		audio_set_alt(req->wValue);
}

static void usb_handle_clear_feature(const struct DeviceRequest *req)
{
	LOG("usb_handle_clear_feature\n");

	/* Windows OS sends Clear Feature Request after it stops streaming,
	 * however MAC OS sends clear feature request right after it sends a
	 * Commit -> SET_CUR request. Hence, stop streaming only of streaming
	 * has started. */
	switch (req->wValue) {
	case USB_FEATURE_ENDPOINT_HALT:
		if ((req->wIndex & USB_ENDPOINT_ADDRESS_MASK) ==
		    endpoints[1].endpointNumber) {
			uvc_handle_video_abort();
		}
		break;
	}
}

static int usb_process_request(int recipient, int arg, struct DeviceRequest *req)
{
	LOG("usb_driver_process_request(recipient: %x, arg: %x)\n", recipient, arg);
	LOG("  request: %x type: %x wValue: %x wIndex: %x wLength: %x\n",
		req->bRequest, req->bmRequestType, req->wValue, req->wIndex, req->wLength);

	if (arg < 0)
		return -1;

	switch (req->bmRequestType) {
	case USB_CTRLTYPE_DIR_DEVICE2HOST |
	     USB_CTRLTYPE_TYPE_CLASS |
	     USB_CTRLTYPE_REC_INTERFACE: /* 0xA1 */
	case USB_CTRLTYPE_DIR_HOST2DEVICE |
	     USB_CTRLTYPE_TYPE_CLASS |
	     USB_CTRLTYPE_REC_INTERFACE: /* 0x21 */
		switch (req->wIndex & 0xFF) {
		case CONTROL_INTERFACE:
			switch (req->wIndex >> 8) {
			case INTERFACE_CTRL_ID:
				uvc_handle_interface_ctrl_req(req);
				break;
			case INPUT_TERMINAL_ID:
				uvc_handle_input_terminal_req(req);
				break;
			case OUTPUT_TERMINAL_ID:
				uvc_handle_output_terminal_req(req);
				break;
			}
			break;
		case STREAM_INTERFACE:
			uvc_handle_video_streaming_req(req);
			break;
		}
		break;
	case USB_CTRLTYPE_DIR_HOST2DEVICE |
	     USB_CTRLTYPE_TYPE_STANDARD |
	     USB_CTRLTYPE_REC_INTERFACE: /* 0x01 */
		switch (req->bRequest) {
		case USB_REQ_SET_INTERFACE:
			usb_handle_set_interface(req);
			break;
		}
		break;
	case USB_CTRLTYPE_DIR_HOST2DEVICE |
	     USB_CTRLTYPE_TYPE_STANDARD |
	     USB_CTRLTYPE_REC_ENDPOINT: /* 0x02 */
		switch (req->bRequest) {
		case USB_REQ_CLEAR_FEATURE:
			usb_handle_clear_feature(req);
			break;
		}
		break;
	case USB_CTRLTYPE_DIR_DEVICE2HOST |
	     USB_CTRLTYPE_TYPE_STANDARD |
	     USB_CTRLTYPE_REC_DEVICE: /* 0x80 */
		switch (req->wValue >> 8) {
		case 0x0A: /* USB_DT_DEBUG */
			break;
		}
		break;
	default:
		LOG("Unknown bmRequestType: 0x%02X\n", req->bmRequestType);
	}

	return 0;
}

static int usb_change_setting(int interfaceNumber, int alternateSetting)
{
	LOG("usb_change %d %d\n", interfaceNumber, alternateSetting);
	if (interfaceNumber == AUDIO_STREAM_INTERFACE) {
		audio_set_alt(alternateSetting);
	}
	return 0;
}

static volatile int usb_attached;	/* the host configured the device since the last activate */

static int usb_attach(int usb_version)
{
	usb_attached = 1;
	LOG("usb_attach %d\n", usb_version);
	return 0;
}

static void usb_detach(void)
{
	LOG("usb_detach\n");
	uvc_handle_video_abort();
	audio_set_alt(0);
}

static void usb_configure(int usb_version, int desc_count, struct InterfaceSettings *settings)
{
	LOG("usb_configure %d %d %p %d\n", usb_version, desc_count, settings, settings->numDescriptors);
}

static int usb_driver_start(int size, void *args)
{
	LOG("usb_driver_start\n");
	return 0;
}

static int usb_driver_stop(int size, void *args)
{
	LOG("usb_driver_stop\n");
	uvc_handle_video_abort();
	audio_set_alt(0);
	return 0;
}

static struct UsbDriver usb_driver = {
	.driverName			= USB_DRIVERNAME,
	.numEndpoints			= NUM_ENDPOINTS,
	.endpoints			= endpoints,
	.interface			= &interface,
	.descriptor_hi			= &devdesc_hi,
	.configuration_hi		= &config_hi,
	.descriptor			= &devdesc_full,
	.configuration			= &config_full,
	.stringDescriptors		= NULL,
	.processRequest			= &usb_process_request,
	.chageSetting			= &usb_change_setting,
	.attach				= &usb_attach,
	.detach				= &usb_detach,
	.configure			= &usb_configure,
	.start				= &usb_driver_start,
	.stop				= &usb_driver_stop,
	.link				= NULL
};

/* Errors reported by the frame path that are not SCE error codes. */
#define UVC_ERR_FRAME_SHORT		((int)0x80000002)
#define UVC_ERR_STOPPED			((int)0x80000004)

/* The scanout as the display controller reports it. fmt is an SCE_DMACPLUS_LCDC_FORMAT_* value. */
static int get_display_params_lcdc(void **addr, int *fmt, int *width, int *stride)
{
	int ret = sceDmacplusLcdcGetFormat(width, stride, fmt);

	if (ret < 0)
		return ret;
	*addr = (void *)((uintptr_t)sceDmacplusLcdcGetBaseAddr() & ~0x40000000);
	return 0;
}

static int fb_bpp(int fmt)
{
	switch (fmt) {
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA8888:
		return 4;
	case SCE_DMACPLUS_LCDC_FORMAT_RGB565:
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA5551:
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA4444:
		return 2;
	}
	return 0;
}

#if UVC_DEBUG
static const char *fb_fmt_name(int fmt)
{
	switch (fmt) {
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA8888:
		return "8888";
	case SCE_DMACPLUS_LCDC_FORMAT_RGB565:
		return "565";
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA5551:
		return "5551";
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA4444:
		return "4444";
	}
	return "unknown";
}
#endif

#define VRAM_BASE	0x04000000u
#define VRAM_END	0x04200000u

/* A scanout the frame path can read: a known format, wholly in VRAM, on a cache line, with rows that are a
 * whole number of 16-pixel groups. Anything else (the HOME menu is drawn from main RAM, a game may draw
 * into main RAM too) is not read at all: the last frame is sent again instead (hold_frame). */
/* The ME's source format for a display format (src/me_csc.c, one VME kernel each), or -1 */
static int me_fmt_of(int fmt)
{
	switch (fmt) {
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA8888:
		return ME_CSC_FMT_8888;
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA5551:
		return ME_CSC_FMT_5551;
	case SCE_DMACPLUS_LCDC_FORMAT_RGB565:
		return ME_CSC_FMT_565;
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA4444:
		return ME_CSC_FMT_4444;
	default:
		return -1;
	}
}

static int fb_capturable(const void *fb, int fmt, int stride)
{
	u32 phys = (u32)(uintptr_t)fb & 0x1fffffffu;
	int bpp = fb_bpp(fmt);

	/* YUY2 stream: 8888, 5551, 565 and 4444 are converted (by the ME's VME) */
	return me_fmt_of(fmt) >= 0 && bpp && phys >= VRAM_BASE && !(phys & 63u) && stride >= UVC_FRAME_W && stride <= 1024 &&
	       !(stride & 15) && phys + (u32)UVC_FRAME_H * (u32)stride * (u32)bpp <= VRAM_END;
}

/* Time per captured frame spent in the pixel loop, and what happened to the frames (reset on print). */
static unsigned int nd_swap_us;
static unsigned int nd_frames[4];	/* captured, by SCE_DMACPLUS_LCDC_FORMAT_* */
static unsigned int nd_held;		/* sent again instead of captured */
/* flips of the display address seen while a frame was being read (followed, not dropped), frames restarted
 * because of one before anything was sent, frames abandoned (mode change) */
static unsigned int nd_flips, nd_restarts, nd_torn;
/* The two assembly loops (0: 8888, 1: 5551), summed per stats period over the frames that were sent: pixel loop
 * time and COP0 Count ticks per phase (loads, conversion, quad stores). */
static unsigned int nd_asm_us[2], nd_cy[2][3];

struct stream_stats {
	unsigned int frames;
	unsigned int errors;
	unsigned int csc_us_total;
	unsigned int send_us_total;
};

/*
 * Deep transmit queue. Every chunk has its own request and up to UVC_RING_N of them are queued on the endpoint
 * at once, so the controller streams them back to back. Request i belongs to ring buffer i; a buffer is not
 * written again until its request has completed (ring_acquire).
 */
#define VQ_N		UVC_RING_N
static struct UsbbdDeviceRequest vq_req[VQ_N];
static volatile int vq_rc[VQ_N];
static volatile int vq_tx[VQ_N];
static volatile int vq_done[VQ_N];
static int vq_sub[VQ_N];	/* submitted and not yet seen complete */
static int ring_pos;	/* the ring buffer the next chunk of the stream is built in */

static void vq_on_complete(struct UsbbdDeviceRequest *r)
{
	int i = (int)(r - vq_req);

	if (i >= 0 && i < VQ_N) {
		vq_rc[i] = r->returnCode;
		vq_tx[i] = r->transmitted;
		vq_done[i] = 1;
	}
	sceKernelSetEventFlag(uvc_frame_req_evflag, EVENT_FRAME_SENT);
}

/* 0: chunk i was sent, 1: cancelled by an abort, < 0: error */
static int vq_wait(int i)
{
	while (!vq_done[i]) {
		u32 ev = 0;
		SceUInt to = FRAME_SEND_TIMEOUT_US;
		int ret = sceKernelWaitEventFlagCB(uvc_frame_req_evflag, EVENT_STOP_STREAM | EVENT_FRAME_SENT,
						   PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &ev, &to);

		if (vq_done[i])
			break;
		if (ret < 0 || (ev & EVENT_STOP_STREAM))
			return ret < 0 ? ret : UVC_ERR_STOPPED;
	}
	if (vq_rc[i] == -3)
		return 1;
	if (vq_rc[i] != 0)
		return vq_rc[i];
	if (vq_tx[i] != (int)vq_req[i].size)
		return UVC_ERR_FRAME_SHORT;
	return 0;
}

/* Cancels everything queued and waits until the bus driver has given every submitted request back. */
static void vq_abort(void)
{
	int i, any = 0;

	for (i = 0; i < VQ_N; i++)
		any |= vq_sub[i] && !vq_done[i];
	if (any)
		sceUsbbdReqCancelAll(&endpoints[1]);
	for (i = 0; i < VQ_N; i++) {
		while (vq_sub[i] && !vq_done[i]) {
			u32 ev = 0;
			SceUInt to = FRAME_CANCEL_TIMEOUT_US;
			int ret = sceKernelWaitEventFlag(uvc_frame_req_evflag, EVENT_FRAME_SENT,
							 PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &ev, &to);

			if (vq_done[i])
				break;
			if (ret < 0) {
				LOG("Cancelled frame request %d never completed: 0x%08X\n", i, ret);
				break;
			}
		}
	}
	/* a request that did not come back is still the bus driver's: rewriting or resubmitting it corrupts its queue */
	for (i = 0; i < VQ_N; i++)
		vq_sub[i] = vq_sub[i] && !vq_done[i];
	sceKernelClearEventFlag(uvc_frame_req_evflag, ~EVENT_FRAME_SENT);
}

/*
 * Makes ring buffer b writable: the request last sent from it must have left the wire. This is where the
 * stream sleeps (the USB window is full); the time is counted as send time. 0 ok, FRAME_DROPPED (aborted) or < 0.
 */
static int ring_acquire(int b, unsigned int *send_us)
{
	if (vq_sub[b]) {
		unsigned int tq = sceKernelGetSystemTimeLow();
		int ret = vq_wait(b);

		*send_us += sceKernelGetSystemTimeLow() - tq;
		vq_sub[b] = !vq_done[b];
		if (ret != 0) {
			vq_abort();
			return ret < 0 ? ret : 1;
		}
	}
	vq_done[b] = 0;
	return 0;
}

static unsigned char *ring_mem;
static SceUID ring_blk = -1;

static unsigned char *ring_buf(int b)
{
	return ring_mem + (size_t)b * UVC_BUF_SIZE;
}

static int ring_alloc(void)
{
	unsigned int size = UVC_RING_SIZE + 64;
	SceUID blk = sceKernelAllocPartitionMemory(UVC_ALLOC_PARTITION, "uvc_ring", PSP_SMEM_High, size, NULL);
	unsigned char *base;

	if (blk < 0) {
		LOG("chunk ring alloc (%u bytes) failed: 0x%08X\n", size, blk);
		return -1;
	}
	ring_blk = blk;
	base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + 63) & ~(uintptr_t)63);
	memset(base, 0, UVC_RING_SIZE);
	sceKernelDcacheWritebackInvalidateRange(base, UVC_RING_SIZE);
	ring_mem = base;
	ring_pos = 0;
	LOG("chunk ring: %d buffers x %u bytes at %p\n", UVC_RING_N, (unsigned int)UVC_BUF_SIZE, base);
	return 0;
}

static void ring_free(void)
{
	if (ring_blk >= 0)
		sceKernelFreePartitionMemory(ring_blk);
	ring_blk = -1;
	ring_mem = NULL;
}

/*
 * Forces the clocks (a game may lower them after the plugin loaded). Checked every vblank while a cable is in
 * and nothing is streaming, so that the host can enumerate the device even under a game that runs very slowly,
 * and every 256 frames while streaming.
 */
#define UVC_CPU_MHZ	333
#define UVC_BUS_MHZ	166
static int clock_cpu, clock_bus;
static void clock_apply(void)
{
	int cpu = scePowerGetCpuClockFrequencyInt(), bus = scePowerGetBusClockFrequencyInt();

	if (cpu < UVC_CPU_MHZ || bus < UVC_BUS_MHZ) {
		int r = scePowerSetClockFrequency(UVC_CPU_MHZ, UVC_CPU_MHZ, UVC_BUS_MHZ);

		LOG("clock: cpu %d bus %d MHz -> set %d/%d: 0x%08X, now cpu %d bus %d\n", cpu, bus, UVC_CPU_MHZ,
		    UVC_BUS_MHZ, (unsigned int)r, scePowerGetCpuClockFrequencyInt(), scePowerGetBusClockFrequencyInt());
		cpu = scePowerGetCpuClockFrequencyInt();
		bus = scePowerGetBusClockFrequencyInt();
	}
	clock_cpu = cpu;
	clock_bus = bus;
}

/*
 * The frame is read straight from VRAM by the CPU, no DMA and no staging buffer. Main RAM is the path the
 * game's GE and CPU are hammering (the first load of every line of a DMA'd slot cost 210-280 cycles against
 * 55-70 on an idle bus); VRAM is on a different path, so the CPU reads the framebuffer line by line (one VRAM
 * miss per 64 bytes) and writes the converted pixels straight into the USB slot. The destination is never
 * read. 8888 (the common case) and 5551 write through the VFPU write buffer (sv.q ..., wb) to the uncached alias of the
 * slot: no claim, no write-back, no dirty D-cache lines for the next VRAM miss to wait behind, and the header is
 * simply the first carry of the stream. The 565 and 4444 kernels still claim each output line with cache 0x18 (create
 * dirty exclusive, ~6 cycles, no fetch), fill it completely and write it back with 0x1B. Nothing touches the
 * DMACPlus channel, so a game that uses it can't break the stream.
 *
 * The pixel stream starts at byte 12, so source line g (16 pixels, always inside one source row) fills words
 * 3..15 of output line g and words 0..2 of line g + 1. Line 0 also holds the header; the last line (8160) holds
 * 3 pixels and 13 words of garbage behind the frame, which are never sent. Request r ends in output line
 * 240 (r + 1) - 1, so it is queued as soon as the chunk of rows that ends there is written (8888: and the write
 * buffer flushed); request 33 also needs line 8160. One kernel call converts one source row (30 lines), or for
 * 8888 one chunk of rows.
 *
 * Kernels: 8888 is converted by the Media Engine (src/me_csc.c, src/me_csc_me.S): the CPU only copies the raw
 * rows of a chunk out of VRAM into the ME's eDRAM, and the ME's VME swaps red and blue, forces alpha to
 * 0xFF and writes the pixels into the ring buffer in the same stream layout (no fallback to the CPU loop).
 * 5551 is src/swap_asm.S. 565 and 4444 are the C kernels below, the same per-line structure with the
 * channels widened
 * (field n bits to 8: v << (8 - n) | v >> (2n - 8), the replication every other capture tool uses, so full
 * white stays 0xFF); alpha is dropped and forced to 0xFF.
 */
static inline void cache_claim(void *p)
{
	__asm__ volatile("cache 0x18, 0(%0)" : : "r"(p) : "memory");
}

static inline void cache_wbinv(const void *p)
{
	__asm__ volatile("cache 0x1b, 0(%0)" : : "r"(p) : "memory");
}

/*
 * src/swap_asm.S: the 8888 and 5551 loops, hand written in assembly (not compiled). Converts nrows source rows (30 lines of
 * 16 pixels each, row to row by `step` bytes) and writes the output lines with sv.q ..., wb through the VFPU write
 * buffer to the uncached alias of the slot: no claim, no write-back, nothing in the D-cache. The 12-byte offset of
 * the pixel stream is carried from line to line in `carry` (see the file's header comment); the first carry of a
 * frame is the UVC header itself. uvc_wb_flush() waits until everything written that way has reached the bus; it
 * must come before a request is queued. In the debug build cy[0..2] receive the Count ticks of: the first 8 loads
 * of every line (the VRAM miss), swap + register moves + the other 8 loads, and the quad stores (write buffer
 * stalls). uvc_swap5551_vfpu takes the same job (16-bit source, 32 bytes per output line; cy[1] is the
 * conversion + register moves). Layout and offsets: keep in step with the struct comment in swap_asm.S.
 */
struct uvc_swap_job {
	const u32 *src;		/* first line of the first source row (VRAM, 64-byte aligned) */
	int step;		/* bytes from a source row to the next one */
	u32 *dst;		/* UNCACHED alias of output line 0 of the first row (64-byte aligned) */
	unsigned int nrows;
	u32 carry[3];		/* in/out */
	u32 cy[3];		/* out, debug build */
};
_Static_assert(__builtin_offsetof(struct uvc_swap_job, carry) == 16 && __builtin_offsetof(struct uvc_swap_job, cy) == 28,
	       "struct uvc_swap_job does not match swap_asm.S");
extern void uvc_swap_rows(struct uvc_swap_job *job);
extern void uvc_swap5551_vfpu(struct uvc_swap_job *job);
extern unsigned int uvc_wb_flush(void);

#define UNCACHED(p)	((u32 *)((uintptr_t)(p) | 0x40000000u))

/* 16-bit pixel p (already isolated in the low 16 bits) -> 0xFFRRGGBB. Checked against the plain formula
 * for all 65536 values of each format. */
#define PIX565(p) ({\
	u32 _p = (p), _u = ((_p & 0x1F) << 16) | (_p >> 11), _g = _p & 0x7E0;\
	0xFF000000u | (_u << 3) | ((_u >> 2) & 0x00070007u) | (_g << 5) | ((_g >> 1) & 0x300u); })
#define PIX4444(p) ({\
	u32 _p = (p), _r = (_p & 0xF) << 16, _g = _p & 0xF0, _b = _p & 0xF00;\
	0xFF000000u | _r | (_r << 4) | (_g << 8) | (_g << 4) | (_b >> 8) | (_b >> 4); })

/* nlines lines of 16 pixels: 8 source words in, 16 output words out at byte 12 of the destination line. */
#define SWAP16_KERNEL(NAME, PIX)\
static void NAME(const u32 *src, u32 *line0, unsigned int nlines)\
{\
	for (; nlines; nlines--, src += 8, line0 += 16) {\
		u32 s0 = src[0], s1 = src[1], s2 = src[2], s3 = src[3], s4 = src[4], s5 = src[5], s6 = src[6], s7 = src[7];\
\
		cache_claim(line0 + 16);\
		line0[3] = PIX(s0 & 0xFFFF);\
		line0[4] = PIX(s0 >> 16);\
		line0[5] = PIX(s1 & 0xFFFF);\
		line0[6] = PIX(s1 >> 16);\
		line0[7] = PIX(s2 & 0xFFFF);\
		line0[8] = PIX(s2 >> 16);\
		line0[9] = PIX(s3 & 0xFFFF);\
		line0[10] = PIX(s3 >> 16);\
		line0[11] = PIX(s4 & 0xFFFF);\
		line0[12] = PIX(s4 >> 16);\
		line0[13] = PIX(s5 & 0xFFFF);\
		line0[14] = PIX(s5 >> 16);\
		line0[15] = PIX(s6 & 0xFFFF);\
		line0[16] = PIX(s6 >> 16);\
		line0[17] = PIX(s7 & 0xFFFF);\
		line0[18] = PIX(s7 >> 16);\
		cache_wbinv(line0);\
	}\
}

SWAP16_KERNEL(swap_565, PIX565)
SWAP16_KERNEL(swap_4444, PIX4444)

/* One source row (UVC_FRAME_W / 16 lines) of 565 or 4444 into the slot (cached stores, claim + write-back). */
static inline void swap_row16(int fmt, const unsigned char *src, u32 *line0)
{
	const unsigned int nlines = UVC_FRAME_W / 16;

	switch (fmt) {
	case SCE_DMACPLUS_LCDC_FORMAT_RGB565:
		swap_565((const u32 *)src, line0, nlines);
		break;
	default:
		swap_4444((const u32 *)src, line0, nlines);
		break;
	}
}

#define FRAME_SENT	0
#define FRAME_DROPPED	1

#if UVC_DEBUG
#define NOW_US()	sceKernelGetSystemTimeLow()
#else
#define NOW_US()	0u
#endif

/* Queues ring buffer b (its request is `size` bytes of it). The caller made the buffer final (flushed). */
static int nd_submit(int b, unsigned int size, int *nsub)
{
	struct UsbbdDeviceRequest *rq = &vq_req[b];
	int ret;

	if (!run) {
		vq_abort();
		return UVC_ERR_STOPPED;
	}
	*rq = (struct UsbbdDeviceRequest){
		.endpoint = &endpoints[1],
		.data = ring_buf(b),
		.size = size,
		.isControlRequest = 0,
		.onComplete = vq_on_complete,
		.transmitted = 0,
		.returnCode = 0,
		.next = NULL,
		.unused = NULL,
		.physicalAddress = NULL
	};
	vq_done[b] = 0;
	ret = sceUsbbdReqSend(rq);
	if (ret < 0) {
		vq_abort();
		return ret;
	}
	vq_sub[b] = 1;
	ring_pos = (b + 1) % UVC_RING_N;
	(*nsub)++;
	return 0;
}

/*
 * Reads the frame at fbaddr (see fb_capturable) and queues it. Returns FRAME_SENT, FRAME_DROPPED (nothing was
 * sent: the stream was aborted, or the display mode changed under the read) or an error.
 *
 * The frame is converted one chunk (UVC_CHUNK_ROWS rows = one request) at a time, each into the next ring buffer,
 * and the request is queued as soon as the chunk is written. The display address is checked once per chunk,
 * after it was read and before its request can be queued. If the buffer's previous request is still on the
 * wire the stream waits for it first (ring_acquire). 8888 is copied into the ME's staging buffer, checked, and
 * then converted by the ME into the ring buffer (me_csc_load / me_csc_convert). 5551 goes through the VFPU write buffer (uncached ring,
 * header carried in as the first carry, uvc_wb_flush() before a request is queued); 565 and 4444 keep the
 * cached claim / write-back kernels. Their chunk's last line spills 3 words into the line behind the chunk;
 * they are the next chunk's carry, exactly as in the 8888 path.
 */
static int capture_frame(int fid, const void *fbaddr, int fmt, int stride, unsigned int *csc_us,
			      unsigned int *send_us)
{
	const u32 hdr0 = UVC_PAYLOAD_HEADER_SIZE |
			 ((UVC_STREAM_EOH | UVC_STREAM_EOF | (fid ? UVC_STREAM_FID : 0)) << 8);
	/* these follow the display if its format changes under the read (see "Follow the display") */
	int bpp = fb_bpp(fmt);
	int is5551 = fmt == SCE_DMACPLUS_LCDC_FORMAT_RGBA5551;
	/* 8888: the SC copies the rows into the ME's staging buffer, the ME converts them (src/me_csc.c) */
	int me_fmt = me_fmt_of(fmt);		/* ME_CSC_FMT_*, or -1: not converted by the ME */
	int use_me = me_fmt >= 0;
	/* 5551 is converted by the ME's VME too (convert5551); the RGB32 VFPU loop is unused */
	int use_asm = 0;
	const unsigned int per_row = UVC_FRAME_W / 16;
	const unsigned int chunk_lines = UVC_CHUNK_ROWS * per_row;
	int row_bytes = stride * bpp;
	u32 phys = (u32)(uintptr_t)fbaddr & 0x1fffffffu;
	const unsigned char *src = (const unsigned char *)(phys | 0x80000000u);
	unsigned int t0 = NOW_US(), tsend0 = *send_us;
	int nsub = 0, ret, restarts = 0, chunk;
	u32 carry0[3] = { hdr0, 0, 0 };	/* the carry at the start of the chunk being read */
	u32 carry1[3] = { 0, 0, 0 };	/* the carry after it, committed once the chunk is trusted */
	static unsigned int clk_n;
#if UVC_DEBUG
	unsigned int cy[3] = { 0, 0, 0 };
#endif

	if (!(clk_n++ & 255))
		clock_apply();

	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		const unsigned int row0 = (unsigned int)chunk * UVC_CHUNK_ROWS;
		const int b = ring_pos;
		u32 *cb = (u32 *)ring_buf(b);

		/* the only place the stream sleeps: the buffer's last request must have left the wire */
		ret = ring_acquire(b, send_us);
		if (ret != 0)
			return ret < 0 ? ret : FRAME_DROPPED;

		if (use_me) {
			/* SC: the raw rows into the staging buffer. The ME converts them below, once the
			 * display check has accepted this snapshot. */
			/* YUY2 is top-down: rows in framebuffer order */
			ret = me_csc_load(src + (size_t)row0 * (unsigned int)row_bytes, row_bytes, UVC_CHUNK_ROWS,
					  me_fmt);
			if (ret < 0)
				return ret;
		} else if (use_asm) {
			struct uvc_swap_job job = {
				.src = (const u32 *)(src + (size_t)(UVC_FRAME_H - 1 - row0) * (unsigned int)row_bytes),
				.step = -row_bytes,
				.dst = UNCACHED(cb),
				.nrows = UVC_CHUNK_ROWS,
				.carry = { carry0[0], carry0[1], carry0[2] },
			};

			uvc_swap5551_vfpu(&job);
			carry1[0] = job.carry[0];
			carry1[1] = job.carry[1];
			carry1[2] = job.carry[2];
#if UVC_DEBUG
			cy[0] += job.cy[0];	/* loads (the VRAM miss) */
			cy[1] += job.cy[1];	/* conversion, register moves */
			cy[2] += job.cy[2];	/* the quad stores: write buffer stalls */
#endif
		} else {
			u32 *spill = cb + chunk_lines * 16;	/* the line behind the chunk */
			unsigned int row;

			cache_claim(cb);
			cb[0] = carry0[0];
			cb[1] = carry0[1];
			cb[2] = carry0[2];
			for (row = 0; row < UVC_CHUNK_ROWS; row++)
				swap_row16(fmt, src + (size_t)(UVC_FRAME_H - 1 - (row0 + row)) * (unsigned int)row_bytes,
					   cb + (size_t)row * per_row * 16);
			carry1[0] = spill[0];
			carry1[1] = spill[1];
			carry1[2] = spill[2];
			cache_wbinv(spill);
		}
		/*
		 * Follow the display. The chunk just read is only trusted if the display address is still the one
		 * it was read from: the game redraws the buffer it has just flipped away from, so rows read after a
		 * flip may be half redrawn (the bars and mixed bands of the captures). On a flip the new front
		 * buffer is a complete frame and stays one for at least a frame period, so: before anything was
		 * queued, start the frame over from it; afterwards, re-read this chunk from it (a seam between two
		 * consecutive frames, like any unsynchronised capture, but never garbage). The check comes before
		 * the chunk's request can be queued.
		 */
		{
			u32 now = (u32)(uintptr_t)sceDmacplusLcdcGetBaseAddr() & 0x1fffffffu;

			if (now != phys) {
				int fw = 0, fs = 0, ff = -1;

				/*
				 * Only a scanout that cannot be read ends the frame. A new format or stride is followed
				 * like a flip: cancelling the requests already queued does not work on this endpoint (the
				 * log of a 5551 -> 8888 switch: none of them ever completes and every frame after that
				 * times out, even after the host reopened the stream).
				 */
				if (sceDmacplusLcdcGetFormat(&fw, &fs, &ff) < 0 ||
				    !fb_capturable((const void *)(uintptr_t)now, ff, fs))
					goto torn;
				if (ff != fmt || fs != stride) {
					fmt = ff;
					stride = fs;
					bpp = fb_bpp(fmt);
					is5551 = fmt == SCE_DMACPLUS_LCDC_FORMAT_RGBA5551;
					me_fmt = me_fmt_of(fmt);
					use_me = me_fmt >= 0;
					use_asm = 0;
					row_bytes = stride * bpp;
				}
				phys = now;
				src = (const unsigned char *)(now | 0x80000000u);
				nd_flips++;
				if (nsub == 0 && restarts < 2) {
					restarts++;
					nd_restarts++;
					carry0[0] = hdr0;
					carry0[1] = carry0[2] = 0;
					chunk = -1;	/* the loop's chunk++ lands on chunk 0 */
				} else {
					chunk--;	/* re-read this chunk; carry0 is still its start carry */
				}
				if (use_asm)
					uvc_wb_flush();
				continue;
			}
		}
		if (use_me && chunk + 1 < UVC_FRAME_CHUNKS)
			/* the next chunk's rows are copied into the other eDRAM half while the ME converts this one */
			me_csc_preload(src + (size_t)(row0 + UVC_CHUNK_ROWS) * (unsigned int)row_bytes, row_bytes,
				       UVC_CHUNK_ROWS, me_fmt);
		if (use_me) {
			/* ME: converts the snapshot to YUY2 into this chunk's buffer (carry in at bytes 0..11, pixels
			 * from byte 12, its last 6 pixels behind the chunk = carry out, and for the last chunk the tail) */
			ret = me_csc_convert(cb, UVC_CHUNK_ROWS * UVC_FRAME_W, carry0, carry1);
			if (ret < 0)
				return ret;
		}
		carry0[0] = carry1[0];
		carry0[1] = carry1[1];
		carry0[2] = carry1[2];
		if (chunk == UVC_FRAME_CHUNKS - 1 && use_asm) {
			/* the last pixels' carry: words 0..2 of the line behind the frame (the C kernels spilled it) */
			volatile u32 *tail = UNCACHED(cb) + (size_t)chunk_lines * 16;

			tail[0] = carry0[0];
			tail[1] = carry0[1];
			tail[2] = carry0[2];
		}
		if (use_asm)
			uvc_wb_flush();
		ret = nd_submit(b, chunk == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE, &nsub);
		if (ret != 0)
			return ret;
	}
	nd_swap_us += NOW_US() - t0 - (*send_us - tsend0);
#if UVC_DEBUG
	if (use_asm) {
		nd_asm_us[is5551] += NOW_US() - t0 - (*send_us - tsend0);
		nd_cy[is5551][0] += cy[0];
		nd_cy[is5551][1] += cy[1];
		nd_cy[is5551][2] += cy[2];
	}
#endif
	*csc_us += NOW_US() - t0 - (*send_us - tsend0);
	nd_frames[fmt]++;
	return FRAME_SENT;
torn:
	/* the display mode changed under the read: the frame is not sent */
	if (use_asm)
		uvc_wb_flush();
	vq_abort();
	nd_torn++;
	return FRAME_DROPPED;
}

/*
 * Nothing to capture (HOME menu: impose shows it from its own 5551 buffer in main RAM, display layer 0; a game
 * drawing into main RAM; a mode this path cannot read). That buffer is not read at all. There is no stored frame
 * to repeat, so a black frame is sent at a low rate instead, so the host's stream stays alive until the display
 * is capturable again. It is built in the ring buffers like any other frame.
 */
#define HOLD_DELAY_US	100000

static int hold_frame(int fid, unsigned int *send_us)
{
	const u32 hdr0 = UVC_PAYLOAD_HEADER_SIZE |
			 ((UVC_STREAM_EOH | UVC_STREAM_EOF | (fid ? UVC_STREAM_FID : 0)) << 8);
	int c, nsub = 0, ret;

	sceKernelDelayThread(HOLD_DELAY_US);
	if (!run)
		return UVC_ERR_STOPPED;
	for (c = 0; c < UVC_FRAME_CHUNKS; c++) {
		const int b = ring_pos;
		const unsigned int size = c == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE;
		u32 *p = (u32 *)ring_buf(b);
		unsigned int i;

		ret = ring_acquire(b, send_us);
		if (ret != 0)
			return ret < 0 ? ret : 0;
		for (i = 0; i < size / 4; i++)
			p[i] = 0x80108010u;	/* YUY2 black: Y 16, U 128, Y 16, V 128 */
		if (c == 0) {
			p[0] = hdr0;
			p[1] = 0;
			p[2] = 0;
		}
		sceKernelDcacheWritebackInvalidateRange(p, UVC_BUF_SIZE);
		ret = nd_submit(b, size, &nsub);
		if (ret != 0)
			return ret == FRAME_DROPPED ? 0 : ret;
	}
	nd_held++;
	return 0;
}

/* One frame per call: captured when the display can be read, the last frame again when it can't. A frame is
 * only ever skipped for an abort or an error; the stream does not stop for any scanout. */
static int send_frame(struct stream_stats *stats)
{
	static int fid = 0;
	static int last_w = -1, last_stride = -1, last_fmt = -1, last_capture = -1;
	void *fbaddr = NULL;
	int fmt = -1, fbwidth = 0, fbstride = 0, capture, ret;
	unsigned int csc_us = 0, send_us = 0;
	PF_T(pf_frame);

	capture = get_display_params_lcdc(&fbaddr, &fmt, &fbwidth, &fbstride) >= 0 &&
		  fb_capturable(fbaddr, fmt, fbstride);

	/* The scanout address flips between the game's buffers every frame: only a change of geometry, format
	 * or of whether it can be read is worth a log line. */
	if (fbwidth != last_w || fbstride != last_stride || fmt != last_fmt || capture != last_capture) {
		LOG("Display mode: addr %p, w %d, stride %d, format %s: %s\n", fbaddr, fbwidth, fbstride,
		    fb_fmt_name(fmt), capture ? "capturing" : "not capturable, repeating the last frame");
		last_w = fbwidth;
		last_stride = fbstride;
		last_fmt = fmt;
		last_capture = capture;
	}

	if (capture && me_csc_codec_busy())
		ret = hold_frame(fid, &send_us);	/* the game's video codec runs: we stay off the ME / VME / DMACPlus */
	else if (capture)
		ret = capture_frame(fid, fbaddr, fmt, fbstride, &csc_us, &send_us);
	else
		ret = hold_frame(fid, &send_us);
	if (ret == FRAME_DROPPED)
		ret = 0;
	if (ret < 0)
		return ret;

#if UVC_DEBUG
	stats->frames++;
	PF_ADD(frame, pf_frame);
	stats->csc_us_total += csc_us;
	stats->send_us_total += send_us;
#else
	(void)stats;
#endif
	fid ^= 1;

	return 0;
}

/* Everything main() brought up, so a failure at any step unwinds exactly that. */
struct uvc_state {
	int driver_registered;
	int bus_started_by_us;
	int driver_started;
	int activated;
	int evflag_created;
	int audio_ring_allocated;
	int audio_hooked;
	int audio_started;
};

/* Shared with module_stop(), which must be able to unwind the USB driver
 * itself if the main thread cannot. */
static struct uvc_state uvc_st;

static void uvc_teardown(struct uvc_state *st)
{
	int ret;

	uvc_handle_video_abort();

	/* Hooks first: no game thread may enter our code once the ring is going.
	 * Then the audio thread, before the USB driver and the memory under it. */
	if (st->audio_hooked) {
		audio_capture_shutdown();
		LOG("audio capture shut down\n");
	}
	if (st->audio_started)
		audio_usb_stop();

	if (st->activated) {
		ret = sceUsbDeactivate();
		LOG("sceUsbDeactivate: 0x%08X\n", ret);
	}
	if (st->driver_started) {
		ret = sceUsbStop(USB_DRIVERNAME, 0, 0);
		LOG("sceUsbStop(" USB_DRIVERNAME "): 0x%08X\n", ret);
	}
	if (st->bus_started_by_us) {
		ret = sceUsbStop(PSP_USB_BUS_DRIVERNAME, 0, 0);
		LOG("sceUsbStop(" PSP_USB_BUS_DRIVERNAME "): 0x%08X\n", ret);
	}
	if (st->driver_registered) {
		ret = sceUsbbdUnregister(&usb_driver);
		LOG("sceUsbbdUnregister: 0x%08X\n", ret);
	}
	me_csc_shutdown();
	ring_free();
	if (st->audio_ring_allocated)
		audio_ring_free();
	if (st->evflag_created) {
		ret = uvc_frame_req_fini();
		LOG("event flag delete: 0x%08X\n", ret);
	}
	memset(st, 0, sizeof(*st));
}

/* Enumeration never completed: re-register the driver with a smaller descriptor set. */
#define UVC_ENUM_TIMEOUT_US	3000000

static void uvc_usb_degrade(struct uvc_state *st, int level)
{
	int ret;

	LOG("USB host never configured the device; retrying with %s\n",
	    level == 1 ? "no class-specific audio endpoint descriptor" : "video only (no audio)");
	log_flush();

	audio_set_alt(0);
	if (st->activated) {
		ret = sceUsbDeactivate();
		LOG("sceUsbDeactivate: 0x%08X\n", ret);
		st->activated = 0;
	}
	if (st->driver_started) {
		ret = sceUsbStop(USB_DRIVERNAME, 0, 0);
		LOG("sceUsbStop(" USB_DRIVERNAME "): 0x%08X\n", ret);
		st->driver_started = 0;
	}
	if (st->driver_registered) {
		ret = sceUsbbdUnregister(&usb_driver);
		LOG("sceUsbbdUnregister: 0x%08X\n", ret);
		st->driver_registered = 0;
	}

	uvc_descriptors_degrade(level);
	if (level >= 2) {
		usb_driver.numEndpoints = 2;
		if (st->audio_hooked) {
			audio_capture_shutdown();
			st->audio_hooked = 0;
		}
		if (st->audio_started) {
			audio_usb_stop();
			st->audio_started = 0;
		}
	}

	ret = sceUsbbdRegister(&usb_driver);
	LOG("sceUsbbdRegister: 0x%08X\n", ret);
	if (ret < 0)
		return;
	st->driver_registered = 1;
	ret = sceUsbStart(USB_DRIVERNAME, 0, 0);
	LOG("sceUsbStart(" USB_DRIVERNAME "): 0x%08X\n", ret);
	if (ret < 0)
		return;
	st->driver_started = 1;
	memcpy(&uvc_probe_control_setting, &uvc_probe_control_setting_default,
	       sizeof(uvc_probe_control_setting));
	stream = 0;
	usb_attached = 0;
	ret = sceUsbActivate(USB_PRODUCT_ID);
	LOG("sceUsbActivate(0x%04X): 0x%08X\n", USB_PRODUCT_ID, ret);
	if (ret >= 0)
		st->activated = 1;
}

static int uvc_run(struct uvc_state *st)
{
	struct stream_stats stats = {0};
#if UVC_DEBUG
	unsigned int stats_t0;
#endif
	int last_usb_state = -1;
	int degrade_level = 0;
	unsigned int enum_bad_since = 0;
	int enum_bad = 0;
	int last_frame_err = 0;
	unsigned int suppressed_frame_errs = 0;
	int ret;

	LOGNOW("uvc_run: entered\n");
	ret = uvc_frame_req_init();
	if (ret < 0) {
		LOG("Error creating frame event flag: 0x%08X\n", ret);
		return ret;
	}
	st->evflag_created = 1;
	LOGNOW("uvc_run: event flag created\n");

	log_user_memory();
	LOGNOW("uvc_run: memory logged, allocating the audio ring\n");
	ret = audio_ring_alloc();
	if (ret < 0)
		return ret;
	st->audio_ring_allocated = 1;
	LOGNOW("uvc_run: audio ring allocated\n");
	if (ring_alloc() < 0)
		return -1;

	log_flush();	/* everything so far on disk before the audio setup */
	ret = audio_usb_start();
	if (ret < 0)
		LOG("audio: could not start the audio thread: 0x%08X; no audio\n", ret);
	else
		st->audio_started = 1;
	/* Not fatal: without the hooks the stream carries silence. */
	ret = audio_capture_init(audio_ring_mem);
	if (ret < 0)
		LOG("audio: capture unavailable (%d); the audio stream will be silent\n", ret);
	st->audio_hooked = 1;

	ret = sceUsbbdRegister(&usb_driver);
	LOG("sceUsbbdRegister: 0x%08X\n", ret);
	if (ret < 0)
		return ret;
	st->driver_registered = 1;

	ret = sceUsbStart(PSP_USB_BUS_DRIVERNAME, 0, 0);
	LOG("sceUsbStart(" PSP_USB_BUS_DRIVERNAME "): 0x%08X\n", ret);
	if (ret == 0) {
		st->bus_started_by_us = 1;
	} else if ((unsigned int)ret != UVC_USB_ERROR_ALREADY_DONE) {
		return ret;
	} else {
		LOG("USB bus driver was already started by the system; leaving it running on exit\n");
	}

	ret = sceUsbStart(USB_DRIVERNAME, 0, 0);
	LOG("sceUsbStart(" USB_DRIVERNAME "): 0x%08X\n", ret);
	if (ret < 0)
		return ret;
	st->driver_started = 1;

	/* Current streaming settings start out as the defaults. */
	memcpy(&uvc_probe_control_setting, &uvc_probe_control_setting_default,
	       sizeof(uvc_probe_control_setting));
	stream = 0;

	LOG("endpoints: [1] number %d driver %d, [%d] number %d driver %d\n",
	    endpoints[1].endpointNumber, endpoints[1].driverEndpointNumber,
	    NUM_ENDPOINTS - 1, endpoints[NUM_ENDPOINTS - 1].endpointNumber,
	    endpoints[NUM_ENDPOINTS - 1].driverEndpointNumber);
	LOG("descriptors: wTotalLength hi %u full %u, %d interfaces, %d endpoints; "
	    "endpdesc %p interdesc %p settings %p\n", (unsigned int)confdesc_hi.wTotalLength,
	    (unsigned int)confdesc_full.wTotalLength, (int)confdesc_hi.bNumInterfaces,
	    (int)usb_driver.numEndpoints, (void *)endpdesc_hi, (void *)interdesc_hi,
	    (void *)settings_hi);
	usb_attached = 0;
	ret = sceUsbActivate(USB_PRODUCT_ID);
	LOG("sceUsbActivate(0x%04X): 0x%08X\n", USB_PRODUCT_ID, ret);
	if (ret < 0)
		return ret;
	st->activated = 1;

#if UVC_DEBUG
	stats_t0 = sceKernelGetSystemTimeLow();
#endif

	while (run) {
		int usb_state;
		PF_T(pf_v);

		sceDisplayWaitVblankStart();
		PF_ADD(vblank, pf_v);
		if (!run)
			break;
		usb_state = sceUsbGetState();
		if (usb_state != last_usb_state) {
			LOG("USB state 0x%03X -> 0x%03X\n", last_usb_state, usb_state);
			last_usb_state = usb_state;
		}

		/* before the host enumerates, not only once it streams: capture_frame() is never reached otherwise */
		if ((usb_state & PSP_USB_STATUS_CABLE_CONNECTED) && !stream)
			clock_apply();

		/*
		 * Cable in, state "unknown" and the host never configured us: it
		 * refused the descriptors. Try a smaller set instead of leaving the
		 * device dead (video must keep working whatever the audio does).
		 */
		if (degrade_level < 2 && !usb_attached &&
		    (usb_state & PSP_USB_STATUS_CABLE_CONNECTED) &&
		    (usb_state & PSP_USB_STATUS_CONNECTION_UNKNOWN)) {
			unsigned int now = sceKernelGetSystemTimeLow();

			if (!enum_bad) {
				enum_bad = 1;
				enum_bad_since = now;
			} else if ((unsigned int)(now - enum_bad_since) >= UVC_ENUM_TIMEOUT_US) {
				degrade_level++;
				uvc_usb_degrade(st, degrade_level);
				enum_bad = 0;
				last_usb_state = -1;
				continue;
			}
		} else {
			enum_bad = 0;
		}

		if ((usb_state & PSP_USB_STATUS_CONNECTION_ESTABLISHED) && stream
		    ) {
			ret = send_frame(&stats);
			if (ret < 0) {
#if UVC_DEBUG
				stats.errors++;
#endif
				/* Report each distinct error once, then count the repeats. */
				if (ret != last_frame_err) {
					LOG("Frame error 0x%08X (%u identical error(s) suppressed before)\n",
					    ret, suppressed_frame_errs);
					last_frame_err = ret;
					suppressed_frame_errs = 0;
				} else {
					suppressed_frame_errs++;
				}
			} else {
				last_frame_err = 0;
			}
		}

#if UVC_DEBUG
		if ((unsigned int)(sceKernelGetSystemTimeLow() - stats_t0) >= STATS_PERIOD_US) {
			if (stats.frames || stats.errors) {
				unsigned int n = stats.frames ? stats.frames : 1;
				LOG("Stream: %u frames, %u errors, avg CSC %uus, avg USB send %uus\n",
				    stats.frames, stats.errors, stats.csc_us_total / n,
				    stats.send_us_total / n);
				{
					unsigned int cap = nd_frames[0] + nd_frames[1] + nd_frames[2] + nd_frames[3];
					unsigned int wall = (unsigned int)(sceKernelGetSystemTimeLow() - stats_t0);
					unsigned int iv = wall / n;
					unsigned int fr = hprof.frame / n, vb = hprof.vblank / n;

					LOG("  video: cpu %d MHz bus %d MHz; pixel loop %uus per captured frame; captured %u (8888 %u, 565 %u, 5551 %u, 4444 %u), held %u; flips followed %u (restarted %u), dropped (mode change) %u\n",
					    clock_cpu, clock_bus, cap ? nd_swap_us / cap : 0, cap, nd_frames[0], nd_frames[1],
					    nd_frames[2], nd_frames[3], nd_held, nd_flips, nd_restarts, nd_torn);
					me_csc_log_stats();
					/* 8888 is converted by the ME (line above); only 5551 still has an SC loop */
					for (int k = 1; k < 2; k++) {
						/* nd_frames index: 0 is 8888, 2 is 5551 */
						unsigned int f = nd_frames[k * 2];

						if (f)
							LOG("  %s loop: %uus per frame; COP0 count per frame: loads %u, convert %u, sv.q,wb %u; count per us %u\n",
							    k ? "5551" : "8888", nd_asm_us[k] / f, nd_cy[k][0] / f,
							    nd_cy[k][1] / f, nd_cy[k][2] / f,
							    (nd_cy[k][0] + nd_cy[k][1] + nd_cy[k][2]) / (nd_asm_us[k] ? nd_asm_us[k] : 1));
					}
					nd_swap_us = nd_flips = nd_restarts = nd_torn = nd_held = 0;
					memset(nd_asm_us, 0, sizeof(nd_asm_us));
					memset(nd_cy, 0, sizeof(nd_cy));
					memset(nd_frames, 0, sizeof(nd_frames));
					LOG("Host/frame us: interval %u | send_frame %u | vblank wait %u | loop other %u\n", iv, fr, vb,
					    iv > fr + vb ? iv - fr - vb : 0);
				}
			}
			{
				struct audio_stats as;

				audio_get_stats(&as);
				LOG("Audio (cumulative): %u packets, %u errors\n", audio_usb_stats.packets, audio_usb_stats.errors);
				{
					unsigned int ga, gs;

					usbbus_sof_stats(&ga, &gs);
					LOG("  sof gate: %s, phi %d, %u armed, %u skipped (not the poll microframe), done %u\n",
					    audio_gate_run ? "on" : "off", audio_meas_phi, ga, gs, audio_done_count);
				}
				LOG("  capture: hooks 0x%03X, %u calls, %u frames in, %u late, %u overflow, "
				    "%u bad ptr, %u unknown len, resyncs chan %u read %u, channels 0x%03X\n",
				    as.hooks_mask, as.calls, as.frames_in, as.frames_late,
				    as.frames_overflow, as.bad_ptr, as.unknown_len, as.chan_resyncs,
				    as.pull_resyncs, as.channels_seen);
				if (audio_dt_n) {
					LOG("  iso completion interval us: min %u avg %u max %u over %u\n",
					    audio_dt_min, audio_dt_sum / audio_dt_n, audio_dt_max, audio_dt_n);
					audio_dt_min = 0xFFFFFFFFu;
					audio_dt_max = audio_dt_sum = audio_dt_n = 0;
				}
				LOG("  levels since last report (of 32767): game audio in %u, sent to USB %u\n",
				    as.peak_in, as.peak_out);
				LOG("  iso endpoint: number %d (driver %d), %d bytes transmitted\n",
				    endpoints[AUDIO_ENDPOINT_INDEX].endpointNumber,
				    endpoints[AUDIO_ENDPOINT_INDEX].driverEndpointNumber,
				    endpoints[AUDIO_ENDPOINT_INDEX].transmittedBytes);
			}
			memset(&stats, 0, sizeof(stats));
			memset(&hprof, 0, sizeof(hprof));
			stats_t0 = sceKernelGetSystemTimeLow();
		}
#endif /* UVC_DEBUG */
	}

	return 0;
}

int main(int argc, char *argv[])
{
	struct uvc_state *st = &uvc_st;
	int ret;

	main_thid = sceKernelGetThreadId();
	/* The game comes first: capture and conversion only use what it leaves over. */
	sceKernelChangeThreadPriority(0, VIDEO_THREAD_PRIORITY);

	/* Not fatal: without a log the plugin still streams, it just cannot report. */
	log_init(argc > 0 ? argv[0] : NULL);

	LOG("UVC. USB Video Class. argc %d, argv[0] = %s\n", argc, argc > 0 ? argv[0] : "(none)");
	LOGNOW("main: started\n");

	LOGNOW("main: calling uvc_run\n");
	ret = uvc_run(st);
	if (ret < 0)
		LOG("UVC aborted: 0x%08X\n", ret);
	else
		LOG("UVC stopping\n");

	uvc_teardown(st);
	LOG("UVC done\n");
	log_shutdown();

	/*
	 * Do not return: the C runtime would call exit(), which ends in
	 * sceKernelExitGame() and would close the running game.
	 */
	main_thid = -1;
	sceKernelExitDeleteThread(ret < 0 ? ret : 0);
	return 0;
}

/*
 * Shared by module_stop() and module_reboot_before(). Must never block the
 * system for long or fail: the main thread is usually parked in
 * sceDisplayWaitVblankStart(), which does not return while the display is
 * being shut down, so it is explicitly released instead of waited on, and
 * killed if it still does not finish in time.
 */
static void uvc_shutdown(const char *who, SceUInt wait_us)
{
	SceUInt timeout = wait_us;
	SceUID thid = main_thid;
	int ret;

	/* Flushed at once, while the Memory Stick is certainly still usable, so
	 * the log always shows that the hook ran even if a later step hangs. */
	LOG("%s entered\n", who);
	log_flush();

	run = 0;
	stream = 0;
	if (uvc_frame_req_evflag >= 0)
		sceKernelSetEventFlag(uvc_frame_req_evflag, EVENT_STOP_STREAM);

	if (thid >= 0 && sceKernelGetThreadId() != thid) {
		sceKernelReleaseWaitThread(thid);
		ret = sceKernelWaitThreadEnd(thid, &timeout);
		if (ret < 0 && main_thid >= 0) {
			LOG("%s: main thread did not finish (0x%08X); terminating it\n", who, ret);
			sceKernelTerminateThread(thid);
		}
	}

	/*
	 * The USB bus driver keeps pointers into this module (usb_driver,
	 * descriptors, endpoints) and DMAs from the TX buffers. If either goes
	 * away while the driver is still registered or active, the next USB event
	 * crashes the system. No-op when the main thread already unwound
	 * everything.
	 */
	uvc_teardown(&uvc_st);
	LOG("%s done\n", who);
	log_flush();
}

/*
 * Called by the system when the plugin is unloaded.
 */
int module_stop(SceSize args, void *argp)
{
	uvc_shutdown("module_stop", MODULE_STOP_TIMEOUT_US);
	return 0;
}

/*
 * Called by loadexec on every module right before the system reboots, which is
 * what happens when a game exits (HOME -> Exit Game). The kernel does not
 * unload kernel-mode plugins on that path, so module_stop() never runs there;
 * without this hook the streaming thread keeps sending USB requests and
 * reading the display while the USB bus driver, the display and memory are
 * torn down underneath it, and the system crashes.
 */
int module_reboot_before(void *arg1, int arg2, int arg3, int arg4)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;
	(void)arg4;
	uvc_shutdown("module_reboot_before", REBOOT_STOP_TIMEOUT_US);
	return 0;
}
