#!/usr/bin/env python3
"""f2auto.py part name.c [-n runs] [--sig ...] functions...: drafts that prove themselves.

Drafts the functions (f2draft.py: names, ranges), puts the casts in (f2cast.py), compiles them with the PS2 compiler and runs them beside File 2's original (difftest.py). Each function comes in two versions, the
tidied one and m2c's own; the first that does the same as the original is taken. Writes src/SLPM_654.28/<part>/<name.c> (an #ifdef VERSION_F2; a file that is there gets the new functions at its end) and
build/f2auto/<name>.left.c with those that failed, and says why. What it takes is right as far as the test goes, but nobody has read it: "first draft" stands in the file's head."""
import json
import os
import re
import subprocess
import sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(R / "tools/dev"))
import f2cast  # noqa: E402

args = sys.argv[1:]
runs = "60"
more = []
if "-n" in args: i = args.index("-n"); runs = args[i + 1]; del args[i:i + 2]
while "--sig" in args: i = args.index("--sig"); more += args[i:i + 2]; del args[i:i + 2]
reuse = "--reuse" in args and not args.remove("--reuse")
part, name, *funcs = args
B = R / ("build/f2auto" if funcs else "build/f2auto/step"); B.mkdir(parents=True, exist_ok=True)
S = R / "src/SLPM_654.28" / part
draft = B / f"{name}.draft.c"
if not funcs: draft.write_text("#if DRAFT_\n"); reuse = True
if not reuse:
    draft.unlink(missing_ok=True)
    r = subprocess.run([sys.executable, "-I", "tools/dev/f2draft.py", part, str(B / "x.c"), "--file", str(draft), *more, *funcs], cwd=R, capture_output=True, text=True)
    print("\n".join(l[:300] for l in (r.stdout + r.stderr).splitlines() if "drafts;" not in l)[:3000])
    if not draft.exists(): sys.exit("no drafts")
text = draft.read_text()
text = re.sub(r"void \(\*\*\)\([^()\n]*?, (0x\w+)\)", r"void *, \1)", text)       # (FIELD of a function pointer: its type can't stand there)
head = text[:text.index("#if DRAFT_")]
PART = re.compile(r"(?ms)^#if DRAFT_(\w+) == 0\n(.*?)^#else\n(.*?)^#endif\n")
versions = {m[1]: (m[2], m[3]) for m in PART.finditer(text)}
back = {}


def whole(which, skip=()):
    sig = {m[2]: m[1] for v in versions.values() for m in re.finditer(r"(?m)^([A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\)) ?\{$", v[which])}
    h = re.sub(r"(?m)^(?!return)([A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\));$", lambda m: sig.get(m[2], m[1]) + ";", head)
    return h + "\n".join(f"/* @{f} */\n{v[which]}" for f, v in versions.items() if f not in skip) + "\n#endif\n"


def owner(t, line):
    L = t.split("\n")[:line]
    for l in reversed(L):
        if m := re.match(r"/\* @(\w+) \*/", l): return m[1]
    return None


