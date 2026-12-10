/* The kernel of the ME's RGBA8888 -> YUY2 conversion, for vmegc (vme2/vmegc.py of the VME branch; Th6uD1nk /
 * mcidclan, MIT). This is the VME branch's hardware-proven convert8888 kernel (src/vme.vmeg.c there), unchanged:
 * BT.601 limited range, pixel i -> one 16-bit result (Y in the low byte, U for even i / V for odd i in the high
 * byte; the parity mask 0 / 0xFFFF per element is in top1). tools/yuy2_8888.vmecalls is what
 * `vmegc --compat fat` makes of it; tools/gen_me_vme_kernel.py turns that into src/me_vme_kernel.inc. */
volatile Buffer outWords[1024];

.kernel convert8888 pipeline {
  .flow {
    .count = 1023;
    Slot sr = top0 & 255;
    Slot sg = (top0 & 65280) >> 8;
    Slot sb0 = (top0 & 16711680) >> 16;
    Slot sb = sb0 & 255;
    Slot yr = sr * 66;
    Slot yg = sg * 129;
    Slot yb = sb * 25;
    Slot ys = yr + yg;
    Slot yt = ys + yb;
    Slot sy = (yt + 4224) >> 8;
    Slot ub = sb * 112;
    Slot ur = sr * 38;
    Slot ug = sg * 74;
    Slot u1 = ub - ur;
    Slot u2 = u1 - ug;
    Slot su = (u2 + 32896) >> 8;
    Slot vr = sr * 112;
    Slot vg = sg * 94;
    Slot vb = sb * 18;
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
  @kernel convert8888 config | exec {
  }
}
