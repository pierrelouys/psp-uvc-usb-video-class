/*
 * RGB565 / RGB5551 / RGBA8888 -> YUY2 on the Media Engine's VME. This file is translated by vmegc
 * (vme2/vmegc.py); the toolkit is by Th6uD1nk / mcidclan (MIT, see vme2/LICENSE.md).
 *
 * Frame path, three stages, no CPU copy:
 *   DMACPlus : Sc2Me channel (0xBC800180), one linked transfer per row, display buffer (VRAM) ->
 *              ME eDRAM, rows packed (480 pixels each). Two frames live in eDRAM.
 *   VME      : per tile of 2 rows (960 pixels): ONE DMA eDRAM -> top0, parity mask in top1, kernel,
 *              ONE DMA back out, straight into the USB chunk slots.
 *   USB      : sends the frame before.
 * The DMACPlus fills one eDRAM half while the ME converts from the other.
 */
#include <pspkernel.h>
#include <string.h>
#include <me-core-mapper/me-core.h>
#include <me-core-mapper/vme-fu-opcodes.h>
#include "vme.h"
#include "log.h"

#define VME_W		480
#define VME_H		272
#define VME_FRAME_PIX	(VME_W * VME_H)
/* One VME run converts VME_RUN_PIX pixels: 1024 elements is the most a vmegc pipeline kernel takes
 * (one 1024-word half of a scratchpad buffer, flow count 1023). The frame is packed in eDRAM and the
 * output is one contiguous stream in the USB slots, so a run needs no row alignment: 127 runs of 1024
 * pixels and one of 512. */
#define VME_RUN_PIX	1024
#define VME_RUNS	((VME_FRAME_PIX + VME_RUN_PIX - 1) / VME_RUN_PIX)
/* Progress is published in units of 2 rows (960 pixels): the main thread waits for 16-row chunks. */
#define VME_PROGRESS_PIX	(VME_W * 2)
#define VME_TILES	(VME_FRAME_PIX / VME_PROGRESS_PIX)
#define VME_HDR		12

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
#define MB_SLOTS	5
#define MB_SSTRIDE	6
#define MB_TILES	7
#define MB_FMT		8
#define MB_PROBE	0xfffffffeu
#define MB_COUNT	9	/* ME CP0 Count, published by the idle loop so the host can calibrate it */
#define MB_STIME	11	/* 0xBC600000, published only while MB_SRC == 3 (host probing it) */
#define MB_SRC		12	/* 0 = no clock, 1 = CP0 Count, 2 = 0xBC600000, 3 = host probing 0xBC600000 */
#define MB_QUIT		0xffffffffu

/* Per-frame ME profile, in ME CP0 Count ticks, written once per frame (uncached) */
static volatile u32 me_prof_mem[16] __attribute__((aligned(64)));
/* ME clock. Source 1 = CP0 Count (needs Cause.DC clear, done at ME start), source 2 = the hardware
 * timer at 0xBC600000. The host measures both against the system time and picks one (MB_SRC). */
static u32 me_src;
static inline u32 me_cp0(void)
{
  u32 c;

  asm volatile("mfc0 %0, $9" : "=r"(c));
  return c;
}
static inline u32 me_stime(void)
{
  return *(volatile u32 *)0xBC600000u;
}
static inline u32 me_count(void)
{
  return me_src == 2 ? me_stime() : me_cp0();
}

/* Event timeline of the generated kernel: vmegc's output gets UVC_KT_MARK() after every
 * vmeLibProcessAsync() (pass triggered: the time before it is the ME core writing registers) and
 * every vmeLibFinishAsync() (the time before it is the ME waiting for the VME). Summed over tiles. */
#define KT_N 12
static u32 kt_acc[KT_N] __attribute__((aligned(64)));
static u32 kt_i, kt_last;
static volatile u32 me_ev_mem[16] __attribute__((aligned(64)));
#if defined(UVC_DEBUG) && UVC_DEBUG
#define UVC_KT_MARK() do { u32 n_ = me_count(); if (kt_i < KT_N) kt_acc[kt_i] += n_ - kt_last; kt_i++; kt_last = n_; UVC_ME_STAGE(0x1f + kt_i); } while (0)
#define UVC_KT_BEGIN() do { kt_i = 0; kt_last = me_count(); } while (0)
#else
#define UVC_KT_MARK() do { UVC_ME_STAGE(0x1f + (++kt_i)); } while (0)
#define UVC_KT_BEGIN() do { kt_i = 0; } while (0)
#endif

static volatile u32 me_mbox_mem[16] __attribute__((aligned(64)));
static u16 me_mask16[1024] __attribute__((aligned(64)));
static unsigned int last_us;

volatile Buffer outWords[1024];