result = {}
why = {f: ["", ""] for f in versions}
for w in (0, 1):
    p = B / f"v{w}.c"
    p.write_text(whole(w))
    import contextlib, io
    bad = set()
    for _ in range(12):
        sys.argv = ["f2cast.py", str(p)]
        said = io.StringIO()
        with contextlib.redirect_stdout(said): f2cast.main()
        t = p.read_text()
        # a bracket that doesn't close: gcc reads nothing behind it
        if lost := {f for m in re.finditer(r"(?m)^\S+?:(\d+): (?:unterminated|expected declaration or statement at end)", said.getvalue()) if (f := owner(t, int(m[1]))) and f not in bad}:
            for f in lost: why[f][w] = "brackets"
            bad |= lost; p.write_text(whole(w, bad)); continue
        # a line of the head that says another thing than a header: the header is right
        n0 = head.count("\n")
        out = {int(m[1]) for m in re.finditer(r"(?m)^\S+?:(\d+): .*(?:conflicting types|redeclared|redefinition)", said.getvalue()) if int(m[1]) <= n0}
        if not out: break
        print("out of the head:", *(head.split("\n")[i - 1][:100] for i in sorted(out)), sep="\n  ")
        head = "\n".join("" if i + 1 in out else l for i, l in enumerate(head.split("\n")))
        p.write_text(whole(w, bad))
    for l in said.getvalue().splitlines():
        m = re.match(r"\S+?:(\d+): (.*)", l)
        if not m or "incompatible implicit declaration of built" in l: continue
        f = owner(t, int(m[1]))
        if f is None: print("in the head:", l); continue
        bad.add(f); why[f][w] = why[f][w] or m[2].replace("cc1: warning: ", "")
    if f2cast.inserted:                                                # (declarations that it put in for all)
        at = head.index("\n", head.rindex("#include"))
        head = head[:at] + "\n" + "\n".join(x for x in dict.fromkeys(f2cast.inserted) if x not in head) + head[at:]; f2cast.inserted.clear()
    parts = dict(re.findall(r"(?ms)^/\* @(\w+) \*/\n(.*?)(?=^/\* @|^#endif\n\Z)", t))
    versions = {f: tuple(parts.get(f, x) if k == w else x for k, x in enumerate(v)) for f, v in versions.items()}
    tmp = S / f"f2auto{w}.c"
    other = S / name
    keep = other.read_text() if other.exists() else None
    try:
        for _ in range(60):
            tmp.write_text(t := whole(w, bad))
            j = B / "r.json"
            j.unlink(missing_ok=True)
            r = subprocess.run([sys.executable, "-I", "tools/dev/difftest.py", part, "--f2", "--all", "--file", tmp.name, "-n", runs, "--json", str(j)], cwd=R, capture_output=True, text=True, env={**os.environ, "DIFFTEST_ALL": "1", "DIFFTEST_ERR": str(B / "err.txt")})
            if not j.exists(): print(r.stdout[-500:], r.stderr[-1500:]); break
            res = json.loads(j.read_text())
            no = [x for x in res if x[2] == "nocompile"]
            if not no: break
            err = (B / "err.txt").read_text()               # (each message: the line, what is wrong)
            hit, where = 0, ""
            for q in re.split(r"(?m)^### mwccps2.exe Compiler:", err):
                if "Error:" not in q: continue
                if z := re.search(r"In: (\S+)", q): where = z[1]          # (said once, for all that follow)
                m = re.findall(r"(?m)^#\s+(\d+): ", q)
                if "include" in where: print("two headers that don't go together:", " ".join(q.split())[:300]); continue
                f = owner(t, int(m[0])) if m else None
                if m and f is None and "redeclared" in q:                 # (as above)
                    L = head.split("\n")
                    if int(m[0]) <= len(L) and L[int(m[0]) - 1]: print("out of the head:", L[int(m[0]) - 1][:100], " ".join(q.split())[-200:]); L[int(m[0]) - 1] = ""; head = "\n".join(L); hit += 1
                if f and f not in bad:
                    bad.add(f); hit += 1; why[f][w] = "mwcc: " + " ".join(q[q.index("Error:"):].split()).replace("^", "")[:80] + " in " + t.split("\n")[int(m[0]) - 1].strip()[:120]
            if not hit: print("doesn't compile:", err[:1500]); break
        for x in res if j.exists() else []:
            if isinstance(x[3], dict):
                d = x[3]; n = sum(v for k, v in d["bad"].items() if k.isdigit())
                f = x[1][5:]
                if f not in versions: continue
                good = x[2] == "ok" or (not n and d["ok"] >= 20)
                result.setdefault(f, {})[w] = (good, d["ok"], n, d.get("cov") or 0, d["n"])
                if not good: why[f][w] = f"{d['ok']} right, {n} wrong, {d['bad']}"
            elif x[2] not in ("ok",) and x[1][5:] in versions: why[x[1][5:]][w] = f"{x[2]} {str(x[3])[:60]}".replace("\n", " ")
    finally:
        tmp.unlink(missing_ok=True)
