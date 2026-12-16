#!/usr/bin/env python3
"""accesscmp.py file.c func: compare what a NON_MATCHING function touches with the original.

    OVL=game python3 tools/dev/accesscmp.py src/SLPM_654.28/game/enemynet.c func_00606500

For functions too big to match, a check that the C does what the asm does: counts every
load/store by (op, offset) on registers other than sp, every access to a D_xxxxxxxx symbol by
(op, address), and every call, in the original and in our compile, and prints the differences.
CSE and copied shared code show up as small count differences; a missing or wrong field shows
up as an offset only one side has.
"""
import collections, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ovl = os.environ.get("OVL", "main")
src, func = sys.argv[1], sys.argv[2]
MEM = r"(l[bhwd]u?|s[bhwd]|lwc1|swc1|lq|sq)"


def symaddr(name, add=0):
    m = re.match(r"D_([0-9A-Fa-f]{6,8})$", name)
    return int(m.group(1), 16) + add if m else None


def orig():
    out = subprocess.run(["python3", "tools/dev/show.py", f"asm/SLPM_654.28/{ovl}/text.s", func],
                         cwd=ROOT, capture_output=True, text=True, env=dict(os.environ, MAXL="100000")).stdout
    c = collections.Counter()
    for l in out.split("\n"):
        l = l.strip()
        m = re.match(MEM + r"\s+\$\w+, %lo\((\w+)(?: \+ (0x[0-9A-Fa-f]+))?\)", l)
        if m:
            a = symaddr(m.group(2), int(m.group(3) or "0", 16))
            if a is not None:
                c[("sym", m.group(1), hex(a))] += 1
            continue
        m = re.match(MEM + r"\s+\$\w+, (-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\w+)\)", l)
        if m and m.group(3) != "sp":
            c[("mem", m.group(1), int(m.group(2), 0))] += 1
        m = re.match(r"jal\s+(\w+)", l)
        if m:
            c[("call", re.sub(r"^func_(?!00)", "func_00", m.group(1)))] += 1
    return c


def mine():
    tmp = os.path.join(os.path.dirname(os.path.join(ROOT, src)), "_accesscmp_tmp.c")
    with open(tmp, "w") as f:                # compile the NON_MATCHING code too
        f.write("#define NON_MATCHING\n" + open(os.path.join(ROOT, src)).read())
    try:
        subprocess.run(["python3", "-I", "tools/try.py", f"f1.{ovl}", tmp], cwd=ROOT, capture_output=True)
    finally:
        os.remove(tmp)
    dis = subprocess.run(["mips-linux-gnu-objdump", "-dr", "--no-show-raw-insn", "-M", "no-aliases",
                          os.path.join(ROOT, "build/try.o")], capture_output=True, text=True).stdout
    body, on = [], False
    for l in dis.split("\n"):
        if l.endswith(f"<{func}>:"):
            on = True
            continue
        if on and not l.strip():
            break
        if on:
            body.append(l)
    c = collections.Counter()
    last = None
    for l in body:
        s = l.split("\t")
        if len(s) >= 3 and re.match(r"\s*[0-9a-f]+:", s[0]):
            op, args = s[1], s[2].replace("$", "")
            last = (op, args)
            m = re.match(r"\w+,(-?\d+)\((\w+)\)", args)
            if re.match(MEM + "$", op) and m and m.group(2) != "sp":
                c[("mem", op, int(m.group(1)))] += 1
            continue
        m = re.search(r"R_MIPS_LO16\s+(\w+)(?:\+0x([0-9a-f]+))?", l)
        if m and last and re.match(MEM + "$", last[0]):
            off = int(re.match(r"\w+,(-?\d+)\(", last[1]).group(1))
            a = symaddr(m.group(1), off + int(m.group(2) or "0", 16))
            mm = re.match(r"\w+,(-?\d+)\((\w+)\)", last[1])
            c[("mem", last[0], int(mm.group(1)))] -= 1  # counted above as a plain access
            if a is not None:
                c[("sym", last[0], hex(a))] += 1
        m = re.search(r"R_MIPS_26\s+(\w+)", l)
        if m:
            c[("call", m.group(1))] += 1
    return +c


a, b = orig(), mine()
diffs = [(k, a[k], b[k]) for k in sorted(set(a) | set(b), key=str) if a[k] != b[k]]
for k, x, y in diffs:
    print(f"{' '.join(str(p) for p in k):40s} orig {x:4d}  mine {y:4d}")
print(f"{len(diffs)} differences")
