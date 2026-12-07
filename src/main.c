#include <stdint.h>
#include <string.h>
#include <pspkernel.h>
#include <pspdisplay.h>
#include <psppower.h>
#include "pspdmacplus.h"
#include "usb.h"
#include "usb_descriptors.h"
#include "format_conversion.h"
#include "log.h"

PSP_MODULE_INFO("UVC", PSP_MODULE_KERNEL, 1, 1);
#if UVC_NOME
/* the VFPU converter runs in this thread */
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_VFPU);
#else
PSP_MAIN_THREAD_ATTR(0);
#endif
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

struct uvc_frame {
	unsigned char header[UVC_PAYLOAD_HEADER_SIZE];
	unsigned char data[];
} __attribute__((packed));

static const struct uvc_streaming_control uvc_probe_control_setting_default = {
	.bmHint				= 0,
	.bFormatIndex			= FORMAT_INDEX_UNCOMPRESSED_YUY2,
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
static volatile int frame_req_return_code;
static volatile int frame_req_transmitted;
/*
 * A frame is sent as UVC_FRAME_CHUNKS payload transfers of UVC_CHUNK_ROWS rows
 * each, converted into one of two small buffers while the other is on the
 * wire. A whole-frame buffer is 261 KB: too big for the kernel partition in
 * game mode, and if it is placed in the game's own (user) memory it is freed
 * under the USB driver when the game exits.
 */
/*
 * UVC_VME=1 (default): RGB565 frames are converted to YUY2 by the Media Engine's VME instead
 * of the main CPU (src/vme.vmeg.c). If the ME ever fails to answer, the CPU converter takes
 * over for good. UVC_VME=0 builds without it. Untested on hardware.
 */
/*
 * UVC_NOME=1: separate target (uvc_nome.prx) for games that use the ME themselves (mp3 etc.).
 * No ME code is built or run: no vme.o, no ME reset, no Sc2Me. The frame is converted by the
 * main CPU straight into two whole-frame slot sets and sent as ONE UVC payload through the deep
 * transmit queue (vq_*), so conversion of frame N+1 overlaps the USB tail of frame N.
 */
#ifndef UVC_NOME
#define UVC_NOME		0
#endif
#if UVC_NOME
#undef UVC_VME
#define UVC_VME			0
#endif
#ifndef UVC_VME
#define UVC_VME			1
#endif
#if UVC_VME
#include "vme.h"
#define UVC_ERR_VME		((int)0x80000005)
#define VME_TIMEOUT_US		400000u
static unsigned char *vme_slots;
static SceUID vme_slots_blk = -1;
static int vme_ok;
#endif

/* NOME: send the picture upside down relative to the framebuffer (RGB32 hosts show it flipped otherwise) */
#ifndef UVC_FLIP_V
#define UVC_FLIP_V		1
#endif
#define UVC_FRAME_W		480
#define UVC_FRAME_H		272
/* NOME sends RGB32 (4 bytes/pixel): 8 rows keep a chunk at 15360 bytes, as before with 16 rows of YUY2 */
#if UVC_NOME
#define UVC_CHUNK_ROWS		8
#else
#define UVC_CHUNK_ROWS		16
#endif
#define UVC_FRAME_CHUNKS	(UVC_FRAME_H / UVC_CHUNK_ROWS)
#define UVC_CHUNK_DATA_SIZE	(UVC_CHUNK_ROWS * UVC_FRAME_W * UVC_VIDEO_BPP)
#define UVC_CHUNK_SIZE		(UVC_PAYLOAD_HEADER_SIZE + UVC_CHUNK_DATA_SIZE)
#define TX_BUF_COUNT		2
#define TX_BUF_ALIGN		64
#define TX_BUF_STRIDE		(((UVC_CHUNK_SIZE) + TX_BUF_ALIGN - 1) & ~(TX_BUF_ALIGN - 1))
#if UVC_AUDIO
#define TX_AUDIO_RING_SIZE	AUDIO_RING_BYTES
#else
#define TX_AUDIO_RING_SIZE	0
#endif
/*
 * VME path: the whole frame is ONE UVC payload. The slots are laid out back to back with a stride of
 * exactly one chunk's pixel data; the ME writes each chunk at slot + 12, so the data is contiguous and
 * the only header (12 bytes, with EOF) sits just before it. The frame is still handed to the bus driver
 * in 17 requests as the ME finishes each chunk, but every request but the last is a multiple of 512
 * bytes, so the host sees no short packet until the end of the frame: one payload per frame instead of
 * 17, which is what the host had to complete (and re-arm a read for) after every 16 rows.
 */
#define UVC_FRAME_STRIDE	UVC_CHUNK_DATA_SIZE
#define VME_SET_SIZE		(UVC_FRAME_CHUNKS * UVC_FRAME_STRIDE + 64)
#define TX_BLOCK_SIZE		(TX_BUF_COUNT * TX_BUF_STRIDE + TX_AUDIO_RING_SIZE + TX_BUF_ALIGN)

_Static_assert(UVC_FRAME_H % UVC_CHUNK_ROWS == 0, "chunks must cover the frame exactly");

static SceUID tx_buf_blk = -1;
static unsigned char *tx_buf[TX_BUF_COUNT];
static void *audio_ring_mem;	/* AUDIO_RING_BYTES behind the tx buffers, or NULL */

/* User-partition figures only: documented user API, no kernel internals. */
static void log_user_memory(void)
{
	LOG("user partition: free %u, largest block %u\n",
	    (unsigned int)sceKernelTotalFreeMemSize(), (unsigned int)sceKernelMaxFreeMemSize());
}

static int tx_buf_alloc(void)
{
	static const int partitions[] = { PSP_MEMORY_PARTITION_USER };
	static const char *const names[] = { "user (top)" };
	/* User memory is the game's: take it from the top so the bottom, where
	 * fixed-address homebrew loads, stays free. */
	static const int types[] = { PSP_SMEM_High };
	unsigned int i;

	for (i = 0; i < sizeof(partitions) / sizeof(partitions[0]); i++) {
		SceUID blk = sceKernelAllocPartitionMemory(partitions[i], "uvc_tx", types[i],
							   TX_BLOCK_SIZE, NULL);
		unsigned char *base;
		int n;

		if (blk < 0) {
			LOG("tx buffer alloc (%s partition, %u bytes) failed: 0x%08X\n",
			    names[i], (unsigned int)TX_BLOCK_SIZE, blk);
			continue;
		}
		tx_buf_blk = blk;
		base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) +
					  TX_BUF_ALIGN - 1) & ~(uintptr_t)(TX_BUF_ALIGN - 1));
		memset(base, 0, TX_BUF_COUNT * TX_BUF_STRIDE);
		for (n = 0; n < TX_BUF_COUNT; n++)
			tx_buf[n] = base + n * TX_BUF_STRIDE;
#if UVC_AUDIO
		audio_ring_mem = base + TX_BUF_COUNT * TX_BUF_STRIDE;
#endif
		LOG("tx buffers: %d x %u bytes at %p (%s partition)\n", TX_BUF_COUNT,
		    (unsigned int)UVC_CHUNK_SIZE, base, names[i]);
		return 0;
	}
	return -1;
}

static void tx_buf_free(void)
{
	int n;

	if (tx_buf_blk >= 0)
		sceKernelFreePartitionMemory(tx_buf_blk);
	tx_buf_blk = -1;
	audio_ring_mem = NULL;
	for (n = 0; n < TX_BUF_COUNT; n++)
		tx_buf[n] = NULL;
}

#if UVC_VME
/* UVC_FRAME_CHUNKS slots of TX_BUF_STRIDE bytes, filled by the ME and sent as they are. */
static int vme_slots_alloc(void)
{
	static const int partitions[] = { PSP_MEMORY_PARTITION_USER };
	static const int types[] = { PSP_SMEM_High };
	unsigned int i;
	unsigned int size = 2 * VME_SET_SIZE + 64;	/* two sets: ME converts frame N+1 while N is on the wire */

	for (i = 0; i < sizeof(partitions) / sizeof(partitions[0]); i++) {
		SceUID blk = sceKernelAllocPartitionMemory(partitions[i], "uvc_vme", types[i], size, NULL);
		unsigned char *base;

		if (blk < 0) {
			LOG("vme slots alloc (%u bytes) failed: 0x%08X\n", size, blk);
			continue;
		}
		vme_slots_blk = blk;
		base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + 63) & ~(uintptr_t)63);
		memset(base, 0, 2 * VME_SET_SIZE);
		sceKernelDcacheWritebackInvalidateRange(base, 2 * VME_SET_SIZE);
		vme_slots = base;
		LOG("vme slots: %d x %u bytes (one payload per frame) at %p\n", UVC_FRAME_CHUNKS, (unsigned int)UVC_FRAME_STRIDE, base);
		return 0;
	}
	return -1;
}

static void vme_slots_free(void)
{
	if (vme_slots_blk >= 0)
		sceKernelFreePartitionMemory(vme_slots_blk);
	vme_slots_blk = -1;
	vme_slots = NULL;
}

#endif /* UVC_VME */

#if UVC_DEBUG
/* Host-side time buckets, microseconds summed over the frames of one stats period. */
static struct {
	unsigned int frame, display, copy, hdr, wait_tiles, wait_sent, quiet, reqsend, tail_sent, finish, vblank;
} hprof;
#define PF_T(v)		unsigned int v = sceKernelGetSystemTimeLow()
#define PF_ADD(f, v)	(hprof.f += sceKernelGetSystemTimeLow() - (v))
#else
#define PF_T(v)		(void)0
#define PF_ADD(f, v)	(void)0
#endif

#if UVC_VME

/*
 * Frame transfer. The display buffer is copied into the Media Engine's eDRAM by the DMACPlus Sc2Me
 * channel (vme.vmeg.c): one linked transfer per row, no CPU copy, no RAM staging buffer, no copy
 * thread. The eDRAM holds two frames: the ME converts one while the channel fills the other, and USB
 * sends the frame before. The picture is up to one frame period older than a direct read.
 */
static struct {
	int kicked, fmt, stride;
} pfc;
static int pfc_idx;    /* eDRAM half holding the frame being converted now */

static int get_display_params_lcdc(void **addr, int *pixelformat, int *width, int *stride);

/* As soon as the ME has finished frame N, it is started on frame N+1 (already in eDRAM) into the second
 * slot set, while the last chunks of N are still on the wire. send_frame then finds N+1 already
 * converting (vpipe.pending). */
#ifndef UVC_PIPELINE
#define UVC_PIPELINE    1
#endif
static struct {
	int pending;    /* the ME was started on the next frame by the previous send_frame */
	int set;    /* slot set (0/1) holding / receiving the frame being sent next */
} vpipe;
static unsigned char *vme_set_base(int i)
{
	return vme_slots + (size_t)i * VME_SET_SIZE;
}

static int vme_frame_geom_ok(u32 phys, int fmt, int stride)
{
	if (!(fmt == PSP_DISPLAY_PIXEL_FORMAT_565 || fmt == PSP_DISPLAY_PIXEL_FORMAT_5551 ||
		  fmt == PSP_DISPLAY_PIXEL_FORMAT_8888))
		return 0;
	if (stride < UVC_FRAME_W)
		return 0;
	return (phys >= 0x04000000u && phys < 0x04200000u) || (phys >= 0x08000000u && phys < 0x0c000000u);
}

static void prefetch_start(void)
{
	pfc.kicked = 0;
	pfc_idx = 0;
}

static void prefetch_stop(void)
{
	if (pfc.kicked)
		uvc_vme_frame_wait(500000);
	pfc.kicked = 0;
}

/* Copy whatever is on screen now into the eDRAM half the ME is not reading. */
static void prefetch_kick(void)
{
	void *a = NULL;
	int f = 0, w = 0, st = 0;
	u32 phys;

	if (pfc.kicked || get_display_params_lcdc(&a, &f, &w, &st) < 0)
		return;
	phys = (u32)(uintptr_t)a & 0x1fffffffu;
	if (!vme_frame_geom_ok(phys, f, st))
		return;
	if (uvc_vme_frame_kick((const void *)(uintptr_t)phys, st, f, pfc_idx ^ 1) < 0)
		return;
	pfc.fmt = f;
	pfc.stride = st;
	pfc.kicked = 1;
}

/* 1: the frame for this fmt/stride is in the other eDRAM half, *ed is its eDRAM address. */
static int prefetch_take(int fmt, int stride, u32 *ed)
{
	if (!pfc.kicked)
		return 0;
	pfc.kicked = 0;
	if (uvc_vme_frame_wait(300000) < 0)
		return 0;
	if (pfc.fmt != fmt || pfc.stride != stride)
		return 0;
	pfc_idx ^= 1;
	*ed = uvc_vme_frame_addr(fmt, pfc_idx);
	return 1;
}

/* Non-blocking take for the pipeline: 1 if the next frame is already in eDRAM. */
static int prefetch_try_take(u32 *ed, int *fmt)
{
	if (!pfc.kicked || !uvc_vme_frame_done())
		return 0;
	pfc.kicked = 0;
	pfc_idx ^= 1;
	*fmt = pfc.fmt;
	*ed = uvc_vme_frame_addr(pfc.fmt, pfc_idx);
	return 1;
}

/* Synchronous copy of the frame on screen into the current half (first frame, or after a format change). */
static int vme_frame_copy_sync(const void *fb, int stride, int fmt, u32 *ed)
{
	if (uvc_vme_frame_kick((const void *)((uintptr_t)fb & 0x1fffffffu), stride, fmt, pfc_idx) < 0)
		return -1;
	if (uvc_vme_frame_wait(300000) < 0)
		return -1;
	*ed = uvc_vme_frame_addr(fmt, pfc_idx);
	return 0;
}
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
 * Audio over USB: a USB Audio Class 1.0 isochronous IN endpoint. The host
 * selects alternate setting 1 of the streaming interface when an application
 * opens the device; until then nothing is queued and nothing is captured. A
 * dedicated thread keeps AUDIO_PKT_SLOTS one-packet (1 ms) requests queued:
 * each completion refills and requeues its slot.
 */
#if UVC_AUDIO
#define AUDIO_PKT_SLOTS		16
#define AUDIO_PKT_BUF		(AUDIO_PKT_MAX_FRAMES * AUDIO_FRAME_BYTES)
#define AUDIO_EV_WAKE		(1u << AUDIO_PKT_SLOTS)
#define AUDIO_EV_ALL		((1u << (AUDIO_PKT_SLOTS + 1)) - 1)
#define AUDIO_EV_STUCK		(1u << (AUDIO_PKT_SLOTS + 2))	/* a request never completed: cancel and restart */
#define AUDIO_WAIT_US		250000
#define AUDIO_CANCEL_WAIT_US	300000
#define AUDIO_STOP_TIMEOUT_US	500000
#define AUDIO_RETRY_US		100000
#ifndef UVC_AUDIO_PRIORITY
#define UVC_AUDIO_PRIORITY	0x1C
#endif
#define AUDIO_THREAD_PRIORITY	UVC_AUDIO_PRIORITY
#define AUDIO_THREAD_STACK	(4 * 1024)

_Static_assert(AUDIO_PKT_MAX_FRAMES * AUDIO_FRAME_BYTES <= AUDIO_EP_MAXPACKET,
	       "audio packets must fit the endpoint's wMaxPacketSize");

static SceUID audio_thid = -1;
static SceUID audio_evflag = -1;
static volatile int audio_run;
static volatile int audio_streaming;
static unsigned char audio_pkt[AUDIO_PKT_SLOTS][AUDIO_PKT_BUF] __attribute__((aligned(64)));
/* One request per cache-line-aligned slot: the bus driver updates a request in
 * place, so it must not share a cache line with its neighbour. */
struct audio_req_slot {
	struct UsbbdDeviceRequest r;
} __attribute__((aligned(64)));
static struct audio_req_slot audio_req[AUDIO_PKT_SLOTS];
static volatile int audio_req_rc[AUDIO_PKT_SLOTS];
/*
 * UVC_AUDIO_CB=1 (default): the isochronous request is re-queued from its own
 * completion callback, alternating between two request slots. No thread wakes
 * per microframe, so the packet is armed with almost no jitter and the game
 * keeps the processor. The audio thread only starts and stops the chain and
 * watches it. UVC_AUDIO_CB=0 keeps the older thread-driven loop.
 */
#ifndef UVC_AUDIO_CB
#define UVC_AUDIO_CB		1
#endif
#if !UVC_AUDIO_CB
static unsigned int audio_pending;	/* slots with a request queued; audio thread only */
#endif
#if UVC_AUDIO_CB
#define AUDIO_CB_SLOTS		2
static volatile int audio_cb_run;		/* the callback may queue the next request */
static volatile int audio_cb_inflight;		/* a request is queued with the bus driver */
static volatile unsigned int audio_cb_count;	/* completions seen */
#endif
static int audio_submit(int i);

#if UVC_DEBUG
static struct {
	unsigned int packets;
	unsigned int errors;
	unsigned int submit_errors;
	unsigned int stalls;
} audio_usb_stats;
#define AUSTAT(f)	(audio_usb_stats.f++)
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

/*
 * How requests are fed to the isochronous endpoint. The PSP's USB stack is not
 * documented for isochronous use, so several ways are tried in turn: the first
 * one that keeps completing requests is kept. Each is tried for
 * AUDIO_STRAT_TRIAL_US; a strategy "works" if it completes AUDIO_STRAT_MIN_OK
 * requests in that time.
 */
struct audio_strategy {
	const char *name;
	int depth;		/* requests kept queued */
	int pkts;		/* 1 ms packets per request */
};
#define AUDIO_BIG_PKTS		4
#define AUDIO_BIG_SLOTS		4
#define AUDIO_STRAT_MIN_OK	20

