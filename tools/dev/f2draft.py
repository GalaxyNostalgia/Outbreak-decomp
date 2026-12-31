#!/usr/bin/env python3
"""Drafts of functions that only File 2 has (or that changed too much), in File 1's names.

    python3 -I tools/dev/f2draft.py main out.c [--sig "s32 func_001C2E20(HddWork *w)"] 001C2A50 001C2E20 001C3000-001C3800 ...

m2c gets File 2's headers and prototypes (what Outbreak-PC's tools/gen_f2src.py wrote into build/difftest/f2 or its own build/f2/gen), so the drafts have the structs' fields.
Two rounds: what the first one takes and returns is the prototype in the second. Names come back as File 1's where the maps know one, else as F2_func_X / F2_D_X. A range takes
the functions in it that have no C yet (--all: every one). --sig: File 2's names, no F2_. --keep: File 2's own names in the output.
Read every draft against the asm, then tools/dev/session/f2one.sh.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/dev")]
import autodraft as A  # noqa: E402
import draft  # noqa: E402

A.GP = 0x2510F0
E2 = "SLPM_656.92"
CFG = ROOT / "config" / E2


def maps(t):
    """{File 2's name: File 1's}, {File 1's: File 2's}; the overlay's own first"""
    back, to = {}, {}
    declared = set(re.findall(r"\b(?:func|D)_[0-9A-F]{8}\b", "".join(h.read_text() for h in (ROOT / "include").glob("*.h"))))
    # (the title and the game stand at the same addresses: never the one's names in the other)
    more = {"demo": (), "game": ("single", "netaq"), "single": ("game",), "netaq": ("game",)}.get(t, ("game", "single"))
    for o in dict.fromkeys((t, "main", "submain", *more)):
        for k in ("shared", "map"):
            p = CFG / f"{o}.{k}.txt"
            for l in p.read_text().splitlines() if p.exists() else ():
                if l.startswith("F2_"):
                    continue
                if m := re.match(r"(\w+) (?:= 0x|func_)([0-9A-F]{8})", l):
                    n = f"{'D' if ' = ' in l else 'func'}_{m[2]}"
                    if o not in (t, "main", "submain") and int(m[2], 16) < 0x543000 and m[1] not in declared:
                        continue
                    if n not in back or back[n] not in declared and m[1] in declared: back[n] = m[1]      # (two of File 1's for one: a header's)
                    to.setdefault(m[1], n)
    return back, to


def generated(t):
    """The generated sources: the port's build of File 2, or difftest's."""
    for p in (Path(os.environ.get("OUTBREAK_PC", ROOT.parent / "outbreak-pc")) / "build/f2/gen", ROOT / "build/difftest/f2"):
        if (p / "include" / t).exists():
            return p
    sys.exit("no generated sources: build outbreak-pc for f2 first")


LOADS = {"lb": "s8", "lbu": "u8", "lh": "s16", "lhu": "u16", "lw": "s32", "lwc1": "f32", "sb": "u8", "sh": "u16", "sw": "s32", "swc1": "f32", "ld": "s64", "sd": "s64", "lq": "u128", "sq": "u128"}
SIZE = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8, "u128": 16}


def infer(bodies, known):
    """{symbol: "s32 X" or "u16 X[]" or "u8 X[]"}: how the code reads the data nobody has declared"""
    seen = {}
    for b in bodies:
        base, derived, shift = {}, {}, {}
        for l in b.splitlines():
            m = re.match(r"\s*(\w[\w.]*)\s+(.*?)\s*$", l)
            if not m or l.strip().endswith(":"):
                continue
            op, arg = m[1], [x.strip() for x in m[2].split(",")]
            if op in LOADS and len(arg) == 2:
                if q := re.match(r"%(?:lo|gp_rel)\((D_[0-9A-F]{8})\)\((\$\w+)\)", arg[1]):
                    r = q[2]                                        # lw x, %lo(D)(reg): direct, or an index added to the lui
                    seen.setdefault(q[1], set()).add(("index" if r in derived and derived[r] == "hi" else "direct", op, 0, shift.get(r)))
                elif q := re.match(r"(-?0x[0-9A-F]+|-?\d+)\((\$\w+)\)", arg[1]):
                    r = q[2]
                    if r in base: seen.setdefault(base[r], set()).add(("base", op, int(q[1], 0), None))
                    elif r in derived and derived[r] != "hi": seen.setdefault(derived[r], set()).add(("index", op, int(q[1], 0), shift.get(r)))
                if op[0] == "l":
                    for d in (base, derived, shift): d.pop(arg[0], None)
                continue
            if not arg or not arg[0].startswith("$"):
                if op in ("jal", "jalr"):                               # an address passed on
                    for r in ("$a0", "$a1", "$a2", "$a3"):
                        if r in base: seen.setdefault(base[r], set()).add(("passed", "", 0, None))
                continue
            d = arg[0]
            new = None
            if op in ("addiu", "daddiu") and len(arg) == 3 and (q := re.match(r"%(?:lo|gp_rel)\((D_[0-9A-F]{8})\)", arg[2])):
                new = ("base", q[1]); seen.setdefault(q[1], set())
            elif op == "sll" and len(arg) == 3:
                new = ("shift", int(arg[2], 0))
            elif op == "addu" and len(arg) == 3:
                for x, y in ((arg[1], arg[2]), (arg[2], arg[1])):
                    if x in base: new = ("derived", base[x], shift.get(y, 0)); break
                    if x in derived: new = ("derived", derived[x], None); break
            elif op in ("daddu", "move") and len(arg) >= 2:
                if arg[1] in base: new = ("base", base[arg[1]])
            elif op == "lui" and "%hi" in m[2]:
                continue
            for k in (base, derived, shift): k.pop(d, None)
            if new:
                if new[0] == "base": base[d] = new[1]
                elif new[0] == "shift": shift[d] = new[1]
                else: derived[d] = new[1]; shift[d] = new[2]
    out = {}
    for n, uses in seen.items():
        if n in known: continue
        types = {LOADS[u[1]] for u in uses if u[1]}
        kinds = {u[0] for u in uses}
        w = {SIZE[t] for t in types}
        t = sorted(types, key=lambda x: (x[0] == "u") == any(u[1].startswith("s") and u[1] in ("sb", "sh") for u in uses))[0] if types else "u8"
        ld = {LOADS[u[1]] for u in uses if u[1].startswith("l")}
        if len(ld) == 1: t = ld.pop()
        if len(w) != 1 or "passed" in kinds or any(u[2] for u in uses) or t == "u128":
            out[n] = f"u8 {n}[]"
        elif kinds <= {"direct"}:
            out[n] = f"{t} {n}"
        elif all(u[3] is not None and 1 << u[3] == SIZE[t] for u in uses if u[0] == "index") and "base" not in kinds:
            out[n] = f"{t} {n}[]"
        else:
            out[n] = f"u8 {n}[]"
    return out


def loops(c):
    """loop_N: if (x) { ...; goto loop_N; }  is a while"""
    for _ in range(60):
        for m in re.finditer(r"(?m)^(loop_\d+):\n( *)if \((.*)\) \{\n", c):
            n, ind = m[1], m[2]
            e = c.find(f"\n{ind}}}", m.end() - 1)
            if c[e:e + len(ind) + 3] != f"\n{ind}}}\n": continue           # (an else follows)
            if e < 0 or len(re.findall(rf"\b{n}\b", c)) != 2 or not c[:e].endswith(f"goto {n};"):
                continue
            c = c[:m.start()] + f"{ind}while ({m[3]}) {{\n" + c[m.end():e].rsplit("\n", 1)[0] + c[e:]
            break
        else:
            return c
    return c


