#!/usr/bin/env python3
"""f2args.py part [func...]: which argument registers each function of File 2 takes, from all its code: what is read before it is written, and what is handed on untouched to a function that takes it (m2c sees
only the first). args(part) gives {func: (how many in a0-a7, how many in f12-f19)}; kept in build/f2auto/args_<part>.json."""
import json
import re
import sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
INT = {f"$a{i}": i for i in range(4)} | {f"$t{i}": 4 + i for i in range(4)}
FL = {f"$f{12 + i}": 8 + i for i in range(8)}
REG = INT | FL
STORES = re.compile(r"^(sb|sh|sw|sd|sq|swc1|sqc2|swl|swr|sdl|sdr)$")
NODEST = re.compile(r"^(b\w*|j|jr|jal|jalr|c\.\w+\.s|mt\w+|sync\S*|nop|break|syscall|div\w*|cache|pref)$")
KEEP = 0xFFFF


def tables(part):
    """{address of a jump table: the addresses in it}, main's and the like included"""
    out = {}
    for o in dict.fromkeys(("main", "submain", part)):
        for p in (R / f"asm/SLPM_656.92/{o}").glob("data/*.s"):
            for m in re.finditer(r"(?ms)^dlabel jtbl_([0-9A-F]+)\n(.*?)^enddlabel", p.read_text()):
                out[int(m[1], 16)] = [int(w, 16) for w in re.findall(r"\.word 0x([0-9A-F]{8})", m[2])]
    return out


def blocks(text, part, T):
    """{func: [(reads, writes, call or None, [targets], falls through)]} one entry an instruction"""
    out = {}
    for p in re.split(r"(?m)^(?=nonmatching )", text)[1:]:
        m = re.search(r"(?m)^glabel (\w+)\s*$", p)
        if not m: continue
        ins, lab, at = [], {}, {}
        for l in p.splitlines():
            if q := re.match(r"\s*(\.L\w+):", l): lab[q[1]] = len(ins); continue
            q = re.match(r"\s*/\* \w+ (\w+) \w+ \*/\s+(\S+)\s*(.*?)\s*(?:/\*.*)?$", l)
            if q: at[int(q[1], 16)] = len(ins); ins.append((q[2], [x.strip() for x in q[3].split(",")] if q[3] else []))
        o = []
        # (sprintf and its like put every argument register away: only what they name counts)
        away = {k for k, (op, a) in enumerate(ins[:40]) if op in ("sd", "swc1", "sq", "sw") and len(a) == 2 and a[0] in REG and "($sp)" in a[1]}
        if len(away) < 4: away = set()
        for k0, (op, a) in enumerate(ins):
            if k0 in away: o.append((0, 0, None, [], False, False, False)); continue
            rd = wr = 0
            regs = [re.findall(r"\$\w+", x) for x in a]
            if STORES.match(op) or NODEST.match(op) or op == "ctc1":
                for k, x in enumerate(regs):
                    for y in x:
                        if op in ("mtc1", "ctc1") and k == 1: wr |= 1 << REG[y] if y in REG else 0
                        else: rd |= 1 << REG[y] if y in REG else 0
            else:
                for k, x in enumerate(regs):
                    for y in x:
                        if y in REG:
                            if k == 0 and "(" not in a[0]: wr |= 1 << REG[y]
                            else: rd |= 1 << REG[y]
                if op in ("movz", "movn", "movt.s", "movf.s"): rd |= wr
            call = None
            if op in ("jal", "j") and a and not a[0].startswith(".L"):
                call = a[0]
            t = [lab[x] for x in a if x in lab]
            if op == "jr" and a != ["$ra"]: t = "all"
            stop = op in ("b", "j", "jr")
            o.append((rd, wr, call, t, op == "jal" or op == "jalr", stop, op.startswith("b") and op.endswith("l") and op not in ("bal",)))
        # (a jump table's targets have no label in this listing)
        far = {at[w] for x in set(re.findall(r"\bjtbl_([0-9A-F]+)", p)) for w in T.get(int(x, 16), []) if w in at}
        out[m[1]] = (o, sorted(far or set(lab.values())))
    return out


