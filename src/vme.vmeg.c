/*
 * RGB565 -> YUY2 on the Media Engine's VME. This file is translated by vmegc (vme2/vmegc.py);
 * the toolkit is by Th6uD1nk / mcidclan (MIT, see vme2/LICENSE.md).
 *
 * Per tile of 2 rows (960 pixels):
 *   ME DMA   : 2 rows of RGB565 from the framebuffer -> top0 (one pixel per word), parity mask -> top1
 *   VME      : one 16-bit YUY2 half-word per pixel: Y | (U for even pixels, V for odd pixels) << 8
 *   VME DMA  : half-words, as 32-bit words, -> outWords
 *   ME core  : packs two words into one 32-bit store, straight into the USB chunk slots
 * Chroma is taken from the pixel itself (no averaging over the pair).
 *
 * Nothing here has run on hardware. Whether the VME DMA can read a framebuffer that lives in VRAM
 * is not known; if the ME never answers, the plugin falls back to the CPU converter.
 */
#include <pspkernel.h>
#include <string.h>
#include <me-core-mapper/me-core.h>
#include <me-core-mapper/vme-fu-opcodes.h>
#include "vme.h"
#include "log.h"

#define VME_W		480
#define VME_H		272
#define VME_TILE_ROWS	2
#define VME_TILE_PIX	(VME_W * VME_TILE_ROWS)
#define VME_TILES	(VME_H / VME_TILE_ROWS)
#define VME_CHUNK_ROWS	16
#define VME_TILES_CHUNK	(VME_CHUNK_ROWS / VME_TILE_ROWS)
#define VME_HDR		12
#define VME_TILE_BYTES	(VME_TILE_PIX * 2)

#ifndef UVC_VME_SKIP_RESET
#define UVC_VME_SKIP_RESET 0
#endif

#define PHYS(p)		((u32)(p) & 0x1fffffffu)
#define UNC(p)		((volatile u32 *)(0x40000000u | PHYS(p)))
/* Host (kernel mode) uncached alias is 0xA0000000; 0x40000000 is only the ME/user view. */
#define HUNC(p)		((volatile u32 *)(0xA0000000u | PHYS(p)))
#define HOST_STAGE_PTR	((volatile u32 *)(0xA0000000u | ((u32)&uvc_me_stage & 0x1fffffffu)))

#define MB_CMD		0
#define MB_DONE		1
#define MB_ALIVE	2
#define MB_FB		3
#define MB_STRIDE	4
#define MB_SLOTS	5
#define MB_SSTRIDE	6
#define MB_TILES	7
#define MB_FMT		8
#define MB_COUNT	9	/* ME CP0 Count, published by the idle loop so the host can calibrate it */
#define MB_QUIT		0xffffffffu

/* Per-frame ME profile, in ME CP0 Count ticks, written once per frame (uncached) */
static volatile u32 me_prof_mem[16] __attribute__((aligned(64)));
static inline u32 me_count(void)
{
  u32 c;

  asm volatile("mfc0 %0, $9" : "=r"(c));
  return c;
}

static volatile u32 me_mbox_mem[16] __attribute__((aligned(64)));
static u16 me_mask16[1024] __attribute__((aligned(64)));
static unsigned int last_us;

volatile Buffer outWords[1024];

.kernel convert pipeline {
  .flow {
    .count = 959;
    Slot sr = top0 & 31;
    Slot sg = (top0 & 2016) >> 5;
    Slot sb = (top0 & 63488) >> 11;
    Slot yr = sr * 543;
    Slot yg = sg * 522;
    Slot yb = sb * 206;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 921;
    Slot ur = sr * 313;
    Slot ug = sg * 300;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 921;
    Slot vg = sg * 380;
    Slot vb = sb * 148;
    Slot v1 = vr - vg;
    Slot v2 = v1 - vb;
    Slot sv = (v2 + 32896) >> 8;
    Slot d = su ^ sv;
    Slot dm = d & top1;
    Slot sc = su ^ dm;
    Slot hi = sc * 256;
    .slot = hi + sy;
  }

}

.kernel convert5551 pipeline {
  .flow {
    .count = 959;
    Slot sr = top0 & 31;
    Slot sg = (top0 & 992) >> 4;
    Slot sb = (top0 & 31744) >> 10;
    Slot yr = sr * 543;
    Slot yg = sg * 522;
    Slot yb = sb * 206;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 921;
    Slot ur = sr * 313;
    Slot ug = sg * 300;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 921;
    Slot vg = sg * 380;
    Slot vb = sb * 148;
    Slot v1 = vr - vg;
    Slot v2 = v1 - vb;
    Slot sv = (v2 + 32896) >> 8;
    Slot d = su ^ sv;
    Slot dm = d & top1;
    Slot sc = su ^ dm;
    Slot hi = sc * 256;
    .slot = hi + sy;
  }

}