def split_args(t):
    """the arguments of t = "a, b(c, d), e) ...": [a, b(c, d), e], where the ) is"""
    out, d, i, a = [], 0, 0, 0
    while True:
        if i >= len(t): return out + [t[a:].strip()], i - 1          # (never closed: "brackets" says f2auto)
        ch = t[i]
        if ch in "([{": d += 1
        elif ch in ")]}":
            if d == 0: return out + [t[a:i].strip()], i
            d -= 1
        elif ch == "," and d == 0: out.append(t[a:i].strip()); a = i + 1
        i += 1


def switches(c):
    """m2c gives up on some: `switch (x);` and the cases as labels in the open. A list of gotos"""
    m = re.findall(r"(?m)^( *)switch \((.*)\);\n", c)
    if len(m) != 1: return c
    depth, inside, L = 0, [], c.split("\n")
    marks = []
    for i, l in enumerate(L):
        if q := re.match(r"\s*(case (-?\w+)|default):;?$", l):
            if not inside: marks.append((i, q[2]))
        depth += l.count("{") - l.count("}")
        if re.match(r"\s*switch \(.*\) \{", l): inside.append(depth)
        while inside and depth < inside[-1]: inside.pop()
    if not marks: return c
    for i, v in marks: L[i] = f"on_{v.replace('-', 'm') if v else 'default'}:;"
    ind, x = m[0]
    go = f"{ind}switch ({x}) {{\n" + "".join(f"{ind}{f'case {v}' if v else 'default'}:\n{ind}    goto on_{v.replace('-', 'm') if v else 'default'};\n" for _, v in marks) + f"{ind}}}\n"
    return "\n".join(L).replace(f"{ind}switch ({x});\n", go, 1)


def odd_switch(c):
    """a case that stands outside its switch, or twice in it"""
    at = []
    for l in re.sub(r"/\*.*?\*/|//[^\n]*", "", c, flags=re.S).splitlines():
        s = l.strip()
        if m := re.match(r"(case [^:]+|default):", s):
            sw = next((x for x in reversed(at) if x is not None), None)
            if sw is None or m[1] in sw: return True
            sw.add(m[1])
        for ch in re.sub(r"'.'|\"[^\"]*\"", "", s):
            if ch == "{": at.append(set() if "switch (" in s else None)
            elif ch == "}" and at: at.pop()
        if "switch (" in s and not s.endswith("{"): return True
        if (m := re.search(r"switch \((\w+)\)", s)) and re.search(rf"\*{m[1]};", c): return True
    return False


def goto_switch(c):
    """m2c's switches of --gotos-only (labels anywhere) as C"""
    fs = {}
    for m in re.finditer(r"(?m)^\s*(case [^:]+|default):(?:\s*/\* switch (\d+)[^\n]*)?[ \t]*$", c): fs.setdefault(m[2], []).append(m[1])
    lab = lambda k, x: f"sw{k}_{re.sub(r'[^0-9A-Za-z]+', '_', x.replace('case ', ''))}"
    c = re.sub(r"(?m)^(\s*)switch \((.*?)\);(?:\s*/\* switch (\d+))?[^\n]*$", lambda m: f"{m[1]}switch ({m[2]}) {{\n" + "".join(f"{m[1]}{x}: goto {lab(m[3], x)};\n" for x in fs.get(m[3], [])) + f"{m[1]}}}", c)
    return re.sub(r"(?m)^\s*(case [^:]+|default):(?:\s*/\* switch (\d+)[^\n]*)?[ \t]*$", lambda m: f"{lab(m[2], m[1])}:;", c)


def m2c_fields(c):
    c = re.sub(r"&D_([0-9A-F]{4})\b", r"0x\1", c)                       # (a number that splat took for an address)
    return extends(fields_(c))          # (before autodraft's own rules, which don't count brackets)


def fields_(c):
    """M2C_FIELD(x, T *, o): FIELD(x, T, o), whatever x is"""
    while (i := c.rfind("M2C_FIELD(")) >= 0:
        (x, t, o), e = split_args(c[i + 10:])
        t = re.sub(r"M2C_UNK(8|16|32|64)\b", r"s\1", t).replace("M2C_UNK", "s16").rstrip()
        c = c[:i] + f"FIELD({x}, {t[:-1].rstrip()}, {o})" + c[i + 10 + e + 1:]
    return c


# what the C library's and the like look like, where only their names are known
LIBC = {"memset": "void *memset(void *p, s32 c, u32 n);", "memcpy": "void *memcpy(void *d, const void *s, u32 n);", "strcpy": "char *strcpy(char *d, const char *s);", "strcat": "char *strcat(char *d, const char *s);",
        "strlen": "u32 strlen(const char *s);", "strcmp": "s32 strcmp(const char *a, const char *b);", "strncpy": "char *strncpy(char *d, const char *s, u32 n);", "strstr": "char *strstr(const char *s, const char *f);",
        "sprintf": "s32 sprintf(char *s, const char *f, ...);", "printf": "s32 printf(const char *f, ...);", "memcmp": "s32 memcmp(const void *a, const void *b, u32 n);", "memmove": "void *memmove(void *d, const void *s, u32 n);",
        "strchr": "char *strchr(const char *s, s32 c);", "strncmp": "s32 strncmp(const char *a, const char *b, u32 n);", "strncat": "char *strncat(char *d, const char *s, u32 n);"}


def trimmed(c, n):
    """without the parameters at the end that the code never reads (a guess at a call brought them in)"""
    m = re.search(r"(?m)^(\w[^\n;]*\bfunc_\w+\()([^)]*)(\) \{)", c)
    if not m or not n or "..." in m[2]: return c
    ps = [x.strip() for x in m[2].split(",") if x.strip() not in ("", "void")]
    while len(ps) > sum(n) and not re.match(r"f32 \w", ps[-1]) and not re.search(rf"\b{re.search(r'(\w+)$', ps[-1])[1]}\b", c[m.end():]): ps.pop()
    return c[:m.start()] + m[1] + (", ".join(ps) or "void") + m[3] + c[m.end():]



def pointer_fields(have=[]):
    """the names of the structs' fields that are pointers somewhere"""
    if not have:
        t = "".join(h.read_text() for h in (ROOT / "include").glob("*.h"))
        have.append(sorted(set(re.findall(r"(?m)^\s+(?:const )?(?:struct )?\w+ \*+(\w+);", t))))
    return have[0]


def byte_sums(c):
    """FIELD((x + p), ...) adds bytes, whatever p points to"""
    ptr = {m[1] for m in re.finditer(r"(?m)^    [\w ]+?\*+(\w+);$", c) if not re.match(r"    u8 \*\w", m[0])}
    if m := re.search(r"(?m)^\w[^\n;]*\bfunc_\w+\(([^)]*)\) \{", c): ptr |= {v[1] for x in m[1].split(",") if (v := re.search(r"\*(\w+)$", x.strip())) and not re.match(r"u8 \*\w", x.strip())}
    any_ = "|".join([*sorted(ptr), r"\w+(?:(?:->|\.)\w+(?:\[\w+\])?)*(?:->|\.)(?:" + "|".join(pointer_fields()) + ")"])
    i = 0
    while (i := c.find("FIELD(", i)) >= 0:
        i += 6
        if c[i] != "(": continue
        (x, *_), _ = split_args(c[i:])
        if re.match(r"\([us]\d+ \*", x) or not x.endswith(")"): continue
        y = x[1:-1]
        z = re.sub(rf"(?:^|(?<=\())({any_})(?= [-+] )", r"(u8 *)\1", y, count=1)
        if "(u8 *)" not in z: z = re.sub(rf"(?<=[-+] )({any_})(?=$|\))", r"(u8 *)\1", z, count=1)
        if z != y: c = c[:i] + f"({z})" + c[i + len(x):]
    return c


