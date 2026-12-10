/*
 * me_csc.c - runs the 8888 / 5551 / 565 -> YUY2 pixel conversion of the capture on the Media Engine (see include/me_csc.h).
 *
 * The code is put on the ME after MIST (Media Engine Injected Syscall using Transfer) by m-c/d, MIT licensed
 * (third_party/MIST-LICENSE.md): the ME is NOT reset; one word is written into slot 13 of the ME syscall table,
 * with Sony's ME command 0x6A on the PSP-1000 (see me_open()), through the Sc2Me DMACPlus channel on other models. The slot is NOT triggered the MIST way: each job is command 13 of Sony's
 * own ME call (sceMeCore, me_wrapper.prx), which shares the ME with the game's calls.
 *
 * Split of the work:
 *   SC  has the DMACPlus Sc2Me channel copy the raw VRAM rows into a block of the ME's own heap (edram_load; the
 *       block comes from Sony's sceMeMalloc, see ed_alloc, so it overlaps nothing the game's codecs hold), writes
 *       the carry in, triggers, waits, reads the carry out, and does everything USB.
 *   ME  reads that block, converts every pixel, writes it into the USB chunk buffer in main RAM (src/me_csc_me.S).
 * The ME does not read VRAM: no MIST sample does, and on the ME the 0x04xxxxxx/0x44xxxxxx range is the VME,
 * not the GE's VRAM. Main RAM through the uncached alias is what the probe proved the ME can write.
 *
 * Completion is judged by the mailbox (done = the job number) after Sony's call returns.
 *
 * No fallback anywhere. A failure is logged once, with the SRAM crumb that says where the ME stopped, and
 * every call after that fails with ME_CSC_ERR_NOT_READY.
 */

#include <stdint.h>
#include <string.h>
#include <pspkernel.h>
#include <pspintrman.h>
#include <psploadcore.h>
#include <psputils.h>
#include <pspsysmem_kernel.h>
#include "log.h"
#include "me_csc.h"

typedef unsigned int mu32;	/* as in the probe; the API takes uint32_t (= u32 in main.c) */

/* Provided by stubs/LoadCoreForKernel.S (kernel import; NIDs as in the SDK's LoadCoreForKernel.S). The same
 * prototypes as psploadcore.h. */
extern int sceKernelGetModuleIdListForKernel(SceUID *mod_id_list, u32 size, u32 *mod_count, u32 user_mods_only);
extern SceModule *sceKernelFindModuleByUID(SceUID modid);

#define MH(addr)		(*(volatile mu32 *)(addr))
#define SYNC()			__asm__ volatile("sync" ::: "memory")

/* Main-RAM address as the DMAC wants it (0x08xxxxxx), from any alias. */
#define PHYS(p)			((mu32)(p) & 0x1FFFFFFFu)
/* Uncached kernel alias: what both CPUs use for the mailbox, the staging buffer and the chunk buffer. */
#define UNCACHED(p)		(0xA0000000u | PHYS(p))

/* ME core image: the witness word picks the syscall table (me-core-mapper.h, me-mist.c). */
#define ME_CORE_WITNESS_ADDR	0x88300018u
#define ME_CORE_WITNESS_UNC	0xA8300018u	/* the same word, uncached: what the environment check reads */
#define WITNESS_IMG		0x279C1D44u	/* PSP-1000 */
#define WITNESS_T2		0x279C637Cu	/* slim and later */
#define SYSCALL_TABLE_IMG	0x0018A210u	/* ME-local addresses */
#define SYSCALL_TABLE_T2	0x003CE870u
#define SYSCALL_SLOT		13

#define ME_SRAM_PARAMS		0xBFC00600u
#define ME_SRAM_704		0xBFC00704u
#define RESET_REG		0xBC10004Cu
#define ME_CLK_REG		0xBC100050u


#define DMAP_INT_STATUS_A	0xBC800008u
#define DMAP_INT_STATUS_B	0xBC800010u
#define DMAP_SC2ME		0xBC800180u
#define DMAP_ME2SC		0xBC8001A0u
#define DMAP_SRC		0x00u
#define DMAP_DST		0x04u
#define DMAP_NEXT		0x08u
#define DMAP_CTRL		0x0Cu
#define DMAP_STATUS		0x10u
#define DMA_TIMEOUT_US		50000u

/* Bit 31 (terminal count interrupt enable) is NOT set: our transfers raise no interrupt and set no bit in the shared
 * DMACPlus status registers, so there is nothing of ours to acknowledge there and nothing of anyone else's is touched
 * (the completion is the channel's enable bit going clear). See the comment at dma_run_ex(). */
#define DMA_CTRL(idst, isrc, mdst, msrc, width, size) \
	(((mu32)(idst) << 27) | ((mu32)(isrc) << 26) | ((mu32)(mdst) << 25) | \
	 ((mu32)(msrc) << 24) | ((mu32)(width) << 21) | ((mu32)(width) << 18) | (1u << 15) | \
	 (1u << 12) | (mu32)(size))
#define DMA_CTRL_SC2ME(width, size)	DMA_CTRL(0, 0, 1, 0, width, size)
#define DMA_CTRL_ME2SC(width, size)	DMA_CTRL(0, 0, 0, 1, width, size)
#define DMA_WIDTH_4		2

/* The chunk's raw rows are copied from VRAM into the ME's eDRAM by the DMACPlus Sc2Me channel (one linked transfer
 * per row, rows packed), as the VME branch does, and the ME reads them from there. The main CPU copies nothing. */
/* The chunk's block in the ME's memory is NOT a fixed address: it is allocated from the ME's own heap with Sony's
 * sceMeMalloc (ME command 0x180, through the same locked call as every ME call, see ed_alloc()), so it can never
 * overlap what the game's codecs hold. ed_stage is its ME-local address (64-byte aligned). */
#define LLI_WORDS		8u		/* one list item: src, dst, next, ctrl, status, 3 spare */
#define LLI_BYTES		32u
/* Sc2Me control word of the VME branch's linked transfers: dst is the ME bus, width in src and dst, burst 4 beats */
#define DP_CTRL_WORD(w, n)	((1u << 25) | ((mu32)(w) << 21) | ((mu32)(w) << 18) | (1u << 15) | (1u << 12) | (mu32)(n))

#define ROW_PIXELS		480
#define MAX_ROWS		8
#define STAGING_WORDS		(MAX_ROWS * ROW_PIXELS)
#define MASK_HALFWORDS		1024u		/* one VME run */
#define MASK_BYTES		(MASK_HALFWORDS * 2u)
/* Main RAM kept for the staging block: only the DMACPlus list of one chunk (one 32-byte item per row). The raw rows
 * and the parity mask are in the ME's eDRAM (see ed_alloc), not here. */
#define STAGING_BYTES		(MAX_ROWS * LLI_BYTES + MASK_BYTES)	/* DMACPlus list + parity mask */
#define ED_BYTES		(MAX_ROWS * ROW_PIXELS * 4u)
/* two chunk blocks back to back (ED_BYTES is a multiple of 64): the DMACPlus fills one while the ME converts the
 * other, as the VME branch's two eDRAM frames do. 128 bytes: room to start on a 64-byte line and own the last
 * line whole. */
#define ED_ALLOC_BYTES		(2u * ED_BYTES + 128u)
#define ME_CMD_MALLOC		0x180			/* sceMeMemory_driver 92D3BAA1 (me_wrapper.prx) */
#define ME_CMD_FREE		0x181			/* sceMeMemory_driver 6ED69327 */
#define ME_EDRAM_SIZE		0x00200000u

/*
 * The environment check (see ME_CSC.md, "The second hardware log"). The ME is not ours: the game can reload
 * it (loading its video / audio codec modules boots a different ME image), which puts the original syscall
 * table back, slot 13 included, and leaves our trigger pointing at nothing. Before every trigger the SC checks
 * three things, and only if all are as they were when the code was injected does it touch the shared ME
 * mailbox (SRAM) at all:
 *   - the ME core image's witness word in main RAM (a different image = a reload),
 *   - slot 13 itself, read with Sony's ME command 0x6A through the locked ME call (PSP-1000 image; no DMACPlus
 *     access: see slot_read()), through the Me2Sc channel on other images,
 *   - the set of loaded modules (the codec modules are loaded some time BEFORE the ME is rebooted).
 * Any difference: no trigger, state "paused". Once the three stay the same for SETTLE_US the ME is judged
 * stable: if the slot still holds our word the capture goes on, if the slot was reset to what it held
 * originally the word is injected again (at most MAX_REINJECT times in all); anything else is final.
 */
#define SETTLE_US		2000000u
#define MAX_REINJECT		3
#define REINJECT_AFTER_RELOAD	1		/* 0: after a reload leave the ME alone for good (the picture stops) */
#define MAX_MODS		128
/* Recovery. A failure of the ME's DMA window (the game's menu -> game transition does it) is not final: the ME
 * is left alone and looked at again, SETUP_RETRY_US apart (growing to SETUP_RETRY_MAX_US), and DMA_RETRY_US
 * apart while paused (each failed look costs DMA_TIMEOUT_US). When OBS starts the stream again, everything
 * that is not a running job starts over (me_csc_stream_restart()). */
#define SETUP_RETRY_US		1000000u
#define SETUP_RETRY_MAX_US	8000000u
#define DMA_RETRY_US		1000000u

extern const mu32 me_csc_blob_start[];
extern const mu32 me_csc_blob_end[];

/* Mailbox in the USER partition, 64-byte aligned. Both CPUs touch it through the uncached alias only.
 * Every word up to vm[] is used by src/me_csc_me.S at these offsets. */
