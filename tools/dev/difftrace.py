#!/usr/bin/env python3
"""difftrace.py overlay file.c func_X run: where the original and our compile part in one run of difftest.py:
the last branches each took (K=25: how many), with v0 and the number of calls so far."""
import sys,subprocess,os
ov,file,fn,seed=sys.argv[1:5]
e=dict(os.environ,TRC=fn+':'+seed)
t=subprocess.run(['python3',os.path.join(os.path.dirname(os.path.abspath(__file__)),'difftest.py'),ov,'--file',file,'--func',fn,'--run',seed],env=e,capture_output=True,text=True).stderr.split('\n')
L=[x.split() for x in t if len(x.split())==4]
k=max(i for i in range(1,len(L)) if (int(L[i][0],16)>=0xa000000)!=(int(L[i-1][0],16)>=0xa000000))
def sm(X): # taken/not decisions
    o=[]
    for a,b in zip(X,X[1:]):
        p,q=int(a[0],16),int(b[0],16)
        if q!=p+4: o.append('%x>%x[v0=%s c%s]'%(p,q,b[1],b[3]))
    return o
print('O',' '.join(sm(L[:k])[-int(os.environ.get('K','25')):])); print('M',' '.join(sm(L[k:])[-int(os.environ.get('K','25')):]))
