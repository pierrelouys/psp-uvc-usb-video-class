# The 8888 conversion on the Media Engine (experimental)

**Question this build answers:** can the capture's own work run on the Media Engine (ME) of a game that is
using the ME, through MIST, while the stream runs? It is not meant to be fast or tidy. There is no fallback
and there are no build options: if the ME does not do the work, the 8888 picture stops and the log says why.

Method: MIST (Media Engine Injected Syscall using Transfer) by m-c/d, MIT, `third_party/MIST-LICENSE.md`. The
register sequences are those of the earlier MIST probe, which ran our code on the ME on hardware (session 1 of
its log: the ME executed the blob, cpuid 1, handshake and ALU result correct, three runs).

## What runs where

| step, per chunk (8 rows, 3840 pixels) | who |
|---|---|
| wait until the ring buffer is free (USB) | SC |
| copy the 8 raw rows out of VRAM into the staging buffer (main RAM, user partition), in stream order | SC |
| check the display address (flip / format change: re-read, as before) | SC |
| write the 3 carry words into words 0..2 of the chunk buffer, arm the job, trigger slot 13 | SC |
| **VME: read the eDRAM block, swap R/B, write pixel i to word 3 + i of the chunk buffer** (see "The VME kernel replaces the scalar loop") | **ME** |
| read the carry out (the ME's last 3 pixels, behind the chunk), queue the USB request | SC |

5551, 565 and 4444 are converted by the SC as before.

Why the SC still reads VRAM: no MIST sample has the ME read the GE's VRAM, and on the ME the
`0x04xxxxxx`/`0x44xxxxxx` range is the VME (scratchpad, buffers), not the GE's VRAM. Main RAM through the
uncached alias is what the probe proved the ME can read and write. So the ME gets the part it can certainly
reach: the conversion, from main RAM into the USB buffer (which is in main RAM too).

## Files

* `src/me_csc_me.S` (+ the generated `src/me_vme_kernel.inc`): the ME code. Position independent, caller-saved
  registers only, no stack; an ordinary function the stock dispatcher calls and which returns with `jr $ra`.
* `src/me_csc.c`: setup (witness word, code copy into the user partition, slot 13 read / write / read-back
  through DMACPlus), the per-chunk calls, statistics, shutdown.
* `src/main.c`: `capture_frame()` calls `me_csc_load()` and `me_csc_convert()` for 8888.

The old probe (`src/mist.c`, `src/mist_me.S`, `MIST_PROBE.md`, `UVC_MIST*` make options) is removed: it would
fight over slot 13.

## The handshake

Mailbox (user partition, uncached): `seq` (job number, 0 while the SC fills the staging buffer), `src`, `dst`,
`npix`, then from the ME `entered`, `done`, `cpuid`, `runs`, `ticks`.

* Completion is judged by `done == seq` in the mailbox, never by the SRAM status word: that word and the
  parameter block at `0xBFC00600` are shared with the game's own ME calls.
* A trigger can be lost (a game call written right after ours replaces the shared parameter block). If the ME
  has not entered the job after 150 ms the same job is triggered again, once (2 triggers in all).
* **Before every trigger the SC checks that the ME is still the one we injected into** (next section). If not,
  nothing is triggered and the ME's SRAM mailbox is not written.
* The ME claims a job in `entered` and a run that finds it already claimed does nothing. So a late first
  trigger cannot run a job twice, or still be reading the staging buffer while the SC refills it.
* The waiting thread sleeps (100 us polls), so the game, and its ME work, keep running.

## The environment check (added after the second hardware log)

Before every trigger (`env_sample()` in `src/me_csc.c`; it only reads, never writes to the ME):

1. the ME core image's witness word in main RAM (`0xA8300018`) is the one seen at setup,
2. slot 13 still holds our word (read with ME command 0x6A through the locked call on the PSP-1000 image, since
   the Me2Sc channel is no longer used per chunk; the Me2Sc channel on other images),
3. the set of loaded modules (`sceKernelGetModuleIdListForKernel`, count and an order independent sum) is the
   one seen at setup.

Any difference: no trigger, state "paused", frames fail with `0x80C50004`. The log gets one
`ME ENVIRONMENT CHANGED` line (what differs, with the witness, the slot, the module count) and the names of
the modules that appeared. While paused, every frame samples the three again; once they have stayed identical
for 2 s the ME is judged stable and:

* slot still ours: the ME was not reloaded, `ME stable again (slot 13 still holds our word ...)`, work resumes;
* slot back to the value found at the first injection (0, unused): the ME was reloaded, our word is injected
  again (`slot re-inject`, then a read-back) and work resumes; at most 3 times in all;
* anything else (an unknown core image, a slot holding another non-zero value, a DMA that does not complete):
  `ME LOST: ...`, the 8888 picture stops, the ME is not touched again. A slot with another non-zero value is
  never overwritten: it may be a function the ME's own code calls.

`REINJECT_AFTER_RELOAD` (a constant at the top of `src/me_csc.c`, not a build option) set to 0 makes a reload
final instead: the capture then stops cleanly for good, which is the safest setting if re-injecting turns out to
upset the game.

At shutdown the original word is written back only if the slot still holds our word (after a reload it does
not, and writing the old word into the new image's table would be wrong).

The one new kernel import is `sceKernelGetModuleIdListForKernel` (NID `0x05D915DB`) and
`sceKernelFindModuleByUID` (`0xCCE4A157`) in `stubs/LoadCoreForKernel.S`, both as in the SDK's stub file. If the
plugin does not load at all, look there first.

## Reading the log (`uvc_debug.log`)

At the first 8888 frame:

* `me_csc: setup: witness ..., slot 13`, `mailbox ..., staging ..., code ... copy verified`,
  `slot 13 at ME 0018A244 holds ...` (the original, put back at shutdown), `slot read-back ... (ok)`,
  `setup done`.
* `me_csc: first job done: entered after N us, done after M us, ME cpuid 00000001, T ME ticks`:
  **the answer.** cpuid 1 is the ME (the SC reads 0).

Every 5 s, next to the `Stream:` lines:

* `me_csc: K chunks converted by the ME (cpuid 00000001); per chunk: wait ... (start ..., max ...), ME loop
  ... ticks, SC copy ... us; ... triggers (... lost), ME entries ...`. `captured ... 8888 N` in the video line
  counts whole frames sent.

Failures (each logged once, then every frame fails with `Frame error 0x80C50001`):

| line | meaning |
|---|---|
| `setup FAILED: the Sc2Me DMA ... did not complete` (after `dma slot write: TIMEOUT` or `channel ... busy`) | the slot could not be written (seen once in the probe's session 2) |
| `NO ANSWER: the ME never entered our job` | 2 triggers with the environment unchanged, the ME never ran slot 13 for our job (`runs` shows whether it ran our code at all) |
| `ME ENVIRONMENT CHANGED: ...` then `module appeared: ...` | the ME's image, slot 13 or the module set differ from the injection: the ME is left alone (`0x80C50004`), then `ME stable again` or `ME LOST` |
| `ME LOST: ...` | the ME changed and could not be used again; reason in the line; the ME is not touched again |
| `ME DIED: it entered our job and did not finish it` | the ME started the conversion and stopped; the SRAM crumb says where: `CAFE0012` = in the pixel loop (staging reads / chunk buffer writes), `CAFE0013` = at the done word |

Error codes: `0x80C50001` not ready (setup failed or lost earlier), `0x80C50002` ME died, `0x80C50003` no answer,
`0x80C50004` paused (the ME changed, waiting for it to settle).

## The VME kernel replaces the scalar loop (this build, nothing compiled or run)

The ME's scalar pixel loop is gone. The conversion of a chunk is done by the ME's VME (Virtual Mobile Engine), by
the method of the VME branch (`src/vme.vmeg.c`, Th6uD1nk / mcidclan, MIT). It is not an option and there is no
fallback: `src/me_csc_me.S` contains only the VME job.

**Output format: RGB32, not YUY2.** The stream has one format (RGB32) and the CPU kernels for 5551, 565 and 4444
write it too; a YUY2 output would have needed a second stream format and new kernels for all of them. So the VME
writes word `3 + i` of the chunk buffer = `R << 16 | G << 8 | B` in its low 24 bits for the source pixel
`0xAABBGGRR`. A VME word has 24 bits, so the 4th byte is not the scalar loop's 0xFF; RGB32 does not use it. The carry protocol (3 words in, the last 3 pixels behind the chunk) is unchanged.

| step, per chunk | who |
|---|---|
| `sceMeCore` runs slot 13: check the mailbox, put the VME's register file in the state `vmeLibWipe()` leaves | ME |
| runs of up to 1024 pixels: DMA eDRAM -> scratchpad top0 (32-bit), the 1-pass kernel, DMA scratchpad base2 -> chunk buffer + 12 (32-bit) | ME / VME |
| give the DMAC registers and the two bus clock bits back as found | ME |

* `tools/yuy2_8888.vmeg.c` is the kernel in vmegc's language; `tools/yuy2_8888.vmecalls` is what `vmegc` makes of it
  (the body of `void rgb8888()`, verbatim); `tools/gen_me_vme_kernel.py` turns that into straight MIPS,
  `src/me_vme_kernel.inc` (every register write is a `sw` to `0x440F8000 + 4 * index`, the flow word and the 0x18
  trigger go to `0x440FF008`, a finish is a bounded poll of `0x440FF000 & 0x800`). The `.inc` is committed; run
  `python3 tools/gen_me_vme_kernel.py` after changing the `.vmecalls` file. The vmegc compiler itself is in the
  VME branch (`vme2/vmegc.py`): `python3 vmegc.py --compat fat tools/yuy2_8888.vmeg.c -o out.c`, then copy the kernel's calls.
* One pass: `top0 << 16` (red), `top0 & 0xFF00` (green), `top0 >>> 16` (blue, unsigned), two adds.
  Compiled with `vmegc --compat fat`: the toolkit marks the plain add (0x010) as not portable to the PSP-1000,
  and the first build used it. The adds are 0x030 with register A = 0 now.
* **The first build of this kernel sent garbage:** the ME code read `base0 + 0x400`, and the kernel wrote
  `base0 + 0`. What was sent was whatever the VME's last user had left there. It also used `>>`, which is signed:
  a blue of 128 or more lowered green by one. Both show in the model; check any kernel change with
  `tools/check_me_vme_kernel.py <vme2-next-level folder>` and keep `KERNEL_OUT_WOFF` in step.
* Every wait now writes `(mask >> 8) | 0x80` back to `0x440FF000`, as the stock wait does. It did not before.
  The model has no such status, so what the missing write did on hardware is unknown.
* The kernel is code in the blob, not a table: the ME reads nothing of it through the D-cache. The blob is about
  2 KB; the setup accepts up to 4 KB.
* Waits are bounded (about 0.1 s each). `vm[0]` of the mailbox says how a job ended: 0 converted; 1 the VME or its
  DMAC was busy at entry (Sony's own work: nothing touched, the chunk is skipped, `0x80C50005`, the frame fails,
  the next one asks again); `0x1xx` / `0x2xx` / `0x3xx` a wait ran out (`0x80C50006`, the 8888 picture stops).
* The bus clocks of the VME (`0xBC100050` bit 5, `0xBC100054` bit 0) are switched on for the job and put back.
  The DMAC registers `0x440FF01C..3C`, `004` and bit 7 of `000` are restored.

Log, every 5 s: `me_csc: ME job N ticks` is the whole job; the next line splits the VME job per chunk in ME ticks:
register reset, pixel DMA in, kernel, result DMA out, VME runs, chunks skipped because the VME was busy.

**Unverified, look at these first if the picture is wrong or the ME hangs:**

1. The 32-bit result DMA (control `0x48`, the stock ring-to-memory routine's value) to a destination that is
   4-byte but not 16-byte aligned (chunk buffer + 12).
2. That the hardware places the kernel's output where the model does (base buffer 2).
3. The `vme_reset` sequence and the `0x18` trigger are taken from `vmeLibWipe()` / `vmeLibTrigger()` of the
   me-core-mapper library; the wait on `0x440FF000 & 0x800` is the one of `meCoreDMACPrimWaitVMEFinish()` as the
   previous session read it from the firmware.
4. Sony's codecs use the same VME and DMAC. The job refuses to start if they are busy, but it cannot know if a codec
   expects its context to survive between two of its own calls: ours overwrites the 112-word context
   (Sony loads its own before every use).

## Known risks and limits

* Slow: one ME call per chunk, 34 per frame. If the probe's 27-35 ms start latency holds (unconfirmed: it may
  be the game's own ME period), a frame takes about a second. The flip check runs on the SC's snapshot, so a
  frame is assembled from chunks of different game frames (a seam per chunk, never a half-drawn chunk).
* Every trigger clears the shared status word and rewrites the shared parameter block, 34+ times a frame. A
  game call that is pending at that moment can be lost, or see our -567 as its own. The probe survived 3
  triggers; this does far more. Watch for game audio or video stalling.
* If the ME dies inside our code the game's own ME work can hang.
* Slot 13 is put back at shutdown only if its original value was read at setup and no job is outstanding.

Nothing was compiled or run on hardware.

## First hardware log (build 2026-12-09 03:28)

Setup stopped before the ME was asked to do anything: the slot read worked (Me2Sc, slot 13 held 0), then the
slot write was refused with `channel BC800180 busy (status 0000C000)`. That was a wrong check in this code,
not the hardware: in the DMACPlus status word only bit 0 means "transfer running"; `0xC000` has bit 0 clear
(idle) and carries configuration bits left by the game or the system. The completion wait had the same fault
(it waited for the whole word to become 0), which may also explain the probe's session-2 "timeout".

Fixed: busy and done test bit 0 only; the transfer is still started with exactly 1 (as dmacplus.h and the
probe); afterwards the configuration bits found before are written back with bit 0 clear. Each setup DMA now
logs `dma ...: done in N us (status before ..., after ..., restored ...)`.

The game was not disturbed by that run (the ME was never triggered). Later in the same log the game switched to
a 5551 framebuffer in main RAM (`0xa82acf00`), which this plugin never captures; that is unrelated.

## The second hardware log (build 2026-12-09 03:31): what it shows

The setup of the first log now worked, and the ME did the conversion: `first job done: entered after 259 us,
done after 1302 us, ME cpuid 00000001`. It then converted **1433 chunks (42 whole frames, 66 ms per frame)**
next to the game, with no sign of trouble. So the ME can do the work, quickly, while the game runs. It stopped at
job 1434, at the moment the game's opening cinematic started, and the game hung (soft freeze).

What the failure line says (`NO ANSWER`, 13.4 s into the session):

* `runs=1433 entered=1433 done=1433`, `seq=1434`: the ME never entered our code again, not even for a "no job"
  run. Four triggers over 600 ms, nothing. This is not the ME being slow or busy (a job took 1.3 ms until then):
  the ME was not dispatching slot 13 at all any more.
* `params=0000000D ...`: the doorbell (word 0 of the shared block, `13`) was still set 600 ms after the last
  trigger. Nothing consumed it.
* `SRAM status=00000001`: our trigger had cleared it to 0; something wrote 1 afterwards. Not ours (`-567`, a
  crumb) and not a game call's usual result: it looks like the ME core's own start-up writing.
* The ME's cycle counter ran backwards inside the last completed job (`ticks=4294408576` = -558720; it was 0 in
  the first job): the ME's CP0 Count was reset while our loop ran. In the first job nothing ran a timer on the
  ME; here something re-initialised the ME's timer/exception set-up.

Reading: the ME was being **reloaded by the game** (a cinematic loads the video codec; MIST's README warns that
`sceUtilityLoadAvModule` must come after the injections, because it reboots the ME with another image). A reload
puts the original syscall table back, so slot 13 reads 0 again, and it leaves our doorbell set. Our code
(which never looked at the ME, only at the mailbox and the SRAM) then sent 4 triggers (that build re-triggered 4 times) at an ME that was booting
or that now dispatched slot 13 = 0. A game that is waiting on its decoder to come up is not going to recover
from a clobbered boot handshake (it shares `0xBFC00600/0x700` with our triggers). That fits "freeze exactly when
the cinematic starts" and "audio calls go on, audio data is silent".

It is **not** contention (the capture is cheap: 1.3 ms of ME time per chunk) and it is not that "the capture and
the game's ME functions cannot coexist": they coexisted for 1433 jobs. What cannot coexist is a trigger sent
into a ME the game is rebooting. This reading is **not proven**: the log has no slot read-back after the failure
and no module list. The new code reads exactly that, so the next log decides it:

* `ME ENVIRONMENT CHANGED ... [ slot modules]` with `module appeared: ... sceVideocodec / sceAudiocodec / mpeg ...`
  and `slot ... 00000000`: confirmed, and the capture should carry on after `slot re-inject`.
* `ME ENVIRONMENT CHANGED ... [ modules]` only, slot still ours: the module load is harmless; the capture resumes
  after 2 s. If the game still hangs, the trigger is not what hangs it; look at the next point.
* The game hangs after `slot re-inject` / `ME stable again`: triggering while the ME decodes is what the game
  cannot take. Set `REINJECT_AFTER_RELOAD` to 0 (the capture then stops at the first reload and leaves the
  game alone).
* `NO ANSWER` with an environment still unchanged: the ME stopped dispatching for another reason; the new line
  `NO ANSWER, environment now` shows the slot, the witness and the modules at that moment.

Nothing in this change was compiled or run.

## Jobs go through Sony's ME call (replaces MIST's trigger)

This supersedes the trigger, retry and timeout descriptions above, and the reload reading of the second log.
The third log showed image, slot and modules unchanged at the failure.

`me_wrapper.prx` (decompiled): `sceMeCore_driver_FA398D71` locks the `SceMediaEngineRpc` mutex, writes the command
block, interrupts the ME, waits on an event flag set by the ME's reply interrupt (not cleared before sending),
reads the result and unlocks. Our own trigger took no lock and nobody consumed any reply. **Theory, untested:** a
stale reply makes the game's next call return early. Each job is now command 13 of that function.

**Unverified:** that the exit through `0x883004C0` sends the reply. If it does not, the first call never returns
and the game's ME calls queue behind it. The log then shows `first job: calling sceMeCore` and, 1 s later,
`STUCK` (`done=1`: our code ran but no reply came). `NOT DONE` means the call returned without the job done.
A good run shows `first job done: sceMeCore returned 0x00000000`.

The conversion waits while the game holds the ME. There is still no CPU fallback.

## Fourth log (build 04:16): STUCK with done=1, cause found in the ME image

`meimg.img` (PSP-1000) decrypted and disassembled. The dispatcher calls the table entry with `jalr` (0x88300498),
stores the result in 0xBFC00628 (0x883004B8) and calls 0x88313230, which writes 1 to 0xBC100044: the reply.
0x883004C0, where MIST's exit jumps, is the delay slot of that call, so both are skipped. Our code ran, no reply
came, and the call held the ME mutex, so the game's ME calls waited behind it.

Fix: return with `jr $ra`, result 0. The status word 0xBFC00700 is no longer written (crumbs removed).
This also disproves the "stale reply" theory above: the old exit never sent one.
The other image (slim and later) was not checked.

## Recovery after the ME's DMA window closes (build 2026-12-09, after the fifth log)

Both logs ended the same way: `dma slot check/read: TIMEOUT ... status 00000001` at the game's menu -> game
transition (first log at about 31 s, second at setup), after which the code set `state = -1` and never looked
at the ME again, so even restarting the stream in OBS could not bring the picture back. The witness word, the
loaded modules and slot 13 never changed in the first log, so this was the DMACPlus window to the ME
(not a reload) failing for a while; the log does not say why, or for how long.

Now no such failure is final:

* A failed setup (`setup FAILED (attempt N)`) leaves the state at "not set up", keeps the blocks and the code
  copy, and is tried again after 1 s, doubling to 8 s. Setup is repeatable: a slot that already holds our word
  is not written again, and nothing is written blind (a failed slot read fails the attempt).
* A paused ME whose slot cannot be read is looked at again every second (each failed look costs 50 ms, so not
  every frame) instead of being declared lost after the settling time. An unknown core image also waits.
* `me_csc_stream_restart()` (called at "Start streaming!", acted on by the capture thread at the next
  `me_csc_load()`) resets all of it: a given-up state goes back to setup at once, a pause is re-judged at
  once, and the re-injection count of the session starts again. A job that may still be running on the ME
  (`busy`, after NOT DONE) is never touched.
* Kept final on purpose: a slot holding a value other than the one first found (could be a function the ME
  calls) is not overwritten, until OBS restarts the stream; then it is re-checked, not forced.

What to look for in the log: `ME stable again`, `setup succeeded after N failed attempt(s)`,
`stream restarted: the ME is set up again`. If the DMA window never reopens, the log will show timeouts about once
a second and the picture stays off; that would mean the ME is held in reset or its eDRAM is unreachable by
that channel while the game's cinematic or loading runs, and recovery then depends on what the game does next.
Not compiled or run.

## Sixth log (build 05:12): retrying does not help, the ME's DMA window stays dead

After the transition every DMACPlus access to the ME times out (reads and writes, setup and slot check), through
four setup attempts over 8 s and after OBS restarted the stream; the witness word and the module list never
change. So this is not a short closure. MIST.md says the ME-side DMACPlus only runs once its bus-clock enable
bit has been set on the ME itself (value passed through ME SRAM 0xBFC0071C at an ME boot, system-control
0xBC10004C/0xBC100050 on the SC side). The working theory is that the game's own ME handling at the menu ->
game transition (stop, reset or reboot with another bus-clock value) switches that off. Not proven.

This build only adds evidence: `me_csc: hw[setup ok]` (good state) and `hw[dma timeout]` (bad state, at most
every 4 s) log 0xBC10004C, 0xBC100050, 0xBC100058, ME SRAM 0x700/0x704/0x71C, both DMACPlus channel status
words and the DMAC interrupt status. Read-only; nothing in the ME path changed.

### What the decompiled firmware says (LOWIO.PRX, me_wrapper.prx, power_01g.prx)

* `sceSysregMeBusClockEnable/Disable` set/clear bit 0 of 0xBC100050; `sceSysregMeResetEnable` sets bit 2 of
  0xBC10004C; `sceSysregAvcResetEnable` sets bit 5 (0x20). On this firmware the NIDs are 0x38527743 (MeBusClockEnable),
  0xC4C21CAB (MeBusClockDisable), 0x457FEBA9 / 0x48F1C4AD (MeResetEnable / Disable); the SDK stub NIDs
  (0x44F6CDA7, 0x158AD4FC, ...) are not what this firmware exports.
* me_wrapper's `sceMePower_driver_B37562AA` (video codec power) switches the AVC off by asserting its reset,
  clearing bit 2 of 0xBC100070 and telling syscon, and on again via ME command 8; it mirrors the state into ME SRAM
  0xBFC00718. So the game powers the video codec down when its video ends.
* Working theory, not proven: our DMACPlus window to the ME only works while that video-codec power / clock state
  is on. That fits the logs (fine during the logo videos, dead for good once the game leaves video, and OBS
  cannot change that). The `hw[...]` log lines now include 0xBC100070 and 0xBFC00718 to check it.

## Seventh log (build 09:29): the cause is the video codec's power, and the fix

| | working | in game (run 2) | after the video (run 1) |
|---|---|---|---|
| 0xBC100070 (AVC power, bit 2) | 7 | **3** | **3** |
| 0xBC100050 (bus clocks) | DE3D | DE3D | DE1D, later DC1D |
| 0xBC10004C (resets) | 80 | 80 | A0, later F0 |
| 0xBFC00718 (ME's AVC mirror) | 4 | 0 | 0 |

In run 2 the clocks and resets are identical to the working state; only the AVC power bit differs. So the ME's
DMACPlus window only answers while the AVC is powered. The game powers it off with Sony's
`sceMePowerControlAvcPower(0)` when its video ends (later also asserting the AVC reset and dropping clocks).

Fix: every DMACPlus access to the ME (`me_read_word` / `me_write_word`, which also covers the per-job slot check)
that times out checks 0xBC100070 bit 2; if it is off it calls Sony's `sceMePowerControlAvcPower(1)` (import
`stubs/sceMePower_driver.S`, NID 0xB37562AA, which powers the AVC, sends the ME its command 8 and releases the AVC
reset), waits 2 ms and repeats the access once. If the bit is already on nothing is called. The existing
re-injection logic then handles a slot that was lost. Log lines: `the video codec is powered off`, `video codec
power now`, `hw[after avc power on]`.

Unknowns: whether `1` is the argument a game passes (the code only passes it on to syscon; the SDK name suggests
on/off); whether the game's own power-off later races our access (then the next failed access repowers again);
whether the ME's slot 13 survives the power cycle (the paused path re-injects if not). Not compiled or run.

## Eighth log (build 09:36): AVC power is not the whole story; clock-enable bits

Run 1 (setup ok during the logo videos, window dead at ~34 s) and run 2 (setup attempted after the video, never
succeeded):

| | run 1 working | run 1 dead | run 1 after `AvcPower(1)` | run 2 dead | run 2 after `AvcPower(1)` |
|---|---|---|---|---|---|
| 0xBC10004C reset | 80 | A0 | 80 | A0 | 80 |
| 0xBC100050 clocks | DE3F | DE1D | DE1F | DE3D | DE3D |
| 0xBC100058 | 01AD2603 | 00AD2603 | 00AD2603 | 01AD2603 | 01AD2603 |
| 0xBC100070 AVC power | 7 | 3 | 7 | 3 | 7 |
| 0xBFC00718 | 4 | 0 | 4 | 0 | 4 |

* `AvcPower(1)` (the ME command 8 round trip works, so the ME itself is alive and answers) restores reset, power and
  the ME mirror exactly, and the window stays dead in both runs. So AVC power is necessary at most, not sufficient.
* Run 1: still different from the working snapshot after the repower: bit 5 of 0xBC100050 and bit 24 of 0xBC100058
  (bit 1 of 0xBC100050 came back, probably through command 8). Nothing in the dumped LOWIO / me_wrapper / power
  modules clears those two; the game's video teardown (code not in the dump) does. 0xBC100050 bits 0-3 are the ME and
  AW bus clocks (the DMACPlus homebrew samples write 0x0F / 0x1F there), so a clock gate on the path is plausible.
* Run 2: every register we log equals the working state after the repower, and the window is still dead. This one is
  not explained. (Earlier sessions saw a working DE3D there, so bit 1 of 0xBC100050 is not what matters.) Something we
  cannot see from the SC side differs, for example ME-local state (MIST needs the ME-side bus clock enable, passed
  through 0xBFC0071C; we read 00200000 there in every state).

Change (not compiled or run):

* `window_step()`: after a timed-out access, once the AVC power is on, put back one clock-enable bit at a time (only
  setting, only bits that were set in the snapshot taken when setup succeeded) and repeat the access after each. The
  log names the bit that reopened the window (`clock-enable bit ... set`, then `the window answers again after N
  recovery step(s)`). Without a snapshot (setup never succeeded) the reference is 0xBC100050 = 3F and bit 24 of
  0xBC100058, which is an assumption from one PSP-1000 and logged as that.
* New `dump[...]` log lines: every word of 0xBC100040..7C and 0xBFC00700..2C at setup ok and at each dma timeout.
  For run 2 this is the way to find what differs, since the four registers in `hw[...]` do not.

Expected: run 1 either shows `window answers again` and the picture comes back, or the two bits were not the cause
and the dumps are the next evidence. Run 2 will fail the same way, now with full dumps.

## Ninth log (build 09:43): nothing the SC can read explains the dead window

Setting back bit 5 of 0xBC100050 and bit 24 of 0xBC100058 (and the AVC power) did nothing. After that, every word of
0xBC100040..7C and 0xBFC00700..2C was identical to the working state (the dumps) and the window was still dead. So the
SC-side clock/reset/power theory is closed, and the AVC repower and clock-bit recovery were removed again (they
only wrote to hardware the game owns, to no effect). Bit 5 of 0xBC100050 also gets cleared again by something
shortly after being set. The ME answers calls, so what is dead is ME-local state.

Change (not compiled or run): one probe per pause (`me_probe()`), only when the single change is "slot unreadable"
(same image, same modules). It runs our ME code through Sony's call with no job. The ME code now always reports the
ME's own reads of 0xBC100050/40/58/4C/70 into the mailbox (words 9..13) and, when the SC sets word 14, ORs it into the
ME's 0xBC100050 (0x1F, as the DMACPlus ME samples do). Then the slot is read again and the result logged:
`probe: ... ME's view ...` and `probe: the DMA window ANSWERS again / is still dead`.
The 09:48 run never entered the probe: the condition required "slot unreadable" to be the ONLY change, and a later poll evidently had another flag (probably the module list). Now only an unchanged core image is required, and a skipped probe logs why.
Risk: the call has no timeout and slot 13 is assumed still ours; if it is not, the call hangs (debug watchdog logs it).

## Clock restart (not compiled, not run)

When the DMA window is dead at setup (second run, after the game loads), `setup()` now restarts the ME once, MIST-style, then reads the slot again.
It runs only if AVC power (0xBC100070 bit 2) is off, the ME mirror word 0xBFC00718 is 0 and no job is running.
Values come from the PSP-1000 ME image (analysis/meimg/README.md): 704 = 0x1F (the ME writes it to its 0xBC100050), 71C = 0 (bytes restored from the save buffer; the reset keeps ME RAM, so nothing is restored).
The log shows `clock restart:` lines and a `dump[before restart]` / `dump[after restart]` pair.

## Restart side effects removed (not compiled, not run)

Symptom after the clock restart worked: the game starts with music but without voices, then dies a few seconds later.
The log of that run shows `reset(4C)` going from `00000080` to `00000000` at the restart and staying there, and
`sram 700` left at `FFFFFFFC`, `71C` at 0, `60/64/68` overwritten. The restart wrote `0xBC10004C = 0` (as MIST does on a
clean system) and so released a bit the kernel had set; it also left the ME restart words in SRAM.
`clock_restart()` now saves the reset register, SRAM 0x60/64/68, 700, 704 and 71C first, pulses only on top of the
saved reset value, and puts every word back once the ME is in its command loop (`dump[restored]`).
Not proven: that bit 7 or these words are what silences the voices. The restart also resets the ME CPU (interrupt
controller, stack) and pulses VME/AVC under the game; the firmware's SceMediaEngineRpc mutex was not taken, because
its kernel export is not known from the files at hand (me_wrapper.prx was not attached this session).
`dump[...]` lines now also show the RPC mailbox 0xBFC00600..62C that the game's own ME calls use.

## Early injection (not compiled, not run)

Log of the build with the restore fix (uvc_debug_1.log): the game no longer crashes and exits cleanly, but the voices
are still absent and capture still stops. So the reset bit and the SRAM words were not the cause of the voices.
Before the restart, the ME mailbox held command 0x100 with game buffers (`dump[before restart] BFC00600`): the game
was using the ME (most likely for audio decoding) when the restart reset the ME CPU under it. The "nothing decodes"
gate only looks at AVC power, so it cannot see that.
Run 1 of the same log shows the way that needs no restart: with slot 13 already holding our code, the probe
(our ME code sets the ME's own 0xBC100050) reopened the dead window.
`me_csc_early_poll()` (main loop, once a second, only while no stream runs) now injects slot 13 as soon as the window
answers, normally while the game's logo videos still use the ME. It never restarts the ME and does not start the
retry back-off. The restart in setup() remains only as the last resort when the first frame finds no slot and no
window. Log lines: `early setup done`, or one `early setup not possible now`.
Not known: whether the window is still open when the plugin loads in the second run.

## Restart under the ME call lock (not compiled, not run)

Log of the build with early injection (uvc_debug.log, 11:05 build), second run (the game proper): the plugin loads while
the DMA window is dead (AVC power off, ME-local 0xBC100050 reads 07), `early setup not possible` every second, and the
only way in is the last-resort restart at the first captured frame. The mailbox dump just before it still holds the
game's command 0x100 with buffers (`BFC00600: 00000100 00000000 089D7000 49CF48C0 ...`): the game was using the ME
(voice decoding) and the ME CPU was reset under that call. The reply never comes, so the voices never start and the
thread waiting on it hangs a little later while the music, which is not decoded on the ME, keeps playing. The first
run of the same log (window reopened by the probe, no restart) has none of this.

Every ME call of the firmware goes through `sceMeCore_driver_FA398D71`, which locks the mutex "SceMediaEngineRpc"
(created in me_wrapper.prx, `sub_014E0`), writes the mailbox, interrupts the ME, sleeps on an event flag, reads the
result and unlocks. So `clock_restart()` now finds that mutex by name (every threadman id type is listed and each id
asked with `sceKernelReferMutexStatus`; stubs/ThreadManMutex.S) and locks it with a 1 s timeout before touching the
ME: that waits for a call in flight to finish and keeps the game's next call out until the restart is done and the
SRAM words are put back; then it unlocks. If the mutex is not found, or not obtained within 1 s, there is no restart
(logged). Log lines: `ME call lock "SceMediaEngineRpc" found: uid ...`, `clock restart: ME call lock held`,
`ME call lock released`, or the NOT done variants.

Unknowns: the threadman type id of mutexes and the size `sceKernelReferMutexStatus` accepts are tried, not known (three
sizes, all types 2..20); the import of those three functions through ThreadManForUser is from NIDs, not tested here.
If the log says the lock was NOT found, the restart is skipped and the window stays dead. Whether the restart under
the lock is enough for the voices (the ME-side state of the game's decoder lives in ME RAM, which a restart keeps)
is the test.

Correction: the first version imported the three mutex functions through a stub (stubs/ThreadManMutex.S). That build
loaded nothing and wrote no log: an import the firmware does not resolve stops the whole module. The stub is gone;
`me_csc.c` now looks the functions up in the export tables of `sceThreadManager` at the moment the restart needs them
(`thread manager (module found): LockMutex ... ` is logged). A miss only disables the restart.


## Sony's suspend/resume instead of a bare reset (not compiled, not run)

Symptom of the previous build: the game gets past the crash, starts with music but without voices, and dies a few
seconds later while the music plays on. The restart there only pulsed the ME reset ([71C] = 0), under the ME call lock.

Cause found in the firmware (analysis/ME_RESTART_SONY.md): Sony never resets a running ME. It sends ME command 0x18F
(ME_SUSPEND), which writes the ME's data cache back and invalidates it, copies the ME's 2 MB RAM to a save buffer, writes
the cache back again, and halts. Only then is the ME reset. On resume the ME's restart path copies the RAM back. The ME's
command loop writes back only the main-RAM range after each command, so the ME's private RAM (the voice decoder's
contexts) sits in dirty cache lines; a bare reset throws them away. That fits music (not on the ME) playing on, voices
gone, and a thread waiting on a dead decoder.

`clock_restart()` now does Sony's sequence step for step under the ME call lock: suspend through command 0x18F with the
firmware's own save buffer (SysMemForKernel FDC97D28 = address, D3CA555C = size, looked up at run time), wait for 700 =
FFFFFFFE, ME reset assert and SC bus clock off, then OR 0x1F into the saved clock word 704 (the one change: Sony saves 07),
patch the stub words at 0xBFC00060/64/68 with the buffer address, cache write-back, 700 = FFFFFFFD, ME reset release, wait
for 700 = FFFFFFFC, settle 30 ms, 700 = 0. VME, AVC reset, AVC power and mirror 718 are not touched.

Nothing is done (and why is logged) when the save-area exports are missing, the address or size is outside what the ME's
restart path accepts, or the SRAM stub is not the template (analysis/ME_RESTART_SONY.md). Log lines: `ME save area ...`,
`the ME suspended itself in N us`, `the ME reports its RAM restored after N us`, `dump[after suspend]`,
`dump[after restart]`.

What the run will show: if voices come back and the game runs on, the cache was the cause. If the suspend does not
answer within 3 s the ME was not reset and the log says so. Risks: the suspend/resume copies 2 MB each way through the ME
while the ME call lock is held (tens of ms for the game's ME calls); the save-buffer exports are called with no arguments
as me_wrapper does, but were not verified on hardware.

## eDRAM staging

The chunk's raw rows no longer go through the main CPU. `me_csc_load()` builds a linked list of one DMACPlus Sc2Me
item per row (the first 256 bytes of the staging block), the channel copies the rows from VRAM into the ME's eDRAM at
0x00010000 (packed, 480 pixels each, the VME branch's 8888 buffer address) and the function returns when the copy
is complete. The mailbox `src` word then points the unchanged ME code at 0xA0010000, the uncached alias of that eDRAM.
The ME code itself (src/me_csc_me.S) is not changed.

Untested assumptions: 0x00010000..0x00013BFF is not used by Sony's ME firmware or a game's codec (the ME image sits
at 0x101000..0x17E724, the slot table at 0x18A244); the debug log prints 16 words at both ends of the block once,
before the first copy (`eDRAM block ... non-zero`), so a used block shows up. If the DMA window is dead, the copy
fails after DMA_TIMEOUT_US and the chunk is handled like a failed slot check (pause, probe).
Compare `copy` and `call` in the `me_csc:` statistics line with an earlier log (CPU copy: 0.31 ms and call 1.30 ms per chunk).

## Capture findings and the two changes that followed (USBPcap of a run with a video stall and an audio toggle)

* Every video pause starts within about 5 ms of a `me_csc: hw[stats]` log line (87.48, 105.61, 110.97 and 116.87 s of
  the capture; pauses of 13.1, 0.4, 0.9 and 1.8 s). The host keeps 16 bulk requests queued and never errors; the PSP
  just stops sending. `log_hw()` writes with `LOGNOW` (open, write, close on the Memory Stick) on the video thread
  every 5 s. The 5-second report now uses `log_hw_stats()`, which goes through the ring buffer like every other
  report line. Event-time `log_hw()` calls (setup, DMA timeout) are unchanged.
* The long pause ended about 200 ms after the audio interface was switched off, with audio still delivering data
  throughout it (12,897 of 12,900 packets non-empty). Why audio streaming makes the Memory Stick write block for so
  long is not known.
* After an audio off/on the host polls the endpoint every millisecond and receives only zero-length packets
  (18,660 of 18,660); the PSP's log shows no bytes sent. The PSP's own phase measurement finds 1-14 IN tokens
  where about 60 are expected, so no SOF gate is installed and nothing is sent. The cause is not known yet.
  From the driver code: enabling the endpoint (0x39C4) writes CNAK and flush, so the NAK bit is the same at the
  first and the second activation; cancelling (0x26D4 -> 0x27F4 -> 0x4278) never clears the "descriptor armed"
  flag (bit 10) or the hardware descriptor, and only the TDC interrupt does, which is masked once the queue is
  empty. A request cancelled while armed (the usual case) may therefore leave that flag set. Unproven.
* `usbbus_ep_log()` (debug builds) logs the controller's endpoint registers and the driver's flags, queue and
  ISO-pending mask before each phase measurement and when it fails. Compare the first activation with the one
  after the toggle: a different `flags` word (bit 10), a non-zero `queue head`, or a different `ctl`/`desc` shows
  what the first stream left behind.

## ME heap block instead of a fixed eDRAM address (not compiled, not run)

The block at 0x10000 was a guess. The runs that froze or corrupted the intro cinematic wrote into it about 500 times a
second, and the log showed it non-zero before the first write there (the source was never established), so a fixed
address cannot be trusted with a game's codecs. It is now allocated from the ME's own heap:

* `sceMeMemory_driver` in me_wrapper.prx: 92D3BAA1 = ME command 0x180 (malloc), 6ED69327 = 0x181 (free),
  C4EDA9F4 = 0x182 (calloc). They are called through `sceMeCore_driver_FA398D71`, the locked call every ME user shares.
* `ed_alloc()` runs from the first `me_csc_load()` (not from the early setup), only after the environment check
  passed. It asks for 15360 + 128 bytes, aligns up to 64 and logs `sceMeMalloc(...) returned`. If the returned
  address is not in the ME's 2 MB eDRAM the block is freed and the 8888 picture stops (no fallback); the log says so.
* A reloaded ME has a new heap: the pointer is dropped at every re-injection and allocated again by the next chunk.
  After the ME restart (suspend/restore of the 2 MB) the heap is restored with everything else, so the block stays.
* Shutdown frees the block (command 0x181) while the slot is still ours, before putting the slot word back.
* Unverified: that command 0x180 takes the size in a0 and returns the pointer (the decompiled wrapper shifts the
  arguments), and that the heap lives in eDRAM. The first log line `sceMeMalloc(15488) returned ...` answers both.

## Shared DMACPlus interrupt status is no longer cleared (not compiled, not run)

`dma_run_ex()` ended every transfer with the samples' `clearPendingOperations()`: 0xFFFFFFFF into 0xBC800008 and
0xBC800010. Those are the acknowledge registers of the interrupt of *every* DMACPlus channel. Sony's handler
(LOWIO.prx sub_0512C, analysis/decompiled/LOWIO.c) reads each channel's bit in 0xBC800004 / 0xBC80000C, acknowledges it
and calls that channel's completion handler. A completion that was pending when we cleared never reached its handler,
and the thread waiting for it never woke. That ran about 1000 times a second (the per-chunk slot check as well as the
row copy). Now the control word of our transfers has bit 31 (terminal count interrupt enable) clear, so they set no
status bit, and nothing is written to the two registers. Completion is the channel's enable bit going clear, which the
row copy (it never had bit 31) already relied on.
Not proven to be the cause of the freeze in the intro cinematic; it is a defect either way.

## Preload: the copy overlaps the ME call (from the VME branch's three-stage idea)

The ME heap block is now two chunk halves (2 x 15,360 bytes + 128). While the ME converts chunk n out of one half,
`me_csc_preload()` (called from `capture_frame` after the display check, before `me_csc_convert`) starts the
DMACPlus copy of chunk n+1 into the other half. The next `me_csc_load()` with the same arguments only waits for
that transfer (normally already finished) instead of starting and spin-waiting on one; `copy` in the `me_csc:`
stats line is now the wait that is left. `preload hit/miss` counts the two cases (a miss = first chunk of a
frame, or the display flipped, so the arguments differ and the load is done again). The display check still
comes after the copy and before the chunk's request is queued, so a flip is caught as before (the window
between copy and check is longer by one ME call, which can only cause a redundant re-read, not a torn chunk).
Not compiled, not run.

## The ME's 0xBCC00000 block is switched off (not compiled, not run)

From the VME branch (`UVC_ME_QUIET`) and the reload README ("The 0xBCC00000 Registers"): by default that block keeps
working on the ME's eDRAM in the background. Our ME code now writes -1 to 0xBCC00000 and 1 to 0xBCC00030 and
0xBCC00040, once per mailbox (word 120 of the mailbox is the "done" flag), on the first entry of our code after a
(re-)injection. There is no option and no fallback. The SC clears the flag at every re-injection, since a reloaded ME
has its default setup again.

* Sony's ME image has no access to this block (no `lui` with 0xBCC0 anywhere in analysis/meimg/meimg_full_disasm.txt),
  so what the firmware or a decoder expects of it is not known. The README's claim comes from a custom core.
* The ME's reads of the three registers before and after the write are in mailbox words 96..116 and logged once per
  injection (debug build): `me_csc: ME 0xBCC00000 block, before ... after ...`. If the after values are not
  FFFFFFFF/1/1 the writes did not take.
* Perf comparison: the `me_csc:` stats line (`call` per chunk) against the 125958 build. The expectation, not a
  measurement, is that the ME call (0.50-0.66 ms per chunk) gets shorter and stops drifting upward over a run.

## YUY2 (replaces RGB32)

The stream is YUY2 now, not RGB32 (descriptor GUID, 16 bits per pixel, frame size halved). The ME runs the VME
branch's hardware-proven `convert8888` kernel unchanged (`tools/yuy2_8888.vmeg.c`, `vmegc --compat fat`, 6 passes):
per job the parity mask (1024 halfwords, 0 / 0xFFFF, kept behind the staging buffer, address in mailbox vm[1])
is DMA'd into top1 (16-bit, control 0x52), then per run of up to 1024 pixels: pixels eDRAM -> top0 (32-bit), the
kernel, result base0 + 0x400 -> chunk buffer byte 12 + 2 i (16-bit, control 0x5A). The carry is still 12 bytes
(3 words), now 6 pixels; the SC reads it at word npix / 2. YUY2 is top-down, so rows go in framebuffer order.
Only RGBA8888 is capturable; 565 / 5551 / 4444 get the YUY2 black hold frame (their RGB32 loops are unused).

## 5551 on the VME

RGBA5551 is converted by the ME too, with the VME branch's hardware-proven `convert5551` kernel, unchanged
(`tools/yuy2_5551.vmeg.c` -> `tools/yuy2_5551.vmecalls` -> `src/me_vme_kernel5551.inc`, 6 passes). The SC copies
the rows at 2 bytes per pixel (`me_csc_load(..., bpp = 2)`), mailbox vm[3] = 1 selects it: the pixels come into
top0 by a 16-bit DMA (control 0x52, as `vmeLibMemTo16`), the source advances 2 bytes per pixel, the kernel is
`vme_kernel5551`; mask, output and carry as for 8888. The RGB32 VFPU 5551 loop is no longer used.
`tools/gen_me_vme_kernel.py` without arguments regenerates both `.inc` files.

## 565 on the VME

RGB565 is converted by the ME as well, with the VME branch's hardware-proven `convert` kernel, unchanged but for
its name (`tools/yuy2_565.vmeg.c` -> `tools/yuy2_565.vmecalls` -> `src/me_vme_kernel565.inc`, 6 passes, wait
codes 0x1C1..0x1C3). The format goes to the ME in vm[3]: 0 = 8888, 1 = 5551, 2 = 565 (`ME_CSC_FMT_*`,
`me_csc_load(..., fmt)`); 5551 and 565 both come in by a 16-bit DMA. Only 4444 still gets the black hold frame.
The me_csc log no longer says "8888" for every format: job errors name the format of the job, and the stats line
counts chunks per format.

## 4444, restart guard, working stage timers (2026-12-10)

* **RGBA4444 now runs on the ME** (format 3 in vm[3]): `tools/yuy2_4444.vmeg.c` is the 5551 kernel with 4-bit channels
  (R 0..3, G 4..7, B 8..11) and every coefficient times 17 (4-bit v = 17 v on the 0..255 scale). The VME branch has no
  4444 kernel, so this one is new and untested on hardware. `tools/gen_me_vme_kernel.py` regenerates all four `.inc`
  files; its waits use timeout codes 0x201..0x203. Nothing is black-held any more.
* **Clock restart guard:** `clock_restart()` only suspends the ME when the mailbox command (0xBFC00600) is 0x100, the
  value every restart that worked found. With 0x187 there (as in the hung session) it releases the lock, logs
  `WAITING` and tries again at the next attempt.
* **Stage timers:** they read 0 because the ME's CP0 Count was stopped (Cause.DC, bit 27). The ME code now clears it at
  the start of each job (as the VME branch does at ME start). The stats log gains an `ME job split` line: share of the
  whole ME job per stage, plus an estimated us from the host-measured call time.

## Injection without the DMACPlus window; the ME restart is gone (not compiled, not run)

Black capture: the ME's own 0xBC100050 reads 07 until something sets more bits, so DMACPlus cannot reach the ME's
memory, so slot 13 could not be written. The clock restart that was meant to cover this refused to run, or (without
its guards) froze the PSP, depending on the state the game had left.

The PSP-1000 ME image's command 0x6A (0x88346AC0) is `*a0 = a1[0x78 / 4]; return 0`: a one-word copy anywhere the
ME can address. Sent through sceMeCore it reads and writes slot 13 under Sony's own lock with the window dead. Command
13 then runs our code with no job, which ORs 0x1F into the ME's 0xBC100050, and the window opens. The same path
recovers after the game resets the ME. clock_restart(), the thread manager lookups and the early injection are removed.

The handler's four instructions are compared in main RAM before it is used. Other ME images (slim and later) have not
been read: they still inject through DMACPlus only, so a dead window there still means no picture.

Log lines to look for: `writing ... with ME command 0x6A`, `probe: the DMA window ANSWERS again`, `setup done`.

## Diagnostic: as little of the game's memory as possible (not compiled, not run)

Based on 034453. The ME path no longer keeps the 15 KB staging area or the 2 KB parity mask in the game's user partition:

* The staging block in main RAM is now the mailbox (320 bytes) plus the DMACPlus list of one chunk (8 x 32 bytes), 640 bytes
  with alignment, instead of 17,792. Nothing else of the old staging buffer was used since the raw rows go to the ME's eDRAM.
* The parity mask is built in the module's own image (`mask_src`) and copied by one Sc2Me transfer into the ME-heap block,
  which is now `[half 0 | half 1 | mask]`, 2 x 15,360 + 2,048 + 128 = 32,896 bytes asked from `sceMeMalloc` (it was 30,848).
  The ME reads it from its eDRAM exactly as it reads the pixels (`vm[1]` = `0xA0000000 | ed_mask`). It is copied again
  whenever the heap block is allocated again (first chunk, and after every ME reload). If that copy fails, the block is
  freed and the chunk fails like a failed row load (paused, or `NO_ANSWER`).
* The audio block no longer reserves the two unused transmit-buffer strides (15,488 bytes): `TX_BUF_COUNT` is 0.

Still in the game's user partition, and why:

| block | bytes | why it cannot go to the ME |
|---|---|---|
| `uvc_ring` (8 chunk buffers) | 62,016 | the USB controller sends from main RAM, and the ME's VME writes the converted pixels into it |
| `uvc_tx` (audio ring) | 16,448 | the main CPU's audio hook writes it and the audio thread reads it |
| `uvc_me_csc` (mailbox + list) | 640 | the main CPU polls the mailbox, and the ME code checks that it is a user-partition address |
| `uvc_me_code` (the ME blob) | words x 4 + 64 | not moved: the code must exist before the ME can be made to open the DMA window that a copy into eDRAM needs, and a reloaded ME loses it |

The module image, its .bss (log ring, audio packets, `mask_src`) and the thread stacks are not user-partition memory.
`UVC_RING_N` (`src/main.c`) is the one knob left that would shrink the total further; it also shortens the queue of USB
requests in flight, so it is left at 8.

## Mask back in main RAM, kernel-partition log line (not compiled, not run)

Based on 055415. The 2 KB parity mask is back in the main-RAM staging block (behind the DMACPlus list, `mask_phys`, as in
034453), so the sceMeMalloc block is 2 x 15,360 + 128 = 30,848 bytes again and `ed_alloc` no longer does a mask DMA.
Main RAM for the ME path: mailbox 320 + list 256 + mask 2,048 + 64. `log_user_memory()` now also logs
`kernel partition (1): free N, largest block M` (SysMemForKernel 9697CD32 / E6581468, stubs added).

## DMACPlus out of the steady state (build 2026-12-10, after 052203)

Evidence: every cinematic run that froze (014930, 034453, 052203, 053851) has a DMACPlus timeout with the Sc2Me/Me2Sc
channel left at 0xC000 / 0xC001 while the codec power (0xBC100070) is 7; runs that got past the cinematic have none.
Memory layout differed between those builds and never mattered. Working theory (supported by the logs, not proven):
on timeout we wrote the enable bit to 0, aborting a transfer half done on a gated bus, and the codec's own transfer
on the same channel pair (0xBC800180 / 0xBC8001A0, shared with Sony's sceDmacplus) then never finished.

Changes (nothing compiled or run by the author):

1. The per-chunk slot check no longer reads through Me2Sc. `slot_read()` uses ME command 0x6A (locked sceMeCore
   call, no DMACPlus) on the PSP-1000 image; if the ME is not usable for a call it reports the slot unreadable
   without any DMACPlus access. Re-injection (`slot_write`) does the same. Other images keep the DMA path.
   Setup, the clock probe and shutdown still use DMACPlus (not steady state).
2. A DMA timeout never clears the enable bit. The channel is left alone, the frame fails, and the channel is marked
   stuck: further starts return at once (no 50 ms wait per chunk) until it goes idle by itself or DMA_RETRY_US
   (1 s) passes. Log line: `dma ...: TIMEOUT ..., channel left alone` and `dma: channel ... went idle by itself`.
3. Because the slot check no longer touches the DMA window, a dead window is detected where it is used: a failed
   row copy sets `win_dead`, which makes the environment check report `dma-window-dead` and reuses the pause /
   probe / settle recovery. `me_open()` clears it when the probe's DMA read answers again.

Not changed: the row copy (VRAM -> ME eDRAM) is still on Sc2Me, one linked transfer per chunk. If the freeze
remains, that is the next suspect and moving it off DMACPlus costs about 10 ms per frame on the CPU.
What to check in the next log: any `TIMEOUT ... channel left alone` line, the `dmac sc2me st=` value in the hw
lines (0xC000 idle is normal; 0xC001 stays set only while a transfer is stuck), and whether `avcpower(70)` drops
7 -> 3 after the cinematic.


## Codec gate (build after 060223)

The 060223 log (DMACPlus aborts removed, slot check moved off DMACPlus) shows no DMA timeout at all and the game
still froze after the cinematic. So the DMACPlus-abort theory is dead. What is left that is ours and runs during the
cinematic: the ME job itself, which resets and drives the VME and DMAC that the game's AVC decoder uses.

This build keeps ALL of our hardware activity off while the decoder is powered (0xBC100070 bit 2; 3 idle, 7
decoding in every log): `me_csc_codec_busy()`. `me_csc_load`, `me_csc_preload`, `me_csc_convert` and the frame loop
(which sends the last frame again via `hold_frame`) all check it. The cinematic is therefore NOT captured in this
build (OBS shows the last frame before it). It is a test, not the final design:

* game survives the cinematic -> our VME / DMAC use was what hung the decoder; next step is a converter that is safe
  while the decoder runs (CPU, or the ME without touching the VME), used only for that window;
* game still freezes -> the ME job is exonerated; the cause is elsewhere in the plugin (USB, audio hooks, setup).

Log: `me_csc: video codec power ON/OFF (0xBC100070 = ...)` at each change, and `video codec powered: N chunk calls
skipped` in the 5 s statistics.
