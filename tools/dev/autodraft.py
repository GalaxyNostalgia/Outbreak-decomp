#!/usr/bin/env python3
"""Drafts of many functions at once, with the types and signatures the repo already knows.

    python3 -I tools/dev/autodraft.py f1.game out.c [--proto "void @(DrawObjFull *o)"] [--include x.h] func...

m2c (cloned next to the repo) gets a context made from include/object.h, game.h and options.h, the
signatures of the functions called (from src/) and the variables' declarations; addresses the asm
builds by hand (lui/$at, $gp) are turned into symbols first. The result is tidied: FIELD() for
unknown fields, single-use temporaries put back, TAKE_STOP / GO_ON / NO_STEP (actions.h) for the
player actions' usual endings. Every draft still has to be read against the asm; check with
tools/try.py and tools/dev/accesscmp.py.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import draft  # noqa: E402

GP = 0x241C70
# structs whose fields the asm addresses one by one: start, size
STRUCTS = {"D_00306590": 0x100, "D_0048BF60": 0xD0, "D_00476DD0": 0x10E0, "D_00395720": 0x3C, "D_0035FFD0": 0xB10}
KNOWN = {"void", "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "char", "int", "DrawObjFull", "ItemSlot", "ItemInfo", "ItemObj", "MotionSet", "Vec3",
         "Mat44", "GameState", "Options", "const", "unsigned", "signed", "ret_s8", "ret_u8", "ret_s16", "ret_u16", "struct", "Thing", "EnemySet"}


def sources():
    for p in sorted((ROOT / "src/SLPM_654.28").rglob("*.c")):
        yield p, p.read_text()


def signatures(names):
    """The signature of each function: its definition's, else the most common declaration's."""
    want = set(names)
    defs, decls = {}, {}
    pat = re.compile(r"(?m)^(?!return|else|typedef|#)([A-Za-z_][\w \*]*?[ \*])(func_[0-9A-F]{8})\s*\(([^(){};]*)\)\s*([;{])")
    for _, s in sources():
        for m in pat.finditer(s):
            if m[2] not in want:
                continue
            sig = (re.sub(r"^(static |inline |extern )+", "", m[1]).strip(), " ".join(m[3].split()))
            if m[4] == "{":
                defs[m[2]] = sig
            else:
                decls.setdefault(m[2], []).append(sig)
    out = {}
    for n in want:
        if n in defs:
            out[n] = defs[n]
        elif n in decls:
            out[n] = max(set(decls[n]), key=decls[n].count)
    return out


def plain(sig, name):
    """A signature with types the context doesn't know as void *."""
    def fix(t):
        if t == "...": return t
        words = re.findall(r"[A-Za-z_]\w*", t)
        base = [w for w in words if w in KNOWN]
        if base and base[0] != "struct":
            return t
        ptr = t.count("*") or (1 if "[" in t else 0)
        nm = words[-1] if len(words) > 1 else ""
        return "void " + "*" * max(ptr, 1) + nm
    ret, args = sig
    a = [fix(x.strip()) for x in args.split(",")] if args and args != "void" else ["void"]
    r = ret if any(w in KNOWN for w in re.findall(r"\w+", ret)) else "void *"
    return f"{r}{'' if r.endswith('*') else ' '}{name}({', '.join(a)})"


def variables(names):
    out = {}
    want = set(names)
    files = [s for _, s in sources()] + [p.read_text() for p in (ROOT / "include").glob("*.h")]
    for s in files:
        for m in re.finditer(r"(?m)^\s*extern ([A-Za-z_][\w \*]*?[ \*])(D_[0-9A-F]{8})((?:\[[^\]]*\])*);", s):
            if m[2] in want and all(w in KNOWN for w in re.findall(r"[A-Za-z_]\w*", m[1])):
                out.setdefault(m[2], []).append(f"{m[1].strip()} {m[2]}{m[3]}".replace("* ", "*"))
    return {k: max(set(v), key=v.count) for k, v in out.items()}


def symbol(addr):
    for name, size in STRUCTS.items():
        base = int(name[2:], 16)
        if base <= addr < base + size:
            return name + (f" + 0x{addr - base:X}" if addr != base else "")
    return f"D_{addr:08X}"


def num(t):
    t = t.strip()
    return -int(t[1:], 0) if t.startswith("-") else int(t, 0)


