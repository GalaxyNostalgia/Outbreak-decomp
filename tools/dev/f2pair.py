#!/usr/bin/env python3
"""python -I tools/dev/f2pair.py game func_X [-c]   File 2's function X: File 1's counterpart, its C, and the lines that differ (File 1's names already turned into File 2's; -c: all of its lines)"""
import difflib
import re
import sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
t, f = sys.argv[1:3]
E1, E2 = "SLPM_654.28", "SLPM_656.92"


def lines(elf, n):
    s = (R / "asm" / elf / t / "text.s").read_text()
    s = s[s.index(f"glabel {n}\n"):]
    s = s[:s.index("endlabel")]
    s = re.sub(r"/\* Failed.*?\*/", "", s)
    return [re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/", "", l)).strip() for l in s.splitlines()[1:]]


m, names = None, {}
for o in ("main", "submain", t):
    for l in (R / "config" / E2 / f"{o}.map.txt").read_text().splitlines():
        p = l.split()
        if len(p) > 2 and p[1] == "=": names[p[0]] = p[0][:2] + p[2][2:]
        elif len(p) > 2 and p[0] != "#":
            names[p[0]] = p[1]
            if o == t and p[1] == f: m = p
if f.startswith('f1_'): sys.exit(f + ': a function of File 1 without a place in File 2 (config/<File 2>/*.map.txt)')
y = lines(E2, f)
if not m:
    print(f"{t} {f}: no counterpart in File 1 ({len(y)} lines)")
    print("\n".join(y[:int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3].isdigit() else 60]))
    sys.exit()
where = [f"{p.name}:{p.read_text()[:q.start()].count(chr(10)) + 1}" for p in (R / "src" / E1 / t).glob("*.c") for q in re.finditer(rf"(?m)^[A-Za-z][^;{{}}=]*\b{m[0]}\([^;{{}}]*\) \{{", p.read_text())]
x = [re.sub(r"\b[A-Za-z_]\w{3,}", lambda q: names.get(q[0], q[0]), l) for l in lines(E1, m[0])]
print(f"{t} {f} is File 1's {' '.join(m[::2] if len(m) == 2 else m)}; C: {where}; {len(x)} and {len(y)} lines")
lab = lambda l: re.sub(r"\.L[0-9A-F]+", ".L", re.sub(r"%(hi|lo|gp_rel)\((\w+)\)", r"\2", l))
print("\n".join(l for l in difflib.unified_diff([lab(l) for l in x], [lab(l) for l in y], lineterm="", n=2)))