static const struct audio_strategy audio_strategies[] = {
	/* Measured on the PSP: only a request queued after the previous one completed
	 * keeps completing. Queueing several ahead stalls after the first. */
	{ "1 deep, one packet per request", 1, 1 },
	{ "1 deep, 4 packets per request", 1, AUDIO_BIG_PKTS },
	{ "16 deep, one packet per request", AUDIO_PKT_SLOTS, 1 },
	{ "2 deep, one packet per request", 2, 1 },
	{ "4 deep, one packet per request", 4, 1 },
};
/* A bus capture showed that with one request in flight the host almost never
 * receives a packet (the request completes, but the packet is gone before the
 * host polls). UVC_AUDIO_STRATEGY picks the first strategy tried; a request
 * queued ahead of the boundary is what has to be tested. */
#ifndef UVC_AUDIO_STRATEGY
#define UVC_AUDIO_STRATEGY	0
#endif
#define AUDIO_STRATEGY_COUNT	((int)(sizeof(audio_strategies) / sizeof(audio_strategies[0])))

static unsigned char audio_big[AUDIO_BIG_SLOTS][AUDIO_BIG_PKTS * AUDIO_PKT_BUF] __attribute__((aligned(64)));
static int audio_strategy_idx = UVC_AUDIO_STRATEGY;
#if UVC_DEBUG
static int audio_ev_printed;
#endif
#if !UVC_AUDIO_CB
static unsigned int audio_strategy_ok;	/* completions with rc == 0 under the current strategy */
#endif

#if UVC_DEBUG
/* The first completions, recorded in the callback and printed from the main loop. */
#define AUDIO_TRACE_MAX		12
struct audio_trace {
	unsigned int time_us;
	int slot, rc, transmitted, size;
};
static struct audio_trace audio_trace[AUDIO_TRACE_MAX];
static volatile int audio_trace_count;
static int audio_trace_printed;
static unsigned int audio_dt_min = 0xFFFFFFFFu, audio_dt_max, audio_dt_sum, audio_dt_n;
#endif

/*
 * UVC_AUDIO_LOCK=1 (default): the bus driver is patched so a packet is aimed at
 * the exact microframe in which the host polls (see usbbus_phase_lock in
 * audio.c), and that microframe is measured from the controller at the start of
 * every stream. One request per millisecond then reaches the host, each carrying
 * its own millisecond of audio. If the measurement gives no clear answer the old
 * scheme (a request per microframe, same audio repeated) is used instead.
 * UVC_AUDIO_PHI >= 0 skips the measurement and uses that microframe.
 * UVC_AUDIO_PHASESWEEP=1 steps the microframe through 0..7, 100 ms each, and
 * tags each test packet (left = microframe + 1, right = 0x4000 | sequence), so a
 * capture shows which one the host polls in.
 */
#ifndef UVC_AUDIO_LOCK
#define UVC_AUDIO_LOCK		1
#endif
#ifndef UVC_AUDIO_PHI
#define UVC_AUDIO_PHI		(-1)
#endif
#ifndef UVC_AUDIO_PHASESWEEP
#define UVC_AUDIO_PHASESWEEP	0
#endif
#ifndef SWEEP_FRAMES
#define SWEEP_FRAMES		44
#endif
#if UVC_AUDIO_LOCK
static volatile int audio_phi = -1;		/* locked microframe, -1 = old scheme */
static volatile unsigned int audio_lock_errs;	/* consecutive failed completions */
#if UVC_AUDIO_PHASESWEEP
static unsigned int phase_seq;
#endif
#endif

/*
 * UVC_AUDIO_TIMED=1 (default): one isochronous request per millisecond, armed
 * from a timer at the right microframe, instead of a chain that re-arms on
 * every completion.
 *
 * What the controller does (read from the firmware and confirmed by the
 * captures): an armed request is looked at once, in the next microframe, and
 * completes then whether or not it was sent. It is sent only if the frame
 * number the bus driver wrote into it equals the microframe in which the host's
 * IN token arrives. With the frame target set to "frame counter + 1", a
 * request armed while the counter reads UVC_AUDIO_ARM_PHASE (mod 8) is the one
 * that meets the host's poll. Every other request is wasted work: the chain
 * used to arm 8 per millisecond, one of which was sent, and each completion was
 * an interrupt plus the audio callback.
 *
 * The timer fires UVC_AUDIO_EARLY_US before the arming window, the packet is
 * prepared, then the code waits (at most about a microframe) for the counter to
 * reach the window and sends the request. The timer period is re-aimed from the
 * instant of each arming, so the PSP's clock drifting against the host's never
 * accumulates.
 */
#ifndef UVC_AUDIO_TIMED
#define UVC_AUDIO_TIMED		1
#endif
#ifndef UVC_AUDIO_ARM_PHASE
#define UVC_AUDIO_ARM_PHASE	0
#endif
/*
 * UVC_AUDIO_ARM_AUTO=1: the arming microframe is measured at the start of every
 * stream (the host polls in microframe phi; a request armed in phi - 1 is aimed
 * at phi), because where the host polls changed between sessions. If the
 * measurement is not clear, UVC_AUDIO_ARM_PHASE is used.
 */
/* arming microframe = measured poll microframe - UVC_AUDIO_ARM_OFFSET (the sweep
 * showed measured 4 -> arming 2 delivers 96% of polls) */
#ifndef UVC_AUDIO_ARM_OFFSET
#define UVC_AUDIO_ARM_OFFSET	2
#endif
#ifndef UVC_AUDIO_ARM_AUTO
#define UVC_AUDIO_ARM_AUTO	1
#endif
#ifndef UVC_AUDIO_EARLY_US
#define UVC_AUDIO_EARLY_US	60
#endif
#ifndef UVC_AUDIO_EARLY_RELOCK_US
#define UVC_AUDIO_EARLY_RELOCK_US	100
#endif
#ifndef UVC_AUDIO_RELOCK
#define UVC_AUDIO_RELOCK	0
#endif
#if UVC_AUDIO_TIMED
#if !UVC_AUDIO_CB
#error "UVC_AUDIO_TIMED needs UVC_AUDIO_CB=1"
#endif
static volatile int audio_timed_run;
static volatile int audio_slot_busy[AUDIO_CB_SLOTS];
static volatile unsigned int audio_done_count;	/* completions seen, the watchdog reads it */
static volatile int audio_arm_d = UVC_AUDIO_ARM_PHASE;
static volatile int audio_meas_phi = -1;
static volatile int audio_relock = UVC_AUDIO_RELOCK;	/* 1: the late-timer recovery and smoothing */
/*
 * UVC_AUDIO_GATE=1 (default): the SOF gate in audio.c arms the request only in the
 * right microframe. Exactly one request is outstanding at any time (the bus driver
 * never arms a request queued behind another one). A completion happens in the
 * host's poll microframe, which is a hardware-synchronised anchor: from that
 * callback an alarm sends the next request UVC_AUDIO_GATE_UF microframes later, a
 * little early, and the gate holds it until the microframe before the next poll. No
 * free-running timer, no spin, about 2 SOF interrupts per millisecond (UF=6).
 * If the gate cannot be installed the timer scheme below is used, also with one
 * request outstanding at a time.
 */
#ifndef UVC_AUDIO_GATE
#define UVC_AUDIO_GATE	1
#endif
static volatile int audio_gate_run;
static volatile int audio_gate_errs;
static volatile int audio_gate_slot;
/* a restart after a stall keeps the host poll microframe measured before (every measurement within a
 * session gave the same answer, and a new one costs about 50 ms of silence) */
static int audio_phi_reuse;
/*
 * UVC_AUDIO_ARMSWEEP=1: test build. The arming microframe steps through 0..7,
 * 100 ms each, and every packet is a tag instead of audio: left sample =
 * ((measured microframe + 1) << 8) | arming microframe, right sample =
 * 0x4000 | sequence. Packets that reach the PC show which arming microframe the
 * host accepts in this session.
 */
#ifndef UVC_AUDIO_ARMSWEEP
#define UVC_AUDIO_ARMSWEEP	0
#endif
#if UVC_AUDIO_ARMSWEEP
static unsigned int arm_sweep_calls, arm_sweep_seq;
#endif
static volatile unsigned int audio_arm_us;	/* time the arming window was reached */

/* Wait until the controller's counter is in the arming window (bounded). */
static void audio_wait_arm_phase(void)
{
	unsigned int t0 = sceKernelGetSystemTimeLow();

	while (usbbus_frame_phase() != audio_arm_d &&
	       sceKernelGetSystemTimeLow() - t0 < 300u)
		;
	audio_arm_us = sceKernelGetSystemTimeLow();
}

#if UVC_AUDIO_GATE
/* Microframes after the poll at which the next request is sent. Each microframe earlier
 * costs one more SOF interrupt per millisecond (6: 2 per ms, 5: 3 per ms); 7 leaves
 * almost no slack before the gate's microframe. */
#ifndef UVC_AUDIO_GATE_UF
#define UVC_AUDIO_GATE_UF	6
#endif
static SceUID audio_gate_alarm_id = -1;

static void audio_gate_send(void)
{
	int i = audio_gate_slot;

	if (!audio_timed_run || audio_slot_busy[0] || audio_slot_busy[1])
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
	int left = UVC_AUDIO_GATE_UF - el;

	if (left <= 0) {					/* the callback itself was late */
		audio_gate_send();
		return;
	}
	audio_gate_alarm_id = sceKernelSetAlarm((SceUInt)(left * 125 - 60 > 100 ? left * 125 - 60 : 100),
						audio_gate_alarm, NULL);
	if (audio_gate_alarm_id < 0)
		audio_gate_send();
}
#endif
#endif

/* Time of the last completion; only the timing experiments and the debug build read it. */
#if UVC_DEBUG || UVC_AUDIO_SWEEP
static unsigned int audio_last_done_us;
#endif

/* Runs in the bus driver's interrupt, up to once per microframe: keep it minimal. */
static void audio_pkt_on_complete(struct UsbbdDeviceRequest *req)
{
	int idx = (int)(((const unsigned char *)req - (const unsigned char *)audio_req) /
			sizeof(struct audio_req_slot));
#if UVC_DEBUG || UVC_AUDIO_SWEEP
	unsigned int now = sceKernelGetSystemTimeLow();
#endif
#if UVC_DEBUG
	int n = audio_trace_count;

	if (req->returnCode == 0 && audio_last_done_us != 0) {
		unsigned int dt = now - audio_last_done_us;

		if (dt < audio_dt_min)
			audio_dt_min = dt;
		if (dt > audio_dt_max)
			audio_dt_max = dt;
		audio_dt_sum += dt;
		audio_dt_n++;
	}
#endif
#if UVC_DEBUG || UVC_AUDIO_SWEEP
	audio_last_done_us = now;
#endif

	if (idx < 0 || idx >= AUDIO_PKT_SLOTS)
		return;
#if UVC_DEBUG
	if (n < AUDIO_TRACE_MAX) {
		audio_trace[n].time_us = now;
		audio_trace[n].slot = idx;
		audio_trace[n].rc = req->returnCode;
		audio_trace[n].transmitted = req->transmitted;
		audio_trace[n].size = req->size;
		audio_trace_count = n + 1;
	}
#endif
	audio_req_rc[idx] = req->returnCode;
#if UVC_AUDIO_TIMED
	/* the timer arms the next request; this only gives the slot back */
	if (idx < AUDIO_CB_SLOTS)
		audio_slot_busy[idx] = 0;
	audio_done_count++;
	if (req->returnCode == 0)
		AUSTAT(packets);
	else if (req->returnCode != PSP_USB_RETCODE_CANCELTRANSMISSION &&
		 req->returnCode != PSP_USB_RETCODE_CANCEL &&
		 req->returnCode != PSP_USB_RETCODE_CANCEL_ALL)
		AUSTAT(errors);
	if (!audio_timed_run && audio_evflag >= 0)
		sceKernelSetEventFlag(audio_evflag, 1u << idx);
#if UVC_AUDIO_GATE
	/* gate mode: the completion (the host's poll microframe) schedules the next request */
	if (audio_gate_run && audio_timed_run && idx < AUDIO_CB_SLOTS &&
	    req->returnCode != PSP_USB_RETCODE_CANCELTRANSMISSION &&
	    req->returnCode != PSP_USB_RETCODE_CANCEL &&
	    req->returnCode != PSP_USB_RETCODE_CANCEL_ALL) {
		if (req->returnCode == 0)
			audio_gate_errs = 0;
		else
			audio_gate_errs++;
		if (audio_gate_errs < 32) {
			audio_gate_slot = (idx + 1) % AUDIO_CB_SLOTS;
			audio_gate_schedule();
		}
	}
#endif
	return;
#endif
#if UVC_AUDIO_CB
	audio_cb_count++;
#if UVC_AUDIO_LOCK
	if (audio_phi >= 0 && req->returnCode != PSP_USB_RETCODE_CANCELTRANSMISSION &&
	    req->returnCode != PSP_USB_RETCODE_CANCEL &&
	    req->returnCode != PSP_USB_RETCODE_CANCEL_ALL) {
		/* every completion is one poll slot: queue the next at once, errors included */
		if (req->returnCode == 0) {
			AUSTAT(packets);
			audio_lock_errs = 0;
		} else {
			AUSTAT(errors);
			audio_lock_errs++;
		}
		if (audio_cb_run && audio_lock_errs < 64 && audio_submit((idx + 1) % AUDIO_CB_SLOTS) >= 0)
			return;
		audio_cb_inflight = 0;
		if (audio_evflag >= 0)
			sceKernelSetEventFlag(audio_evflag, 1u << idx);
		return;
	}
#endif
	if (req->returnCode == 0) {
		AUSTAT(packets);
		/* Queue the other slot, never the one the bus driver is still
		 * finishing with. */
		if (audio_cb_run && audio_submit((idx + 1) % AUDIO_CB_SLOTS) >= 0)
			return;
	} else if (req->returnCode != PSP_USB_RETCODE_CANCELTRANSMISSION &&
		   req->returnCode != PSP_USB_RETCODE_CANCEL &&
		   req->returnCode != PSP_USB_RETCODE_CANCEL_ALL) {
		AUSTAT(errors);
	}
	/* the chain ends here; the audio thread restarts it if it should go on */
	audio_cb_inflight = 0;
#endif
	if (audio_evflag >= 0)
		sceKernelSetEventFlag(audio_evflag, 1u << idx);
}

/*
 * The PSP bus driver normally targets isochronous packets at frame
 * (FN + 1) | (interval mask), which makes almost every packet miss the host's
 * poll. Measured on hardware: with the mask removed and "+ 1" kept, about 96% of
 * polls receive a packet (mask on: none; "+ 7": about 80%).
 */
/* Priority of the thread that converts and sends video (0 = leave it as it is).
 * A larger number is a lower priority. */
#ifndef UVC_VIDEO_PRIORITY
/* 0x1D: just below the audio thread (0x1C), so a 10 ms video burst can no longer starve the audio packets
 * (7268 stalls in 14768 packets at 0x06), but still above the game's threads */
#ifndef UVC_VIDEO_PRIORITY_OVERRIDE
#define UVC_VIDEO_PRIORITY	0x1D
#else
#define UVC_VIDEO_PRIORITY	UVC_VIDEO_PRIORITY_OVERRIDE
#endif
#endif

#ifndef UVC_AUDIO_REPEAT
#define UVC_AUDIO_REPEAT	1
#endif

#ifndef UVC_USBBUS_PATCH
#define UVC_USBBUS_PATCH	1
#endif
#ifndef UVC_USBBUS_ADD
#define UVC_USBBUS_ADD		1
#endif
#ifndef UVC_USBBUS_MASK
#define UVC_USBBUS_MASK		0
#endif

#ifndef UVC_AUDIO_RT_INTERVAL
#define UVC_AUDIO_RT_INTERVAL	0
#endif

#ifndef UVC_AUDIO_SWEEP
#define UVC_AUDIO_SWEEP		0
#endif
#ifndef UVC_AUDIO_FRAMESWEEP
#define UVC_AUDIO_FRAMESWEEP	0
#endif
#define FSW_COUNT		12
#if UVC_AUDIO_CB
_Static_assert(UVC_AUDIO_STRATEGY == 0, "UVC_AUDIO_CB needs the one-packet strategy");
_Static_assert(UVC_AUDIO_REPEAT, "UVC_AUDIO_CB needs UVC_AUDIO_REPEAT=1");
_Static_assert(!UVC_AUDIO_SWEEP && !UVC_AUDIO_FRAMESWEEP, "UVC_AUDIO_CB cannot run the sweeps");
#endif
_Static_assert(!UVC_AUDIO_LOCK || UVC_AUDIO_CB, "UVC_AUDIO_LOCK needs UVC_AUDIO_CB=1");
#if UVC_AUDIO_SWEEP || UVC_AUDIO_FRAMESWEEP
/*
 * Timing experiment (make UVC_AUDIO_SWEEP=1). A bus capture of the real stream
 * showed the host polls the endpoint every millisecond and gets a zero-length
 * answer almost every time: a packet only reaches the host if it is queued at
 * the right moment relative to the host's frame. Completions are locked to
 * that frame, so the delay between a completion and the next send is the
 * phase. This sends fixed 44-frame packets after a delay that sweeps from 0
 * to SWEEP_PERIOD_US, and writes the measured delay (left channel, in us) and a
 * sequence number (right channel, 0x4000 | n) into the samples, so every packet
 * that does reach the host says which delay got it there.
 */
