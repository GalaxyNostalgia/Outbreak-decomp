#!/usr/bin/env python3
"""writeonly.py: locals (arrays, structs) of functions that are only written, never read or passed on.

    python3 -I tools/dev/writeonly.py

Nearly always the last row of a matrix right before them on the original's stack (a position!), or a
structure's field we took for a local of its own: "the original keeps the stores of an unused copy" is
the note such a mistake left in submain's func_003424B0 (items) and func_00343340 (blob shadows)."""
import re,glob,os
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
for f in sorted(glob.glob('src/SLPM_654.28/*/*.c')):
    s=re.sub(r'/\*.*?\*/',lambda m:re.sub(r'[^\n]',' ',m[0]),open(f).read(),flags=re.S)
    for m in re.finditer(r'(?m)^[A-Za-z_][\w \*]*?(\w+)\(([^;{}]*)\)\s*\{\n(.*?)^\}',s,re.S):
        body=m[3]
        for d in re.finditer(r'(?m)^    (?:struct )?([A-Za-z_]\w*) (\w+)((?:\[\w+\])*)( = [^;]*)?;',body):
            t,n,arr,ini=d[1],d[2],d[3],d[4]
            if t in('return','goto','else','extern','static'): continue
            rest=body[:d.start()]+body[d.end():]
            uses=[u for u in re.finditer(r'(?<![\w.>])%s\b'%n,rest)]
            if not uses: continue
            ok=True
            for u in uses:
                tail=rest[u.end():]
                w=re.match(r'((?:\[[^\]]*\]|\.\w+)*)\s*(=(?!=)|[-+*/|&^]=|\+\+|--)',tail)
                if not w or (rest[:u.start()].rstrip()[-1:] in '=(,&'): ok=False; break
            if ok: print('%s:%d %s: %s %s%s'%(f[16:],s[:m.start(3)+d.start()].count('\n')+1,m[1],t,n,arr))