.kernel convert8888 pipeline {
  .flow {
    .count = 991;
    Slot sr = top0 & 255;
    Slot sg = (top0 & 65280) >> 8;
    Slot sb0 = (top0 & 16711680) >> 16;
    Slot sb = sb0 & 255;
    Slot yr = sr * 66;
    Slot yg = sg * 129;
    Slot yb = sb * 25;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 112;
    Slot ur = sr * 38;
    Slot ug = sg * 74;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 112;
    Slot vg = sg * 94;
    Slot vb = sb * 18;
    Slot v1 = vr - vg;
    Slot v2 = v1 - vb;
    Slot sv = (v2 + 32896) >> 8;
    Slot d = su ^ sv;
    Slot dm = d & top1;
    Slot sc = su ^ dm;
    Slot hi = sc * 256;
    .slot = hi + sy;
  }
}

/* 8888 pixel input: 32-bit DMA main RAM -> top0 (what the generated .load did, minus the extra
 * Enable; done by hand so the step can be timed). */
static inline void pix8888_load(u32 phys, u32 spadOffset)
{
  vme_dma(MEMORY, ADDR, useg_mem(phys));
  vme_dma(ITERATION, DIMS, 991);
  vme_dma(SPAD, OFFSET, spadOffset);
  vme_dma(CTRL, VALUE, 0x40);
  meCoreDMACPrimWaitTransferFinish();
}

/* Profile slots (ME CP0 Count ticks, summed over the 136 tiles of a frame) */
#define PR_ENABLE	0	/* vmeLibEnable() at the top of the tile (+ stage store) */
#define PR_MASK		1	/* parity-mask DMA into top1 */
#define PR_PIXIN	2	/* pixel DMA(s) into top0 */
#define PR_KERNEL	3	/* generated block: Enable + config + all 6 passes + waits */
#define PR_OUT		4	/* result DMA(s) into the USB slots */
#define PR_TAIL		5	/* vmeLibDisable() + tile counter + stage stores */
#define PR_TOTAL	6	/* whole frame, command seen -> just before DONE */
#define PR_KMAX		7	/* slowest single kernel block */
#define PR_TMAX		8	/* slowest single tile */
#define PR_TILES	9