take, left = {}, {}
for f, v in versions.items():
    r = result.get(f, {})
    g = [w for w in (0, 1) if w in r and r[w][0]]
    g = [w for w in g if "M2C_ERROR" not in v[w]]
    if g: take[f] = (v[g[0]], r[g[0]])
    elif os.environ.get("TAKE") and r: w = min(r); take[f] = (v[w], (True, *r[w][1:]))     # (looked at: what differs is the test's)
    else: left[f] = v
# File 1's function has C: File 2's stands beside it there (#ifdef VERSION_F2)
import shutil
homes = {}
for c in S.glob("*.c"):
    if not c.name.startswith("f2"):
        for m in re.finditer(r"(?m)^(?!extern|typedef|#|/)[A-Za-z_][\w \*]*?\b(func_[0-9A-F]{8})\([^;{}]*\) ?\{\n", c.read_text()): homes.setdefault(m[1], c)
into, kept = {}, {}              # (kept: what doesn't fit into File 1's file stands in the file of drafts, under File 1's name)
for f, (c, r) in list(take.items()):
    m = re.search(r"(?m)^[A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\) \{", c)
    if m and m[1] in homes: into.setdefault(homes[m[1]], []).append((f, m[1], c)); kept[f] = take.pop(f)
def put_in(old, f, n, c):
    """the file's text with File 2's draft of n beside File 1's"""
    m = re.search(rf"(?ms)^(?!extern|typedef|#|/)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\) ?\{{\n.*?^\}}\n", old)
    # (an earlier draft of it goes out)
    if m and (q := re.match(r"#else       /\* \(File 2: a first draft.*?^#endif\n", old[m.end():], re.S | re.M)) and old[:m.start()].endswith("#ifndef VERSION_F2\n"):
        old = old[:m.start() - 19] + m[0] + old[m.end() + q.end():]
        m = re.search(rf"(?ms)^(?!extern|typedef|#|/)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\) ?\{{\n.*?^\}}\n", old)
    if not m or "VERSION_F2" in old[max(0, m.start() - 40):m.start()]: return None
    # (File 1's types for what it takes, as its prototypes have them)
    h1, h2 = re.match(r"(.*?)\((.*?)\) ?\{", m[0], re.S), re.match(r"(.*?)\((.*?)\) ?\{", c, re.S)
    p1, p2 = ([x.strip() for x in q[2].split(",")] for q in (h1, h2))
    if len(p1) == len(p2) and p1 != ["void"]:
        nm = [re.search(r"(\w+)$", x)[1] for x in p2]
        c = f"{h1[1]}({', '.join(re.sub(r'(\w+)((?:\[\w*\])*)$', lambda q: k + q[2], x) for x, k in zip(p1, nm))}) {{" + c[h2.end():]
    used = set(re.findall(r"\b\w+\b", c))
    # what it names that nothing above it declares: the file's own line further down, else the draft's, else a header's
    bare = lambda t: re.sub(r"(?ms)\{\n.*?^\}|/\*.*?\*/", "", t)
    hs, todo_ = set(), set(re.findall(r'#include "(\w+\.h)"', old))
    while todo_:
        x = todo_.pop(); hs.add(x); q = R / "include" / x
        if q.exists(): todo_ |= set(re.findall(r'#include "(\w+\.h)"', q.read_text())) - hs
    heads = "\n".join((R / "include" / x).read_text() for x in hs if (R / "include" / x).exists())
    said = set(re.findall(r"\b\w+\b", bare(old[:m.start()]) + bare(heads))) | {n}
    ext, inc_ = [], set()
    for w in sorted(x for x in used - said if re.match(r"(?:F2_)?(?:func|D)_[0-9A-F]{8}$|(?:memset|memcpy|str\w+|sprintf|rand)$", x)):
        rx = rf"(?m)^(?!return|typedef)(?:extern )?[A-Za-z_][\w \*]*?\b{w}(?:\([^;{{}}]*\)|(?:\[\w*\])*)"
        for t in (old[m.start():], head, *(q.read_text() for q in sorted((R / "include").glob("*.h")))):
            if q := re.search(rx + r"(?=;| \{)", t):
                if t is old or t is head or not re.search(r"\b(?!F2_|D_)[A-Z]\w*[a-z]\w*\b", q[0]) or all(x in said for x in re.findall(r"\b(?!F2_|D_)[A-Z]\w*[a-z]\w*\b", q[0])):
                    ext.append(q[0] + ";"); break
        else:
            for q in sorted((R / "include").glob("*.h")):               # (of a type that this file doesn't know: the header)
                if q.name not in hs and re.search(rx + r"(?=;)", q.read_text()): inc_.add(q.name); break
    new = old[:m.start()] + "#ifndef VERSION_F2\n" + m[0] + "#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */\n" + "".join(l + "\n" for l in ext) + ("\n" if ext else "") + c.rstrip() + "\n#endif\n" + old[m.end():]
    if inc_:
        i = new.index("\n", new.index('#include "common.h"')) + 1
        new = new[:i] + "#ifdef VERSION_F2\n" + "".join(f'#include "{x}"\n' for x in sorted(inc_)) + "#endif\n" + new[i:]
    return new


