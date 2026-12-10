/* The kernel of the ME's RGBA5551 -> YUY2 conversion, for vmegc (vme2/vmegc.py of the VME branch; Th6uD1nk /
 * mcidclan, MIT). This is the VME branch's hardware-proven convert5551 kernel (src/vme.vmeg.c there), unchanged:
 * the 5551 pixel (R bits 0..4, G 5..9, B 10..14) comes in by a 16-bit DMA, G is taken as 6 bits (>> 4) so the
 * 565 coefficients apply; output and parity mask as in tools/yuy2_8888.vmeg.c. tools/yuy2_5551.vmecalls is what
 * `vmegc --compat fat` makes of it; tools/gen_me_vme_kernel.py turns that into src/me_vme_kernel5551.inc. */
volatile Buffer outWords[1024];

.kernel convert5551 pipeline {
  .flow {
    .count = 1023;
    Slot sr = top0 & 31;
    Slot sg = (top0 & 992) >> 4;
    Slot sb = (top0 & 31744) >> 10;
    Slot yr = sr * 543;
    Slot yg = sg * 522;
    Slot yb = sb * 206;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 921;
    Slot ur = sr * 313;
    Slot ug = sg * 300;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 921;
    Slot vg = sg * 380;
    Slot vb = sb * 148;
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
  @kernel convert5551 config | exec {
  }
}
