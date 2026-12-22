#!/usr/bin/env python3
"""A disassembler for the PS2's vector units' micro code (upper | lower pairs), for reading a program
before writing it natively. Prints to stdout only: its output is game code, keep it out of the repo.

  vudis.py <elf> <address of a DMA packet with MPG codes>     (e.g. a VuProg's unk0, main/memory.c)
"""
import struct
import sys

BC = 'xyzw'
UP = {0x1C: 'mulq', 0x1D: 'maxi', 0x1E: 'muli', 0x1F: 'minii', 0x20: 'addq', 0x21: 'maddq', 0x22: 'addi', 0x23: 'maddi',
      0x24: 'subq', 0x25: 'msubq', 0x26: 'subi', 0x27: 'msubi', 0x28: 'add', 0x29: 'madd', 0x2A: 'mul', 0x2B: 'max',
      0x2C: 'sub', 0x2D: 'msub', 0x2E: 'opmsub', 0x2F: 'mini'}
UPBC = ['add', 'sub', 'madd', 'msub', 'max', 'mini', 'mul']
UPX = {0x10: 'itof0', 0x11: 'itof4', 0x12: 'itof12', 0x13: 'itof15', 0x14: 'ftoi0', 0x15: 'ftoi4', 0x16: 'ftoi12',
       0x17: 'ftoi15', 0x1D: 'abs'}
UPA = {0x1C: 'mulaq', 0x1E: 'mulai', 0x20: 'addaq', 0x21: 'maddaq', 0x22: 'addai', 0x23: 'maddai', 0x24: 'subaq',
       0x25: 'msubaq', 0x26: 'subai', 0x27: 'msubai', 0x28: 'adda', 0x29: 'madda', 0x2A: 'mula', 0x2C: 'suba',
       0x2D: 'msuba', 0x2E: 'opmula'}


def dest(w):
    return ''.join(c for i, c in enumerate(BC) if w >> (24 - i) & 1)


def upper(w):
    d, ft, fs, fd, op = dest(w), w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    if op < 0x1C:
        n, b = UPBC[op >> 2], BC[op & 3]
        return f'{n}{b}.{d} vf{fd:02d}, vf{fs:02d}, vf{ft:02d}{b}'
    if op in UP:
        n = UP[op]
        if n[-1] in 'qi' and n not in ('mini',):
            return f'{n}.{d} vf{fd:02d}, vf{fs:02d}, {n[-1].upper()}'
        return f'{n}.{d} vf{fd:02d}, vf{fs:02d}, vf{ft:02d}'
    if op < 0x3C:
        return f'?upper {w:08x}'
    x = fd << 2 | op & 3
    if x < 0x10 or 0x18 <= x < 0x1C:
        n, b = UPBC[x >> 2], BC[x & 3]
        return f'{n}a{b}.{d} ACC, vf{fs:02d}, vf{ft:02d}{b}'
    if x in UPX:
        return f'{UPX[x]}.{d} vf{ft:02d}, vf{fs:02d}'
    if x == 0x1F:
        return f'clipw.xyz vf{fs:02d}, vf{ft:02d}w'
    if x == 0x2F:
        return 'nop'
    if x in UPA:
        n = UPA[x]
        return f'{n}.{d} ACC, vf{fs:02d}, ' + (n[-1].upper() if n[-1] in 'qi' else f'vf{ft:02d}')
    return f'?upper {w:08x}'


BR = {0x20: 'b', 0x21: 'bal', 0x28: 'ibeq', 0x29: 'ibne', 0x2C: 'ibltz', 0x2D: 'ibgtz', 0x2E: 'iblez', 0x2F: 'ibgez'}
FC = {0x10: 'fceq', 0x11: 'fcset', 0x12: 'fcand', 0x13: 'fcor'}
FSM = {0x14: 'fseq', 0x15: 'fsset', 0x16: 'fsand', 0x17: 'fsor'}
FM = {0x18: 'fmeq', 0x1A: 'fmand', 0x1B: 'fmor'}
EFU = {0x70: 'esadd', 0x71: 'ersadd', 0x72: 'eleng', 0x73: 'erleng', 0x74: 'eatanxy', 0x75: 'eatanxz', 0x76: 'esum'}
EFS = {0x78: 'esqrt', 0x79: 'ersqrt', 0x7A: 'ercpr', 0x7C: 'esin', 0x7D: 'eatan', 0x7E: 'eexp'}