#define SWEEP_PERIOD_US		1200u
#define SWEEP_STEP_US		4u
#ifndef SWEEP_FRAMES
#define SWEEP_FRAMES		44
#endif
static unsigned int sweep_seq;
#endif

static int audio_submit(int i)
{
	const struct audio_strategy *st = &audio_strategies[audio_strategy_idx];
	unsigned char *buf = st->pkts > 1 ? audio_big[i] : audio_pkt[i];
	int bytes = 0;
	int need_wb = 1;
	int k, ret;

#if UVC_AUDIO_FRAMESWEEP
	{
		/* Experiment: every second the USB bus driver's frame targeting is
		 * changed (setting 0 is the stock behaviour) and the test packets
		 * carry the setting in the left channel, so the ones that reach the
		 * host show which setting works. */
		static const struct { unsigned char add, mask; } fsw[FSW_COUNT] = {
			{ 1, 1 }, { 0, 1 }, { 1, 0 }, { 0, 0 }, { 2, 0 }, { 3, 0 },
			{ 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 }, { 9, 0 },
		};
		static int fsw_cur = -1;
		int setting = (int)((sceKernelGetSystemTimeLow() / 1000000u) % FSW_COUNT);
		short *p = (short *)buf;
		int n;

		(void)k;
		if (setting != fsw_cur) {
			usbbus_target_patch(fsw[setting].add, fsw[setting].mask);
			fsw_cur = setting;
		}
		for (n = 0; n < SWEEP_FRAMES; n++) {
			p[n * 2] = (short)(setting + 1);
			p[n * 2 + 1] = (short)(0x4000u | (sweep_seq & 0x3FFFu));
		}
		sweep_seq++;
		bytes = SWEEP_FRAMES * AUDIO_FRAME_BYTES;
	}
#elif UVC_AUDIO_SWEEP
	{
		unsigned int target = (sweep_seq * SWEEP_STEP_US) % SWEEP_PERIOD_US;
		unsigned int x;
		short *p = (short *)buf;
		int n;

		(void)k;
		if (target)
			sceKernelDelayThread(target);
		x = sceKernelGetSystemTimeLow() - audio_last_done_us;
		if (x > 30000u)
			x = 30000u;
		for (n = 0; n < SWEEP_FRAMES; n++) {
			p[n * 2] = (short)x;
			p[n * 2 + 1] = (short)(0x4000u | (sweep_seq & 0x3FFFu));
		}
		sweep_seq++;
		bytes = SWEEP_FRAMES * AUDIO_FRAME_BYTES;
	}
#else
#if UVC_AUDIO_TIMED
	(void)k;
	(void)st;
	/* a fresh millisecond of audio per request, sized by the clock */
#if UVC_AUDIO_ARMSWEEP
	{
		short *p = (short *)buf;
		int n;

		for (n = 0; n < SWEEP_FRAMES; n++) {
			p[n * 2] = (short)(((audio_meas_phi + 1) << 8) | (audio_relock << 4) | audio_arm_d);
			p[n * 2 + 1] = (short)(0x4000u | (arm_sweep_seq & 0x3FFFu));
		}
		arm_sweep_seq++;
		bytes = SWEEP_FRAMES * AUDIO_FRAME_BYTES;
	}
#else
	bytes = audio_pull(buf) * AUDIO_FRAME_BYTES;
#endif
#else
#if UVC_AUDIO_LOCK
	if (audio_phi >= 0) {
#if UVC_AUDIO_PHASESWEEP
		short *p = (short *)buf;
		int n;

		(void)k;
		for (n = 0; n < SWEEP_FRAMES; n++) {
			p[n * 2] = (short)(audio_phi + 1);
			p[n * 2 + 1] = (short)(0x4000u | (phase_seq & 0x3FFFu));
		}
		phase_seq++;
		bytes = SWEEP_FRAMES * AUDIO_FRAME_BYTES;
#else
		/*
		 * A request completes every microframe but the host polls once per
		 * millisecond, and only one request of each group of 8 is on the wire at
		 * the poll. All 8 therefore carry the same millisecond of audio, and a
		 * new one is taken after every 8th completion, so each poll gets exactly
		 * one chunk. Cheap: a slot is only copied when it holds an older chunk.
		 */
		static unsigned char lchunk[AUDIO_PKT_BUF] __attribute__((aligned(64)));
		static int lchunk_bytes;
		static unsigned int lchunk_id, lcount;
		static unsigned int lslot_chunk[AUDIO_PKT_SLOTS];

		(void)k;
		if (lchunk_bytes == 0 || (lcount++ & 7u) == 0) {
			lchunk_bytes = audio_pull(lchunk) * AUDIO_FRAME_BYTES;
			lchunk_id++;
		}
		if (lslot_chunk[i] != lchunk_id) {
			memcpy(buf, lchunk, lchunk_bytes);
			lslot_chunk[i] = lchunk_id;
		} else {
			need_wb = 0;
		}
		bytes = lchunk_bytes;
#endif
	} else
#endif
	for (k = 0; k < st->pkts; k++) {
		int tries;

#if UVC_AUDIO_REPEAT
		if (st->pkts == 1) {
			/*
			 * With the bus driver patched (see UVC_USBBUS_*) one request
			 * completes per microframe, but the host only polls once per
			 * millisecond and a packet is only on the wire for the
			 * microframe it was armed in. So the same millisecond of audio is
			 * sent over and over until the next one is due; whichever copy
			 * the host polls is then the right one.
			 */
			static unsigned char chunk[AUDIO_PKT_BUF] __attribute__((aligned(64)));
			static int chunk_bytes;
			static unsigned int chunk_id;
			static unsigned int slot_chunk[AUDIO_PKT_SLOTS];

			if (chunk_bytes == 0 || audio_frames_ready() >= AUDIO_MIN_PKT_FRAMES) {
				chunk_bytes = audio_pull(chunk) * AUDIO_FRAME_BYTES;
				chunk_id++;
			}
			/* A slot that already holds this chunk needs no copy and no cache write-back. */
			if (slot_chunk[i] != chunk_id) {
				memcpy(buf, chunk, chunk_bytes);
				slot_chunk[i] = chunk_id;
			} else {
				need_wb = 0;
			}
			bytes = chunk_bytes;
			continue;
		}
#endif
		/* wait until a worthwhile amount of real time has passed */
		for (tries = 0; tries < 60 && audio_run && audio_streaming &&
		     audio_frames_ready() < AUDIO_MIN_PKT_FRAMES; tries++)
			sceKernelDelayThread(100);
		bytes += audio_pull(buf + bytes) * AUDIO_FRAME_BYTES;
	}
#endif /* UVC_AUDIO_TIMED */
#endif

	if (need_wb)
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
#if UVC_AUDIO_TIMED
	if (!audio_gate_run)
		audio_wait_arm_phase();
#endif
	ret = sceUsbbdReqSend(&audio_req[i].r);
#if !UVC_AUDIO_CB
	if (ret >= 0)
		audio_pending |= 1u << i;
#endif
	return ret;
}

#if UVC_AUDIO_CB
/* Stop the callback chain and wait until the bus driver has given the request back. */
static void audio_cb_stop(void)
{
	int tries;

	audio_cb_run = 0;
	for (tries = 0; tries < 3 && audio_cb_inflight; tries++) {
		SceUInt timeout = AUDIO_CANCEL_WAIT_US;
		u32 bits = 0;

		sceUsbbdReqCancelAll(&endpoints[AUDIO_ENDPOINT_INDEX]);
		while (audio_cb_inflight) {
			bits = 0;
			if (sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_ALL,
						   PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR,
						   &bits, &timeout) < 0)
				break;
		}
	}
	if (audio_cb_inflight)
		LOG("audio: the queued request never completed after cancel\n");
	audio_cb_inflight = 0;
}

#if UVC_AUDIO_LOCK && !UVC_AUDIO_TIMED
/*
 * Choose how the bus driver aims packets for this stream: lock them to the
 * host's poll microframe if it can be found, otherwise fall back to the old
 * every-microframe scheme. No request may be queued on the endpoint.
 */
static void audio_lock_setup(void)
{
	int phi;

#if UVC_AUDIO_PHASESWEEP
	phi = 0;
#elif UVC_AUDIO_PHI >= 0
	phi = UVC_AUDIO_PHI;
#else
	phi = usbbus_measure_phase(AUDIO_ENDPOINT_INDEX);
#endif
	audio_lock_errs = 0;
	if (phi >= 0 && usbbus_phase_lock(phi) == 0) {
		audio_phi = phi;
		LOG("audio: locked to host poll microframe %d\n", phi);
	} else {
		audio_phi = -1;
#if UVC_USBBUS_PATCH
		usbbus_target_patch(UVC_USBBUS_ADD, UVC_USBBUS_MASK);
#endif
		LOG("audio: host poll microframe unknown, using the per-microframe scheme\n");
	}
}
#endif

#if UVC_AUDIO_TIMED
static SceUID audio_alarm_id = -1;
static int audio_timed_slot;
static unsigned int tm_prev_entry, tm_prev_ret;
static int tm_overhead;
static int tm_stuck_run;	/* consecutive timer calls that found their slot still busy */
#define TM_STUCK_CALLS	20

/*
 * Runs from the system timer, once per millisecond. Prepares and sends one
 * request in the arming window, then returns the delay to the next call.
 */
static SceUInt audio_alarm(void *common)
{
	unsigned int entry = sceKernelGetSystemTimeLow();
	int i = audio_timed_slot;
	int k, next, early;

	(void)common;
	if (!audio_timed_run)
		return 0;
#if UVC_AUDIO_ARMSWEEP
	{
		unsigned int step = (arm_sweep_calls++ / 100u) & 15u;

		audio_arm_d = (int)(step & 7u);
		audio_relock = (int)(step >> 3);
	}
#endif
	early = audio_relock ? UVC_AUDIO_EARLY_RELOCK_US : UVC_AUDIO_EARLY_US;
	/* how much later than the returned delay the timer really fires */
	if (tm_prev_entry != 0) {
		int o = (int)((entry - tm_prev_entry) - tm_prev_ret);

		if (audio_relock) {
			/* smoothed, so one late call does not throw the next one off */
			if (o < 0)
				o = 0;
			if (o > 400)
				o = 400;
			tm_overhead += (o - tm_overhead) / 4;
		} else {
			tm_overhead = o;
		}
	}
	tm_prev_entry = entry;
	audio_arm_us = 0;
	/* microframes until the arming window opens (0 = inside it) */
	k = audio_relock ? ((audio_arm_d - usbbus_frame_phase()) & 7) : 0;
	if (k <= 2) {
		/* one request outstanding at a time: the bus driver never arms one queued behind another */
		if (!audio_slot_busy[0] && !audio_slot_busy[1]) {
			audio_slot_busy[i] = 1;
			if (audio_submit(i) < 0)
				audio_slot_busy[i] = 0;
			else
				audio_timed_slot = (i + 1) % AUDIO_CB_SLOTS;
			tm_stuck_run = 0;
		} else {
			AUSTAT(stalls);
			/* the slot never came back: hand it to the audio thread to cancel */
			if (++tm_stuck_run == TM_STUCK_CALLS && audio_evflag >= 0)
				sceKernelSetEventFlag(audio_evflag, AUDIO_EV_STUCK);
		}
		/* 1 ms after this arming, EARLY before the next window */
		next = (int)((audio_arm_us != 0 ? audio_arm_us : entry) + 1000u - (unsigned int)early - entry) - tm_overhead;
	} else {
		/* far from the window: skip this millisecond and aim the next call at it */
		AUSTAT(stalls);
		next = k * 125 - 62 - early - tm_overhead;
	}
	if (next < (audio_relock ? 150 : 200))
		next = audio_relock ? 150 : 200;
	if (next > 2000)
		next = 2000;
	tm_prev_ret = (unsigned int)next;
	return (SceUInt)next;
}

/* Runs while the host has the streaming interface open. */
/* Take every request back and stop the timer. */
static void audio_timed_stop(void)
{
	int tries;

	audio_timed_run = 0;
	if (audio_alarm_id >= 0) {
		sceKernelCancelAlarm(audio_alarm_id);
		audio_alarm_id = -1;
	}
#if UVC_AUDIO_GATE
	if (audio_gate_alarm_id >= 0) {
		sceKernelCancelAlarm(audio_gate_alarm_id);
		audio_gate_alarm_id = -1;
	}
#endif
	sceUsbbdReqCancelAll(&endpoints[AUDIO_ENDPOINT_INDEX]);
	for (tries = 0; tries < 100 && (audio_slot_busy[0] || audio_slot_busy[1]); tries++)
		sceKernelDelayThread(1000);
	if (audio_slot_busy[0] || audio_slot_busy[1])
		LOG("audio: a request never completed after cancel\n");
	audio_slot_busy[0] = audio_slot_busy[1] = 0;
#if UVC_AUDIO_GATE
	audio_gate_run = 0;
	usbbus_sof_gate(-1);
#endif
}

/* Measure the host's poll microframe (no request may be queued) and start the timer. */
static void audio_timed_start(void)
{
	usbbus_target_patch(1, 0);	/* target = frame counter + 1, no interval mask */
#if UVC_AUDIO_ARM_AUTO
	{
		/* the measurement is sometimes inconclusive (video traffic at stream
		 * start): retry until it is clear rather than using a guessed phase */
		int phi = -1, n;

		if (audio_phi_reuse && audio_meas_phi >= 0)
			phi = audio_meas_phi;
		for (n = 0; n < 40 && phi < 0 && audio_run && audio_streaming; n++) {
			phi = usbbus_measure_phase(AUDIO_ENDPOINT_INDEX);
			if (phi < 0)
				sceKernelDelayThread(25000);
		}
		audio_meas_phi = phi;
		audio_arm_d = phi >= 0 ? ((phi - UVC_AUDIO_ARM_OFFSET) & 7) : UVC_AUDIO_ARM_PHASE;
		LOG("audio: host poll microframe %d, arming in %d\n", phi, audio_arm_d);
	}
#endif
	audio_slot_busy[0] = audio_slot_busy[1] = 0;
	audio_timed_slot = 0;
	tm_prev_entry = 0;
	tm_prev_ret = 0;
	tm_overhead = 0;
	tm_stuck_run = 0;
	audio_gate_run = 0;
	audio_gate_errs = 0;
#if UVC_AUDIO_GATE
	if (audio_meas_phi >= 0 && usbbus_sof_gate(audio_meas_phi) == 0)
		audio_gate_run = 1;
	LOG("audio: %s, host poll microframe %d\n",
	    audio_gate_run ? "SOF gate (completion-anchored)" : "timer (gate unavailable)", audio_meas_phi);
#endif
	audio_timed_run = 1;
	if (audio_gate_run) {
		/* the first request; every completion schedules the next */
		audio_gate_slot = 0;
		audio_slot_busy[0] = 1;
		if (audio_submit(0) < 0) {
			audio_slot_busy[0] = 0;
			LOG("audio: first request failed to send\n");
		}
		return;
	}
	audio_alarm_id = sceKernelSetAlarm(2000, audio_alarm, NULL);
	if (audio_alarm_id < 0) {
		LOG("audio: sceKernelSetAlarm failed: 0x%08X\n", (unsigned)audio_alarm_id);
		audio_timed_run = 0;
	}
}

/*
 * Runs while the host has the streaming interface open. A watchdog checks every
 * 20 ms that requests are still completing; if they stop (a hung request, a
 * lost timer, a failing send), everything is cancelled, the host's poll
 * microframe is measured again and the timer starts over.
 */
