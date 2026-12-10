#!/usr/bin/env python3
"""tools/yuy2_8888.vmecalls (vmegc output of the convert8888 (RGBA8888 -> YUY2) kernel) -> src/me_vme_kernel.inc

Straight MIPS for the ME: every register write of the kernel is `sw` to the VME's staged datapath registers
(base $t8 = 0x440F8000), the flow word / trigger go to the DMAC control (0x7008($t8)), a finish is a bounded poll
of 0x7000($t8) & 0x800 (VME_WAIT, defined in me_csc_me.S). Uses $t0, $t1, $t2. Run: tools/gen_me_vme_kernel.py
"""
import os, re, sys

here = os.path.dirname(os.path.abspath(__file__))
# tools/gen_me_vme_kernel.py [name.vmecalls out.inc wait_code_base]; without arguments: both kernels
if len(sys.argv) == 1:
    for a in (("yuy2_8888.vmecalls", "me_vme_kernel.inc", "0x100"),
              ("yuy2_5551.vmecalls", "me_vme_kernel5551.inc", "0x180"),
              ("yuy2_565.vmecalls", "me_vme_kernel565.inc", "0x1C0"),
              ("yuy2_4444.vmecalls", "me_vme_kernel4444.inc", "0x200")):
        os.system("%s %s %s %s %s" % (sys.executable, os.path.abspath(__file__), *a))
    sys.exit(0)
src = os.path.join(here, sys.argv[1])
dst = os.path.join(here, "..", "src", sys.argv[2])
WBASE = int(sys.argv[3], 0)

# opcodes (vme-fu-opcodes.h / vme-opcodes.h)
OPS = {"OP_ADD": 0x010, "OP_SUB": 0x018, "OP_ADD_CST": 0x024, "OP_AND": 0x0C0, "OP_AND_CST": 0x0C4,
       "OP_XOR": 0xE0, "OP_BAK": 0x004,
       "OP_ADD_OFA": 0x030, "OP_SHL_CST": 0x0A4, "OP_SHR_CST_M24": 0x0BC}
CONST = {"VME_DEF_MODE": 0x84000000, "VME_DEF_STEP": 0x00010000,
         "VME_FU_OPCODE_MUL_CONST_RSHIFT_0": 0x00204000}
FRONT = {"NONE": 0, "TOP_0": 0, "TOP_1": 0x10000000, "TOP_2": 0x20000000, "TOP_3": 0x30000000,
         "BASE_0": 0x40000000, "BASE_1": 0x50000000, "BASE_2": 0x60000000, "BASE_3": 0x70000000}
BACK = {"TOP_0": 0, "TOP_1": 0x00800000, "TOP_2": 0x01000000, "TOP_3": 0x01800000, "BASE_0": 0x02000000,
        "BASE_1": 0x02800000, "BASE_2": 0x03000000, "BASE_3": 0x03800000}
for i in range(8):
    FRONT["STAGING_%d" % i] = 0x80000000 + (i << 27)
    BACK["STAGING_%d" % i] = 0x04000000 + (i << 22)
ICN = {"SWEN": 27, "AGU_TOP": 28, "AGU_BASE": 29, "AGU_WRITE": 30}
AGU = {("top", "MODE"): 33, ("top", "COUNT"): 34, ("base", "MODE"): 39, ("base", "COUNT"): 40,
       ("write", "MODE"): 45, ("write", "COUNT"): 46}


def split(s):
    out, d, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def call(s):
    m = re.fullmatch(r"(\w+)\((.*)\)", s.strip())
    return (m.group(1), split(m.group(2))) if m else (s.strip(), None)


def val(a):
    n, args = call(a)
    if args is None:
        if n in CONST:
            return CONST[n]
        return int(n, 0)
    if n == "vme_cyc":
        return val(args[0]) << 16
    if n == "fu_code":
        return (OPS[args[0]] if args[0] in OPS else val(args[0])) << 12
    if n == "fu_on":
        return val(args[0]) << 28
    if n == "vme_mux":
        return FRONT[args[0]] | (BACK[args[1]] if len(args) > 1 else 0)
    raise ValueError(a)


def reg(pe, a):
    n, args = call(a)
    if n == "vme_fu":
        return pe + (0 if args[0] == "PRIMARY" else 4)
    if n == "fu_reg":
        return (8 if args[0] == "PRIMARY" else 16) + 2 * pe + (0 if args[1] == "A" else 1)
    if n in ("agu_top", "agu_base", "agu_write"):
        return AGU[(n[4:], args[0])] + 18 * pe
    raise ValueError(a)


out = []
cache = {}  # register -> value it holds
nwait = [0]
regs = ["$t0", "$t1"]
lru = [0]


def load(v):
    for r, c in cache.items():
        if c == v:
            return r
    r = regs[lru[0]]
    lru[0] ^= 1
    if v == 0:
        out.append("\tmove\t%s, $zero" % r)
    elif v < 0x10000:
        out.append("\tori\t%s, $zero, 0x%X" % (r, v))
    elif v & 0xFFFF == 0:
        out.append("\tlui\t%s, 0x%X" % (r, v >> 16))
    else:
        out.append("\tlui\t%s, 0x%X" % (r, v >> 16))
        out.append("\tori\t%s, %s, 0x%X" % (r, r, v & 0xFFFF))
    cache[r] = v
    return r


def flow():
    r = load(3)
    out.append("\tsw\t%s, 0x7008($t8)" % r)
    out.append("\tsync")


def trigger():
    out.append("\tsync")
    r = load(0x18)
    out.append("\tsw\t%s, 0x7008($t8)" % r)


npass = 0
for line in open(src):
    line = line.strip().rstrip(";")
    if not line:
        continue
    n, args = call(line)
    if n in ("vmeLibStart", "_vmeLibStart"):
        flow()
    elif n == "vmeLibProcessAsync":
        trigger()
        npass += 1
    elif n == "vmeLibFinishAsync":
        nwait[0] += 1
        out.append("\tVME_WAIT 0x800, 0x%X" % (WBASE + nwait[0]))
        cache.clear()
    elif n.startswith("vme_pe"):
        pe = int(n[6])
        idx = reg(pe, args[0])
        v = 0
        for a in args[1:]:
            v |= val(a)
        out.append("\tsw\t%s, 0x%X($t8)" % (load(v) if v else "$zero", idx * 4))
    elif n == "vme_icn":
        v = 0
        for a in args[1:]:
            v |= val(a)
        out.append("\tsw\t%s, 0x%X($t8)" % (load(v) if v else "$zero", ICN[args[0]] * 4))
    else:
        sys.exit("unknown call: " + line)

with open(dst, "w") as f:
    f.write("/* GENERATED by tools/gen_me_vme_kernel.py from tools/%s; do not edit. %d passes. */\n"
            % (sys.argv[1], npass))
    f.write("\n".join(out) + "\n")
print("%d passes, %d waits, %d lines -> %s" % (npass, nwait[0], len(out), dst))