/* Runs on the Media Engine. */
void meLibOnProcess(void)
{
  volatile u32 *mb = UNC(me_mbox_mem);
  volatile u32 *pr = UNC(me_prof_mem);
  u32 seen = 0;

  /* vmegc already wrote vmeLibEnable(); vmeLibWipe(); vmeLibDisable(); at the start of this
   * function (vmeg docs, on-process.md 12.2), so the VME is wiped and disabled here. */
  UVC_ME_STAGE(3);	/* the vmegc start-up (cache flush, exception init, VME wipe) is done */
  meCoreDcacheWritebackInvalidateAll();
  UVC_ME_STAGE(4);
  mb[MB_ALIVE] = 1;
  asm volatile("sync" ::: "memory");

  while (1) {
    u32 cmd = mb[MB_CMD];
    u32 fb, stride_bytes, slots, sstride, fmt;
    u32 f0, f1, a_en = 0, a_mask = 0, a_pix = 0, a_ker = 0, a_out = 0, a_tail = 0, k_max = 0, t_max = 0;
    int tile;

    if (cmd == seen) {
      volatile int i;

      mb[MB_COUNT] = me_count();
      for (i = 0; i < 600; i++)
        ;
      continue;
    }
    if (cmd == MB_QUIT) {
      mb[MB_ALIVE] = 0;
      asm volatile("sync" ::: "memory");
      while (1)
        ;
    }

    f0 = me_count();
    fb = mb[MB_FB];
    fmt = mb[MB_FMT];
    stride_bytes = mb[MB_STRIDE] * (fmt == 3 ? 4 : 2);
    slots = mb[MB_SLOTS];
    sstride = mb[MB_SSTRIDE];

    for (tile = 0; tile < VME_TILES; tile++) {
      u32 src0 = fb + (u32)(tile * VME_TILE_ROWS) * stride_bytes;
      u32 dst = slots + (u32)(tile / VME_TILES_CHUNK) * sstride + VME_HDR +
        (u32)(tile % VME_TILES_CHUNK) * VME_TILE_BYTES;
      u32 c0, c1, ca, cb, c3, c4, c5, c7;

      /* Every @kernel call ends with vmeLibDisable() (vmeg docs, blocks.md 11.2), and the DMAs
       * below need the VME enabled: without this, every tile after the first got no input. */
      UVC_ME_STAGE(0x10);
      c0 = me_count();
      vmeLibEnable();
      c1 = me_count();
      if (fmt == 3) {
        ca = me_count();
        vmeLibMemTo16((u32)me_mask16, VME_TOP_BUFF1_WOFF, 992,
                      VME_DMAC_TRANSFERT_WAIT_FINISH);
        cb = me_count();
        pix8888_load(src0, VME_TOP_BUFF0_WOFF);
        c3 = me_count();
        a_mask += cb - ca;
        a_pix += c3 - cb;
        UVC_ME_STAGE(0x11);
        @kernel convert8888 config | exec {
          c4 = me_count();
          UVC_ME_STAGE(0x12);
          vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, VME_W, VME_DMAC_TRANSFERT_WAIT_FINISH);
          vmeLibMemFrom16(dst + VME_W * 2, VME_BASE_BUFF0_WOFF + 0x400 + 512, VME_W,
                          VME_DMAC_TRANSFERT_WAIT_FINISH);
          c5 = me_count();
        }
      } else {
        ca = me_count();
        vmeLibMemTo16(src0, VME_TOP_BUFF0_WOFF, VME_W, VME_DMAC_TRANSFERT_WAIT_FINISH);
        vmeLibMemTo16(src0 + stride_bytes, VME_TOP_BUFF0_WOFF + VME_W, VME_W,
                      VME_DMAC_TRANSFERT_WAIT_FINISH);
        cb = me_count();
        vmeLibMemTo16((u32)me_mask16, VME_TOP_BUFF1_WOFF, VME_TILE_PIX,
                      VME_DMAC_TRANSFERT_WAIT_FINISH);
        c3 = me_count();
        a_pix += cb - ca;
        a_mask += c3 - cb;
        UVC_ME_STAGE(0x11);
        if (fmt == 1) {
          @kernel convert5551 config | exec {
            c4 = me_count();
            UVC_ME_STAGE(0x12);
            vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, VME_TILE_PIX, VME_DMAC_TRANSFERT_WAIT_FINISH);
            c5 = me_count();
          }
        } else {
          @kernel convert config | exec {
            c4 = me_count();
            UVC_ME_STAGE(0x12);
            vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, VME_TILE_PIX, VME_DMAC_TRANSFERT_WAIT_FINISH);
            c5 = me_count();
          }
        }
      }

      mb[MB_TILES] = (u32)tile + 1;
      UVC_ME_STAGE(0x13);
      c7 = me_count();
      a_en += c1 - c0;
      a_ker += c4 - c3;
      a_out += c5 - c4;
      a_tail += c7 - c5;
      if (c4 - c3 > k_max)
        k_max = c4 - c3;
      if (c7 - c0 > t_max)
        t_max = c7 - c0;
    }
    f1 = me_count();
    pr[PR_ENABLE] = a_en;
    pr[PR_MASK] = a_mask;
    pr[PR_PIXIN] = a_pix;
    pr[PR_KERNEL] = a_ker;
    pr[PR_OUT] = a_out;
    pr[PR_TAIL] = a_tail;
    pr[PR_TOTAL] = f1 - f0;
    pr[PR_KMAX] = k_max;
    pr[PR_TMAX] = t_max;
    pr[PR_TILES] = VME_TILES;
    asm volatile("sync" ::: "memory");
    seen = cmd;
    mb[MB_DONE] = cmd;
  }
}

/* Runs on the main CPU (kernel mode). */
static void me_calibrate(void);

