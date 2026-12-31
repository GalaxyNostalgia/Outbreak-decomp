"""f2inner.py: inside File 2's halves ("#else  /* (File 2: a first draft") the tools take the first "#endif" at the start of a line for the end.
This puts a space before the #if / #else / #endif lines that stand inside such a half (run it after adding a PLATFORM_PC hook there)."""
import glob, re
for f in sorted(glob.glob("src/SLPM_654.28/*/*.c")):
    L = open(f).read().split("\n"); d = None; n = 0
    for i, l in enumerate(L):
        if l.startswith("#else       /* (File 2: a first draft"):
            d = 0; continue
        if d is None or not re.match(r" ?#\s*(if|else|elif|endif)", l):
            continue
        k = re.match(r" ?#\s*(if|else|elif|endif)", l)[1]
        if k == "endif" and d == 0:
            d = None; continue
        d += (k == "if") - (k == "endif")
        if l[0] == "#":
            L[i] = " " + l; n += 1
    if n:
        open(f, "w").write("\n".join(L)); print(f, n)