def common(c):
    c = byte_sums(c)
    c = re.sub(r"(?<=[\w)\]] \+ )&(D_\w+)\b(?! *[.\[]| *->)", r"(u8 *)&\1", c)
    c = re.sub(r"(?<!\(u8 \*\))(?<![\w)\]] )(?<!&)&(\w+(?:(?:->|\.)\w+)*\[[^\[\]]*\]) ([-+]) (?=[(\w])", r"(u8 *)&\1 \2 ", c)
    # (m2c counts bytes on a pointer to a row)
    for t, v, n in re.findall(r"(?m)^    (\w+) \(\*(\w+)\)\[(\w+)\];$", c):
        z = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "s32": 4, "u32": 4, "f32": 4}.get(t, 0) * int(n, 0)
        if z: c = re.sub(rf"\b{v} ([-+])= (\w+);", lambda m: f"{v} {m[1]}= {int(m[2], 0) // z};" if re.match(r"(0x)?[0-9A-F]+$", m[2]) and int(m[2], 0) % z == 0 else f"{v} = ({t} (*)[{n}])((u8 *){v} {m[1]} {m[2]});", c)
    c = re.sub(r"\bD_7000([0-3][0-9A-F]{3})\b", r"(*(s64 *)PS2_SPR(0x7000\1))", c)       # (the scratchpad)
    c = re.sub(r"\((\w+ \**)\) ?0x7000([0-3][0-9A-F]{3})\b", r"(\1)PS2_SPR(0x7000\2)", c)
    c = re.sub(r"M2C_BITWISE\((s64|u64), (?:\(f32\) ?)?FIELD\(((?:[^(),]|\([^()]*\))+), f32, (\w+)\)\)", r"FIELD(\2, \1, \3)", c)
    c = re.sub(r"\bvoid \*(?=\w+;)", "u8 *", c)                        # (arithmetic on them)
    c = re.sub(r"\(void \*\)", "(u8 *)", c)
    c = re.sub(r"\bvoid \*\*(?=\w+;|\))", "u8 **", c)
    if m := re.search(r"(?m)^\w[^\n;]*\bfunc_\w+\(([^)]*)\) \{", c):                  # (MWCC adds nothing to a void *)
        for v in re.findall(r"void \*(\w+)", m[1]):
            i = m.end(); c = c[:i] + re.sub(rf"\b{v} ([-+]) (?=[\w(])", rf"(u8 *){v} \1 ", re.sub(rf"(?<=\+ ){v}\b", f"(u8 *){v}", c[i:]))
    c = re.sub(r"\bvoid \*(?=(?:arg\d|temp_\w+|var_\w+)\b)", "u8 *", c)
    c = re.sub(r"\(\((\w+) & 0xFFFF\) & 0xFFFF\)", r"(\1 & 0xFFFF)", c)
    c = re.sub(r"(?m)^(\w+):\n(\s*\})", r"\1:;\n\2", c)
    c = re.sub(r"(?m)^( *(?:case \w+|default):)\n(\s*\})", r"\1;\n\2", c)
    c = re.sub(r"&(D_[0-9A-F]{8})\b(?![.\[-])", lambda m: m[1] if ARRAYS.get(m[1]) else m[0], c)
    c = re.sub(r"(?<!\(u8 \*\))(?<![\w>.*&\]])(&?D_[0-9A-F]{8}(?:(?:->|\.)\w+)?) ([-+]) (?=[(\w])", lambda m: m[0] if BYTES.get(m[1]) or not (m[1][0] == "&" or ARRAYS.get(m[1])) else f"(u8 *){m[1]} {m[2]} ", c)
    c = re.sub(r"(?<!\(s64\) )\b(\w+) << 0x([23][0-9A-F])\b", r"(s64)\1 << 0x\2", c)          # (64-bit shifts)
    c = re.sub(r"(?<!\(s64\))\b(0x[89A-F][0-9A-F]{3}) << 0x10\b", r"(s64)\1 << 0x10", c)
    c = re.sub(r"M2C_UNK(8|16|32|64)\b", r"s\1", c).replace("s1632", "s32")
    c = re.sub(r"([/%]) \(s64\) ?(?=\((?:s16|s32|s8)\))", r"\1 ", c)          # (div takes 32 bits)
    c = re.sub(r"\bs128\b", "u128", c)
    while (i := c.find("M2C_BITWISE(")) >= 0:                          # (the bits as another type)
        (t, x), e = split_args(c[i + 12:])
        y = c[i + 12 + e + 1:]
        if m := re.match(r"FIELD\((.*), [\w ]+\**, (\w+)\)$", x): c = c[:i] + f"FIELD({m[1]}, {t}, {m[2]})" + y
        elif re.match(r"[A-Za-z_][\w.\->]*$", x): c = c[:i] + f"(*({t} *)&{x})" + y
        else: c = c[:i] + (f"bits_float({x})" if t == "f32" else f"({t})float_bits({x})") + y
    i = 0
    while (i := c.find("FIELD(", i)) >= 0:                             # (a call through one)
        _, e = split_args(c[i + 6:]); e += i + 7
        if c[e:e + 1] == "(" and not c[:i].endswith("(*)())"): c = c[:i] + "((s32 (*)())" + c[i:e] + ")" + c[e:]; i += 12
        i += 6
    while (i := c.find(", void *, ")) >= 0: c = c[:i] + ", u8 *, " + c[i + 10:]
    return extends(c)


def extends(c):
    # ((s64) (x << 0x30) >> 0x30) is (s16)x: with the brackets counted
    for sh, t in (("0x38", "s8"), ("0x30", "s16")):
        i = 0
        while (i := c.find(f" << {sh}) >> {sh}", i)) >= 0:
            d, k = 0, i - 1
            while k >= 0 and not (c[k] == "(" and d == 0): d += (c[k] == ")") - (c[k] == "("); k -= 1
            x, e = c[k + 1:i], i + len(f" << {sh}) >> {sh}")
            j = k
            if c[:j].endswith("(s64) "): j -= 6
            elif c[:j].endswith("(s64)"): j -= 5
            x = re.sub(r"^\(s64\) ?", "", x)
            c = c[:j] + f"({t})({x})" + c[e:]
            i = j
    return c


A.VEC3 = False


def accumulator(b):
    """mula.s / madd.s and the like, which m2c doesn't know, as mul.s and add.s through two registers that the function leaves alone"""
    if not re.search(r"\b(?:mula|madda?|msuba?|adda|suba)\.s\b", b): return b
    acc, t = [f"$f{n}" for n in (*range(4, 12), *range(16, 20), *range(3, 0, -1), *range(13, 16)) if not re.search(rf"\$f{n}\b", b)][:2]
    L, out = b.split("\n"), []
    for l in L:
        m = re.match(r"(.*?)\b(mula|madda|madd|msuba|msub|adda|suba)\.s(\s+)(.*)$", l)
        if not m: out.append(l); continue
        r = [x.strip() for x in m[4].split(",")]; op = m[2]; two = None
        if op in ("mula", "adda", "suba"): one = f"{op[:3]}.s {acc}, {r[0]}, {r[1]}"
        else:
            two = f"    mul.s {t}, {r[-2]}, {r[-1]}"
            one = f"{'add' if op[1] == 'a' else 'sub'}.s {acc if op.endswith('a') else r[0]}, {acc}, {t}"
        # in a delay slot: the product before the jump
        p = next((k for k in range(len(out) - 1, -1, -1) if out[k].strip()), None)
        if two and p is not None and re.match(r"\s*(?:b\w*|j\w*)\s", out[p]) and not re.match(r"\s*break", out[p]): out.insert(p, two)
        elif two: out.append(two)
        out.append(m[1] + one)
    return "\n".join(out)
ARRAYS = {}
ACC = {}
BYTES = {}           # (those of single bytes)


