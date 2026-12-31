#!/usr/bin/env python3
"""difftest.py [overlay...] [--file x.c] [--func func_X] [--exact] [-n runs] [--run k] [--where] [--json out.json] [--below out.json 0.9]

Does our C still do what the original does where it doesn't match? Runs the original function and our
compile of it (with the PS2 compiler) side by side in a small interpreter (difftest.c) on the same made-up
memory, arguments and results of calls, and compares the calls, their arguments, what is written and
what is returned. Without --exact it takes the NON_MATCHING functions; with it the matching ones, which
must all agree (that is the test of the tool: one or two with endless loops of made-up data don't).

One line for each function that differs: size, runs that agreed, kinds of differences (1 calls, 2 arguments,
3 memory, 4 result, 5 end, 6 something on the stack passed on; x: not comparable), the first of them. --where
adds the instructions that made it. `TRC=func_X:seed` prints every step of that run (difftrace.py compares).

A difference isn't always a mistake: the memory is random, so a value that the game never has, an
uninitialised local or a pointer that is never NULL show up too. Read the asm. The other way round, a
branch that no run took isn't tested (cov in the .json: the part of the original's instructions that ran).
--set "OFFSET:SIZE=V|V|V;..." puts one of these values there before each run (OFFSET: from the first argument, or an address, or a0 to a7: that argument itself; a value with a
dot is a float): for a function that only does something in a certain state. --cov prints how much of each function ran.
--below takes only
the functions an earlier --json shows less covered than that, for a run with more seeds (-n 4000).
Needs orig/ and asm/; everything it writes goes to build/difftest (it holds game code: never commit it)."""
import sys,os,re,glob,struct,ctypes,subprocess,json,collections,random,multiprocessing as mp,tempfile
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); F2='--f2' in sys.argv; G='SLPM_656.92' if F2 else 'SLPM_654.28'; os.chdir(R)
W=R+'/build/difftest'; os.makedirs(W,exist_ok=True)
sys.path.insert(0,R+'/tools'); import importlib.util
sp=importlib.util.spec_from_file_location('trymod',R+'/tools/try.py'); T=importlib.util.module_from_spec(sp); sp.loader.exec_module(T)
from pathlib import Path
ver=json.load(open('config/versions.json'))['f2' if F2 else 'f1']; CC=ver['compiler']['cc']; FL=ver['compiler']['flags']+' -DVERSION_'+('F2' if F2 else 'F1')+' -DNON_MATCHING'+(' -relax_pointers' if F2 and '--all' in sys.argv else '')
GP=0x2510F0 if F2 else 0x241c70
MASKED={0x340310:(0,1,2),0x340210:(0,1,2),0x3400c0:(0,),0x191950:(0,)}
KNOWN=((0x1AE9C0,2),(0x10A570,2),(0x1A0080,1),(0x1B2600,4),(0x10B4F8,0)); GSCMD=0x1AE9C0
SRC=f'src/{G}'; INC=R+'/include'
if F2:                                                  # File 1's C with File 2's names (Outbreak-PC's tools/gen_f2src.py --all writes it), against File 2's original
    P2=os.environ.get('OUTBREAK_PC',R+'/../outbreak-pc'); SRC='build/difftest/f2/src'
    if '--same-source' not in sys.argv: subprocess.run([sys.executable,'-I',P2+'/tools/gen_f2src.py','--decomp',R,'--out',W+'/f2','--all'],check=True,stdout=subprocess.DEVNULL)
    TO={int(m[1],16):int(m[2],16) for t in ('main','submain') for m in re.finditer(r'(?m)^func_([0-9A-F]{8}) func_([0-9A-F]{8})',open(f'config/{G}/{t}.map.txt').read())}
    MASKED={TO[k]:v for k,v in MASKED.items() if k in TO}; KNOWN=[(TO[k],v) for k,v in KNOWN if k in TO]; GSCMD=TO[GSCMD]
def seg_main():
    d=open(f'orig/{G}/{G}','rb').read(); ph,=struct.unpack_from('<I',d,28); n,=struct.unpack_from('<H',d,44); o=[]
    for i in range(n):
        t,of,v,pp,fs,ms,fl,al=struct.unpack_from('<8I',d,ph+i*32)
        if t==1 and fs: o.append((v,d[of:of+fs]))
    return o