int uvc_vme_init(void)
{
	volatile u32 *mb = HUNC(me_mbox_mem);
	u32 last_stage = 0xffffffffu;
	int i, id;

	LOGNOW("vme: init: me_mbox_mem %p, me_mask16 %p, outWords %p, uvc_me_stage %p\n",
	       (void *)me_mbox_mem, (void *)me_mask16, (void *)outWords, (void *)uvc_me_stage);
	for (i = 0; i < 1024; i++)
		me_mask16[i] = (i & 1) ? 0xffff : 0;
	LOGNOW("vme: init: mask filled\n");
	for (i = 0; i < 16; i++)
		mb[i] = 0;
	*HOST_STAGE_PTR = 0;
	{ volatile u32 *pp = HUNC(me_prof_mem); for (i = 0; i < 16; i++) pp[i] = 0; }
	LOGNOW("vme: init: mailbox cleared\n");
	sceKernelDcacheWritebackInvalidateAll();
	LOGNOW("vme: init: calling meLibKernelInit\n");

#if UVC_VME_SKIP_RESET
	LOGNOW("vme: init: UVC_VME_SKIP_RESET=1, ME reset skipped on purpose, VME disabled\n");
	return -1;
#endif
	id = meLibKernelInit();
	LOGNOW("vme: init: meLibKernelInit returned %d, ME stage %u\n", id, (unsigned int)*HOST_STAGE_PTR);
	if (id < 0)
		return id;
	for (i = 0; i < 300; i++) {
		u32 st = *HOST_STAGE_PTR;

		if (st != last_stage) {
			LOGNOW("vme: init: %d ms after reset, ME stage %u\n", i, (unsigned int)st);
			last_stage = st;
		}
		if (mb[MB_ALIVE]) {
			LOGNOW("vme: media engine running (table %d) after %d ms\n", id, i);
			me_calibrate();
			return 0;
		}
		sceKernelDelayThread(1000);
	}
	LOGNOW("vme: media engine did not answer after 300 ms (table %d), ME stage %u\n", id,
	       (unsigned int)*HOST_STAGE_PTR);
	return -1;
}

void uvc_vme_shutdown(void)
{
  volatile u32 *mb = HUNC(me_mbox_mem);
  volatile u32 *rst = (volatile u32 *)0xbc10004c;
  int i;

  if (!mb[MB_ALIVE])
    return;
  mb[MB_CMD] = MB_QUIT;
  asm volatile("sync" ::: "memory");
  for (i = 0; i < 50 && mb[MB_ALIVE]; i++)
    sceKernelDelayThread(1000);
  if (mb[MB_ALIVE]) {
    u32 old = *rst;

    LOG("vme: media engine stuck at stage 0x%x, resetting it\n", (unsigned int)*HOST_STAGE_PTR);
    sceKernelDcacheWritebackInvalidateAll();
    *rst = old | 0x14;
    asm volatile("sync" ::: "memory");
    *rst = old & ~0x14u;
    asm volatile("sync" ::: "memory");
    for (i = 0; i < 100 && mb[MB_ALIVE] != 0; i++)
      sceKernelDelayThread(1000);
    if (mb[MB_ALIVE]) {
      *rst = *rst | 0x14;
      asm volatile("sync" ::: "memory");
      LOG("vme: media engine held in reset\n");
      return;
    }
  }
  LOG("vme: media engine %s\n", mb[MB_ALIVE] ? "did not stop" : "parked");
}

static u32 seq;
static unsigned int run_t0;

/* ME profile, summed over the frames since the last uvc_vme_log_prof() */
static struct {
  u32 frames, tot, en, mask, pix, ker, out, tail, kmax, tmax;
} hp;
static u32 me_tpx100;	/* ME CP0 Count ticks per microsecond, times 100 (0 = counter not running) */

static void me_calibrate(void)
{
  volatile u32 *mb = HUNC(me_mbox_mem);
  u32 c0, c1, t0, t1;

  c0 = mb[MB_COUNT];
  t0 = sceKernelGetSystemTimeLow();
  sceKernelDelayThread(50000);
  c1 = mb[MB_COUNT];
  t1 = sceKernelGetSystemTimeLow();
  if (c1 == c0 || t1 == t0) {
    me_tpx100 = 0;
    LOG("vme: ME counter not running (count %u -> %u)\n", (unsigned int)c0, (unsigned int)c1);
    return;
  }
  me_tpx100 = (c1 - c0) * 100u / (t1 - t0);
  LOG("vme: ME counter %u ticks in %u us = %u.%02u ticks/us\n", (unsigned int)(c1 - c0),
      (unsigned int)(t1 - t0), (unsigned int)(me_tpx100 / 100), (unsigned int)(me_tpx100 % 100));
}

static unsigned int me_us10(u32 ticks_per_frame)	/* microseconds * 10 */
{
  if (!me_tpx100)
    return ticks_per_frame;	/* raw ticks when uncalibrated */
  return (unsigned int)((float)ticks_per_frame * 1000.0f / (float)me_tpx100);
}

