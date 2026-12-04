#ifndef UVC_VME_H
#define UVC_VME_H

/* Colour conversion on the Media Engine's VME. See src/vme.vmeg.c. */

/* 0 when the ME runs the conversion loop, negative otherwise. */
int uvc_vme_init(void);
void uvc_vme_shutdown(void);
/*
 * Frame in three steps. start: the ME converts one 480x272 frame (fmt: PSP display pixel format
 * 0 = 565, 1 = 5551, 3 = 8888) at fb (row stride in pixels) into UVC_FRAME_CHUNKS slots of slot_stride
 * bytes each, at slots + chunk * slot_stride + 12. wait_tiles: returns once that many tiles (of 136)
 * are in the slots. finish: returns once the ME is done with the frame. The last two return negative
 * on timeout.
 */
int uvc_vme_arm(const void *fb, int stride_px, int fmt, void *slots, unsigned int slot_stride);
void uvc_vme_advance(void);
int uvc_vme_start(const void *fb, int stride_px, int fmt, void *slots, unsigned int slot_stride, int gated);
/* gated=1: the frame is being copied to RAM chunk by chunk; the ME waits for uvc_vme_set_copied(n)
 * (n = chunks of 16 rows in place) before it converts the tiles of each chunk. */
void uvc_vme_set_copied(unsigned int chunks);
/* Debug one-shot: logs whether the VME DMA can read VRAM directly. Negative = the ME hung. */
int uvc_vme_probe(const void *vram);
int uvc_vme_wait_tiles(unsigned int tiles, unsigned int timeout_us);
int uvc_vme_finish(unsigned int timeout_us);
int uvc_vme_is_done(void);
unsigned int uvc_vme_last_us(void);
/* Logs the per-frame ME time buckets accumulated since the last call (debug builds), then resets. */
void uvc_vme_log_prof(void);
/* Debug: after uvc_vme_start of an ungated frame, spins on the ME stage word, timestamps every change
 * and logs the time per stage (no ME clock needed). Returns when the ME is done. */
void uvc_vme_sample(void);

#endif
