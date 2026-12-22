#!/usr/bin/env python3
"""widthall.py [overlay...]: the widths and signs of the loads and stores of every NON_MATCHING function.

A table declared s16 where the game's is s8 reads the wrong entries and no offset shows it (the
index is added to the address first). This counts each function's loads and stores by op, stack left
out, and lists where one side has bytes or halves the other hasn't any of. A sign the code
masks or extends again anyway is noise; a different width isn't."""
import collections, glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = "SLPM_654.28"
OPS = r"(lbu?|lhu?|sb|sh)"
W = {"lb": "lb", "lbu": "lb", "lh": "lh", "lhu": "lh", "sb": "sb", "sh": "sh"}


def name(n):
    m = re.match(r"func_([0-9A-Fa-f]+)$", n)
    return "func_" + m[1].zfill(8) if m else n


def orig(ovl):
    out, cur = {}, None
    for l in open(f"{ROOT}/asm/{GAME}/{ovl}/text.s"):
        if l.startswith("glabel "):
            cur = out.setdefault(name(l.split()[1]), collections.Counter())
        elif cur is not None and "*/" in l:
            m = re.match(OPS + r"\s+\$\w+, .*\(\$(\w+)\)", l.split("*/", 1)[1].strip())
            if m and m[2] != "sp":
                cur[m[1]] += 1
    return out


def mine(ovl, path):
    tmp = os.path.join(os.path.dirname(path), "_widthall_tmp.c")
    with open(tmp, "w") as f:
        f.write("#define NON_MATCHING\n" + open(path).read())
    try:
        subprocess.run(["python3", "-I", "tools/try.py", f"f1.{ovl}", tmp], cwd=ROOT, capture_output=True)
    finally:
        os.remove(tmp)
    dis = subprocess.run(["mips-linux-gnu-objdump", "-d", "--no-show-raw-insn", "-M", "no-aliases",
                          f"{ROOT}/build/try.o"], capture_output=True, text=True).stdout
    out, cur = {}, None
    for l in dis.split("\n"):
        m = re.match(r"[0-9a-f]+ <(\w+)>:", l)
        if m:
            cur = out.setdefault(name(m[1]), collections.Counter())
            continue
        s = l.split("\t")
        if cur is not None and len(s) >= 3 and re.match(OPS + "$", s[1]) and "sp)" not in s[2]:
            cur[s[1]] += 1
    return out


rows = []
for ovl in sys.argv[1:] or ["main", "submain", "game", "single"]:
    o = orig(ovl)
    for path in sorted(glob.glob(f"{ROOT}/src/{GAME}/{ovl}/*.c")):
        s = open(path).read()
        names = set()
        for m in re.finditer(r"(?ms)^#ifdef NON_MATCHING.*?^#endif", s):
            names |= set(re.findall(r"(?m)^[A-Za-z_][^\n;{}#=()]*\b(func_\w+)\s*\([^;{]*\)\s*\{", m[0]))
        got = mine(ovl, path) if names else {}
        for f in sorted(names):
            if f not in o or f not in got:
                continue
            a, b = o[f], got[f]
            wa, wb = collections.Counter(), collections.Counter()
            for k, v in a.items():
                wa[W[k]] += v
            for k, v in b.items():
                wb[W[k]] += v
            d = [f"{k} {wa[k]}/{wb[k]}" for k in ("lb", "lh", "sb", "sh") if (wa[k] == 0) != (wb[k] == 0)]
            d2 = [f"{k} {a[k]}/{b[k]}" for k in ("lb", "lbu", "lh", "lhu") if (a[k] == 0) != (b[k] == 0)]
            if d or d2:
                rows.append((3 * len(d) + len(d2), f"{ovl}/{os.path.basename(path)} {f}: " + " ".join(d) + (" | " + " ".join(d2) if d2 else "")))
rows.sort(key=lambda r: -r[0])
for w, t in rows:
    print(f"{w:2d} {t}")
print(len(rows), "functions")