def symbolize(body):
    """Hand-built addresses as symbols; short names to the full ones."""
    body = re.sub(r"\bfunc_([0-9A-F]{6})\b", r"func_00\1", body)
    body = re.sub(r"\bD_([0-9A-F]{6})\b", r"D_00\1", body)
    lines = body.split("\n")
    regs, at_label = {}, {}
    hi = re.compile(r"^(\s*(?:/\*.*?\*/)?\s*lui\s+)(\$\w+), \((0x[0-9A-F]+) >> 16\)")
    # $at set in the delay slot of a branch reaches its target
    for i, l in enumerate(lines):
        m = hi.match(l)
        if m and i and m[2] == "$at":
            b = re.search(r"\bb\w*\s+.*?(\.L\w+)\s*$", lines[i - 1])
            if b:
                at_label[b[1]] = (num(m[3]), i)
    for i, l in enumerate(lines):
        lab = re.match(r"\s*(\.L\w+):", l)
        if lab and lab[1] in at_label:
            regs["$at"] = at_label[lab[1]]
        m = hi.match(l)
        if m:
            regs[m[2]] = (num(m[3]), i)
            continue
        m = re.search(r"(?:\((0x[0-9A-F]+) & 0xFFFF\)|(-?0x[0-9A-F]+))\((\$at)\)", l)
        if m and "$at" in regs:
            top, where = regs["$at"]
            addr = num(m[1]) if m[1] else (top & 0xFFFF0000) + num(m[2])
            if addr < 0x100000:                     # (an offset too big for one instruction, not a place)
                continue
            sym = symbol(addr)
            lines[i] = l[:m.start()] + f"%lo({sym})($at)" + l[m.end():]
            lines[where] = re.sub(r"\(0x[0-9A-F]+ >> 16\)", f"%hi({sym})", lines[where])
            continue
        m = re.search(r"(-?0x[0-9A-F]+)\(\$gp\)", l)
        if m:
            lines[i] = l[:m.start()] + f"%gp_rel({symbol(GP + num(m[1]))})($gp)" + l[m.end():]
    body = "\n".join(lines)
    for name, size in STRUCTS.items():              # %hi(D_xxxxxx in the middle of a struct)
        base = int(name[2:], 16)
        body = re.sub(r"\bD_([0-9A-F]{8})\b(?! \+)", lambda m: symbol(int(m[1], 16))
                      if base < int(m[1], 16) < base + size else m[0], body)
    return body


def context(sigs, vars_, own, headers=()):
    pre = "#define PLATFORM_CTX\n#include \"object.h\"\n#include \"game.h\"\n#include \"options.h\"\n#include \"item.h\"\n#include \"motion.h\"\n#include \"thing.h\"\n"
    pre += "".join(f"#include \"{h}\"\n" for h in headers)
    r = subprocess.run(["cpp", "-P", "-I", str(ROOT / "include"), "-D__int128=long"], input=pre, capture_output=True, text=True)
    out = r.stdout
    have = set(re.findall(r"\b(D_[0-9A-F]{8}|func_[0-9A-F]{8})\b", out))
    out += "\n".join(f"extern {v};" for k, v in vars_.items() if k not in have) + "\n"
    out += "\n".join(plain(v, k) + ";" for k, v in sigs.items() if k not in have and k not in own) + "\n"
    out += "\n".join(own.values()) + "\n"
    return out


VEC3 = True          # three stores of [0], [1], [2] are a struct copy (f2draft.py: only where the fields are known to be floats)


def blocks(c):
    """goto to a tail another case shares (MWCC merged them): the tail written out where it's used."""
    for lab in dict.fromkeys(re.findall(r"goto (block_\d+);", c)):
        m = re.search(rf"(?m)^{lab}:\n", c)
        if not m:
            continue
        lead = re.match(r"(\s*(case \w+|default):\n)+", c[m.end():])    # labels don't belong to it
        i = m.end() + (lead.end() if lead else 0)
        depth, tail, ok = 0, [], False
        for line in c[i:].split("\n"):
            if depth == 0 and line.lstrip().startswith("}"):            # (`} else {` too)
                break
            depth += line.count("{") - line.count("}")
            if depth < 0 or len(tail) > 14:
                break
            tail.append(line)
            if depth == 0 and re.match(r"\s*(break|return\b.*|goto \w+);", line):
                ok = True
                break
        if not ok or any(re.match(r"\s*(case|default|block_)", t) for t in tail):
            continue
        base = len(tail[0]) - len(tail[0].lstrip())
        c = re.sub(rf"(?m)^(\s*)goto {lab};", lambda g: "\n".join(g[1] + t[base:] for t in tail), c)
        c = re.sub(rf"(?m)^{lab}:\n", "", c)
    return c