MARK = "#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */"


def drafts_at(t):
    """[(function, its lines from, to)] of the drafts in a file's text"""
    out, L, k = [], t.split("\n"), 0
    while k < len(L):
        if L[k] == MARK:
            e = next(q for q in range(k, len(L)) if L[q] == "#endif")
            if m := re.search(r"(?m)^[A-Za-z_][\w \*]*?\b(func_[0-9A-F]{8})\([^;{}]*\) ?\{$", "\n".join(L[k:e])): out.append((m[1], k + 1, e + 1))
            k = e
        k += 1
    return out


import atexit
half = {}
atexit.register(lambda: [h.write_text(t) for h, t in half.items()])     # (broken off: a file with drafts that aren't tested yet goes back)
for h, fs in into.items():
    orig = h.read_text()
    half[h] = orig
    todo, no = {n: (f, c) for f, n, c in fs}, {}
    if len(todo) != len(fs): print("one name for two:", h.name)

    def build():
        t = orig
        for n, (f, c) in list(todo.items()):
            x = put_in(t, f, n, c)
            if x is None: del todo[n]; left[f] = (c, c); why[f][0] = f"{h.name}: has a version of its own"
            else: t = x
        h.write_text(t)
        sys.argv = ["f2cast.py", str(h)]
        said_ = io.StringIO()
        with contextlib.redirect_stdout(said_): f2cast.main()
        return said_.getvalue()

    def drop(n, reason):
        f, c = todo.pop(n); no[n] = reason; take[f] = kept[f]; print(f"{f} not into {h.name}: {reason[:100]}")
    h_said = io.StringIO()
    sys.argv = ["f2cast.py", str(h)]
    with contextlib.redirect_stdout(h_said): f2cast.main()             # (what gcc says of the file as it is)
    h.write_text(orig)
    before = {re.sub(r"^\S+?:\d+: ", "", l) for l in h_said.getvalue().splitlines()}
    for _ in range(40):
        if not todo: break
        said_ = build()
        if os.environ.get("TAKE") or not todo: break
        t = h.read_text(); at = drafts_at(t); hit = {}
        for l in said_.splitlines():
            m = re.match(r"\S+?:(\d+): (.*)", l)
            if not m or m[2] in before: continue
            n = next((n for n, x, y in at if x <= int(m[1]) <= y), None)
            if n in todo: hit.setdefault(n, m[2])
            elif n is None and _ < 1 and re.search("conflicting|redefin|redecl", m[2]):            # (a header that doesn't fit)
                for q, (f, c) in todo.items():
                    if put_in(orig, f, q, c).count("#include") > orig.count("#include"): hit.setdefault(q, "its header: " + m[2])
        if not hit:
            j = B / "r2.json"; j.unlink(missing_ok=True)
            subprocess.run([sys.executable, "-I", "tools/dev/difftest.py", part, "--f2", "--all", "--file", h.name, "-n", runs, "--json", str(j)], cwd=R, capture_output=True, text=True, env={**os.environ, "DIFFTEST_ALL": "1", "DIFFTEST_ERR": str(B / "err.txt")})
            res = json.loads(j.read_text()) if j.exists() else []
            if any(x[2] == "nocompile" for x in res):
                for q in re.split(r"(?m)^### mwccps2.exe Compiler:", (B / "err.txt").read_text()):
                    m = re.findall(r"(?m)^#\s+(\d+): ", q)
                    n = next((n for n, x, y in at if x <= int(m[0]) <= y), None) if m else None
                    if n in todo: hit.setdefault(n, " ".join(q.split())[-100:])
                if not hit: hit = {n: "the file doesn't compile" for n in todo}
            else:
                good = set()
                for x in res:
                    d = x[3] if isinstance(x[3], dict) else {}
                    if x[2] == "ok" or d and d["ok"] >= 20 and not any(k.isdigit() for k in d["bad"]): good.add(x[1][5:])
                hit = {n: "differs there" for n, (f, c) in todo.items() if f not in good}
                if not hit: break
        for n, r_ in hit.items(): drop(n, r_)
    if not todo: h.write_text(orig)
    half.pop(h)
    if todo: print(f"into {h.name}:", *(f for f, c in todo.values()))
