# PSP USB Video Class (UVC) plugin

## What's this?

A plugin that streams your PSP screen and game audio to a computer over USB. It follows the USB Video Class
(UVC) and USB Audio Class 1.0 standards, so it works on any OS without a driver (OBS, mpv, ffmpeg, PotPlayer...).

## Video

* 480x272 uncompressed RGB32, up to 60 FPS, upside down in the stream (RGB32 hosts show it flipped otherwise).
* The frame is read by the CPU straight from VRAM and written into the USB buffer, one pass, no DMA and no
  intermediate buffer. All four display formats take this path: **8888** (hand-written assembly,
  `src/swap_asm.S`: the CPU reads VRAM, the swapped pixels go to the uncached USB buffer as VFPU quads with
  `sv.q ..., wb`, so they bypass the CPU's load/store unit and the D-cache), **5551** (the same, widened to
  8888 in the VFPU, 4 pixels per op), and **565**, **4444**
  (C kernels in `src/main.c`, cached stores, one 64-byte output line at a time). 16-bit channels are widened by
  bit replication, so full white is 0xFF.
* The display address is checked after every chunk (8 rows, one USB request). When a game flips its buffers
  mid-read, the frame is started over from the new front buffer (or the chunk is read again), so a frame never
  mixes a buffer that is being redrawn into the picture. A change of format or stride mid-frame is followed the
  same way; queued requests are never cancelled for it.
* The scanout has to be in VRAM, on a cache line, with a row pitch that is a multiple of 16 pixels (every
  normal game: 480 wide, stride 512). When it is not (the HOME menu is drawn from main RAM; a game that draws
  into main RAM; an unknown format), the last captured frame is sent again about ten times a second. **The
  stream never stops**; the picture stays frozen until the display can be read again.
* The CPU and bus clocks are held at 333/166 MHz (a game may lower them).

## Audio

The device also carries the game audio as a USB Audio Class 1.0 capture device (44.1 kHz, 16-bit, stereo),
an audio input next to the video.

* Only audio played by **games** (GAME.TXT) is captured; the XMB's own sounds are not.
* Capture starts when an application opens the audio input and stops when it closes it.
* It needs a CFW that exports `sctrlHENPatchSyscall` from SystemControl (PRO, ARK and ME do). Without it the
  audio input is present but silent; the log says so.
* If the host never configures the device (cable in, no `usb_attach` within 3 s) the plugin re-registers with a
  smaller descriptor set: first without the class-specific audio endpoint descriptor, then video only.
* Packets are sized by the real time elapsed since the previous one, which keeps the stream at exactly
  44.1 kHz.
* How the PSP sends an isochronous packet (read from the firmware's sceUSB_Driver): the controller sends a
  descriptor's data only if the frame number written into it equals the frame counter (in microframes) when
  the host's IN token arrives; otherwise the host gets an empty packet. The stock bus driver never targets the
  microframe the host polls. The plugin patches the frame-target instructions of sceUSB_Driver (after checking the original
  ones) and installs a SOF-interrupt gate that arms each request only in the microframe before the host's
  poll. The poll microframe is measured from the controller at the start of every stream; one request per
  millisecond then carries one new millisecond of audio. A watchdog restarts the chain if completions stop.
  Firmware notes are in `analysis/`.
* Audio and video are separate USB functions and are not synchronised by the plugin. Expect the audio to be a
  few tens of ms ahead of the picture; most capture software has an audio delay setting.

## Download and installation

1. Copy `uvc.prx` to `ms0:/seplugins/`
2. Add `uvc.prx` to `ms0:/seplugins/VSH.TXT` and/or `ms0:/seplugins/GAME.TXT`
3. Reboot your PSP

**Stopping.** There is no button combination. The plugin shuts its USB driver down when the system unloads it
(`module_stop`) and when the system reboots, which is what happens when a game exits via HOME -> Exit Game
(`module_reboot_before`).

**Viewing.** On Windows PotPlayer or OBS; on Linux *mpv* or *mplayer*:

* `mpv av://v4l2:/dev/videoN --profile=low-latency --untimed`
* `mplayer tv:// -tv driver=v4l2:device=/dev/videoN`

## Building

[pspsdk](https://github.com/pspdev/pspsdk/) is needed. `./build.sh` builds both plugins into `dist/`:

* `uvc.prx`: no diagnostics at all. Use this one.
* `uvc_debug.prx`: the same code plus the logger, counters and timers. It logs to a file next to the plugin
  (`uvc_debug.prx` -> `uvc_debug.log`). Every session starts with the build date, time and timezone, followed by
  the result of every USB driver call, USB state changes, display mode changes (with whether the frame is
  captured or repeated) and a summary every 5 seconds: frames captured per format, frames held, flips followed,
  pixel loop time per frame, audio statistics.

`UVC_DEBUG` (`make UVC_DEBUG=0` or `make UVC_DEBUG=1`) is the only build option.

## Troubleshooting

* Windows 10: you might have to change the Camera access permission in the Privacy Settings.
* Check the debug build's log first: it says which step failed and with which error code.
* If anything goes wrong (like the PSP not booting) you can always press R at boot to enter recovery mode.