def inline(c):
    """Temporaries set once and used once right after go back in."""
    for _ in range(80):
        for m in re.finditer(r"(?m)^(\s*)((?:temp|var)_\w+) = (.+);\n(.*)$", c):
            t, nxt = m[2], m[4]
            if re.match(r"\s*(case|default|\}|block_)", nxt) or len(re.findall(rf"\b{t}\b", nxt)) != 1:
                continue
            uses = len(re.findall(rf"\b{t}\b", c))
            sets = len(re.findall(rf"(?m)^\s*{t} = ", c))
            # every value has to be used up by the line after it, or a later use would lose it
            pairs = len([x for x in re.finditer(rf"(?m)^\s*{t} = .+;\n(.*)$", c)
                         if len(re.findall(rf"\b{t}\b", x[1])) == 1 and not re.match(rf"\s*{t} = ", x[1])])
            if pairs != sets or uses != 1 + 2 * sets or t in m[3]:
                continue
            e = m[3] if re.fullmatch(r"[\w>\-\.\[\]]+|\w+\(.*\)", m[3]) else f"({m[3]})"
            new = re.sub(rf"\b{t}\b", lambda _: e, nxt, count=1)
            new = re.sub(r"= \((.*)\);$", lambda x: x[0] if any(x[1][:k].count(")") > x[1][:k].count("(") for k in range(len(x[1]) + 1)) else f"= {x[1]};", new)
            c = c[:m.start()] + new + c[m.end():]
            break
        else:
            return c
    return c


def vectors(c):
    """Three floats on the stack whose address is passed: a Vec3."""
    n = 0
    taken = set()
    for a in sorted({int(x, 16) for x in re.findall(r"&sp([0-9A-F]+)\b", c)}):
        w = [f"{a + 4 * i:X}" for i in range(3)]
        if a in taken or not re.search(rf"\bsp{w[1]}\b", c) and not re.search(rf"\bsp{w[2]}\b", c):
            continue
        if re.search(rf"(?m)^    (?!f32)[\w \*]+\bsp({w[0]}|{w[1]}|{w[2]});", c):
            continue
        n += 1
        v = "v" if n == 1 else f"v{n}"
        taken |= {a, a + 4, a + 8}
        c = re.sub(rf"(?m)^    f32 sp({w[0]}|{w[1]}|{w[2]});\n", "", c)
        c = re.sub(rf"&sp{w[0]}\b", f"&{v}.x", c)
        for i, x in enumerate("xyz"):
            c = re.sub(rf"\bsp{w[i]}\b", f"{v}.{x}", c)
        c = c.replace(") {\n", f") {{\n    Vec3 {v};\n", 1)
        c = re.sub(rf"FIELD\(&{v}\.x, s64, 0\) = \(s64\) ?FIELD\(&(D_\w+), s64, 0\);\s*{v}\.z = (?:\(f32\) ?)?FIELD\(&\1, f32, 8\);", rf"{v} = \1;", c)
        c = re.sub(rf"FIELD\(&{v}\.x, s64, 0\) = \(s64\) ?FIELD\(&(D_\w+), s64, 0\);\s*FIELD\(&{v}\.x, f32, 8\) = (?:\(f32\) ?)?FIELD\(&\1, f32, 8\);", rf"{v} = \1;", c)
    return c


def fields(c):
    """A field read into a temporary and only tested: read where it's used (nothing changes it between)."""
    for m in list(re.finditer(r"(?m)^\s*(temp_\w+) = ((?:\([us]\d+\) )?\w+->([\w\.]+)(?:\[\w+\])?);\n", c)):
        t = m[1]
        if len(re.findall(rf"\b{t} = ", c)) != 1 or re.search(rf"\b{t} = {re.escape(m[2])};", c) is None:
            continue
        a = re.search(rf"(?m)^\s*{t} = .*;\n", c)
        last = max((u.end() for u in re.finditer(rf"\b{t}\b", c)), default=0)
        last = c.find("\n", last)
        region = c[a.end():last]
        for _ in range(20):                                             # what returns doesn't come back
            r = re.sub(r"\{([^{}]*)\breturn\b[^;]*;\s*\}", lambda b: b[0] if re.search(rf"\b{t}\b", b[1]) else "<>", region)
            if r == region:
                break
            region = r
        lines = region.split("\n")
        busy = [i for i, l in enumerate(lines) if re.search(r"\bfunc_\w+\(|\b[A-Z_]{4,}\(", l) or re.search(rf"->{re.escape(m[3])}\b.*[^=!<>]=[^=]", l)]
        used = [i for i, l in enumerate(lines) if re.search(rf"\b{t}\b", l)]
        if not used or any(b < used[-1] for b in busy):
            continue
        c = c[:a.start()] + re.sub(rf"\b{t}\b", lambda _: m[2], c[a.end():]) if False else \
            c[:a.start()] + re.sub(rf"\b{t}\b", lambda _: m[2], c[a.end():last]) + c[last:]
    return c


