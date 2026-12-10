#ifndef UVC_ME_CSC_H
#define UVC_ME_CSC_H

#include <stdint.h>

/*
 * The pixel conversion of the capture (RGBA8888, RGBA5551 and RGB565 -> YUY2) runs on the Media Engine (ME), on its VME (Virtual Mobile Engine), not on
 * the main CPU (SC). The scalar ME loop is gone; the VME is the only path.
 *
 * Per chunk (8 source rows of 480 pixels), two calls:
 *
 *   me_csc_load()     SC: has the DMACPlus copy the raw rows out of VRAM into a block of the ME's own heap
 *                     (allocated with Sony's sceMeMalloc, so it never overlaps the game's codec memory), in
 *                     stream order (the picture is sent flipped, so `step` is negative). No pixel is changed.
 *   me_csc_convert()  SC writes the 3 carry words into words 0..2 of the chunk buffer, hands the job to the
 *                     ME and waits. The ME's VME reads that block (DMA eDRAM -> its scratchpad, runs of up to
 *                     1024 pixels), converts to YUY2 (tools/yuy2_8888.vmeg.c, the VME branch's 6-pass
 *                     convert8888, parity mask in top1) and writes pixel i to bytes 12 + 2 i of the chunk buffer
 *                     (16-bit DMA scratchpad -> main RAM). The SC then reads the carry out (the last 6 pixels, in
 *                     the 3 words behind the chunk).
 *
 * The caller checks the display address between the two calls: the snapshot in the staging buffer is what
 * must be consistent, not the ME's conversion of it.
 *
 * The ME code follows MIST (m-c/d, MIT, third_party/MIST-LICENSE.md): the first me_csc_load() puts it in the user
 * partition and its address in slot 13 of the ME syscall table, with Sony's ME command 0x6A on the PSP-1000 (no
 * DMACPlus window or ME restart needed), through DMACPlus on other models. Every me_csc_convert() runs it
 * as command 13 of Sony's own ME call (sceMeCore, me_wrapper.prx), which the game's ME calls also use.
 *
 * There is no fallback. If the setup fails, or the ME does not answer, the call fails, every later call
 * fails with ME_CSC_ERR_NOT_READY, and the picture stops. The log says where it stopped.
 *
 * The ME is the game's too, and the game can reload it (loading its video / audio codec modules boots another
 * ME image, which puts the original syscall table back and our slot with it). Before every trigger the code
 * checks that the ME is still the one it injected into (core image witness, the slot itself, the set of loaded
 * modules); if not, nothing is triggered and the ME's mailbox is not written. The calls then fail with
 * ME_CSC_ERR_PAUSED until the ME has been stable for 2 s, after which the word is injected again if the slot
 * was reset (at most 3 times), or the capture goes on if it never was. See ME_CSC.md.
 */

#define ME_CSC_ERR_NOT_READY	((int)0x80C50001)	/* setup failed earlier, or the ME was lost earlier */
#define ME_CSC_ERR_ME_DIED	((int)0x80C50002)	/* the ME started our job and never finished it */
#define ME_CSC_ERR_NO_ANSWER	((int)0x80C50003)	/* the ME never started our job, every trigger */
#define ME_CSC_ERR_PAUSED	((int)0x80C50004)	/* the ME changed under us (reloaded by the game?): it is left alone */
#define ME_CSC_ERR_VME_BUSY	((int)0x80C50005)	/* Sony's own VME / DMAC work was running at entry: this chunk was skipped */
#define ME_CSC_ERR_VME_TMO	((int)0x80C50006)	/* a wait on the VME ran out: it may still run, the picture stops */
#define ME_CSC_ERR_CODEC	((int)0x80C50007)	/* the game's video codec is powered: the ME / VME are left alone */

/* Source formats (fmt), each with its own VME kernel; the value goes to the ME in mailbox vm[3]. */
#define ME_CSC_FMT_8888	0	/* RGBA8888, 32-bit pixel DMA, convert8888 */
#define ME_CSC_FMT_5551	1	/* RGBA5551, 16-bit pixel DMA, convert5551 */
#define ME_CSC_FMT_565	2	/* RGB565, 16-bit pixel DMA, convert565 (the branch's `convert`) */
#define ME_CSC_FMT_4444	3	/* RGBA4444, 16-bit pixel DMA, convert4444 (new: the branch has none) */
#define ME_CSC_FMT_N	4

/* fmt: ME_CSC_FMT_*. src: cached main-CPU address of the first row to send (VRAM, 0x84xxxxxx); step: bytes to
 * the next row (positive: YUY2 is sent top-down); nrows rows of 480 pixels. Returns 0 or < 0. */
int me_csc_load(const void *src, int step, unsigned int nrows, int fmt);

/* Best effort, no result: starts the load of the NEXT chunk into the second eDRAM half while the ME converts the
 * current one (the VME branch's overlap of DMACPlus and conversion). Call it after the display check and before
 * me_csc_convert(), with exactly the arguments the next me_csc_load() will get. If that load gets other
 * arguments (the display flipped) the preload is dropped and the load is done again. */
void me_csc_preload(const void *src, int step, unsigned int nrows, int fmt);

/* dst: the chunk buffer (cached or uncached alias, 64-byte aligned, at least npix / 2 + 6 words);
 * npix: pixels loaded by me_csc_load(); cin: carry in; cout: carry out. Returns 0 or < 0. */
int me_csc_convert(void *dst, unsigned int npix, const uint32_t cin[3], uint32_t cout[3]);

/* Nonzero while the game's own video codec (AVC decoder) is powered (0xBC100070 bit 2: 3 idle, 7 decoding in every
 * log). While it is, this plugin does not touch the ME, the VME or DMACPlus at all: the caller sends the last frame
 * again. Cheap: one register read. */
int me_csc_codec_busy(void);

/* Called when OBS starts the stream (again): whatever the ME code gave up on is tried again from the start
 * (a running ME job excepted). */
void me_csc_stream_restart(void);

/* Logs and resets the per-period counters (called from the 5 s statistics block; nothing in the
 * release build). */
void me_csc_log_stats(void);

/* Puts the original word back into the ME syscall slot and frees the blocks, unless a job may still be
 * running on the ME (then everything stays where it is, and the log says so). Safe to call more than once.
 * Every me_csc_* call after it fails with ME_CSC_ERR_NOT_READY. */
void me_csc_shutdown(void);

/* Memory of the game's user partition the plugin takes. Everything else the ME path needs is in the ME's eDRAM
 * (the chunk halves and the parity mask: one sceMeMalloc block, see ed_alloc in me_csc.c). */
#define UVC_ALLOC_PARTITION	PSP_MEMORY_PARTITION_USER

#endif