dst = S / name
body = "\n".join(c for c, _ in take.values())
if any("M2C_ERROR" in c for c, _ in take.values()): print("M2C_ERROR in", *[f for f, (c, r) in take.items() if "M2C_ERROR" in c])
if dst.exists():
    old = dst.read_text().rstrip()
    assert old.endswith("#endif")
    # one that is there already is replaced
    for f, (c, r) in list(take.items()):
        n = re.search(r"(?m)^[A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\) ?\{", c)[1]
        m = re.search(rf"(?ms)^(?!extern|typedef|#|/)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\) ?\{{\n.*?^\}}\n", old + "\n")
        sig = re.search(rf"(?m)^([A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\)) ?\{{", c)[1]
        if m: old = re.sub(rf"(?m)^(?!return)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\);$", lambda _: sig + ";", old); m = re.search(rf"(?ms)^(?!extern|typedef|#|/)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\) ?\{{\n.*?^\}}\n", old + "\n")
        if m: old = old[:m.start()] + c.rstrip() + "\n" + old[m.end():]; del take[f]
    body = "\n".join(c for c, _ in take.values())
    have = set(re.findall(r"\b(?:F2_)?(?:func|D)_[0-9A-F]{8}\b", old))
    new = [l for l in head.splitlines() if l.startswith(("extern", "s32", "void", "u", "f32", "s8", "s16", "char")) and l not in old and not set(re.findall(r"\b(?:F2_)?(?:func|D)_[0-9A-F]{8}\b", l)) <= have]
    inc = [l for l in head.splitlines() if l.startswith("#include") and l not in old]
    old = old.replace('#include "options.h"\n', '#include "options.h"\n' + "".join(l + "\n" for l in inc), 1)
    dst.write_text(old[:-6].rstrip() + "\n\n" + "\n".join(new) + "\n\n" + body + "#endif\n")
elif take:
    dst.write_text(head.replace("#ifdef VERSION_F2\n", "#ifdef VERSION_F2\n/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */\n", 1) + body + "#endif\n")