def turn(e):
    """The opposite of a test made of comparisons joined by one kind of operator."""
    op = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
    j = "&&" if "&&" in e else "||" if "||" in e else None
    if j and ("&&" in e and "||" in e):
        return None
    out = []
    for x in e.split(f" {j} ") if j else [e]:
        x = x.strip()
        if x.startswith("(") and x.endswith(")"):
            x = x[1:-1]
        m = re.fullmatch(r"((?:->|[^()=<>!])+|(?:->|[^=<>!])*\)) (==|!=|<|>|<=|>=) ([\w\.]+)", x)
        if not m or (m[2] not in ("==", "!=") and re.search(r"\df$", m[3])):
            return None
        out.append(f"{m[1]} {op[m[2]]} {m[3]}")
    return (" || " if j == "&&" else " && ").join(out)


def empties(c):
    def f(m):
        e = turn(m[2])
        return m[0] if e is None else f"{m[1]}if ({e}) {{"
    c = re.sub(r"(?m)^(\s*)if \((.*)\) \{\n\s*\} else \{", f, c)
    return c


def block_at(c, i):
    """The end of the braces that open at i."""
    d = 0
    for k in range(i, len(c)):
        d += (c[k] == "{") - (c[k] == "}")
        if d == 0:
            return k
    return -1


def ternaries(c):
    """x = A; if (c) { x = B; } f(x): f(c ? B : A)."""
    for _ in range(40):
        for m in re.finditer(r"(?m)^( *)(var_\w+) = ([^;\n]+);\n\1if \(([^\n]*)\) \{\n\1    \2 = ([^;\n]+);\n\1\}\n([^\n]*)$", c):
            t, use = m[2], m[6]
            if len(re.findall(rf"\b{t}\b", use)) != 1 or re.match(rf"\s*{t} = ", use) or t in m[3] + m[4] + m[5]:
                continue
            e = f"(({m[4]}) ? {m[5]} : {m[3]})"
            u = re.sub(rf"\((?:s16|u8|u16)\) ?\((?:s16|u8|u16)\) ?{t}\b", t, use)
            u = re.sub(rf"\(s64\) ?\({t} << 0x30\) >> 0x30", t, u)
            u = re.sub(rf"\({t} & 0xFFFF\)", f"(u16){t}", u)
            u = re.sub(rf"\b{t}\b", lambda _: e, u)
            u = re.sub(r"\[\((.*)\)\]", r"[\1]", u)
            u = re.sub(r"= \((\(.*\) \? [^()]* : [^()]*)\);$", r"= \1;", u)
            c = c[:m.start()] + u + c[m.end():]
            break
        else:
            return c
    return c


def stores(c):
    """t = E; o->x = t; if (t < ...): the test reads o->x."""
    for m in list(re.finditer(r"(?m)^( *)(temp_\w+) = ([^;\n]+);\n\1((?:\w+->|v\d?\.)[\w\.\[\]]+) = (?:\(\w+\))?\2;\n(\1[^\n]*)$", c)):
        t = m[2]
        if len(re.findall(rf"\b{t}\b", c)) != 3 + len(re.findall(rf"\b{t}\b", m[5])) or not re.search(rf"\b{t}\b", m[5]):
            continue
        e = f"{m[1]}{m[4]} = {m[3]};\n" + re.sub(rf"\b{t}\b", lambda _: m[4], m[5])
        c = c.replace(m[0], e)
    c = re.sub(r"(?m)^( *)([\w\->\.\[\]]+) = \2 ([-+]) 1;", r"\1\2\3\3;", c)
    return re.sub(r"(?m)^( *)([\w\->\.\[\]]+) = \2 ([-+*/|&]) ([^;\n]+);", lambda m: f"{m[1]}{m[2]} {m[3]}= {m[4]};"
                  if not re.search(r" [-+] ", re.sub(r"\([^()]*(?:\([^()]*\)[^()]*)*\)", "", m[4])) and "func_" not in m[4] else m[0], c)


