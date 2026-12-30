#!/usr/bin/env python3
"""What moved between the games: python -I tools/dev/f2diff.py game [--func func_X]. Functions of File 1's C whose twin in File 2 differs only in numbers: which numbers
became which (fields of structures that moved show as pairs that many functions agree on)."""
import sys
from collections import Counter, defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import share as S

def pairs(t):
    f1, f2, ours = S.functions(S.E1, t), S.functions(S.E2, t), S.objects(t)
    by2 = defaultdict(list)
    for i, f in enumerate(f2): by2[S.loose(f[2])].append(i)
    for n, a, w in f1:
        if n not in ours: continue
        w = ours[n][0]
        r = by2.get(S.loose(w), ())
        if len(r) != 1: continue
        w2 = f2[r[0]][2]; rel = ours[n][1]
        d = [(i, w[i], w2[i]) for i in range(len(w)) if i not in rel and w[i] != w2[i]]
        if d: yield n, f2[r[0]][0], d

NAMES = {0x20: 'lb', 0x21: 'lh', 0x23: 'lw', 0x24: 'lbu', 0x25: 'lhu', 0x28: 'sb', 0x29: 'sh', 0x2B: 'sw', 0x31: 'lwc1', 0x39: 'swc1', 0x37: 'ld', 0x3F: 'sd', 9: 'addiu', 0x1E: 'lq', 0x1F: 'sq', 0xD: 'ori', 0xF: 'lui', 0xA: 'slti', 0xB: 'sltiu', 0xC: 'andi', 0x19: 'daddiu', 0x1A: 'ldl', 0x1B: 'ldr', 0x2C: 'sdl', 0x2D: 'sdr'}
def text(w): return '%s %x' % (NAMES.get(w >> 26, 'op%x' % (w >> 26)), w & 0xffff)
if __name__ == '__main__':
    t = sys.argv[1]; only = sys.argv[sys.argv.index('--func') + 1] if '--func' in sys.argv else None
    moved, whole, n = Counter(), Counter(), 0
    for a, b, d in pairs(t):
        if only:
            if a == only: print(a, b, *['%x: %s -> %s' % (i * 4, text(x), text(y)) for i, x, y in d], sep='\n  ')
            continue
        n += 1; k = tuple(sorted({(x & 0xffff, y & 0xffff) for _, x, y in d})); whole[k] += 1
        for p in {(x & 0xffff, y & 0xffff, 'mem' if x >> 26 >= 0x1A and x >> 26 != 0x1C else NAMES.get(x >> 26, 'op')) for _, x, y in d}: moved[p] += 1
    if not only:
        print(n, 'functions'); print('field or number, how many functions:')
        for (x, y, k), c in moved.most_common(70): print('  %-6s %4x -> %4x (%+x)  %d' % (k, x, y, y - x, c))
        print('the only difference in so many functions:', [(['%x->%x' % p for p in k], c) for k, c in whole.most_common(12)])
