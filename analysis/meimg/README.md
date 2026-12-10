# PSP-1000 ME image (meimg.img) analysis

Files
- meimg_full_disasm.txt: whole image, 0x88300000.., labels at the key routines
- meimg_decompressed_0x88300000.bin: 513828 bytes (0x7D724), the ME program
- meimg_decrypted_kl4e.bin: after decrypt, before KL4E
- tools/: kl.cpp (KL4E helper), scan.py (register-access scan), pspdecrypt_stripped_header.patch

How it was unpacked
resource/meimg.img in enc.zip has its first 0x80 bytes zeroed (no ~PSP header). Tag at 0xD0 = 0x862648D1 (type 1, MEIMG260 key).
The SHA1 and KIRK CMAC checks both cover those zeroed bytes, so they fail; the patch skips them (env NOSHA=1 NOCMAC=1).
Then: put "~PSP" at offset 0, run pspdecrypt, run kl on the output (KL4E, skip 4 bytes).

Findings (ME boot stub 0x88300000)
- s1 (a0) in [0x88000000,0x88400000): normal boot: clear 2MB at 0, KL4E-decompress s1+4 to ME 0x101000, clear bss 0x8837D724..0x883FFC00 (size 0x828DC), set bus clock 0x1F.
- s1 >= 0x88400000: RESTART path (what MIST triggers with lui a0,0x8840):
  memcpy(0, s1, [BFC0071C]); memset(s1, 0, [BFC0071C]);  BC100050 = [BFC00704];  BC200000 = [BFC00708]; then common init.
  So 71C is a BYTE COUNT of ME RAM restored from the save buffer, not a clock mask or an address. 704 is the clock value (MIST's 0x1F).
  Common init also reads 70C and 714 (set by the ME suspend routine), then enters the main loop at 0x88300374 with sp=0x80200000.
- ME_SUSPEND at 0x883002E4 writes 71C=size, 704=BC100050, 708=BC200000, 70C=BC200004 and copies ME [0,size) to a0. Sony's 0x00200000 in 71C is a full 2MB save size.
- memcpy/memset return immediately when n==0 (0x88312bf0 / 0x88312c5c).
- The main loop reads the syscall table from RAM, so with n==0 the table (slot 13 too) stays intact.
- 0x828E0 / 0x824DC in MIST's comment are not 71C values; 0x828DC is the bss size, 0x7D724 the image size.
- UNVERIFIED: what sits at 0x88400000 on the main side; whether restoring [0,0x71E6C) matters on slim. 71C = 0 restores nothing.