static void audio_stream_session(void)
{
	u32 bits = 0;
	unsigned int seen, idle = 0;
	unsigned int last_restart_us = 0;
	int restart;

	sceKernelPollEventFlag(audio_evflag, AUDIO_EV_ALL | AUDIO_EV_STUCK, PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits);
	audio_capture_set_active(1);
	audio_phi_reuse = 0;
	audio_timed_start();
	seen = audio_done_count;

	while (audio_run && audio_streaming && audio_timed_run) {
		SceUInt timeout = audio_gate_run ? 10000 : 20000;

		bits = 0;
		sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_ALL | AUDIO_EV_STUCK,
				       PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits, &timeout);
		restart = (bits & AUDIO_EV_STUCK) != 0;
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
			audio_timed_stop();
			audio_timed_start();
			seen = audio_done_count;
			idle = 0;
		}
	}

	/* stop the timer, then get the requests back before their buffers are reused */
	audio_timed_stop();
	audio_capture_set_active(0);
}
#else
/* Runs while the host has the streaming interface open. */
static void audio_stream_session(void)
{
	static int logged_submit_err;
	unsigned int last_count;
	u32 bits = 0;
	int ret;
#if UVC_AUDIO_LOCK
	int stall_run = 0;
#if UVC_AUDIO_PHASESWEEP
	int sweep_phi = 0;
#endif
#endif

	/* completions left over from an earlier session */
	sceKernelPollEventFlag(audio_evflag, AUDIO_EV_ALL, PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits);
#if UVC_AUDIO_LOCK
	audio_lock_setup();
#elif UVC_USBBUS_PATCH
	usbbus_target_patch(UVC_USBBUS_ADD, UVC_USBBUS_MASK);
#endif
	audio_capture_set_active(1);
	audio_cb_count = 0;
	last_count = 0;

	while (audio_run && audio_streaming) {
#if UVC_AUDIO_LOCK
		/* a locked chain completes every millisecond: a short silence means it is stuck */
		SceUInt timeout = UVC_AUDIO_PHASESWEEP ? 100000 : (audio_phi >= 0 ? 30000 : AUDIO_WAIT_US);
#else
		SceUInt timeout = AUDIO_WAIT_US;
#endif

		if (!audio_cb_inflight) {
			/* (re)start the chain; the callback keeps it going */
			audio_cb_run = 1;
			audio_cb_inflight = 1;
			ret = audio_submit(0);
			if (ret < 0) {
				audio_cb_inflight = 0;
				AUSTAT(submit_errors);
				if (!logged_submit_err) {
					logged_submit_err = 1;
					LOG("audio: sceUsbbdReqSend on the isochronous endpoint failed: 0x%08X\n", ret);
				}
				sceKernelDelayThread(AUDIO_RETRY_US);
				continue;
			}
		}

		bits = 0;
		ret = sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_ALL,
					     PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits, &timeout);
		if (ret < 0) {
#if UVC_AUDIO_PHASESWEEP
			/* next microframe: stop the chain, retarget, restart at the top */
			audio_cb_stop();
			sweep_phi = (sweep_phi + 1) & 7;
			if (usbbus_phase_lock(sweep_phi) == 0)
				audio_phi = sweep_phi;
			last_count = audio_cb_count;
			continue;
#endif
			/* nothing woke us: fine while completions keep arriving */
			if (audio_cb_inflight && audio_cb_count == last_count) {
				AUSTAT(stalls);
				audio_cb_stop();	/* restarted at the top of the loop */
#if UVC_AUDIO_LOCK
				/* the host's phase may have changed: measure it again */
				if (++stall_run >= 3) {
					stall_run = 0;
					audio_lock_setup();
				}
#endif
			} else {
#if UVC_AUDIO_LOCK
				stall_run = 0;
#endif
			}
			last_count = audio_cb_count;
			continue;
		}
		if (!audio_cb_inflight && audio_run && audio_streaming)
			sceKernelDelayThread(2000);	/* the chain ended on its own; do not spin */
	}

	/* The request and its buffer must not be reused while the bus driver owns them. */
	audio_cb_stop();
	audio_capture_set_active(0);
}
#endif /* UVC_AUDIO_TIMED */
#else
/* Cancel what is queued and wait until the bus driver has given every request back. */
static void audio_drain_queue(void)
{
	u32 bits;
	int ret;

	sceUsbbdReqCancelAll(&endpoints[AUDIO_ENDPOINT_INDEX]);
	while (audio_pending) {
		SceUInt timeout = AUDIO_CANCEL_WAIT_US;

		bits = 0;
		ret = sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_ALL,
					     PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits, &timeout);
		if (ret < 0) {
			LOG("audio: %u cancelled request(s) never completed: 0x%08X\n", audio_pending, ret);
			break;
		}
		audio_pending &= ~(bits & ((1u << AUDIO_PKT_SLOTS) - 1));
	}
	audio_pending = 0;
}

/* Runs while the host has the streaming interface open. */
static void audio_stream_session(void)
{
	static int logged_submit_err;
	u32 bits = 0;
	int i, ret = 0;
	int idle_logged = 0;

	/* completions left over from an earlier session */
	sceKernelPollEventFlag(audio_evflag, AUDIO_EV_ALL, PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits);
	audio_pending = 0;
	audio_strategy_ok = 0;
#if UVC_USBBUS_PATCH
	/* applied again here, with the stream starting, as the working sweep did */
	usbbus_target_patch(UVC_USBBUS_ADD, UVC_USBBUS_MASK);
#endif
	audio_capture_set_active(1);

	while (audio_run && audio_streaming) {
		const struct audio_strategy *st = &audio_strategies[audio_strategy_idx];
		SceUInt timeout = AUDIO_WAIT_US;

		bits = 0;
		if (audio_pending == 0) {
			/* nothing on the wire: (re)prime the queue */
			for (i = 0; i < st->depth; i++) {
				ret = audio_submit(i);
				if (ret < 0)
					break;
			}
			if (audio_pending == 0) {
				AUSTAT(submit_errors);
				if (!logged_submit_err) {
					logged_submit_err = 1;
					LOG("audio: sceUsbbdReqSend on the isochronous endpoint failed: 0x%08X\n", ret);
				}
				sceKernelDelayThread(AUDIO_RETRY_US);
				continue;
			}
			if (!idle_logged) {
				idle_logged = 1;
				LOG("audio: strategy %d (%s): %d request(s) queued\n", audio_strategy_idx,
				    st->name, st->depth);
			}
		}

		ret = sceKernelWaitEventFlag(audio_evflag, AUDIO_EV_ALL,
					     PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &bits, &timeout);
		if (ret < 0) {
			/* queued, but the host is not collecting */
			AUSTAT(stalls);
			if (audio_strategy_ok < AUDIO_STRAT_MIN_OK &&
			    audio_strategy_idx + 1 < AUDIO_STRATEGY_COUNT) {
				LOG("audio: strategy %d (%s) stalled after %u completion(s); trying the next\n",
				    audio_strategy_idx, st->name, audio_strategy_ok);
				audio_drain_queue();
				audio_strategy_idx++;
				audio_strategy_ok = 0;
				idle_logged = 0;
			} else if (audio_strategy_ok < AUDIO_STRAT_MIN_OK) {
				static int logged_final;

				if (!logged_final) {
					logged_final = 1;
					LOG("audio: no strategy keeps the isochronous endpoint completing\n");
				}
			}
			continue;
		}

		for (i = 0; i < AUDIO_PKT_SLOTS; i++) {
			int rc;

			if (!(bits & (1u << i)))
				continue;
			audio_pending &= ~(1u << i);
			rc = audio_req_rc[i];
			if (rc == PSP_USB_RETCODE_CANCELTRANSMISSION || rc == PSP_USB_RETCODE_CANCEL ||
			    rc == PSP_USB_RETCODE_CANCEL_ALL)
				continue;
			if (rc != 0) {
				static int last_rc;

				AUSTAT(errors);
				if (rc != last_rc) {
					last_rc = rc;
					LOG("audio: packet completed with error 0x%08X\n", rc);
				}
			} else {
				AUSTAT(packets);
				audio_strategy_ok++;
			}
			if (!audio_run || !audio_streaming)
				continue;
			ret = audio_submit(i);
			if (ret < 0) {
				AUSTAT(submit_errors);
				if (!logged_submit_err) {
					logged_submit_err = 1;
					LOG("audio: requeue failed: 0x%08X\n", ret);
				}
			}
		}
	}

	/* The requests and buffers must not be reused while the bus driver owns them. */
	audio_capture_set_active(0);
	audio_drain_queue();
}
#endif /* UVC_AUDIO_CB */

