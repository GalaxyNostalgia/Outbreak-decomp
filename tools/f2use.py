#!/usr/bin/env python3
"""Which functions of File 1's C are right for File 2 without being byte-identical: python -I tools/f2use.py [target...] [--fix] [-v]

A function whose original has the same instructions in both games but for some numbers (tools/f2map.py) is right for File 2 when our C, compiled for the one and for the other, differs in just those
numbers: a field that moved, a changed constant. Byte-identical ones (tools/share.py) are right anyway. Written to config/<File 2>/<target>.use.txt, for the PC port.
--fix: tries GAME(File 1's, File 2's) round the numbers in the C until the differences are the original's (as tools/dev/f2num.py does for matching ones).
"""
import hashlib
import itertools
import os
import re
import struct
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import build as B  # noqa: E402
import share as S  # noqa: E402

HEADS = b"".join(f.read_bytes() for f in sorted((ROOT / "include").rglob("*.h")))
TMP = ROOT / "build" / "f2use"


def compiled(text, stem, f2):
    """{function: (words, relocations, object)} of a text with its NON_MATCHING functions."""
    if f2:
        text = B.moved(text)
    c = S.V["f2" if f2 else "f1"]["compiler"]
    key = hashlib.sha1(HEADS + text.encode() + bytes([f2])).hexdigest()[:16]
    d = TMP / f"{stem}.{key}"
    obj = d / f"{stem}.o"
    if not obj.exists():
        d.mkdir(parents=True, exist_ok=True)
        (d / f"{stem}.c").write_text(text)
        cc = ROOT / "tools/compilers"
        r = subprocess.run([str(cc / "wibo"), str(cc / c["cc"] / "mwccps2.exe"), "-c", *c["flags"].split(), "-nostdinc", "-Iinclude", "-DNON_MATCHING", *(["-DVERSION_F2"] if f2 else []),
                            "-o", str(obj), str((d / f"{stem}.c").relative_to(ROOT))], cwd=ROOT, env=dict(os.environ, MWCIncludes="."), capture_output=True, text=True)
        if r.returncode:
            obj.unlink(missing_ok=True)
            said = [l.strip("# \t") for l in (r.stdout + r.stderr).splitlines() if l.startswith("#")]
            return " | ".join(l for l in said if l and "^" not in l and "---" not in l)[:300]
    return S.functions_of(obj)


def differences(a, b):
    if S.loose(a[0]) != S.loose(b[0]):
        return None
    return Counter((x & 0xFFFF, y & 0xFFFF) for i, (x, y) in enumerate(zip(a[0], b[0])) if x != y and not (i in a[1] and i in b[1]))


def wanted(t):
    """{function: Counter of the original's differences} for those of the same shape; and the byte-identical ones"""
    want, same = {}, set()
    d = ROOT / "config" / S.E2
    for line in (d / f"{t}.map.txt").read_text().splitlines():
        p = line.split()
        if len(p) > 2 and p[2] in ("same", "numbers"):
            c = Counter()
            for x in p[3:]:
                x, _, n = x.partition("*")
                a, b = x.split(">")
                c[int(a, 16), int(b, 16)] += int(n or 1)
            want[p[0]] = c
    if (d / f"{t}.shared.txt").exists():
        same = set(re.findall(r"(?m)^(func_\w+) func_\w+$", (d / f"{t}.shared.txt").read_text()))
    return want, same


def fits(ours, words, place):
    """Whether our function gives File 2's very instructions, and means what the names in it mean elsewhere."""
    g = S.solve(ours[0], ours[1], words, 0x2510F0)
    return g is not None and all(isinstance(n, tuple) or (int(n.split("_")[-1], 16) if n.startswith("F2_") else place.get(n, min(v))) in v for n, v in g.items())


def one(args):
    src, f2 = args
    return src, f2, compiled(src.read_text(), src.stem, f2)


NUM = re.compile(r"(?<![\w.])(~?)(0x[0-9A-Fa-f]+|\d+\.\d*f|\d+)(?![\w.])")


def value(tok):
    return struct.unpack("<I", struct.pack("<f", float(tok[:-1])))[0] if tok.endswith("f") and "." in tok else int(tok, 0)


def write(v, like):
    if "." in like:
        return f"{struct.unpack('<f', struct.pack('<I', v & 0xFFFFFFFF))[0]!r}f"
    return f"0x{v:X}" if like.startswith("0x") else str(v)