def switches(c):
    """if (x != 2) { if (x != 1) { A } else { B } } else { C }: a switch."""
    pos = 0
    while True:
        m = re.compile(r"(?m)^( *)if \(([\w\->\[\]\.]+) != (\w+)\) (\{)").search(c, pos)
        if not m:
            return c
        pos = m.end()
        ind, x, arms, at, end = m[1], m[2], [], m, None
        while True:
            e = block_at(c, at.end() - 1)
            k = re.compile(r"\} else \{").match(c, e)
            if not k:
                break
            f = block_at(c, k.end() - 1)
            arms.append((at[3], c[k.end():f]))
            end = end or f + 1
            body = c[at.end():e]
            at2 = re.compile(r"\n *if \(([\w\->\[\]\.]+)( )!= (\w+)\) (\{)").match(c, at.end())
            if not at2 or at2[1] != x:
                break
            e2 = block_at(c, at2.end() - 1)
            k2 = re.compile(r"\} else \{").match(c, e2)
            rest = c[block_at(c, k2.end() - 1) + 1:e] if k2 else "x"
            if rest.strip():
                break
            at = at2
        if len(arms) < 2 or not re.fullmatch(r"0x\w+|\d+", arms[0][0]):
            continue
        def arm(t):
            ls = [l for l in t.split("\n") if l.strip()]
            base = min((len(l) - len(l.lstrip()) for l in ls), default=0)
            ls = [ind + "    " + l[base:] for l in ls]
            if not ls or not re.match(r"\s*(return\b.*|break);", ls[-1]):
                ls.append(ind + "    break;")
            return "\n".join(ls) + "\n"
        t = f"{ind}switch ({x}) {{\n{ind}default:\n{arm(body)}"
        for v, b in reversed(arms):
            t += f"{ind}case {v}:\n{arm(b)}"
        c = c[:m.start()] + t + ind + "}" + c[end:]


def results(c):
    """`return 1;` / `return 0;` where MWCC jumps to a shared one."""
    m = re.search(r"(?m)^    (var_v0) = 0;\n(    if \(.*\) \{\n(?:        .*\n|block_\d+:\n)*?)(block_\d+:\n)?        \1 = 1;\n    \}\n    return \1;\n", c)
    if m:
        c = c[:m.start()] + m[2] + "        return 1;\n    }\n    return 0;\n" + c[m.end():]
        if m[3]:
            c = c.replace(f"goto {m[3][:-2]};", "return 1;")
    c = re.sub(r"    if \((.*)\) \{\n        if \((.*)\) \{\n            return 1;\n        \}\n\s*goto (block_\d+);\n    \}\n\3:\n",
               r"    if ((\1) && (\2)) {\n        return 1;\n    }\n", c)
    c = re.sub(r"    if \((.*)\) \{\n        if \((.*)\) \{\n((?:            .*\n)*?            return 1;\n        \}\n)\s*return 0;\n    \}\n    return 0;\n",
               lambda m: f"    if (({m[1]}) && ({m[2]})) {{\n" + re.sub(r"(?m)^    ", "", m[3]) + "    return 0;\n", c)
    return re.sub(r"\(\((.*?->type == 0)\) && \((func_\w+\([\w, ]*\)) != 0\)\)", r"(\1 && \2 != 0)", c)


def labels(c):
    """Case labels back to their switch's column."""
    d, out = 0, []
    for l in c.split("\n"):
        if re.match(r"\s*(case \w+|default):$", l):
            l = "    " * (d - 1) + l.strip()
        d += l.count("{") - l.count("}")
        out.append(l)
    return "\n".join(out)


def ends(c):
    """A void function that ends in a switch: its cases break out of it."""
    m = list(re.finditer(r"(?m)^    switch \(.*\) \{\n", c))
    if not c.startswith("void") or not m or not re.search(r"\n    \}\n\}\s*$", c) or re.search(r"(?m)^    (?!case |default:)\S", c[m[-1].end():].rsplit("\n    }\n}", 1)[0]):
        return c
    a, b = c[:m[-1].end()], c[m[-1].end():]
    b = re.sub(r"(?m)^        return;$", "        break;", b)
    b = re.sub(r"(?ms)^        switch \([^\n]*\) \{\n.*?^        \}\n(?=        break;|    \})",
               lambda x: re.sub(r"(?m)^            return;$", "            break;", x[0]), b)
    for _ in range(12):
        n = re.sub(r"\n\s*return;(\n\s*\}(?:\n\s*\})*\n        break;)", r"\1", b)
        if n == b:
            break
        b = n
    b = re.sub(r"(?m)^    default:\n(?=        break;)", "", b)
    b = re.sub(r"(        break;\n)\1+", r"\1", b)
    if not re.search(r"        break;\n    \}\n\}\s*$", b):
        b = re.sub(r"\n    \}\n\}\s*$", "\n        break;\n    }\n}\n", b)
    return a + b


