#!/usr/bin/env python3
"""Flag words whose bits have another order in File 2: python -I tools/dev/f2bits.py 0xBA0:0xBB8 [...]   (File 1's offset : File 2's)
Reads every pair of functions, in what they have alike, (tools/f2map.py) for the constants tested in and written to that word, and prints which mask became which."""
import re
import sys
from collections import Counter, defaultdict
from difflib import SequenceMatcher
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import f2map as M
import share as S


def masks(w, off):
    """{index of the constant's instruction: mask} for a word loaded from (or its byte / half in) off"""
    val, lui, out = {}, {}, {}
    for i, x in enumerate(w):
        op, rs, rt, rd, imm = x >> 26, x >> 21 & 31, x >> 16 & 31, x >> 11 & 31, x & 0xFFFF
        if op == 0x23:
            val[rt] = imm == off; lui.pop(rt, None)
        elif op in (0xC, 0xD) and val.get(rs):
            out[i] = imm; val[rt] = op == 0xD
        elif op == 0xD and rs in lui:
            lui[rt] = (lui[rs][0], lui[rs][1] | imm); val[rt] = False
        elif op == 0xF:
            lui[rt] = (i, imm << 16); val[rt] = False
        elif op == 9 and rs == 0:
            lui[rt] = (i, S.s16(imm) & 0xFFFFFFFF); val[rt] = False
        elif op == 9 and rs in lui:
            lui[rt] = (lui[rs][0], (lui[rs][1] + S.s16(imm)) & 0xFFFFFFFF); val[rt] = False
        elif op == 0 and x & 63 in (0x24, 0x25):
            for a, b in ((rs, rt), (rt, rs)):
                if val.get(a) and b in lui:
                    m = lui[b][1]
                    out[lui[b][0]] = ~m & 0xFFFFFFFF if bin(m).count("1") > 16 else m
            val[rd] = val.get(rs) or val.get(rt)
    return out


def main():
    n1, n2 = M.names_of(S.E1), M.names_of(S.E2)
    load = {}
    for spec in sys.argv[1:]:
        o1, o2 = (int(x, 16) for x in spec.split(":"))
        seen = defaultdict(Counter)
        for t in ("main", "submain", "game", "single", "netaq"):
            if t not in load:
                load[t] = ({f[0]: f for f in M.load(S.E1, t, n1)}, {f[0]: f for f in M.load(S.E2, t, n2)},
                           re.findall(r"(?m)^(func_\w+) (func_\w+) (?:same|numbers|changed)", (S.ROOT / "config" / S.E2 / f"{t}.map.txt").read_text()))
            f1, f2, pairs = load[t]
            for a, b in pairs:
                x, y = masks(f1[a][2], o1), masks(f2[b][2], o2)
                if not x or not y:
                    continue
                p, q = S.loose(f1[a][2]), S.loose(f2[b][2])
                for u, v, n in [(0, 0, len(p))] if p == q else SequenceMatcher(None, p, q, autojunk=False).get_matching_blocks():
                    for i in range(n):
                        if n > 3 and u + i in x and v + i in y:
                            seen[x[u + i]][y[v + i]] += 1
        print(spec)
        bits = {}
        for m, c in sorted(seen.items()):
            print(f"  {m:X} ->", ", ".join(f"{k:X} ({n})" for k, n in c.most_common()))


if __name__ == "__main__":
    main()