def bytes_(c):
    """m2c adds bytes to every pointer: say so"""
    c = re.sub(r"\bFIELD\(((?:[^(),]|\((?:[^()]|\([^()]*\))*\))+), (?!u8 \*,)\w+ \*+, (\w+)\)(?= [-+] )", r"FIELD(\1, u8 *, \2)", c)
    for m in re.finditer(r"(?m)(?:^    |[(,] ?)((?:struct )?\w+) (\*+)((?:temp|var|arg|saved)_?\w+|\w+)(?=;\n|,|\) \{)", c):
        t, stars, v = m[1], m[2], m[3]
        if stars == "*" and t in ("s8", "u8", "char") or t == "return":
            continue
        if stars == "*" and t == "void": t = "u8"
        T = f"{t} {stars}"
        c = re.sub(rf"(?m)^( *){v} ([-+])= ([^;]+);", lambda q: f"{q[1]}{v} = ({T})((u8 *){v} {q[2]} {q[3]});", c)
        c = re.sub(rf"(?<!\(u8 \*\))\b{v}([-+])\2;", lambda q: q[0], c) if False else c
        c = re.sub(rf"(?<!\(u8 \*\))(?<![\w>.*&]){v} ([-+]) (?!=)", rf"(u8 *){v} \1 ", c)
        c = re.sub(rf"(?<=[\w)\]] \+ ){v}\b(?! *(?:->|\[|\.|\())", rf"(u8 *){v}", c)          # (on the other side of the plus)
    return c


def frame(c, body):
    """Buffers on the stack: m2c gives the first byte only. The whole frame as one, unless what is passed on are single numbers."""
    c = re.sub(r"\bunksp([0-9A-F]+)\b", r"sp\1", c)
    c = re.sub(r"(?<![.>])\bframe\b", "frame_", c)                             # (a name of its own)
    decl = dict((m[2], (m[1].strip(), m[3])) for m in re.finditer(r"(?m)^    (?!return)([\w ]+?[ \*]+)(sp[0-9A-F]+)((?:\[\w+\])*);", c))
    taken = set(re.findall(r"&(sp[0-9A-F]+)\b", c))
    first = {v: re.search(rf"(?<!&)\b{v}\b( = )?", c[c.index("{"):].split(";\n\n", 1)[-1]) for v in decl if v not in taken}
    loose = any(m and not m[1] for m in first.values()) or re.search(r"(?m)^ *var_\w+ = &sp[0-9A-F]+;", c)
    # (a vector m2c took for one float, or with parts of its own names)
    at = {v: int(v[2:], 16) for v in decl}
    loose = loose or any(decl.get(v, ("",))[0] == "f32" or v in at and any(0 < o - at[v] < 16 for o in at.values()) or re.search(rf"FIELD\(&{v}\b", c) for v in taken)
    if any(v not in decl for v in re.findall(r"\b(sp[0-9A-F]+)\b", c)): loose = True; taken = taken or {"sp"}       # (parts of something bigger)
    if re.search(r"\bsp\b", c):
        loose = True; taken.add("sp"); c = re.sub(r"\bsp\b", "(s32)frame", c)
    if not taken or not loose and not any(decl.get(v, ("s8",))[0] in ("s8", "u8", "s16", "u16", "M2C_UNK", "s64", "u128", "void *", "?") or decl[v][1] or decl[v][0][-1] != "*" and decl[v][0] not in SIZE for v in taken):
        return c
    n = re.search(r"addiu\s+\$sp, \$sp, -0x([0-9A-F]+)", body)
    if not n and (big := re.search(r"lui\s+\$at, \(0x([0-9A-F]{8}) >> 16\)\s*\n\s*ori[^\n]*\n\s*addu\s+\$sp, \$sp, \$at", body)):
        n = ["", f"{0x100000000 - int(big[1], 16):X}"]
    if not n:
        return c
    c = re.sub(r"(?m)^    (?!return)[\w ]+?[ \*]+sp[0-9A-F]+(?:\[\w+\])*;\n", "", c)
    # &spX[n]: n further on, from the buffer or from where the pointer in it points
    while m := re.search(r"&sp([0-9A-F]+)\[", c):
        d, k = 0, m.end()
        while c[k] != "]" or d: d += (c[k] in "([") - (c[k] in ")]"); k += 1
        t, dim = decl.get(f"sp{m[1]}", ("u8", ""))
        t = t.replace("M2C_UNK", "u8").replace("?", "u8")
        x = c[m.end():k]
        c = c[:m.start()] + (f"&FIELD(frame, {t}, 0x{m[1]})[{x}]" if t.endswith("*") and not dim else f"(({t} *)(frame + 0x{m[1]}) + ({x}))") + c[k + 1:]
    c = re.sub(r"&(?:unk)?sp([0-9A-F]+)\b", r"(frame + 0x\1)", c)
    c = re.sub(r"\(frame \+ 0x([0-9A-F]+)\)\.([xyzw])\b", lambda m: f"(f32 *)(frame + 0x{int(m[1], 16) + 'xyzw'.index(m[2]) * 4:X})", c)      # (it was &spX.x)

    acc = {}                                          # (how the code itself reads and writes it)
    whole = {o for f, o in re.findall(r"(?m)^\s*lwc1\s+(\$f\d+), 0x([0-9A-F]+)\(\$sp\)(?=(?:\n.*){1,3}?\n\s*cvt\.s\.w\s+\$f\d+, \1\b)", body)}     # (an int on its way to a float)
    for o in re.findall(r"(?m)^\s*[ls]wc1\s+\$\w+, 0x([0-9A-F]+)\(\$sp\)", body): acc.setdefault(int(o, 16), set()).add("s32" if o in whole else "f32")
    for op, o in re.findall(r"(?m)^\s*(l[bhwd]u?|s[bhwd])\s+\$\w+, 0x([0-9A-F]+)\(\$sp\)", body): acc.setdefault(int(o, 16), set()).add({"b": "s8", "h": "s16", "w": "s32", "d": "s64"}[op[1]].replace("s", "u" if op[-1] == "u" else "s"))

    def use(m):
        t, dim = decl.get(m[0], ("s32", ""))
        z = acc.get(int(m[0][2:], 16))
        if z == {"f32"} and t in ("s32", "u32", "M2C_UNK", "?") and not dim: return f"FIELD(frame, f32, 0x{m[0][2:]})"
        if z and len({x[1:] for x in z}) == 1 and t in SIZE and t[1:] != next(iter(z))[1:]: t = next((x for x in z if x[0] == "u"), min(z))
        if z and len(z) == 1 and t not in SIZE and t[:1].isupper() and not t.endswith("*") and m.string[m.end():m.end() + 1] != ".": t = next(iter(z))        # (a struct by name, read as a number)
        if dim or t in ("M2C_UNK", "?"): return f"(frame + 0x{m[0][2:]})"
        return f"FIELD(frame, {t}, 0x{m[0][2:]})"
    c = re.sub(r"\bsp[0-9A-F]+\b", use, c)
    return c.replace(") {\n", f") {{\n    u8 frame[0x{n[1]}];\n", 1)



def roomy(b):
    """single numbers on the stack whose address goes to a callee: it may write a whole vector there"""
    for m in list(re.finditer(r"(?m)^    ([fsu]\d+) (sp[0-9A-F]+);$", b)):
        t, v = m[1], m[2]
        if f"&{v}" not in b: continue
        b = b.replace(m[0], f"    {t} {v}[0x{64 // (int(t[1:]) // 8):X}];         /* (what is known: its address is handed on) */", 1)
        b = re.sub(rf"&{v}\b", f"@{v}@", b)
        b = re.sub(rf"(?<![@\w]){v}\b(?!\[0x)", f"{v}[0]", b).replace(f"@{v}@", v)
    return b