def live(o, labs, need, name):
    n = len(o)
    inn = [0] * (n + 2)
    for _ in range(40):
        ch = False
        for i in range(n - 1, -1, -1):
            rd, wr, call, t, jal, stop, likely = o[i]
            if jal or stop or t:                                   # with the delay slot at i + 1
                nxt = 0 if stop else inn[i + 2] if i + 2 <= n else 0
                if jal: nxt = 0 & nxt if False else nxt & ~KEEP      # (a call destroys them)
                for x in labs if t == "all" else t: nxt |= inn[x]
                if call: nxt |= need.get(call, need.get(call.replace("func_", "func_00") if len(call) == 11 else call, 0))
                if i + 1 < n:
                    r2, w2 = o[i + 1][:2]
                    nxt = nxt & ~w2 | r2
                v = nxt | rd
            else:
                v = inn[i + 1] & ~wr | rd
            if v != inn[i]: inn[i] = v; ch = True
        if not ch: break
    return inn[0]


def written(texts):
    """{func: the registers it changes, what it calls included}, m2c's names"""
    W, calls = {}, {}
    for text in texts:
        for p in re.split(r"(?m)^(?=nonmatching )", text)[1:]:
            m = re.search(r"(?m)^glabel (\w+)\s*$", p)
            if not m: continue
            w, c = set(), set()
            for q in re.finditer(r"(?m)^\s*/\* \w+ \w+ \w+ \*/\s+(\S+)[ \t]*([^\n/]*)", p):
                op, a = q[1], [x.strip() for x in q[2].split("#")[0].split(",")]
                if op in ("jal", "j") and not a[0].startswith(".L"): c.add(a[0] if len(a[0]) != 11 else a[0].replace("func_", "func_00"))
                elif op == "jalr" or op == "jr" and a[0] != "$ra" and "jtbl" not in p: w.add("*")
                elif not STORES.match(op) and not NODEST.match(op) and a[0].startswith("$"): w.add(a[0][1:])
                elif op in ("mtc1", "ctc1") and len(a) > 1: w.add(a[1][1:])
                elif op == ".word": w |= {f"f{int(a[0], 16) >> 6 & 31}"} if a[0].startswith("0x46") else {"*"}
            W[m[1]] = w; calls[m[1]] = c
    for _ in range(40):
        ch = 0
        for f, c in calls.items():
            n = len(W[f])
            for g in c: W[f] |= W.get(g, {"*"})
            ch += len(W[f]) != n
        if not ch: break
    sub = {f"t{i}": f"a{4 + i}" for i in range(4)}
    out = {f: sorted(sub.get(x, x) for x in w) for f, w in W.items() if "*" not in w}
    return out | {f.replace("func_00", "func_"): w for f, w in out.items() if f.startswith("func_00")}


def returned(texts):
    """{func: "v0" or "f0"}: whose result a caller reads"""
    out = {}
    for text in texts:
        L = [q for q in re.finditer(r"(?m)^(?:\s*/\* \w+ \w+ \w+ \*/\s+(\S+)[ \t]*([^\n/]*)|\s*(\.L\w+):|(glabel|endlabel) (\w+))", text)]
        for i, q in enumerate(L):
            if q[1] != "jal": continue
            f = q[2].strip().split()[0]
            f = f.replace("func_", "func_00") if len(f) == 11 else f
            dead = set()
            for k in list(range(i + 2, min(i + 40, len(L)))):
                r = L[k]
                if r[4]: break
                if r[3]: continue
                a = [x.strip() for x in r[2].split("#")[0].split(",")]
                op = r[1]
                src = a if STORES.match(op) or NODEST.match(op) else a[1:]
                if op in ("mtc1", "ctc1"): src = a[:1]
                for g in ("v0", "f0"):
                    if g not in dead and any(re.search(rf"\${g}\b", x) for x in src): out.setdefault(f, set()).add(g)
                if op in ("jal", "jalr", "j", "jr", "b") and not L[k - 1][1] in ("jal", "jalr", "j", "jr", "b"):
                    r2 = L[k + 1] if k + 1 < len(L) else None                # (its delay slot still counts)
                    if r2 and r2[1]:
                        a2 = [x.strip() for x in r2[2].split("#")[0].split(",")]
                        for g in ("v0", "f0"):
                            if g not in dead and any(re.search(rf"\${g}\b", x) for x in (a2 if STORES.match(r2[1]) else a2[1:])): out.setdefault(f, set()).add(g)
                    break
                if not STORES.match(op) and not NODEST.match(op): dead |= {g for g in ("v0", "f0") if a[0] == f"${g}"}
                if len(dead) == 2: break
    # (a tail call hands its result on)
    for _ in range(6):
        for text in texts:
            for q in re.finditer(r"(?ms)^glabel (\w+)\n(.*?)^endlabel", text):
                if q[1] in out and (m := re.search(r"\bj(?:al)?\s+(func_\w+)[^\n]*\n(?:[^\n]*\n){0,8}\Z", q[2])) and not re.search(r"\$(?:v0|f0), ", q[2][m.end():]):
                    g = m[1]; g = g.replace("func_", "func_00") if len(g) == 11 else g
                    out.setdefault(g, set()).update(out[q[1]])
    return {k: sorted(v) for k, v in out.items()}


