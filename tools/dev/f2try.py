#!/usr/bin/env python3
"""python -I tools/dev/f2try.py game func_X [func_Y] [-q]   Compiles File 1's function X for File 2 (its NON_MATCHING text too) and compares it with File 2's original.
Y: File 2's function, when the map doesn't know or is wrong; "ok" writes X into config/<File 2>/<target>.written.txt, the list of those that were checked by hand (with Y when given)."""
import difflib
import re
import subprocess
import sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(R / "tools"), str(R / "tools/dev")]
import f2map as M
import f2use as U
import share as S
t, a, *more = [x for x in sys.argv[1:] if x != "-q"]
b = next((x for x in more if x.startswith("func_")), None)
cfg = R / "config" / S.E2
names = {}
for o in ("main", "submain", t):
    for k in ("map", "shared"):
        p = cfg / f"{o}.{k}.txt"
        for l in p.read_text().splitlines() if p.exists() else ():
            if m := re.match(r"(\w+) (?:= 0x|func_)([0-9A-F]{8})", l): names[m[1]] = int(m[2], 16)
if a.startswith("func_") and not b:
    b = f"func_{names[a]:08X}"
src = next(p for p in sorted((R / "src" / S.E1 / t).glob("*.c")) if re.search(rf"(?m)^[A-Za-z][^;{{}}=]*\b{a}\([^;{{}}]*\) \{{", p.read_text()))
got = U.compiled(src.read_text(), src.stem, True)
if isinstance(got, str): sys.exit(got)
if a in got: w, rel, _ = got[a]
else: w, rel, sys.argv = [], {}, sys.argv + ["-q"]      # (the PC's own version)
f = next(f for f in M.load(S.E2, t, M.names_of(S.E2)) if f[0] == b)
if "ok" in more:
    p = cfg / f"{t}.written.txt"
    old = p.read_text().splitlines() if p.exists() else ["# Functions of File 1's C (with File 2's parts in them) that were checked by hand against File 2's: not byte-identical"]
    line = f"{a} {b}"
    if line not in old: p.write_text("\n".join(old + [line]) + "\n")
def show(words, rel, ours):
    from rabbitizer import Instruction, InstrCategory
    out = []
    for i, x in enumerate(words):
        if x >> 26 == 0xF and i in rel:
            out.append(f"lui ${x >> 16 & 31}")
            continue
        ins = Instruction(x, vram=0, category=InstrCategory.R5900).disassemble(immOverride=None)
        op = x >> 26
        ins = re.sub(r"\s+", " ", ins)
        if i in rel:
            if ours:
                k, n, add = rel[i]
                v = names.get(n) if isinstance(n, str) else None
                if isinstance(n, str) and n.startswith('F2_'): v = int(n.split('_')[-1], 16)
                n = f"{v:08X}" if v is not None else str(n)
                if op not in (2, 3, 0xF) and (S.s16(x)): n = f"{(v or 0) + S.s16(x):08X}"
            else: n = f"{rel[i]:08X}" if rel[i] is not None else "?"
            ins = ins.split(" ")[0] + " " + (ins.split(" ")[1] if op not in (2, 3) else "") + " @" + n
        elif S.is_jump(x) and op not in (0,): ins = re.sub(r"(0x|\. ).*$", ".", ins)
        out.append(ins)
    return out
x, y = show(w, rel, True), show(f[2], f[3], False)
d = [l for l in difflib.unified_diff(x, y, "ours", "File 2's", lineterm="", n=2)]
print(f"{a} -> {b}: {len(w)} and {len(f[2])} instructions, {sum(l[0] in '+-' for l in d[2:])} lines differ")
if "-q" not in sys.argv: print("\n".join(d[2:162]))
