/* The kernel of the ME's RGBA4444 -> YUY2 conversion, for vmegc. New (the VME branch has none for 4444): the shape of
 * the branch's convert5551 kernel, with 4-bit channels (R bits 0..3, G 4..7, B 8..11; 16-bit DMA in). A 4-bit value
 * v stands for v * 17 on the 0..255 scale, so each coefficient is the 8-bit one times 17 (Y 66/129/25, U -38/-74/112,
 * V 112/-94/-18 -> 1122/2193/425, 646/1258/1904, 1904/1598/306); offsets and output as in tools/yuy2_5551.vmeg.c.
 * tools/yuy2_4444.vmecalls is what `vmegc --compat fat` makes of it; tools/gen_me_vme_kernel.py turns that into
 * src/me_vme_kernel4444.inc. */
volatile Buffer outWords[1024];

.kernel convert4444 pipeline {
  .flow {
    .count = 1023;
    Slot sr = top0 & 15;
    Slot sg = (top0 & 240) >> 4;
    Slot sb = (top0 & 3840) >> 8;
    Slot yr = sr * 1122;
    Slot yg = sg * 2193;
    Slot yb = sb * 425;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 1904;
    Slot ur = sr * 646;
    Slot ug = sg * 1258;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 1904;
    Slot vg = sg * 1598;
    Slot vb = sb * 306;
    Slot v1 = vr - vg;
    Slot v2 = v1 - vb;
    Slot sv = (v2 + 32896) >> 8;
    Slot d = su ^ sv;
    Slot dm = d & top1;
    Slot sc = su ^ dm;
    Slot hi = sc * 256;
    .slot = hi + sy;
  }

}

void meLibOnProcess(void) {
  @kernel convert4444 config | exec {
  }
}
