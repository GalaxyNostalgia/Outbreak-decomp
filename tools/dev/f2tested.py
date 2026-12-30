#!/usr/bin/env python3
"""python -I tools/dev/f2tested.py [-n runs] [target...]   Which of File 1's functions do in File 2 what File 2's original does: difftest.py for both games, side by side.
A function counts as right when File 2's run differs from its original no more often than File 1's does (made-up memory gives some differences that mean nothing: they are in both). Written to
config/<File 2>/<target>.tested.txt: "func_A func_B right" or "wrong", with what differed; tools/f2use.py goes by it. A function that no run got to say anything about isn't in the list."""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
R = Path(__file__).resolve().parents[2]
a = sys.argv[1:]; n = "60"
if "-n" in a: i = a.index("-n"); n = a[i + 1]; del a[i:i + 2]
W = R / "build/difftest"; W.mkdir(parents=True, exist_ok=True)
for t in a or ["main", "submain", "demo", "single", "netaq", "game"]:
    res = []
    # a file at a time: made-up memory can hang or crash the interpreter
    def run(g, f, more=()):
        j = W / f"tested_{t}_{f}{len(g)}.json"
        j.unlink(missing_ok=True)
        try:
            subprocess.run([sys.executable, "-I", "tools/dev/difftest.py", t, *g, "--all", *more, "-n", n, "--file", f, "--json", str(j)], cwd=R, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=240)
        except subprocess.TimeoutExpired:
            print("too long:", t, f, "File 2" if g else "File 1", flush=True)
        return json.loads(j.read_text()) if j.exists() else []
    files = sorted(p.name for p in (R / "src/SLPM_654.28" / t).glob("*.c"))
    subprocess.run([sys.executable, "-I", "../outbreak-pc/tools/gen_f2src.py", "--decomp", ".", "--out", "build/difftest/f2", "--all"], cwd=R, stdout=subprocess.DEVNULL, check=True)
    for g, more in (([], ()), (["--f2"], ("--same-source",))):
        with ThreadPoolExecutor(os.cpu_count()) as ex:
            res.append({x[1]: x for r in ex.map(lambda f: run(g, f, more), files) for x in r})
    one, two = res
    lines, right = [], 0
    pairs = re.findall(r"(?m)^(func_\w+) (func_\w+) ", (R / f"config/SLPM_656.92/{t}.map.txt").read_text())
    for f, g in sorted(pairs):
        x, y = one.get(f), two.get(g)
        if not y or not isinstance(y[3], dict): continue
        bad = lambda r: {k: v for k, v in r[3]["bad"].items() if k.isdigit()} if r and isinstance(r[3], dict) else {}
        p, q = bad(x), bad(y)
        ok1 = x[3]["ok"] if x and isinstance(x[3], dict) else 0
        ok2, cov = y[3]["ok"], y[3]["cov"]
        if not q and ok2 < 20: continue                      # (nothing seen)
        good = sum(q.values()) <= sum(p.values()) * 1.6 + (2 if p else 0) and (not q or ok2 + 14 >= ok1 and set(q) <= set(p)) and (cov >= .25 or not q and ok2 > 40)
        right += good
        lines.append(f"{f} {g} " + (f"right {ok2} {cov}" if good else f"wrong {q} (File 1: {p})"))
    (R / f"config/SLPM_656.92/{t}.tested.txt").write_text("# Made by tools/dev/f2tested.py\n" + "\n".join(lines) + "\n")
    print(t, right, "right,", len(lines) - right, "wrong,", len(pairs) - len(lines), "not tested (matching, or nothing seen)")