def lower(w, pc):
    op, d = w >> 25, dest(w)
    t, s, i = w >> 16 & 31, w >> 11 & 31, w & 0x7FF
    i = i - 0x800 if i & 0x400 else i
    if op == 0:
        return f'lq.{d} vf{t:02d}, {i}(vi{s:02d})'
    if op == 1:
        return f'sq.{d} vf{s:02d}, {i}(vi{t:02d})'
    if op in (4, 5):
        return f'{"ilw" if op == 4 else "isw"}.{d} vi{t:02d}, {i}(vi{s:02d})'
    if op in (8, 9):
        return f'{"iaddiu" if op == 8 else "isubiu"} vi{t:02d}, vi{s:02d}, {(w >> 10 & 0x7800) | w & 0x7FF:#x}'
    if op in FC:
        return f'{FC[op]} vi01, {w & 0xFFFFFF:#x}'
    if op in FSM:
        return f'{FSM[op]} vi{t:02d}, {(w >> 10 & 0x800) | w & 0x7FF:#x}'
    if op in FM:
        return f'{FM[op]} vi{t:02d}, vi{s:02d}'
    if op == 0x1C:
        return f'fcget vi{t:02d}'
    if op in BR:
        n, to = BR[op], pc + 1 + i
        if op == 0x20:
            return f'b L{to}'
        if op == 0x21:
            return f'bal vi{t:02d}, L{to}'
        if op < 0x2C:
            return f'{n} vi{t:02d}, vi{s:02d}, L{to}'
        return f'{n} vi{s:02d}, L{to}'
    if op == 0x24:
        return f'jr vi{s:02d}'
    if op == 0x25:
        return f'jalr vi{t:02d}, vi{s:02d}'
    if op != 0x40:
        return f'?lower {w:08x}'
    f, fd = w & 63, w >> 6 & 31
    if f in (0x30, 0x31, 0x34, 0x35):
        n = {0x30: 'iadd', 0x31: 'isub', 0x34: 'iand', 0x35: 'ior'}[f]
        return f'{n} vi{fd:02d}, vi{s:02d}, vi{t:02d}'
    if f == 0x32:
        return f'iaddi vi{t:02d}, vi{s:02d}, {fd - 32 if fd & 16 else fd}'
    if f < 0x3C:
        return f'?lower {w:08x}'
    x = fd << 2 | f & 3
    fsf, ftf = BC[w >> 21 & 3], BC[w >> 23 & 3]
    if x in (0x30, 0x31):
        if not d:
            return 'nop'
        return f'{"move" if x == 0x30 else "mr32"}.{d} vf{t:02d}, vf{s:02d}'
    if x == 0x34:
        return f'lqi.{d} vf{t:02d}, (vi{s:02d}++)'
    if x == 0x35:
        return f'sqi.{d} vf{s:02d}, (vi{t:02d}++)'
    if x == 0x36:
        return f'lqd.{d} vf{t:02d}, (--vi{s:02d})'
    if x == 0x37:
        return f'sqd.{d} vf{s:02d}, (--vi{t:02d})'
    if x in (0x38, 0x3A):
        return f'{"div" if x == 0x38 else "rsqrt"} Q, vf{s:02d}{fsf}, vf{t:02d}{ftf}'
    if x == 0x39:
        return f'sqrt Q, vf{t:02d}{ftf}'
    if x == 0x3B:
        return 'waitq'
    if x == 0x3C:
        return f'mtir vi{t:02d}, vf{s:02d}{fsf}'
    if x == 0x3D:
        return f'mfir.{d} vf{t:02d}, vi{s:02d}'
    if x in (0x3E, 0x3F):
        return f'{"ilwr" if x == 0x3E else "iswr"}.{d} vi{t:02d}, (vi{s:02d})'
    if x in (0x40, 0x41):
        return f'{"rnext" if x == 0x40 else "rget"}.{d} vf{t:02d}, R'
    if x in (0x42, 0x43):
        return f'{"rinit" if x == 0x42 else "rxor"} R, vf{s:02d}{fsf}'
    if x == 0x64:
        return f'mfp.{d} vf{t:02d}, P'
    if x in (0x68, 0x69):
        return f'{"xtop" if x == 0x68 else "xitop"} vi{t:02d}'
    if x == 0x6C:
        return f'xgkick vi{s:02d}'
    if x in EFU:
        return f'{EFU[x]} P, vf{s:02d}'
    if x in EFS:
        return f'{EFS[x]} P, vf{s:02d}{fsf}'
    if x == 0x7B:
        return 'waitp'
    return f'?lower {w:08x}'


def elf_reader(path):
    d = open(path, 'rb').read()
    ph, n = struct.unpack_from('<I', d, 0x1C)[0], struct.unpack_from('<H', d, 0x2C)[0]
    segs = [struct.unpack_from('<8I', d, ph + i * 32) for i in range(n)]

    def read(a, size):
        for s in segs:
            if s[2] <= a and a + size <= s[2] + s[4]:
                return d[s[1] + a - s[2]:s[1] + a - s[2] + size]
        raise SystemExit(f'{a:#x} is not in the file')
    return read


def program(read, addr):
    """The micro memory (list of (lower, upper)) a DMA packet's MPG codes fill."""
    tag = struct.unpack('<4I', read(addr, 16))
    words = list(tag[2:]) + list(struct.unpack(f'<{(tag[0] & 0xFFFF) * 4}I', read(addr + 16, (tag[0] & 0xFFFF) * 16)))
    mem, i = {}, 0
    while i < len(words):
        w = words[i]
        i += 1
        if w >> 24 & 0x7F == 0x4A:
            at = w & 0xFFFF
            for _ in range((w >> 16 & 0xFF) or 256):
                mem[at] = (words[i], words[i + 1])
                at += 1
                i += 2
    return mem


def listing(mem):
    out, targets = [], set()
    for pc in sorted(mem):
        lo, up = mem[pc]
        u = upper(up)
        flags = ''.join(c for c, b in zip('EMDT', (30, 29, 28, 27)) if up >> b & 1)
        if up >> 31 & 1:
            low = f'loi {struct.unpack("<f", struct.pack("<I", lo))[0]:g} ({lo:08x})'
        else:
            low = lower(lo, pc)
        if ' L' in low:
            targets.add(int(low.rsplit('L', 1)[1]))
        out.append((pc, u + (f' [{flags}]' if flags else ''), low))
    return [(f'L{pc}:\n' if pc in targets else '') + f'{pc:4d}  {u:42s} {lo}' for pc, u, lo in out]


if __name__ == '__main__':
    read = elf_reader(sys.argv[1])
    print('\n'.join(listing(program(read, int(sys.argv[2], 16)))))
