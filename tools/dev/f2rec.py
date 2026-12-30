#!/usr/bin/env python3
"""How a record at a fixed address moved: python -I tools/dev/f2rec.py [name...]. For each offset that File 1's C uses in it, File 2's address (minus the most
common one) and in how many functions. Without names: those that come out with more than one address."""
import sys
from collections import Counter, defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import share as S

seen = defaultdict(lambda: defaultdict(Counter))
for t in ("main", "submain", "demo", "game", "single", "netaq"):
    f2, ours = S.functions(S.E2, t), S.objects(t)
    by2 = defaultdict(list)
    for i, f in enumerate(f2): by2[S.loose(f[2])].append(i)
    for n, (w, rel, _) in ours.items():
        r = by2.get(S.loose(w), ())
        if len(r) != 1: continue
        w2 = f2[r[0]][2]
        if any(i not in rel and w[i] != w2[i] and w[i] >> 26 in (0, 1, 0x11, 0x12) for i in range(len(w))): continue
        hi = {}
        for i in sorted(rel):
            k, name, _ = rel[i]
            if isinstance(name, tuple): continue
            if k == S.HI16: hi[name] = (w[i], w2[i])
            elif k == S.LO16 and name in hi:
                a, b = hi[name]; off = ((a & 0xffff) << 16) + S.s16(w[i]); seen[name][off][((b & 0xffff) << 16) + S.s16(w2[i])] += 1
            elif k == S.GPREL: seen[name][S.s16(w[i])][0x2510F0 + S.s16(w2[i])] += 1
want = sys.argv[1:]
for name, offs in sorted(seen.items(), key=lambda x: -sum(sum(c.values()) for c in x[1].values())):
    d = Counter()
    for o, c in offs.items():
        for a, k in c.items(): d[a - o] += k
    if want and name not in want or not want and (len(d) < 2 or sum(d.values()) < 6): continue
    base = offs[0].most_common(1)[0][0] if 0 in offs else d.most_common(1)[0][0]
    print('%s -> %X:' % (name, base), ' '.join('%x%s(%s)' % (o, '' if c.most_common(1)[0][0] == base + o else '->%x' % (c.most_common(1)[0][0] - base), ','.join(str(k) for _, k in c.most_common(3))) for o, c in sorted(offs.items()))[:1500 if want else 330])