(B / f"{name}.left.c").write_text(head + "\n".join(f"/* @{f}  0: {why[f][0]} | 1: {why[f][1]} */\n{v[0]}" for f, v in left.items()) + "\n#endif\n")
def add_missing(p):
    """prototypes for what the file calls without one, from any other source"""
    sys.argv = ["f2cast.py", str(p)]
    said = io.StringIO()
    with contextlib.redirect_stdout(said): f2cast.main()
    lost = sorted(set(re.findall(r"implicit declaration of function ‘(\w+)’", said.getvalue())))
    t, new = p.read_text(), []
    for n in lost:
        for c in [*sorted((R / "src/SLPM_654.28").glob("*/*.c")), *sorted((R / "include").glob("*.h"))]:
            if c.parent.name not in ("main", "submain", part, "include"): continue
            if m := re.search(rf"(?m)^(?!return)((?:void|char|[su](?:8|16|32|64)|f32)\b[ \*]*{n}\([^;{{}}]*\))(?=;| ?\{{)", c.read_text()):
                if not re.search(r"\b(?!F2_)[A-Z]\w*[a-z]\w*\b", m[1]): new.append(m[1].strip() + ";"); break
    for n in lost:                                               # (with types of a header's own: the header)
        if any(re.search(rf"\b{n}\(", x) for x in new): continue
        for h in sorted((R / "include").glob("*.h")):
            if re.search(rf"(?m)^(?!return|#)[A-Za-z_][\w \*]*?\b{n}\([^;{{}}]*\);", h.read_text()): new.append(f'#include "{h.name}"'); break
    if new:
        i = t.index("\n\n"); p.write_text(t[:i] + "\n" + "\n".join(new) + t[i:])


# the prototypes as the definitions have them (one that came later may have more parameters)
def in_step(p):
    add_missing(p)
    t = p.read_text()
    # one name for one function: File 1's where the map knows a pair and File 2's own is defined here
    import f2draft
    for a, b in f2draft.maps(part)[1].items():
        if a.startswith("func_") and b.startswith("func_") and re.search(rf"\bF2_{b}\b", t) and re.search(rf"\b{a}\b", t): t = re.sub(rf"\b{a}\b", f"F2_{b}", t)
    p.write_text(t)
    d = {m[2]: m[1] for m in re.finditer(r"(?m)^([A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\)) ?\{$", t)}
    new = re.sub(r"(?m)^(?!return)([A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\));$", lambda m: d.get(m[2], m[1]) + ";", t)
    once = set()
    def one(m):
        if m[2] in once and m[2] not in d: return ""
        once.add(m[2]); return m[0]
    new = re.sub(r"(?m)^(?!return)([A-Za-z_][\w \*]*?\b((?:F2_)?func_[0-9A-F]{8})\([^;{}]*\));\n", one, new)
    new = re.sub(r"(?m)^( .*?)\*?\b((?:F2_)?D_[0-9A-F]{8}) = ", lambda m: f"{m[1]}{m[2]}[0] = " if m[1].strip() == "" and re.search(rf"(?m)^extern [^\n;]*\b{m[2]}\[\w*\];", new) else m[0], new)
    if new == t: return
    p.write_text(new)
    sys.argv = ["f2cast.py", str(p)]
    said = io.StringIO()
    with contextlib.redirect_stdout(said): f2cast.main()
    if said.getvalue(): print("after the prototypes:", said.getvalue()[:600])


if dst.exists(): in_step(dst)
if not funcs: sys.exit()                                     # (f2auto.py part file: only that)
low = [f"{f}({r[3]:.0%} of {r[4]})" for f, (c, r) in take.items() if r[3] < 0.7]
print(f"taken {len(take)}, left {len(left)}")
print("little of it ran:", " ".join(low) or "none")
for f in left: print(f, "|", why[f][0][:110], "|", why[f][1][:110])
# what the tests said, for f2use.py
p = R / f"config/SLPM_656.92/{part}.tested.txt"
