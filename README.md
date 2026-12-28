# PSP USB Video Class (UVC) plugin

Streams the PSP screen and game audio to a computer over USB, as a standard webcam plus a standard USB
microphone. No driver is needed on the host: OBS, mpv, ffmpeg, PotPlayer and friends see a capture device.

This is a fork of [xerpi's psp-uvc-usb-video-class](https://github.com/xerpi/psp-uvc-usb-video-class). It keeps
that plugin's USB/UVC skeleton and changes most of what sits behind it: the pixel conversion now runs on the
PSP's **Media Engine** instead of the main CPU, so the game keeps more of its own CPU time, and game audio is
captured too.

**Status:** works on a PSP-1000 in the games tried, except around video cutscenes. Not tested on any other
model. See [Limits](#limits-things-that-wont-play) before relying on it.

## What it does

* **Video:** 480x272, YUY2 (4:2:2), advertised at 30 and 60 fps. The conversion is BT.601, limited range.
* **Audio:** 44.1 kHz, 16-bit, stereo, as a USB Audio Class 1.0 input next to the video. Only audio played by
  games is captured; the XMB's own sounds are not.
* **Where the work happens:** for each chunk of 8 screen rows, the DMA controller copies the raw pixels out of
  VRAM into the Media Engine's own RAM, and the ME's Virtual Mobile Engine (VME) converts them to YUY2 and
  writes them straight into the USB buffer. The main CPU only does the bookkeeping and the USB side. There is
  no CPU fallback: if the ME can't be used, the picture freezes on the last frame and the debug log says why.
  Design and history: [`ME_CSC.md`](ME_CSC.md).
* **All four PSP framebuffer formats** are handled (8888, 565, 5551, 4444), each with its own VME kernel.
* **Tear protection:** the display address is checked after every chunk. If a game flips buffers while a frame
  is being read, the frame restarts from the new front buffer instead of mixing two.
* **The stream never stops.** When the screen can't be read (see limits), the last frame is sent again about ten
  times a second, so the host doesn't drop the device.
* **Shares the ME with the game** through Sony's own locked ME call, and checks before every job that the ME
  hasn't been reloaded or changed underneath it.
* CPU and bus clocks are held at 333/166 MHz while a USB cable is connected (a game may lower them).

## Tested on

| | |
|---|---|
| Console | **PSP-1000 only** ("phat"), custom firmware 6.61 (the version whose modules were analysed) |
| Games | two commercial games, one of them for most of the logs. A test log, not a compatibility list |
| Host | OBS |

### Performance

From `uvc_debug.log` runs on that PSP-1000, steady-state stretches. A frame is 34 chunks of 8 rows; "conversion"
is the time spent on one frame from first row to last USB request.

| Format | Frame rate seen | Conversion per frame | ME call per chunk | Notes |
|---|---|---|---|---|
| 8888 | ~30 fps steady (interval 32.5-33.5 ms) | 15-24 ms | 0.35-0.52 ms | ~49 fps in a stretch where the game itself drew that fast. USB send is ~0.1 ms, negligible. |
| 565 | ~60 fps in light scenes (16.8 ms), 30 fps in busier ones | 15-21 ms | 0.34-0.38 ms best, ~0.5 busy | 0 frame errors in steady play. |
| 5551 | ~30 fps for the first 95 s, then ~21 fps | 17-21 ms, then 34-38 ms | 0.4 ms, then 0.9 ms | The ME call doubled mid-session and stayed there. Cause not found; suspected the game using the ME or bus harder. |
| 4444 | not measured | | | The kernel is new (the VME work this builds on has none) and has never run on hardware. |

What to read into these:

* A 60 fps frame only fits when the ME call is at its best (~0.34 ms). Each call has a fixed cost of about
  0.35 ms whatever it carries, so the floor is the round trip, not the pixel work. Bigger jobs (16-32 rows)
  would help; that is not done.
* Where the conversion doesn't fit in one vblank, the stream settles on 30 fps (two vblanks per frame).
* A game that is busy on the ME slows the plugin: one log caught a menu-to-game transition at ~9 fps (ME call
  2.9 ms average, 14 ms worst) with no errors.
* A watchdog `STUCK` line appeared once at ~105 s in a 565 run, recovered by itself, ~1-2 s of video lost.
* Game audio: about 150,000 packets in one log, 0 errors.
* These come from earlier builds of this code. The current build (the codec gate below) has not been run yet.

## Limits: things that won't play

* **Pre-rendered video cutscenes that use the PSP's hardware video codec (AVC).** In two games, running ME jobs
  while the game's decoder was powered ended in a hang: the game froze at the end of an intro cinematic, or on
  the load screen after it, with the display no longer flipping and the decoder never finishing its power-down.
  The cause is not proven. The current build **stays off the ME, VME and DMA controller whenever the codec
  power bit is set** and resends the last frame instead. So *cutscenes are not captured*, and whether this stops
  the freeze is what the next test will show. Treat any game with FMV as at risk.
* **The HOME menu and anything drawn in main RAM.** The scanout has to be in VRAM, on a 64-byte boundary, with a
  row pitch that is a multiple of 16 pixels and at most 1024. Normal games qualify (480 wide, stride 512). When
  the display doesn't, the last frame is repeated; before any frame exists it is black.
* **Audio after toggling in OBS.** Turning the audio source off and on can leave it silent: measuring which
  microframe the host polls sometimes fails after a restart. Several fixes were tried, none confirmed.
* **Audio needs a CFW that exports `sctrlHENPatchSyscall`** from SystemControl (PRO, ARK and ME do). Without it
  the audio input exists but is silent. If the host never configures the device within 3 s, the plugin
  re-registers with a smaller descriptor set (no class-specific audio endpoint, then video only).
* **Audio and video are not synchronised.** Expect audio a few tens of ms ahead of the picture; use your capture
  software's audio delay.
* **Fixed format:** 480x272 YUY2 only. Earlier builds sent RGB32; that is gone. No scaling.
* **No button to stop it.** It shuts its USB driver down on `module_stop` and on reboot, which is what Exit Game
  from the HOME menu does.
* **It is invasive.** It patches the ME's syscall table and, for audio, instructions of Sony's USB driver in
  RAM. Both are checked against known words first and refused on a mismatch. If the PSP won't boot, hold **R**
  at boot for recovery mode and disable the plugin.

## Likely to break on anything that isn't a PSP-1000

Everything below was worked out from the PSP-1000's firmware and ME image. These are the places other models are
expected to misbehave, most likely first. A fix is given for each; none has been tried.

1. **Getting code onto the ME.** The plugin reads and writes slot 13 of the ME syscall table with Sony's ME
   command `0x6A`, which on the PSP-1000 image is a one-word copy to any address. That command is not known to
   exist in the slim-and-later image. There the plugin falls back to the DMA controller's ME window, which
   stays closed until something sets the ME's own bus-clock bit (`0xBC100050`). Likely result: no picture.
   *Fix:* decrypt and read the other ME images as was done for the PSP-1000's, find an equivalent command or
   another write primitive, and add it beside `me_open()` in `src/me_csc.c`.
2. **ME image identification.** The core image is recognised by a witness word (`0x279C1D44` for the PSP-1000).
   The slim-and-later values (`0x279C637C`, syscall table `0x003CE870`) were taken from the MIST library and were
   never checked here. The handler of command `0x6A` is also compared instruction by instruction before use, and
   an unknown image is refused. *Fix:* confirm those constants against each model's image.
3. **Firmware imports.** The kernel stubs in `stubs/` and the build target (`PSP_FW_VERSION = 660`) match 6.61 on
   the PSP-1000. On that firmware the ME bus-clock and ME-reset functions already carry different NIDs from the
   SDK's stubs, so NIDs do vary. *Fix:* check every NID in `stubs/` against PSPLibDoc for each model and
   firmware, and add per-model stubs or resolve the functions by name at run time.
4. **Hardware registers.** The codec gate and the ME/VME reset and clock checks use sysreg words (`0xBC10004C`,
   `0xBC100050`, `0xBC100070` bit 2 as video-codec power) read from the PSP-1000's `LOWIO.PRX`. If another model
   lays them out differently, the codec gate silently does nothing. *Fix:* read each model's sysreg driver and
   make the addresses per-model.
5. **ME memory size.** The block from `sceMeMalloc` is checked to lie inside a 2 MB ME RAM (`ME_EDRAM_SIZE`),
   which is what the PSP-1000 reports, and is refused outside it. *Fix:* take the size per model.
6. **Audio USB timing.** The isochronous-audio fix patches three spots in Sony's `sceUSB_Driver` at fixed offsets
   (the frame-target instructions around `+0x66EC`, and `+0x712C`, `+0x713C`), found in the 6.61 module. Another
   build of the module fails the word check and the plugin falls back to a plain timer, which is less accurate
   and drops more audio. *Fix:* find the same three spots in the other module builds
   (`analysis/USB_FIRMWARE_ANALYSIS.md` says what to look for) and add their offsets.

## Download and installation

1. Copy `uvc.prx` to `ms0:/seplugins/`
2. Add it to `ms0:/seplugins/GAME.TXT` (games) and/or `VSH.TXT` (XMB), for example `ms0:/seplugins/uvc.prx 1`
3. Reboot the PSP.

No release build is published yet; build it as below.

## Viewing

* **OBS:** add a *Video Capture Device*, pick the UVC device, set *Resolution/FPS Type* to Custom, 480x272, video
  format **YUY2**, colour space **601**, colour range **Partial**. For sound, add an *Audio Input Capture* on
  the same device, or set the video source's *Audio Output Mode* to capture audio only.
* **Windows:** PotPlayer works too. On Windows 10 you may need to allow *Camera access* in Privacy Settings.
* **Linux:** `mpv av://v4l2:/dev/videoN --profile=low-latency --untimed` or
  `mplayer tv:// -tv driver=v4l2:device=/dev/videoN`

## Building

[pspsdk](https://github.com/pspdev/pspsdk/) is needed (`psp-config` on the path). `./build.sh` builds both
plugins into `dist/`:

* `uvc.prx`: no diagnostics at all. Use this one.
* `uvc_debug.prx`: the same code plus the logger, counters and timers. It writes `uvc_debug.log` next to the
  plugin. Each session starts with the build date and time, then the result of every USB driver call, display
  mode changes (captured or repeated), ME events, and a summary every 5 seconds (frames per format, frames
  held, chunk timings, audio statistics).

`UVC_DEBUG=0|1` is the only build option. The VME kernels are checked in as generated source
(`src/me_vme_kernel*.inc`); you only need the [vme2-next-level](https://github.com/Th6uD1nk/vme2-next-level)
toolkit (`vmegc --compat fat`, which the PSP-1000 needs) to change them. See `tools/`.

For a bug report, use the debug build and let it run at least 10 seconds **past** the failure. A log that ends at
the failure shows nothing.

## Repository layout

| Path | What |
|---|---|
| `src/main.c` | USB device setup, the frame loop, display handling |
| `src/me_csc.c`, `src/me_csc_me.S` | Media Engine conversion: injection, jobs, environment checks, the code the ME runs |
| `src/me_vme_kernel*.inc` | Generated VME kernels (from `tools/*.vmecalls`) |
| `src/audio.c` | Game audio capture and isochronous USB audio |
| `src/swap_asm.S` | Hand-written VFPU pixel loops, from the RGB32 days; the ME does the conversion now |
| `ME_CSC.md` | How the ME path works, what failed, what is open |
| `analysis/` | Notes on Sony's firmware (USB driver, ME restart). Firmware-derived files are not meant to be published; see `.gitignore` |
| `third_party/` | Licences and notices of the work this builds on |

## Credits

Code that is actually in this repository comes from:

* **xerpi (Sergi Granell)**, [psp-uvc-usb-video-class](https://github.com/xerpi/psp-uvc-usb-video-class): the
  original plugin. The USB driver registration, the UVC descriptor tables and the overall structure are his. His
  [vita-udcd-uvc](https://github.com/xerpi/vita-udcd-uvc) is where the PSVita-compatibility macros in
  `include/usb.h` come from.
* **m-c/d** (also credited as mcidclan), MIT:
  * **MIST** (*Media Engine Injected Syscall using Transfer*, `psp-media-engine-mist`): the way our code gets onto
    the ME through slot 13 of its syscall table without replacing Sony's core. Licence in
    `third_party/MIST-LICENSE.md`.
  * the VME register sequences and opcode tables (`psp-media-engine-custom-core`,
    `psp-virtual-mobile-engine-ext` and the VME branch), used in `src/me_csc_me.S` and
    `tools/gen_me_vme_kernel.py`.
* **Th6uD1nk** and **m-c/d** (mcidclan), MIT: the [VME2 Next Level](https://github.com/Th6uD1nk/vme2-next-level)
  toolkit (`vmegc`, the *vmeg* kernel language) and the hardware-proven colour kernels `convert8888`,
  `convert5551` and `convert565` of their VME branch, which `tools/yuy2_*.vmeg.c` take over. The 4444 kernel is
  derived from the 5551 one for this project.
* **TyRaNiD** (James F.), RemoteJoy: the audio path follows the way a RemoteJoy audio variant (*remotejoy-audio*,
  whose author isn't identified here) captures game audio by hooking the sceAudio output syscalls. The code in
  `src/audio.c` is a rewrite, not a copy.
* **The Linux kernel developers:** `include/uvc.h` is copied from `linux/usb/video.h` and `uvcvideo.h`.
* **PSPSDK / pspdev:** headers, build system and stub conventions.

Used as tools and references, not as code in the plugin: **pspdecrypt** (decrypting the ME image),
**pspdecompiler** (its Allegrex decoder is behind `analysis/dis_tool.c`), the **PSPLibDoc** NID database and
**PSP_DOCS**, and the PSP homebrew community's hardware documentation. Full list with licences:
`third_party/NOTICE.md`.

## Troubleshooting

* Nothing in OBS: use the debug build; the log says which step failed and with what code.
* Picture frozen but the game runs: the screen isn't in VRAM (HOME menu) or the video codec is on (a cutscene).
  The log shows `not capturable, repeating the last frame` or `video codec power ON`.
* No sound: check that your CFW exports `sctrlHENPatchSyscall`; the log says so.
* The PSP won't boot: hold **R** at boot for recovery mode and disable the plugin.