static int audio_thread(SceSize args, void *argp)
{
#if UVC_USBBUS_PATCH
	/* see the comment above usbbus_target_patch() in audio.c */
	usbbus_target_patch(UVC_USBBUS_ADD, UVC_USBBUS_MASK);
#endif
	while (audio_run) {
		u32 bits = 0;
		SceUInt timeout = AUDIO_WAIT_US;

		if (audio_streaming) {
			audio_stream_session();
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
#if UVC_AUDIO_CB
	audio_cb_run = 0;	/* no more requests once teardown has begun */
#endif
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
#else
static inline void audio_set_alt(int alt)
{
	(void)alt;
}
#endif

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
#if UVC_AUDIO
	if ((req->wIndex & 0xFF) == AUDIO_STREAM_INTERFACE)
		audio_set_alt(req->wValue);
#endif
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
#if UVC_AUDIO
	if (interfaceNumber == AUDIO_STREAM_INTERFACE) {
#if UVC_AUDIO_RT_INTERVAL
		/*
		 * The bus driver arms an isochronous packet for frame
		 * (FN + 1) | ((1 << (bInterval - 1)) - 1), reading bInterval when
		 * the alternate setting is activated. Windows only streams if the
		 * descriptor it read says 4, so the host keeps seeing 4 and the
		 * value is lowered here, after the host has read the descriptors
		 * and before it selects alternate setting 1.
		 */
		if (alternateSetting == 0)
			endpdesc_hi[1].bInterval = UVC_AUDIO_RT_INTERVAL;
#endif
		audio_set_alt(alternateSetting);
	}
#endif
	return 0;
}

static volatile int usb_attached;	/* the host configured the device since the last activate */

static int usb_attach(int usb_version)
{
#if UVC_AUDIO && UVC_AUDIO_RT_INTERVAL
	/* a new enumeration must see the real descriptor again */
	endpdesc_hi[1].bInterval = UVC_AUDIO_HS_INTERVAL;
#endif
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

static void uvc_frame_send_req_on_complete(struct UsbbdDeviceRequest *req)
{
	frame_req_return_code = req->returnCode;
	frame_req_transmitted = req->transmitted;
	sceKernelSetEventFlag(uvc_frame_req_evflag, EVENT_FRAME_SENT);
}

/* Errors reported by the frame path that are not SCE error codes. */
#define UVC_ERR_LCDC_FORMAT_UNKNOWN	((int)0x80000001)
#define UVC_ERR_FRAME_SHORT		((int)0x80000002)
#define UVC_ERR_PIXEL_FORMAT_UNKNOWN	((int)0x80000003)
#define UVC_ERR_STOPPED			((int)0x80000004)

/* Returns 0 when the chunk was sent, 1 if the stream was aborted, < 0 on error. */
static int uvc_wait_chunk_sent(void)
{
	u32 event = 0;
	SceUInt timeout = FRAME_SEND_TIMEOUT_US;
	int ret;

	ret = sceKernelWaitEventFlagCB(uvc_frame_req_evflag, EVENT_STOP_STREAM | EVENT_FRAME_SENT,
				       PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR, &event, &timeout);

	if (ret < 0 || (event & EVENT_STOP_STREAM)) {
		/*
		 * The request is still queued (host not reading, or we are being
		 * stopped). The buffer and request must not be reused until the bus
		 * driver is done with them, so cancel and wait for the completion.
		 */
		u32 cancel_event = 0;
		SceUInt cancel_timeout = FRAME_CANCEL_TIMEOUT_US;
		int cancel_ret;

		sceUsbbdReqCancelAll(&endpoints[1]);
		cancel_ret = sceKernelWaitEventFlag(uvc_frame_req_evflag, EVENT_FRAME_SENT,
						    PSP_EVENT_WAITOR | PSP_EVENT_WAITCLEAR,
						    &cancel_event, &cancel_timeout);
		if (cancel_ret < 0)
			LOG("Cancelled frame request never completed: 0x%08X\n", cancel_ret);
		return ret < 0 ? ret : UVC_ERR_STOPPED;
	}

	if (frame_req_return_code == -3) /* cancelled by uvc_handle_video_abort() */
		return 1;
	if (frame_req_return_code != 0)
		return frame_req_return_code;
	if (frame_req_transmitted != (int)UVC_CHUNK_SIZE)
		return UVC_ERR_FRAME_SHORT;

	return 0;
}

/*
 * UVC_VIDEO_GUARD=1 (default): keep the video thread's USB submits away from the
 * audio arming instant. The audio request is armed from a timer interrupt once per
 * millisecond and has to land in one 125 us microframe; a video submit (bus driver
 * work, possibly with interrupts off) or the completion interrupt it triggers
 * landing at that instant can make the timer late, and a late arm is a lost
 * millisecond of audio. The submit is therefore held back, for at most a few
 * hundred microseconds, while the next arming instant is close. Costs video
 * nothing measurable: a chunk is only ever delayed when it would have collided.
 * UVC_VIDEO_GUARD=0 disables it. Untested on hardware.
 */
#ifndef UVC_VIDEO_GUARD
#define UVC_VIDEO_GUARD	1
#endif
#if UVC_AUDIO && UVC_AUDIO_TIMED && UVC_VIDEO_GUARD
#define VG_BEFORE_US	150u	/* the timer fires EARLY_US before the window; keep clear of that too */
#define VG_AFTER_US	60u
#define VG_TRIES	6
static void video_wait_audio_quiet(void)
{
	int n;

	for (n = 0; n < VG_TRIES; n++) {
		unsigned int arm = audio_arm_us;
		unsigned int ph;

		if (!audio_timed_run || arm == 0)
			return;
		ph = (sceKernelGetSystemTimeLow() - arm) % 1000u;
		if (ph >= VG_AFTER_US && ph < 1000u - VG_BEFORE_US)
			return;
		sceKernelDelayThread(25);
	}
}
#else
static inline void video_wait_audio_quiet(void) { }
#endif

#if !UVC_NOME
static int convert_and_send_frame_yuy2(int fid, void *fbaddr, int fbstride, int fbpixelformat,
				       unsigned int *csc_us, unsigned int *send_us)
{
	static struct UsbbdDeviceRequest req[TX_BUF_COUNT];
	int bytes_per_pixel;
	int in_flight = 0;
	int chunk;
	int ret;

	switch (fbpixelformat) {
	case PSP_DISPLAY_PIXEL_FORMAT_8888:
		bytes_per_pixel = 4;
		break;
	case PSP_DISPLAY_PIXEL_FORMAT_565:
	case PSP_DISPLAY_PIXEL_FORMAT_5551:
	case PSP_DISPLAY_PIXEL_FORMAT_4444:
		bytes_per_pixel = 2;
		break;
	default:
		return UVC_ERR_PIXEL_FORMAT_UNKNOWN;
	}

	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		unsigned char *buf = tx_buf[chunk % TX_BUF_COUNT];
		const unsigned char *src = (const unsigned char *)fbaddr +
			(size_t)chunk * UVC_CHUNK_ROWS * fbstride * bytes_per_pixel;
		unsigned char *dst = &buf[UVC_PAYLOAD_HEADER_SIZE];
#if UVC_DEBUG
		unsigned int t0, t1;
#endif

		buf[0] = UVC_PAYLOAD_HEADER_SIZE;
		buf[1] = UVC_STREAM_EOH;
		if (fid)
			buf[1] |= UVC_STREAM_FID;
		if (chunk == UVC_FRAME_CHUNKS - 1)
			buf[1] |= UVC_STREAM_EOF;

#if UVC_DEBUG
		t0 = sceKernelGetSystemTimeLow();
#endif
		switch (fbpixelformat) {
		case PSP_DISPLAY_PIXEL_FORMAT_8888:
			r8g8b8a8_to_yuy2(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		case PSP_DISPLAY_PIXEL_FORMAT_565:
			r5g6b5_to_yuy2(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		case PSP_DISPLAY_PIXEL_FORMAT_5551:
			r5g5b5a1_to_yuy2(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		default:
			r4g4b4a4_to_yuy2(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		}
		sceKernelDcacheWritebackRange(buf, UVC_CHUNK_SIZE);
#if UVC_DEBUG
		t1 = sceKernelGetSystemTimeLow();
		*csc_us += t1 - t0;
#endif

		/* Shutdown (module_stop / module_reboot_before) may start at any moment:
		 * never queue another request once it has. */
		if (!run) {
			if (in_flight)
				uvc_wait_chunk_sent();
			return UVC_ERR_STOPPED;
		}

		/* The previous chunk was on the wire while this one was converted. */
		if (in_flight) {
			ret = uvc_wait_chunk_sent();
#if UVC_DEBUG
			*send_us += sceKernelGetSystemTimeLow() - t1;
#endif
			in_flight = 0;
			if (ret != 0)
				return ret < 0 ? ret : 0;
		}

		req[chunk % TX_BUF_COUNT] = (struct UsbbdDeviceRequest){
			.endpoint = &endpoints[1],
			.data = buf,
			.size = UVC_CHUNK_SIZE,
			.isControlRequest = 0,
			.onComplete = uvc_frame_send_req_on_complete,
			.transmitted = 0,
			.returnCode = 0,
			.next = NULL,
			.unused = NULL,
			.physicalAddress = NULL
		};
		video_wait_audio_quiet();
		ret = sceUsbbdReqSend(&req[chunk % TX_BUF_COUNT]);
		if (ret < 0)
			return ret;
		in_flight = 1;
	}

#if UVC_DEBUG
	{
		unsigned int t = sceKernelGetSystemTimeLow();

		ret = uvc_wait_chunk_sent();
		*send_us += sceKernelGetSystemTimeLow() - t;
	}
#else
	ret = uvc_wait_chunk_sent();
#endif
	return ret < 0 ? ret : 0;
}

#endif /* !UVC_NOME */

static int get_display_params_lcdc(void **addr, int *pixelformat, int *width, int *stride)
{
	int lcdc_pixelfmt = -1;
	int ret;

	ret = sceDmacplusLcdcGetFormat(width, stride, &lcdc_pixelfmt);
	if (ret < 0)
		return ret;

	*addr = (void *)((uintptr_t)sceDmacplusLcdcGetBaseAddr() & ~0x40000000);

	switch (lcdc_pixelfmt) {
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA8888:
		*pixelformat = PSP_DISPLAY_PIXEL_FORMAT_8888;
		break;
	case SCE_DMACPLUS_LCDC_FORMAT_RGB565:
		*pixelformat = PSP_DISPLAY_PIXEL_FORMAT_565;
		break;
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA5551:
		*pixelformat = PSP_DISPLAY_PIXEL_FORMAT_5551;
		break;
	case SCE_DMACPLUS_LCDC_FORMAT_RGBA4444:
		*pixelformat = PSP_DISPLAY_PIXEL_FORMAT_4444;
		break;
	default:
		LOG("Unknown LCDC pixel format %d (addr %p, w %d, stride %d)\n",
		    lcdc_pixelfmt, *addr, *width, *stride);
		return UVC_ERR_LCDC_FORMAT_UNKNOWN;
	}

	return 0;
}

/*
 * At most this many frames per second are captured and sent (the display runs at
 * 60 Hz, so it is 60 / n vblanks per frame). Every skipped frame is conversion
 * and USB work the game gets back.
 */
#ifndef UVC_MAX_FPS
#define UVC_MAX_FPS		30
#endif
#define UVC_VBLANK_DIV		((UVC_MAX_FPS) >= 60 ? 1 : 60 / (UVC_MAX_FPS))

#define UVC_FRAME_PERIOD_US	(UVC_VBLANK_DIV * 16667u)

/* NOME: time per frame spent inside the DMA copies and inside the pure red/blue swap (reset on print) */
static unsigned int nd_dma_us, nd_swap_us;
/* NOME in-place path: frames done in place / frames that fell back (reset on print) */
static unsigned int nd_ip_frames, nd_ip_fb;
/* COP0 Count cycles per phase of the real in-place loop, summed per stats period */
static unsigned int nd_cy_load, nd_cy_alu, nd_cy_wb;
/* direct path: flips of the display address seen while a frame was being read (followed, not dropped),
 * frames restarted because of one before anything was sent, frames abandoned (mode change) */
static unsigned int nd_flips, nd_restarts, nd_torn;

struct stream_stats {
	unsigned int frames;
	unsigned int errors;
	unsigned int csc_us_total;
	unsigned int send_us_total;
};

static void note_convert_path(int vme)
{
	static int last = -1;

	if (vme != last) {
		LOG("convert path now: %s\n", vme ? "VME (Media Engine)" : "CPU");
		last = vme;
	}
}

#if UVC_VME || UVC_NOME
/*
 * Deep transmit queue. The old loop kept ONE chunk on the wire: submit, wait for its completion
 * callback, wake the thread, submit the next, so the bulk endpoint sat idle between all 17
 * transfers (about 3.6 ms per 15 KB chunk, ~4 MB/s, 87% of the frame time in the log). Now every
 * chunk has its own request and up to UVC_VQ_WINDOW of them are queued on the endpoint at once,
 * so the controller streams them back to back. The chunk buffers are the ME's own slots, which
 * are not reused until the frame has fully completed.
 */
#ifndef UVC_VQ_WINDOW
#define UVC_VQ_WINDOW		8
#endif
#define VQ_N		(2 * UVC_FRAME_CHUNKS)	/* one request per chunk, for each of the two slot sets */
static struct UsbbdDeviceRequest vq_req[VQ_N];
static volatile int vq_rc[VQ_N];
static volatile int vq_tx[VQ_N];
static volatile int vq_done[VQ_N];
static int vq_sub[VQ_N];	/* submitted and not yet seen complete */
static int vq_tail[2];	/* the frame sent from this slot set may still be on the wire */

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

/* Cancels everything queued (both slot sets) and waits until the bus driver has given every
 * submitted request back. */
static void vq_abort(int unused)
{
	int i, any = 0;

	(void)unused;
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
	for (i = 0; i < VQ_N; i++)
		vq_sub[i] = 0;
	vq_tail[0] = vq_tail[1] = 0;
	sceKernelClearEventFlag(uvc_frame_req_evflag, ~EVENT_FRAME_SENT);
}

/* 1 when the bus driver has given back every request submitted from slot set `set`. */
static int vq_set_idle(int set)
{
	int i;

	for (i = set * UVC_FRAME_CHUNKS; i < (set + 1) * UVC_FRAME_CHUNKS; i++)
		if (vq_sub[i] && !vq_done[i])
			return 0;
	return 1;
}

/* Waits for every request submitted from slot set `set`. 0 ok, 1 aborted, < 0 error. */
static int vq_wait_set(int set)
{
	int i, ret = 0;

	for (i = set * UVC_FRAME_CHUNKS; i < (set + 1) * UVC_FRAME_CHUNKS && ret == 0; i++)
		if (vq_sub[i])
			ret = vq_wait(i);
	for (i = set * UVC_FRAME_CHUNKS; i < (set + 1) * UVC_FRAME_CHUNKS; i++)
		vq_sub[i] = 0;
	vq_tail[set] = 0;
	sceKernelClearEventFlag(uvc_frame_req_evflag, ~EVENT_FRAME_SENT);
	return ret;
}
#endif

#if UVC_VME
static int convert_and_send_frame_yuy2_vme(int fid, u32 edaddr, int fbfmt, int pending,
					   unsigned int *csc_us, unsigned int *send_us)
{
	unsigned char *slots = vme_set_base(vpipe.set);
	int me_done = 0, finished = 0, kick_after = 0;
	int nsub = 0;
	int myset = vpipe.set;
	int vb = myset * UVC_FRAME_CHUNKS;	/* first request index of this slot set */
	int chunk;
	int ret;
	unsigned int t0 = sceKernelGetSystemTimeLow();
	unsigned int t1 = t0;
	PF_T(pf_h);

	/* the frame sent from this slot set two frames ago must be off the wire before it is overwritten */
	if (vq_tail[myset]) {
		PF_T(pf_t);

		ret = vq_wait_set(myset);
		PF_ADD(wait_sent, pf_t);
		if (ret != 0) {
			vq_abort(0);
			return ret < 0 ? ret : 0;
		}
	}
	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		vq_done[vb + chunk] = 0;
		vq_sub[vb + chunk] = 0;
	}

	if (!pending) {
		/* the one header of the frame's single payload: end of header, EOF, frame id */
		volatile u32 *h = (volatile u32 *)(0xA0000000u | ((uintptr_t)slots & 0x1fffffffu));
		u32 flags = UVC_STREAM_EOH | UVC_STREAM_EOF;

		if (fid)
			flags |= UVC_STREAM_FID;
		h[0] = UVC_PAYLOAD_HEADER_SIZE | (flags << 8);
		h[1] = 0;
		h[2] = 0;
	}

	if (!pending) {
		uvc_vme_start(edaddr, fbfmt, slots, UVC_FRAME_STRIDE);
		prefetch_kick();
	}
#if UVC_DEBUG
	{
		static unsigned int smp_n;

		/* one frame in 90 is sampled (the host spins during it, so that frame is late) */
		if (!pending && (++smp_n % 90) == 15)
			uvc_vme_sample();
	}
#endif
	PF_ADD(hdr, pf_h);
	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		struct UsbbdDeviceRequest *r = &vq_req[vb + chunk];
		PF_T(pf_w);

		if (!me_done && uvc_vme_wait_tiles((unsigned int)(chunk + 1) * (UVC_CHUNK_ROWS / 2), VME_TIMEOUT_US) < 0) {
			vq_abort(nsub);
			return UVC_ERR_VME;
		}
		PF_ADD(wait_tiles, pf_w);
		if (chunk == UVC_FRAME_CHUNKS - 1) {
			t1 = sceKernelGetSystemTimeLow();
			*csc_us += t1 - t0;
		}
		if (!run) {
			vq_abort(nsub);
			return UVC_ERR_STOPPED;
		}
#if UVC_PIPELINE
		/* ME finished this frame: start it on the next one right away, into the other slot set. Done BEFORE
		 * the wait for the USB window and the submit of this chunk: the ME sat idle for that wait (3 ms and
		 * more per frame) although its next frame was ready to start. */
		if (!me_done && uvc_vme_is_done())
			me_done = 1;
		/* Queue the next frame on the ME as soon as it is ready (prefetched, other slot set off the wire),
		 * without waiting for this frame to finish: the ME chains into it by itself. The prefetch copy
		 * of the frame after that goes into the buffer this frame's ME run is still reading, so it is only
		 * kicked once the ME has finished this one. */
		if (!finished && !vpipe.pending && (chunk >= 1 || me_done)) {
			u32 ned = 0;
			int nfmt = 0;
			int nset = vpipe.set ^ 1;
			unsigned char *nslots = vme_set_base(nset);

			if (!vq_set_idle(nset) && chunk == UVC_FRAME_CHUNKS - 1) {
				ret = vq_wait_set(nset);
				if (ret != 0) {
					vq_abort(nsub);
					return ret < 0 ? ret : 0;
				}
			}
			if (vq_set_idle(nset) && prefetch_try_take(&ned, &nfmt)) {
				volatile u32 *hh = (volatile u32 *)(0xA0000000u | ((uintptr_t)nslots & 0x1fffffffu));
				u32 fl = UVC_STREAM_EOH | UVC_STREAM_EOF;

				if (!fid)
					fl |= UVC_STREAM_FID;
				hh[0] = UVC_PAYLOAD_HEADER_SIZE | (fl << 8);
				hh[1] = 0;
				hh[2] = 0;
				uvc_vme_arm(ned, nfmt, nslots, UVC_FRAME_STRIDE);
				vpipe.set = nset;
				vpipe.pending = 1;
				kick_after = 1;
			}
		}
		if (kick_after && me_done) {
			prefetch_kick();
			kick_after = 0;
		}
#endif
		if (chunk >= UVC_VQ_WINDOW) {
			PF_T(pf_s);

			ret = vq_wait(vb + chunk - UVC_VQ_WINDOW);
			PF_ADD(wait_sent, pf_s);
			if (ret != 0) {
				vq_abort(nsub);
				return ret < 0 ? ret : 0;
			}
		}
		*r = (struct UsbbdDeviceRequest){
			.endpoint = &endpoints[1],
			.data = slots + (size_t)chunk * UVC_FRAME_STRIDE,
			.size = chunk == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE,
			.isControlRequest = 0,
			.onComplete = vq_on_complete,
			.transmitted = 0,
			.returnCode = 0,
			.next = NULL,
			.unused = NULL,
			.physicalAddress = NULL
		};
		{
			PF_T(pf_q);

			if (chunk == 0)
				video_wait_audio_quiet();
			PF_ADD(quiet, pf_q);
		}
		{
			PF_T(pf_r);

			ret = sceUsbbdReqSend(r);
			PF_ADD(reqsend, pf_r);
		}
		if (ret < 0) {
			vq_abort(nsub);
			return ret;
		}
		vq_sub[vb + chunk] = 1;
		vq_tail[myset] = 1;
		nsub++;
	}
	/*
	 * If the ME was already started on the next frame (into the other slot set) the tail of this frame
	 * stays on the wire and the next send_frame queues right behind it, with no idle gap and no wait for
	 * the next vblank. Otherwise the same slot set is reused next frame: wait now.
	 */
	if (!vpipe.pending) {
		PF_T(pf_f);

		ret = vq_wait_set(myset);
		if (ret != 0)
			vq_abort(0);
		PF_ADD(tail_sent, pf_f);
	}
	*send_us += sceKernelGetSystemTimeLow() - t1;
	if (!finished) {
		PF_T(pf_e);
		int fr = uvc_vme_finish(VME_TIMEOUT_US);

		PF_ADD(finish, pf_e);
		if (fr < 0)
			return UVC_ERR_VME;
	}
	if (kick_after)
		prefetch_kick();
	return ret < 0 ? ret : 0;
}
#endif

#if UVC_NOME
static unsigned char *nome_slots;
static SceUID nome_slots_blk = -1;
static int nome_set;

static unsigned char *nome_set_base(int i)
{
	return nome_slots + (size_t)i * VME_SET_SIZE;
}

static int nome_slots_alloc(void)
{
	static const int partitions[] = { PSP_MEMORY_PARTITION_USER };
	static const int types[] = { PSP_SMEM_High };
	unsigned int i, size = 2 * VME_SET_SIZE + 64;

	for (i = 0; i < sizeof(partitions) / sizeof(partitions[0]); i++) {
		SceUID blk = sceKernelAllocPartitionMemory(partitions[i], "uvc_nome", types[i], size, NULL);
		unsigned char *base;

		if (blk < 0) {
			LOG("nome slots alloc (%u bytes) failed: 0x%08X\n", size, blk);
			continue;
		}
		nome_slots_blk = blk;
		base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + 63) & ~(uintptr_t)63);
		memset(base, 0, 2 * VME_SET_SIZE);
		sceKernelDcacheWritebackInvalidateRange(base, 2 * VME_SET_SIZE);
		nome_slots = base;
		LOG("nome slots: 2 sets x %u bytes at %p\n", (unsigned int)VME_SET_SIZE, base);
		return 0;
	}
	return -1;
}

/*
 * DMA frame grab (NOME): one sceDmacMemcpy (DMAC driver; PSP_DOCS peripheral/DMAC-Overview) per chunk
 * copies the 8 source rows VRAM -> a 16 KB RAM buffer. The call sleeps the thread until the copy is
 * done (the game gets the CPU), wants 16-byte aligned addresses and sizes, does not snoop the D-cache
 * (so the buffer is invalidated afterwards), and costs ~36 us per call (34 calls per frame). The CPU then
 * swaps red/blue from cached RAM. Flip: output chunk c is made of source chunk 33 - c, read bottom row
 * first, so the DMA copies the 8 rows contiguously and the swap loop walks them in reverse.
 * Only user-partition memory (16 KB). Any failure returns NULL and that chunk is read from VRAM.
 */
int sceDmacMemcpy(void *dst, const void *src, SceSize n);

#define NDMA_MAX_STRIDE		512
#define NDMA_BUF_BYTES		(UVC_CHUNK_ROWS * NDMA_MAX_STRIDE * 4)

static SceUID nome_dma_blk = -1;
static unsigned char *nome_stage;
static int nome_dma_tried;
static int nd_bad;

static int nome_dma_init(void)
{
	unsigned int size = NDMA_BUF_BYTES + 64;
	SceUID blk;
	unsigned char *base;

	nome_dma_tried = 1;
	blk = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "uvc_ndma", PSP_SMEM_High, size, NULL);
	if (blk < 0) {
		LOG("nome dma alloc (%u bytes, user partition) failed: 0x%08X\n", size, (unsigned int)blk);
		return -1;
	}
	nome_dma_blk = blk;
	base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + 63) & ~(uintptr_t)63);
	memset(base, 0, NDMA_BUF_BYTES);
	sceKernelDcacheWritebackInvalidateRange(base, NDMA_BUF_BYTES);
	nome_stage = base;
	LOG("nome dma: buffer %p, %u bytes (sceDmacMemcpy per chunk)\n", base, (unsigned int)NDMA_BUF_BYTES);
	return 0;
}

static void nome_dma_free(void)
{
	if (nome_dma_blk < 0)
		return;
	nome_stage = NULL;
	sceKernelFreePartitionMemory(nome_dma_blk);
	nome_dma_blk = -1;
}

/* Per frame: allocate on first use, reset the failure flag. 0 = DMA path usable. */
static int nome_dma_begin(int stride_px, int bpp)
{
	if (!nome_dma_tried && nome_dma_init() < 0)
		return -1;
	if (!nome_stage || stride_px < UVC_FRAME_W || stride_px > NDMA_MAX_STRIDE)
		return -1;
	(void)bpp;
	nd_bad = 0;
	return 0;
}

/* Copies the source rows of output chunk c into the buffer; returns the buffer (row 0 = first source row
 * of the copied block) or NULL. The time spent in here is added to nd_dma_us. */
static const unsigned char *nome_dma_fetch(const void *fb, int stride_px, int bpp, int chunk)
{
	unsigned int t0 = sceKernelGetSystemTimeLow();
	u32 sb = (u32)stride_px * bpp, size = UVC_CHUNK_ROWS * sb;
#if UVC_FLIP_V
	int sc = UVC_FRAME_CHUNKS - 1 - chunk;
#else
	int sc = chunk;
#endif
	u32 src = ((u32)fb & 0x1fffffffu) + (u32)sc * size;
	int ret;

	if (nd_bad || (src & 15u) || (size & 63u))
		return NULL;
	ret = sceDmacMemcpy(nome_stage, (const void *)src, size);
	if (ret < 0) {
		LOG("nome dma: sceDmacMemcpy failed 0x%08X (chunk %d)\n", (unsigned int)ret, chunk);
		nd_bad = 1;
		return NULL;
	}
	sceKernelDcacheInvalidateRange(nome_stage, size);
	nd_dma_us += sceKernelGetSystemTimeLow() - t0;
	return nome_stage;
}

#if UVC_NOME_INPLACE
static void nip_free(void);
#endif

static void nome_slots_free(void)
{
	nome_dma_free();
#if UVC_NOME_INPLACE
	nip_free();
#endif
	if (nome_slots_blk >= 0)
		sceKernelFreePartitionMemory(nome_slots_blk);
	nome_slots_blk = -1;
	nome_slots = NULL;
}

#ifndef UVC_CPU_MHZ
#define UVC_CPU_MHZ	333
#endif
#ifndef UVC_BUS_MHZ
#define UVC_BUS_MHZ	166
#endif
/* Forces the clocks (a game may lower them after the plugin loaded); called every 256 frames. */
static int nome_clock_cpu, nome_clock_bus;
static void nome_clock_apply(void)
{
	int cpu = scePowerGetCpuClockFrequencyInt(), bus = scePowerGetBusClockFrequencyInt();

	if (cpu < UVC_CPU_MHZ || bus < UVC_BUS_MHZ) {
		int r = scePowerSetClockFrequency(UVC_CPU_MHZ, UVC_CPU_MHZ, UVC_BUS_MHZ);

		LOG("clock: cpu %d bus %d MHz -> set %d/%d: 0x%08X, now cpu %d bus %d\n", cpu, bus, UVC_CPU_MHZ,
		    UVC_BUS_MHZ, (unsigned int)r, scePowerGetCpuClockFrequencyInt(), scePowerGetBusClockFrequencyInt());
		cpu = scePowerGetCpuClockFrequencyInt();
		bus = scePowerGetBusClockFrequencyInt();
	}
	nome_clock_cpu = cpu;
	nome_clock_bus = bus;
}

