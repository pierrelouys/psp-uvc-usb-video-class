# How Sony restarts the ME (suspend / resume), from me_wrapper.prx and the ME image

Status: background. The plugin once restarted the ME this way to reopen the DMA window, and it worked, but
restarting an ME under a running game froze games that otherwise boot, so it was removed once Sony's command 0x6A
made it unnecessary (see ../ME_CSC.md). Kept because the sequence is hard to find elsewhere and is the correct
way to stop and restart the ME without losing its state.

Sources, all read from the PSP-1000's firmware (6.61): me_wrapper.prx (functions sub_01934, sub_01AF0, sub_01BA0,
sub_01C30, sub_02164 in a pspdecompiler listing), LOWIO.PRX (the sysreg helpers) and the ME image (meimg.img:
ME_ENTRY, RESTART_PATH, ME_SUSPEND, ME_MAIN_LOOP, the dcache routines). Those listings are Sony-derived and are
not in the repository; dump `flash0:/kd/` from your own PSP to reproduce. me_wrapper's sysevent handler is
sub_02164: 0x4005 -> sub_01934 (suspend), 0x10005 -> sub_01AF0 (resume), 0x1000F -> sub_01BA0 (resume, second phase).

## Suspend (sub_01934)

1. SRAM 0xBFC00700 = 0xFFFFFFFF.
2. addr = SysMemForKernel_FDC97D28(), size = SysMemForKernel_D3CA555C() (no arguments; 71C reads 0x00200000 on the
   PSP-1000, so size = 2 MB, the ME's whole RAM).
3. Mailbox: 600 = 0x18F, 608 = addr, 60C = size, 610..624 = 0. ddr flush(5), interrupt the ME (BC100044 = 1).
   No reply is expected and the call is NOT made through FA398D71 (that would wait for one).
4. ME side, command 0x18F = ME_SUSPEND (0x883002E4): 71C = size; 704 = ME's BC100050; 708 = BC200000;
   70C = BC200004; dcache write-back + invalidate ALL (0x8837B3C0); memcpy(addr, 0, size); write-back + invalidate
   again; 700 = 0xFFFFFFFE; halt.
5. SC: wait for 700 == FFFFFFFE; ddr flush(8); ME reset assert (BC10004C |= 4); ME bus clock disable
   (BC100050 &= ~1); 718 = BC100070 & 4; clear the RPC reply event flag.

## Resume (sub_01AF0, sub_01C30, sub_01BA0)

1. (If 718 != 0: syscon power + BC100070 |= 4.) a0 = 0x80000000 | (FDC97D28() & 0x1FFFFFFF).
2. ME reset assert, ME bus clock enable. Copy the 0xD4-byte stub template to SRAM 0xBFC00040 and OR into it:
   [0x60] |= BC100040 & 3; [0x64] |= a0 >> 16; [0x68] |= a0 & 0xFFFF. Cache write-back + invalidate all. ddr flush(4).
   700 = FFFFFFFD. VME reset release, ME reset release. 700 = 0. AVC reset release.
3. The ME runs the stub, which jumps to me_wrapper's own ME loader (the relocated ra at 0xBFC00100) and from there
   to ME_ENTRY with a0 >= 0x88400000: RESTART_PATH (0x8830014C): memcpy(0, a0, [71C]); 700 = FFFFFFFC; memset(a0, 0,
   [71C]); dcache write-back; BC100050 = [704]; BC200000 = [708]; COMMON_INIT; main loop.
4. sub_01BA0 (second resume event): wait for 700 == FFFFFFFC; if 718 == 0: BC100070 &= ~4 and AVC reset assert;
   700 = 0.

## The stub template (first 0xD4 bytes of me_wrapper's text segment, file offset 0xA0, before relocation)

A short MIPS stub, copied to SRAM 0xBFC00040 on resume and patched with the three words listed above. Among
other things it writes BC100050 = 7, loads ra with me_wrapper's own ME loader (the lui/addiu pair at
0xBFC00100/04, patched at load time), sets sp to 0x88400000 and returns into that loader. The listing itself is not
reproduced here.

It writes BC100050 = 7 itself (0xBFC00074/78), which is why the ME-local clock enable reads 07 after any ME
(re)start until something sets more bits. The words at 0xBFC00100/104 (lui/addiu ra) are relocated at load time.

## Why a bare reset loses state

ME_MAIN_LOOP writes back only the main-RAM range [0x08400000, +0x03C00000) after a command (0x883004B0, unless bit 1
of the result is set). The ME's private RAM stays in its dcache as dirty lines. A reset discards them. Sony's suspend
writes everything back (twice) before it copies and halts.