BASE={'submain':(0x340000,'SUBMAIN.BIN'),'game':(0x540000,'GAME.BIN'),'demo':(0x540000,'DEMO.BIN'),'single':(0x820000,'SINGLE.BIN'),'netaq':(0x820000,'NETAQ.BIN')}
if F2: BASE={'submain':(0x343000,'0.DAT'),'game':(0x543000,'2.DAT'),'demo':(0x543000,'1.DAT'),'single':(0x7D2000,'8.DAT'),'netaq':(0x7D2000,'9.DAT')}
def segs(ov):
    o=seg_main()
    for k in {'main':['submain','game','single'],'submain':['submain','game','single'],'game':['submain','game','single'],'single':['submain','game','single'],'demo':['submain','demo','single'],'netaq':['submain','game','netaq']}[ov]:
        a,f=BASE[k]; d=open(f'orig/{G}/{"BIN" if F2 else "PROG"}/{f}','rb').read(); o.append((a+0x40,d[0x40:]))
    return o
def nm(n):
    m=re.match(r'(func|D|jtbl)_([0-9A-Fa-f]{1,8})$',n); return int(m[2],16) if m and (m[1]!='D' or 1) else None
def funcs(ov):
    out={}; cur=None
    for l in open(f'asm/{G}/{ov}/text.s'):
        if l.startswith('glabel '): cur=l.split()[1]; out[cur]=[None,0,[]]; continue
        m=re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/',l)
        if m and cur:
            a=int(m[1],16); out[cur][0]=out[cur][0] or a; out[cur][1]=a+4; out[cur][2].append(int.from_bytes(bytes.fromhex(m[2]),'little'))
    return out
def livein(ws):
    L=0; wrt=set(); fw=set()
    A={4+i:i for i in range(8)}
    for w in ws:
        op,rs,rt,rd,sa,fn=w>>26,w>>21&31,w>>16&31,w>>11&31,w>>6&31,w&63
        rr=[];ww=[];fr=[];fwr=[]
        if op==0:
            if fn in(0,2,3,56,58,59,60,62,63): rr=[rt]; ww=[rd]
            elif fn==8: break
            elif fn==9: break
            elif fn in(16,18): ww=[rd]
            elif fn in(17,19): rr=[rs]
            else: rr=[rs,rt]; ww=[rd]
            if fn==13: rr=[]
        elif op in(2,3): break
        elif op==1: rr=[rs]
        elif op in(4,5,20,21): rr=[rs,rt]
        elif op in(6,7,22,23): rr=[rs]
        elif op==15: ww=[rt]
        elif op in range(8,15) or op in(24,25): rr=[rs]; ww=[rt]
        elif op in(26,27,34,38): rr=[rs]; ww=[rt]
        elif op in(30,32,33,35,36,37,39,55): rr=[rs]; ww=[rt]
        elif op in(31,40,41,42,43,44,45,46,63): rr=[rs,rt]
        elif op==49: rr=[rs]; fwr=[rt]
        elif op==57: rr=[rs]; fr=[rt]
        elif op==17:
            if rs==4: rr=[rt]; fwr=[rd]
            elif rs==0: fr=[rd]; ww=[rt]
            elif rs==20: fr=[rd]; fwr=[sa]
            elif rs==16: fr=[rd]+([rt] if fn in(0,1,2,3,4,22,24,25,26,28,29,30,31,40,41,50,52,54) else []); fwr=[sa] if fn<24 or fn in(28,29,36,40,41) else []
        elif op in(54,62): rr=[rs]              # lqc2, sqc2
        elif op==18: rr=[rt] if rs in(5,6) else []
        elif op==28: return L
        for r in rr:
            if r in A and r not in wrt: L|=1<<A[r]
        for f in fr:
            if 12<=f<20 and f not in fw: L|=1<<(8+f-12)
        wrt|=set(ww); fw|=set(fwr)
    return L