#ifndef UVC_NOME_INPLACE
#define UVC_NOME_INPLACE	1
#endif
#ifndef UVC_NOME_DIRECT
#define UVC_NOME_DIRECT	1
#endif
#if UVC_NOME_INPLACE
/*
 * In-place path (NOME, 8888 frames that sit in VRAM). Memory traffic is what costs, not the ALU:
 * a cached CPU copy reads each source line, reads each destination line before writing it (store
 * miss) and writes it back. Here the DMACPlus Sc2Sc channel (0xBC8001C0, sample
 * me-dmacplus-drawing-transfer) copies the rows VRAM -> the USB slot itself, 16 bytes wide, one
 * linked item per row, flip included (row r of the output comes from source row H-1-r). The CPU only
 * swaps red/blue IN PLACE, a 64-byte line at a time: one read miss and one write-back per line, no
 * second buffer, no destination read.
 *
 * Layout: the DMA puts pixel j at word 4 + j (byte 16: 16-byte aligned, so the 16-byte width can be
 * used); the output pixel j must sit at word 3 + j (byte 12, behind the 12-byte UVC header). So the
 * loop is W[i-1] = swap(W[i]): the store is always one word behind the load and never overwrites an
 * unread word. A line's first store lands in the previous line, so a line is written back
 * (cache 0x1B, hit write-back-invalidate) after the next line has been processed. Lines are only
 * read once all their DMA bytes are in (chunk c is complete up to byte 16 + 15360 (c + 1), so lines
 * < 240 (c + 1)). The DMA of chunk c + 1 runs while the CPU swaps chunk c.
 * Request r (bytes [15360 r, 15360 (r + 1))) is final once line 240 (r + 1) is done, one chunk later.
 * Every line is written back and invalidated, so no line of the set is cached at the next frame; if
 * a CPU-converted frame was written into the set meanwhile, the set is flushed first.
 * Failure (channel busy/timeout): before any request was sent the frame falls back to the old path;
 * after that it is dropped. Three failures disable the path. Not run on hardware.
 */
#define NIP_CH			0xBC8001C0u	/* src, dst, next, ctrl, status */
#define NIP_PRE			16u
#define NIP_ITEM_STRIDE		32u
#define NIP_TIMEOUT_US		20000u
#define NIP_LINE_WORDS		16u
#define NIP_CHUNK_LINES		(UVC_CHUNK_DATA_SIZE / 64)
#define NIP_STREAM_WORDS	(UVC_FRAME_W * UVC_FRAME_H)
#define NIP_LAST_IN		(4u + NIP_STREAM_WORDS - 1u)
#define NIP_LINES		((NIP_LAST_IN / NIP_LINE_WORDS) + 1u)
#define NIP_CTRL(size)		((1U << 31) | (1U << 27) | (1U << 26) | (4U << 21) | (4U << 18) | (1U << 15) | (1U << 12) | (size))
#define NIP_DONE		0
#define NIP_FALLBACK		1
#define NIP_DROPPED		2
#if UVC_DEBUG
#define NIP_NOW()		sceKernelGetSystemTimeLow()
#else
#define NIP_NOW()		0u
#endif
_Static_assert((UVC_CHUNK_DATA_SIZE % 64) == 0, "chunk must be whole cache lines");
_Static_assert((UVC_FRAME_W * 4) % 16 == 0, "row must be a multiple of the DMA width");

static SceUID nip_blk = -1;
static volatile u32 *nip_items;
static u32 nip_items_phys;
static int nip_state;		/* 0 untried, 1 ready, -1 off */
static int nip_fail;
static int nip_clean[2];	/* set has no cached lines */

#define NIP_REG(i)	(*(volatile u32 *)(NIP_CH + (i) * 4u))

static int nip_init(void)
{
	unsigned int size = UVC_CHUNK_ROWS * NIP_ITEM_STRIDE + 64;
	SceUID blk;
	unsigned char *base;

	nip_state = -1;
	blk = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "uvc_nip", PSP_SMEM_High, size, NULL);
	if (blk < 0) {
		LOG("nome in-place: alloc (%u bytes, user partition) failed: 0x%08X\n", size, (unsigned int)blk);
		return -1;
	}
	nip_blk = blk;
	base = (unsigned char *)(((uintptr_t)sceKernelGetBlockHeadAddr(blk) + 63) & ~(uintptr_t)63);
	memset(base, 0, UVC_CHUNK_ROWS * NIP_ITEM_STRIDE);
	sceKernelDcacheWritebackInvalidateRange(base, UVC_CHUNK_ROWS * NIP_ITEM_STRIDE);
	nip_items_phys = (u32)(uintptr_t)base & 0x1fffffffu;
	nip_items = (volatile u32 *)(0xA0000000u | nip_items_phys);
	nip_state = 1;
	LOG("nome in-place: DMACPlus Sc2Sc items at 0x%08X, %u items per chunk\n", (unsigned int)nip_items_phys, (unsigned int)UVC_CHUNK_ROWS);
	return 0;
}

static void nip_free(void)
{
	if (nip_blk >= 0)
		sceKernelFreePartitionMemory(nip_blk);
	nip_blk = -1;
	nip_items = NULL;
	nip_state = 0;
}

static int nip_wait_idle(void)
{
	unsigned int t0;

	if (!NIP_REG(4))
		return 0;
	t0 = sceKernelGetSystemTimeLow();
	while (NIP_REG(4)) {
		if ((unsigned int)(sceKernelGetSystemTimeLow() - t0) > NIP_TIMEOUT_US)
			return -1;
	}
	return 0;
}

static void nip_kick(u32 fbphys, int stride_px, u32 dphys, int chunk)
{
	u32 ctrl = NIP_CTRL(UVC_FRAME_W * 4 / 16);
	int k;

	for (k = 0; k < UVC_CHUNK_ROWS; k++) {
		int row = chunk * UVC_CHUNK_ROWS + k;
#if UVC_FLIP_V
		int s = UVC_FRAME_H - 1 - row;
#else
		int s = row;
#endif
		volatile u32 *p = nip_items + k * (NIP_ITEM_STRIDE / 4);

		p[0] = fbphys + (u32)s * (u32)stride_px * 4u;
		p[1] = dphys + NIP_PRE + (u32)row * (UVC_FRAME_W * 4u);
		p[2] = k + 1 < UVC_CHUNK_ROWS ? nip_items_phys + (u32)(k + 1) * NIP_ITEM_STRIDE : 0;
		p[3] = ctrl;
		p[4] = 1;
	}
	__asm__ volatile("sync" ::: "memory");
	NIP_REG(0) = nip_items[0];
	NIP_REG(1) = nip_items[1];
	NIP_REG(2) = nip_items[2];
	NIP_REG(3) = nip_items[3];
	NIP_REG(4) = nip_items[4];
	__asm__ volatile("sync" ::: "memory");
}

/* 0xAABBGGRR -> 0xFFRRGGBB. wsbw is its own asm so the compiler can schedule the eight-word groups
 * (loads first, then wsbw/rotr/or, then stores) instead of running each word's chain back to back;
 * the isolated benchmark showed ~9.5 cycles per word for the old chained form, ~5 are possible. */
static inline u32 nip_wsbw(u32 x)
{
	u32 t;

	__asm__("wsbw %0, %1" : "=r"(t) : "r"(x));
	return t;
}

static inline u32 nip_rotr8(u32 x)
{
	u32 t;

	__asm__("rotr %0, %1, 8" : "=r"(t) : "r"(x));
	return t;
}

static inline u32 nip_sw(u32 x)
{
	return nip_rotr8(nip_wsbw(x)) | 0xFF000000u;
}

#if UVC_DEBUG
/* COP0 Count read; the per-phase sums nd_cy_* are declared with the other nd_ counters */
static inline unsigned int nip_cnt(void)
{
	unsigned int c;

	__asm__ volatile("mfc0 %0, $9" : "=r"(c) : : "memory");
	return c;
}
#endif

static inline void nip_wbinv(const void *p)
{
	__asm__ volatile("cache 0x1b, 0(%0)" : : "r"(p) : "memory");
}

static inline void nip_line(u32 *w, unsigned int L)
{
	unsigned int i = L * NIP_LINE_WORDS, e = i + NIP_LINE_WORDS - 1;

	if (i >= 4 && e <= NIP_LAST_IN) {
		const u32 *s = w + i;
		u32 *d = w + i - 1;
		int j;
#if UVC_DEBUG
		unsigned int c0 = nip_cnt(), c1 = c0, c2;
#endif

		for (j = 0; j < 16; j += 8) {
			u32 a0 = s[j], a1 = s[j + 1], a2 = s[j + 2], a3 = s[j + 3];
			u32 a4 = s[j + 4], a5 = s[j + 5], a6 = s[j + 6], a7 = s[j + 7];
#if UVC_DEBUG
			if (j == 0)
				c1 = nip_cnt();
#endif
			a0 = nip_wsbw(a0); a1 = nip_wsbw(a1); a2 = nip_wsbw(a2); a3 = nip_wsbw(a3);
			a4 = nip_wsbw(a4); a5 = nip_wsbw(a5); a6 = nip_wsbw(a6); a7 = nip_wsbw(a7);
			d[j] = nip_rotr8(a0) | 0xFF000000u;
			d[j + 1] = nip_rotr8(a1) | 0xFF000000u;
			d[j + 2] = nip_rotr8(a2) | 0xFF000000u;
			d[j + 3] = nip_rotr8(a3) | 0xFF000000u;
			d[j + 4] = nip_rotr8(a4) | 0xFF000000u;
			d[j + 5] = nip_rotr8(a5) | 0xFF000000u;
			d[j + 6] = nip_rotr8(a6) | 0xFF000000u;
			d[j + 7] = nip_rotr8(a7) | 0xFF000000u;
		}
#if UVC_DEBUG
		c2 = nip_cnt();
		if (L)
			nip_wbinv(w + (L - 1) * NIP_LINE_WORDS);
		nd_cy_load += c1 - c0;	/* first 8 loads: includes the line's read miss */
		nd_cy_alu += c2 - c1;	/* the rest: second 8 loads, all wsbw/rotr/or, all stores */
		nd_cy_wb += nip_cnt() - c2;
		return;
#endif
	} else {
		if (i < 4)
			i = 4;
		if (e > NIP_LAST_IN)
			e = NIP_LAST_IN;
		for (; i <= e; i++)
			w[i - 1] = nip_sw(w[i]);
	}
	if (L)
		nip_wbinv(w + (L - 1) * NIP_LINE_WORDS);
}

static int nip_eligible(const void *fb, int stride_px)
{
	u32 phys = (u32)(uintptr_t)fb & 0x1fffffffu;

	if (nip_state < 0)
		return 0;
	if (nip_state == 0 && nip_init() < 0)
		return 0;
	return phys >= 0x04000000u && phys < 0x04200000u && !(phys & 15u) &&
	       stride_px >= UVC_FRAME_W && stride_px <= 1024 && !(stride_px & 3);
}

static int nip_fail_frame(unsigned char *slots, int nsub, const char *what)
{
	LOG("nome in-place: %s (frame %s)\n", what, nsub ? "dropped" : "converted on the CPU");
	NIP_REG(4) = 0;
	__asm__ volatile("sync" ::: "memory");
	sceKernelDcacheWritebackInvalidateRange(slots, VME_SET_SIZE);
	if (++nip_fail >= 3 || NIP_REG(4)) {
		nip_state = -1;
		LOG("nome in-place: switched off\n");
	}
	if (nsub) {
		vq_abort(nsub);
		return NIP_DROPPED;
	}
	return NIP_FALLBACK;
}

#if UVC_NOME_INPLACE && UVC_DEBUG
/*
 * One-off micro-benchmarks on the idle slot set (no DMA, no USB on it), each over the same 130560 words
 * as a frame, to say what the 21 ms swap is made of. Printed once as "nome bench".
 */
static void nip_bench(const void *fb, int stride, unsigned char *buf, u32 fbphys, u32 dphys)
{
	u32 *w = (u32 *)buf;
	unsigned int n = NIP_STREAM_WORDS, i, p, L;
	unsigned int t_alu, t_rd, t_wr, t_wrflush, t_swap, t_noline, t_flush2, t_vram, t_dma;
	unsigned int t0;
	u32 acc = 0;
	volatile u32 sink;
	const u32 *v = (const u32 *)(((u32)(uintptr_t)fb & 0x1fffffffu) | 0x80000000u);
	int c;

	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	/* 1: byte swap on 16 KB that stays in the cache: pure ALU + load/store hits */
	t0 = sceKernelGetSystemTimeLow();
	for (p = 0; p < 32; p++)
		for (i = 0; i < 4096; i++)
			w[i] = nip_sw(w[i]);
	t_alu = sceKernelGetSystemTimeLow() - t0;
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	/* 2: read 522 KB cold (one miss per line) */
	t0 = sceKernelGetSystemTimeLow();
	for (i = 0; i < n; i++)
		acc += w[i];
	t_rd = sceKernelGetSystemTimeLow() - t0;
	sink = acc;
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	/* 3: write 522 KB cold (store miss reads the line), then the flush of the dirty lines */
	t0 = sceKernelGetSystemTimeLow();
	for (i = 0; i < n; i++)
		w[i] = i;
	t_wr = sceKernelGetSystemTimeLow() - t0;
	t0 = sceKernelGetSystemTimeLow();
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	t_wrflush = sceKernelGetSystemTimeLow() - t0;
	/* 4: the real in-place loop, cold lines, per-line cache 0x1B */
	t0 = sceKernelGetSystemTimeLow();
	for (L = 0; L < NIP_LINES; L++)
		nip_line(w, L);
	nip_wbinv(w + (NIP_LINES - 1) * NIP_LINE_WORDS);
	t_swap = sceKernelGetSystemTimeLow() - t0;
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	/* 5: the same swap without the per-line cache op, one range flush at the end */
	t0 = sceKernelGetSystemTimeLow();
	for (i = 4; i <= NIP_LAST_IN; i++)
		w[i - 1] = nip_sw(w[i]);
	t_noline = sceKernelGetSystemTimeLow() - t0;
	t0 = sceKernelGetSystemTimeLow();
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	t_flush2 = sceKernelGetSystemTimeLow() - t0;
	/* 6: read the framebuffer in VRAM through the cache (480 words per row) */
	t0 = sceKernelGetSystemTimeLow();
	for (i = 0; i < UVC_FRAME_H; i++) {
		const u32 *r = v + (size_t)i * stride;
		unsigned int j;

		for (j = 0; j < UVC_FRAME_W; j++)
			acc += r[j];
	}
	t_vram = sceKernelGetSystemTimeLow() - t0;
	sink = acc;
	(void)sink;
	/* 7: the whole frame DMA, chunk after chunk, CPU idle in a poll */
	t0 = sceKernelGetSystemTimeLow();
	for (c = 0; c < UVC_FRAME_CHUNKS; c++) {
		nip_kick(fbphys, stride, dphys, c);
		if (nip_wait_idle() < 0)
			break;
	}
	t_dma = sceKernelGetSystemTimeLow() - t0;
	sceKernelDcacheWritebackInvalidateRange(buf, VME_SET_SIZE);
	LOG("nome bench (cpu %d MHz, bus %d MHz, us per 130560 words): ALU-only(in cache) %u | read cold %u | write cold %u + flush %u | "
	    "in-place loop %u | plain swap %u + flush %u | VRAM read %u | DMA only %u\n",
	    nome_clock_cpu, nome_clock_bus, t_alu, t_rd, t_wr, t_wrflush, t_swap, t_noline, t_flush2, t_vram, t_dma);
}
#endif

static int nome_inplace_frame(int set, unsigned char *slots, u32 hdr0, const void *fbaddr, int stride,
			      unsigned int *csc_us, unsigned int *send_us)
{
	u32 fbphys = (u32)(uintptr_t)fbaddr & 0x1fffffffu;
	u32 dphys = (u32)(uintptr_t)slots & 0x1fffffffu;
	u32 *w = (u32 *)slots;
	int vb = set * UVC_FRAME_CHUNKS;
	int c, sent = 0, nsub = 0, ret;
	unsigned int L = 0;
	volatile u32 *uh = (volatile u32 *)(0xA0000000u | dphys);

#if UVC_DEBUG
	{
		static int bench_done;

		if (!bench_done && !vq_tail[set ^ 1]) {
			bench_done = 1;
			nip_wait_idle();
			nip_bench(fbaddr, stride, nome_set_base(set ^ 1), fbphys, (u32)(uintptr_t)nome_set_base(set ^ 1) & 0x1fffffffu);
			nip_clean[set ^ 1] = 0;
		}
	}
#endif
	if (nip_wait_idle() < 0) {
		LOG("nome in-place: channel status 0x%08X src 0x%08X dst 0x%08X ctrl 0x%08X\n", (unsigned int)NIP_REG(4),
		    (unsigned int)NIP_REG(0), (unsigned int)NIP_REG(1), (unsigned int)NIP_REG(3));
		return nip_fail_frame(slots, 0, "channel busy");
	}
	if (!nip_clean[set])
		sceKernelDcacheWritebackInvalidateRange(slots, VME_SET_SIZE);
	nip_clean[set] = 0;
	nip_wbinv(slots);
	uh[0] = hdr0;	/* header straight to RAM; the cached line only ever holds a fetched copy */
	uh[1] = 0;
	uh[2] = 0;
	__asm__ volatile("sync" ::: "memory");
	nip_kick(fbphys, stride, dphys, 0);

	for (c = 0; c < UVC_FRAME_CHUNKS; c++) {
		unsigned int lim, tw = NIP_NOW(), tw0 = tw, ts;
		int fin;

		if (nip_wait_idle() < 0)
			return nip_fail_frame(slots, nsub, "DMA timeout");
		ts = NIP_NOW();
		nd_dma_us += ts - tw;
		if (c + 1 < UVC_FRAME_CHUNKS) {
			nip_kick(fbphys, stride, dphys, c + 1);
			lim = NIP_CHUNK_LINES * (unsigned int)(c + 1);
		} else {
			lim = NIP_LINES;
		}
		for (; L < lim; L++)
			nip_line(w, L);
		if (c + 1 == UVC_FRAME_CHUNKS)
			nip_wbinv(w + (lim - 1) * NIP_LINE_WORDS);
		tw = NIP_NOW();
		nd_swap_us += tw - ts;
		*csc_us += tw - tw0;
		fin = c + 1 == UVC_FRAME_CHUNKS ? UVC_FRAME_CHUNKS : c;
		while (sent < fin) {
			struct UsbbdDeviceRequest *r = &vq_req[vb + sent];

			if (!run) {
				vq_abort(nsub);
				return UVC_ERR_STOPPED;
			}
			if (sent >= UVC_VQ_WINDOW) {
				unsigned int tq = sceKernelGetSystemTimeLow();

				ret = vq_wait(vb + sent - UVC_VQ_WINDOW);
				*send_us += sceKernelGetSystemTimeLow() - tq;
				if (ret != 0) {
					vq_abort(nsub);
					return ret < 0 ? ret : NIP_DROPPED;
				}
			}
			*r = (struct UsbbdDeviceRequest){
				.endpoint = &endpoints[1],
				.data = slots + (size_t)sent * UVC_FRAME_STRIDE,
				.size = sent == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE,
				.isControlRequest = 0,
				.onComplete = vq_on_complete,
				.transmitted = 0,
				.returnCode = 0,
				.next = NULL,
				.unused = NULL,
				.physicalAddress = NULL
			};
			if (sent == 0)
				video_wait_audio_quiet();
			ret = sceUsbbdReqSend(r);
			if (ret < 0) {
				vq_abort(nsub);
				return ret;
			}
			vq_sub[vb + sent] = 1;
			vq_tail[set] = 1;
			nsub++;
			sent++;
		}
	}
	nip_clean[set] = 1;
	nip_fail = 0;
	nd_ip_frames++;
	return NIP_DONE;
}
#endif /* UVC_NOME_INPLACE */

