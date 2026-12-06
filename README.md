# PSP USB Video Class (UVC) plugin

## What's this?

This is a plugin that lets you stream your PSP screen to your computer via USB.

It follows the USB Video Class (UVC) standard, therefore it should work on any OS.

## Supported formats and resolutions

* 480x272 YUY2 @ 30 FPS and 60 FPS (WIP)

## Audio

The device also carries the game audio as a standard USB Audio Class 1.0
capture device (44.1 kHz, 16-bit, stereo), so it shows up next to the video as
an audio input ("line in") in OBS, mpv, ffmpeg, etc. No driver is needed.

* Only audio played by **games** (GAME.TXT) is captured; the XMB's own sounds
  are not.
* Capture starts when an application opens the audio input and stops when it
  closes it, so it costs nothing while you are only watching video.
* It needs a CFW that exports `sctrlHENPatchSyscall` from SystemControl (PRO,
  ARK and ME do). Without it the audio input is present but silent; the log
  says so.
* If the host never configures the device (cable in, no `usb_attach` within
  3 s) the plugin re-registers with a smaller descriptor set: first without the
  class-specific audio endpoint descriptor, then video only. The log says
  which one was tried. Video therefore keeps working even if the host rejects
  the audio interface; the cost is that a charger-only connection may also
  trigger it, and audio is then off until the next reboot.
* `make UVC_AUDIO=0` builds the video-only device (no audio interface at all).
  Use it if the host stops enumerating the device with the audio interface
  present.
* `make UVC_AUDIO_HOOKS=0` keeps the audio device but skips the `sceAudio`
  hooks (the input is silent). Use it to tell a USB problem from a hook problem.
* Measured on a PSP-1000: the isochronous endpoint keeps completing only if one
  request is queued at a time, after the previous one has completed (queueing
  several ahead stalls after the first). The packet rate that results is not 1
  per millisecond, so every packet is sized by the real time elapsed since the
  previous one; that keeps the stream at exactly 44.1 kHz. Two other ways of
  feeding the endpoint are tried automatically if that one ever stalls.
* Every time the host opens the audio input, a 0.5 s 440 Hz beep is sent first.
  It proves the host is receiving samples; `make UVC_AUDIO_BEEP=0` removes it.
  The `levels` line in the log shows the loudest sample of the game audio going
  in and of what is sent to USB.
* The `Audio` lines in `uvc.log` show packets sent, errors, and what the
  capture saw (`hooks` is a bitmask of the 12 hooked sceAudio calls).
* The audio streaming endpoint is a standard 9-byte UAC 1.0 isochronous
  endpoint descriptor (bRefresh and bSynchAddress included), laid out the way the
  PSP bus driver expects (7 bytes inline, the rest in the extension).
* How the PSP sends an isochronous packet (read from the firmware's sceUSB_Driver): the
  controller sends a descriptor's data only if the frame number written into it equals the
  frame counter (in microframes) when the host's IN token arrives; otherwise the host gets
  an empty packet. The bus driver writes `(FN+1) | ((1<<(bInterval-1))-1)`, which is never
  the microframe the host polls in. The host polls once per 8 microframes, in microframe
  `phi` of each frame.
* So the plugin patches three instructions of sceUSB_Driver at run time (after checking
  the original ones) so the target is `((FN + 8 - phi) & ~7) | phi`: always the next
  poll slot, whenever in the previous millisecond the request is armed. At the start of
  every stream `phi` is measured from the controller itself (the IN-token bit of the
  endpoint status register against the frame counter). One request per millisecond then
  carries one new millisecond of audio. If the measurement gives no clear answer, the older
  scheme is used (a request per microframe, the same audio repeated).
* `make UVC_AUDIO_PHI=n` forces `phi` instead of measuring it. `make UVC_AUDIO_PHASESWEEP=1`
  steps `phi` through 0..7, 100 ms each, sending tagged test packets instead of audio
  (left sample = phi + 1, right sample = 0x4000 | sequence); in a capture, the packets
  that arrive show which `phi` the host polls in. `make UVC_AUDIO_LOCK=0` restores the
  older scheme.
* Audio and video are separate USB functions: they are not
  synchronised by the plugin. Expect the audio to be a few tens of ms ahead of
  the picture; most capture software has an audio delay setting.

## Colour conversion on the VME (experimental)

RGB565, RGB5551 and RGBA8888 frames are converted to YUY2 by the Media Engine's Virtual Mobile Engine
instead of the main CPU. `src/vme.vmeg.c` holds the VME kernel, the ME loop and the frame transfer;
`vme2/` is the vmegc compiler and the ME/VME support sources of Th6uD1nk's vme2-next-level and
mcidclan's me-core-mapper (MIT), with the user-mode PRX bridge replaced by a kernel-mode init.

* **No CPU copy.** The DMACPlus Sc2Me channel (0xBC800180) copies the displayed frame straight into the
  ME's eDRAM with one linked transfer per row (480 visible pixels, rows packed), as in mcidclan's
  `me-dmacplus-sc2me` sample. The CPU only writes the list; the hardware walks it.
* **VME fed from eDRAM.** The ME's DMAC reads the frame from eDRAM (about 9 ns/word against 15 from RAM
  in the `vme-primary-dmac` bench) and the ME core never reads RAM.
