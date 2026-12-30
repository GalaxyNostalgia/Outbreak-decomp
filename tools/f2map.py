#!/usr/bin/env python3
"""Where File 1's names lie in File 2, from both games' own instructions: python -I tools/f2map.py   (writes config/<File 2>/<target>.map.txt)

tools/share.py knows the names in C that is byte-identical. The PC port needs more: every function's twin, the one that isn't in matching C and the one that changed, and the places of all the data.
The lines of the map (addresses only, no code):
    func_A func_B same            the same instructions, and the same numbers in them but for addresses
    func_A func_B numbers a>b ..  the same instructions, some numbers differ
    func_A func_B calls 2 others  the same instructions, but some calls go to other functions than File 1's
    func_A func_B changed 0.93    another form of it; how alike they are
    D_A = 0x...                   data (and names of functions seen in calls only)
"""
import bisect
import re
import sys
from collections import Counter, defaultdict
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import share as S  # noqa: E402

LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*(.*)")
GP = {S.E1: 0x241C70, S.E2: 0x2510F0}
REL = re.compile(r"%(hi|lo|gp_rel)\((\w+)(?: \+ (0x[0-9A-Fa-f]+))?\)")


def label_address(name, named):
    m = re.fullmatch(r"(?:func|D|jtbl|L)_0*([0-9A-F]+)(?:_\w+)?", name)
    return int(m[1], 16) if m else named.get(name)


def unnamed(w, rel, gp):
    """Addresses that splat left as numbers: $gp + something, and a lui with the offset of what goes through that register (an index may be added between)."""
    hi = {}
    for i, x in enumerate(w):
        op, rs, rt, rd, imm = x >> 26, x >> 21 & 31, x >> 16 & 31, x >> 11 & 31, x & 0xFFFF
        if op == 0xF:
            hi[rt] = (i, imm) if 0x10 <= imm < 0x90 else None
            continue
        uses = op in (9, 0x19) or op >= 0x1A and op not in (0x1C, 0x2F, 0x33)
        if uses and rs == 28:
            rel.setdefault(i, gp + S.s16(imm))
        elif uses and hi.get(rs):
            j, h = hi[rs]
            a = (h << 16) + S.s16(imm)
            if i not in rel or rel[i] is None:
                rel[i] = a
            rel.setdefault(j, a)
        if op == 0:
            f = x & 63
            hi[rd] = (hi.get(rs) or hi.get(rt)) if f == 0x21 else None
        elif op in (9, 0x19, 0xA, 0xB, 0xC, 0xD, 0xE) or 0x20 <= op <= 0x27 or op in (0x1A, 0x1B, 0x1E, 0x37):
            hi[rt] = None


def load(elf, t, named):
    """[(name, address, words, {index: address it means})]"""
    out = []
    for line in (ROOT / "asm" / elf / t / "text.s").read_text().splitlines():
        if line.startswith("glabel "):
            out.append([line.split()[1], None, [], {}])
            continue
        m = LINE.search(line)
        if not m or not out:
            continue
        f = out[-1]
        if f[1] is None:
            f[1] = int(m[1], 16)
            named.setdefault(f[0], f[1])
        w = int.from_bytes(bytes.fromhex(m[2]), "little")
        if w >> 26 in (2, 3):
            f[3][len(f[2])] = (w & 0x3FFFFFF) << 2
        elif r := REL.search(m[3]):
            a = label_address(r[2], named)
            if a is not None:
                f[3][len(f[2])] = a + int(r[3] or "0", 16)
            else:
                f[3][len(f[2])] = None
        f[2].append(w)
    for f in out:
        unnamed(f[2], f[3], GP[elf])
        while len(f[2]) > 1 and f[2][-1] == 0 and not S.is_jump(f[2][-2]):
            f[2].pop()
    return [tuple(f) for f in out if f[2]]


def names_of(elf):
    out = {}
    p = ROOT / "config" / elf / "symbol_addrs.txt"
    for f in [p, *sorted(p.parent.glob("*.symbol_addrs.txt"))]:
        for m in re.finditer(r"(?m)^(\w+)\s*=\s*0x([0-9A-Fa-f]+);", f.read_text()):
            out[m[1]] = int(m[2], 16)
    return out


def numbers(a, b):
    """The numbers that differ, {(a, b): times}; None when the shape does."""
    if S.loose(a[2]) != S.loose(b[2]):
        return None
    return Counter((x & 0xFFFF, y & 0xFFFF) for i, (x, y) in enumerate(zip(a[2], b[2]))
                   if x != y and i not in a[3] and i not in b[3])


