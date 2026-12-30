#!/usr/bin/env python3
"""Writes GAME(File 1's, File 2's) into the C where a function differs between the games only in numbers: python -I tools/dev/f2num.py game [func...]
A change stays only when the function then compiles to File 2's instructions (File 1's can't change: GAME() gives it the old number; build.py f1 checks)."""
import itertools
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build as B
import share as S

NUM = re.compile(r"(?<![\w.])(~?)(0x[0-9A-Fa-f]+|\d+\.\d+f|\d+)(?![\w.])")


def value(tok):
    return struct.unpack("<I", struct.pack("<f", float(tok[:-1])))[0] if tok.endswith("f") and "." in tok else int(tok, 0)


def write(v, like):
    if "." in like:
        f = struct.unpack("<f", struct.pack("<I", v))[0]
        return f"{f!r}f"
    return f"0x{v:X}" if like.startswith("0x") else str(v)


def compile_one(text, stem):
    d = S.ROOT / "build" / "f2num"
    d.mkdir(parents=True, exist_ok=True)
    src, obj = d / f"{stem}.c", d / f"{stem}.o"
    src.write_text(B.moved(text))
    c, cc = S.V["f2"]["compiler"], S.ROOT / "tools/compilers"
    r = subprocess.run([str(cc / "wibo"), str(cc / c["cc"] / "mwccps2.exe"), "-c", *c["flags"].split(), "-nostdinc", "-Iinclude", "-DVERSION_F2", "-o", str(obj),
                        str(src.relative_to(S.ROOT))], cwd=S.ROOT, env=dict(os.environ, MWCIncludes="."), capture_output=True)
    return S.functions_of(obj) if r.returncode == 0 else {}


def main():
    t, only = sys.argv[1], set(sys.argv[2:])
    f2, ours = S.functions(S.E2, t), S.objects(t)
    by2 = defaultdict(list)
    for i, f in enumerate(f2):
        by2[S.loose(f[2])].append(i)
    done = 0
    for n, (w, rel, obj) in sorted(ours.items()):
        r = by2.get(S.loose(w), ())
        if only and n not in only or len(r) != 1 or S.solve(w, rel, f2[r[0]][2], 0x2510F0) is not None:
            continue
        w2 = f2[r[0]][2]
        path = S.ROOT / "src" / S.E1 / t / (obj.split(".")[0] + ".c")
        text = path.read_text()
        m = re.search(rf"(?m)^[A-Za-z][^;{{}}]*\b{n}\([^;{{}}]*\) \{{\n", text)
        if not m:
            continue
        end = text.index("\n}", m.end())
        body = text[m.end():end]
        # each differing number, and what it may be in the C
        want = {}
        for i, (a, b) in enumerate(zip(w, w2)):
            if i in rel or a == b:
                continue
            x, y, op = a & 0xFFFF, b & 0xFFFF, a >> 26
            if op == 0xF:                           # lui: a number's upper half (a float, a flag, or the inverse of one)
                want.setdefault((x << 16, y << 16), None)
                want.setdefault((~(x << 16 | 0xFFFF) & 0xFFFFFFFF, ~(y << 16 | 0xFFFF) & 0xFFFFFFFF), None)
            elif op in (9, 0x19, 0xA, 0xB):
                want.setdefault((S.s16(x), S.s16(y)), None)
                if op in (0xA, 0xB):                # (x <= 4 is x < 5)
                    want.setdefault((S.s16(x) - 1, S.s16(y) - 1), None)
            elif op in (0xC, 0xD):
                want.setdefault((x, y), None)
                want.setdefault((~x & 0xFFFF, ~y & 0xFFFF), None)
        spots = []
        for q in NUM.finditer(body):
            if body.rfind("GAME(", 0, q.start()) > body.rfind(")", 0, q.start()):
                continue
            for x, y in want:
                if x >= 0 and y >= 0 and value(q.group(2)) == x:
                    spots.append((q.start(2), q.end(2), write(y, q.group(2))))
        if not spots or len(spots) > 14:
            continue
        # all of them, then fewer, then the few first
        tries = [spots] + [c for k in range(1, min(4, len(spots))) for c in itertools.combinations(spots, k)] + [c for c in itertools.combinations(spots, len(spots) - 1)]
        for c in tries[:120]:
            new = body
            if len({s for s, *_ in c}) != len(c):
                continue
            for s, e, y in sorted(c, reverse=True):
                new = new[:s] + f"GAME({new[s:e]}, {y})" + new[e:]
            whole = text[:m.end()] + new + text[end:]
            got = compile_one(whole, path.stem).get(n)
            if got and S.solve(got[0], got[1], w2, 0x2510F0) is not None:
                path.write_text(whole)
                done += 1
                print("ok ", n, path.name, *(f"{body[s:e]}->{y}" for s, e, y in c), flush=True)
                break
        else:
            print("-- ", n, path.name, len(spots), "places", flush=True)
    print(done, "functions")


if __name__ == "__main__":
    main()