* **Three stages in parallel.** Two frames live in eDRAM (16-bit: 0x110000 / 0x190000, 8888: 0x010000 /
  0x090000): the DMACPlus fills one while the VME converts the other, and USB sends the frame before.
* **Maximum-size runs, one DMA in and one out each.** The frame is packed in eDRAM and the output is one
  contiguous stream in the USB slots, so the ME no longer works in 2-row tiles: it converts runs of 1024
  pixels, the most a vmegc pipeline kernel takes (flow count 1023). A frame is 127 runs plus one of 512
  instead of 136 tiles of 960, each with a single input DMA and a single output DMA; the parity mask is
  uploaded once per frame. Progress is still published per 2 rows for the 16-row USB chunks.
* The ME writes straight into the USB chunk slots; the CPU only posts the eDRAM address, sleeps until the
  ME is done, and submits the chunks.
* Chroma is taken per pixel (U on even pixels, V on odd ones), not averaged.
* RGBA4444 frames use the CPU converter, as does any ME or DMACPlus failure or timeout (60 ms); the log
  says so.
* Games that use the ME themselves (audio codecs), and suspend/resume (the ME is reset), will
  take the plugin to the CPU converter.
* Needs python3 at build time. `make UVC_VME=0` builds without it. Not run on hardware.

## Download and installation

**Download**:

* [uvc.prx](https://github.com/xerpi/psp-uvc-usb-video-class/releases)

**Installation**:

1. Copy `uvc.prx` to `ms0:/seplugins/`
2. Add `uvc.prx` to `ms0:/seplugins/VSH.TXT` and/or `ms0:/seplugins/GAME.TXT`
3. Reboot your PSP

**Logging**

The plugin never writes to the screen. It logs to a file next to the PRX
(`uvc.prx` -> `uvc.log`, e.g. `ms0:/seplugins/uvc.log`). Every session starts
with a line giving the build date, time and timezone of the PRX, followed by
the result of every USB driver call, USB state changes, framebuffer changes
and a streaming summary every 5 seconds. The file is appended to, so a XMB
session and a game session appear one after the other. Any USB or frame error
is logged with its error code; nothing is retried or worked around silently.

**Stopping**

There is no button combination. The plugin shuts its USB driver down when the
system unloads it (`module_stop`) and when the system reboots, which is what
happens when a game exits via HOME -> Exit Game (`module_reboot_before`).
Both log `... entered` and `... done` lines.

**Viewing**

On Windows I recommend PotPlayer for viewing, and on Linux I recommend *mpv* or *mplayer*.
* `mpv av://v4l2:/dev/videoN --profile=low-latency --untimed`
* `mplayer tv:// -tv driver=v4l2:device=/dev/videoN`

You can use OBS to capture/live-stream the incoming video from the PSP.

**Compilation**

* If you want to compile the source code, [pspsdk](https://github.com/pspdev/pspsdk/) is needed.

## Troubleshooting

* If you use Windows 10 you might have to change the Camera access permissions on the Privacy Settings.
* Check `uvc.log` first: it says which step failed and with which error code.
* Remember that if anything goes wrong (like the PSP not booting) you can always press R at boot to enter recovery mode.

## Building

`./build.sh` builds both plugins into `dist/`:

* `uvc.prx`: no diagnostics at all. No logger, no counters, no timers, no beep. Use this one.
* `uvc_debug.prx`: the same code plus the logger (`uvc_debug.log` next to the plugin),
  statistics, traces and the start-of-stream beep.

Either one alone: `make UVC_DEBUG=0` or `make UVC_DEBUG=1`.

Settings that trade video and audio against the game (Makefile):

* `UVC_MAX_FPS` (30): cap on captured frames per second.
* `UVC_VIDEO_PRIORITY` (0x40): priority of the conversion/send thread; a bigger number is
  lower, so the game wins.
* `UVC_AUDIO_PRIORITY` (0x1C): priority of the audio thread. By default
  (`UVC_AUDIO_CB=1`) the isochronous request is re-queued from its own completion
  callback, so this thread only starts, stops and watches the stream and its priority
  hardly matters. `UVC_AUDIO_CB=0` brings back the older loop where this thread wakes for
  every USB microframe.


## Video guard (UVC_VIDEO_GUARD)

With `UVC_AUDIO_TIMED`, video USB submits are held back (a few hundred microseconds at most)
when they would land at the audio arming instant, so a busy video stream cannot make the
timer late. `make UVC_VIDEO_GUARD=0` turns it off. Not tested on hardware.

## Audio timing (UVC_AUDIO_TIMED)

The PSP's USB controller looks at an armed isochronous request once, in the next
microframe, and completes it whether or not it was sent. It is sent only if the
frame number written into it matches the microframe of the host's IN token. The
plugin therefore arms one request per millisecond, from a timer, in the microframe
that meets the host's poll (measured at each stream start; `UVC_AUDIO_ARM_AUTO=0` uses `UVC_AUDIO_ARM_PHASE`, default 0), instead of arming one per
microframe. `make UVC_AUDIO_TIMED=0 UVC_AUDIO_LOCK=1` selects the earlier design.