struct csc_mbx {
	volatile mu32 seq;		/*  0 SC -> ME: job number, 0 = no job */
	volatile mu32 src;		/*  4 SC -> ME */
	volatile mu32 dst;		/*  8 SC -> ME */
	volatile mu32 npix;		/* 12 SC -> ME */
	volatile mu32 entered;		/* 16 ME -> SC */
	volatile mu32 done;		/* 20 ME -> SC */
	volatile mu32 cpuid;		/* 24 ME -> SC */
	volatile mu32 runs;		/* 28 ME -> SC */
	volatile mu32 ticks;		/* 32 ME -> SC */
	volatile mu32 meview[5];	/* 36..52 ME -> SC: the ME's own reads of 0xBC100050, 40, 58, 4C, 70 */
	volatile mu32 clk;		/* 56 SC -> ME: bits to OR into the ME's 0xBC100050 (0 = leave it alone) */
	volatile mu32 clk_after;	/* 60 ME -> SC: the ME's read of 0xBC100050 after that */
	volatile mu32 inj[8];		/* Sc2Me DMA source (slot word) */
	volatile mu32 qb[8];		/* 96..127 ME -> SC: the 0xBCC00000 block: [0..2] 00/30/40 before, [3..5] after, [6] applied */
	volatile mu32 rb[16];		/* Me2Sc DMA destination (slot read-back) */
	volatile mu32 vm[22];		/* 192.. the VME job (see me_csc_me.S): [0] result, [2] [4] [5] [6] ticks: register reset / pixel DMA
					 * in / kernel / result DMA out ([1] SC -> ME: parity mask address, [3] SC -> ME: format 0 = 8888, 1 = 5551, 2 = 565, 3 = 4444), [7..10] 0x440FF000/04 and 0xBC100050/54 at entry, [11] 0x440FF000
					 * at the end, [12..20] saved DMAC registers, [21] VME runs of the job */
} __attribute__((aligned(64)));

_Static_assert(__builtin_offsetof(struct csc_mbx, ticks) == 32 && __builtin_offsetof(struct csc_mbx, clk) == 56 &&
	       __builtin_offsetof(struct csc_mbx, qb) == 96 && __builtin_offsetof(struct csc_mbx, rb) == 128 &&
	       __builtin_offsetof(struct csc_mbx, vm) == 192 && sizeof(struct csc_mbx) == 320,
	       "struct csc_mbx does not match me_csc_me.S");

/* 0 = not set up yet, 1 = ready, 2 = paused (the ME changed under us; the ME is left alone and re-checked),
 * -1 = failed (for good), -2 = shut down */
static int state;
static SceUID blk_uid = -1, code_uid = -1;
static struct csc_mbx *mbx;		/* cached alias of the mailbox; the staging buffer follows it */
static mu32 staging_phys;
static mu32 mask_phys;			/* the YUY2 parity mask (1024 halfwords), behind the DMACPlus list, in main RAM */
static mu32 code_entry;			/* what goes into the slot: 0x80000000 | physical address of the copy */
static mu32 slot_addr;			/* ME-local address of slot 13 */
static mu32 slot_orig;			/* what the slot held before the latest injection (put back at shutdown) */
static int slot_orig_valid;
static mu32 slot_first;			/* what the slot held at the very first injection: "unused", the only value
					 * a re-injection is allowed to overwrite */
static int slot_first_valid;
static int injected;			/* the slot write was started: the slot may point at our code */
static mu32 ed_raw, ed_stage;		/* the ME-heap block: pointer sceMeMalloc returned, and the aligned ME-local start */
static mu32 ed_cur;			/* the half the latest completed load wrote: what the ME converts next */
#define ED_OTHER(a)		((a) == ed_stage ? ed_stage + ED_BYTES : ed_stage)

/* A load started ahead of time (me_csc_preload) into the half the ME is not converting. The linked list stays in
 * the staging block until the transfer is finished or dropped; the Sc2Me channel runs one transfer at a time. */
static struct {
	int valid;
	const void *src;
	int step;
	unsigned int nrows;
	int fmt;
	mu32 dst, prev, l0, l1, l3, t0;
} pre;
static void pre_drop(void);

/* The ME environment as it was when the slot was last known to be ours (see env_sample()). */
static mu32 witness0;
static unsigned int mods_n;
static mu32 mods_sum;
static SceUID mods_base[MAX_MODS], mods_cur[MAX_MODS];
static unsigned int reinjects, pauses;
static mu32 seqno;
static int busy;			/* a job was triggered and is not known to be finished */
static mu32 loaded_npix;
static int loaded_fmt;			/* ME_CSC_FMT_* of the loaded chunk */
static unsigned int loaded_bpp;		/* bytes per source pixel of the loaded chunk: 4 = 8888, 2 = 5551 / 565 */
static const char *const fmt_names[ME_CSC_FMT_N] = { "8888", "5551", "565", "4444" };
#define FMT_NAME(f)		((unsigned int)(f) < ME_CSC_FMT_N ? fmt_names[f] : "?")
static mu32 setup_retry_at, setup_retry_gap;	/* state 0: no setup attempt before this time */
static int setup_tries;
static mu32 dma_retry_at;			/* paused, slot unreadable: no look before this time */
static volatile int restart_req;		/* set by me_csc_stream_restart() */
static void restart_apply(void);
static unsigned int reinject_session;		/* re-injections since the stream (re)started */

#define MBX			((volatile struct csc_mbx *)UNCACHED(mbx))
#define STAGING			((volatile mu32 *)(0xA0000000u | staging_phys))

/* per statistics period */
static struct {
	unsigned int jobs, jobs_fmt[ME_CSC_FMT_N], wait_us, wait_max_us, ticks, load_us, pre_hit, pre_miss;
	unsigned int runs0;
	unsigned int t_reset, t_in, t_kern, t_out, vme_runs, vme_busy;	/* ME ticks of the VME job's phases, summed */
} st;

static mu32 hw_log_t;
static int quiet_logged;		/* the 0xBCC00000 before/after values were logged for this injection */

static inline mu32 now_us(void)
{
	return sceKernelGetSystemTimeLow();
}

static inline mu32 rd(mu32 addr)
{
	mu32 v = MH(addr);

	SYNC();
	return v;
}

#if UVC_DEBUG
/* Read-only snapshot of what the SC can see of the ME's power and DMA state. Logged when the ME is set up (the
 * good state) and when its DMA window fails (the bad one): the difference is the evidence for why it dies.
 * From the decompiled LOWIO.PRX / me_wrapper.prx of the PSP-1000 firmware:
 *   0xBC10004C  reset register: bit 2 (0x04) ME, bit 4 (0x10) VME, bit 5 (0x20) AVC; set = held in reset
 *   0xBC100050  bus clock enable: bit 0 = ME bus clock (sceSysregMeBusClockEnable / Disable); working state DE3F
 *   0xBC100070  bit 2 (0x04) = AVC (video codec) power, switched by sceMePowerControlAvcPower
 *   0xBFC00718  ME SRAM mirror of that AVC power bit, written by the same function
 *   0xBFC00700 / 704 / 71C  ME SRAM words used by Sony's ME handshake and by MIST */
static void log_hw(const char *why)
{
	LOGNOW("me_csc: hw[%s]: reset(4C)=%08X busclk(50)=%08X 58=%08X avcpower(70)=%08X | sram 700=%08X 704=%08X "
	       "718=%08X 71C=%08X | dmac sc2me st=%08X me2sc st=%08X irq=%08X/%08X | witness %08X\n", why,
	       rd(0xBC10004Cu), rd(0xBC100050u), rd(0xBC100058u), rd(0xBC100070u), rd(0xBFC00700u), rd(0xBFC00704u),
	       rd(0xBFC00718u), rd(0xBFC0071Cu), rd(DMAP_SC2ME + DMAP_STATUS), rd(DMAP_ME2SC + DMAP_STATUS),
	       rd(DMAP_INT_STATUS_A), rd(DMAP_INT_STATUS_B), rd(ME_CORE_WITNESS_UNC));
}

/* The same snapshot for the 5-second report, through the ring buffer (LOG). log_hw() writes with LOGNOW, which
 * opens, writes and closes the log file on the calling thread; called from the video thread every 5 s that
 * stalled the video for 0.4 s to 13 s (the capture shows every stall starting at one of these lines). Two
 * lines because one LOG line is limited to 256 characters. */
static void log_hw_stats(void)
{
	LOG("me_csc: hw[stats]: reset(4C)=%08X busclk(50)=%08X 58=%08X avcpower(70)=%08X | sram 700=%08X 704=%08X "
	    "718=%08X 71C=%08X\n", rd(0xBC10004Cu), rd(0xBC100050u), rd(0xBC100058u), rd(0xBC100070u),
	    rd(0xBFC00700u), rd(0xBFC00704u), rd(0xBFC00718u), rd(0xBFC0071Cu));
	LOG("me_csc: hw[stats]: dmac sc2me st=%08X me2sc st=%08X irq=%08X/%08X | witness %08X\n",
	    rd(DMAP_SC2ME + DMAP_STATUS), rd(DMAP_ME2SC + DMAP_STATUS), rd(DMAP_INT_STATUS_A),
	    rd(DMAP_INT_STATUS_B), rd(ME_CORE_WITNESS_UNC));
}

/* Every word of the sysreg block 0xBC100040..7C and of the ME SRAM mailbox area 0xBFC00700..2C, on short lines.
 * Diffing the "setup ok" dump against a "dma timeout" dump shows everything the SC can read that changed. */
static void log_dump(const char *why)
{
	mu32 a;

	for (a = 0xBC100040u; a < 0xBC100080u; a += 0x20u)
		LOGNOW("me_csc: dump[%s] %08X: %08X %08X %08X %08X %08X %08X %08X %08X\n", why, a, rd(a), rd(a + 4),
		       rd(a + 8), rd(a + 12), rd(a + 16), rd(a + 20), rd(a + 24), rd(a + 28));
	LOGNOW("me_csc: dump[%s] BFC00700: %08X %08X %08X %08X %08X %08X %08X %08X | BFC00720: %08X %08X\n", why,
	       rd(0xBFC00700u), rd(0xBFC00704u), rd(0xBFC00708u), rd(0xBFC0070Cu), rd(0xBFC00710u), rd(0xBFC00714u),
	       rd(0xBFC00718u), rd(0xBFC0071Cu), rd(0xBFC00720u), rd(0xBFC00724u));
	/* the RPC mailbox the game's own ME calls use (cmd at 600, args 608..624, result 628) */
	LOGNOW("me_csc: dump[%s] BFC00600: %08X %08X %08X %08X %08X %08X %08X %08X | 620: %08X %08X %08X %08X\n", why,
	       rd(0xBFC00600u), rd(0xBFC00604u), rd(0xBFC00608u), rd(0xBFC0060Cu), rd(0xBFC00610u), rd(0xBFC00614u),
	       rd(0xBFC00618u), rd(0xBFC0061Cu), rd(0xBFC00620u), rd(0xBFC00624u), rd(0xBFC00628u), rd(0xBFC0062Cu));
}
#else
static inline void log_hw(const char *why) { (void)why; }
static inline void log_hw_stats(void) { }
static inline void log_dump(const char *why) { (void)why; }
#endif

