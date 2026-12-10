# sceUSB_Driver (USB.PRX, 6.61) – isochronous IN, read from the firmware

Method: pspdecompiler run on USB.PRX; its C output drops shifts, so every address below
was re-checked with a disassembler built on the same Allegrex decoder (`dis_tool.c`,
which needs `allegrex.h` from pspdecompiler). Addresses are offsets from the module's
text base (what `m->text_addr + off` uses in audio.c). The decompiled and disassembled
copies of Sony's module are not in the repository; dump `flash0:/kd/` from your own PSP
to reproduce this.

Status: section 6 is implemented in `src/audio.c` and runs on a PSP-1000 (about 150,000
audio packets in one debug log, 0 errors). Not resolved: audio that stays silent after
the host's audio source is toggled off and on (the poll-phase measurement fails after
a restart), and section 2d is still unproven by a log.

The controller is an AMD5536-style UDC at 0xBD800000 (ep regs +0x20 each: 0 ctl, 4 status,
8 bufsize, 0xC maxpkt, 0x14 desc ptr; 0x400 devcfg, 0x404 devctl, 0x408 devsts, 0x40C
devirq status, 0x410 devirq mask, 0x414 epirq status, 0x418 epirq mask).
This is an inference from the register layout and the descriptor format, not a datasheet.

## 1. What the firmware does (proven from the code)

1. Endpoint enable, 0x39C4: for an ISO IN endpoint `ep[0x1C] = 1 << (bInterval-1)`
   (struct at 0x9A50 + 0x24*ep), FIFO = 2*wMaxPacketSize. Read at alt-setting enable.
2. sceUsbbdReqSend (0x2328) appends the request to the endpoint queue and calls kick 0x40B8.
   - kick returns at once if endpoint flag bit0 ("running") is already set (0x40F8-0x4104).
   - otherwise for ISO: clears devirq 0x20 (0x40C), UNMASKS the SOF interrupt (0x410 bit 5),
     sets bit in the ISO-pending mask (0x9C72), sets running.
   - it does NOT touch the DMA descriptor. Nothing is armed yet.
3. SOF interrupt (ISR 0x6CF0, loop 0x6E68-0x6ECC): for each ISO endpoint in 0x9C72 whose flag
   bit10 ("descriptor armed") is clear: `jal 0x65F8` at 0x712C, then SOF is MASKED again
   (0x7134-0x7144). One-shot per kick.
4. Arm routine 0x65F8: sets bit10; length = min(wMaxPacketSize, remaining); for ISO writes
   descriptor status bits 26:16 = `((FN+1) | (ep[0x1C]-1)) & 0x7FF` where FN = devsts[28:18]
   (11 bits, = frame*8 + microframe) (0x66EC-0x6718, the three instructions audio.c patches);
   then desc ptr (reg 0x14), sync, ctl |= 8 (poll demand).
5. Completion: EP IRQ 0x4B60 -> 0x5394. TDC (status 0x400) -> 0x671C: clears bit10; if bytes
   remain -> 0x65F8 again immediately (target FN+1|mask, no SOF wait); else 0x27F4 completes.
   The IN-token bit (0x40) only arms NON-ISO endpoints (0x5458); for ISO it is just cleared.
   If the EP IRQ shows TDC/BNA/HE while the descriptor is not yet DMA_DONE, the driver sets a
   500 us alarm (sceKernelSetAlarm) and re-checks (0x4FEC).
6. 0x27F4 (complete head request):
   - queue empty after it: 0x4278 clears running, masks the endpoint IRQ, masks SOF, THEN the
     callback runs. A ReqSend from inside the callback is therefore a clean fresh kick.
   - a successor is queued: head = successor, `jal 0x40B8` (0x2908) -> returns at once because
     running is still set. SOF stays masked, nothing arms the successor.
7. No code anywhere checks for a missed/late frame. There is no late status handling.

## 2. What follows

### 2a. The audio chain stalls are a firmware orphan, triggered by the plugin
A request queued behind an in-flight ISO request is never armed (6 above). The timed scheme
alternates two slots and in audio_alarm() only tests `audio_slot_busy[i]` of the slot it is
about to use. If a completion is late by more than one tick (the 500 us alarm path, interrupts
off in a video ReqSend, the 5-17 ms completion gaps seen in the logs), the tick submits slot B
behind A. When A completes, B is head but never armed; B stays busy. Next tick A is queued
behind B. Both busy, no completions, tm_stuck_run climbs, watchdog restarts the chain.
That is exactly the logged signature ("both slots busy, stuck run N, no completion"), and
matches the old comment "queueing several ahead stalls after the first".
Rule the firmware needs: never more than ONE request outstanding on the ISO endpoint; submit
the next only after the previous callback (or after cancel). Inferred from code + log
signature; not yet confirmed by a log line that submits while the other slot is busy.

### 2b. There is no "microseconds" problem in the firmware, only in the plugin
ReqSend does not arm; the next SOF ISR does, at the microframe after ReqSend, with
target = that microframe + 1. So ReqSend at microframe m arms at m+1 for target m+2.
That is why arm_d = phi - 2 works and why `measured phi` needs no extra offset
(the "offset 2" in audio.c is the one-microframe ISR hop, not a calibration constant).
The plugin spends its CPU on a timer that wakes ~60 us early and then spins up to 300 us
(audio_wait_arm_phase) to hit a 125 us window that the SOF interrupt already hits by itself.

