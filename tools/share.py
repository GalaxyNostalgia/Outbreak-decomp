#!/usr/bin/env python3
"""File 2 from File 1's C: which functions are the same, and what File 1's names are called there.

    python -I tools/share.py                  # all targets: writes config/<File 2>/<target>.shared.txt
    python -I tools/share.py game -v          # one, and what stood in the way of the rest

Both games are built from one source. tools/build.py compiles File 1's C again for File 2, with the names in the text
replaced (every func_XXXXXXXX and D_XXXXXXXX is another address there), and takes the functions this tool has listed; the result
has to be File 2's bytes. So nothing is copied, and a function that is made to match in File 1 serves both.

How it knows: File 1's C is compiled with File 2's layouts (-DVERSION_F2, GAME() in the headers, config/<File 2>/moved.txt). Two functions are
twins when their instructions are the same but for the fields that hold addresses. Our object says which name each of those fields refers to,
and File 2's instructions which address stands there. A name must come out with one address everywhere; where functions disagree, the most
win and the others are left out.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import build as B  # noqa: E402

LINE = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")
V = json.loads((ROOT / "config/versions.json").read_text())
E1, E2 = V["f1"]["elf"], V["f2"]["elf"]
R26, HI16, LO16, GPREL = 4, 5, 6, 7


def s16(x):
    return (x & 0xFFFF) - ((x & 0x8000) << 1)


def is_jump(w):
    op = w >> 26
    return op in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or op == 0x11 and (w >> 21) & 31 == 8 or op == 0 and w & 0x3F in (8, 9)


def functions(elf, t):
    """[(name, address, words)] in the order of the file."""
    out = []
    for line in (ROOT / "asm" / elf / t / "text.s").read_text().splitlines():
        if line.startswith("glabel "):
            out.append([line.split()[1], None, []])
            continue
        m = LINE.search(line)
        if m and out:
            if out[-1][1] is None:
                out[-1][1] = int(m.group(1), 16)
            out[-1][2].append(int.from_bytes(bytes.fromhex(m.group(2)), "little"))
    for f in out:
        w = f[2]
        while len(w) > 1 and w[-1] == 0 and not is_jump(w[-2]):
            w.pop()
    return [tuple(f) for f in out if f[2]]


def loose(words):
    """The shape without any immediate: what twins have in common."""
    r = []
    for w in words:
        op = w >> 26
        if op in (2, 3):
            w &= 0xFC000000
        elif op not in (0, 0x1C, 0x10, 0x11, 0x12, 0x13):
            w &= 0xFFFF0000
        r.append(w)
    return tuple(r)


def compiled(t):
    """File 1's C compiled the way File 2 will have it (its layouts, but File 1's names)."""
    d = ROOT / "build" / E2 / t / "probe"
    d.mkdir(parents=True, exist_ok=True)
    heads = b"".join(f.read_bytes() for f in sorted((ROOT / "include").rglob("*.h")))
    c = V["f2"]["compiler"]
    keep = set()

    def one(src):
        text = B.moved(src.read_text())
        key = hashlib.sha1(heads + text.encode() + (c["cc"] + c["flags"]).encode()).hexdigest()[:16]
        obj = d / f"{src.stem}.{key}.o"
        keep.add(obj)
        if obj.exists():
            return
        tmp = d / f"{src.stem}.c"
        tmp.write_text(text)
        cc = ROOT / "tools/compilers"
        raw = obj.with_suffix(".raw")
        r = subprocess.run([str(cc / "wibo"), str(cc / c["cc"] / "mwccps2.exe"), "-c", *c["flags"].split(), "-nostdinc", "-Iinclude", "-DVERSION_F2",
                            "-o", str(raw), str(tmp.relative_to(ROOT))], cwd=ROOT, env=dict(os.environ, MWCIncludes="."), capture_output=True, text=True)
        if r.returncode:
            said = [l.strip("# \t") for l in (r.stdout + r.stderr).splitlines() if l.startswith("#")]
            print(f"{t}/{src.name} doesn't compile for File 2:", " | ".join(l for l in said if l and "^" not in l and "---" not in l)[:260])
            keep.discard(obj)
            return
        raw.rename(obj)

    with ThreadPoolExecutor() as ex:
        list(ex.map(one, sorted((ROOT / "src" / E1 / t).rglob("*.c"))))
    for f in d.glob("*.o"):
        if f not in keep:
            f.unlink()
    return sorted(keep)


def objects(t):
    """{function: (words, {index: (type, name, addend)}, object)} of File 1's C, compiled for File 2."""
    out = {}
    for obj in compiled(t):
        out.update(functions_of(obj))
    return out