/*
 * One DMACPlus transfer, started the way dmacplus.h does it, waited for with a timeout.
 *
 * The channel's status word (offset 0x10): bit 0 is "channel enabled", i.e. a transfer is running; writing 1
 * starts one and the hardware clears the bit when it is done. The other bits are configuration: the first
 * hardware log found 0x0000C000 in the Sc2Me channel (bit 0 clear: idle; bits 14-15 left by the game or the
 * system). So only bit 0 means busy, and only bit 0 is waited on. The transfer is started with exactly 1, as
 * dmacplus.h and the probe (which ran on hardware) do, and the previous configuration bits are put back
 * afterwards with bit 0 clear, so the channel is left as it was found. A running transfer of someone else is
 * never overwritten. Returns 0, or -1 (busy before the start, or timed out: the channel is then stopped).
 */
#define DMAP_ENABLE		1u

/* Start one transfer: waits (up to DMA_TIMEOUT_US) for the channel to be idle, then programs and enables it in one\n * step with interrupts off. *prevp gets the status the channel had, for dma_finish() to put back. */
/* A transfer that timed out is NEVER aborted (see dma_finish()): the channel is left exactly as the hardware has it.
 * While its enable bit stays set, starting another transfer on it can only fail, so after a timeout the channel
 * is marked stuck and further starts return -2 at once (no 50 ms wait per chunk) until it goes idle by itself, or
 * DMA_RETRY_US has passed (then one more bounded wait, in case it is only slow). */
static mu32 dma_stuck_t[2];
static unsigned char dma_stuck[2];
#define DMA_STUCK_IDX(chan)	((chan) == DMAP_SC2ME ? 0 : 1)

static int dma_start_ex(mu32 chan, mu32 src, mu32 dst, mu32 next, mu32 ctrl, mu32 *prevp)
{
	unsigned int intr;
	mu32 t0 = now_us(), st0;
	const int si = DMA_STUCK_IDX(chan);

	if (dma_stuck[si]) {
		if (!(rd(chan + DMAP_STATUS) & DMAP_ENABLE)) {
			dma_stuck[si] = 0;
			LOGNOW("me_csc: dma: channel %08X went idle by itself (status %08X)\n", chan, rd(chan + DMAP_STATUS));
		} else if ((mu32)(t0 - dma_stuck_t[si]) < DMA_RETRY_US) {
			return -2;
		}
	}

	/* The busy check and the start are one step with interrupts off, so a transfer another thread starts
	 * in between cannot have its registers overwritten. */
	for (;;) {
		intr = sceKernelCpuSuspendIntr();
		st0 = rd(chan + DMAP_STATUS);
		if (!(st0 & DMAP_ENABLE))
			break;
		sceKernelCpuResumeIntrWithSync(intr);
		if ((mu32)(now_us() - t0) >= DMA_TIMEOUT_US) {
			LOGNOW("me_csc: dma: channel %08X running (status %08X) for %u us, not started\n", chan, st0,
			       DMA_TIMEOUT_US);
			dma_stuck[si] = 1;
			dma_stuck_t[si] = now_us();
			return -1;
		}
		sceKernelDelayThread(100);
	}
	dma_stuck[si] = 0;
	*prevp = st0;

	MH(chan + DMAP_SRC) = src;
	MH(chan + DMAP_DST) = dst;
	MH(chan + DMAP_NEXT) = next;
	MH(chan + DMAP_CTRL) = ctrl;
	MH(chan + DMAP_STATUS) = DMAP_ENABLE;
	SYNC();
	sceKernelCpuResumeIntrWithSync(intr);
	return 0;
}

/* Wait for a transfer dma_start_ex() started at t0 (completion = the enable bit going clear) and restore the
 * channel's configuration as it was found. */
static int dma_finish(const char *what, mu32 chan, mu32 prev, mu32 src, mu32 dst, mu32 ctrl, int quiet, mu32 t0)
{
	mu32 st0;

	while ((st0 = rd(chan + DMAP_STATUS)) & DMAP_ENABLE) {
		if ((mu32)(now_us() - t0) >= DMA_TIMEOUT_US) {
			/* NOT aborted: clearing the enable bit of a transfer that is half done on a gated bus is what
			 * left the channel at 0xC00x with the game's video codec waiting behind it (the logs of the
			 * cinematic runs). The transfer may still complete later; its destination (a chunk block in the
			 * ME's eDRAM) is ours and nobody reads it before the next successful load. The caller fails
			 * the frame. */
			const int si = DMA_STUCK_IDX(chan);

			dma_stuck[si] = 1;
			dma_stuck_t[si] = now_us();
			LOGNOW("me_csc: dma %s: TIMEOUT after %u us (status %08X), channel left alone; src=%08X dst=%08X "
			       "ctrl=%08X\n", what, DMA_TIMEOUT_US, st0, src, dst, ctrl);
			if (!quiet || (mu32)(now_us() - hw_log_t) >= 4000000u) {
				hw_log_t = now_us();
				log_hw("dma timeout");
				log_dump("dma timeout");
			}
			return -1;
		}
		__asm__ volatile("nop;nop;nop;nop;nop;nop;nop");
	}
	/* The channel's configuration as it was found. The shared status registers 0xBC800008 / 0xBC800010 are NOT
	 * written: they acknowledge the DMACPlus interrupt of every channel, and Sony's interrupt handler
	 * (LOWIO.prx sub_0512C) reads each channel's bit there to call that channel's completion handler. The
	 * clearPendingOperations() of the samples (0xFFFFFFFF into both) throws away every pending completion of
	 * everybody else, about 1000 times a second here; a game's waiting thread then never wakes. With the terminal
	 * count interrupt off (DMA_CTRL) nothing of ours is pending, so nothing needs clearing. */
	MH(chan + DMAP_STATUS) = prev & ~DMAP_ENABLE;
	SYNC();
	if (!quiet)
		LOGNOW("me_csc: dma %s: done in %u us (status before %08X, after %08X, restored %08X)\n", what,
		       (unsigned int)(now_us() - t0), prev, st0, prev & ~DMAP_ENABLE);
	return 0;
}

/* Wait for a started-ahead load and forget it (its data is not wanted, or the Sc2Me channel is needed). */
static void pre_drop(void)
{
	if (!pre.valid)
		return;
	pre.valid = 0;
	(void)dma_finish("preload dropped", DMAP_SC2ME, pre.prev, pre.l0, pre.l1, pre.l3, 1, pre.t0);
}

static int dma_run_ex(const char *what, mu32 chan, mu32 src, mu32 dst, mu32 next, mu32 ctrl, int quiet)
{
	mu32 prev, t0;
	int sr;

	if (chan == DMAP_SC2ME)
		pre_drop();
	sr = dma_start_ex(chan, src, dst, next, ctrl, &prev);
	if (sr < 0) {
		if (sr == -1)	/* -2: the channel is known to be stuck, which was logged when it got stuck */
			LOGNOW("me_csc: dma %s: not started\n", what);
		return -1;
	}
	t0 = now_us();
	return dma_finish(what, chan, prev, src, dst, ctrl, quiet, t0);
}

static inline int dma_run(const char *what, mu32 chan, mu32 src, mu32 dst, mu32 ctrl, int quiet)
{
	return dma_run_ex(what, chan, src, dst, 0, ctrl, quiet);
}

/* One word of ME eDRAM -> *out (*out is left alone on failure). quiet: no log line on success (the
 * per-job slot check). */
static int me_read_word(const char *what, mu32 me_addr, mu32 *out, int quiet)
{
	volatile struct csc_mbx *m = MBX;

	m->rb[0] = 0xA5A5A5A5u;
	SYNC();
	if (dma_run(what, DMAP_ME2SC, me_addr, PHYS(&mbx->rb[0]), DMA_CTRL_ME2SC(DMA_WIDTH_4, 1), quiet) < 0)
		return -1;
	*out = m->rb[0];
	return 0;
}

/* One word -> ME eDRAM (the slot). */
static int me_write_word(const char *what, mu32 me_addr, mu32 value)
{
	volatile struct csc_mbx *m = MBX;

	m->inj[0] = value;
	SYNC();
	return dma_run(what, DMAP_SC2ME, PHYS(&mbx->inj[0]), me_addr, DMA_CTRL_SC2ME(DMA_WIDTH_4, 1), 0);
}

/* The raw rows of one chunk: VRAM -> the ME memory block at ed_stage, rows packed (480 pixels each), by the Sc2Me channel
 * walking a linked list of one item per row (the VME branch's transfer). The list lives in the first
 * nrows * 32 bytes of the staging block, which this path does not otherwise use. Returns when the copy is
 * complete (that is the snapshot the display check judges), or < 0. */
/* Writes the list of one chunk's row transfers (src rows -> the block at dst) into the staging block. */
static void edram_list(const void *src, int step, unsigned int nrows, unsigned int bpp, mu32 dst, mu32 *w)
{
	volatile mu32 *l = STAGING;
	const mu32 rb = ROW_PIXELS * bpp, s0 = PHYS(src), astep = (mu32)(step < 0 ? -step : step);
	mu32 a = s0 | astep | rb | dst, wb, n, r;

	wb = !(a & 15u) ? 4u : !(a & 7u) ? 3u : 2u;	/* VRAM rows are at least word aligned */
	n = rb >> wb;
	for (r = 0; r < nrows; r++) {
		volatile mu32 *e = l + r * LLI_WORDS;

		e[0] = (mu32)((int)s0 + (int)r * step);
		e[1] = dst + r * rb;
		e[2] = r + 1 < nrows ? staging_phys + (r + 1) * LLI_BYTES : 0;
		e[3] = DP_CTRL_WORD(wb, n);
		e[4] = 1;
	}
	SYNC();
	w[0] = l[0];
	w[1] = l[1];
	w[2] = l[2];
	w[3] = l[3];
}

static int edram_load(const void *src, int step, unsigned int nrows, unsigned int bpp, mu32 dst)
{
	mu32 w[4];

	edram_list(src, step, nrows, bpp, dst, w);
	return dma_run_ex("rows to eDRAM", DMAP_SC2ME, w[0], w[1], w[2], w[3], 1);
}