### 2c. The mask
bInterval 4 -> mask 7 -> stock target always phase 7. `|` can only set bits, so no static
mask serves phi != 7. Writing ep[0x1C]=1 at runtime (data, not code) gives mask 0, same as the
existing "+1, no mask" patch.

### 2d. Not provable from the firmware
Whether the UDC holds a descriptor whose frame number is in the future (phase-lock would then
work with any arming time) or looks at it once in the next microframe (plugin captures say
once). Firmware has no code for either case. All plugin results so far agree with one-shot.

## 3. Design that needs no timer and no arming window (not implemented)

The SOF interrupt fires every microframe, in sync with the host, and the ISR reads the real
frame counter. Use it as the clock:

* Patch 0x712C `0x0C00197E` (jal 0x65F8) -> `jal plugin_sof_hook`.
  hook(a0=ep): `if (((devsts>>18)+1 & 7) == phi) call 0x65F8(a0)`; otherwise return.
  Preserve a0, ra and the callee-saved registers the ISR uses (s0-s5).
* Patch 0x713C `0x35EE0020` (ori t6,t7,0x20, masks SOF) -> `0x35EE0000`, so SOF stays
  unmasked while no descriptor is armed. After arming, bit10 makes the ISR skip the endpoint;
  0x4278 re-masks SOF when the request completes.
* Keep `usbbus_target_patch(1,0)` (target = FN+1, mask 0). Then target = phi exactly.
* Submit exactly one request per millisecond from anywhere (thread, completion callback,
  any time in the previous ms). The ISR arms it at the microframe before phi. No spin,
  no window, no 125 us tolerance on the plugin side. If the ISR is delayed past one
  microframe, that millisecond is lost; the next gate pass is 8 microframes later.
* Cost: about 7000 short SOF ISRs/s while a request waits, versus the current per-ms timer
  plus up to 300 us busy-wait. Measure before committing.
* phi: the start-of-stream measurement can stay. The EP IRQ already fires at every IN token
  while a request is queued (epirq mask is open), so a hook at 0x5460 could track phi
  continuously, which covers "the right microframe keeps changing".
* A cheaper variant keeps the timer but removes the spin: submit any time, let the gate
  align it. Same two patches.

## 4. Order I would do it in (when code changes are allowed)
1. Single outstanding request (2a). Smallest change, removes the stuck restarts and their
   ~100 ms silences.
2. SOF-gate hook (3). Removes windows, spin and skipped milliseconds.
3. Log, per second: ISR arms, gate skips, TDC count, time from arm to TDC. One run settles
   2d (a late-armed request that never completes would show as a TDC gap).

## 5. Limits
Decompiled code was checked by reading disassembly of 0x27F4, 0x40B8, 0x65F8, 0x5394 and
0x6CF0 only; other paths (reset, suspend, stall, OUT) were not audited. The hook ABI details
(register use at 0x712C) need checking against the disassembly of the SOF ISR (+0x6CF0) before writing it.

## 6. Implemented (UVC_AUDIO_GATE=1, default)

(The first version of this section left SOF open for every microframe while a request
waited, about 7000 interrupts per second. That was rejected as too expensive and replaced
by the design below.)

* One request outstanding: the timer path now submits only when BOTH slots are free
  (it used to test only its own slot, which is the orphan case in 2a).
* SOF gate: audio.c usbbus_sof_gate(phi) redirects the jal at +0x712C to usbbus_sof_hook,
  which calls the arm routine (+0x65F8) only when ((devsts>>18)+1)&7 == phi, and then masks
  SOF itself (devirq mask bit 5), as the driver did. The driver's own masking at +0x713C
  (`ori t6,t7,0x20`) becomes `ori t6,t7,0` so it cannot close SOF after a declined call.
  SOF therefore stays one-shot per request, except for the extra microframes a too-early
  request waits. The jal word in memory is RELOCATED
  (0x0C000000 | ((text_addr+0x65F8)>>2 & 0x3FFFFFF)), not 0x0C00197E; the code derives it
  and refuses to patch if either word differs. Both words are restored at shutdown.
* Sending is anchored to the hardware: a completion happens in the host's poll microframe.
  The completion callback reads the frame counter, and sceKernelSetAlarm (callable from
  interrupts) sends the next request UVC_AUDIO_GATE_UF (default 6) microframes after the
  poll, into the other slot. The gate holds it until the microframe before the next poll:
  2 SOF interrupts per millisecond at UF=6 (3 at UF=5). Slack: anything sent between poll+0
  and about poll+6.9 microframes is armed correctly, so the alarm needs no 125 us precision.
  Event model (analysis/gate_model.py): 99.98% of polls served with ideal latencies, ~95%
  with a pessimistic made-up latency mix; a missed poll costs that poll only, never a restart
  or a stall.
* No free-running timer and no spin in gate mode. The first request is sent from the audio
  thread. Packet sizes still come from audio_pull().
* Watchdog: 10 ms period in gate mode. A restart reuses the measured phase unless two
  restarts happen within a second.
* If the gate cannot be installed (different firmware, phi not measurable) the timer path
  runs, with the one-outstanding rule.
* Debug log: `audio: SOF gate ...` at every start and a `sof gate:` stats line
  (armed, skipped, completions). Healthy: armed ~= completions, skipped ~1 per armed.
  armed >> completions means descriptors armed in the right microframe are not being sent
  (settles 2d); completions stalling with armed flat means the ISR is not running.
