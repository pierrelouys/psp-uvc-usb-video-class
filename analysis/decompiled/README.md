# Decompiled PSP-1000 firmware modules (pspdecompiler output, NIDs named from the PSPLibDoc database)

- LOWIO.c/.h      sysreg driver (reset/clock/power registers, 0xBC10004C/50/70)
- me_wrapper.c/.h sceMeCore_driver, sceMePower_driver; ME RPC (SceMediaEngineRpc mutex created near line 1705,
                  sceMeCore_driver_FA398D71 = locked ME call)
- power_01g.c/.h  power driver

Rough, goto-heavy output. Kept here so it is always in the project.
