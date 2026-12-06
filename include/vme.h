#ifndef UVC_VME_H
#define UVC_VME_H

/* Colour conversion on the Media Engine's VME. See src/vme.vmeg.c. */

/* 0 when the ME runs the conversion loop, negative otherwise. */
int uvc_vme_init(void);
void uvc_vme_shutdown(void);

/*
 * Frame transfer: the DMACPlus Sc2Me channel copies the displayed frame (VRAM or RAM, fmt: PSP display
 * pixel format 0 = 565, 1 = 5551, 3 = 8888, row stride in pixels) into half 0 or 1 of the ME's eDRAM,
 * rows packed to 480 pixels. No CPU copy. kick returns at once (negative: channel busy); done is 1 when
 * the copy has finished; wait polls it (negative on timeout).
 */
int uvc_vme_frame_kick(const void *fb, int stride_px, int fmt, int half);
int uvc_vme_frame_done(void);
int uvc_vme_frame_wait(unsigned int timeout_us);
/* ME eDRAM address of half 0/1 for this format */
unsigned int uvc_vme_frame_addr(int fmt, int half);

/*
 * Frame conversion: the ME converts the packed 480x272 frame at eDRAM address edaddr into
 * UVC_FRAME_CHUNKS slots of slot_stride bytes each, at slots + chunk * slot_stride + 12. arm queues a
 * frame behind the one in progress (the ME chains into it by itself); advance makes it the current one.
 * The ME converts runs of 1024 pixels (128 per frame, the most a vmegc pipeline kernel takes) and writes one
 * contiguous stream from slots + 12; slot_stride must be exactly 16 rows of data. wait_tiles returns once that
 * many 2-row tiles (of 136) are in the slots, finish once the ME is done with
 * the frame; both return negative on timeout.
 */
int uvc_vme_arm(unsigned int edaddr, int fmt, void *slots, unsigned int slot_stride);
void uvc_vme_advance(void);
int uvc_vme_start(unsigned int edaddr, int fmt, void *slots, unsigned int slot_stride);
/* Debug one-shot: logs whether the VME DMA can read VRAM directly. Negative = the ME hung. */
int uvc_vme_probe(const void *vram);
int uvc_vme_wait_tiles(unsigned int tiles, unsigned int timeout_us);
int uvc_vme_finish(unsigned int timeout_us);
int uvc_vme_is_done(void);
unsigned int uvc_vme_last_us(void);
/* Logs the per-frame ME time buckets accumulated since the last call (debug builds), then resets. */
void uvc_vme_log_prof(void);
/* Debug: after uvc_vme_start, spins on the ME stage word, timestamps every change
 * and logs the time per stage (no ME clock needed). Returns when the ME is done. */
void uvc_vme_sample(void);

#endif