def run(t, known, named1, named2):
    f1, f2 = load(S.E1, t, named1), load(S.E2, t, named2)
    at1, at2 = {f[1]: i for i, f in enumerate(f1)}, {f[1]: i for i, f in enumerate(f2)}
    shape1, shape2 = [hash(S.loose(f[2])) for f in f1], [hash(S.loose(f[2])) for f in f2]
    pair, back, proved = {}, {}, {}

    def join(i, j):
        if i in pair or j in back:
            return False
        pair[i], back[j] = j, i
        return True
    p = ROOT / "config" / S.E2 / f"{t}.shared.txt"
    if p.exists():
        n1, n2 = {f[0]: i for i, f in enumerate(f1)}, {f[0]: i for i, f in enumerate(f2)}
        for m in re.finditer(r"(?m)^(func_\w+) (func_\w+)$", p.read_text()):
            if m[1] in n1 and m[2] in n2:
                join(n1[m[1]], n2[m[2]])
        for m in re.finditer(r"(?m)^(?:D|func)_(\w+) = 0x(\w+)$", p.read_text()):
            x, y = int(m[1], 16), int(m[2], 16)
            proved[x] = y
            if x in at1 and y in at2:
                join(at1[x], at2[y])
    c1, c2 = Counter(shape1), Counter(shape2)
    one2 = {s: j for j, s in enumerate(shape2) if c2[s] == 1}
    for i, s in enumerate(shape1):
        if c1[s] == 1 and s in one2 and len(f1[i][2]) > 6:
            join(i, one2[s])
    for a, b, n in SequenceMatcher(None, shape1, shape2, autojunk=False).get_matching_blocks():
        for k in range(n):
            join(a + k, b + k)
    ratio = {}

    def like(i, j):
        if (i, j) not in ratio:
            a, b = f1[i][2], f2[j][2]
            m = SequenceMatcher(None, S.loose(a), S.loose(b), autojunk=False)
            ratio[i, j] = m.ratio() if min(len(a), len(b)) * 3 > max(len(a), len(b)) and m.real_quick_ratio() > .5 else 0
        return ratio[i, j]
    changed = set()
    # who calls whom: the twins' calls, in blocks of equal instructions
    todo, seen = list(pair), set()
    votes = defaultdict(Counter)

    def blocks(i, j):
        a, b = S.loose(f1[i][2]), S.loose(f2[j][2])
        if a == b:
            return [(0, 0, len(a))]
        return [m for m in SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks() if m[2] >= 4]
    while True:
        while todo:
            i = todo.pop()
            if i in seen:
                continue
            seen.add(i)
            j = pair[i]
            weight = 1 if i in changed else 4
            for a, b, n in blocks(i, j):
                for k in range(n):
                    x, y = f1[i][3].get(a + k), f2[j][3].get(b + k)
                    if x is None or y is None:
                        continue
                    votes[x][y] += weight
                    if x in at1 and y in at2 and at1[x] not in pair and at2[y] not in back and like(at1[x], at2[y]) > .5:
                        join(at1[x], at2[y])
                        if shape1[at1[x]] != shape2[at2[y]]:
                            changed.add(at1[x])
                        todo.append(at1[x])
        # what lies between two pairs that belong together
        order = sorted(pair)
        more = []
        for i in range(len(f1)):
            if i in pair:
                continue
            k = bisect.bisect(order, i)
            lo = pair[order[k - 1]] if k else -1
            hi = pair[order[k]] if k < len(order) else len(f2)
            if lo < hi < lo + 40:
                r = max(((like(i, j), j) for j in range(lo + 1, hi) if j not in back), default=(0, 0))
                if r[0] > .6:
                    more.append((r[0], i, r[1]))
        more.sort(reverse=True)
        n = 0
        for r, i, j in more:
            if join(i, j):
                n += 1
                if shape1[i] != shape2[j]:
                    changed.add(i)
                todo.append(i)
        if not n:
            break
    # what twins call at the same place is the same function, however different it is now
    for x, c in votes.items():
        y, n = c.most_common(1)[0]
        if x in at1 and y in at2 and at1[x] not in pair and at2[y] not in back and n >= 4:
            join(at1[x], at2[y])
            changed.add(at1[x])
    lines = []
    count = Counter()
    func_at = {f1[i][1]: f2[j][1] for i, j in pair.items()}
    if t not in ("main", "submain"):
        func_at.update({x: y for x, y in known.items() if x not in func_at})
    else:
        func_at.update({x: y for x, y in known.items() if x not in at1})
    both = {*at1, *func_at}
    for i, j in sorted(pair.items()):
        d = numbers(f1[i], f2[j])
        kind = "changed %.2f" % like(i, j) if d is None else "numbers " + " ".join(f"{a:X}>{b:X}" + (f"*{n}" if n > 1 else "") for (a, b), n in sorted(d.items())) if d else "same"
        if d is not None:                           # the same shape, but a call goes to another function than File 1's
            other = [k for k, w in enumerate(f1[i][2]) if w >> 26 in (2, 3) and f1[i][3][k] in both and func_at.get(f1[i][3][k]) != f2[j][3].get(k)]
            if other:
                kind = f"calls {len(other)} others"
        count[kind.split()[0]] += 1
        lines.append(f"{f1[i][0]} {f2[j][0]} {kind}")
        if d is None and f1[i][1] not in proved and S.loose(f1[i][2]) != S.loose(f2[j][2]) and like(i, j) < .3:
            continue
        known.setdefault(f1[i][1], f2[j][1])
    funcs = {f[1] for f in f1}
    weak = 0
    owner = {y: x for x, y in proved.items()}               # one name to a place: the most seen one has it
    for x, c in sorted(votes.items(), key=lambda v: -max(v[1].values())):
        owner.setdefault(c.most_common(1)[0][0], x)
    for x, c in sorted(votes.items()):
        if x in funcs or x in known:
            continue
        (y, n), *rest = c.most_common(2)
        if x in proved:
            y = proved[x]
        elif rest and rest[0][1] * 2 > n or owner[y] != x:
            weak += 1
            continue
        lines.append(f"D_{x:08X} = 0x{y:08X}")
        if t in ("main", "submain"):
            known[x] = y
    print(f"{t:8} {len(f1)} functions, {len(f2)} in File 2: {dict(count)}, {len(f1) - len(pair)} not found; {sum('=' in l for l in lines)} places of data, {weak} unsure", flush=True)
    return lines


def main():
    named1, named2 = names_of(S.E1), names_of(S.E2)
    known = {}
    for t in ("main", "submain", "demo", "game", "single", "netaq", "netwk"):
        k = known if t in ("main", "submain") else dict(known)
        lines = run(t, k, named1, named2)
        (ROOT / "config" / S.E2 / f"{t}.map.txt").write_text("# Made by tools/f2map.py: File 1's names and where they lie in File 2 (see there)\n" + "\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
