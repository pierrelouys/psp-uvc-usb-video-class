# The pixel conversion on the Media Engine

How `src/me_csc.c` and `src/me_csc_me.S` turn the PSP's framebuffer into YUY2 on the Media Engine (ME) while a
game is running, what has been tried and thrown away, and what is still open. Verified on a PSP-1000 only.
Register and function names are from the PSP-1000's firmware (6.61) and its ME image.

## What runs where

A frame is 34 chunks of 8 rows x 480 pixels (3840 pixels). Per chunk:

| step | who |
|---|---|
| wait for a free USB ring buffer | main CPU (SC) |
| DMACPlus (Sc2Me channel) copies the 8 raw rows from VRAM into the ME's RAM, one linked item per row | DMA, started by SC |
| check the display address (flip or format change: restart the frame / re-read the chunk) | SC |
| write the 3 carry words into the chunk buffer, run ME command 13 through Sony's locked ME call, wait | SC |
| the VME converts the pixels to YUY2 and DMAs them into the USB chunk buffer in main RAM | ME |
| read the carry out (the last 6 pixels, which spill into the next chunk's first words), queue the USB request | SC |

The raw rows go through the ME's own RAM because on the ME the `0x04xxxxxx` range is the VME, not the GE's VRAM:
the ME cannot read the framebuffer directly. While the ME converts chunk *n* out of one half of the staging block,
the DMA already fills the other half with chunk *n+1* (`me_csc_preload()`).

The USB stream is one UVC payload per frame: 12-byte header, then 480x272 YUY2, sent as chunks. The pixel stream
starts 12 bytes into a buffer, so a chunk's first and last pixels straddle neighbouring buffers; the 3-word
**carry** hands those over between consecutive jobs.

## Getting our code onto the ME (MIST)

The ME is **not** reset and Sony's core is not replaced. Following MIST (m-c/d, MIT), a copy of
`me_csc_me.S`'s blob is placed in the game's user partition and its address is written into **slot 13** of the
ME's syscall table. Command 13 of Sony's own ME call then runs it.

* The blob is position independent: no `la`, no data loads from itself, caller-saved registers only, no stack.
  It is an ordinary function (`jr $ra`), called by the stock dispatcher with `jalr`.
* **Writing slot 13:** on the PSP-1000 ME image, Sony's command `0x6A` (its handler is the syscall-table entry at `0x88346AC0` in the image) is
  `*a0 = a1[0x78/4]; return 0`, a one-word copy anywhere the ME can address. Sent through sceMeCore it reads and
  writes the slot under Sony's own lock, with no DMACPlus window and no ME reset. The handler's four
  instructions are compared in main RAM before it is used. Other ME images have no known equivalent: they use the
  DMACPlus window, which needs the ME's own bus clock (`0xBC100050`) enabled first, so a model other than the
  PSP-1000 probably gets no picture.
* **Opening the DMA window:** after injection, `me_probe()` runs a no-job pass of our blob that ORs `0x1F` into
  the ME's own `0xBC100050`. Until something sets those bits (a fresh ME reads `07`), DMACPlus cannot reach the
  ME's memory.
* Slot 13 is put back at shutdown only if its original value was read at setup and no job is outstanding. A slot
  that holds something other than the originally unused value is never overwritten.

## Running a job

Each job is **command 13 of `sceMeCore_driver_FA398D71`**, the call the game's own ME users go through. It takes
the `SceMediaEngineRpc` mutex, writes the command block into SRAM `0xBFC00600`, interrupts the ME, sleeps until
the reply interrupt sets an event flag, reads the result and unlocks. So our job waits while the game holds the
ME, and the game's calls wait for ours.

Two rules came out of getting this wrong:

* **Return normally.** MIST's own exit jumps to `0x883004C0`, which is the delay slot of the call that sends the
  reply. Exiting there leaves the call hanging with the ME mutex held, and the game's next ME call blocks behind
  it. Our code ends with `jr $ra` and result 0; the dispatcher stores the result and sends the reply.
* **Never trust the SRAM status word.** It and the parameter block are shared with every game ME call. Completion
  is judged from our own mailbox (`done == seq`), never from them.

**Mailbox** (user partition, uncached, `struct csc_mbx` in `me_csc.c`, offsets in the header of `me_csc_me.S`):
job number `seq`, `src`, `dst`, `npix`, then from the ME `entered`, `done`, `cpuid`, `runs`, `ticks`, the ME's own
reads of the clock/reset registers, and `vm[0]` (0 = converted, 1 = VME or its DMA busy at entry, `0x1xx..0x3xx` =
a bounded wait ran out, the middle digit says which). The ME claims a job in `entered`, so a late duplicate
trigger can't run a job twice. The waiting thread sleeps in 100 us steps so the game keeps running.

## The staging block

Not a fixed address. A guessed fixed block at `0x10000` was written about 500 times a second into memory a
game's codec was also using and corrupted a cinematic. The block now comes from the ME's own heap with Sony's
`sceMeMalloc` / `sceMeFree` (ME commands `0x180` / `0x181`, through the same locked call): 2 x 15,360 bytes for
the two chunk halves + 128 for alignment = 30,848 bytes, 64-byte aligned, checked to lie inside the ME's 2 MB. A
reloaded ME has a new heap, so the pointer is dropped on every re-injection and allocated again by the next chunk.
It is freed at shutdown while the slot is still ours.

Main RAM keeps only: the mailbox (320 bytes), the DMACPlus list for one chunk (8 x 32 bytes), the 2 KB parity
mask, the 8 USB chunk buffers (the USB controller sends from main RAM and the VME writes into them), and the
audio ring.

## The VME kernels

One per source format, all RGB -> YUY2, BT.601 limited range, 6 passes, one result halfword per pixel (Y in the
low byte, U for even pixels / V for odd in the high byte; the parity mask is in `top1`).

| format | kernel | origin |
|---|---|---|
| 8888 | `tools/yuy2_8888.vmeg.c` | VME branch `convert8888`, unchanged |
| 5551 | `tools/yuy2_5551.vmeg.c` | VME branch `convert5551`, unchanged |
| 565 | `tools/yuy2_565.vmeg.c` | VME branch `convert`, renamed |
| 4444 | `tools/yuy2_4444.vmeg.c` | the 5551 kernel with 4-bit channels, every coefficient x17. New, never run on hardware |

Build chain: `.vmeg.c` -> `vmegc --compat fat` -> `.vmecalls` -> `tools/gen_me_vme_kernel.py` -> straight MIPS
in `src/me_vme_kernel*.inc` (register writes to the VME's datapath at `0x440F8000`, bounded polls, no table in
memory). `--compat fat` is needed: the toolkit marks the plain add opcode as not portable to the PSP-1000.
`tools/check_me_vme_kernel.py` runs the generated code on the toolkit's Python VME model; that checks the maths,
not the DMA addresses or waits.

16-bit sources come in through a 16-bit DMA, 32-bit through a 32-bit one. The per-stage timers of the ME job in
the debug log have been unreliable: the ME's CP0 Count was found stopped (Cause.DC set), and clearing that did not
revive it. Use the host-side call time instead.

## The environment check

The ME is the game's too. Loading its audio or video codec modules boots a different ME image, which puts the
original syscall table back, slot 13 included, and leaves our trigger pointing at nothing. **Before every
trigger** the SC checks, read-only:

1. the ME core image's witness word in main RAM (`0xA8300018`) is the one seen at setup,
2. slot 13 still holds our word (command `0x6A` through the locked call),
3. the set of loaded modules is unchanged (codec modules are loaded some time before the ME is rebooted).

Any difference: no trigger, nothing written to the ME's SRAM, calls fail with `ME_CSC_ERR_PAUSED`. Once all three
have been stable for 2 s, a reset slot is injected again (at most 3 times a session); a slot that holds anything
else is final. A call that doesn't return is reported by a watchdog (`STUCK`).

## The codec gate (current experiment)

`me_csc_codec_busy()` reads bit 2 of `0xBC100070`, the video-codec (AVC) power bit: 3 idle, 7 decoding in every
log. While it is set, **nothing** in the plugin touches the ME, VME or DMACPlus; `main.c` resends the last frame
(`hold_frame`). The log shows `video codec power ON/OFF` at each change and `video codec powered: N chunk calls
skipped` every 5 s.

Why: a game that plays a cutscene through the decoder froze when it ended: the display stopped flipping and
`0xBC100070` stayed at 7, so the game hung inside its own decoder shutdown. Our job resets and drives the same VME
block and DMAC the decoder uses, and an earlier log caught a job in the middle of a VME run at the moment the game
powered the decoder down. That is the last thing that is ours, runs only during the cutscene, and touches the same
hardware, so it is the suspect. It is a theory.

**This is a test, not the design.** The cutscene is not captured. If the game now survives, the real fix is a
converter that is safe while the decoder runs, used for that window only. If it still freezes, the ME job is
cleared and the cause is elsewhere in the plugin (USB, the audio hooks, setup). Run it at least 10 s past the end
of the cutscene so the log contains the failure.

## What was tried and dropped

Each of these was a reasonable theory that a hardware log then contradicted.

* **MIST's own trigger** (write the parameter block, zero the status word, interrupt the ME, take no lock). It
  rewrites the shared block ~500 times a second and doesn't serialise against the game's calls.
* **Restarting the ME to open the DMA window**, MIST-style and then Sony-style (suspend with a 2 MB save,
  reset, set the clock word, resume; see `analysis/ME_RESTART_SONY.md`). The Sony-style version worked and kept
  the game's voices alive, but restarting an ME under a running game froze games that otherwise boot. Removed
  once command `0x6A` made it unnecessary.
* **A fixed eDRAM block.** Corrupted a cinematic (see above).
* **"DMACPlus aborts hang the decoder."** Timeouts no longer clear the channel's enable bit, and the per-chunk slot
  check no longer uses DMACPlus. A later log had no DMA timeout at all and the game still froze, so this theory
  is dead. (The changes stayed: they are safer.)
* **"The ME restart / memory layout explains the cutscene freeze."** The layout differed between builds that
  froze and builds that didn't, and it never mattered.
* **A CPU fallback.** Deliberately not there: converting on the main CPU is exactly the cost on the game this
  design exists to avoid, so a dead ME stops the picture (last frame repeated) instead. The old CPU loops
  (`src/swap_asm.S`, the C kernels in `main.c`) are unused leftovers from the RGB32 days.

## Open

* The cutscene freeze (above).
* The ME call per chunk doubling mid-session in one 5551 log, with nothing logged when it happened.
* Rare `STUCK` stalls of the ME call (~1 s, self-recovering).
* Jobs of 16-32 rows instead of 8: the per-call fixed cost (~0.35 ms) dominates, so this is the next real speed-up.
  It touches the display check, so it's a separate step.
* Other models (see the README).

## Reading the debug log

Look for, in order: `me_csc: setup done`, `first job done`, per-5-s `me_csc:` statistics (call and copy time per
chunk, `preload hit/miss`, chunks per format), `ME ENVIRONMENT CHANGED` (the ME was reloaded; capture pauses ~2 s),
`TIMEOUT ... channel left alone` (DMA), `STUCK` (an ME call that didn't return), and the codec lines above.