void uvc_vme_log_prof(void)
{
  u32 n = hp.frames;

  if (!n)
    return;
  LOG("ME/frame (%u frames, %s, us.d): total %u.%u | enable %u.%u | mask %u.%u | pixin %u.%u | "
      "kernel %u.%u | out %u.%u | tail %u.%u | other %u.%u | max kernel/tile %u.%u, max tile %u.%u\n",
      (unsigned int)n, me_tpx100 ? "calibrated" : "RAW TICKS",
      me_us10(hp.tot / n) / 10, me_us10(hp.tot / n) % 10,
      me_us10(hp.en / n) / 10, me_us10(hp.en / n) % 10,
      me_us10(hp.mask / n) / 10, me_us10(hp.mask / n) % 10,
      me_us10(hp.pix / n) / 10, me_us10(hp.pix / n) % 10,
      me_us10(hp.ker / n) / 10, me_us10(hp.ker / n) % 10,
      me_us10(hp.out / n) / 10, me_us10(hp.out / n) % 10,
      me_us10(hp.tail / n) / 10, me_us10(hp.tail / n) % 10,
      me_us10((hp.tot - hp.en - hp.mask - hp.pix - hp.ker - hp.out - hp.tail) / n) / 10,
      me_us10((hp.tot - hp.en - hp.mask - hp.pix - hp.ker - hp.out - hp.tail) / n) % 10,
      me_us10(hp.kmax) / 10, me_us10(hp.kmax) % 10, me_us10(hp.tmax) / 10, me_us10(hp.tmax) % 10);
  hp.frames = 0;
  hp.tot = hp.en = hp.mask = hp.pix = hp.ker = hp.out = hp.tail = hp.kmax = hp.tmax = 0;
}

int uvc_vme_start(const void *fb, int stride_px, int fmt, void *slots, unsigned int slot_stride)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  run_t0 = sceKernelGetSystemTimeLow();
  mb[MB_FB] = PHYS(fb);
  mb[MB_STRIDE] = (u32)stride_px;
  mb[MB_FMT] = (u32)fmt;
  mb[MB_SLOTS] = PHYS(slots);
  mb[MB_SSTRIDE] = slot_stride;
  mb[MB_TILES] = 0;
  asm volatile("sync" ::: "memory");
  seq++;
  if (seq == 0 || seq == MB_QUIT)
    seq = 1;
  mb[MB_CMD] = seq;
  asm volatile("sync" ::: "memory");
  if (seq == 1)
    LOG("vme: first frame: fb %p (phys 0x%08x) stride %d fmt %d, slots %p\n", fb, (unsigned int)PHYS(fb),
        stride_px, fmt, slots);
  return 0;
}

int uvc_vme_wait_tiles(unsigned int tiles, unsigned int timeout_us)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  while (mb[MB_TILES] < tiles && mb[MB_DONE] != seq) {
    if (sceKernelGetSystemTimeLow() - run_t0 > timeout_us) {
      if (mb[MB_TILES] >= tiles || mb[MB_DONE] == seq)
        break;
      LOG("vme: timeout after %u us, ME stage 0x%x, %u of %d tiles done, waiting for %u, frame %u\n",
          sceKernelGetSystemTimeLow() - run_t0, (unsigned int)*HOST_STAGE_PTR, (unsigned int)mb[MB_TILES],
          VME_TILES, tiles, (unsigned int)seq);
      return -2;
    }
    sceKernelDelayThread(50);
  }
  return 0;
}

int uvc_vme_finish(unsigned int timeout_us)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  while (mb[MB_DONE] != seq) {
    if (sceKernelGetSystemTimeLow() - run_t0 > timeout_us) {
      if (mb[MB_DONE] == seq)
        break;
      LOG("vme: timeout after %u us waiting for the end of frame %u, ME stage 0x%x, %u of %d tiles done\n",
          sceKernelGetSystemTimeLow() - run_t0, (unsigned int)seq, (unsigned int)*HOST_STAGE_PTR,
          (unsigned int)mb[MB_TILES], VME_TILES);
      return -2;
    }
    sceKernelDelayThread(50);
  }
  last_us = sceKernelGetSystemTimeLow() - run_t0;
  {
    volatile u32 *pr = HUNC(me_prof_mem);

    hp.frames++;
    hp.tot += pr[PR_TOTAL];
    hp.en += pr[PR_ENABLE];
    hp.mask += pr[PR_MASK];
    hp.pix += pr[PR_PIXIN];
    hp.ker += pr[PR_KERNEL];
    hp.out += pr[PR_OUT];
    hp.tail += pr[PR_TAIL];
    if (pr[PR_KMAX] > hp.kmax)
      hp.kmax = pr[PR_KMAX];
    if (pr[PR_TMAX] > hp.tmax)
      hp.tmax = pr[PR_TMAX];
  }
  return 0;
}

unsigned int uvc_vme_last_us(void)
{
  return last_us;
}
