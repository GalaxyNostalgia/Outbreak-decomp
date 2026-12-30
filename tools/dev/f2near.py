#!/usr/bin/env python3
"""File 1's functions that File 2 has in another form: python -I tools/dev/f2near.py game [--func func_X]. Which one it is comes from who calls it (the addresses share.py found) or from
its place between two known ones; how alike they are from their instructions. m: the C matches File 1, w: written, not matching. With --func: the lines that differ."""
import re
import sys
from difflib import SequenceMatcher
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import share as S

t = sys.argv[1]
only = sys.argv[sys.argv.index("--func") + 1] if "--func" in sys.argv else None
f1, f2, ours = S.functions(S.E1, t), S.functions(S.E2, t), S.objects(t)
src = {}
for p in sorted((S.ROOT / "src" / S.E1 / t).glob("*.c")):
    for n in re.findall(r"(?m)^[A-Za-z][^;{}=]*\b(func_[0-9A-F]+)\([^;{}]*\) \{", p.read_text()): src[n] = p.name
good, known = {}, {}
for l in (S.ROOT / "config" / S.E2 / f"{t}.shared.txt").read_text().splitlines():
    if m := re.fullmatch(r"(\w+) (\w+)", l): good[m[1]] = m[2]
    elif m := re.fullmatch(r"(func_\w+) = 0x(\w+)", l): known[m[1]] = int(m[2], 16)
i1, i2 = {f[0]: i for i, f in enumerate(f1)}, {f[0]: i for i, f in enumerate(f2)}
at2 = {f[1]: i for i, f in enumerate(f2)}
pair = {i1[a]: i2[b] for a, b in good.items() if a in i1 and b in i2}
taken = set(pair.values())
def like(a, b):
    x, y = S.loose(a), S.loose(b)
    return SequenceMatcher(None, x, y, autojunk=False).ratio()
out = []
order = sorted(pair)
import bisect
for i, (n, a, w) in enumerate(f1):
    if i in pair or n not in src and not only: continue
    c = {at2[known[n]]: "caller"} if known.get(n) in at2 else {}
    if not c:
        k = bisect.bisect(order, i)
        if 0 < k < len(order):
            lo, hi = pair[order[k - 1]], pair[order[k]]
            if lo < hi < lo + 40: c = {j: "place" for j in range(lo + 1, hi) if j not in taken}
    r = max(((like(w, f2[j][2]), j, how) for j, how in c.items()), default=None)
    if r and r[0] > .5: out.append((r[0], n, f2[r[1]][0], len(w), len(f2[r[1]][2]), r[2], src.get(n, "-"), "m" if n in ours else "w"))
if only:
    r = next(x for x in out if x[1] == only); print(*r)
    def lines(elf, n):
        s = (S.ROOT / "asm" / elf / t / "text.s").read_text(); s = s[s.index(f"glabel {n}\n"):]; s = s[:s.index("endlabel")]
        return [re.sub(r"\s+", " ", re.sub(r"/\*.*?\*/", "", l)).strip() for l in s.splitlines()[1:]]
    import difflib
    names = {**{a: b for a, b in good.items()}, **{k: f"func_{v:08X}" for k, v in known.items()}}
    x = [re.sub(r"func_\w+", lambda m: names.get(m[0], m[0]), l) for l in lines(S.E1, only)]; y = lines(S.E2, r[2])
    lab = lambda l: re.sub(r"\.L[0-9A-F]+", ".L", l)
    print("\n".join(l for l in difflib.unified_diff([lab(l) for l in x], [lab(l) for l in y], lineterm="", n=2)))
else:
    out.sort(reverse=True)
    from collections import Counter
    print(len(out), "functions;", Counter(("%.1f" % (int(r[0] * 10) / 10), r[7]) for r in out))
    for r in out[:int(sys.argv[2]) if len(sys.argv) > 2 else 60]: print("%.3f %s %s %d %d %s %s %s" % r)
