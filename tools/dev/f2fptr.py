#!/usr/bin/env python3
"""f2fptr.py [part...]: fptrsplit.py for File 2, for every part: a tail jump through a table without a bounds check (sltiu) before it goes through a table of functions, whose entries splat took for labels of the
function in front. Prints `func_X = 0xX; // type:func` lines for config/SLPM_656.92/<part>.symbol_addrs.txt (main: symbol_addrs.txt); then rm -rf asm/SLPM_656.92/<part>, configure.py f2."""
import re, struct, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
O = R / "orig/SLPM_656.92"
BASE = {"submain": (0x343000, "BIN/0.DAT"), "demo": (0x543000, "BIN/1.DAT"), "game": (0x543000, "BIN/2.DAT"), "single": (0x7D2000, "BIN/8.DAT"), "netaq": (0x7D2000, "BIN/9.DAT")}


def image(t):
    if t in BASE:
        return [(BASE[t][0], (O / BASE[t][1]).read_bytes())]
    d = (O / "SLPM_656.92").read_bytes()
    ph, n = struct.unpack_from("<I", d, 28)[0], struct.unpack_from("<H", d, 44)[0]
    s = [struct.unpack_from("<8I", d, ph + i * 32) for i in range(n)]
    return [(x[2], d[x[1]:x[1] + x[4]]) for x in s if x[0] == 1 and x[4]]


for t in sys.argv[1:] or ["main", *BASE]:
    img = image(t)

    def word(a):
        return next((struct.unpack_from("<I", b, a - v)[0] for v, b in img if v <= a < v + len(b) - 3), 0)
    starts, code, new = set(), [], {}
    for l in (R / f"asm/SLPM_656.92/{t}/text.s").read_text().splitlines():
        if m := re.match(r"glabel (\w+)", l):
            code.append(None); name = m[1]; first = True
        elif m := re.match(r"\s*/\* \w+ ([0-9A-F]{8}) [0-9A-F]+ \*/\s+(.*)", l):
            a = int(m[1], 16)
            if first: starts.add(a); first = False
            code.append((a, m[2], name))
    lo, hi = min(starts), max(c[0] for c in code if c)
    for i, c in enumerate(code):
        if not c or not re.match(r"jr\s+\$(?!ra)", c[1]):
            continue
        before = []
        for p in reversed(code[max(0, i - 14):i]):
            if p is None: break
            before.append(p[1])
        j = next((m[1] for b in before if (m := re.search(r"\bjtbl_([0-9A-F]{8})", b))), None)
        if not j or any("slti" in b for b in before):
            continue
        a = int(j, 16)
        if word(a) % 16:                                # (functions start at multiples of 16: a switch on a masked number)
            continue
        while True:
            w = word(a)
            if not (lo <= w <= hi and w % 4 == 0): break
            if w not in starts and w % 16 == 0: new.setdefault(w, []).append((c[2], j))
            a += 4
    print(f"// {t}: {len(new)}")
    for w in sorted(new):
        print(f"func_{w:08X} = 0x{w:08X}; // type:func  ({new[w][0][0]}, table {new[w][0][1]})")