/*
 * Sony's own ME call (me_wrapper.prx, stubs/sceMeCore_driver.S). It locks the SceMediaEngineRpc mutex, writes
 * cmd to 0xBFC00600 and a0..a7 to 0xBFC00608..0624, interrupts the ME, sleeps until the ME's reply interrupt
 * sets its event flag, reads 0xBFC00628 and unlocks. The game's ME calls go through the same function, so the
 * two take turns and every reply is consumed by the call that caused it. cmd = syscall table index. There is
 * no timeout: if the ME does not reply, this does not return (see the watchdog).
 */
extern int sceMeCore_driver_FA398D71(int cmd, int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7);

/*
 * The chunk's block in the ME's memory comes from the ME's own heap: Sony's sceMeMalloc is ME command 0x180
 * (sceMeMemory_driver_92D3BAA1 in me_wrapper.prx: FA398D71(0x180, size)), sceMeFree 0x181. It goes through the same
 * locked call as every ME call, so it takes its turn with the game's, and the heap is the one the game's codecs
 * allocate from: a block it hands out is not in use by anyone. Nothing is guessed about which ME addresses are free.
 *
 * The heap belongs to one ME instance: a reloaded ME has a new heap, so the block is allocated again after every
 * re-injection and never written to before that. Needs no running job of ours (busy == 0).
 */
static int ed_alloc(void)
{
	mu32 phys, a;
	int p;

	if (ed_stage)
		return 0;
	p = sceMeCore_driver_FA398D71(ME_CMD_MALLOC, (int)ED_ALLOC_BYTES, 0, 0, 0, 0, 0, 0, 0);
	phys = (mu32)p & 0x1FFFFFFFu;
	LOGNOW("me_csc: sceMeMalloc(%u) returned %08X (physical %08X)\n", ED_ALLOC_BYTES, (mu32)p, phys);
	if (p == 0)
		return -1;
	if (phys + ED_ALLOC_BYTES > ME_EDRAM_SIZE) {
		/* the heap is not in the ME's eDRAM: the Sc2Me DMA cannot write there. Give the block back. */
		LOGNOW("me_csc: the ME heap block is not in the ME's eDRAM (physical %08X); released\n", phys);
		sceMeCore_driver_FA398D71(ME_CMD_FREE, p, 0, 0, 0, 0, 0, 0, 0);
		return -1;
	}
	a = (phys + 63u) & ~63u;

	ed_raw = (mu32)p;
	ed_stage = a;
	LOGNOW("me_csc: chunk blocks in the ME's eDRAM at %08X..%08X and %08X..%08X\n", a, a + ED_BYTES - 1, a + ED_BYTES,
	       a + 2 * ED_BYTES - 1);
	return 0;
}

static void ed_free(void)
{
	pre_drop();
	if (!ed_stage)
		return;
	sceMeCore_driver_FA398D71(ME_CMD_FREE, (int)ed_raw, 0, 0, 0, 0, 0, 0, 0);
	ed_cur = 0;
	ed_raw = ed_stage = 0;
}

#if UVC_DEBUG
/* A call that never returns cannot log itself: a small thread does it, once. */
#define STUCK_US		1000000u
static volatile mu32 call_t0, call_seq;
static volatile int in_call, wd_run;
static SceUID wd_thid = -1;
static void log_me_state(const char *why);

static int watchdog(SceSize args, void *argp)
{
	(void)args;
	(void)argp;
	while (wd_run) {
		sceKernelDelayThread(100000);
		if (in_call && (mu32)(now_us() - call_t0) >= STUCK_US) {
			LOGNOW("me_csc: STUCK: job %u, the ME call has not returned (done=%u)\n", call_seq, MBX->done);
			log_me_state("STUCK");
			break;
		}
	}
	return 0;
}

static void watchdog_start(void)
{
	if (wd_thid >= 0)
		return;
	wd_run = 1;
	wd_thid = sceKernelCreateThread("uvc_me_wd", watchdog, 0x20, 0x1000, 0, NULL);
	if (wd_thid >= 0 && sceKernelStartThread(wd_thid, 0, NULL) < 0) {
		sceKernelDeleteThread(wd_thid);
		wd_thid = -1;
	}
	if (wd_thid < 0)
		LOGNOW("me_csc: no watchdog thread: a call that hangs will not be reported\n");
}

static void watchdog_stop(void)
{
	wd_run = 0;
	if (wd_thid >= 0) {
		sceKernelWaitThreadEnd(wd_thid, NULL);
		sceKernelDeleteThread(wd_thid);
		wd_thid = -1;
	}
}
#else
static inline void watchdog_start(void) { }
static inline void watchdog_stop(void) { }
#endif

/*
 * The environment check: is the ME still the one our code was injected into? (See the comment at SETTLE_US.)
 * It never writes to the ME's SRAM and never triggers anything: it reads the ME core image's witness word, the
 * set of loaded modules, and slot 13 through the Me2Sc channel (no log line on success: it runs per chunk).
 */
#define ENV_WITNESS	1u	/* the ME core image changed */
#define ENV_SLOT	2u	/* slot 13 does not hold our word */
#define ENV_MODULES	4u	/* the set of loaded modules changed */
#define ENV_DMA		8u	/* slot 13 could not be read */

struct env {
	mu32 wit, slot, nmods, msum;
	unsigned int bad;
};

static int slot_read(const char *what, mu32 me_addr, mu32 *out, int quiet);
static int slot_write(const char *what, mu32 me_addr, mu32 value);

/* The per-chunk slot check no longer goes through DMACPlus (see slot_read()), so a dead DMA window to the ME is not
 * noticed by it any more. It is noticed where the window is used: a row copy (or the first allocation's copy) that
 * times out sets this, which makes env_sample() report ENV_DMA until me_open() has seen the window answer again.
 * That reuses the whole pause / probe / settle recovery below. */
static int win_dead;

static struct env pz;		/* the last sample while paused */
static mu32 pz_t;		/* when it last differed from the one before */

/* The loaded modules: their uids into ids[] (zero terminated), their count and an order independent sum. */
static int mods_snapshot(SceUID *ids, unsigned int *cnt, mu32 *sum)
{
	u32 n = 0;
	unsigned int i, got;
	mu32 s = 0;

	memset(ids, 0, MAX_MODS * sizeof(SceUID));
	if (sceKernelGetModuleIdListForKernel(ids, MAX_MODS, &n, 0) < 0)
		return -1;
	got = n < MAX_MODS ? n : MAX_MODS;
	for (i = 0; i < got; i++)
		s += (mu32)ids[i] * 2654435761u;
	*cnt = n;
	*sum = s;
	return 0;
}

static void env_sample(struct env *e)
{
	e->bad = 0;
	e->slot = 0;
	e->wit = rd(ME_CORE_WITNESS_UNC);
	if (mods_snapshot(mods_cur, &e->nmods, &e->msum) < 0)
		e->nmods = e->msum = 0xFFFFFFFFu;
	/* Not while the core image differs from the one injected into: that ME is being (re)loaded, nothing is asked of
	 * it until it has been stable for SETTLE_US (paused_poll() reads the slot then). */
	if (e->wit != witness0)
		e->bad |= ENV_WITNESS;
	else if (slot_read("slot check", slot_addr, &e->slot, 1) < 0)
		e->bad |= ENV_DMA;
	else if (e->slot != code_entry)
		e->bad |= ENV_SLOT;
	if (e->nmods != mods_n || e->msum != mods_sum)
		e->bad |= ENV_MODULES;
	if (win_dead && !(e->bad & ENV_WITNESS))
		e->bad |= ENV_DMA;
}

#if UVC_DEBUG
/* The modules that appeared / vanished since the baseline (mods_cur is the latest snapshot). */
static void mods_log_diff(void)
{
	unsigned int i, j, shown = 0;

	for (i = 0; i < MAX_MODS && mods_cur[i]; i++) {
		for (j = 0; j < MAX_MODS && mods_base[j]; j++)
			if (mods_cur[i] == mods_base[j])
				break;
		if (j < MAX_MODS && mods_base[j])
			continue;
		if (shown++ < 8) {
			SceModule *m = sceKernelFindModuleByUID(mods_cur[i]);

			LOGNOW("me_csc:   module appeared: uid %08X %s\n", mods_cur[i], m ? m->modname : "(gone again)");
		}
	}
	for (j = 0; j < MAX_MODS && mods_base[j]; j++) {
		for (i = 0; i < MAX_MODS && mods_cur[i]; i++)
			if (mods_cur[i] == mods_base[j])
				break;
		if (i < MAX_MODS && mods_cur[i])
			continue;
		if (shown++ < 8)
			LOGNOW("me_csc:   module gone: uid %08X\n", mods_base[j]);
	}
	if (shown > 8)
		LOGNOW("me_csc:   ... and %u more\n", shown - 8);
}

static void env_log(const char *what, const struct env *e)
{
	LOGNOW("me_csc: %s: witness %08X (injected under %08X), slot %08X at ME %08X (ours %08X), modules %u sum %08X "
	       "(then %u sum %08X) [%s%s%s%s]\n", what, e->wit, witness0, e->slot, slot_addr, code_entry, e->nmods,
	       e->msum, mods_n, mods_sum, (e->bad & ENV_WITNESS) ? " image" : "", (e->bad & ENV_SLOT) ? " slot" : "",
	       (e->bad & ENV_MODULES) ? " modules" : "", (e->bad & ENV_DMA) ? (win_dead ? " dma-window-dead" : " slot-unreadable") : "");
}
#else
static inline void mods_log_diff(void) { }
static inline void env_log(const char *what, const struct env *e) { (void)what; (void)e; }
#endif

/*
 * The tenth log (09:43) ruled out everything the SC can read: with the AVC powered, the reset register right and
 * both clock-enable registers put back to the setup snapshot, 0xBC100040..7C and the SRAM mailbox words are
 * identical to the working state and the DMACPlus window to the ME is still dead. The ME itself answers calls
 * (the game's would hang otherwise). So the cause is state only the ME can see: the ME-local bus clock enable
 * (MIST: "the corresponding bit in the bus clock enable register must first be set locally", on the ME). The ME
 * samples (me-dmacplus-*, me-sharing-drawing) all write 0xBC100050 = 0F / 1F from ME code before using DMACPlus.
 *
 * So our own ME code is run through Sony's call with no job (seq 0). It reports the ME's view of
 * 0xBC100050/40/58/4C/70 and ORs ME_CLK_BITS into the ME's 0xBC100050. Then the slot is read again. Slot 13 must
 * hold our code: me_open() sees to that first, without needing the window.
 */