def w_leech(wants):
    return bool(wants & {"leech.h", "enemykind.h"})


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target"); ap.add_argument("out"); ap.add_argument("--sig", action="append", default=[])
    ap.add_argument("--file", help="a whole file: headers, declarations; the versions of each function in #if DRAFT_X == 0 / 1")
    ap.add_argument("--all", action="store_true"); ap.add_argument("--keep", action="store_true"); ap.add_argument("--ctx"); ap.add_argument("func", nargs="+")
    a = ap.parse_args()
    t = a.target
    m2c = ROOT.parent / "m2c"
    if "outbreak-decomp" not in (m2c / "m2c/translate.py").read_text():      # (what we need changed in it)
        subprocess.run(["git", "apply", str(ROOT / "tools/dev/m2c_fields.patch")], cwd=m2c, check=True)
    asm = ROOT / "asm" / E2 / t
    text = (asm / "text.s").read_text()
    parts = {}
    for part in re.split(r"(?m)^(?=nonmatching )", text)[1:]:
        if m := re.search(r"(?m)^glabel (\w+)\s*$", part):
            parts[m[1]] = part
    back, to = maps(t)
    sure = {m[2] for m in re.finditer(r"(?m)^(func_\w+) (func_\w+) (?:same|numbers|calls|changed)", (CFG / f"{t}.map.txt").read_text())}
    gen = generated(t)
    srcs = [(p.parent.name, p.read_text()) for p in sorted((gen / "src").rglob("*.c"))]
    near = {"demo": ("demo",), "game": ("game", "single"), "single": ("single", "game"), "netaq": ("netaq", "game")}.get(t, ("game", "single", "demo"))
    srcs = [(o, s) for o, s in srcs if o in ("main", "submain", t, *near)]      # (what lies at one address in two overlays has one name)
    mine = [s for o, s in srcs if o == t]
    want = []
    for f in a.func:
        if "-" in f:
            x, y = (int(v, 16) for v in f.split("-"))
            for n in parts:
                if n.startswith("func_") and x <= int(n[5:], 16) <= y and (a.all or not any(re.search(rf"(?m)^[A-Za-z][^;{{}}=#]*\b{n}\([^;{{}}]*\)\s*\{{", s) for s in mine)):
                    want.append(n)
        else:
            want.append("func_" + f.upper().replace("FUNC_", ""))
    raw = set(re.findall(r"\bF2_D_[0-9A-F]{8}\b", "".join(q.read_text() for q in (ROOT / "src/SLPM_654.28").rglob("*.c"))))      # (other names of File 2's have only a guessed place in File 1)
    # the context: every header, then the prototypes and variables of the sources
    inc = gen / "include" / t
    pre = "#define PLATFORM_CTX\n" + "".join(f'#include "{h.name}"\n' for h in sorted(inc.glob("*.h")) if h.name not in ("pcport.h", "vecinl.h", "vu0.h", "ps2mem.h", "actions.h"))
    r = subprocess.run(["cpp", "-P", "-I", str(inc), "-DVERSION_F2", "-DNON_MATCHING", "-D__int128=long"], input=pre, capture_output=True, text=True)
    if r.returncode:
        print(r.stderr[:600], file=sys.stderr)
    base = re.sub(r"\bstatic inline [^;{]*\{.*?\n\}", "", r.stdout, flags=re.S)
    A.KNOWN |= set(re.findall(r"(?m)^\} (\w+);", base)) | set(re.findall(r"(?m)^typedef [^;{}(]*?(\w+)(?:\[\w+\])?;", base))
    import f2args
    counts = f2args.args(t)
    elf = next((ROOT / "orig" / E2).glob("SLPM*")).read_bytes()
    segs = [struct.unpack_from("<8I", elf, struct.unpack_from("<I", elf, 28)[0] + k * 32) for k in range(struct.unpack_from("<H", elf, 44)[0])]
    words = {}
    for m in re.finditer(r"(?ms)^dlabel (D_\w+)\n(.*?)^enddlabel", "".join(q.read_text() for q in sorted(asm.glob("data/*.s")))):
        w = re.findall(r"\.word (?:0x|func_)([0-9A-F]{8})", m[2])
        words[m[1]] = f"func_{w[0]}" if w and all(f"func_{x}" in parts or not int(x, 16) for x in w) else ""       # (nothing else in it)

    def first(d):
        """the function that the table of functions d begins with"""
        if d not in words:                                            # (a small one in the program's own .sdata)
            a = int(d[2:], 16); g = next((g for g in segs if g[2] <= a < g[2] + g[4]), None)
            words[d] = f"func_{struct.unpack_from('<I', elf, g[1] + a - g[2])[0]:08X}" if g else ""
        return words[d] if words[d] in parts else None
    TABLES = lambda d: counts.get(first(d))
    bodies, calls, data = {}, set(), set()
    for f in want:
        if f not in parts:
            print("not there:", f, file=sys.stderr); continue
        b = A.symbolize(parts[f])
        # the fifth to eighth argument are in $t0-$t3 by splat's names: m2c calls them $a4-$a7; and a conversion splat doesn't know
        b = re.sub(r"\$t([0-3])\b", lambda m: f"$a{int(m[1]) + 4}", b)
        b = re.sub(r"\.word\s+0x(46[0-9A-Fa-f]{6})\b", lambda m: f"cvt.w.s    $f{int(m[1], 16) >> 6 & 31}, $f{int(m[1], 16) >> 11 & 31}" if int(m[1], 16) & 0x3F == 0x24 else m[0], b)
        b = re.sub(r"\bpcpyld(\s+)(\$\w+), \$zero, (\$\w+)", r"daddu\1\2, \3, $zero", b)     # (the low half alone)
        tb = draft.jump_tables(asm, b)
        for x in sorted(set(re.findall(r"\.word \.L([0-9A-F]{8})", tb))):
            if not re.search(rf"^\s*\.L{x}:", b, re.M):
                b = re.sub(rf"(?m)^(\s*/\* [0-9A-F]+ {x} )", rf".L{x}:\n\1", b, count=1)
        b = re.sub(r"/\*.*?\*/", "", b)
        b = accumulator(b)
        # a jump through a table of functions at the end is a call through it (splat: D_..., not jtbl_...)
        for m in reversed(list(re.finditer(r"(?m)^(\s*)jr(\s+)(\$(?!ra)\w+)[ \t]*\n(.*)$", b))):
            if "jtbl_" not in "\n".join(b[:m.start()].split("\n")[-14:]):
                b = b[:m.start()] + f"{m[4]}\n{m[1]}jalr{m[2]}{m[3]}\n{m[1]}nop\n{m[1]}jr $ra\n{m[1]}nop" + b[m.end():]
        # what a call through a table hands on: as many arguments as the first function there takes (m2c shows only what is set close by)
        lines = b.split("\n")
        for i in reversed([i for i, l in enumerate(lines) if re.match(r"\s*jalr\s", l)]):
            tab = next((z[1] for l in reversed(lines[:i][-14:]) if (z := re.search(r"%(?:lo|gp_rel)\((D_[0-9A-F]{8})\)", l))), None)
            n = TABLES(tab) if tab else None
            if n: lines[i:i] = [f"    daddu $a{k}, $a{k}, $zero" for k in range(min(n[0], 4))] + [f"    mov.s $f{12 + k}, $f{12 + k}" for k in range(n[1])]
        b = "\n".join(lines)
        # a tail call's delay slot belongs in front of it (m2c drops it)
        b = re.sub(r"(?m)^(\s*)j(\s+(?:func_\w+|[A-Za-z]\w+))\s*\n(.*)$", lambda m: f"{m[3]}\n{m[1]}jal{m[2]}\n{m[1]}nop\n{m[1]}jr $ra\n{m[1]}nop" if not m[2].strip().startswith("L") else m[0], b)
        bodies[f] = b, tb
        calls |= set(re.findall(r"\bfunc_[0-9A-F]{8}\b", b)); data |= set(re.findall(r"\bD_[0-9A-F]{8}\b", b))
    # structs at fixed addresses: their fields
    sizes = {}
    for m in re.finditer(r"(?m)^extern (\w+) (D_[0-9A-F]{8});", base):
        sizes[m[2]] = m[1]
    structs = {to.get(n, n): s if n != "D_00306590" else 0xC0 for n, s in A.STRUCTS.items()}
    A.STRUCTS.clear(); A.STRUCTS.update(structs)
    bodies = {f: (A.symbolize(b), tb) for f, (b, tb) in bodies.items()}
    pat = re.compile(r"(?m)^(?!return|else|typedef|#)([A-Za-z_][\w \*]*?[ \*])(func_[0-9A-F]{8})\s*\(([^(){};]*)\)\s*([;{])")
    defs, decls, vars_ = {}, {}, {}
    for _, s in srcs:
        for m in pat.finditer(s):
            if m[2] in calls:
                sig = (re.sub(r"\b(static|inline|extern) ", "", m[1]).strip(), " ".join(m[3].split()))
                (defs.__setitem__(m[2], sig) if m[4] == "{" else decls.setdefault(m[2], []).append(sig))
        for m in re.finditer(r"(?m)^\s*extern ([A-Za-z_][\w \*]*?[ \*])(D_[0-9A-F]{8})((?:\[[^\]]*\])*);", s):
            if m[2] in data and (m[2] in back or f"F2_{m[2]}" in raw) and all(w in A.KNOWN for w in re.findall(r"[A-Za-z_]\w*", m[1])) and not re.search(r"[A-Za-z_]", re.sub(r"0x\w+", "", m[3])):
                vars_.setdefault(m[2], []).append(f"{m[1].strip()} {m[2]}{m[3]}".replace("* ", "*"))
    if "D_00396E10" in vars_: vars_["D_00396E10"] = ["u8 D_00396E10[][0x40]"]                # (the rows are longer than File 1's)
    for k in [k for k, v in vars_.items() if first(k) and "(*" not in max(set(v), key=v.count)]: vars_.pop(k)      # (a draft's guess at a table of functions)
    sigs = {n: max(set(v), key=v.count) for n, v in decls.items()} | defs
    for f in bodies:
        if f not in sure:
            back.pop(f, None); sigs.pop(f, None)
    for l in (CFG / f"main.map.txt").read_text().splitlines():         # the C library's own signatures
        q = l.split()
        if len(q) > 1 and q[0] in LIBC and q[1].startswith("func_"):
            z = re.match(rf"(.*?)\b{q[0]}\((.*)\);", LIBC[q[0]]); sigs[q[1]] = (z[1].strip(), z[2])
    # File 1's prototype of a function that File 2 changed: with as many parameters as File 2's code takes
    import f2args
    ARGS = f2args.args(t)
    alike = {m[1] for m in re.finditer(r"(?m)^func_\w+ (func_\w+) (?:same|numbers|calls)", "".join((CFG / f"{o}.map.txt").read_text() for o in dict.fromkeys(("main", "submain", t))))}
    for f, (gives, ps) in list(sigs.items()):
        if f in alike or f not in ARGS or "..." in ps: continue
        q = [x.strip() for x in ps.split(",") if x.strip() not in ("", "void")]
        fl = sum(1 for x in q if re.match(r"(?:const )?f32\b(?! *\*)", x))
        more = [f"s32 a{k}" for k in range(len(q) - fl, ARGS[f][0])] + [f"f32 f{k}" for k in range(fl, ARGS[f][1])]
        if more and len(q) < 8: sigs[f] = (gives, ", ".join(q + more))
    given = {}
    for x in a.sig:
        f = re.search(r"func_\w+", x)[0]
        given[f] = x.rstrip(";") + ";"
        sigs.pop(f, None)
    have = set(re.findall(r"\b(D_[0-9A-F]{8}|func_[0-9A-F]{8})\b", base))
    base += "\n".join(f"extern {max(set(v), key=v.count)};" for k, v in vars_.items() if k not in have) + "\n"
    known = have | set(vars_)
    guessed = {k: v for k, v in infer([b for b, _ in bodies.values()], known).items() if not any(int(sn[2:], 16) <= int(k[2:], 16) < int(sn[2:], 16) + z for sn, z in A.STRUCTS.items())}
    gives_ = json.loads((ROOT / f"build/f2auto/ret_{t}.json").read_text())
    for k in data:                                                    # (a table of functions: like the first in it)
        if k not in known and (f := first(k)):
            n = counts.get(f) or (0, 0)
            guessed[k] = f"{'s32' if f in gives_ else 'void'} (*{k}[])({', '.join([f's32 a{i}' for i in range(n[0])] + [f'f32 f{i}' for i in range(n[1])]) or 'void'})"
    base += "\n".join(f"extern {v};" for v in guessed.values()) + "\n"
    ARRAYS.update({k: True for k, v in guessed.items() if v.endswith("]")})
    ARRAYS.update({k: True for k, v in vars_.items() if max(set(v), key=v.count).endswith("]")})
    BYTES.update({m[1]: True for m in re.finditer(r"(?m)^extern (?:u8|s8|char) (D_[0-9A-F]{8})\[\w*\];", r.stdout + "\n" + "\n".join(f"extern {v};" for v in list(guessed.values()) + [max(set(v), key=v.count) for v in vars_.values()]))})
    ARRAYS.update({m[1]: True for m in re.finditer(r"(?m)^extern [^;(]*?\b(D_[0-9A-F]{8})\[", r.stdout)})
    base += "\n".join(A.plain(v, k) + ";" for k, v in sigs.items() if k not in have and k not in bodies) + "\n"
    out, out2 = {}, {}
    with tempfile.TemporaryDirectory() as d:
        def m2c_(f, ctx, n, more=()):
            sp = Path(d) / f"{f}.{n}.s"
            b, tb = bodies[f]
            sp.write_text(draft.PRELUDE + b + tb)
            run = lambda *x: subprocess.run([sys.executable, str(ROOT.parent / "m2c/m2c.py"), *x, "--target", "mipsee-mwcc-c", "--valid-syntax", "--pointer-style", "right", "--globals", "none",
                                "--context", str(ctx), str(sp)], capture_output=True, text=True, env={**os.environ, "M2C_KEEP": str(ROOT / f"build/f2auto/keep_{t}.json")})
            r = run(*more)
            # (a switch that m2c puts together wrong: without its guesses, or with gotos only)
            for x in ("--no-switches", "--gotos-only"):
                if r.returncode or not odd_switch(r.stdout): break
                r2 = run(x)
                if not r2.returncode and r2.stdout.strip(): r = r2
                if x == "--gotos-only" and r is r2: r.stdout = goto_switch(r.stdout)
            return f, r
        import f2args
        ARGS = f2args.args(t)
        GIVES = json.loads((ROOT / f"build/f2auto/ret_{t}.json").read_text())

        def filled(f, sig):
            """as many parameters as the code takes (f2args.py)"""
            m = re.match(rf"([\w \*]+?)\b{f}\((.*)\);?$", sig)
            if not m or f not in ARGS or "..." in m[2]: return sig
            ps = [x.strip() for x in m[2].split(",") if x.strip() not in ("", "void")]
            fl = sum(1 for x in ps if re.match(r"f32\b(?! *\*)", x))
            ps += [f"s32 a{k}" for k in range(len(ps) - fl, ARGS[f][0])] + [f"f32 f{k}" for k in range(fl, ARGS[f][1])]
            r = m[1]
            if r.strip() == "void" and f in GIVES: r = "f32 " if GIVES[f] == ["f0"] else "s32 "      # (a caller reads it)
            return f"{r}{f}({', '.join(ps) or 'void'});"
        import f2args
        ARGS = f2args.args(t)
        GIVES = json.loads((ROOT / f"build/f2auto/ret_{t}.json").read_text())
        # what is called and nobody has declared: m2c's own reading of it (kept in build/f2auto/sigs.json)

        cache = ROOT / "build/f2auto/sigs.json"
        cache.parent.mkdir(parents=True, exist_ok=True)
        known_sigs = json.loads(cache.read_text()) if cache.exists() else {}
        others = {}
        for o in dict.fromkeys((t, "main", "submain", "game" if t in ("main", "submain", "single") else t)):
            for part in re.split(r"(?m)^(?=nonmatching )", (ROOT / "asm" / E2 / o / "text.s").read_text())[1:]:
                if m := re.search(r"(?m)^glabel (\w+)\s*$", part):
                    others.setdefault(m[1], (o, part))
        unknown = [c for c in sorted(calls) if c not in sigs and c not in bodies and c not in given and c not in have and back.get(c, "func_").startswith("func_")]
        for c in unknown:
            if c in others and f"{others[c][0]}:{c}" not in known_sigs:
                b = A.symbolize(others[c][1])
                b = re.sub(r"/\*.*?\*/", "", b)
                b = re.sub(r"\$t([0-3])\b", lambda m: f"$a{int(m[1]) + 4}", b)
                bodies[c] = b, draft.jump_tables(ROOT / "asm" / E2 / others[c][0], b)
        ctx = Path(d) / "ctx0.c"
        ctx.write_text(base)
        todo = [c for c in unknown if c in bodies]
        if todo: m2c_(todo[0], ctx, 0)
        with ThreadPoolExecutor() as ex:
            for f, r in ex.map(lambda f: m2c_(f, ctx, 0), todo):
                m = re.search(rf"(?m)^([\w \*]+?){f}\(([^{{}};]*)\) \{{", re.sub(r"/\*.*?\*/", "", r.stdout, flags=re.S))
                known_sigs[f"{others[f][0]}:{f}"] = f"{m[1]}{f}({m[2]});".replace("M2C_UNK", "s32") if m and "?" not in m[1] + m[2] else ""
                known_sigs[f"{others[f][0]}:{f}"] = filled(f, known_sigs[f"{others[f][0]}:{f}"])
        for c in todo: bodies.pop(c)
        cache.write_text(json.dumps(known_sigs))
        for c in unknown:
            q = c in others and known_sigs.get(f"{others[c][0]}:{c}")
            if q and (m := re.match(rf"([\w \*]+?){c}\((.*)\);", q)): sigs[c] = (m[1].strip(), m[2])
            elif c in ARGS:                                             # m2c couldn't say: by what its code and its callers do
                sigs[c] = ("f32" if GIVES.get(c) == ["f0"] else "s32" if c in GIVES else "void", ", ".join([f"s32 a{k}" for k in range(ARGS[c][0])] + [f"f32 f{k}" for k in range(ARGS[c][1])]) or "void")
        base += "\n".join(A.plain(sigs[c], c) + ";" for c in unknown if c in sigs) + "\n"
        guess = {f: A.plain(s, f) + ";" for f, s in sigs.items() if f in bodies}
        for n in (1, 2):
            ctx = Path(d) / f"ctx{n}.c"
            own = {**{f: g for f, g in guess.items() if f in bodies}, **given}
            ctx.write_text(base + "\n".join(own.values()) + "\n")
            if a.ctx:
                Path(a.ctx).write_text(ctx.read_text())
            m2c_(next(iter(bodies)), ctx, n) if bodies else None         # (m2c keeps what it read of the context beside it: once, before many ask)
            with ThreadPoolExecutor() as ex:
                for f, r in ex.map(lambda f: m2c_(f, ctx, n), bodies):
                    if r.returncode or not r.stdout.strip():
                        print(f"{f}: m2c failed: {(r.stderr.strip() or r.stdout)[-300:]}", file=sys.stderr, flush=True)
                        if "yntax" in r.stderr + r.stdout:
                            os._exit(1)
                        continue
                    out[f] = r.stdout
                    if "switch (" in r.stdout and n == 2: out2[f] = m2c_(f, ctx, 3, ("--no-switches",))[1].stdout or r.stdout
                    if os.environ.get("F2RAW"): Path(os.environ["F2RAW"]).write_text(r.stdout)
                    m = re.search(rf"(?m)^([\w \*]+?){f}\(([^{{}};]*)\) \{{", r.stdout)
                    if m and f not in given and f not in sigs:
                        s = f"{m[1]}{f}({m[2]});"
                        s = re.sub(r"/\*.*?\*/", "", s)
                        guess[f] = filled(f, re.sub(r"\bM2C_UNK\b", "s32", s))
    res = []
    to_f1 = (lambda c: c) if a.keep else (lambda c: re.sub(r"\b(?:func|D)_[0-9A-F]{8}\b", lambda m: back.get(m[0], "F2_" + m[0]), c))
    both = {}
    for f in out:
        raw = m2c_fields(re.sub(r"(?ms)^typedef struct .*?^\}[^;]*;[ \t]*\n+", "", re.sub(r"/\*.*?\*/", "", out[f], flags=re.S)))
        raw = re.sub(r"&jtbl_([0-9A-F]{8})\b", r"D_\1", switches(raw))       # (a table it doesn't jump through)
        c = loops(common(bytes_(frame(A.tidy(raw, f), bodies[f][0]))))
        q = m2c_fields(re.sub(r"(?ms)^typedef struct .*?^\}[^;]*;[ \t]*\n+", "", re.sub(r"/\*.*?\*/", "", out2.get(f, out[f]), flags=re.S)))
        q = re.sub(r"&jtbl_([0-9A-F]{8})\b", r"D_\1", switches(q))
        q = re.sub(r"(?m)^    \w+ = saved_reg_\w+;\n", "", q)
        q = re.sub(r"(?m)^(\w[^\n;]*\bfunc_\w+\()([^)]*)(\) \{)", lambda m: m[1] + re.sub(r"\b[su](?:8|16) (?=\w)", "s32 ", m[2]) + m[3], q, count=1)      # (a parameter too)
        half = re.findall(r"(?m)^    s16 ((?:temp|var)_\w+);$", q)
        if half and not re.search(r"dsll32\s+\$\w+, \$\w+, (?:0x10|16)\b", bodies[f][0]): q = re.sub(rf"\b({'|'.join(half)}) = \(s16\) ?", r"\1 = ", q)       # (casts that m2c made up)
        for v in re.findall(r"(?m)^    (?:u16|u8) ((?:temp|var)_\w+);$", q): q = re.sub(rf"(?m)^(\s*{v} = )\((?:u8|u16)\) ?(?=[\w(])", r"\1", q)      # (m2c's casts to what it took the variable for)
        q = re.sub(r"(?m)^    (?:s16|u16|s8|u8|M2C_UNK(?:8|16)?) ((?:temp|var)_\w+;)$", r"    s32 \1", q)      # (a register holds what it holds: its casts are written out)
        q = loops(common(bytes_(frame(re.sub(r"[ \t]+\n", "\n", q), bodies[f][0])))).replace("M2C_UNK", "s16").strip() + "\n"
        c, q = (re.sub(r"(?<=[(,] )M2C_ERROR\(\)(?=[,)])|(?<=\()M2C_ERROR\(\)(?=[,)])", "0", x) for x in (c, q))      # (a register nobody set: the original hands on what is in it)
        c, q = (re.sub(r"(?m)^(\s*)M2C_ERROR\(\);$", r"\1;", x) for x in (c, q))
        c, q = (re.sub(r"(?<=\*\) )M2C_ERROR\(\)|(?<=\*\))M2C_ERROR\(\)", "0", x) for x in (c, q))
        # (soft doubles: x / 0.95)
        c, q = (re.sub(r"(?:dptofp|func_00112118)\(func_00111CE0\((?:\(s64\) ?)?func_00111560\((\w+)\), D_00249108\), \1\)", r"(f32)((double)\1 / 0.95)", x) for x in (c, q))
        c, q = trimmed(c, ARGS.get(f)), trimmed(q, ARGS.get(f))
        both[f] = (to_f1(roomy(c)), to_f1(roomy(q)))
        # (how it reads and writes each offset: for f2cast.py, when a struct has no field there)
        wide = {"lb": "s8", "lbu": "u8", "sb": "u8", "lh": "s16", "lhu": "u16", "sh": "s16", "lw": "s32", "sw": "s32", "lwc1": "f32", "swc1": "f32", "ld": "s64", "sd": "s64"}
        for op, o in re.findall(r"(?m)^\s*(l[bhw]u?|s[bhw]|[ls]wc1|[ls]d)\s+\$\w+, 0x([0-9A-F]+)\(\$(?!sp)", bodies[f][0]): ACC.setdefault(re.match(r"\w+", to_f1(f))[0], {}).setdefault(o, wide[op])
        res.append(f"/* {f} */\n" + both[f][0])
    old = json.loads((ROOT / "build/f2auto/acc.json").read_text()) if (ROOT / "build/f2auto/acc.json").exists() else {}
    (ROOT / "build/f2auto/acc.json").write_text(json.dumps(old | ACC))
    if a.file:
        used = set(re.findall(r"\b(?:F2_)?(?:func|D)_[0-9A-F]{8}\b", "".join(x + y for x, y in both.values())))
        texts = "".join(x + y for x, y in both.values())
        own = {f"F2_{f}" if f not in back or a.keep else back[f]: "" for f in both}
        for x, _ in both.values():                                  # (their prototypes as they came out)
            if m := re.search(r"(?m)^(\w[\w \*]*?\b((?:F2_)?func_\w+)\([^;{}]*\)) \{", x):
                own[m[2]] = m[1] + ";"
        inside = {n: h.name for h in sorted((ROOT / "include").glob("*.h")) for n in re.findall(r"(?m)^(?:\} (\w+);|typedef [^;{}(]*?(\w+)(?:\[\w+\])?;)", h.read_text()) for n in n if n}
        # a declaration in a header: include it; its types' too
        wants = {"common.h", "options.h", "object.h", "game.h"}
        decl_in = {}
        # (an overlay's addresses mean another thing in another overlay: only headers that this part's own files use may name them)
        used_h = set(re.findall(r'#include "(\w+\.h)"', "\n".join(c.read_text() for c in (ROOT / "src/SLPM_654.28" / t).glob("*.c") if not c.name.startswith("f2"))))
        for _ in range(4): used_h |= {x for h in used_h if (ROOT / "include" / h).exists() for x in re.findall(r'#include "(\w+\.h)"', (ROOT / "include" / h).read_text())}
        far = lambda n, h: re.match(r"(?:D|func)_00(?:5[4-9A-F]|[67])", n) and h not in used_h
        for h in sorted((ROOT / "include").glob("*.h")):
            if h.name not in ("pcport.h", "vecinl.h", "vu0.h", "ps2mem.h", "actions.h"):
                for n in re.findall(r"\b((?:F2_)?(?:D|func)_[0-9A-F]{8})\b|(?m:^[a-zA-Z][\w \*]*?\b((?:sce|ADX|SJ|sgl|mw)\w+)\()", h.read_text()):
                    if not far(n[0] or n[1], h.name): decl_in.setdefault(n[0] or n[1], h.name)
        ext = [to_f1(f"extern {v};") for v in guessed.values()] + [to_f1(f"extern {max(set(v), key=v.count)};") for k, v in vars_.items() if k not in have]
        ext += [to_f1(A.plain(v, k) + ";") for k, v in sigs.items() if k not in have and k not in bodies]
        ext = [e for e in ext if set(re.findall(r"\b(?:F2_)?(?:func|D)_[0-9A-F]{8}\b", e)) & used] + [v for v in own.values() if v]
        said = set(re.findall(r"\b(?:F2_)?(?:func|D)_[0-9A-F]{8}\b", "".join(ext)))
        for n in sorted(used - said):
            if n in decl_in:
                h = decl_in[n]
                m = re.search(rf"(?m)^(?:extern )?(?:const )?(?:void|char|[su](?:8|16|32|64)|f32)\b[ \*]*{n}[\[(].*;", (ROOT / "include" / h).read_text())
                if h == "zombie.h" and (m or (m := re.search(rf"(?m)^(?:extern )?[\w \*]*\b{n}\b[^;{{}}]*;", (ROOT / "include" / h).read_text()))): ext.append(m[0].split(";")[0] + ";")      # (doesn't go together with enemykind.h)
                elif h not in used_h and m and not re.search(r"\b(?!F2_)[A-Z]\w*[a-z]\w*\b", m[0]): ext.append(m[0].split(";")[0] + ";")      # (just this line of it)
                else: wants.add(h)
            else: ext.append(f"s32 {n}();" if "func" in n else f"extern u8 {n}[];")
        for n in set(re.findall(r"\b((?:sce|ADX|SJ|sgl|mw)\w+)\(", texts)) & set(decl_in): wants.add(decl_in[n])
        ext += [v for k, v in LIBC.items() if re.search(rf"\b{k}\(", texts)]
        if "PS2_SPR(" in texts: wants.add("ps2mem.h")
        for w in set(re.findall(r"\b[A-Z]\w+\b", texts + "".join(ext))):
            if w in inside: wants.add("leech.h" if inside[w] == "zombie.h" and w == "Rot4" else inside[w])
        own_types = ""
        if "zombie.h" in wants and w_leech(wants):                      # (the two don't go together: only its one struct)
            wants.discard("zombie.h"); own_types = "typedef struct {\n    u8 m[4];\n} Motions4;\n\n"
        names_in = {h.name: set(re.findall(r"(?m)^\} (\w+);", h.read_text())) for h in (ROOT / "include").glob("*.h")}
        kept = []
        for h in ["common.h", "options.h", "object.h", "game.h"] + sorted(wants - {"common.h", "options.h", "object.h", "game.h"}):
            if any(names_in[h] & names_in[k] for k in kept):          # (two headers that never meet)
                for n in [n for n, x in decl_in.items() if x == h and n in used]: ext.append(f"s32 {n}();" if "func" in n else f"extern u8 {n}[];")
                wants.discard(h); continue
            kept.append(h)
        heads = "".join(f'#include "{h}"\n' for h in ["common.h", "options.h", "object.h", "game.h"] + sorted(wants - {"common.h", "options.h", "object.h", "game.h"}))
        txt = f'#include "common.h"\n#ifdef VERSION_F2\n{heads[len('#include "common.h"') + 1:]}\n{own_types}' + "\n".join(sorted(ext)) + "\n\n"
        for f, (x, y) in both.items():
            txt += f"#if DRAFT_{f[5:]} == 0\n{x}#else\n{y}#endif\n\n"
        txt = re.sub(r"\bu\.def\b", "u.id", txt)                      # (a Zone's 0x40: here nearly always the number)
        Path(a.file).write_text(txt + "#endif\n")
    Path(a.out).write_text("\n".join(res))
    print(f"{len(res)} drafts; called without a prototype: {' '.join(sorted(c for c in calls if c not in sigs and c not in bodies and c not in given and c not in have)) or 'none'}")


if __name__ == "__main__":
    main()
