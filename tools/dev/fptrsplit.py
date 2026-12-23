#!/usr/bin/env python3
"""fptrsplit.py [ovl]: functions splat merged into a table dispatcher, as symbol_addrs lines.

A dispatcher `t->x` -> `tbl[t->x](t)` compiled as a tail jump (`jr $v0` through a jtbl in
.data, no stack frame) is followed in the binary by the functions its table points to; splat
sees no call to them and merges the first one into the dispatcher. This lists the table entries
that point just past a dispatcher's `jr`/`nop` (and aren't a known function start) as
`func_X = 0xX; // type:func` lines for config/SLPM_654.28/<ovl>.symbol_addrs.txt. After adding
them: rm -rf asm/SLPM_654.28/<ovl> asm/SLPM_654.28/en/<ovl>, then configure.py <game>.
Check each one first: a leaf whose switch starts the function (no frame) and whose first case
follows the jr looks the same; those must not be split.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ovl = sys.argv[1] if len(sys.argv) > 1 else "game"
asm = os.path.join(ROOT, "asm/SLPM_654.28", ovl)
L = open(os.path.join(asm, "text.s")).read().split("\n")
data = "".join(open(os.path.join(asm, "data", f)).read() for f in os.listdir(os.path.join(asm, "data")))
funcs, cur, starts, addrs = [], None, set(), []
for l in L:
    m = re.match(r"glabel (func_\w+)", l)
    if m:
        cur = [m.group(1), []]
        funcs.append(cur)
        starts.add(int(m.group(1)[5:], 16))
        continue
    m = re.match(r"\s*/\* \w+ ([0-9A-F]{8}) [0-9A-F]+ \*/\s+(.*)", l)
    if m and cur:
        cur[1].append((m.group(1), m.group(2)))
        addrs.append(int(m.group(1), 16))
lo, hi = min(addrs), max(addrs)


def table(addr):
    i = data.find("dlabel jtbl_" + addr)
    ents = []
    for l in data[i:].split("\n")[1:]:
        if "dlabel" in l:
            break
        m = re.search(r"\.word\s+(\S+)", l)
        if m:
            ents.append(m.group(1))
    return ents


new = set()
# tables in the main .sdata ($gp-relative, `jtbl_23AD78`) hold overlay functions too
mdir = os.path.join(ROOT, "asm/SLPM_654.28/main/data")
mdata = "".join(open(os.path.join(mdir, f)).read() for f in os.listdir(mdir)) if ovl != "main" else ""
words = {int(w, 16) for w in re.findall(r"\.word\s+(0x[0-9A-Fa-f]{8})", data + mdata)}
for name, ins in funcs:
    for k in range(min(120, len(ins) - 2)):
        if re.match(r"jr\s+\$v[01]$", ins[k][1]):
            pre = " ".join(x[1] for x in ins[:k])
            m = re.search(r"jtbl_([0-9A-F]{6,8})", pre)
            # (a longer dispatcher: only when its table names other functions too)
            if m and "$sp" not in pre and len(ins) > k + 2 and (k < 10 or any(e.startswith("func_") for e in table(m.group(1).zfill(8)))):
                # the function right after the dispatcher's jr/nop, when its table points there
                after = {int(x[0], 16) for x in ins[k + 2:k + 6]}
                for a in after & words:      # in its own table or any other one
                    if a not in starts:
                        new.add(a)
            break
for a in sorted(new):
    print(f"func_{a:08X} = 0x{a:08X}; // type:func")
