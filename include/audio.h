#ifndef UVC_AUDIO_H
#define UVC_AUDIO_H


/*
 * Game audio capture.
 *
 * The sceAudio output calls are hooked (syscall table, patched through the
 * CFW's SystemControl module), each original is run first, then the PCM it was
 * given is mixed into a ring buffer that the USB side drains one isochronous
 * packet at a time. Output is always 44100 Hz, 16-bit, stereo.
 */

#define AUDIO_RATE		44100
#define AUDIO_FRAME_BYTES	4

/* Largest packet audio_pull() can produce, in frames (nominal 44.1). */
#define AUDIO_PKT_MAX_FRAMES	48

/* One ring slot is a stereo 16-bit frame (4 bytes). */
#define AUDIO_RING_FRAMES	4096
#define AUDIO_RING_BYTES	(AUDIO_RING_FRAMES * AUDIO_FRAME_BYTES)

#if UVC_DEBUG
struct audio_stats {
	unsigned int hooks_mask;	/* bit n = hook n installed */
	unsigned int calls;		/* hooked output calls seen while active */
	unsigned int frames_in;		/* frames mixed into the ring */
	unsigned int frames_late;	/* frames dropped: already past the read cursor */
	unsigned int frames_overflow;	/* frames dropped: beyond the ring */
	unsigned int bad_ptr;		/* buffers rejected by the range check */
	unsigned int unknown_len;	/* calls skipped: buffer length unknown */
	unsigned int chan_resyncs;	/* a channel's write cursor was re-aligned */
	unsigned int pull_resyncs;	/* the read cursor was re-aligned */
	unsigned int channels_seen;	/* bit n = channel n (8 = SRC/Output2) */
	unsigned int active_now;
	unsigned int peak_in;		/* loudest sample mixed in since the last call (0..32767) */
	unsigned int peak_out;		/* loudest sample sent to USB since the last call */
};

void audio_get_stats(struct audio_stats *out);
#endif /* UVC_DEBUG */

/*
 * Install the hooks. ring is AUDIO_RING_BYTES of memory (NULL: no capture,
 * audio_pull() then yields silence). Returns the number of hooks installed,
 * or < 0 if capture is unavailable. Never fatal.
 */
int audio_capture_init(void *ring);

/* Put every patched syscall back. Safe to call more than once. */
void audio_capture_shutdown(void);

/* Change how the USB bus driver picks the frame for an isochronous
 * packet. add is the "+ 1" (0..), use_mask keeps the bInterval mask. Returns
 * -1 if the firmware's code is not the expected one. */
int usbbus_target_patch(int add, int use_mask);

/* Measure that microframe for IN endpoint ep from the controller's own
 * registers. Returns 0..7, or -1 if there is no clear answer. Call with no
 * request queued on the endpoint. */
int usbbus_measure_phase(int ep);

/* Debug builds: one log line each with the controller's registers for IN endpoint ep and the bus driver's
 * own state for it (flags, queue, ISO-pending mask). Read-only. Logged at every phase measurement, so the
 * first activation (measures fine) can be compared with a later one (finds almost no tokens). */
void usbbus_ep_log(int ep, const char *why);

/* Microframe (0..7) the controller's frame counter shows right now. */
int usbbus_frame_phase(void);

/* Redirect the bus driver's SOF-interrupt arming so a queued isochronous request is armed
 * only in the microframe before the host's poll microframe phi (needs
 * usbbus_target_patch(1, 0)). phi < 0 makes the hook pass through. Returns -1 if the
 * firmware is not the expected one. usbbus_sof_gate_remove() restores the driver's code. */
int usbbus_sof_gate(int phi);
void usbbus_sof_gate_remove(void);
void usbbus_sof_stats(unsigned int *arms, unsigned int *skips);

/* Only mix while a host is actually reading the audio stream. */
void audio_capture_set_active(int on);

/*
 * Fill dst with the next USB packet (stereo s16 LE) and return its length in
 * frames. Always returns a packet, silence if nothing was captured.
 */
int audio_pull(unsigned char *dst);

#endif
