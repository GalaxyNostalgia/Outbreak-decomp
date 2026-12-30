#!/usr/bin/env python3
"""python -I tools/dev/f2list.py main [most lines] [file.c ...]   The changed functions of a target whose originals differ in few lines, with those lines (what is left to write for File 2)."""
import difflib, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
t = sys.argv[1]; most = int(sys.argv[2]) if len(sys.argv) > 2 else 8; files = set(sys.argv[3:])
E1, E2 = "SLPM_654.28", "SLPM_656.92"; cfg = R / "config" / E2
def load(e):
    out = {}
    for q in (R / "asm" / e / t / "text.s").read_text().split("\nglabel ")[1:]:
        n, _, b = q.partition("\n")
        out[n] = [re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/", "", l)).strip() for l in b.split("endlabel")[0].splitlines()]
    return out
a, b = load(E1), load(E2)
names, pairs, done = {}, {}, set()
for o in ("main", "submain", t):
    for l in (cfg / f"{o}.map.txt").read_text().splitlines():
        p = l.split()
        if len(p) > 2 and p[1] == "=": names[p[0]] = p[0][:2] + p[2][2:]
        elif len(p) > 2 and p[0] != "#":
            names[p[0]] = p[1]
            if o == t: pairs[p[0]] = p[1]
for k in ("shared", "use", "written"):
    p = cfg / f"{t}.{k}.txt"
    if p.exists(): done |= {l.split()[0] for l in p.read_text().splitlines() if re.match(r"func_\w+( func_\w+)?$", l)}
src = {}
for p in (R / "src" / E1 / t).glob("*.c"):
    for i, l in enumerate(p.read_text().splitlines()):
        if m := re.match(r"[A-Za-z][^;{}=]*\b(func_[0-9A-F]+)\([^;]*\) \{", l): src[m[1]] = (p.name, i + 1)
lab = lambda l: re.sub(r"\.L[0-9A-F]+", ".L", re.sub(r"%(hi|lo|gp_rel)\((\w+)\)", r"\2", l))
n = 0
for f, (file, line) in sorted(src.items(), key=lambda x: x[1]):
    if f in done or files and file not in files: continue
    if f not in pairs:
        n += 1; continue
    x = [lab(re.sub(r"\b[A-Za-z_]\w{3,}", lambda q: names.get(q[0], q[0]), l)) for l in a[f]]; y = [lab(l) for l in b[pairs[f]]]
    d = [l for l in difflib.unified_diff(x, y, lineterm="", n=1)][2:]
    c = sum(l[0] in "+-" for l in d)
    if c > most: n += 1; continue
    print(f"== {file}:{line} {f} -> {pairs[f]}"); print("\n".join(l for l in d if l[:2] != "@@" or True).replace("@@ -", "@"))
print(n, "more")