def fix(path, n, want, have):
    """Tries to make the differences the original's. True when it did."""
    text = path.read_text()
    m = re.search(rf"(?m)^[A-Za-z][^;{{}}]*\b{n}\([^;{{}}]*\) \{{\n", text)
    if not m:
        return False
    end = text.index("\n}", m.end())
    body = text[m.end():end]
    miss = want - have
    cand = set()
    for a, b in miss:
        cand |= {(a << 16, b << 16), (~(a << 16 | 0xFFFF) & 0xFFFFFFFF, ~(b << 16 | 0xFFFF) & 0xFFFFFFFF), (a, b), (S.s16(a), S.s16(b)), (a - 1, b - 1), (~a & 0xFFFF, ~b & 0xFFFF)}
    spots = []
    for q in NUM.finditer(body):
        if body.rfind("GAME(", 0, q.start()) > body.rfind(")", 0, q.start()):
            continue
        for x, y in cand:
            if x >= 0 and y >= 0 and value(q[2]) == x:
                spots.append((q.start(2), q.end(2), write(y, q[2])))
    if not spots or len(spots) > 12:
        return False
    old = compiled(text, path.stem, False).get(n)
    tries = [spots] + [c for k in range(1, min(4, len(spots))) for c in itertools.combinations(spots, k)] + list(itertools.combinations(spots, len(spots) - 1))
    for c in tries[:60]:
        if len({s for s, *_ in c}) != len(c):
            continue
        new = body
        for s, e, y in sorted(c, reverse=True):
            new = new[:s] + f"GAME({new[s:e]}, {y})" + new[e:]
        whole = text[:m.end()] + new + text[end:]
        got = compiled(whole, path.stem, True)
        if isinstance(got, dict) and n in got and differences(old, got[n]) == want:
            path.write_text(whole)
            print("  fixed", n, path.name, *(f"{body[s:e]}->{y}" for s, e, y in c), flush=True)
            return True
    return False


def main():
    args = [a for a in sys.argv[1:] if a[0] != "-"]
    for t in args or ("main", "submain", "demo", "game", "single", "netaq"):
        want, same = wanted(t)
        srcs = sorted((ROOT / "src" / S.E1 / t).rglob("*.c"))
        with ThreadPoolExecutor() as ex:
            res = list(ex.map(one, [(s, g) for s in srcs for g in (False, True)]))
        got = {(s, g): r for s, g, r in res}
        use, bad, count = [], [], Counter()
        two = {f[0]: f[2] for f in S.functions(S.E2, t)}
        p = ROOT / "config" / S.E2 / f"{t}.tested.txt"              # (tools/dev/f2tested.py ran them)
        tested = dict(re.findall(r"(?m)^(func_\w+) func_\w+ (right|wrong)", p.read_text())) if p.exists() else {}
        pair = dict(re.findall(r"(?m)^(func_\w+) (func_\w+)", (ROOT / "config" / S.E2 / f"{t}.map.txt").read_text()))
        place = {}
        for o in {"main", "submain", t}:
            for k in ("map", "shared"):
                p = ROOT / "config" / S.E2 / f"{o}.{k}.txt"
                for x, y in re.findall(r"(?m)^(\w+) (?:= 0x|func_)([0-9A-F]{8})", p.read_text() if p.exists() else ""):
                    place[x] = int(y, 16)
        for s in srcs:
            a, b = got[s, False], got[s, True]
            if isinstance(a, str) or isinstance(b, str):
                print("doesn't compile:", s.name, a if isinstance(a, str) else b)
                continue
            for n in a:
                if n in same:
                    count["byte-identical"] += 1
                elif n in b and n in pair and fits(b[n], two.get(pair[n], ()), place):
                    use.append(n)               # (its NON_MATCHING text gives File 2's very instructions)
                    count["exact"] += 1
                elif tested.get(n) == "wrong":
                    count["wrong in the test"] += 1
                elif tested.get(n) == "right" and n in b:
                    use.append(n)
                    count["right in the test"] += 1
                elif n not in want or n not in b:
                    count["changed or gone in File 2"] += 1
                else:
                    d = differences(a[n], b[n])
                    if d == want[n]:
                        use.append(n)
                        count["right"] += 1
                    elif "--fix" in sys.argv and d is not None and fix(s, n, want[n], d):
                        use.append(n)
                        count["fixed"] += 1
                    else:
                        count["other numbers"] += 1
                        bad.append((n, s.name, want[n], d))
        (ROOT / "config" / S.E2 / f"{t}.use.txt").write_text("# Made by tools/f2use.py: functions that aren't byte-identical, but right for File 2 too\n" + "\n".join(sorted(use)) + "\n")
        print(t, dict(count), flush=True)
        if "-v" in sys.argv:
            for n, f, w, d in bad:
                p = lambda c: "another shape" if c is None else " ".join(f"{a:X}>{b:X}" + (f"*{k}" if k > 1 else "") for (a, b), k in sorted(c.items()))
                print("  ", n, f, "missing:", p(w - d) if d is not None else p(w), "too many:", p(d - w) if d is not None else p(d))


if __name__ == "__main__":
    main()