.kernel convert pipeline {
  .flow {
    .count = 1023;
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
    .count = 1023;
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
    .count = 1023;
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

/* VRAM read probe: 4 address forms are tried, each reads 256 words into top0 and writes them back
 * to RAM for the host to compare. Form 0 is a control (a known RAM buffer). */
#define PROBE_WORDS 256
/* Forms 1/2 of the 00:19 and 00:27 logs (VRAM as 0x44044000 and 0x04044000) returned the same
 * non-pixel words: on the ME bus 0x04000000..0x040FFFFF is the VME's own zone (ping-pong scratchpad,
 * datapath registers, DMAC at 0x040FF000), not VRAM. Forms 1..3 now try the VRAM mirrors above the
 * first MB (+0x200000, +0x400000, +0x600000), which that zone does not cover. The riskiest (highest)
 * is last; a hang still dumps the finished forms. */
#ifndef UVC_PROBE_FORM3
#define UVC_PROBE_FORM3 1
#endif
static volatile u32 me_probe_mem[16] __attribute__((aligned(64)));
static u32 me_probe_ref[PROBE_WORDS] __attribute__((aligned(64)));
static u32 me_probe_sent[PROBE_WORDS] __attribute__((aligned(64)));
static u32 me_probe_out[4][PROBE_WORDS] __attribute__((aligned(64)));

static inline void probe_dma(u32 value, u32 spad, u32 ctrl)
{
  vme_dma(MEMORY, ADDR, value);
  vme_dma(ITERATION, DIMS, PROBE_WORDS - 1);
  vme_dma(SPAD, OFFSET, spad);
  vme_dma(CTRL, VALUE, ctrl);
  meCoreDMACPrimWaitTransferFinish();
}

/* 8888 pixel input: 32-bit DMA eDRAM -> top0, one transfer for the whole run (the frame is packed). */
static inline void pix8888_load(u32 phys, u32 spadOffset, u32 n)
{
  vme_dma(MEMORY, ADDR, useg_mem(phys));
  vme_dma(ITERATION, DIMS, n - 1);
  vme_dma(SPAD, OFFSET, spadOffset);
  vme_dma(CTRL, VALUE, 0x40);
  meCoreDMACPrimWaitTransferFinish();
}


/*
 * Frame transfer: DMACPlus Sc2Me channel, display buffer -> ME eDRAM (the "sc2me" sample, with the
 * display buffer as the source). One linked-list item per row copies the 480 visible pixels of the
 * row into a packed frame, so the ME's DMAC reads the whole tile (2 rows) as ONE contiguous
 * transfer and the padding of the 512-pixel stride is never read. The CPU only fills the list and
 * writes the first item into the channel registers; the hardware walks the rest.
 *
 * eDRAM layout (the ME's stack is at the top of the 2 MB, its handler at 0):
 *   16-bit formats: halves at 0x110000 and 0x190000 (261,120 bytes each)
 *   8888          : halves at 0x010000 and 0x090000 (522,240 bytes each, ends at 0x10F800)
 * The two layouts do not overlap, so a format change in mid-stream cannot corrupt a frame in flight.
 */
#define ED16_BASE	0x00110000u
#define ED32_BASE	0x00010000u
#define ED_HALF_STRIDE	0x00080000u
#define DP_ROWS		VME_H
#define DP_LLI_WORDS	8u
#define DP_LLI_BYTES	32u
#define DP_SRC		((volatile u32 *)0xBC800180u)
#define DP_DST		((volatile u32 *)0xBC800184u)
#define DP_NEXT		((volatile u32 *)0xBC800188u)
#define DP_CTRL		((volatile u32 *)0xBC80018Cu)
#define DP_STAT		((volatile u32 *)0xBC800190u)
/* Sc2Me control word of the sample: dst is the ME bus, width in both src and dst, burst 4 beats */
#define DP_CTRL_WORD(w, n)	((1u << 25) | ((u32)(w) << 21) | ((u32)(w) << 18) | (1u << 15) | (1u << 12) | (u32)(n))

static SceUID dp_blk = -1;
static volatile u32 *dp_unc;	/* uncached view of the list items */
static u32 dp_phys;
static struct {
  u32 cls, wb;
  int valid;
} dp_cfg[2];

unsigned int uvc_vme_frame_addr(int fmt, int half)
{
  return (fmt == 3 ? ED32_BASE : ED16_BASE) + (u32)half * ED_HALF_STRIDE;
}

static int dp_init(void)
{
  u32 size = 2u * DP_ROWS * DP_LLI_BYTES + 64u;
  u32 base, i;
  static const int parts[] = { PSP_MEMORY_PARTITION_KERNEL, PSP_MEMORY_PARTITION_USER };
  static const int types[] = { PSP_SMEM_Low, PSP_SMEM_High };
  SceUID blk = -1;
  unsigned int k;

  /* In a game the kernel partition is full (0x800200D6 in the log): fall back to the user partition,
   * like the tx buffers and the VME slots do. The DMACPlus only needs the physical address. */
  for (k = 0; k < 2 && blk < 0; k++) {
    blk = sceKernelAllocPartitionMemory(parts[k], "uvc_dplli", types[k], size, NULL);
    if (blk < 0)
      LOG("vme: DMACPlus list alloc (%u bytes, partition %d) failed: 0x%08X\n", (unsigned int)size, parts[k], (unsigned int)blk);
  }
  if (blk < 0)
    return blk;
  base = ((u32)sceKernelGetBlockHeadAddr(blk) + 63u) & ~63u;
  dp_blk = blk;
  dp_phys = PHYS(base);
  dp_unc = (volatile u32 *)(0xA0000000u | dp_phys);
  for (i = 0; i < 2u * DP_ROWS * DP_LLI_WORDS; i++)
    dp_unc[i] = 0;
  dp_cfg[0].valid = dp_cfg[1].valid = 0;
  LOGNOW("vme: DMACPlus Sc2Me list at 0x%08x, %u items per half\n", (unsigned int)dp_phys, (unsigned int)DP_ROWS);
  return 0;
}

static void dp_free(void)
{
  unsigned int t0 = sceKernelGetSystemTimeLow();

  if (dp_blk < 0)
    return;
  while (*DP_STAT) {
    if (sceKernelGetSystemTimeLow() - t0 > 50000u) {
      LOG("vme: DMACPlus channel still busy at shutdown, list not freed\n");
      return;
    }
    sceKernelDelayThread(100);
  }
  dp_unc = NULL;
  sceKernelFreePartitionMemory(dp_blk);
  dp_blk = -1;
}

/* Starts the copy of the displayed frame (fb: VRAM or RAM, row stride in pixels, fmt: 0/1/3) into
 * eDRAM half 0 or 1. Returns at once; uvc_vme_frame_done()/uvc_vme_frame_wait() say when it is in. */
int uvc_vme_frame_kick(const void *fb, int stride_px, int fmt, int half)
{
  static int logged;
  u32 cls = fmt == 3, bpp = cls ? 4u : 2u;
  u32 rb = VME_W * bpp, sb = (u32)stride_px * bpp, src = PHYS(fb), ed = uvc_vme_frame_addr(fmt, half);
  u32 a = src | sb | rb | ed, wb, n, r, lp;
  volatile u32 *l;
  unsigned int t0;

  if (!dp_unc || half < 0 || half > 1 || stride_px < VME_W)
    return -1;
  wb = !(a & 15u) ? 4u : !(a & 7u) ? 3u : !(a & 3u) ? 2u : !(a & 1u) ? 1u : 0u;
  n = rb >> wb;
  l = dp_unc + (u32)half * DP_ROWS * DP_LLI_WORDS;
  lp = dp_phys + (u32)half * DP_ROWS * DP_LLI_BYTES;
  t0 = sceKernelGetSystemTimeLow();
  while (*DP_STAT) {
    if (sceKernelGetSystemTimeLow() - t0 > 20000u) {
      if (!logged) {
        LOG("vme: DMACPlus Sc2Me channel busy, status 0x%08x\n", (unsigned int)*DP_STAT);
        logged = 1;
      }
      return -2;
    }
  }
  if (!dp_cfg[half].valid || dp_cfg[half].cls != cls || dp_cfg[half].wb != wb) {
    for (r = 0; r < DP_ROWS; r++) {
      volatile u32 *e = l + r * DP_LLI_WORDS;

      e[1] = ed + r * rb;
      e[2] = r + 1 < DP_ROWS ? lp + (r + 1) * DP_LLI_BYTES : 0;
      e[3] = DP_CTRL_WORD(wb, n);
      e[4] = 1;
    }
    dp_cfg[half].cls = cls;
    dp_cfg[half].wb = wb;
    dp_cfg[half].valid = 1;
  }
  for (r = 0; r < DP_ROWS; r++)
    l[r * DP_LLI_WORDS] = src + r * sb;
  asm volatile("sync" ::: "memory");
  *DP_SRC = l[0];
  *DP_DST = l[1];
  *DP_NEXT = l[2];
  *DP_CTRL = l[3];
  *DP_STAT = l[4];
  asm volatile("sync" ::: "memory");
  return 0;
}

int uvc_vme_frame_done(void)
{
  asm volatile("sync" ::: "memory");
  return *DP_STAT == 0;
}

int uvc_vme_frame_wait(unsigned int timeout_us)
{
  unsigned int t0 = sceKernelGetSystemTimeLow();

  while (!uvc_vme_frame_done()) {
    if (sceKernelGetSystemTimeLow() - t0 > timeout_us) {
      LOG("vme: DMACPlus frame copy timeout after %u us, status 0x%08x\n", timeout_us, (unsigned int)*DP_STAT);
      return -2;
    }
    sceKernelDelayThread(50);
  }
  return 0;
}

/* The constant parity mask is DMA'd into top1 once per frame, not once per tile: the kernels only read
 * top1 and write their result to the base buffers, and vmeLibEnable/vmeLibDisable only gate the bus
 * clocks, so the words stay in place. */

/* UVC_ME_QUIET=1 (default): switch off the hardware block at 0xBCC00000 that, by default, keeps working
 * in the background on the local eDRAM. The reload README (section "The 0xBCC00000 Registers") gives
 * these three writes and says they stop it and seem to improve the performance of code running on the
 * Media Engine. The ME DMA reads of the frame (about 186 ns per element, 25 ms per frame) are the cost
 * this is aimed at. UVC_ME_QUIET=0 leaves the hardware as it was. */
#ifndef UVC_ME_QUIET
#define UVC_ME_QUIET	1
#endif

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
#define PR_OUT2		10	/* second result DMA (8888 only) */
#define PR_GATE		11	/* waiting for the host copy (gated frames) */

/* Runs on the Media Engine. */
void meLibOnProcess(void)
{
  volatile u32 *mb = UNC(me_mbox_mem);
  volatile u32 *pr = UNC(me_prof_mem);
  u32 seen = 0;

  /* vmegc already wrote vmeLibEnable(); vmeLibWipe(); vmeLibDisable(); at the start of this
   * function (vmeg docs, on-process.md 12.2), so the VME is wiped and disabled here. */
  UVC_ME_STAGE(3);	/* the vmegc start-up (cache flush, exception init, VME wipe) is done */
  {
    u32 cause;

    /* Cause.DC (bit 27) stops CP0 Count. Clear it. */
    asm volatile("mfc0 %0, $13" : "=r"(cause));
    cause &= ~(1u << 27);
    asm volatile("mtc0 %0, $13" : : "r"(cause));
    /* as the custom-core exception init does: Count = 0, Compare = 166500 */
    asm volatile("mtc0 $0, $9\n\tsync\n\tli $k0, 166500\n\tmtc0 $k0, $11\n\tsync" ::: "k0", "memory");
    asm volatile("sync" ::: "memory");
  }
  meCoreDcacheWritebackInvalidateAll();
  UVC_ME_STAGE(4);
#if UVC_ME_QUIET
  *(volatile u32 *)0xBCC00000u = 0xffffffffu;
  *(volatile u32 *)0xBCC00030u = 1;
  *(volatile u32 *)0xBCC00040u = 1;
  asm volatile("sync" ::: "memory");
#endif
  mb[MB_ALIVE] = 1;
  asm volatile("sync" ::: "memory");

  while (1) {
    u32 cmd = mb[MB_CMD];
    u32 fb, bpp, slots, fmt;
    u32 f0, f1, a_en = 0, a_mask = 0, a_pix = 0, a_ker = 0, a_out = 0, a_out2 = 0, a_gate = 0, a_tail = 0, k_max = 0, t_max = 0;
    int run;

    if (cmd == seen) {
      volatile int i;

      mb[MB_COUNT] = me_cp0();
      if (mb[MB_SRC] == 3)
        mb[MB_STIME] = me_stime();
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

    if (cmd == MB_PROBE) {
      volatile u32 *pp = UNC(me_probe_mem);
      int k;
      u32 nf = pp[7];

      if (nf > 4)
        nf = 4;
      vmeLibEnable();
      for (k = 0; k < (int)nf; k++) {
        pp[6] = 0x100u + (u32)k;	/* stage: sentinel in */
        probe_dma(useg_mem(PHYS(me_probe_sent)), VME_TOP_BUFF0_WOFF, 0x40);
        pp[6] = 0x200u + (u32)k;	/* stage: the form under test */
        probe_dma(pp[1 + k], VME_TOP_BUFF0_WOFF, 0x40);
        pp[6] = 0x300u + (u32)k;	/* stage: back out to RAM */
        probe_dma(useg_mem(PHYS(me_probe_out[k])), VME_TOP_BUFF0_WOFF, 0x48);
        pp[5] = (u32)k + 1;
      }
      vmeLibDisable();
      pp[6] = 0x1ff;
      asm volatile("sync" ::: "memory");
      seen = cmd;
      mb[MB_DONE] = cmd;
      continue;
    }

    me_src = mb[MB_SRC];
    if (me_src > 2)
      me_src = 1;
    {
      int q;

      for (q = 0; q < KT_N; q++)
        kt_acc[q] = 0;
    }
    f0 = me_count();
    fb = mb[MB_FB];
    fmt = mb[MB_FMT];
    bpp = fmt == 3 ? 4 : 2;
    slots = mb[MB_SLOTS];

    {
      u32 cm0, cm1;

      UVC_ME_STAGE(0x14);
      cm0 = me_count();
      vmeLibEnable();
      vmeLibMemTo16((u32)me_mask16, VME_TOP_BUFF1_WOFF, VME_RUN_PIX, VME_DMAC_TRANSFERT_WAIT_FINISH);
      vmeLibDisable();
      cm1 = me_count();
      a_mask += cm1 - cm0;
    }
    for (run = 0; run < VME_RUNS; run++) {
      /* the frame is in eDRAM, rows packed: a run is one contiguous stretch of up to 1024 pixels.
       * The output is the contiguous YUY2 stream that starts VME_HDR bytes into the slots (the slot
       * stride is exactly 16 rows of data). Only the last run is short (512): the kernel still runs
       * over 1024 elements, but only the real ones are read in and written out. */
      u32 first = (u32)run * VME_RUN_PIX;
      u32 n = VME_FRAME_PIX - first;
      u32 src0 = fb + first * bpp;
      u32 dst = slots + VME_HDR + first * 2u;
      u32 done_px, c0, c1, c3, c4, c5, c7;

      if (n > VME_RUN_PIX)
        n = VME_RUN_PIX;
      /* Every @kernel call ends with vmeLibDisable() (vmeg docs, blocks.md 11.2), and the DMAs
       * below need the VME enabled: without this, every run after the first got no input. */
      UVC_ME_STAGE(0x10);
      c0 = me_count();
      vmeLibEnable();
      c1 = me_count();
      UVC_ME_STAGE(0x15);
      if (fmt == 3)
        pix8888_load(src0, VME_TOP_BUFF0_WOFF, n);
      else
        vmeLibMemTo16(src0, VME_TOP_BUFF0_WOFF, n, VME_DMAC_TRANSFERT_WAIT_FINISH);
      c3 = me_count();
      a_pix += c3 - c1;
      UVC_ME_STAGE(0x11);
      UVC_KT_BEGIN();
      if (fmt == 3) {
        @kernel convert8888 config | exec {
          c4 = me_count();
          UVC_ME_STAGE(0x12);
          vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, n, VME_DMAC_TRANSFERT_WAIT_FINISH);
          c5 = me_count();
        }
      } else if (fmt == 1) {
        @kernel convert5551 config | exec {
          c4 = me_count();
          UVC_ME_STAGE(0x12);
          vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, n, VME_DMAC_TRANSFERT_WAIT_FINISH);
          c5 = me_count();
        }
      } else {
        @kernel convert config | exec {
          c4 = me_count();
          UVC_ME_STAGE(0x12);
          vmeLibMemFrom16(dst, VME_BASE_BUFF0_WOFF + 0x400, n, VME_DMAC_TRANSFERT_WAIT_FINISH);
          c5 = me_count();
        }
      }

      done_px = first + n;
      mb[MB_TILES] = ((cmd & 0xffffffu) << 8) | (done_px / VME_PROGRESS_PIX);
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
    pr[PR_TILES] = VME_RUNS;
    pr[PR_OUT2] = a_out2;
    pr[PR_GATE] = a_gate;
    {
      volatile u32 *ev = UNC(me_ev_mem);
      int q;

      for (q = 0; q < KT_N; q++)
        ev[q] = kt_acc[q];
    }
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
	if ((i = dp_init()) < 0)
		return i;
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

  dp_free();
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
static u32 nseq;
static int armed;
#define SEQ_DONE(s)	((int)(mb[MB_DONE] - (s)) >= 0 && mb[MB_DONE] != MB_PROBE)
#define TILE_KEY(s, n)	((((s) & 0xffffffu) << 8) | (n))

/* ME profile, summed over the frames since the last uvc_vme_log_prof() */
static struct {
  u32 frames, tot, en, mask, pix, ker, out, out2, gate, tail, kmax, tmax;
  u32 ev[KT_N];
} hp;
static u32 me_tpx100;	/* ME CP0 Count ticks per microsecond, times 100 (0 = counter not running) */

static void me_calibrate(void)
{
  volatile u32 *mb = HUNC(me_mbox_mem);
  u32 c0, c1, s0 = 0, s1 = 0, t0, t1, t2, t3;

  c0 = mb[MB_COUNT];
  t0 = sceKernelGetSystemTimeLow();
  sceKernelDelayThread(50000);
  c1 = mb[MB_COUNT];
  t1 = sceKernelGetSystemTimeLow();
  LOG("vme: ME clock, CP0 Count: %u -> %u over %u us\n", (unsigned int)c0, (unsigned int)c1,
      (unsigned int)(t1 - t0));
  if (c1 != c0 && t1 != t0) {
    me_tpx100 = (c1 - c0) * 100u / (t1 - t0);
    mb[MB_SRC] = 1;
    asm volatile("sync" ::: "memory");
    LOG("vme: ME clock = CP0 Count, %u.%02u ticks/us\n", (unsigned int)(me_tpx100 / 100),
        (unsigned int)(me_tpx100 % 100));
    return;
  }
  /* CP0 Count is dead: ask the ME to publish the hardware timer at 0xBC600000 */
  mb[MB_SRC] = 3;
  asm volatile("sync" ::: "memory");
  sceKernelDelayThread(5000);
  s0 = mb[MB_STIME];
  t2 = sceKernelGetSystemTimeLow();
  sceKernelDelayThread(50000);
  s1 = mb[MB_STIME];
  t3 = sceKernelGetSystemTimeLow();
  LOG("vme: ME clock, 0xBC600000: %u -> %u over %u us\n", (unsigned int)s0, (unsigned int)s1,
      (unsigned int)(t3 - t2));
  if (s1 != s0 && t3 != t2) {
    me_tpx100 = (s1 - s0) * 100u / (t3 - t2);
    mb[MB_SRC] = 2;
    asm volatile("sync" ::: "memory");
    LOG("vme: ME clock = 0xBC600000, %u.%02u ticks/us\n", (unsigned int)(me_tpx100 / 100),
        (unsigned int)(me_tpx100 % 100));
    return;
  }
  me_tpx100 = 0;
  mb[MB_SRC] = 0;
  asm volatile("sync" ::: "memory");
  LOG("vme: NO ME CLOCK: neither CP0 Count nor 0xBC600000 runs on the ME\n");
}

static unsigned int me_us10(u32 ticks_per_frame)	/* microseconds * 10 */
{
  if (!me_tpx100)
    return ticks_per_frame;	/* raw ticks when uncalibrated */
  return (unsigned int)((float)ticks_per_frame * 1000.0f / (float)me_tpx100);
}

#define US(v) (unsigned int)(me_us10(v) / 10), (unsigned int)(me_us10(v) % 10)

void uvc_vme_log_prof(void)
{
  u32 n = hp.frames;
  u32 sum, q;
  static const char kt_lab[KT_N + 1] = "PPFPPFPPF";	/* P: pass triggered, F: finish waited */

  if (!n)
    return;
  if (!me_tpx100) {
    memset(&hp, 0, sizeof(hp));
    return;	/* no ME clock: see the "vme sample" lines */
  }
  sum = hp.en + hp.mask + hp.pix + hp.ker + hp.out + hp.out2 + hp.gate + hp.tail;
  LOG("ME clock %u frames, us.d per frame (128 runs): total %u.%u | enable %u.%u | mask-DMA %u.%u | pixel-DMA %u.%u\n",
      (unsigned int)n, US(hp.tot / n), US(hp.en / n), US(hp.mask / n), US(hp.pix / n));
  LOG("ME clock: kernel %u.%u | out-DMA1 %u.%u | out-DMA2 %u.%u | copy-gate %u.%u | tail %u.%u | unaccounted %u.%u\n",
      US(hp.ker / n), US(hp.out / n), US(hp.out2 / n), US(hp.gate / n), US(hp.tail / n),
      US((hp.tot - sum) / n));
  LOG("ME clock: worst kernel %u.%u | worst tile %u.%u | avg tile %u.%u\n", US(hp.kmax), US(hp.tmax),
      US(hp.tot / n / VME_RUNS));
#if defined(UVC_DEBUG) && UVC_DEBUG
  {
    u32 regs = 0, wait = 0;

    for (q = 0; q < 9; q++)
      if (kt_lab[q] == 'P')
        regs += hp.ev[q];
      else
        wait += hp.ev[q];
    LOG("ME clock kernel split: ME-core reg writes %u.%u | waiting for VME %u.%u\n", US(regs / n),
        US(wait / n));
  }
#endif
  memset(&hp, 0, sizeof(hp));
}

/* Host-side sampler: needs no ME clock. The ME stores a stage id (UVC_ME_STAGE) at every boundary
 * of a tile; the host spins on that word during one frame and timestamps every change. The time
 * between two changes belongs to the stage that was set by the first. */
#define SM_MAX 4096
static struct { u32 t, s; } sm[SM_MAX];

void uvc_vme_sample(void)
{
  volatile u32 *st = HOST_STAGE_PTR;
  volatile u32 *mb = HUNC(me_mbox_mem);
  u32 t_acc[0x30], n_acc[0x30];
  u32 last = 0xffffffffu, n = 0, spins = 0, s, i, t0, tiles;
  int hit_max = 0, timed_out = 0;

  t0 = sceKernelGetSystemTimeLow();
  while (mb[MB_DONE] != seq) {
    s = *st;
    if (s != last) {
      if (n >= SM_MAX) {
        hit_max = 1;
        break;
      }
      sm[n].t = sceKernelGetSystemTimeLow();
      sm[n].s = s;
      n++;
      last = s;
    }
    if (++spins >= 2048) {
      spins = 0;
      if (sceKernelGetSystemTimeLow() - t0 > 400000) {
        timed_out = 1;
        break;
      }
    }
  }
  for (i = 0; i < 0x30; i++)
    t_acc[i] = n_acc[i] = 0;
  for (i = 0; i + 1 < n; i++)
    if (sm[i].s < 0x30) {
      t_acc[sm[i].s] += sm[i + 1].t - sm[i].t;
      n_acc[sm[i].s]++;
    }
  tiles = n_acc[0x13] ? n_acc[0x13] : 1;
  LOG("vme sample: %u transitions in %u us%s%s, %u tiles seen\n", (unsigned int)n,
      (unsigned int)(n ? sm[n - 1].t - sm[0].t : 0), hit_max ? " (buffer full)" : "",
      timed_out ? " (TIMEOUT)" : "", (unsigned int)n_acc[0x13]);
  {
    u32 kern = t_acc[0x11], kregs = 0, kwait = 0;

    for (i = 0; i < 9; i++)
      kern += t_acc[0x20 + i];
    /* event 0 = time in stage 0x11, event e (1..8) = time in stage 0x1f + e; P: 0 1 3 4 6 7, F: 2 5 8 */
    kregs = t_acc[0x11] + t_acc[0x20] + t_acc[0x22] + t_acc[0x23] + t_acc[0x25] + t_acc[0x26];
    kwait = t_acc[0x21] + t_acc[0x24] + t_acc[0x27];
    LOG("vme sample us per frame: enable %u | mask-DMA %u | pixel-DMA %u | kernel %u | out-DMA1 %u | out-DMA2 %u | tail %u | gate %u\n",
        (unsigned int)t_acc[0x10], (unsigned int)t_acc[0x14], (unsigned int)t_acc[0x15], (unsigned int)kern,
        (unsigned int)t_acc[0x12], (unsigned int)t_acc[0x16], (unsigned int)t_acc[0x13], (unsigned int)t_acc[0x17]);
    LOG("vme sample kernel us per frame: ME-core register writes %u | waiting for VME %u | after last pass %u\n",
        (unsigned int)kregs, (unsigned int)kwait, (unsigned int)t_acc[0x28]);
    LOG("vme sample kernel events us per frame: P0 %u | P1 %u | F2 %u | P3 %u | P4 %u | F5 %u | P6 %u | P7 %u | F8 %u\n",
        (unsigned int)t_acc[0x11], (unsigned int)t_acc[0x20], (unsigned int)t_acc[0x21],
        (unsigned int)t_acc[0x22], (unsigned int)t_acc[0x23], (unsigned int)t_acc[0x24],
        (unsigned int)t_acc[0x25], (unsigned int)t_acc[0x26], (unsigned int)t_acc[0x27]);
    LOG("vme sample per tile us.d: enable %u.%u | mask %u.%u | pixel %u.%u | kernel %u.%u | out1 %u.%u | out2 %u.%u | tail %u.%u\n",
        (unsigned int)(t_acc[0x10] * 10 / tiles / 10), (unsigned int)(t_acc[0x10] * 10 / tiles % 10),
        (unsigned int)(t_acc[0x14] * 10 / tiles / 10), (unsigned int)(t_acc[0x14] * 10 / tiles % 10),
        (unsigned int)(t_acc[0x15] * 10 / tiles / 10), (unsigned int)(t_acc[0x15] * 10 / tiles % 10),
        (unsigned int)(kern * 10 / tiles / 10), (unsigned int)(kern * 10 / tiles % 10),
        (unsigned int)(t_acc[0x12] * 10 / tiles / 10), (unsigned int)(t_acc[0x12] * 10 / tiles % 10),
        (unsigned int)(t_acc[0x16] * 10 / tiles / 10), (unsigned int)(t_acc[0x16] * 10 / tiles % 10),
        (unsigned int)(t_acc[0x13] * 10 / tiles / 10), (unsigned int)(t_acc[0x13] * 10 / tiles % 10));
    LOG("vme sample stage counts (136 each if no transition was missed): en %u mask %u pix %u kern %u out1 %u out2 %u tail %u\n",
        (unsigned int)n_acc[0x10], (unsigned int)n_acc[0x14], (unsigned int)n_acc[0x15],
        (unsigned int)n_acc[0x11], (unsigned int)n_acc[0x12], (unsigned int)n_acc[0x16],
        (unsigned int)n_acc[0x13]);
  }
}

/* edaddr: ME eDRAM address of a packed frame (uvc_vme_frame_addr), already copied in. */
int uvc_vme_start(unsigned int edaddr, int fmt, void *slots, unsigned int slot_stride)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  run_t0 = sceKernelGetSystemTimeLow();
  mb[MB_FB] = edaddr;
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
    LOG("vme: first frame: eDRAM 0x%08x fmt %d, slots %p\n", edaddr, fmt, slots);
  return 0;
}

/* Queue the next frame while the ME is still converting the current one (the ME read the parameters of
 * the current frame when it started). MB_CMD is written last: the ME core starts the queued frame by
 * itself the moment it finishes the current one, with no wait for this thread to be scheduled. The tile
 * counter the ME writes carries the frame number, so the host needs no reset. The frame must already
 * be in its eDRAM half. */
int uvc_vme_arm(unsigned int edaddr, int fmt, void *slots, unsigned int slot_stride)
{
  volatile u32 *mb = HUNC(me_mbox_mem);
  u32 s = seq + 1;

  if (s == 0 || s == MB_QUIT)
    s = 1;
  mb[MB_FB] = edaddr;
  mb[MB_FMT] = (u32)fmt;
  mb[MB_SLOTS] = PHYS(slots);
  mb[MB_SSTRIDE] = slot_stride;
  asm volatile("sync" ::: "memory");
  mb[MB_CMD] = s;
  asm volatile("sync" ::: "memory");
  nseq = s;
  armed = 1;
  return 0;
}

/* The queued frame becomes the current one (host bookkeeping only). */
void uvc_vme_advance(void)
{
  if (armed) {
    seq = nseq;
    armed = 0;
    run_t0 = sceKernelGetSystemTimeLow();
  }
}

int uvc_vme_wait_tiles(unsigned int tiles, unsigned int timeout_us)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  while (mb[MB_TILES] < TILE_KEY(seq, tiles) && !SEQ_DONE(seq)) {
    if (sceKernelGetSystemTimeLow() - run_t0 > timeout_us) {
      if (mb[MB_TILES] >= TILE_KEY(seq, tiles) || SEQ_DONE(seq))
        break;
      LOG("vme: timeout after %u us, ME stage 0x%x, %u of %d tiles done, waiting for %u, frame %u\n",
          sceKernelGetSystemTimeLow() - run_t0, (unsigned int)*HOST_STAGE_PTR, (unsigned int)(mb[MB_TILES] & 0xffu),
          VME_TILES, tiles, (unsigned int)seq);
      return -2;
    }
    sceKernelDelayThread(50);
  }
  return 0;
}

/* 1 once the ME has finished the frame started last (all tiles are in the slots). */
int uvc_vme_is_done(void)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  return SEQ_DONE(seq);
}

int uvc_vme_finish(unsigned int timeout_us)
{
  volatile u32 *mb = HUNC(me_mbox_mem);

  while (!SEQ_DONE(seq)) {
    if (sceKernelGetSystemTimeLow() - run_t0 > timeout_us) {
      if (SEQ_DONE(seq))
        break;
      LOG("vme: timeout after %u us waiting for the end of frame %u, ME stage 0x%x, %u of %d tiles done\n",
          sceKernelGetSystemTimeLow() - run_t0, (unsigned int)seq, (unsigned int)*HOST_STAGE_PTR,
          (unsigned int)(mb[MB_TILES] & 0xffu), VME_TILES);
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
    hp.out2 += pr[PR_OUT2];
    hp.gate += pr[PR_GATE];
    {
      volatile u32 *ev = HUNC(me_ev_mem);
      int q;

      for (q = 0; q < KT_N; q++)
        hp.ev[q] += ev[q];
    }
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

/* One-shot: can the VME DMA read the framebuffer in VRAM directly? vram points at 256 words of the
 * displayed frame. Four address forms are tried by the ME and compared with a CPU read. Returns
 * negative if the ME hung (the caller then drops to the CPU converter). */
int uvc_vme_probe(const void *vram)
{
  volatile u32 *mb = HUNC(me_mbox_mem);
  volatile u32 *pp = HUNC(me_probe_mem);
  volatile u32 *ref = HUNC(me_probe_ref);
  volatile u32 *sent = HUNC(me_probe_sent);
  volatile u32 *cpu = (volatile u32 *)(0xA0000000u | PHYS(vram));
  u32 p = PHYS(vram);
  u32 addr[4];
  int i, k, waited = 0, hung = 0;
  unsigned int distinct = 0;
  u32 nforms = UVC_PROBE_FORM3 ? 4 : 3;
  u32 done;

  for (i = 0; i < PROBE_WORDS; i++) {
    ref[i] = 0x00123456u + (u32)i * 0x00010203u;
    sent[i] = 0xdeadbeefu;
    for (k = 0; k < 4; k++)
      HUNC(me_probe_out[k])[i] = 0x12345678u;
  }
  for (i = 1; i < PROBE_WORDS; i++)
    if (cpu[i] != cpu[i - 1])
      distinct++;
  addr[0] = (PHYS(me_probe_ref)) | 0x40000000u;	/* control: RAM, the form every sample uses */
  addr[1] = (p + 0x00200000u) | 0x40000000u;	/* VRAM mirror +2 MB */
  addr[2] = (p + 0x00400000u) | 0x40000000u;	/* VRAM mirror +4 MB */
  addr[3] = (p + 0x00600000u) | 0x40000000u;	/* VRAM mirror +6 MB */
  for (k = 0; k < 4; k++)
    pp[1 + k] = addr[k];
  pp[5] = 0;
  pp[6] = 0;
  pp[7] = nforms;
  asm volatile("sync" ::: "memory");
  mb[MB_CMD] = MB_PROBE;
  asm volatile("sync" ::: "memory");
  while (mb[MB_DONE] != MB_PROBE) {
    if (++waited > 400) {
      LOG("vme probe: ME did not answer, stuck at stage 0x%x (form %u), %u of %u forms done; dumping the finished ones\n",
          (unsigned int)pp[6], (unsigned int)(pp[6] & 0xff), (unsigned int)pp[5], (unsigned int)nforms);
      hung = 1;
      break;
    }
    sceKernelDelayThread(1000);
  }
  done = hung ? pp[5] : nforms;
  LOG("vme probe: VRAM 0x%08x, %u of %d CPU words differ from their neighbour\n", (unsigned int)p,
      distinct, PROBE_WORDS - 1);
  for (k = 0; k < (int)done; k++) {
    volatile u32 *o = HUNC(me_probe_out[k]);
    u32 m24 = 0, mfull = 0, untouched = 0, zero = 0;

    for (i = 0; i < PROBE_WORDS; i++) {
      u32 want = k == 0 ? ref[i] : cpu[i];
      u32 got = o[i];

      if (got == want)
        mfull++;
      if ((got & 0xffffffu) == (want & 0xffffffu))
        m24++;
      if ((got & 0xffffffu) == (0xdeadbeefu & 0xffffffu))
        untouched++;
      if (got == 0)
        zero++;
    }
    LOG("vme probe: form %d addr 0x%08x: match24 %u/%d, match32 %u/%d, sentinel left %u, zero %u, first out 0x%08x%s\n",
        k, (unsigned int)addr[k], (unsigned int)m24, PROBE_WORDS, (unsigned int)mfull, PROBE_WORDS,
        (unsigned int)untouched, (unsigned int)zero, (unsigned int)o[0],
        k > 0 && m24 >= PROBE_WORDS - 6 && distinct > 16 ? "  <== VRAM READ WORKS" : "");
    /* raw words: ME result vs what the CPU (or, for the control, the RAM buffer) holds */
    LOG("vme probe: form %d raw ME  %08x %08x %08x %08x %08x %08x %08x %08x\n", k,
        (unsigned int)o[0], (unsigned int)o[1], (unsigned int)o[2], (unsigned int)o[3],
        (unsigned int)o[4], (unsigned int)o[5], (unsigned int)o[6], (unsigned int)o[7]);
    LOG("vme probe: form %d want    %08x %08x %08x %08x %08x %08x %08x %08x\n", k,
        (unsigned int)(k == 0 ? ref[0] : cpu[0]), (unsigned int)(k == 0 ? ref[1] : cpu[1]),
        (unsigned int)(k == 0 ? ref[2] : cpu[2]), (unsigned int)(k == 0 ? ref[3] : cpu[3]),
        (unsigned int)(k == 0 ? ref[4] : cpu[4]), (unsigned int)(k == 0 ? ref[5] : cpu[5]),
        (unsigned int)(k == 0 ? ref[6] : cpu[6]), (unsigned int)(k == 0 ? ref[7] : cpu[7]));
    LOG("vme probe: form %d raw ME  @120 %08x %08x %08x %08x  want %08x %08x %08x %08x\n", k,
        (unsigned int)o[120], (unsigned int)o[121], (unsigned int)o[122], (unsigned int)o[123],
        (unsigned int)(k == 0 ? ref[120] : cpu[120]), (unsigned int)(k == 0 ? ref[121] : cpu[121]),
        (unsigned int)(k == 0 ? ref[122] : cpu[122]), (unsigned int)(k == 0 ? ref[123] : cpu[123]));
  }
  return hung ? -1 : 0;
}