#define ME_CLK_BITS	0x0000001Fu
static int me_probe(void)
{
	volatile struct csc_mbx *m = MBX;
	mu32 t0, cur = 0;
	int ret, rd_ok;

	m->seq = 0;
	m->clk = ME_CLK_BITS;
	SYNC();
	LOGNOW("me_csc: probe: no job, our ME code reads its own clock/reset registers and sets %08X in its 0xBC100050\n",
	       ME_CLK_BITS);
	t0 = now_us();
#if UVC_DEBUG
	call_seq = 0;
	call_t0 = t0;
	in_call = 1;
#endif
	ret = sceMeCore_driver_FA398D71(SYSCALL_SLOT, SYSCALL_SLOT, (int)UNCACHED(mbx), 0, 0, 0, 0, 0, 0);
#if UVC_DEBUG
	in_call = 0;
#endif
	m->clk = 0;
	SYNC();
	LOGNOW("me_csc: probe: call returned %08X after %u us, runs=%u; ME's view 50=%08X 40=%08X 58=%08X 4C=%08X "
	       "70=%08X, 50 after=%08X (SC sees 50=%08X)\n", ret, (unsigned int)(now_us() - t0), m->runs, m->meview[0],
	       m->meview[1], m->meview[2], m->meview[3], m->meview[4], m->clk_after, rd(0xBC100050u));
	rd_ok = me_read_word("slot check after probe", slot_addr, &cur, 0) == 0;
	LOGNOW("me_csc: probe: the DMA window %s (slot reads %08X, ours %08X)\n", rd_ok ? "ANSWERS again" : "is still dead",
	       cur, code_entry);
	log_dump("after probe");
	return rd_ok ? 0 : -1;
}

/*
 * Reaching slot 13 while the DMACPlus window is dead.
 *
 * A game that has not (yet) touched the ME leaves the ME's own bus clock enable at 07, as its reset stub wrote it:
 * DMACPlus cannot reach the ME's memory, so our code cannot be injected that way, and the clock can only be set by
 * code running on the ME. The way in is one of Sony's own ME commands. Command 0x6A of the PSP-1000 ME image
 * (syscall table entry 0x88346AC0, analysis/meimg) is, in full:
 *
 *	lw v1, 0x78(a1); move v0, zero; jr ra; sw v1, 0(a0)
 *
 * It copies one word between two addresses the caller chooses, as the ME sees them: the ME's eDRAM included, with no
 * DMACPlus, no reset and no ME state changed. Sent through sceMeCore it takes its turn with the game's calls like any
 * other command. With it the slot is read and written, our code runs, and our code sets the ME's clock.
 */
#define ME_CMD_COPY_WORD	0x6A
#define ME_COPY_SRC_OFF		0x78u
#define ME_COPY_HANDLER_UNC	0xA8346AC0u

/* Only with the image this was read from, the handler's code as read, and an ME that is out of reset and clocked
 * (a call to an ME that is not would never return). */
static int me_rpc_usable(void)
{
	return rd(ME_CORE_WITNESS_UNC) == WITNESS_IMG &&
	       rd(ME_COPY_HANDLER_UNC) == 0x8CA30078u && rd(ME_COPY_HANDLER_UNC + 4) == 0x00001021u &&
	       rd(ME_COPY_HANDLER_UNC + 8) == 0x03E00008u && rd(ME_COPY_HANDLER_UNC + 12) == 0xAC830000u &&
	       !(rd(RESET_REG) & 0x04u) && (rd(ME_CLK_REG) & 0x01u);
}

/* *dst = *src, both uncached addresses in the ME's view. */
static int me_rpc_copy(mu32 dst, mu32 src)
{
	return sceMeCore_driver_FA398D71(ME_CMD_COPY_WORD, (int)dst, (int)(src - ME_COPY_SRC_OFF), 0, 0, 0, 0, 0, 0);
}

static int me_rpc_peek_q(mu32 me_addr, mu32 *out, int quiet)
{
	volatile struct csc_mbx *m = MBX;
	int ret;

	m->rb[0] = 0xA5A5A5A5u;
	SYNC();
	ret = me_rpc_copy(UNCACHED(&mbx->rb[0]), 0xA0000000u | me_addr);
	if (ret != 0 || m->rb[0] == 0xA5A5A5A5u) {
		if (!quiet)
			LOGNOW("me_csc: ME command 0x%X (read %08X) returned %08X, no data\n", ME_CMD_COPY_WORD, me_addr,
			       ret);
		return -1;
	}
	*out = m->rb[0];
	return 0;
}

static int me_rpc_peek(mu32 me_addr, mu32 *out)
{
	return me_rpc_peek_q(me_addr, out, 0);
}

/*
 * One word of ME memory, for the checks that run while the game runs (the per-chunk slot check, the re-injection).
 * On the image the ME command 0x6A exists in (PSP-1000) it is read with that command: Sony's locked ME call, which
 * takes its turn with the game's own calls and touches no DMACPlus channel. The Me2Sc channel (0xBC8001A0) is
 * shared with Sony's sceDmacplus and the video codec, and our transfers on it, repeated per chunk while the codec
 * runs, are what the cinematic logs show wedging it. If the ME is not usable for a call (in reset, clock off) the
 * word is reported unreadable WITHOUT any DMACPlus access. Other images have no command 0x6A to rely on: they read
 * through the Me2Sc channel as before.
 */
static int slot_read(const char *what, mu32 me_addr, mu32 *out, int quiet)
{
	if (rd(ME_CORE_WITNESS_UNC) == WITNESS_IMG) {
		if (!me_rpc_usable())
			return -1;
		return me_rpc_peek_q(me_addr, out, quiet);
	}
	return me_read_word(what, me_addr, out, quiet);
}

static int me_rpc_poke(mu32 me_addr, mu32 value)
{
	volatile struct csc_mbx *m = MBX;
	mu32 back = 0;

	m->inj[0] = value;
	SYNC();
	if (me_rpc_copy(0xA0000000u | me_addr, UNCACHED(&mbx->inj[0])) != 0 || me_rpc_peek(me_addr, &back) < 0)
		return -1;
	return back == value ? 0 : -1;
}

/* The counterpart of slot_read(): ME command 0x6A on the PSP-1000 image, the Sc2Me channel elsewhere. */
static int slot_write(const char *what, mu32 me_addr, mu32 value)
{
	if (rd(ME_CORE_WITNESS_UNC) == WITNESS_IMG)
		return me_rpc_usable() ? me_rpc_poke(me_addr, value) : -1;
	return me_write_word(what, me_addr, value);
}

/*
 * Slot 13 holding our code, and the ME's clock set, whatever state the DMACPlus window is in. Returns 0 once the
 * window answers.
 */
static int me_open(void)
{
	mu32 cur = 0;

	if (!me_rpc_usable())
		return -1;
	watchdog_start();	/* these calls have no timeout either */
	if (me_rpc_peek(slot_addr, &cur) < 0)
		return -1;
	if (cur != code_entry) {
		/* only an unused slot (0) or what the very first injection found is ever overwritten */
		if (slot_first_valid && cur != 0 && cur != slot_first) {
			LOGNOW("me_csc: slot %d holds %08X, the first injection found %08X: not overwritten\n",
			       SYSCALL_SLOT, cur, slot_first);
			return -1;
		}
		if (slot_first_valid) {
			if (reinject_session >= MAX_REINJECT) {
				LOGNOW("me_csc: the ME was reloaded too many times, not injected again\n");
				return -1;
			}
			reinjects++;
			reinject_session++;
		} else {
			slot_first = cur;
			slot_first_valid = 1;
		}
		slot_orig = cur;
		slot_orig_valid = 1;
		/* a fresh ME: its heap is new and its 0xBCC00000 block is back at the default */
		pre_drop();
		ed_cur = 0;
		ed_raw = ed_stage = 0;
		MBX->qb[6] = 0;
		quiet_logged = 0;
		LOGNOW("me_csc: slot %d at ME %08X holds %08X, writing %08X with ME command 0x%X\n", SYSCALL_SLOT,
		       slot_addr, cur, code_entry, ME_CMD_COPY_WORD);
		injected = 1;
		if (me_rpc_poke(slot_addr, code_entry) < 0) {
			LOGNOW("me_csc: the slot write did not stick\n");
			return -1;
		}
	}
	if (me_probe() < 0)
		return -1;
	win_dead = 0;
	return 0;
}

/* The ME changed under us: nothing is triggered and its SRAM is not written until it is stable again. */
static void pause_enter(const struct env *e)
{
	pauses++;
	state = 2;
	pz = *e;
	pz_t = now_us();
	if (e->bad & ENV_DMA)
		dma_retry_at = pz_t + DMA_RETRY_US;
	env_log("ME ENVIRONMENT CHANGED", e);
	if (e->bad & ENV_MODULES)
		mods_log_diff();
	LOGNOW("me_csc: the ME is left alone (no trigger, no write to its SRAM) until the environment has been "
	       "stable for %u ms; captured frames fail with 0x%08X meanwhile\n", SETTLE_US / 1000, ME_CSC_ERR_PAUSED);
}

static int env_fail(const char *what)
{
	LOGNOW("me_csc: ME LOST: %s. The picture stops here (no fallback; 8888, 5551 and 565 all need the ME); the ME is not "
	       "triggered again.\n", what);
	state = -1;
	return ME_CSC_ERR_NOT_READY;
}

/* The environment in sample e is the new baseline: the ME is usable again. mods_cur holds e's modules. */
static void env_accept(const struct env *e, const char *how)
{
	witness0 = e->wit;
	mods_n = e->nmods;
	mods_sum = e->msum;
	memcpy(mods_base, mods_cur, sizeof(mods_base));
	state = 1;
	LOGNOW("me_csc: ME stable again (%s): chunks are converted by the ME again; re-injections so far %u, "
	       "pauses %u\n", how, reinjects, pauses);
}

/* Called for every chunk while paused (once per frame in practice). Returns 0 when the ME is usable again,
 * ME_CSC_ERR_PAUSED while it is still changing or settling, ME_CSC_ERR_NOT_READY when it is lost for good. */