def functions_of(obj):
    out = {}
    d = obj.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    size, num, _ = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, shoff + i * size) for i in range(num)]
    name = lambda strtab, off: d[strtab[4] + off:d.index(b"\0", strtab[4] + off)].decode()
    sym = next(s for s in sh if s[1] == 2)
    syms = [struct.unpack_from("<IIIBBH", d, sym[4] + k * 16) for k in range(sym[5] // 16)]
    rels = {s[7]: s for s in sh if s[1] == 9}
    for n_off, value, _, info, _, idx in syms:
        if info & 15 != 2 or idx >= num:
            continue
        sec = sh[idx]
        words = list(struct.unpack("<%dI" % (sec[5] // 4), d[sec[4]:sec[4] + sec[5] // 4 * 4]))
        while len(words) > 1 and words[-1] == 0 and not is_jump(words[-2]):
            words.pop()
        r = {}
        if idx in rels:
            s = rels[idx]
            for k in range(s[5] // 8):
                off, i = struct.unpack_from("<II", d, s[4] + k * 8)
                q = syms[i >> 8]
                r[off // 4] = (i & 255, name(sh[sym[6]], q[0]) if q[0] else ("section", q[5]), q[1])
        out[name(sh[sym[6]], n_off)] = (words, r, obj.name)
    return out


def solve(words, rel, w2, gp2):
    """The twin's address of each name, or None when something else differs too."""
    got, hi = {}, {}
    if len(words) != len(w2):
        return None
    for i, (kind, name, _) in rel.items():          # (a loop's lui can stand behind what uses it)
        if kind == HI16 and i < len(w2):
            hi.setdefault(name, (words[i], w2[i]))
    for i, (a, b) in enumerate(zip(words, w2)):
        if i not in rel:
            if a != b:
                return None
            continue
        kind, name, _ = rel[i]
        mask = 0xFC000000 if kind == R26 else 0xFFFF0000
        if (a ^ b) & mask:
            return None
        if kind == R26:
            got.setdefault(name, set()).add(((b & 0x3FFFFFF) << 2) - ((a & 0x3FFFFFF) << 2))
        elif kind == HI16:
            hi[name, a >> 16 & 31] = (a, b)
            hi[name] = (a, b)
        elif kind == LO16:
            h = hi.get((name, a >> 21 & 31)) or hi.get(name)
            if h:                       # (what stands in our object's own fields is the offset into the name)
                got.setdefault(name, set()).add(((h[1] & 0xFFFF) << 16) + s16(b) - ((h[0] & 0xFFFF) << 16) - s16(a))
        elif kind == GPREL:
            got.setdefault(name, set()).add(gp2 + s16(b) - s16(a))
    if any(k[0] == LO16 and k[1] not in got or k[0] == HI16 and k[1] not in got for k in rel.values()):
        return None                     # (only half of an address: nothing to go by)
    return got


def target(t, verbose, base):
    f1, f2 = functions(E1, t), functions(E2, t)
    ours = objects(t)
    gp2 = 0x2510F0
    by2 = defaultdict(list)
    for i, (n, a, w) in enumerate(f2):
        by2[loose(w)].append(i)
    s1, s2 = [hash(loose(w)) for *_, w in f1], [hash(loose(w)) for *_, w in f2]
    near = {}                           # where the order of the two files puts it
    for a, b, n in SequenceMatcher(None, s1, s2, autojunk=False).get_matching_blocks():
        for k in range(n):
            near[a + k] = b + k
    cand = {}                           # File 1's index: [(File 2's index, {name: address})]
    changed = 0
    for i, (n, a, w) in enumerate(f1):
        if n not in ours:
            continue
        words, rel, _ = ours[n]
        r = []
        for j in by2.get(loose(words), ()):
            g = solve(words, rel, f2[j][2], gp2)
            if g is not None and all(len(v) == 1 for v in g.values()):
                r.append((j, {k: next(iter(v)) for k, v in g.items()}))
        if r:
            cand[i] = r
        elif by2.get(loose(words)):
            changed += 1
    # the names' addresses by vote: first of the functions with one twin only, then of those the order decides
    vote = defaultdict(Counter)
    for n, a in base.items():
        vote[n][a] += 1000
    done = {}

    def take(i, j, g):
        done[i] = j
        vote[f1[i][0]][f2[j][1]] += 3
        for n, a in g.items():
            if not isinstance(n, tuple):
                vote[n][a] += 1

    for i, r in cand.items():
        if len(r) == 1:
            take(i, *r[0])
    while True:
        best = {n: c.most_common(1)[0][0] for n, c in vote.items()}
        used = set(done.values())
        more = []
        for i, r in cand.items():
            if i in done:
                continue
            r = [(j, g) for j, g in r if j not in used]
            score = lambda jg: (sum(best.get(n) == a for n, a in jg[1].items()) - 3 * sum(n in best and best[n] != a for n, a in jg[1].items())
                                + (2 if best.get(f1[i][0]) == f2[jg[0]][1] else 0) + (1 if near.get(i) == jg[0] else 0))
            r.sort(key=score, reverse=True)
            if r and score(r[0]) > 0 and (len(r) == 1 or score(r[0]) > score(r[1])):
                more.append((i, *r[0]))
        seen = Counter(j for _, j, _ in more)
        more = [m for m in more if seen[m[1]] == 1]
        if not more:
            break
        for m in more:
            take(*m)
    best = {n: c.most_common(1)[0][0] for n, c in vote.items()}
    first = {}                          # two names can't share an address: the one with fewer votes has none
    same = lambda n: re.sub(r"_0*(?=[0-9A-F]+$)", "_", n)               # (func_346C50 is func_00346C50)
    for n in sorted(best, key=lambda n: -vote[n][best[n]]):
        if n.startswith("F2_"):
            continue                    # (one of File 2's own, by its address: right whatever else is called so)
        if same(first.setdefault(best[n], n)) != same(n):
            best[n] = None
    # what is left out: a function that needs a name elsewhere than most do, or whose own name went to another
    good, out = {}, []
    for i, j in sorted(done.items()):
        g = next(g for k, g in cand[i] if k == j)
        bad = [n for n, a in g.items() if not isinstance(n, tuple) and best[n] != a]
        if best[f1[i][0]] != f2[j][1]:
            bad.append(f1[i][0])
        if bad:
            out.append((f1[i][0], f2[j][0], bad))
        else:
            good[f1[i][0]] = f2[j][0]
    # what only File 2 has (F2_func_X, in an #ifdef VERSION_F2): its name says which it is
    own, wrong = {}, []
    for n in ours:
        if n.startswith("F2_func_"):
            f = next((f for f in f2 if f[0] == n[3:]), None)
            g = f and solve(ours[n][0], ours[n][1], f[2], gp2)
            if g and all(len(v) == 1 and (isinstance(k, tuple) or best.get(k, min(v)) in v) for k, v in g.items()) or g == {}:
                own[n] = n[3:]
                for k, v in g.items():
                    if not isinstance(k, tuple):
                        best.setdefault(k, min(v))
            else:
                wrong.append(n)
    if own or wrong:
        print(f"{'':8} {len(own)} of File 2's own" + (f", {len(wrong)} not matching" if wrong else ""))
    names = {n for i in done for n in ours[f1[i][0]][1].values() for n in [n[1]] if not isinstance(n, tuple) and f1[i][0] in good} | {n[1] for f in own for n in ours[f][1].values() if not isinstance(n[1], tuple) and n[1] not in own}
    good.update(own)
    print(f"{t:8} {len(ours)} functions in File 1's C; {len(cand)} have the same in File 2, {len(good)} taken, {len(out)} disagree; {changed} are the same but for a number")
    if verbose:
        for a, b, bad in out:
            print("   disagrees:", a, b, bad[:4])
        for i, r in cand.items():
            if i not in done:
                print("   which one?", f1[i][0], [f2[j][0] for j, _ in r][:6])
    return good, {n: best[n] for n in sorted(names)}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    base = {}
    for t in ("main", "submain", "demo", "game", "single", "netaq", "netwk", "nethttp"):
        if a.targets and t not in a.targets and t != "main":
            continue
        if not (ROOT / "src" / E1 / t).exists():
            continue
        good, names = target(t, a.verbose, base if t != "main" else {})
        if t in ("main", "submain"):
            base.update({n: v for n, v in names.items() if v is not None})
        p = ROOT / "config" / E2 / f"{t}.shared.txt"
        lines = ["# Made by tools/share.py: File 1's names and File 2's. Functions of this target whose C serves both games:"]
        lines += [f"{x} {y}" for x, y in sorted(good.items())]
        lines += ["# and the other names in them, with their addresses in File 2:"]
        lines += [f"{n} = 0x{v:08X}" for n, v in names.items() if n not in good and v is not None]
        p.write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