KIND={'s8':1,'u8':2,'s16':3,'u16':4,'f32':9,'void':0,'ret_s8':1,'ret_u8':2,'ret_s16':3,'ret_u16':4,'char':1}
def protos():
    P={}
    for f in glob.glob(f'{SRC}/**/*.c',recursive=True):
        for m in re.finditer(r'(?m)^(?:static )?(?:inline )?((?:const )?(?:unsigned )?\w+(?: \*+| ?\*+)?) ?\**(func_[0-9A-Fa-f]{8})\(([^;{}]*)\)\s*\{',open(f,errors='replace').read()):
            r=m[1].strip(); star='*' in m[0].split('(')[0]
            P[m[2]]=(5 if star else KIND.get(r.replace('const ',''),5),[a.strip() for a in re.sub(r'\s+',' ',m[3]).split(',')])
    return P
def syms():
    S={}
    for f in glob.glob(f'config/{G}/*symbol_addrs.txt'):
        for l in open(f):
            m=re.match(r'(\w+) = (0x[0-9A-Fa-f]+)',l)
            if m: S[m[1]]=int(m[2],16)
    if F2:                                              # (library functions: File 2's asm has no names for them)
        for t in ('main','submain'):
            for l in open(f'config/{G}/{t}.map.txt'):
                m=re.match(r'(?!func_|D_)(\w+) func_([0-9A-F]{8}) ',l)
                if m: S[m[1]]=int(m[2],16)
    return S
def compile_(ov,path):
    tmp=W+'/_df%d_tmp.c'%os.getpid(); obj=Path(f'{W}/o{os.getpid()}.o')
    open(tmp,'w').write(open(path).read())
    fl=FL+' -I'+(f'build/difftest/f2/include/{ov}' if F2 else 'include')+' -I'+os.path.relpath(os.path.dirname(path),R)
    try: T.compile_c(Path(tmp),CC,fl,obj); return obj.read_bytes()
    except SystemExit as e: return str(e)
    finally: os.remove(tmp)