static int paused_poll(void)
{
	struct env e;
	mu32 t = now_us(), new_slot, rbv = 0;

	/* the slot was unreadable at the last look: every look costs DMA_TIMEOUT_US, so not every frame */
	if ((pz.bad & ENV_DMA) && (mu32)(t - dma_retry_at) >= 0x80000000u)
		return ME_CSC_ERR_PAUSED;
	env_sample(&e);
	if (e.bad & ENV_DMA) {
		/* once per DMA_RETRY_US. The core image must be the one we know and no job of ours may be running. */
		if (!(e.bad & ENV_WITNESS) && !busy) {
			if (me_open() == 0)
				env_sample(&e);
		} else {
			LOGNOW("me_csc: window not reopened: bad=%X busy=%d witness %08X (injected under %08X)\n", e.bad,
			       busy, e.wit, witness0);
		}
	}
	if (e.bad & ENV_DMA)
		dma_retry_at = now_us() + DMA_RETRY_US;
	if (e.wit != pz.wit || e.slot != pz.slot || e.nmods != pz.nmods || e.msum != pz.msum ||
	    (e.bad & ENV_DMA) != (pz.bad & ENV_DMA)) {
		pz = e;			/* still changing: the settling time starts over */
		pz_t = t;
		return ME_CSC_ERR_PAUSED;
	}
	if ((mu32)(t - pz_t) < SETTLE_US)
		return ME_CSC_ERR_PAUSED;

	/* stable for SETTLE_US */
	if (e.bad & ENV_DMA) {
		/* still unreadable: keep waiting (it was final before, and OBS could not bring the ME back) */
		pz_t = t;
		return ME_CSC_ERR_PAUSED;
	}
	if (e.wit != witness0) {
		if (e.wit == WITNESS_IMG)
			new_slot = SYSCALL_TABLE_IMG + SYSCALL_SLOT * 4;
		else if (e.wit == WITNESS_T2)
			new_slot = SYSCALL_TABLE_T2 + SYSCALL_SLOT * 4;
		else {
			/* not final: the image may change again; look again after another settling time */
			LOGNOW("me_csc: the ME runs a core image this build does not know (%08X), waiting\n", e.wit);
			pz_t = t;
			return ME_CSC_ERR_PAUSED;
		}
		LOGNOW("me_csc: ME core image %08X -> %08X, slot %d is now at ME %08X\n", witness0, e.wit, SYSCALL_SLOT,
		       new_slot);
		slot_addr = new_slot;
		if (slot_read("slot read (new image)", slot_addr, &e.slot, 0) < 0) {
			dma_retry_at = now_us() + DMA_RETRY_US;
			pz_t = t;
			pz.bad |= ENV_DMA;
			return ME_CSC_ERR_PAUSED;
		}
	}
	if (e.slot == code_entry) {
		env_accept(&e, "slot 13 holds our word");
		return 0;
	}
#if REINJECT_AFTER_RELOAD
	/* The ME was reloaded: slot 13 is back to what the image has there. Only the value found at the very first
	 * injection ("unused") is ever overwritten: anything else may be a function the ME itself calls. */
	if (!slot_first_valid || e.slot != slot_first) {
		LOGNOW("me_csc: slot %d holds %08X, the first injection found %08X%s\n", SYSCALL_SLOT, e.slot, slot_first,
		       slot_first_valid ? "" : " (never read)");
		return env_fail("slot 13 holds something other than the originally unused value: not overwritten");
	}
	if (reinject_session >= MAX_REINJECT)
		return env_fail("the ME was reloaded too many times");
	reinjects++;
	reinject_session++;
	MBX->qb[6] = 0;			/* the reloaded ME has its default 0xBCC00000 block again: our code applies it again */
	quiet_logged = 0;
	slot_orig = e.slot;
	slot_orig_valid = 1;
	injected = 1;
	if (slot_write("slot re-inject", slot_addr, code_entry) < 0)
		return env_fail("the re-injection write did not complete");
	if (slot_read("slot re-inject read-back", slot_addr, &rbv, 0) < 0 || rbv != code_entry)
		return env_fail("the re-injected word did not stick");
	pre.valid = 0;
	ed_cur = 0;
	ed_raw = ed_stage = 0;		/* the reloaded ME has a new heap: the old block is gone (allocated again by the
					 * next me_csc_load) */
	env_accept(&e, "the ME was reloaded, slot 13 injected again");
	return 0;
#else
	(void)rbv;
	return env_fail("the ME was reloaded (slot 13 reset); re-injection is off");
#endif
}

#if UVC_DEBUG
/* Everything the SC can see about the ME, for the one failure line. */
static void log_me_state(const char *why)
{
	volatile struct csc_mbx *m = MBX;
	volatile mu32 *p = (volatile mu32 *)ME_SRAM_PARAMS;

	LOGNOW("me_csc: %s: seq=%u entered=%u done=%u runs=%u cpuid=%08X ticks=%u\n", why, m->seq, m->entered, m->done,
	       m->runs, m->cpuid, m->ticks);
	LOGNOW("me_csc: %s: 704=%08X params=%08X %08X %08X %08X %08X\n", why, rd(ME_SRAM_704), p[0], p[1], p[2], p[3],
	       p[4]);
}
#else
static inline void log_me_state(const char *why)
{
	(void)why;
}
#endif

/* A failed setup is tried again (state stays 0; the blocks, the code copy and whatever was learnt about the
 * slot are kept): the ME's DMA window is closed for a while around the game's menu -> game transition. */
static int setup_fail(const char *what)
{
	mu32 t = now_us();

	setup_tries++;
	setup_retry_gap = setup_retry_gap ? setup_retry_gap * 2 : SETUP_RETRY_US;
	if (setup_retry_gap > SETUP_RETRY_MAX_US)
		setup_retry_gap = SETUP_RETRY_MAX_US;
	setup_retry_at = t + setup_retry_gap;
	LOGNOW("me_csc: setup FAILED (attempt %d): %s. The picture is off; trying again in %u ms.\n", setup_tries,
	       what, setup_retry_gap / 1000);
	state = 0;
	return ME_CSC_ERR_NOT_READY;
}

static int setup(void)
{
	mu32 w = rd(ME_CORE_WITNESS_ADDR), base, rbv = 0;
	unsigned int words = (unsigned int)(me_csc_blob_end - me_csc_blob_start), i, bad = 0;
	unsigned int size = sizeof(struct csc_mbx) + STAGING_BYTES + 64;
	volatile mu32 *dst;

	LOGNOW("me_csc: setup: witness %08X, ME blob %u words, slot %d\n", w, words, SYSCALL_SLOT);
	if (w == WITNESS_IMG)
		slot_addr = SYSCALL_TABLE_IMG + SYSCALL_SLOT * 4;
	else if (w == WITNESS_T2)
		slot_addr = SYSCALL_TABLE_T2 + SYSCALL_SLOT * 4;
	else
		return setup_fail("unknown ME core image (witness word), no syscall table address");
	if (words == 0 || words > 2048)
		return setup_fail("implausible ME blob size");

	/* mailbox + staging (kept across attempts: the code in the slot may point into the code block) */
	if (blk_uid < 0) {
		blk_uid = sceKernelAllocPartitionMemory(UVC_ALLOC_PARTITION, "uvc_me_csc", PSP_SMEM_High, size,
							NULL);
		if (blk_uid < 0) {
			LOGNOW("me_csc: alloc %u bytes: 0x%08X\n", size, blk_uid);
			blk_uid = -1;
			return setup_fail("cannot allocate the mailbox and staging buffer");
		}
	}
	base = ((mu32)sceKernelGetBlockHeadAddr(blk_uid) + 63u) & ~63u;
	sceKernelDcacheWritebackInvalidateRange((void *)base, size - 64);
	mbx = (struct csc_mbx *)base;
	staging_phys = PHYS(base + sizeof(struct csc_mbx));
	dst = (volatile mu32 *)UNCACHED(base);
	for (i = 0; i < (size - 64) / 4; i++)
		dst[i] = 0;
	/* the YUY2 parity mask behind the DMACPlus list: 0 for even elements (U), 0xFFFF for odd ones (V) */
	mask_phys = staging_phys + MAX_ROWS * LLI_BYTES;
	for (i = 0; i < MASK_HALFWORDS; i++)
		((volatile uint16_t *)(0xA0000000u | mask_phys))[i] = (i & 1) ? 0xFFFFu : 0;
	SYNC();

	/* the ME code */
	if (code_uid < 0) {
		code_uid = sceKernelAllocPartitionMemory(UVC_ALLOC_PARTITION, "uvc_me_code", PSP_SMEM_High,
							 words * 4 + 64, NULL);
		if (code_uid < 0) {
			LOGNOW("me_csc: code alloc: 0x%08X\n", code_uid);
			code_uid = -1;
			return setup_fail("cannot allocate the ME code block");
		}
	}
	base = ((mu32)sceKernelGetBlockHeadAddr(code_uid) + 63u) & ~63u;
	code_entry = 0x80000000u | PHYS(base);
	sceKernelDcacheWritebackInvalidateRange((void *)base, words * 4);
	dst = (volatile mu32 *)UNCACHED(base);
	for (i = 0; i < words; i++)
		dst[i] = me_csc_blob_start[i];
	SYNC();
	sceKernelIcacheInvalidateRange((void *)base, words * 4);
	for (i = 0; i < words; i++)
		if (dst[i] != me_csc_blob_start[i])
			bad++;
	LOGNOW("me_csc: setup: mailbox %08X, staging %08X, code %08X (first word %08X), copy %s\n", UNCACHED(mbx),
	       0xA0000000u | staging_phys, code_entry, dst[0], bad ? "BAD" : "verified");
	if (bad)
		return setup_fail("the ME code copy does not match");

	/* the slot: read it (to put it back at shutdown), write our entry if it is not there, read it back.
	 * Nothing is written blind: if the read fails, the attempt fails and is repeated later. */
	{
		mu32 cur = 0;

		if (me_rpc_usable()) {
			/* works with the window dead or alive, and leaves it open */
			if (me_open() < 0)
				return setup_fail("slot 13 could not be written, or the DMACPlus window stayed dead");
			cur = code_entry;
		} else if (me_read_word("slot read", slot_addr, &cur, setup_tries > 0) < 0) {
			return setup_fail("the ME's slot cannot be read through DMACPlus (the ME is not reachable now)");
		}
		if (cur == code_entry) {
			LOGNOW("me_csc: setup: slot %d at ME %08X already holds our word\n", SYSCALL_SLOT, slot_addr);
		} else {
			if (slot_first_valid && cur != slot_first) {
				LOGNOW("me_csc: slot %d holds %08X, the first injection found %08X\n", SYSCALL_SLOT, cur,
				       slot_first);
				return setup_fail("slot 13 holds something other than the originally unused value: "
						  "not overwritten");
			}
			slot_orig = cur;
			slot_orig_valid = 1;
			if (!slot_first_valid) {
				slot_first = cur;
				slot_first_valid = 1;
			}
			LOGNOW("me_csc: setup: slot %d at ME %08X holds %08X\n", SYSCALL_SLOT, slot_addr, cur);
			injected = 1;
			pre.valid = 0;
			ed_cur = 0;
			ed_raw = ed_stage = 0;	/* a fresh injection: any earlier heap block belonged to an ME that is gone */
			if (me_write_word("slot write", slot_addr, code_entry) < 0)
				return setup_fail("the Sc2Me DMA into the ME syscall table did not complete");
		}
		if (me_read_word("slot read-back", slot_addr, &rbv, 0) < 0)
			return setup_fail("slot read-back failed, injection unverified");
		LOGNOW("me_csc: setup: slot read-back %08X (%s)\n", rbv, rbv == code_entry ? "ok" : "MISMATCH");
		if (rbv != code_entry)
			return setup_fail("the injected word did not stick");
	}

	/* the environment the injection was made in (env_sample() compares against it before every trigger) */
	witness0 = rd(ME_CORE_WITNESS_UNC);
	if (mods_snapshot(mods_base, &mods_n, &mods_sum) < 0)
		return setup_fail("cannot list the loaded modules");
	memcpy(mods_cur, mods_base, sizeof(mods_cur));
	LOGNOW("me_csc: setup: environment: witness %08X, %u modules loaded (sum %08X)\n", witness0, mods_n, mods_sum);

	log_hw("setup ok");
	log_dump("setup ok");
	watchdog_start();
	state = 1;
	pz.bad = 0;
	setup_retry_gap = 0;
	if (setup_tries)
		LOGNOW("me_csc: setup succeeded after %d failed attempt(s)\n", setup_tries);
	setup_tries = 0;
	LOGNOW("me_csc: setup done: 8888 / 5551 / 565 chunks are converted by the ME from now on\n");
	return 0;
}

