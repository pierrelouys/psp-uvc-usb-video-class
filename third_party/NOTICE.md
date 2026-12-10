# Third-party work and licences

Code or generated output from these is in the repository. Each is used under the licence shown; the notices are
kept as the licences require.

## MIT-licensed, by m-c/d, Th6uD1nk and mcidclan

| Work | Copyright | Used for |
|---|---|---|
| psp-media-engine-mist (MIST) | (c) 2026 m-c/d | Injecting our code into slot 13 of the ME syscall table. The full licence is in `MIST-LICENSE.md`. |
| psp-media-engine-custom-core | (c) 2025 m-c/d | ME core addresses, VME register layout and opcode tables (`src/me_csc_me.S`, `tools/gen_me_vme_kernel.py`) |
| psp-virtual-mobile-engine-ext | (c) 2026 m-c/d, mcidclan | VME usage patterns |
| vme2-next-level (`vmegc`, vmeg) | (c) 2025 m-c/d, Th6uD1nk | Compiler for the kernels in `tools/*.vmeg.c` |
| the VME branch (`convert8888`, `convert5551`, `convert565`) | Th6uD1nk / mcidclan | `tools/yuy2_8888.vmeg.c`, `yuy2_5551.vmeg.c`, `yuy2_565.vmeg.c`. `yuy2_4444.vmeg.c` is derived from the 5551 kernel here |

The licence text is the same MIT licence for all of them, as in `MIST-LICENSE.md`: permission to use, copy, modify,
merge, publish, distribute, sublicense and sell, provided the copyright notice and the permission notice are
included in all copies or substantial portions; the software is provided "as is", without warranty of any kind.

## Other

| Work | Author | Licence | Used for |
|---|---|---|---|
| psp-uvc-usb-video-class | xerpi (Sergi Granell) | no licence file confirmed; check upstream before redistributing | The base plugin: USB driver registration, UVC descriptors, structure |
| vita-udcd-uvc | xerpi | see upstream | PSVita compatibility macros in `include/usb.h` |
| Linux `linux/usb/video.h`, `uvcvideo.h` | Linux kernel developers | GPL-2.0: `video.h` is a UAPI header (GPL-2.0 WITH Linux-syscall-note); `uvcvideo.h` is a kernel-internal header (plain GPL-2.0). Check what this means for your licence | `include/uvc.h` is copied from these |
| RemoteJoy | TyRaNiD (James F.) | BSD | The audio-capture approach only. No RemoteJoy code is copied |
| PSPSDK / pspdev | PSP homebrew developers | see upstream (mostly BSD-style) | Headers, build system, stub conventions |

## Tools and references (no code in the plugin)

pspdecrypt, pspdecompiler (its Allegrex decoder is behind `analysis/dis_tool.c`; get `allegrex.h` from it), the
PSPLibDoc NID database, PSP_DOCS, kubridge and libpspmath (examined, not used).

## Not here on purpose

Sony's firmware, its ME image, and any decompiled or disassembled copy of either are not part of this repository.
Dump `flash0:/kd/` from your own PSP if you want to reproduce the analysis in `analysis/`.