def tidy(c, name):
    c = re.sub(r"/\*.*?\*/", "", c, flags=re.S)
    c = re.sub(r"M2C_FIELD\((.+?), (M2C_UNK|[\w ]+?) (\*+), (-?(?:0x)?[0-9A-F]+)\)",
               lambda m: f"FIELD({m[1]}, {'s16' if m[2] == 'M2C_UNK' else m[2]}{' ' + m[3][1:] if len(m[3]) > 1 else ''}, {m[4]})", c)
    c = c.replace("M2C_UNK", "s16")
    c = re.sub(r"\(\(s64\) \((.+?) << 0x38\) >> 0x38\)", r"(s8) \1", c)
    c = re.sub(r"\(\(s64\) \(\(s64\) (\w+) << 0x30\) >> 0x30\)", r"\1", c)
    c = re.sub(r"\(\(s64\) \((.+?) << 0x30\) >> 0x30\)", r"(s16) \1", c)
    c = re.sub(r"(?m)^    \w+ = saved_reg_\w+;\n", "", c)
    c = re.sub(r"[ \t]+\n", "\n", c)
    c = re.sub(r"\b(0x[0-9A-F]+|\d+)U\b", r"\1", c)
    c = re.sub(r"0xFFF7FFFF", "~0x80000", c)
    c = re.sub(r"(?<!\(s8\) )(?<!\(s8\))(func_(?:0055C030|00631060|00543460)\([^()]*\)) != 0", r"\1", c)
    c = re.sub(r"(o->unk92) = \1 ([-+]) ", r"\1 \2= ", c)
    c = c.replace("o->unk92 -= 0x8000", "o->unk92 += -0x8000")
    c = re.sub(r"\(s8\) ?(func_0055C030|func_00631060)\(", r"\1(", c)
    c = re.sub(r"0xFBFFFFFF", "~0x04000000", c)
    c = re.sub(r"case (\d\d+):", lambda m: f"case 0x{int(m[1]):X}:", c)
    c = re.sub(r"case 0x(\d):", r"case \1:", c)
    c = re.sub(r"(?m)^(\s*)(case \w+|default):\n(\s*)\}\n", r"\3}\n\1\2:\n", c)      # a label at the end of a block
    # m2c lists cases in the order of the compares, which is the reverse of the source's
    c = re.sub(r"(?m)(?:^ *case \w+:\n){2,}", lambda m: m[0] if re.match(r"\s*case (\w+):\n\s*case (?!\1)", m[0]) and
               int(re.findall(r"case (\w+)", m[0])[0], 0) < int(re.findall(r"case (\w+)", m[0])[-1], 0)
               else "".join(reversed(m[0].splitlines(True))), c)
    c = vectors(c)
    c = re.sub(r"&(D_\w+) \+ \((\w+|\([^()]*(?:\([^()]*(?:\([^()]*\)[^()]*)*\)[^()]*)*\)) \* 8\)", r"&\1[\2]", c)
    c = blocks(c)
    # the action's step, read once and counted on
    for t in set(re.findall(r"(?m)^\s*(temp_\w+) = o->act\[[123]\];\n\s*switch \(\1\)", c)):
        f = re.search(rf"{t} = (o->act\[[123]\]);", c)[1]
        used = len(re.findall(rf"\b{t}\b", c))
        n = 3 + len(re.findall(rf"{re.escape(f)} = {t} \+ 1;", c))
        if used == n:
            c = re.sub(rf"(?m)^\s*{t} = {re.escape(f)};\n", "", c)
            c = c.replace(f"switch ({t})", f"switch ({f})").replace(f"{f} = {t} + 1;", f"{f}++;")
            c = re.sub(rf"(?m)^    [\w \*]+?\b{t};\n", "", c)
    c = re.sub(r"(o->act\[\d\]) \+= 1;", r"\1++;", c)
    c = stores(ternaries(switches(empties(fields(inline(c))))))
    stop = (r"(\w+)->unk54F = 0;\s*\1->unk548 &= ~1;\s*\1->act\[0\] = 1;\s*\1->act\[1\] = 0;\s*\1->act\[2\] = 1;"
            r"\s*\1->act\[3\] = 0;\s*func_00635920\(\1\);\s*func_005A4490\(\1, 0x2050, 0\.0f, ([\w\.]+)\);\s*func_0055C4E0\(\1\);")
    c = re.sub(stop, lambda m: f"TAKE_STOP({m[1]});" if m[2] == "10.0f" else f"TAKE_STOP_IN({m[1]}, {m[2]});", c)
    c = re.sub(r"(\w+)->act\[0\] = 1;\s*\1->act\[1\] = (\w+);\s*\1->act\[2\] = 0;\s*\1->act\[3\] = 0;\s*func_00635920\(\1\);", r"GO_ON(\1, \2);", c)
    c = re.sub(r"(\w+)->act\[0\] = 1;\s*\1->act\[1\] = (\w+);\s*\1->act\[2\] = (\w+);\s*\1->act\[3\] = (\w+);\s*func_00635920\(\1\);", r"GO_ON_AT(\1, \2, \3, \4);", c)
    c = re.sub(r"(\w+)->unk4E4\[0\] = 0(?:\.0f)?;\s*\1->unk4E4\[1\] = 0(?:\.0f)?;\s*\1->unk4E4\[2\] = 0(?:\.0f)?;", r"NO_STEP(\1);", c)
    for t in set(re.findall(r"(?m)^    [\w \*]+?\b((?:temp|var)_\w+);$", c)):
        if len(re.findall(rf"\b{t}\b", c)) == 1:
            c = re.sub(rf"(?m)^    [\w \*]+?\b{t};\n", "", c)
    c = re.sub(r"\(\((\w+ [!=]= [\w]+)\)\)", r"(\1)", c)
    c = re.sub(r"\((?:s32|u32)\) (?=\w+->act\[)", "", c)
    c = re.sub(r"\(([us]\d+|f32)\) (?=[\w\(])", r"(\1)", c)
    c = re.sub(r"(DrawObjFull \*)(temp_\w+);\n((?:    [^\n=]*;\n)*)\n    \2 = (func_006350A0\(o\)|func_\w+\(o\));", r"\1\2 = \4;\n\3", c)
    c = re.sub(r"\n\n+(\s*(?:case|default|\}))", r"\n\1", c)
    c = re.sub(r"\{\n\n+", "{\n", c)
    c = re.sub(r"\(D_00306590\.unkC == 0\) \? (0x\w+|\d+) : (0x\w+|\d+)\b(?!\.)",
               lambda m: f"FRAMES({int(m[1], 0)})" if int(m[1], 0) // 2 == int(m[2], 0) else m[0], c)
    c = re.sub(r"\((FRAMES\(\d+\))\)", r"\1", c)
    c = re.sub(r"(?m)^( *)(\S+)\[0\] = (\S+)\[0\];\n *\2\[1\] = \3\[1\];\n *\2\[2\] = \3\[2\];\n",
               r"\1*(Vec3 *)\2 = *(Vec3 *)\3;\n", c) if VEC3 else c
    c = re.sub(r"\(f32\) ?\(u16\) ?(o->unk\w+)", r"(\1 & 0xFFFF)", c)
    c = re.sub(r"(?m)^( *)(o->unk12--;)\n( *temp_\w+ = )\(f32\) ?(FRAMES\(\d+\);)$", r"\3\4\n\1\2", c)
    c = re.sub(r"- \(f32\) ?o->unk12", "- o->unk12", c)
    c = re.sub(r"\+ 0x7FFF\) \+ 1\b|\+ 0x7FFF \+ 1\b", lambda m: "+ 0x8000)" if m[0].startswith("+ 0x7FFF)") else "+ 0x8000", c)
    c = re.sub(r"< 0x8001\b", "<= 0x8000", c)
    c = re.sub(r"(?m)^ *(temp_\w+) = ([\w\->]+);\n( *)\2 = \1 ([-+]) 1;\n(.*)\b\1\b(.*)$",
               lambda m: m[0] if m[1] in m[5] + m[6] or not m[5].strip().startswith("if") else f"{m[5]}{m[2]}{m[4]}{m[4]}{m[6]}", c)
    for m in list(re.finditer(r"(?m)^ *(temp_\w+) = (&\w+->\w+);\n", c)):
        if len(re.findall(rf"\b{m[1]} = ", c)) == 1:
            c = c.replace(m[0], "", 1)
            c = re.sub(rf"\b{m[1]}\b", m[2], c)
            c = re.sub(rf"(?m)^    [\w \*]+{re.escape(m[2])};\n", "", c)
    c = re.sub(r"(?m)^( *)([\w\->\.]+)\[0\] \+= (v\d?)\.x;\n *\2\[1\] \+= \3\.y;\n *\2\[2\] \+= \3\.z;$", r"\1vec_add(\2, (f32 *)&\3);", c)
    c = re.sub(r"(FIELD\([^;\n]*?, (\w+), 0x\w+\)) = \(\2\) ?\(\1 ([-+]) ([^;\n]*)\);", r"\1 \3= \4;", c)
    c = ends(labels(results(c.strip() + "\n")))
    for t in set(re.findall(r"(?m)^    [\w \*]+?\b((?:temp|var)_\w+);$", c)):
        if len(re.findall(rf"\b{t}\b", c)) == 1:
            c = re.sub(rf"(?m)^    [\w \*]+?\b{t};\n", "", c)
    c = re.sub(r"\{\n\n+", "{\n", c)
    return re.sub(r"(?m)^(\w.*\{\n(?:    [\w \*]+\w;\n)+)(?=    \S)", r"\1\n", c)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target")
    ap.add_argument("out")
    ap.add_argument("--proto", default="void @(DrawObjFull *o)")
    ap.add_argument("--sig", action="append", default=[], help="a prototype for one of the functions or a callee")
    ap.add_argument("--include", action="append", default=[], help="another header of include/")
    ap.add_argument("func", nargs="+")
    a = ap.parse_args()
    t = a.target.split(".")[1]
    asm = ROOT / "asm/SLPM_654.28" / t
    text = asm / "text.s"
    bodies = {}
    for f in a.func:
        b = symbolize(draft.cut(text, f))
        tb = draft.jump_tables(asm, b)
        for x in sorted(set(re.findall(r"\.word \.L([0-9A-F]{8})", tb))):
            if not re.search(rf"^\s*\.L{x}:", b, re.M):
                b = re.sub(rf"(?m)^(\s*/\* [0-9A-F]+ {x} )", rf".L{x}:\n\1", b, count=1)
        bodies[f] = re.sub(r"/\*.*?\*/", "", b), tb
    calls = set(re.findall(r"\bfunc_[0-9A-F]{8}\b", "".join(b for b, _ in bodies.values())))
    data = set(re.findall(r"\bD_[0-9A-F]{8}\b", "".join(b for b, _ in bodies.values())))
    sigs = signatures(calls)
    vars_ = variables(data)
    own = {f: a.proto.replace("@", f) + ";" for f in a.func}
    for x in a.sig:
        f = re.search(r"func_\w+", x)[0]
        if f in own:
            own[f] = x.rstrip(";") + ";"
        else:
            sigs[f] = (x[:x.index(f)].strip(), x[x.index("(") + 1:x.rindex(")")])
    ctx = context(sigs, vars_, own, a.include)
    out, missing = [], sorted(c for c in calls if c not in sigs and c not in own)
    with tempfile.TemporaryDirectory() as d:
        cp = Path(d) / "ctx.c"
        cp.write_text(ctx)
        for f, (b, tb) in bodies.items():
            sp = Path(d) / "f.s"
            sp.write_text(draft.PRELUDE + b + tb)
            r = subprocess.run([sys.executable, str(ROOT.parent / "m2c/m2c.py"), "--target", "mipsee-mwcc-c", "--valid-syntax",
                                "--no-cache", "--pointer-style", "right", "--globals", "none", "--context", str(cp), str(sp)],
                               capture_output=True, text=True)
            if r.returncode or not r.stdout.strip():
                print(f"{f}: m2c failed: {r.stderr.strip()[-300:] or r.stdout[-300:]}", file=sys.stderr)
                if "syntax" in r.stderr.lower():
                    print(ctx[-3000:], file=sys.stderr)
                    break
                continue
            out.append(tidy(r.stdout, f))
    Path(a.out).write_text("\n".join(out))
    print(f"{len(out)} drafts; no signature known: {' '.join(missing) or 'none'}")
    unk = sorted(x for x in data if x not in vars_ and x not in STRUCTS)
    print("no declaration known:", " ".join(unk) or "none")


if __name__ == "__main__":
    main()