/*
 * The game's video codec. Every run in which a game played a cinematic through its AVC decoder and then hung has the
 * decoder's power register (0xBC100070) at 7 for the whole cinematic and still at 7 when the game is stuck, while
 * runs that got past it show 7 -> 3 right after. Our ME job drives the same VME block and DMAC the decoder runs on
 * (it resets the VME registers, runs its own transfers, and puts the DMAC / bus-clock bits back "as found"), and
 * nothing in the logs shows that to be safe while the decoder is alive: the earlier STUCK logs have our job in the
 * middle of a VME run at the moment the game powers the decoder down. So while the register says the decoder is
 * powered, nothing of ours runs: no load, no preload, no job, no slot check.
 */
#define CODEC_PWR_REG		0xBC100070u
#define CODEC_PWR_ON		0x4u
static int codec_on;
static unsigned int codec_skips;

int me_csc_codec_busy(void)
{
	int b = (rd(CODEC_PWR_REG) & CODEC_PWR_ON) != 0;

	if (b != codec_on) {
		codec_on = b;
		LOGNOW("me_csc: video codec power %s (0xBC100070 = %08X): the ME is %s\n", b ? "ON" : "OFF",
		       rd(CODEC_PWR_REG), b ? "left alone" : "used again");
	}
	if (b)
		codec_skips++;
	return b;
}

int me_csc_load(const void *src, int step, unsigned int nrows, int fmt)
{
	const unsigned int bpp = fmt == ME_CSC_FMT_8888 ? 4u : 2u;
	mu32 t0;

	if (me_csc_codec_busy()) {
		pre_drop();
		return ME_CSC_ERR_CODEC;
	}
	if (restart_req)
		restart_apply();
	if (state == 0) {
		/* first setup now; after a failed one, no sooner than setup_retry_at */
		if (setup_tries && (mu32)(now_us() - setup_retry_at) >= 0x80000000u)
			return ME_CSC_ERR_NOT_READY;
		if (setup() < 0)
			return ME_CSC_ERR_NOT_READY;
	}
	if (state == 2) {
		int pr = paused_poll();		/* the ME changed: leave it alone until it is stable again */

		if (pr < 0)
			return pr;
	}
	if (state != 1 || busy)
		return ME_CSC_ERR_NOT_READY;
	if (nrows == 0 || nrows > MAX_ROWS || (unsigned int)fmt >= ME_CSC_FMT_N)
		return ME_CSC_ERR_NOT_READY;
	if (!ed_stage) {
		/* The first chunk (and the first after a reload): the block comes from the ME's heap. It is a call to the ME
		 * like any other, so it is only made while the ME is the one we injected into. */
		struct env e;
		int r_alloc;

		env_sample(&e);
		if (e.bad) {
			pause_enter(&e);
			return ME_CSC_ERR_PAUSED;
		}
		r_alloc = ed_alloc();
		if (r_alloc == -2) {
			/* the copy into the ME's eDRAM did not complete: same handling as a failed row load below */
			win_dead = 1;
			env_sample(&e);
			if (e.bad) {
				pause_enter(&e);
				return ME_CSC_ERR_PAUSED;
			}
			return ME_CSC_ERR_NO_ANSWER;
		}
		if (r_alloc < 0) {
			state = -1;
			LOGNOW("me_csc: ME LOST: no memory from the ME's heap (%s). The picture stops here (no fallback).\n", FMT_NAME(fmt));
			return ME_CSC_ERR_NOT_READY;
		}
	}

	t0 = now_us();
	{
		int r;

		if (pre.valid && pre.src == src && pre.step == step && pre.nrows == nrows && pre.fmt == fmt) {
			/* started during the previous chunk's ME call: usually finished by now */
			pre.valid = 0;
			r = dma_finish("rows to eDRAM", DMAP_SC2ME, pre.prev, pre.l0, pre.l1, pre.l3, 1, pre.t0);
			if (r == 0) {
				ed_cur = pre.dst;
				st.pre_hit++;
			}
		} else {
			pre_drop();
			st.pre_miss++;
			/* no job while the staging buffer is being filled: a late trigger then does nothing */
			MBX->seq = 0;
			SYNC();
			r = edram_load(src, step, nrows, bpp, ed_stage);
			if (r == 0)
				ed_cur = ed_stage;
		}
		if (r < 0) {
			/* the DMA window to the ME's eDRAM does not answer: the ME changed or its clock is off. Same
			 * handling as a failed slot check before a trigger. */
			struct env e;

			win_dead = 1;
			env_sample(&e);
			if (e.bad) {
				pause_enter(&e);
				return ME_CSC_ERR_PAUSED;
			}
			return ME_CSC_ERR_NO_ANSWER;
		}
	}
	loaded_npix = nrows * ROW_PIXELS;
	loaded_bpp = bpp;
	loaded_fmt = fmt;
	st.load_us += now_us() - t0;
	return 0;
}

/* Best effort, no result: starts the load of the NEXT chunk into the half the ME is not about to convert, so it runs
 * while the ME converts this one. Call it between the display check and me_csc_convert() with exactly the
 * arguments the next me_csc_load() will get; a load with other arguments (the display flipped) drops it and
 * loads again. Does nothing unless the ME path is up and idle. */
void me_csc_preload(const void *src, int step, unsigned int nrows, int fmt)
{
	const unsigned int bpp = fmt == ME_CSC_FMT_8888 ? 4u : 2u;
	mu32 w[4], prev, dst;

	if (state != 1 || busy || !ed_stage || !ed_cur || restart_req || pre.valid || nrows == 0 || nrows > MAX_ROWS ||
	    (unsigned int)fmt >= ME_CSC_FMT_N || me_csc_codec_busy())
		return;
	dst = ED_OTHER(ed_cur);
	edram_list(src, step, nrows, bpp, dst, w);
	if (dma_start_ex(DMAP_SC2ME, w[0], w[1], w[2], w[3], &prev) < 0)
		return;
	pre.src = src;
	pre.step = step;
	pre.nrows = nrows;
	pre.fmt = fmt;
	pre.dst = dst;
	pre.prev = prev;
	pre.l0 = w[0];
	pre.l1 = w[1];
	pre.l3 = w[3];
	pre.t0 = now_us();
	pre.valid = 1;
}