#if UVC_NOME_INPLACE && UVC_NOME_DIRECT
/*
 * Direct path (NOME, 8888 frames in VRAM): no DMA, no staging. The logs showed the first load of every
 * line of the DMA'd slot costing 210-280 cycles against 55-70 on an idle bus: main RAM is the path the
 * game's GE and CPU are hammering. VRAM is on a different path (hardware notes, "the bus"), so the CPU
 * reads the framebuffer in VRAM itself, line by line (one VRAM miss per 16 pixels), and writes the
 * swapped pixels straight into the USB slot. The destination is never read: each output line is
 * claimed with cache 0x18 (create dirty exclusive, ~6 cycles, no fetch), filled completely and written
 * back with 0x1B. Nothing touches the DMACPlus channel, so a game that uses it can't break the stream.
 *
 * The pixel stream starts at byte 12, so source line g (16 pixels, always inside one source row)
 * fills words 3..15 of output line g and words 0..2 of line g + 1. Line 0 also holds the header (words
 * 0..2 written by the CPU after the claim); the last line (8160) holds 3 pixels and 13 words of
 * garbage behind the frame, which are never sent. Request r ends in output line 240 (r + 1) - 1, so it
 * is queued as soon as that line is written back; request 33 also needs line 8160.
 * The per-line work (claim, load, swap, store, write-back) is src/swap_asm.S, one call per source row.
 * Not run on hardware.
 */
static inline void nd_cde(void *p)
{
	__asm__ volatile("cache 0x18, 0(%0)" : : "r"(p) : "memory");
}

/*
 * src/swap_asm.S: the swap loop, hand written in assembly (not compiled). Processes nlines 64-byte lines: for each,
 * claims the next dst line (cache 0x18), reads the 16 source pixels, stores the 0xFFRRGGBB words at byte 12 of the dst
 * line (the stream starts 12 bytes into the slot) and writes the dst line back (cache 0x1B). src and line0 are
 * 64-byte aligned. In the debug build cy[0..2] receive the Count ticks of: claim + first half-line loads, rest of
 * the line, write-back. The caller does the flip check, the USB submits and the header.
 */
extern void uvc_swap_lines(const u32 *src, u32 *line0, unsigned int nlines, unsigned int *cy);

static int nd_eligible(const void *fb, int stride_px)
{
	u32 phys = (u32)(uintptr_t)fb & 0x1fffffffu;

	return phys >= 0x04000000u && phys < 0x04200000u && !(phys & 63u) &&
	       stride_px >= UVC_FRAME_W && stride_px <= 1024 && !(stride_px & 15);
}

static int nd_submit(int set, int r, unsigned char *slots, int *nsub, unsigned int *send_us)
{
	int vb = set * UVC_FRAME_CHUNKS, ret;
	struct UsbbdDeviceRequest *rq = &vq_req[vb + r];

	if (!run) {
		vq_abort(*nsub);
		return UVC_ERR_STOPPED;
	}
	if (r >= UVC_VQ_WINDOW) {
		unsigned int tq = sceKernelGetSystemTimeLow();

		ret = vq_wait(vb + r - UVC_VQ_WINDOW);
		*send_us += sceKernelGetSystemTimeLow() - tq;
		if (ret != 0) {
			vq_abort(*nsub);
			return ret < 0 ? ret : NIP_DROPPED;
		}
	}
	*rq = (struct UsbbdDeviceRequest){
		.endpoint = &endpoints[1],
		.data = slots + (size_t)r * UVC_FRAME_STRIDE,
		.size = r == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE,
		.isControlRequest = 0,
		.onComplete = vq_on_complete,
		.transmitted = 0,
		.returnCode = 0,
		.next = NULL,
		.unused = NULL,
		.physicalAddress = NULL
	};
	if (r == 0)
		video_wait_audio_quiet();
	ret = sceUsbbdReqSend(rq);
	if (ret < 0) {
		vq_abort(*nsub);
		return ret;
	}
	vq_sub[vb + r] = 1;
	vq_tail[set] = 1;
	(*nsub)++;
	return 0;
}

static int nome_direct_frame(int set, unsigned char *slots, u32 hdr0, const void *fbaddr, int stride,
			     unsigned int *csc_us, unsigned int *send_us)
{
	const u32 *src = (const u32 *)(((u32)(uintptr_t)fbaddr & 0x1fffffffu) | 0x80000000u);
	u32 *w = (u32 *)slots;
	const unsigned int lines = (UVC_FRAME_W * UVC_FRAME_H) / 16;
	const unsigned int per_row = UVC_FRAME_W / 16;
	unsigned int g, row, t0 = NIP_NOW(), tsend0 = *send_us;
	int nsub = 0, ret, r = 0, restarts = 0;
	u32 phys = (u32)(uintptr_t)fbaddr & 0x1fffffffu;

	nd_cde(w);
	w[0] = hdr0;
	w[1] = 0;
	w[2] = 0;
	for (row = 0; row < UVC_FRAME_H; row++) {
#if UVC_FLIP_V
		unsigned int sr = UVC_FRAME_H - 1 - row;
#else
		unsigned int sr = row;
#endif
		/* one source row = per_row lines; line g = row * per_row + k fills dst line g (see uvc_swap_lines) */
#if UVC_DEBUG
		unsigned int cy[3] = { 0, 0, 0 };

		uvc_swap_lines(src + (size_t)sr * (unsigned int)stride, w + (size_t)row * per_row * 16, per_row, cy);
		nd_cy_load += cy[0];	/* claim + first half-line loads: the VRAM miss */
		nd_cy_alu += cy[1];
		nd_cy_wb += cy[2];
#else
		uvc_swap_lines(src + (size_t)sr * (unsigned int)stride, w + (size_t)row * per_row * 16, per_row, NULL);
#endif
		g = (row + 1) * per_row;	/* lines done once this row is */
		/*
		 * Follow the display. The row just read is only trusted if the display address is still the one
		 * the row was read from: the game redraws the buffer it has just flipped away from, so a row
		 * read after a flip may be half redrawn (the black bars and mixed bands of the captures).
		 * Dropping the whole frame instead (the previous build) lost almost every frame of a game that
		 * flips every vblank once the read, preempted by the game at the lower thread priority, spanned
		 * a vblank. On a flip the new front buffer is a complete frame and stays one for at least a
		 * frame period, so: before anything was queued, start the frame over from it; afterwards,
		 * re-read this row from it (a seam between two consecutive frames, like any unsynchronised
		 * capture, but never garbage). The check comes before the row's request can be queued.
		 */
		{
			u32 now = (u32)(uintptr_t)sceDmacplusLcdcGetBaseAddr() & 0x1fffffffu;

			if (now != phys) {
				int fw = 0, fs = 0, ff = -1;

				/* a flip that also changed the mode would make the new buffer unreadable the same way */
				if (sceDmacplusLcdcGetFormat(&fw, &fs, &ff) < 0 || ff != SCE_DMACPLUS_LCDC_FORMAT_RGBA8888 ||
				    fs != stride || !nd_eligible((const void *)(uintptr_t)now, fs))
					goto torn;
				phys = now;
				src = (const u32 *)(now | 0x80000000u);
				nd_flips++;
				if (nsub == 0 && restarts < 2) {
					restarts++;
					nd_restarts++;
					nd_cde(w);
					w[0] = hdr0;
					w[1] = 0;
					w[2] = 0;
					row = (unsigned int)-1;	/* the loop's row++ lands on row 0 */
				} else {
					row--;	/* the loop's row++ lands on this row again */
				}
				continue;
			}
		}
		/* Never sleep while the framebuffer is being read. The first UVC_VQ_WINDOW requests are queued
		 * as they complete (that never waits), the rest after the read. */
		if (r < UVC_FRAME_CHUNKS - 1 && g == NIP_CHUNK_LINES * (unsigned int)(r + 1)) {
			if (r < UVC_VQ_WINDOW) {
				ret = nd_submit(set, r, slots, &nsub, send_us);
				if (ret != 0)
					return ret;
			}
			r++;
		}
	}
	nip_wbinv(w + lines * 16);
	{
		int q;

		for (q = r < UVC_VQ_WINDOW ? r : UVC_VQ_WINDOW; q <= r; q++) {
			ret = nd_submit(set, q, slots, &nsub, send_us);
			if (ret != 0)
				return ret;
		}
	}
	nd_swap_us += NIP_NOW() - t0 - (*send_us - tsend0);
	*csc_us += NIP_NOW() - t0 - (*send_us - tsend0);
	nip_clean[set] = 1;
	nd_ip_frames++;
	return NIP_DONE;
torn:
	/* the display mode changed under the read: the frame is not sent */
	nip_wbinv(w + lines * 16);
	vq_abort(nsub);
	nip_clean[set] = 1;
	nd_torn++;
	return NIP_DROPPED;
}

/*
 * HOME menu: impose shows it from its own 5551 buffer in main RAM (display layer 0), not from VRAM.
 * That buffer is not read at all. The last captured frame (the other slot set) is sent again at a low
 * rate, so the host's stream stays alive without any DMA copy or conversion while the menu is up.
 */
#define NOME_HOLD_DELAY_US	100000

static int nome_hold_frame(u32 hdr0, unsigned int *send_us)
{
	int set = nome_set ^ 1;
	unsigned char *slots = nome_set_base(set);
	int vb = set * UVC_FRAME_CHUNKS, r, nsub = 0, ret;
	u32 *h = (u32 *)slots;

	sceKernelDelayThread(NOME_HOLD_DELAY_US);
	if (!run)
		return UVC_ERR_STOPPED;
	if (vq_tail[set]) {
		ret = vq_wait_set(set);
		if (ret != 0) {
			vq_abort(0);
			return ret < 0 ? ret : 0;
		}
	}
	for (r = 0; r < UVC_FRAME_CHUNKS; r++) {
		vq_done[vb + r] = 0;
		vq_sub[vb + r] = 0;
	}
	h[0] = hdr0;
	h[1] = 0;
	h[2] = 0;
	sceKernelDcacheWritebackInvalidateRange(slots, 64);
	for (r = 0; r < UVC_FRAME_CHUNKS; r++) {
		ret = nd_submit(set, r, slots, &nsub, send_us);
		if (ret != 0)
			return ret == NIP_DROPPED ? 0 : ret;
	}
	return 0;
}
#endif /* UVC_NOME_DIRECT */

/*
 * CPU conversion into the slot set: chunk c's pixels go to slots + 12 + c * STRIDE (one contiguous
 * stream behind the single 12-byte header), request r covers [r * STRIDE, (r + 1) * STRIDE) and is
 * queued as soon as chunk r is converted. The frame's tail stays on the wire while the next frame is
 * converted into the other set; a set is only waited for when it is about to be overwritten.
 */
static int convert_and_send_frame_yuy2_nome(int fid, void *fbaddr, int fbstride, int fbpixelformat,
					    unsigned int *csc_us, unsigned int *send_us)
{
	int set = nome_set;
	unsigned char *slots = nome_set_base(set);
	int vb = set * UVC_FRAME_CHUNKS;
	int bpp, chunk, nsub = 0, ret;
	static unsigned int clk_n;
	u32 *h = (u32 *)slots;
	u32 flags = UVC_STREAM_EOH | UVC_STREAM_EOF;
	unsigned int t0 = sceKernelGetSystemTimeLow();
	int dma_ok = 0;

#if UVC_NOME_INPLACE && UVC_NOME_DIRECT
	/* scanout outside VRAM = the system's own screen (HOME menu): see nome_hold_frame */
	{
		u32 phys = (u32)(uintptr_t)fbaddr & 0x1fffffffu;
		static int held;
		int hold = phys < 0x04000000u || phys >= 0x04200000u;

		if (hold != held) {
			held = hold;
			LOG("nome: scanout %p fmt %d: %s\n", fbaddr, fbpixelformat,
			    hold ? "not VRAM, repeating the last frame" : "VRAM again, capturing");
		}
		if (hold)
			return nome_hold_frame(UVC_PAYLOAD_HEADER_SIZE |
					       ((UVC_STREAM_EOH | UVC_STREAM_EOF | (fid ? UVC_STREAM_FID : 0)) << 8),
					       send_us);
	}
#endif
	if (!(clk_n++ & 255))
		nome_clock_apply();
	switch (fbpixelformat) {
	case PSP_DISPLAY_PIXEL_FORMAT_8888:
		bpp = 4;
		break;
	case PSP_DISPLAY_PIXEL_FORMAT_565:
	case PSP_DISPLAY_PIXEL_FORMAT_5551:
	case PSP_DISPLAY_PIXEL_FORMAT_4444:
		bpp = 2;
		break;
	default:
		return UVC_ERR_PIXEL_FORMAT_UNKNOWN;
	}

	dma_ok = nome_dma_begin(fbstride, bpp) == 0;

	if (vq_tail[set]) {
		unsigned int tw = sceKernelGetSystemTimeLow();

		ret = vq_wait_set(set);
		*send_us += sceKernelGetSystemTimeLow() - tw;
		if (ret != 0) {
			vq_abort(0);
			return ret < 0 ? ret : 0;
		}
	}
	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		vq_done[vb + chunk] = 0;
		vq_sub[vb + chunk] = 0;
	}
	if (fid)
		flags |= UVC_STREAM_FID;
#if UVC_NOME_INPLACE && UVC_NOME_DIRECT
	if (fbpixelformat == PSP_DISPLAY_PIXEL_FORMAT_8888 && nd_eligible(fbaddr, fbstride)) {
		ret = nome_direct_frame(set, slots, UVC_PAYLOAD_HEADER_SIZE | (flags << 8), fbaddr, fbstride, csc_us,
					send_us);
		if (ret == NIP_DONE)
			nome_set ^= 1;
		return ret == NIP_DROPPED ? 0 : ret;
	}
#endif
#if UVC_NOME_INPLACE
	if (fbpixelformat == PSP_DISPLAY_PIXEL_FORMAT_8888 && nip_eligible(fbaddr, fbstride)) {
		ret = nome_inplace_frame(set, slots, UVC_PAYLOAD_HEADER_SIZE | (flags << 8), fbaddr, fbstride,
					 csc_us, send_us);
		if (ret != NIP_FALLBACK) {
			if (ret == NIP_DONE)
				nome_set ^= 1;
			return ret == NIP_DROPPED ? 0 : ret;
		}
		nd_ip_fb++;
	}
	nip_clean[set] = 0;	/* the CPU path below leaves lines of this set in the cache */