def link(d,SY,names):
    shoff,=struct.unpack_from('<I',d,0x20); es,n,_=struct.unpack_from('<HHH',d,0x2E); sh=[struct.unpack_from('<10I',d,shoff+i*es) for i in range(n)]
    addr={}; at=0x0A000000; buf={}
    for i,s in enumerate(sh):
        if s[1] in(1,8) and s[2]&2:
            at=(at+63)&~63; addr[i]=at; buf[i]=bytearray(d[s[4]:s[4]+s[5]] if s[1]==1 else bytes(s[5])); at+=s[5]
    st=[s for s in sh if s[1]==2][0]; str_=sh[st[6]]; Y=[]
    for k in range(st[5]//16):
        no,v,sz,info,_,sx=struct.unpack_from('<IIIBBH',d,st[4]+k*16); o=str_[4]+no; Y.append((d[o:d.index(b'\0',o)].decode('latin1'),v,sz,info,sx))
    fn={}; un=set()
    def val(y):
        nme,v,sz,info,sx=y; a=nm(nme)
        if a is not None and not(nme.startswith('D_') and sx in addr and a<0x100000): return a,False
        if nme in SY: return SY[nme],False
        if sx in addr: return addr[sx]+v,True
        un.add(nme); return 0x0B000000+(len(un)*64),True
    for y in Y:
        if y[3]&15==2 and y[4] in addr: fn[y[0]]=(addr[y[4]]+y[1],y[2])
    ov=[]
    for s in sh:
        if s[1]!=9 or s[7] not in buf: continue
        b=buf[s[7]]; ba=addr[s[7]]; hi=[]
        for k in range(s[5]//8):
            of,inf=struct.unpack_from('<II',d,s[4]+k*8); t=inf&255; V,loc=val(Y[inf>>8]); w=struct.unpack_from('<I',b,of)[0]
            if t==2:
                y=Y[inf>>8]
                if y[3]&15 in(2,3) and y[4] in addr and (w or not loc) and w: V=addr[y[4]]+y[1]
                struct.pack_into('<I',b,of,(w+V)&0xffffffff)
            elif t==4: struct.pack_into('<I',b,of,(w&0xFC000000)|((((w&0x3FFFFFF)<<2)+V)>>2&0x3FFFFFF))
            elif t==5: hi.append((of,w,V))
            elif t==6:
                lo=((w&0xffff)^0x8000)-0x8000
                for (o2,w2,V2) in hi:
                    if V2==V: A=((w2&0xffff)<<16)+lo+V; struct.pack_into('<I',b,o2,(w2&0xffff0000)|((A+0x8000)>>16&0xffff))
                hi=[h for h in hi if h[2]!=V]
                struct.pack_into('<I',b,of,(w&0xffff0000)|((V+lo)&0xffff))
            elif t==7: ov.append((ba+of,(V+(((w&0xffff)^0x8000)-0x8000))&0xffffffff))
    return fn,[(addr[i],bytes(buf[i])) for i in buf if buf[i]],ov,un
def dis(ws,base,mark):
    open(W+'/d%d.bin'%os.getpid(),'wb').write(b''.join(struct.pack('<I',w) for w in ws))
    o=subprocess.run(['mips-linux-gnu-objdump','-D','-b','binary','-m','mips:5900','--adjust-vma=%d'%base,'--no-show-raw-insn',W+'/d%d.bin'%os.getpid()],capture_output=True,text=True).stdout
    return ' ; '.join(('>>' if int(l.split(':')[0],16)==mark else '')+re.sub(r'\s+',' ',l.split(':',1)[1]).strip() for l in o.split('\n') if re.match(r'\s*[0-9a-f]+:\t',l))
def around(ws,lo,pc,b=9,a=2):
    i=(pc-lo)//4
    if not 0<=i<len(ws): return ''
    k=max(0,i-b); return dis(ws[k:i+a],lo+4*k,pc)
def ours(d,fa,pc,sg):
    for a,b in sg:
        if a<=pc<a+len(b): return around(list(struct.unpack('<%dI'%(len(b)//4),b[:len(b)//4*4])),a,pc)
    return ''
SO=W+('/difftest2.so' if F2 else '/difftest.so'); CS=R+'/tools/dev/difftest.c'
if not os.path.exists(SO) or os.path.getmtime(SO)<os.path.getmtime(CS): subprocess.run(['gcc','-O2','-shared','-fPIC','-w','-fno-strict-aliasing','-DGSCMD=%d'%GSCMD,'-DSPRINTF=%d'%(0x10A4D8 if F2 else 0x10A570),'-o',SO,CS,'-lm'],check=True)
lib=ctypes.CDLL(SO)
ONE=int(sys.argv[sys.argv.index('--run')+1]) if '--run' in sys.argv else None
def sets():
    if '--set' not in sys.argv: return []
    o=[]
    for t in sys.argv[sys.argv.index('--set')+1].split(';'):
        k,v=t.split('='); at,n=k.split(':'); o.append((-1-int(at[1:]) if at[0]=='a' else int(at,0),int(n),[struct.unpack('<I',struct.pack('<f',float(x)))[0] if '.' in x else int(x,0) for x in v.split('|')]))
    return o
SETS=sets()
def job(a):
    ov,path,want,ns=a; res=[]
    F=funcs(ov); P=PROT; d=compile_(ov,path)
    if isinstance(d,str) and os.environ.get('DIFFTEST_ERR'): open(os.environ['DIFFTEST_ERR'],'w').write(d)
    if isinstance(d,str): return [(os.path.basename(path),f,'nocompile',d[:1500] if 'Error' not in d[:1500] else d[max(0,d.index('Error')-600):][:1500]) for f in want]
    fn,sg,ovr,un=link(d,SYM,None)
    lib.em_reset(); keep=[]
    for a_,b in SEG[ov]+sg: c=ctypes.create_string_buffer(b,len(b)); keep.append(c); lib.em_seg(ctypes.c_uint32(a_),len(b),c)
    for p,x in ovr: lib.em_ov(ctypes.c_uint32(p),ctypes.c_uint32(x))
    lib.em_argk(ARGK,len(ARGK)); lib.em_argz(ARGZ,len(ARGZ)); lib.em_ret(RETT,len(RETT)); lib.em_live(LIVE,len(LIVE))
    exo=None
    for f in want:
        if f not in fn or f not in F: res.append((os.path.basename(path),f,'absent','')); continue
        lo,hi,ws=F[f]; rk,ps=P.get(f,(5,[])); po=constants(ws); lib.em_heavy(1 if '--below' in sys.argv else 0); lib.em_pool((ctypes.c_uint32*len(po))(*po),len(po)); cov=ctypes.create_string_buffer((hi-lo)//4); bad=collections.Counter(); ex=None; ok=0
        for s in ([ONE] if ONE is not None else range(ns)):
            rg=random.Random(s*7919+lo); ia=[rg.choice([0,1,2,3,rg.randrange(256),rg.randrange(65536)]) for _ in range(8)]; fa=[rg.choice([0.,1.,.5,-1.,rg.uniform(-300,300),rg.uniform(0,30)]) for _ in range(8)]
            ii=0; fi=0
            for p in ps:
                if p in('void',''): continue
                if ii>=8: break
                if '*' in p or '[' in p: ia[ii]=0x01000000+rg.randrange(0x40000)*16; ii+=1
                elif re.search(r'\bf32\b',p): fi+=1
                else:
                    ty=p.split()[0]; v=ia[ii]
                    ia[ii]={'s8':((v&255)^128)-128,'u8':v&255,'s16':((v&65535)^32768)-32768,'u16':v&65535}.get(ty,v if rg.random()<.8 else -v); ii+=1
            if SETS:
                l=[]
                for at,size,vals in SETS:
                    if at<0: ia[-1-at]=rg.choice(vals)
                for at,size,vals in SETS:
                    if at>=0: l+=[at if at>=0x100000 else ia[0]+at&0xffffffff,size,rg.choice(vals)&0xffffffff]
                lib.em_set((ctypes.c_uint32*len(l))(*l),len(l)//3)
            out=(ctypes.c_uint32*16)()
            lib.em_trc(1 if os.environ.get('TRC')==f+':'+str(s) else 0)
            lib.em_pair(s*31+1,[0,0x41414141,0x01010101,0x43434343][s&3],lo,lo,hi,fn[f][0],(ctypes.c_int32*8)(*ia),(ctypes.c_float*8)(*fa),rk,GP,ctypes.c_long(60000),cov,out)
            o=list(out)
            if o[0]==1:             # does the original do the same with other values in the registers that nobody has set?
                lib.em_self(1); lib.em_pair(s*31+1,[0,0x41414141,0x01010101,0x43434343][s&3],lo,lo,hi,fn[f][0],(ctypes.c_int32*8)(*ia),(ctypes.c_float*8)(*fa),rk,GP,ctypes.c_long(60000),cov,out); lib.em_self(0)
                if out[0]==1: bad['unset']+=1; continue
            if o[0]==0: ok+=1
            elif o[0]==1:
                bad[o[1]]+=1
                if ex is None or (len(set([ex[1]]))and o[1]!=5 and ex[1]==5): ex=[s]+o[1:16]
            else: bad['x%d/%d'%(o[8],o[9])]+=1; exb=o
        cv=sum(1 for c in cov.raw if c!=b'\0'[0])/max(1,(hi-lo)//4)
        nb=sum(v for k,v in bad.items() if isinstance(k,int))
        lz=None
        if ex and '--where' in sys.argv:
            lz=[around(ws,lo,ex[14]),ours(d,fn[f],ex[15],sg)]
        res.append((os.path.basename(path),f,'ok' if nb==0 and ok else 'DIFF' if nb else 'skip',dict(lz=lz,ok=ok,bad={str(k):v for k,v in bad.items()},cov=round(cv,2),n=len(ws),ex=ex,un=sorted(un)[:4] if nb else None,x=[hex(exb[10]),hex(exb[11])] if not ok and not nb else None)))
    return res
def guarded(s):
    depth=[]; ex=[]; ng=[]
    for l in s.split('\n'):
        if l.startswith('#if'): depth.append(l.startswith('#ifdef NON_MATCHING'))
        elif l.startswith('#else') and depth: depth[-1]=False
        elif l.startswith('#endif') and depth: depth.pop()
        m=re.match(r'^[A-Za-z_][^\n;{}#=()]*\b(func_[0-9A-F]{8})\s*\(',l)
        if m and not l.rstrip().endswith(';'): (ng if any(depth) else ex).append(m[1])
    return ng,ex
def constants(ws):
    """the constants a function tests its data against: half of the runs fill the memory with them"""
    P=[0,1]; add=None
    for w in ws:
        op,rs,rt,im=w>>26,w>>21&31,w>>16&31,((w&0xffff)^0x8000)-0x8000
        if op in(8,9,13) and rs==0: P.append(im)
        elif op==9 and rs!=29 and im<0: add=-im
        elif op==12: P.append(w&0xffff)
        elif op in(10,11):
            P+=[im,im-1,im+1]
            if op==11 and 0<im<=64: P+=[(add or 0)+i for i in range(im)]
            add=None
    return [x&0xffffffff for x in dict.fromkeys(P)][:256]
def report(r):
    K={1:'CALL',2:'ARG',3:'MEM',4:'RET',5:'END',6:'STKARG',7:'STKBUF'}
    f=lambda u:'%x'%u+('' if u<0x30000000 or 0x7f800000<=(u&0x7fffffff) else '(%.4g)'%struct.unpack('<f',struct.pack('<I',u))[0])
    d=[x for x in r if x[2]=='DIFF']; d.sort(key=lambda x:(-sum(v for k,v in x[3]['bad'].items() if k in '1234'),))
    for x in d:
        q=x[3]; e=q['ex']; k=e[1]
        if k==1: t='#%d orig %x ours %x (%d/%d calls)'%(e[2],e[3],e[4],e[12],e[13])
        elif k in(2,6): t='#%d to %x %s%d orig %s ours %s'%(e[2],e[3],'a' if e[4]<8 else 'f',e[4]%8,f(e[5]),f(e[6]))
        elif k==7: t='#%d to %x a%d word %d orig %s ours %s'%(e[2],e[3],e[4],e[7],f(e[5]),f(e[6]))
        elif k==3: t='at %x orig %s ours %s'%(e[2],f(e[5]),f(e[6]))
        else: t='orig %s ours %s'%(f(e[5]),f(e[6]))
        print(x[0],x[1],'n%d'%q['n'],'ok%d'%q['ok'],q['bad'],'run %d'%e[0],K.get(k),t)
        if q['lz']: print('  orig:',q['lz'][0]); print('  ours:',q['lz'][1])
    if '--cov' in sys.argv:
        for x in r:
            if isinstance(x[3],dict): print(x[1],'%d%% ran'%(100*x[3]['cov']))
    for x in r:
        if x[2] not in('ok','DIFF'): print(x[0],x[1],x[2],x[3] if isinstance(x[3],str) else x[3]['bad'])
if True:
    PROT=protos(); SYM=syms(); SEG={}; allF={}
    for o in ('main','submain','game','single','demo','netaq'):
        SEG[o]=segs(o)
        for k,v in funcs(o).items():
            if v[0]: SYM.setdefault(k,v[0]); allF.setdefault(o,{})[k]=v
    n=0x880000//4; RETT=bytearray(n); LV=(ctypes.c_uint16*n)()
    for o in ('demo','main','submain','game','single'):
        for k,v in allF[o].items():
            LV[v[0]//4]=livein(v[2]); 
            if k in PROT: RETT[v[0]//4]=PROT[k][0] if PROT[k][0]<5 else 0
    ARGK=(ctypes.c_uint8*(n*8))()
    for o in allF:
        for k,v in allF[o].items():
            if k in PROT:
                j=0
                for p in PROT[k][1]:
                    if p=='...': LV[v[0]//4]&=0xFF00|((1<<j)-1); break
                    if re.search(r'\bf32\b',p) and '*' not in p or p in('void','') or j>7: continue
                    ARGK[(v[0]//4)*8+j]=0 if '*' in p or '[' in p else KIND.get(p.replace('const ','').split()[0],0); j+=1
    # what a callee only hands on (its own calls, a jump) counts too: by its prototype
    exact_={}                       # (File 2: tools/dev/f2args.py knows it from the code: an argument that a prototype has and nobody reads is nobody's business)
    if F2:
        for f_ in sorted(glob.glob(R+'/build/f2auto/live_*.json'),key=lambda f_:f_.endswith(f'live_{sys.argv[1]}.json')): exact_.update(json.load(open(f_)))
    for o in allF:
        for k,v in allF[o].items():
            if k in exact_: LV[v[0]//4]=exact_[k]; continue
            if k in PROT and '...' not in PROT[k][1]:
                j=sum(1 for p in PROT[k][1] if p not in('void','') and not(re.search(r'\bf32\b',p) and '*' not in p))
                if j<=8: LV[v[0]//4]|=(1<<j)-1
    for a_,k_ in KNOWN: LV[a_//4]=(1<<k_)-1
    # callees that mask a wide parameter themselves
    for a_ in MASKED: 
        for j in MASKED[a_]: ARGK[(a_//4)*8+j]=3
    # how many words behind a pointer: a matrix 16, a vector 3 (the most any prototype says)
    ARGZ=(ctypes.c_uint8*(n*8))()
    for f_ in glob.glob(R+'/'+SRC+'/*/*.c')+glob.glob(INC+'/*.h' if not F2 else W+'/f2/include/game/*.h'):
        for m_ in re.finditer(r'\bfunc_([0-9A-F]{6,8})\(([^()]*)\)\s*[;{]',open(f_,errors='replace').read()):
            a_=int(m_[1],16)//4; j=0
            for p in m_[2].split(','):
                p=p.strip()
                if re.search(r'\bf32\b',p) and '*' not in p or p in('void','','...') or j>7 or a_>=n: continue
                z=16 if re.search(r'\bMat44 \*|f32 \*\*?(m|mtx|mat|mat2|matrix|world)$',p) else 3 if re.search(r'\bVec3 \*|\bf32 \*\w',p) else 0
                if '**' in p: z=0
                if z>ARGZ[a_*8+j]: ARGZ[a_*8+j]=z
                j+=1
    # File 2: a callee that leaves v0 or f0 alone (tools/dev/f2args.py) leaves them here too: MWCC keeps values there over a call in the same file
    if F2:
        for f_ in glob.glob(R+'/build/f2auto/keep_*.json'):
            for k,w in json.load(open(f_)).items():
                v=int(k[5:],16)//4 if re.match(r'func_[0-9A-F]+$',k) else n
                o_=os.path.basename(f_)[5:-5]
                if v<n and (v*4<0x540000 or o_=='demo' and sys.argv[1]=='demo' or o_=='game' and sys.argv[1]!='demo'): RETT[v]=RETT[v]&7|(0x80 if 'v0' not in w else 0)|(0x40 if 'f0' not in w else 0)
    RETT=(ctypes.c_uint8*n)(*RETT); LIVE=LV
if __name__=='__main__':
    a=sys.argv[1:]; ns=60; only=None; onef=None; exact='--exact' in a
    js=None
    if '--run' in a: i=a.index('--run'); del a[i:i+2]
    if '--set' in a: i=a.index('--set'); del a[i:i+2]
    low=None
    if '--below' in a: i=a.index('--below'); low={x[1] for x in json.load(open(a[i+1])) if isinstance(x[3],dict) and x[3]['cov']<float(a[i+2])}; del a[i:i+3]
    if '--json' in a: i=a.index('--json'); js=a[i+1]; del a[i:i+2]
    if '-n' in a: i=a.index('-n'); ns=int(a[i+1]); del a[i:i+2]
    if '--file' in a: i=a.index('--file'); onef=a[i+1]; del a[i:i+2]
    if '--func' in a: i=a.index('--func'); only=a[i+1]; del a[i:i+2]
    TAKEN=set(re.findall(r'(?m)^func_\w+ (func_\w+)$',''.join(open(f).read() for f in glob.glob(f'config/{G}/*.shared.txt')))) if F2 else ()
    if os.environ.get("DIFFTEST_ALL"): TAKEN=set()
    if '--all' in a: exact=False
    ovs=[x for x in a if not x.startswith('-')] or ['main','submain','game','single','demo']; jobs=[]
    for o in ovs:
        for p in sorted(glob.glob(f'{R}/{SRC}/{o}/*.c')):
            if onef and os.path.basename(p)!=onef: continue
            ng,ex=guarded(open(p,errors='replace').read()); w=list(dict.fromkeys(ex if exact else ng+ex if '--all' in a else ng))
            if F2: w=[x for x in ng+ex if x not in TAKEN]           # (all but the byte-identical ones)
            if only: w=[x for x in ng+ex if x==only]
            if low is not None: w=[x for x in w if x in low]
            if w: jobs.append((o,p,w,ns))
    tot=collections.Counter(); out=[]
    def take(rs):
        for r in rs:
            for x in r: tot[x[2]]+=1; out.append(x)
    if len(jobs)<2: take(map(job,jobs))
    else:
        with mp.Pool(os.cpu_count()) as pool: take(pool.imap_unordered(job,jobs))
    if js: json.dump(out,open(js,'w'))
    print(dict(tot)); report(out)