int me_csc_convert(void *dst, unsigned int npix, const uint32_t cin[3], uint32_t cout[3])
{
	volatile struct csc_mbx *m = MBX;
	volatile mu32 *out;
	mu32 seq, t0, t;
	struct env e;
	int ret;

	if (state != 1 || busy || npix == 0 || npix != loaded_npix)
		return ME_CSC_ERR_NOT_READY;
	if (me_csc_codec_busy())
		return ME_CSC_ERR_CODEC;

	/* nothing of the chunk buffer may sit dirty in the D-cache: an eviction would overwrite the ME's pixels */
	sceKernelDcacheWritebackInvalidateRange(dst, npix * 2 + 6 * 4);
	out = (volatile mu32 *)UNCACHED(dst);
	out[0] = cin[0];
	out[1] = cin[1];
	out[2] = cin[2];

	if (++seqno == 0)
		seqno = 1;
	seq = seqno;
	m->src = 0xA0000000u | ed_cur;	/* the ME reads its own eDRAM through the uncached alias */
	m->dst = UNCACHED(dst);
	m->npix = npix;
	m->vm[1] = 0xA0000000u | mask_phys;
	m->vm[3] = (mu32)loaded_fmt;		/* 0 = 8888, 1 = 5551, 2 = 565, 3 = 4444: which kernel the ME runs */
	SYNC();
	m->seq = seq;
	SYNC();

	/* Command 13 must only be sent while slot 13 is ours: anything else sends the ME to a wrong address. */
	env_sample(&e);
	if (e.bad) {
		m->seq = 0;
		SYNC();
		pause_enter(&e);
		return ME_CSC_ERR_PAUSED;
	}

	busy = 1;
	t0 = now_us();
#if UVC_DEBUG
	call_seq = seq;
	call_t0 = t0;
	in_call = 1;
	if (seq == 1)
		LOGNOW("me_csc: first job: calling sceMeCore, command %d\n", SYSCALL_SLOT);
#endif
	/* a0 = the slot number and a1 = the mailbox: the registers our ME code was already given */
	ret = sceMeCore_driver_FA398D71(SYSCALL_SLOT, SYSCALL_SLOT, (int)UNCACHED(mbx), 0, 0, 0, 0, 0, 0);
#if UVC_DEBUG
	in_call = 0;
#endif
	t = now_us() - t0;

	if (m->done != seq) {
		/* The call came back without our job being done. busy stays set: shutdown leaves everything. */
		state = -1;
		LOGNOW("me_csc: NOT DONE: sceMeCore returned 0x%08X after %u us, job %u (%s) entered=%u done=%u. The "
		       "picture stops here (no fallback).\n", ret, t, seq, FMT_NAME(loaded_fmt), m->entered, m->done);
		log_me_state("NOT DONE");
		return m->entered == seq ? ME_CSC_ERR_ME_DIED : ME_CSC_ERR_NO_ANSWER;
	}
	busy = 0;
	{
		mu32 vr = m->vm[0];

		if (vr == 1) {
			/* Sony's own VME / DMAC work was running at entry: the ME touched nothing, this chunk is not
			 * converted. The frame fails; the next one asks again. */
			st.vme_busy++;
			m->seq = 0;
			SYNC();
			if (st.vme_busy == 1)
				LOGNOW("me_csc: the VME was busy at entry (DMAC %08X), chunk skipped\n", m->vm[7]);
			return ME_CSC_ERR_VME_BUSY;
		}
		if (vr != 0) {
			/* a bounded wait on the VME ran out: it may still be running, so nothing more is sent to it */
			state = -1;
			LOGNOW("me_csc: VME TIMEOUT code %03X, job %u (%s; DMAC at entry %08X, at end %08X). The picture stops "
			       "here (no fallback).\n", vr, seq, FMT_NAME(loaded_fmt), m->vm[7], m->vm[11]);
			log_me_state("VME TIMEOUT");
			return ME_CSC_ERR_VME_TMO;
		}
	}
	if (seq == 1)
		LOGNOW("me_csc: first job done: sceMeCore returned 0x%08X after %u us, ME cpuid %08X\n", ret, t,
		       m->cpuid);
	m->seq = 0;
	SYNC();

	/* YUY2: 2 bytes per pixel, so the 12 bytes behind the chunk start at word npix / 2 (npix is even) */
	cout[0] = out[npix / 2];
	cout[1] = out[npix / 2 + 1];
	cout[2] = out[npix / 2 + 2];

	st.jobs++;
	st.jobs_fmt[loaded_fmt]++;
	st.t_reset += m->vm[2];
	st.t_in += m->vm[4];
	st.t_kern += m->vm[5];
	st.t_out += m->vm[6];
	st.vme_runs += m->vm[21];
	st.wait_us += t;
	if (t > st.wait_max_us)
		st.wait_max_us = t;
	st.ticks += m->ticks;
	return 0;
}

/* OBS started the stream (again). Called from the USB request handler: it only leaves a note; me_csc_load()
 * acts on it (see restart_apply()). */
void me_csc_stream_restart(void)
{
	restart_req = 1;
}

/* Everything that was given up on is tried again at once; a job that may still be running on the ME (busy) is
 * the one thing that is never touched. */
static void restart_apply(void)
{
	restart_req = 0;
	if (busy || state == -2)
		return;
	reinject_session = 0;
	dma_retry_at = now_us();
	setup_retry_at = now_us();
	if (state == -1) {
		LOGNOW("me_csc: stream restarted: the ME is set up again\n");
		setup_retry_gap = 0;
		state = 0;
	} else if (state == 0 && setup_tries) {
		LOGNOW("me_csc: stream restarted: setup is tried again now\n");
		setup_retry_gap = 0;
	} else if (state == 2) {
		/* paused: look again now and judge the ME stable from this look on */
		pz_t = now_us() - SETTLE_US;
	}
}

void me_csc_log_stats(void)
{
#if UVC_DEBUG
	/* read-only: the ME/AVC/clock registers every report, also when no chunk was converted (a frozen game
	 * leaves no other me_csc line, so this is what shows the hardware state at that moment) */
	log_hw_stats();
	if (codec_skips) {
		LOG("  me_csc: video codec powered: %u chunk calls skipped (%s now)\n", codec_skips, codec_on ? "still on" : "off");
		codec_skips = 0;
	}
	if (state == 1 && !quiet_logged && MBX->qb[6]) {
		quiet_logged = 1;
		LOG("  me_csc: ME 0xBCC00000 block, before 00=%08X 30=%08X 40=%08X, after 00=%08X 30=%08X 40=%08X\n",
		    (unsigned int)MBX->qb[0], (unsigned int)MBX->qb[1], (unsigned int)MBX->qb[2], (unsigned int)MBX->qb[3],
		    (unsigned int)MBX->qb[4], (unsigned int)MBX->qb[5]);
	}
	if (state == 1 && st.jobs) {
		unsigned int runs = MBX->runs;

		LOG("  me_csc: %u chunks by the ME (8888 %u, 5551 %u, 565 %u, 4444 %u; cpuid %08X); call %u us (max %u), copy wait %u us, "
		    "preload hit %u miss %u\n", st.jobs, st.jobs_fmt[ME_CSC_FMT_8888], st.jobs_fmt[ME_CSC_FMT_5551],
		    st.jobs_fmt[ME_CSC_FMT_565], st.jobs_fmt[ME_CSC_FMT_4444], MBX->cpuid, st.wait_us / st.jobs, st.wait_max_us, st.load_us / st.jobs, st.pre_hit, st.pre_miss);
		LOG("  me_csc: ME job %u ticks, entries %u, pauses %u, re-injections %u\n", st.ticks / st.jobs,
		    runs - st.runs0, pauses, reinjects);
		LOG("  me_csc: VME per chunk, ME ticks: register reset %u, pixel DMA in %u, kernel %u, result DMA out %u; %u runs, "
		    "%u chunks skipped (VME busy)\n", st.t_reset / st.jobs, st.t_in / st.jobs, st.t_kern / st.jobs,
		    st.t_out / st.jobs, st.vme_runs, st.vme_busy);
		if (st.ticks / st.jobs) {
			/* share of the ME job (whole job = 100%), independent of the tick rate; the rest is the loop and
			 * set-up around the runs. us = the share of the host-measured call (an estimate: the call also holds
			 * the RPC round trip, so the ME's real time is a little less). */
			unsigned int tot = st.ticks / st.jobs, call = st.wait_us / st.jobs;
			unsigned int rest = tot - (st.t_reset + st.t_in + st.t_kern + st.t_out) / st.jobs;
#define PCT(v)	(unsigned int)((unsigned long long)(v) * 1000ull / tot / 10), (unsigned int)((unsigned long long)(v) * 1000ull / tot % 10)
#define USE(v)	(unsigned int)((unsigned long long)(v) * call / tot)
			LOG("  me_csc: ME job split: reset %u.%u%% | pixel DMA in %u.%u%% (~%u us) | kernel %u.%u%% (~%u us) | "
			    "result DMA out %u.%u%% (~%u us) | other %u.%u%% | job %u ticks = call %u us\n",
			    PCT(st.t_reset / st.jobs), PCT(st.t_in / st.jobs), USE(st.t_in / st.jobs), PCT(st.t_kern / st.jobs),
			    USE(st.t_kern / st.jobs), PCT(st.t_out / st.jobs), USE(st.t_out / st.jobs), PCT(rest), tot, call);
#undef PCT
#undef USE
		}
		st.runs0 = runs;
	} else if (state == 2) {
		LOG("  me_csc: paused: the ME changed under us and is left alone until it is stable (pauses %u, "
		    "re-injections %u); see the me_csc lines above\n", pauses, reinjects);
	} else if (state == 0 && setup_tries) {
		LOG("  me_csc: not running: setup failed %d time(s), retrying (see the me_csc lines above)\n", setup_tries);
	} else if (state < 0) {
		LOG("  me_csc: not running (failed earlier, see the me_csc lines above)\n");
	}
	{
		unsigned int r0 = st.runs0;

		st = (typeof(st)){ 0 };
		st.runs0 = r0;
	}
#endif
}

void me_csc_shutdown(void)
{
	int restored = 0, gone = 0;
	mu32 cur = 0;

	if (state == -2 || (state == 0 && blk_uid < 0 && code_uid < 0 && !injected))
		return;
	watchdog_stop();
	if (busy) {
		LOGNOW("me_csc: shutdown: a job may still be running on the ME; slot %d, the code block and the "
		       "mailbox are left in place\n", SYSCALL_SLOT);
		state = -2;
		return;
	}
	if (injected) {
		/* Put the original word back only if the slot still holds OUR word: after a reload of the ME the
		 * slot is not ours, and writing an old value into the new image's table could break it. */
		if (me_read_word("slot check at shutdown", slot_addr, &cur, 0) < 0) {
			LOGNOW("me_csc: shutdown: slot %d unreadable; it, the code block and the mailbox are left in "
			       "place\n", SYSCALL_SLOT);
		} else if (cur != code_entry) {
			gone = 1;
			LOGNOW("me_csc: shutdown: slot %d holds %08X, not our %08X (the ME was reloaded): nothing to "
			       "restore\n", SYSCALL_SLOT, cur, code_entry);
		} else if (slot_orig_valid) {
			ed_free();	/* still the ME we allocated from: its heap block is ours to give back */
			restored = me_write_word("slot restore", slot_addr, slot_orig) == 0;
			LOGNOW("me_csc: shutdown: slot %d %s (original %08X)\n", SYSCALL_SLOT,
			       restored ? "restored" : "NOT restored, left pointing at our code", slot_orig);
		} else {
			ed_free();
			LOGNOW("me_csc: shutdown: slot %d NOT restored (its original value was never read), left "
			       "pointing at our code\n", SYSCALL_SLOT);
		}
	}
	/* freed only if nothing points at the code any more (the mailbox goes with it: the code is its user) */
	if (!injected || restored || gone) {
		if (code_uid >= 0)
			sceKernelFreePartitionMemory(code_uid);
		if (blk_uid >= 0)
			sceKernelFreePartitionMemory(blk_uid);
		code_uid = blk_uid = -1;
	}
	state = -2;
}