#endif
	h[0] = UVC_PAYLOAD_HEADER_SIZE | (flags << 8);
	h[1] = 0;
	h[2] = 0;

	for (chunk = 0; chunk < UVC_FRAME_CHUNKS; chunk++) {
		struct UsbbdDeviceRequest *r = &vq_req[vb + chunk];
		const unsigned char *src = (const unsigned char *)fbaddr +
			(size_t)chunk * UVC_CHUNK_ROWS * fbstride * bpp;
		unsigned char *dst = slots + (size_t)chunk * UVC_FRAME_STRIDE + UVC_PAYLOAD_HEADER_SIZE;
		unsigned int tc0 = sceKernelGetSystemTimeLow();
		const unsigned char *stage;

		stage = dma_ok ? nome_dma_fetch(fbaddr, fbstride, bpp, chunk) : NULL;
		if (stage) {
			/* the chunk's source rows are in cached RAM (pitch fbstride); swap them, flipped */
			unsigned int ts0 = sceKernelGetSystemTimeLow();
			int k;

			for (k = 0; k < UVC_CHUNK_ROWS; k++) {
#if UVC_FLIP_V
				const unsigned char *rsrc = stage + (size_t)(UVC_CHUNK_ROWS - 1 - k) * fbstride * bpp;
#else
				const unsigned char *rsrc = stage + (size_t)k * fbstride * bpp;
#endif
				unsigned char *rdst = dst + (size_t)k * UVC_FRAME_W * 4;

				switch (fbpixelformat) {
				case PSP_DISPLAY_PIXEL_FORMAT_8888:
					r8g8b8a8_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				case PSP_DISPLAY_PIXEL_FORMAT_565:
					r5g6b5_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				case PSP_DISPLAY_PIXEL_FORMAT_5551:
					r5g5b5a1_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				default:
					r4g4b4a4_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				}
			}
			nd_swap_us += sceKernelGetSystemTimeLow() - ts0;
		} else {
#if UVC_FLIP_V
		/* vertical flip: output row k of this chunk is source row (H - 1 - (chunk * ROWS + k)); the copy is
		 * per row anyway, so reversing the row order costs nothing */
		{
			int k;

			for (k = 0; k < UVC_CHUNK_ROWS; k++) {
				const unsigned char *rsrc = (const unsigned char *)fbaddr +
					(size_t)(UVC_FRAME_H - 1 - (chunk * UVC_CHUNK_ROWS + k)) * fbstride * bpp;
				unsigned char *rdst = dst + (size_t)k * UVC_FRAME_W * 4;

				switch (fbpixelformat) {
				case PSP_DISPLAY_PIXEL_FORMAT_8888:
					r8g8b8a8_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				case PSP_DISPLAY_PIXEL_FORMAT_565:
					r5g6b5_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				case PSP_DISPLAY_PIXEL_FORMAT_5551:
					r5g5b5a1_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				default:
					r4g4b4a4_to_bgrx(rsrc, rdst, fbstride, UVC_FRAME_W, 1);
					break;
				}
			}
		}
#else
		switch (fbpixelformat) {
		case PSP_DISPLAY_PIXEL_FORMAT_8888:
			r8g8b8a8_to_bgrx(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		case PSP_DISPLAY_PIXEL_FORMAT_565:
			r5g6b5_to_bgrx(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		case PSP_DISPLAY_PIXEL_FORMAT_5551:
			r5g5b5a1_to_bgrx(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		default:
			r4g4b4a4_to_bgrx(src, dst, fbstride, UVC_FRAME_W, UVC_CHUNK_ROWS);
			break;
		}
#endif
		}
		sceKernelDcacheWritebackRange(slots + (size_t)chunk * UVC_FRAME_STRIDE,
					      UVC_FRAME_STRIDE + UVC_PAYLOAD_HEADER_SIZE);
		*csc_us += sceKernelGetSystemTimeLow() - tc0;	/* pure conversion + writeback, no waits */
		if (!run) {
			vq_abort(nsub);
			return UVC_ERR_STOPPED;
		}
		if (chunk >= UVC_VQ_WINDOW) {
			unsigned int tw = sceKernelGetSystemTimeLow();

			ret = vq_wait(vb + chunk - UVC_VQ_WINDOW);
			*send_us += sceKernelGetSystemTimeLow() - tw;	/* time blocked on USB */
			if (ret != 0) {
				vq_abort(nsub);
				return ret < 0 ? ret : 0;
			}
		}
		*r = (struct UsbbdDeviceRequest){
			.endpoint = &endpoints[1],
			.data = slots + (size_t)chunk * UVC_FRAME_STRIDE,
			.size = chunk == UVC_FRAME_CHUNKS - 1 ? UVC_CHUNK_SIZE : UVC_FRAME_STRIDE,
			.isControlRequest = 0,
			.onComplete = vq_on_complete,
			.transmitted = 0,
			.returnCode = 0,
			.next = NULL,
			.unused = NULL,
			.physicalAddress = NULL
		};
		if (chunk == 0)
			video_wait_audio_quiet();
		ret = sceUsbbdReqSend(r);
		if (ret < 0) {
			vq_abort(nsub);
			return ret;
		}
		vq_sub[vb + chunk] = 1;
		vq_tail[set] = 1;
		nsub++;
	}
	(void)t0;
	nome_set ^= 1;
	return 0;
}
#endif

static int send_frame(struct stream_stats *stats)
{
	static int fid = 0;
#if UVC_DEBUG
	static int last_w = -1, last_stride = -1, last_fmt = -1;
#endif

	int ret;
	void *fbaddr = NULL;
	int fbwidth = 0;
	int fbstride = 0;
	int fbpixelformat = 0;
	unsigned int csc_us = 0, send_us = 0;
	PF_T(pf_frame);
	PF_T(pf_disp);

	ret = get_display_params_lcdc(&fbaddr, &fbpixelformat, &fbwidth, &fbstride);
	PF_ADD(display, pf_disp);
	if (ret < 0)
		return ret;

	/* The scanout address flips between the game's two buffers every frame;
	 * only a change of geometry or format is worth a log line. */
#if UVC_DEBUG
	if (fbwidth != last_w || fbstride != last_stride || fbpixelformat != last_fmt) {
		LOG("Display mode: addr %p, w %d, stride %d, pixel format %d\n",
		    fbaddr, fbwidth, fbstride, fbpixelformat);
		last_w = fbwidth;
		last_stride = fbstride;
		last_fmt = fbpixelformat;
	}
#endif

	switch (uvc_probe_control_setting.bFormatIndex) {
	case FORMAT_INDEX_UNCOMPRESSED_YUY2:
#if UVC_VME
		if (vme_ok && vpipe.pending) {
			/* the previous send_frame already started the ME on this frame */
			vpipe.pending = 0;
			uvc_vme_advance();
			ret = convert_and_send_frame_yuy2_vme(fid, 0, 0, 1, &csc_us, &send_us);
			if (ret != UVC_ERR_VME) {
				note_convert_path(1);
				break;
			}
			vme_ok = 0;
			LOG("VME conversion failed, converting on the CPU from now on\n");
		}
		if (vme_ok) {
			u32 phys = (u32)(uintptr_t)fbaddr & 0x1fffffffu;
			int fmt_ok = vme_frame_geom_ok(phys, fbpixelformat, fbstride);
			u32 ed = 0;

			if (fmt_ok && !prefetch_take(fbpixelformat, fbstride, &ed) &&
				vme_frame_copy_sync(fbaddr, fbstride, fbpixelformat, &ed) < 0) {
				vme_ok = 0;
				fmt_ok = 0;
				LOG("VME frame transfer failed, converting on the CPU from now on\n");
			}
			if (fmt_ok) {
				ret = convert_and_send_frame_yuy2_vme(fid, ed, fbpixelformat, 0, &csc_us, &send_us);
				if (ret != UVC_ERR_VME) {
					note_convert_path(1);
					break;
				}
				vme_ok = 0;
				LOG("VME conversion failed, converting on the CPU from now on\n");
			}
		}
#endif
		note_convert_path(0);
#if UVC_NOME
		ret = convert_and_send_frame_yuy2_nome(fid, fbaddr, fbstride, fbpixelformat,
						       &csc_us, &send_us);
#else
		ret = convert_and_send_frame_yuy2(fid, fbaddr, fbstride, fbpixelformat,
						  &csc_us, &send_us);
#endif
		break;
	default:
		LOG("Unsupported negotiated format index %d\n",
		    uvc_probe_control_setting.bFormatIndex);
		return -1;
	}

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
	int tx_buf_allocated;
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

#if UVC_AUDIO
	/* Hooks first: no game thread may enter our code once the ring is going.
	 * Then the audio thread, before the USB driver and the memory under it. */
	if (st->audio_hooked) {
		audio_capture_shutdown();
		LOG("audio capture shut down\n");
	}
	if (st->audio_started)
		audio_usb_stop();
#endif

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
#if UVC_VME
	if (vme_slots) {
		prefetch_stop();
		uvc_vme_shutdown();
		vme_ok = 0;
		vme_slots_free();
	}
#endif
#if UVC_NOME
	nome_slots_free();
#endif
	if (st->tx_buf_allocated)
		tx_buf_free();
	if (st->evflag_created) {
		ret = uvc_frame_req_fini();
		LOG("event flag delete: 0x%08X\n", ret);
	}
	memset(st, 0, sizeof(*st));
}

#if UVC_AUDIO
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
#endif

static int uvc_run(struct uvc_state *st)
{
	struct stream_stats stats = {0};
	unsigned int last_frame_t0 = 0;	/* frame pacing, not debug-only */
#if UVC_DEBUG
	unsigned int stats_t0;
#endif
	unsigned int vblank_count = 0;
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
	LOGNOW("uvc_run: memory logged, allocating tx buffers\n");
	ret = tx_buf_alloc();
	if (ret < 0)
		return ret;
	st->tx_buf_allocated = 1;
	LOGNOW("uvc_run: tx buffers allocated\n");
#if UVC_NOME
	if (nome_slots_alloc() < 0)
		return -1;
	nome_set = 0;
#endif
#if UVC_VME
	if (vme_slots_alloc() == 0) {
		int vret;

		LOGNOW("uvc_run: vme slots at %p, starting the ME\n", vme_slots);
		vret = uvc_vme_init();

		vme_ok = (vret == 0);
		LOGNOW("vme init: %d\n", vret);
		if (vme_ok)
			prefetch_start();
	}
#endif

#if UVC_AUDIO
	log_flush();	/* everything so far on disk before the audio setup */
	ret = audio_usb_start();
	if (ret < 0)
		LOG("audio: could not start the audio thread: 0x%08X; no audio\n", ret);
	else
		st->audio_started = 1;
#if UVC_AUDIO_HOOKS
	/* Not fatal: without the hooks the stream carries silence. */
	ret = audio_capture_init(audio_ring_mem);
	if (ret < 0)
		LOG("audio: capture unavailable (%d); the audio stream will be silent\n", ret);
	st->audio_hooked = 1;
#else
	LOG("audio: built without capture hooks (UVC_AUDIO_HOOKS=0); the audio stream is silent\n");
#endif
#endif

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
		int skip_vblank = 0;
		PF_T(pf_v);

#if UVC_VBLANK_DIV > 1
		/* A frame that already took a full frame period is sent at once: waiting for two more
		 * vblanks after it only added idle time (about 25 to 45 ms per frame at 7 fps). */
		if (stream && last_frame_t0 &&
		    (unsigned int)(sceKernelGetSystemTimeLow() - last_frame_t0) >= UVC_FRAME_PERIOD_US) {
			skip_vblank = 1;
			vblank_count = UVC_VBLANK_DIV - 1;
		}
#endif
#if UVC_VME
		/* the next frame was captured and converted by the previous send_frame: waiting for a vblank
		 * now would only leave the USB idle (17 ms per frame in the 01:42 log) */
		if (stream && vme_ok && vpipe.pending)
			skip_vblank = 1;
#endif
		if (!skip_vblank)
			sceDisplayWaitVblankStart();
		PF_ADD(vblank, pf_v);
		if (!run)
			break;

		usb_state = sceUsbGetState();
		if (usb_state != last_usb_state) {
			LOG("USB state 0x%03X -> 0x%03X\n", last_usb_state, usb_state);
			last_usb_state = usb_state;
		}

#if UVC_AUDIO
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
#endif

		if ((usb_state & PSP_USB_STATUS_CONNECTION_ESTABLISHED) && stream
#if UVC_VBLANK_DIV > 1
		    && ++vblank_count >= UVC_VBLANK_DIV
#endif
		    ) {
#if UVC_VBLANK_DIV > 1
			vblank_count = 0;
#endif
			last_frame_t0 = sceKernelGetSystemTimeLow() | 1u;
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
				LOG("  nome: cpu %d MHz bus %d MHz; DMA %uus, swap %uus (per frame); fast path %u frames, fell back %u, flips followed %u (restarted %u), dropped (mode change) %u\n",
				    nome_clock_cpu, nome_clock_bus, nd_dma_us / n, nd_swap_us / n, nd_ip_frames, nd_ip_fb,
				    nd_flips, nd_restarts, nd_torn);
				nd_flips = nd_restarts = nd_torn = 0;
				if (nd_ip_frames) {
					LOG("  nome loop (COP0 count per frame): first 8 loads %u, rest of line %u, write-back %u; count per us %u\n",
					    nd_cy_load / nd_ip_frames, nd_cy_alu / nd_ip_frames, nd_cy_wb / nd_ip_frames,
					    (nd_cy_load + nd_cy_alu + nd_cy_wb) / (nd_swap_us ? nd_swap_us : 1));
				}
				nd_dma_us = nd_swap_us = 0;
				nd_cy_load = nd_cy_alu = nd_cy_wb = 0;
				nd_ip_frames = nd_ip_fb = 0;
				{
					unsigned int wall = (unsigned int)(sceKernelGetSystemTimeLow() - stats_t0);
					unsigned int iv = wall / n;
					unsigned int fr = hprof.frame / n, vb = hprof.vblank / n;

					unsigned int acc = (hprof.display + hprof.copy + hprof.hdr + hprof.wait_tiles + hprof.wait_sent +
							    hprof.quiet + hprof.reqsend + hprof.tail_sent + hprof.finish) / n;

					LOG("Host/frame us: interval %u | send_frame %u | vblank wait %u | loop other %u\n", iv, fr, vb,
					    iv > fr + vb ? iv - fr - vb : 0);
					LOG("  send_frame: display %u | VRAM copy %u | hdr+ME start %u | wait ME tiles %u | wait USB sent %u\n",
					    hprof.display / n, hprof.copy / n, hprof.hdr / n, hprof.wait_tiles / n, hprof.wait_sent / n);
					LOG("  send_frame: audio gate %u | ReqSend %u | final USB wait %u | ME finish %u | other %u\n",
					    hprof.quiet / n, hprof.reqsend / n, hprof.tail_sent / n, hprof.finish / n,
					    fr > acc ? fr - acc : 0);
				}
#if UVC_VME
				uvc_vme_log_prof();
#endif
			}
#if UVC_AUDIO
			{
				struct audio_stats as;
				struct audio_probe pr;

				audio_get_stats(&as);
				audio_probe_table(&pr);
				LOG("Audio probe: syscall table A %p wrappers %u origs %u, B %p wrappers %u origs %u\n",
				    (void *)pr.base[0], pr.wrappers[0], pr.origs[0], (void *)pr.base[1],
				    pr.wrappers[1], pr.origs[1]);
				LOG("Audio (cumulative): %u packets, %u errors, %u submit errors, %u stalls\n",
				    audio_usb_stats.packets, audio_usb_stats.errors,
				    audio_usb_stats.submit_errors, audio_usb_stats.stalls);
#if UVC_AUDIO_TIMED && UVC_AUDIO_GATE
				{
					unsigned int ga, gs;

					usbbus_sof_stats(&ga, &gs);
					LOG("  sof gate: %s, phi %d, %u armed, %u skipped (not the poll microframe), done %u\n",
					    audio_gate_run ? "on" : "off", audio_meas_phi, ga, gs, audio_done_count);
				}
#endif
				LOG("  capture: hooks 0x%03X, %u calls, %u frames in, %u late, %u overflow, "
				    "%u bad ptr, %u unknown len, resyncs chan %u read %u, channels 0x%03X\n",
				    as.hooks_mask, as.calls, as.frames_in, as.frames_late,
				    as.frames_overflow, as.bad_ptr, as.unknown_len, as.chan_resyncs,
				    as.pull_resyncs, as.channels_seen);
				LOG("  wrapper calls: ChReserve %u SetLen %u Config %u Out %u OutBlk %u Pan %u "
				    "PanBlk %u SRCRes %u SRCBlk %u O2Res %u O2Blk %u O2Len %u; capture active %u\n",
				    as.wrapper_calls[0], as.wrapper_calls[1], as.wrapper_calls[2],
				    as.wrapper_calls[3], as.wrapper_calls[4], as.wrapper_calls[5],
				    as.wrapper_calls[6], as.wrapper_calls[7], as.wrapper_calls[8],
				    as.wrapper_calls[9], as.wrapper_calls[10], as.wrapper_calls[11],
				    as.active_now);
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
			/* new first-calls and first-completions, if any */
			for (;;) {
				struct audio_event ev[8];
				int from = audio_ev_printed;
				int n = audio_get_events(ev, from, 8, NULL);
				int k;

				if (n <= from)
					break;
				for (k = 0; k < n - from; k++)
					LOG("  audio call: %s(%d, %d, %d) = %d%s [%u]\n", audio_hook_name(ev[k].hook),
					    ev[k].a0, ev[k].a1, ev[k].a2, ev[k].ret,
					    ev[k].active ? "" : " (capture not active)", ev[k].time_us);
				audio_ev_printed = n;
			}
			while (audio_trace_printed < audio_trace_count) {
				struct audio_trace *t = &audio_trace[audio_trace_printed++];

				LOG("  iso completion: slot %d rc 0x%08X transmitted %d of %d [%u]\n",
				    t->slot, t->rc, t->transmitted, t->size, t->time_us);
			}
#endif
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
#if UVC_VIDEO_PRIORITY
	/* The game comes first: capture and conversion only use what it leaves over. */
	sceKernelChangeThreadPriority(0, UVC_VIDEO_PRIORITY);
#endif

	/* Not fatal: without a log the plugin still streams, it just cannot report. */
	log_init(argc > 0 ? argv[0] : NULL);

	LOG("UVC. USB Video Class. argc %d, argv[0] = %s\n", argc, argc > 0 ? argv[0] : "(none)");
	LOGNOW("main: started, calling uvc_run\n");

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