def args(part, fresh=False):
    f = R / f"build/f2auto/args_{part}.json"
    src = [R / f"asm/SLPM_656.92/{o}/text.s" for o in dict.fromkeys(("main", "submain", part))]
    if f.exists() and not fresh and f.stat().st_mtime > max(p.stat().st_mtime for p in src):
        return {k: tuple(v) for k, v in json.loads(f.read_text()).items()}
    f.parent.mkdir(parents=True, exist_ok=True)
    (f.parent / f"keep_{part}.json").write_text(json.dumps(written([p.read_text() for p in src])))
    (f.parent / f"ret_{part}.json").write_text(json.dumps(returned([p.read_text() for p in src])))
    F = {}
    T = tables(part)
    for p in src: F.update(blocks(p.read_text(), part, T))
    need = {k: 0 for k in F}
    # what has C already says it itself (File 2's names: the port's generated sources)
    known = {}
    for c in (R.parent / "outbreak-pc/build/f2/gen/src").rglob("*.c"):
        if c.parent.name in ("main", "submain", part) and not c.name.startswith("f2"):   # (the drafts of f2auto.py have it from here)
            for m in re.finditer(r"(?m)^(?!return|else)[A-Za-z_][\w \*]*?\b(func_[0-9A-F]{8})\(([^(){};]*)\) ?\{", c.read_text()):
                ps = [x.strip() for x in m[2].split(",") if x.strip() not in ("", "void")]
                fl = sum(1 for x in ps if re.match(r"(const )?f32 \w", x))
                known[m[1]] = (1 << min(8, len(ps) - fl)) - 1 | ((1 << fl) - 1) << 8     # (more than 8: on the stack)
    # by the code alone, bit by bit: what a test has to compare
    pure = {k: 0 for k in F}
    for _ in range(30):
        ch = 0
        for k, (o, labs) in F.items():
            v = live(o, labs, pure, k)
            if v != pure[k]: pure[k] = v; ch += 1
        if not ch: break
    (f.parent / f"live_{part}.json").write_text(json.dumps(pure))
    for _ in range(30):
        ch = 0
        for k, (o, labs) in F.items():
            v = known[k] if k in known else live(o, labs, need, k)
            if v != need[k]: need[k] = v; ch += 1
        if not ch: break
    out = {}
    for k, v in need.items():
        out[k] = (max([i + 1 for i in range(8) if v >> i & 1] or [0]), max([i + 1 for i in range(8) if v >> (8 + i) & 1] or [0]))
    f.parent.mkdir(parents=True, exist_ok=True)
    f.write_text(json.dumps(out))
    return out


if __name__ == "__main__":
    A = args(sys.argv[1], True)
    T = json.loads((R / f"build/f2auto/ret_{sys.argv[1]}.json").read_text())
    for x in sys.argv[2:]: print(x, A.get(x if x.startswith("func") else "func_" + x), T.get(x if x.startswith("func") else "func_" + x))
    print(len(A), "functions")
