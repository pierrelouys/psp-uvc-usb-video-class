#!/usr/bin/env python3
"""Runs src/me_vme_kernel.inc on the VME model of vme2-next-level (vmee, pure Python) and checks the converted
YUY2 pixels, reading the result where src/me_csc_me.S reads it (KERNEL_OUT_WOFF). Nothing is compiled.
Run: tools/check_me_vme_kernel.py <path to the vme2-next-level folder>
A model, not the hardware: it says nothing about the DMA addresses or the waits."""
import os, random, re, sys

if len(sys.argv) != 2:
    sys.exit(__doc__)
sys.path.insert(0, sys.argv[1])
from vmee.machine import Emulator

DATAPATH, DMAC = 0x440F8000, 0x440FF000
src_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src")
out_woff = int(re.search(r"#define KERNEL_OUT_WOFF\s+(0x[0-9A-Fa-f]+)",
                         open(os.path.join(src_dir, "me_csc_me.S")).read()).group(1), 16)


def kernel(e):
    r = {}
    for line in open(os.path.join(src_dir, "me_vme_kernel.inc")):
        p = line.replace(",", " ").split()
        if not p or p[0] in ("/*", "sync", "VME_WAIT"):
            continue
        if p[0] == "ori":
            r[p[1]] = r.get(p[2], 0) | int(p[3], 16)
        elif p[0] == "lui":
            r[p[1]] = int(p[2], 16) << 16
        elif p[0] == "move":
            r[p[1]] = 0
        elif p[0] == "sw":
            off, reg = re.match(r"(0x[0-9A-Fa-f]+)\((\$\w+)\)", p[2]).groups()
            off = int(off, 16)
            e.write(DMAC + off - 0x7000 if off >= 0x7000 else DATAPATH + off, r.get(p[1], 0))
        else:
            sys.exit("unknown instruction: " + line)


def run(n):
    e = Emulator()
    pixels = [random.getrandbits(32) for _ in range(n)]
    src, dst = 0x00100000, 0x08900000
    for i, w in enumerate(pixels):
        e.memory[src + 4 * i] = w

    def dma(address, offset, control):
        for reg, v in ((0x10, 0x40000000 | address), (0x14, n - 1), (0x18, offset), (0x08, control)):
            e.write(DMAC + reg, v)

    mask = 0x00200000
    for i in range(1024):
        e.memory[mask + 2 * i] = 0xFFFF if i & 1 else 0
    for reg, v in ((0x10, 0x40000000 | mask), (0x14, 1023), (0x18, 0x8800), (0x08, 0x52)):
        e.write(DMAC + reg, v)
    dma(src, 0x8000, 0x40)
    kernel(e)
    dma(dst, out_woff, 0x5A)

    def yuy2(i, w):  # the VME branch's convert8888, BT.601 limited range
        r, g, b = w & 0xFF, (w >> 8) & 0xFF, (w >> 16) & 0xFF
        y = (66 * r + 129 * g + 25 * b + 4224) >> 8
        c = (112 * b - 38 * r - 74 * g + 32896) >> 8 if not i & 1 else (112 * r - 94 * g - 18 * b + 32896) >> 8
        return ((c & 0xFF) << 8) | (y & 0xFF)
    bad = sum((e.memory[dst + 2 * i] & 0xFFFF) != yuy2(i, w) for i, w in enumerate(pixels))
    print("%4d pixels: %d wrong" % (n, bad))
    return bad


random.seed(1)
sys.exit(1 if sum(run(n) for n in (1, 7, 768, 1024)) else 0)
