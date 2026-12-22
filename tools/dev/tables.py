"""tables.py: tables of function pointers in the data whose functions aren't in C yet (* the C names the table).
Nothing calls these by name, so a search for undecompiled callees misses them."""
import re,glob
from pathlib import Path
R = str(Path(__file__).resolve().parents[2]) + '/'
src="\n".join(open(f).read() for f in glob.glob(R+'src/SLPM_654.28/**/*.c',recursive=True))
have=set(re.findall(r"(?m)^[A-Za-z_][^\n;{}#=()]*\b(func_\w+)\s*\([^;{]*\)\s*\{",src))
have|=set(re.findall(r"(?m)^[A-Z][A-Z0-9_]*\((func_[0-9A-F]{8})\b",src))
for m in re.finditer(r"(?m)^[A-Z][A-Z0-9_]*\(([^();]*)\)",src): have|=set(re.findall(r"\bfunc_[0-9A-F]{8}\b",m[1]))
usedD=set(re.findall(r"\bD_[0-9A-F]{8}\b",src))
def full(x): return x if len(x)==13 else "func_"+x[5:].zfill(8)
for ov in("main","submain","game","single"):
    sz={};cur=None
    for l in open(R+f'asm/SLPM_654.28/{ov}/text.s'):
        if l.startswith("glabel "): cur=full(l.split()[1]); sz[cur]=0
        elif cur and l.lstrip().startswith("/*"): sz[cur]+=1
    tot=0
    for f in glob.glob(R+f'asm/SLPM_654.28/{ov}/data/*.s'):
        s=open(f).read(); cur=None; T={}
        for l in s.split("\n"):
            m=re.match(r"\s*[dj]label (\w+)",l)
            if m: cur=m[1]
            for x in re.findall(r"\.word (func_\w+)",l): T.setdefault(cur,[]).append(full(x))
        for d,L in T.items():
            miss=[x for x in dict.fromkeys(L) if x not in have and x in sz]
            if miss:
                n=sum(sz[x] for x in miss); tot+=n
                print(f"{ov} {d}{'*' if d in usedD else ' '} {len(miss)}/{len(L)} missing {n} insns: {' '.join(x[5:] for x in miss[:12])}")
    print("==",ov,tot)
