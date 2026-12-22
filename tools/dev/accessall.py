#!/usr/bin/env python3
"""accessall.py [overlay...]: accesscmp.py's check on every NON_MATCHING function, worst first.

Lists only what is on one side alone (a field stored that the original never stores, a function never
called) and, for calls and the stores to a character's action (8 to 0xB), different counts: what a
first draft gets wrong, without the noise of shared code. Weigh each against the asm: a constant index
folded into an offset, or a call inlined, shows up here too."""
import collections, glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = "SLPM_654.28"
OVLS = sys.argv[1:] or ["main", "submain", "game", "single"]
STORE = r"(sb|sh|sw|sd|swc1|sq)"


def name(n):
    m = re.match(r"func_([0-9A-Fa-f]+)$", n)
    return "func_" + m[1].zfill(8) if m else n


def orig(ovl):
    out, cur, hi = {}, None, {}
    for l in open(f"{ROOT}/asm/{GAME}/{ovl}/text.s"):
        if l.startswith("glabel "):
            cur = out.setdefault(name(l.split()[1]), collections.Counter())
            continue
        if cur is None or "*/" not in l:
            continue
        s = l.split("*/", 1)[1].strip()
        m = re.match(STORE + r"\s+\$\w+, (-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\w+)\)", s)
        if m and m[3] != "sp":
            cur["st", int(m[2], 0)] += 1
        m = re.match(r"(?:jal|j)\s+([A-Za-z_]\w+)", s)
        if m:
            cur["call", name(m[1])] += 1
    return out


def mine(ovl, path):
    tmp = os.path.join(os.path.dirname(path), "_accessall_tmp.c")
    with open(tmp, "w") as f:
        f.write("#define NON_MATCHING\n" + open(path).read())
    try:
        subprocess.run(["python3", "-I", "tools/try.py", f"f1.{ovl}", tmp], cwd=ROOT, capture_output=True)
    finally:
        os.remove(tmp)
    dis = subprocess.run(["mips-linux-gnu-objdump", "-dr", "--no-show-raw-insn", "-M", "no-aliases",
                          f"{ROOT}/build/try.o"], capture_output=True, text=True).stdout
    out, cur, last = {}, None, None
    for l in dis.split("\n"):
        m = re.match(r"[0-9a-f]+ <(\w+)>:", l)
        if m:
            cur = out.setdefault(name(m[1]), collections.Counter())
            continue
        if cur is None:
            continue
        s = l.split("\t")
        if len(s) >= 3 and re.match(r"\s*[0-9a-f]+:$", s[0].strip() and s[0]):
            m = re.match(r"\w+,(-?\d+)\((\w+)\)", s[2].replace("$", ""))
            last = None
            if re.match(STORE + "$", s[1]) and m and m[2] != "sp":
                last = ("st", int(m[1]))
                cur[last] += 1
            continue
        if re.search(r"R_MIPS_(LO16|GPREL16)", l) and last:
            cur[last] -= 1
            last = None
        m = re.search(r"R_MIPS_26\s+([A-Za-z_]\w+)", l)
        if m:
            cur["call", name(m[1])] += 1
    return out


rows = []
for ovl in OVLS:
    o = orig(ovl)
    for path in sorted(glob.glob(f"{ROOT}/src/{GAME}/{ovl}/*.c")):
        s = open(path).read()
        names = set()
        for m in re.finditer(r"(?ms)^#ifdef NON_MATCHING.*?^#endif", s):
            names |= set(re.findall(r"(?m)^[A-Za-z_][^\n;{}#=()]*\b(func_\w+)\s*\([^;{]*\)\s*\{", m[0]))
        if not names:
            continue
        got = mine(ovl, path)
        for f in sorted(names):
            if f not in o:
                continue
            if f not in got:
                rows.append((99, ovl, os.path.basename(path), f, ["not compiled"]))
                continue
            a, b, d, w = o[f], +got[f], [], 0
            for k in sorted(set(a) | set(b), key=str):
                x, y = a[k], b[k]
                if x == y or (k[0] == "st" and k[1] == 0):
                    continue
                if k[0] == "call" and (x == 0) != (y == 0):
                    d.append(f"{'-' if y == 0 else '+'}{k[1]}"); w += 4
                elif k[0] == "st" and k[1] > 3 and (x == 0) != (y == 0) and abs(k[1]) < 0x2000:
                    d.append(f"{'-' if y == 0 else '+'}[{k[1]:X}]"); w += 2
                elif k[0] == "st" and 8 <= k[1] <= 0xB and ovl == "game":
                    d.append(f"act[{k[1] - 8}] {x}/{y}"); w += 1
            if d:
                rows.append((w, ovl, os.path.basename(path), f, d))
rows.sort(key=lambda r: -r[0])
for w, ovl, p, f, d in rows:
    print(f"{w:3d} {ovl}/{p} {f}: {' '.join(d[:24])}{' ...' if len(d) > 24 else ''}")
print(len(rows), "functions")
