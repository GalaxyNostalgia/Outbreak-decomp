/* A small R5900 interpreter to run a function of the game and our compile of it on the same made-up memory. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
typedef struct Page { u32 no; struct Page *next; u8 d[4096], w[4096]; u32 by[1024]; } Page;
typedef struct { u32 a, n; const u8 *p; } Seg;
typedef struct { u32 from; u32 target; u32 a[8]; float f[8]; u32 deref[8]; u32 buf[8][26]; u32 bufw[8]; } Call;
#define HN 4096
typedef struct {
    Page *h[HN]; Page *last; u32 lastno;
    u64 r[32][2], hi, lo, hi1, lo1; union { float f; u32 u; } f[32]; float acc; int cc;
    Call *calls; int ncalls; int status; u32 cur; u32 bad; long steps; u32 fill;
} M;
static Seg segs[8192]; static int nsegs; static u32 seed;
static u32 lo_[4000], hi_[4000]; static int nov; static u32 ovpc[200000], ovad[200000];
static const u8 *rett; static u32 rettn;      /* return kinds by function address / 4 */
#define STACK 0x07F00000u
#define STKLO 0x07E00000u
#define STKHI 0x08000000u
#define LOCAL 0x0A000000u
#define RA 0x0FFFFFF0u
#ifndef GSCMD
#define GSCMD 0x1AE9C0 /* func_001AE9C0(command, argument or pointer to so many words) */
#endif
void em_reset(void){ nsegs=0; nov=0; }
void em_seg(u32 a,u32 n,const u8*p){ segs[nsegs++]=(Seg){a,n,p}; }
void em_dropseg(int n){ nsegs=n; nov=0; }
int em_nseg(void){ return nsegs; }
void em_ov(u32 pc,u32 ad){ ovpc[nov]=pc; ovad[nov++]=ad; }
void em_ret(const u8*p,u32 n){ rett=p; rettn=n; }
static u32 mix(u32 x){ x^=x>>16; x*=0x7feb352d; x^=x>>15; x*=0x846ca68b; x^=x>>16; return x; }
static u32 pool_[256]; static int npool; void em_pool(const u32*p,int n){ npool=n>256?256:n; memcpy(pool_,p,npool*4); }
static int heavy; void em_heavy(int x){ heavy=x; }
static u32 pk(u32 h){ return pool_[mix(h)%npool]; }
static u32 rnd(u32 a){ u32 h=mix(a*0x9E3779B1u+seed*0x85ebca6bu+1), g=mix(h+a), k=h%100; union{float f;u32 u;}c;
    if(npool&&(seed&1)&&mix(g+77)%100<(heavy?72:45)){ u32 q=mix(g+5); switch(q&3){ case 0: case 1: return (pk(g+1)&255)|(pk(g+2)&255)<<8|(pk(g+3)&255)<<16|(pk(g+4)&255)<<24; case 2: return (pk(g+1)&65535)|pk(g+2)<<16; default: return pk(g+1); } }
    if(k<28) return 0; if(k<44) return g%7+1; if(k<50) return g&255; if(k<62) return (g&0x07070707u)&((g>>8)|0x03030303u);
    if(k<76) return 0x01000000u+(g%0x40000)*16; if(k<80) return 0xFFFFFFFFu; if(k<84) return g&0x3FFF3FFFu;
    if(k<97){ c.f=(float)((int)(g%20001)-10000)*((g>>20&3)==0?0.0001f:0.05f); return c.u; } return g; }
static Page *page(M*m,u32 no){ if(m->last&&m->lastno==no) return m->last; Page*p=m->h[no%HN]; while(p&&p->no!=no)p=p->next;
    if(!p){ p=calloc(1,sizeof *p); p->no=no; p->next=m->h[no%HN]; m->h[no%HN]=p; u32 a=no<<12;
        if(a>=STKLO&&a<STKHI) memset(p->d,m->fill,4096); else for(u32 i=0;i<4096;i+=4){ u32 v=rnd(a+i); memcpy(p->d+i,&v,4); }
        for(int s=0;s<nsegs;s++){ u32 x=segs[s].a>a?segs[s].a:a, y=segs[s].a+segs[s].n<a+4096?segs[s].a+segs[s].n:a+4096; if(x<y) memcpy(p->d+(x-a),segs[s].p+(x-segs[s].a),y-x); } }
    m->last=p; m->lastno=no; return p; }
static u8 rb(M*m,u32 a){ return page(m,a>>12)->d[a&4095]; }
static u64 rd(M*m,u32 a,int n){ u64 v=0; if((a&4095)+n<=4096){ memcpy(&v,page(m,a>>12)->d+(a&4095),n); return v; } for(int i=0;i<n;i++) v|=(u64)rb(m,a+i)<<(8*i); return v; }
static void wr(M*m,u32 a,u64 v,int n){ for(int i=0;i<n;i++){ Page*p=page(m,(a+i)>>12); p->d[(a+i)&4095]=v>>(8*i); p->w[(a+i)&4095]=1; p->by[((a+i)&4095)/4]=m->cur; } }
static int isstk(u32 a){ return a>=STKLO&&a<STKHI; }
u32 em_r32(M*m,u32 a){ return rd(m,a,4); }
/* how many words an argument points to (by the prototypes): what the original wrote of them is compared too */
static const u8 *argz; static u32 argzn; void em_argz(const u8*p,u32 n){ argz=p; argzn=n; }
static int words(M*m,u32 t,int j){ if(t==GSCMD&&j==1){ u32 c=m->r[4][0]&255; return c>=0x19&&c<0x3A?16:c>=0x5A&&c<0x5D?26:0; } return t/4<argzn/8?argz[(t/4)*8+j]:0; }
static void stub(M*m,u32 t){ if(m->ncalls>=3000){ m->status=3; return; } Call*c=&m->calls[m->ncalls]; c->target=t; c->from=m->cur; for(int i=0;i<8;i++){ c->a[i]=m->r[4+i][0]; c->f[i]=m->f[12+i].f; c->deref[i]=isstk(c->a[i])?rd(m,c->a[i],4):0;
        c->bufw[i]=0; if(isstk(c->a[i])&&!(c->a[i]&3)){ int nw=words(m,t,i); for(int k=0;k<nw;k++){ u32 a=c->a[i]+4*k; c->buf[i][k]=rd(m,a,4); if(page(m,a>>12)->w[a&4095]) c->bufw[i]|=1u<<k; } }
        else if(isstk(c->a[i])&&page(m,c->a[i]>>12)->w[c->a[i]&4095]) c->bufw[i]=1; }
    u32 v=rnd(0x5A000000u+m->ncalls*4), kk=t/4<rettn?rett[t/4]:0, k=kk&7; if((mix(v+seed+m->ncalls)&3)==0) v=v&1;
    s64 x=(s32)v; if(k==1)x=(s8)v; else if(k==2)x=(u8)v; else if(k==3)x=(s16)v; else if(k==4)x=(u16)v; if(!(kk&0x80)) m->r[2][0]=x;
    if(!(kk&0x40)) m->f[0].f=(float)((int)(mix(v+77+m->ncalls)%4001)-2000)*0.05f; m->ncalls++; }
static float clampf(float x){ if(x!=x) return 3.4028234e38f; if(x>3.4028234e38f) return 3.4028234e38f; if(x<-3.4028234e38f) return -3.4028234e38f; return x; }
static s32 cvtw(float x){ if(x>=2147483648.0f) return 0x7fffffff; if(x<-2147483648.0f) return 0x80000000; return (s32)x; }
#define S(x) m->r[x][0]
static void set(M*m,int r,u64 v){ if(r) m->r[r][0]=v; }
/* runs from pc; [lo,hi): the function itself. cov: a byte per word of it. */
static int trc; void em_trc(int x){ trc=x; }
static void run(M*m,u32 pc,u32 lo,u32 hi,long cap,u8*cov){
    u32 npc=pc+4; int depth=0; 
#define JUMP(t) do{ npc2=(t); }while(0)
    while(1){
        if(pc==RA) { m->status=1; return; }
        if(m->steps++>cap){ m->status=2; return; }
        if(trc) fprintf(stderr,"%x %x %x %x\n",pc,(u32)m->r[2][0],(u32)m->r[3][0],m->ncalls);
        m->cur=pc; if(cov&&pc>=lo&&pc<hi) cov[(pc-lo)/4]=1;
        if(!((pc>=lo&&pc<hi)||(pc>=LOCAL&&pc<RA))){ m->status=4; m->bad=pc; return; }
        u32 w=rd(m,pc,4), op=w>>26, rs=w>>21&31, rt=w>>16&31, rd_=w>>11&31, sa=w>>6&31, fn=w&63; s32 im=(s16)w; u32 npc2=npc+4; u32 br=pc+4+im*4;
        u32 ea=(u32)S(rs)+im;
        if(rs==28&&pc>=LOCAL&&nov) for(int i=0;i<nov;i++) if(ovpc[i]==pc){ ea=ovad[i]; break; }
#define LIKELY(c) do{ if(c) npc2=br; else { pc=npc+4; npc=pc+4; continue; } }while(0)
#define CALL(t,link) do{ u32 T_=(t); /* the delay slot first */ u32 dw=npc; \
            if((T_>=LOCAL&&T_<RA)){ if(link) S(31)=npc+4; npc2=T_; depth++; } \
            else if(!(link)&&T_>=lo&&T_<hi) npc2=T_; \
            else { pend=T_; plink=link; } (void)dw; }while(0)
        static __thread u32 pend; static __thread int plink; static __thread int pstate; if(m->steps==1){pend=0;pstate=0;}
        switch(op){
        case 0: switch(fn){
            case 0: set(m,rd_,(s64)(s32)((u32)S(rt)<<sa)); break; case 2: set(m,rd_,(s64)(s32)((u32)S(rt)>>sa)); break; case 3: set(m,rd_,(s64)((s32)S(rt)>>sa)); break;
            case 4: set(m,rd_,(s64)(s32)((u32)S(rt)<<(S(rs)&31))); break; case 6: set(m,rd_,(s64)(s32)((u32)S(rt)>>(S(rs)&31))); break; case 7: set(m,rd_,(s64)((s32)S(rt)>>(S(rs)&31))); break;
            case 8: { u32 T=S(rs); if(rs==31) npc2=T; else CALL(T,0); break; }
            case 9: { u32 T=S(rs); CALL(T,1); break; }
            case 10: if(S(rt)==0) set(m,rd_,S(rs)); break; case 11: if(S(rt)!=0) set(m,rd_,S(rs)); break;
            case 13: m->status=5; return; case 15: break;
            case 16: set(m,rd_,m->hi); break; case 17: m->hi=S(rs); break; case 18: set(m,rd_,m->lo); break; case 19: m->lo=S(rs); break;
            case 20: set(m,rd_,S(rt)<<(S(rs)&63)); break; case 22: set(m,rd_,S(rt)>>(S(rs)&63)); break; case 23: set(m,rd_,(s64)S(rt)>>(S(rs)&63)); break;
            case 24: { s64 p=(s64)(s32)S(rs)*(s32)S(rt); m->lo=(s64)(s32)p; m->hi=(s64)(s32)(p>>32); set(m,rd_,m->lo); break; }
            case 25: { u64 p=(u64)(u32)S(rs)*(u32)S(rt); m->lo=(s64)(s32)p; m->hi=(s64)(s32)(p>>32); set(m,rd_,m->lo); break; }
            case 26: { s32 a=S(rs),b=S(rt); if(b==0){ m->lo=a<0?1:-1; m->hi=(s64)a; } else if(b==-1){ m->lo=(s64)(s32)(0u-(u32)a); m->hi=0; } else { m->lo=(s64)(a/b); m->hi=(s64)(a%b); } break; }
            case 27: { u32 a=S(rs),b=S(rt); if(b==0){ m->lo=-1; m->hi=(s64)(s32)a; } else { m->lo=(s64)(s32)(a/b); m->hi=(s64)(s32)(a%b); } break; }
            case 32: case 33: set(m,rd_,(s64)(s32)((u32)S(rs)+(u32)S(rt))); break; case 34: case 35: set(m,rd_,(s64)(s32)((u32)S(rs)-(u32)S(rt))); break;
            case 36: set(m,rd_,S(rs)&S(rt)); break; case 37: set(m,rd_,S(rs)|S(rt)); break; case 38: set(m,rd_,S(rs)^S(rt)); break; case 39: set(m,rd_,~(S(rs)|S(rt))); break;
            case 42: set(m,rd_,(s64)S(rs)<(s64)S(rt)); break; case 43: set(m,rd_,S(rs)<S(rt)); break;
            case 44: case 45: set(m,rd_,S(rs)+S(rt)); break; case 46: case 47: set(m,rd_,S(rs)-S(rt)); break;
            case 56: set(m,rd_,S(rt)<<sa); break; case 58: set(m,rd_,S(rt)>>sa); break; case 59: set(m,rd_,(s64)S(rt)>>sa); break;
            case 60: set(m,rd_,S(rt)<<(sa+32)); break; case 62: set(m,rd_,S(rt)>>(sa+32)); break; case 63: set(m,rd_,(s64)S(rt)>>(sa+32)); break;
            default: goto bad; } break;
        case 1: { s64 a=S(rs); switch(rt){ case 0: if(a<0)npc2=br; break; case 1: if(a>=0)npc2=br; break; case 2: LIKELY(a<0); break; case 3: LIKELY(a>=0); break; default: goto bad; } break; }
        case 2: { u32 T=(pc&0xF0000000)|(w&0x3FFFFFF)<<2; CALL(T,0); break; }
        case 3: { u32 T=(pc&0xF0000000)|(w&0x3FFFFFF)<<2; CALL(T,1); break; }
        case 4: if(S(rs)==S(rt))npc2=br; break; case 5: if(S(rs)!=S(rt))npc2=br; break; case 6: if((s64)S(rs)<=0)npc2=br; break; case 7: if((s64)S(rs)>0)npc2=br; break;
        case 20: LIKELY(S(rs)==S(rt)); break; case 21: LIKELY(S(rs)!=S(rt)); break; case 22: LIKELY((s64)S(rs)<=0); break; case 23: LIKELY((s64)S(rs)>0); break;
        case 8: case 9: set(m,rt,(s64)(s32)ea); break; case 10: set(m,rt,(s64)S(rs)<(s64)im); break; case 11: set(m,rt,S(rs)<(u64)(s64)im); break;
        case 12: set(m,rt,S(rs)&(u16)im); break; case 13: set(m,rt,S(rs)|(u16)im); break; case 14: set(m,rt,S(rs)^(u16)im); break; case 15: set(m,rt,(s64)(s32)((u32)im<<16)); break;
        case 24: case 25: set(m,rt,S(rs)+(s64)im); break;
        case 26: { u32 k=ea&7; u64 v=rd(m,ea&~7u,8); set(m,rt,k==7?v:((S(rt)&(~0ull>>(8*(k+1))))|v<<(8*(7-k)))); break; }
        case 27: { u32 k=ea&7; u64 v=rd(m,ea&~7u,8); set(m,rt,k==0?v:((S(rt)&~(~0ull>>(8*k)))|v>>(8*k))); break; }
        case 44: { u32 k=ea&7; for(u32 i=0;i<=k;i++) wr(m,(ea&~7u)+i,S(rt)>>(8*(7-k+i)),1); break; }
        case 45: { u32 k=ea&7; for(u32 i=k;i<8;i++) wr(m,(ea&~7u)+i,S(rt)>>(8*(i-k)),1); break; }
        case 34: { u32 k=ea&3; u32 v=rd(m,ea&~3u,4),o=S(rt); set(m,rt,(s64)(s32)(k==3?v:((o&(~0u>>(8*(k+1))))|v<<(8*(3-k))))); break; }
        case 38: { u32 k=ea&3; u32 v=rd(m,ea&~3u,4),o=S(rt); set(m,rt,(s64)(s32)(k==0?v:((o&~(~0u>>(8*k)))|v>>(8*k)))); break; }
        case 42: { u32 k=ea&3; for(u32 i=0;i<=k;i++) wr(m,(ea&~3u)+i,(u32)S(rt)>>(8*(3-k+i)),1); break; }
        case 46: { u32 k=ea&3; for(u32 i=k;i<4;i++) wr(m,(ea&~3u)+i,(u32)S(rt)>>(8*(i-k)),1); break; }
        case 28: { u32 mm=fn; if(mm==24){ s64 p=(s64)(s32)S(rs)*(s32)S(rt); m->lo1=(s64)(s32)p; m->hi1=(s64)(s32)(p>>32); set(m,rd_,m->lo1); }
            else if(mm==26){ s32 a=S(rs),b=S(rt); if(b==0){ m->lo1=a<0?1:-1; m->hi1=(s64)a; } else if(b==-1){ m->lo1=(s64)(s32)(0u-(u32)a); m->hi1=0; } else { m->lo1=(s64)(a/b); m->hi1=(s64)(a%b);} }
            else if(mm==27){ u32 a=S(rs),b=S(rt); if(b==0){ m->lo1=-1; m->hi1=(s64)(s32)a; } else { m->lo1=(s64)(s32)(a/b); m->hi1=(s64)(s32)(a%b);} }
            else if(mm==16) set(m,rd_,m->hi1); else if(mm==18) set(m,rd_,m->lo1); else if(mm==17) m->hi1=S(rs); else if(mm==19) m->lo1=S(rs);
            else if(mm==0){ s64 t=(s64)((u64)(u32)m->lo|(u64)(u32)m->hi<<32)+(s64)(s32)S(rs)*(s32)S(rt); m->lo=(s64)(s32)t; m->hi=(s64)(s32)(t>>32); set(m,rd_,m->lo); }
            else if(mm==9&&sa==14){ u64 a=m->r[rs][0],b=m->r[rt][0]; if(rd_){ m->r[rd_][1]=a; m->r[rd_][0]=b; } }
            else if(mm==41&&sa==14){ u64 a=m->r[rs][1],b=m->r[rt][1]; if(rd_){ m->r[rd_][0]=a; m->r[rd_][1]=b; } }
            else if(mm==41&&sa==18){ if(rd_) for(int i=0;i<2;i++) m->r[rd_][i]=m->r[rs][i]|m->r[rt][i]; }
            else goto bad; break; }
        case 30: ea&=~15u; if(rt){ m->r[rt][0]=rd(m,ea,8); m->r[rt][1]=rd(m,ea+8,8); } break;
        case 31: ea&=~15u; wr(m,ea,m->r[rt][0],8); wr(m,ea+8,m->r[rt][1],8); break;
        case 32: set(m,rt,(s64)(s8)rd(m,ea,1)); break; case 33: set(m,rt,(s64)(s16)rd(m,ea,2)); break; case 35: set(m,rt,(s64)(s32)rd(m,ea,4)); break;
        case 36: set(m,rt,rd(m,ea,1)); break; case 37: set(m,rt,rd(m,ea,2)); break; case 39: set(m,rt,rd(m,ea,4)); break; case 55: set(m,rt,rd(m,ea,8)); break;
        case 40: wr(m,ea,S(rt),1); break; case 41: wr(m,ea,S(rt),2); break; case 43: wr(m,ea,S(rt),4); break; case 63: wr(m,ea,S(rt),8); break;
        case 47: case 51: break;
        case 49: m->f[rt].u=rd(m,ea,4); break; case 57: wr(m,ea,m->f[rt].u,4); break;
        case 17: { int fs=rd_,ft=rt,fd=sa;
            if(rs==0) set(m,rt,(s64)(s32)m->f[fs].u); else if(rs==4) m->f[fs].u=S(rt); else if(rs==2) set(m,rt,m->cc?0x800000:0); else if(rs==6) ;
            else if(rs==8){ int c=m->cc; if(rt==0){ if(!c)npc2=br; } else if(rt==1){ if(c)npc2=br; } else if(rt==2) LIKELY(!c); else LIKELY(c); }
            else if(rs==20){ if(fn==32) m->f[fd].f=(float)(s32)m->f[fs].u; else goto bad; }
            else if(rs==16){ float a=m->f[fs].f,b=m->f[ft].f; switch(fn){
                case 0: m->f[fd].f=clampf(a+b); break; case 1: m->f[fd].f=clampf(a-b); break; case 2: m->f[fd].f=clampf(a*b); break;
                case 3: m->f[fd].f=b==0?(((m->f[fs].u^m->f[ft].u)>>31)?-3.4028234e38f:3.4028234e38f):clampf(a/b); break;
                case 4: m->f[fd].f=sqrtf(fabsf(b)); break; case 5: m->f[fd].u=m->f[fs].u&0x7fffffff; break; case 6: m->f[fd].u=m->f[fs].u; break; case 7: m->f[fd].u=m->f[fs].u^0x80000000; break;
                case 22: m->f[fd].f=b==0?3.4028234e38f:clampf(a/sqrtf(fabsf(b))); break;
                case 24: m->acc=clampf(a+b); break; case 25: m->acc=clampf(a-b); break; case 26: m->acc=clampf(a*b); break;
                case 28: m->f[fd].f=clampf(m->acc+a*b); break; case 29: m->f[fd].f=clampf(m->acc-a*b); break; case 30: m->acc=clampf(m->acc+a*b); break; case 31: m->acc=clampf(m->acc-a*b); break;
                case 36: m->f[fd].u=cvtw(a); break; case 40: m->f[fd].f=a>b?a:b; break; case 41: m->f[fd].f=a<b?a:b; break;
                case 48: m->cc=0; break; case 50: m->cc=a==b; break; case 52: m->cc=a<b; break; case 54: m->cc=a<=b; break; default: goto bad; } }
            else goto bad; break; }
        default: goto bad; }
        /* a call out: its delay slot runs, then the stub */
        if(pend&&pstate==0){ pstate=1; pc=npc; npc=npc2; continue; }
        if(pend&&pstate==1){ u32 T=pend; pend=0; pstate=0; stub(m,T); if(m->status) return; if(plink){ pc=npc; npc=pc+4; } else { pc=(u32)S(31); npc=pc+4; } continue; }
        pc=npc; npc=npc2; continue;
    bad: m->status=6; m->bad=w; return;
    }
}
static M* mk(u32 fill){ M*m=calloc(1,sizeof *m); m->calls=malloc(3000*sizeof(Call)); m->fill=fill; return m; }
static void fr(M*m){ for(int i=0;i<HN;i++){ Page*p=m->h[i]; while(p){ Page*n=p->next; free(p); p=n; } } free(m->calls); free(m); }
static int feq(u32 a,u32 b){ union{u32 u;float f;}x={a},y={b}; if(a==b) return 1; if(((a|b)&0x7fffffff)==0) return 1; float d=fabsf(x.f-y.f), s=fabsf(x.f)>fabsf(y.f)?fabsf(x.f):fabsf(y.f); u32 ea=a>>23&255,eb=b>>23&255; if(ea<60||eb<60||ea==255||eb==255) return s<1e-12f&&ea<87&&eb<87&&(a&0x7f800000)&&(b&0x7f800000); return d<=s*2e-4f||(d<2e-3f&&s<200.f); }
static int same(M*A,M*B,u32 a,u32 b){ if(a==b) return 1; if(isstk(a)&&isstk(b)) return 1; if(b>=LOCAL&&b<RA){ for(int i=0;i<16;i++){ u8 x=rb(A,a+i),y=rb(B,b+i); if(x!=y) return 0; if(!x) break; } return 1; } return feq(a,b); }
/* args: 8 ints, 8 floats. livein(target): which registers count, by table (16 bits per function address/4). rk: result kind.
   out: [0] verdict: 0 same, 1 differs, 2 not comparable; [1] what: 1 call count/target, 2 call argument, 3 memory, 4 result, 5 end; [2..] details */
static const u16 *live; static u32 liven; void em_live(const u16*p,u32 n){ live=p; liven=n; }
static const u8 *argk; static u32 argkn; void em_argk(const u8*p,u32 n){ argk=p; argkn=n; }
static u32 nrw(u32 t,int j,u32 v){ int k=t/4<argkn/8?argk[(t/4)*8+j]:0; return k==1||k==2?v&255:k==3||k==4?v&65535:v; }
static u32 alias_[64][2]; static int nal; void em_alias(u32 a,u32 b){ alias_[nal][0]=a; alias_[nal++][1]=b; }
static u32 al(u32 t){ for(int i=0;i<nal;i++) if(alias_[i][0]==t) return alias_[i][1]; return t; }
/* what the memory holds in places, for a function that wants a certain state (--set) */
static u32 sets[64][3]; static int nset; void em_set(const u32*p,int n){ nset=n>64?64:n; memcpy(sets,p,nset*12); }
/* the original against itself, with other values in the registers nobody has set: what differs then hangs on them, in both */
static int SELF; void em_self(int s){ SELF=s; }
void em_pair(u32 sd,u32 fill,u32 pa,u32 lo,u32 hi,u32 pb,const u32*ia,const float*fa,int rk,u32 gp,long cap,u8*cov,u32*out){
    seed=sd; memset(out,0,16*4); M*A=mk(fill),*B=mk(fill); M*mm[2]={A,B};
    for(int k=0;k<2;k++) for(int i=0;i<nset;i++) for(u32 j=0;j<sets[i][1];j++) page(mm[k],(sets[i][0]+j)>>12)->d[(sets[i][0]+j)&4095]=sets[i][2]>>(8*j);
    for(int k=0;k<2;k++){ M*m=mm[k]; for(int i=0;i<8;i++){ S(4+i)=(s64)(s32)ia[i]; m->f[12+i].f=fa[i]; } S(28)=gp; S(29)=STACK; S(31)=RA; for(int i=16;i<24;i++) S(i)=0x11110000+i; S(30)=0x1111001e;
        if(SELF&&k){ for(int i=16;i<24;i++) S(i)=0x22220003+i*0x101; S(30)=0x22220005; for(int i=8;i<16;i++) S(i)=0x33330007+i*0x101; S(24)=S(25)=0x33330009; S(2)=0x33330011; S(3)=0x33330013; S(1)=0x33330015; for(int i=0;i<32;i++) if(i<12||i>19) m->f[i].f=7.25f+i; }
        run(m,k&&!SELF?pb:pa,lo,k&&!SELF?lo:hi,cap,k||SELF?0:cov); }
    out[8]=A->status; out[9]=B->status; out[10]=A->bad; out[11]=B->bad; out[12]=A->ncalls; out[13]=B->ncalls;
    if(A->status>=3||B->status>=6||(A->status==2&&B->status==2)){ out[0]=2; if(!(A->status==2)) goto end; if(A->status==2) goto end; }
    int n=A->ncalls<B->ncalls?A->ncalls:B->ncalls;
    for(int i=0;i<n;i++){ Call*x=&A->calls[i],*y=&B->calls[i]; out[14]=x->from; out[15]=y->from; u32 tx=al(x->target),ty=al(y->target); if(tx!=ty&&!(y->target>=LOCAL)){ out[0]=1; out[1]=1; out[2]=i; out[3]=x->target; out[4]=y->target; goto end; }
        u32 L=x->target/4<liven?live[x->target/4]:0;
        /* sprintf: as many as its format asks for */
        if(x->target==SPRINTF){ int c=2; u32 q=x->a[1]; for(int k=0;k<500;k++){ u8 ch=rb(A,q+k); if(!ch) break; if(ch=='%'){ if(rb(A,q+k+1)=='%') k++; else c++; } } if(c<8) L=(L&0xFF00)|((1u<<c)-1); }
        for(int j=0;j<8;j++){ if((L>>j&1)&&nrw(x->target,j,x->a[j])!=nrw(x->target,j,y->a[j])&&!(same(A,B,x->a[j],y->a[j])&&(!isstk(x->a[j])||!isstk(y->a[j])||feq(x->deref[j],y->deref[j])||isstk(x->deref[j])||!(x->bufw[j]&1)||((x->a[j]&3)&&((x->deref[j]^y->deref[j])&255)==0)))){ out[0]=1; out[1]=2; out[2]=i; out[3]=x->target; out[4]=j; out[5]=x->a[j]; out[6]=y->a[j]; if(isstk(x->a[j])&&isstk(y->a[j])){ out[1]=6; out[5]=x->deref[j]; out[6]=y->deref[j]; } goto end; }
            if((L>>j&1)&&isstk(x->a[j])&&isstk(y->a[j])) for(int k=1;k<26;k++) if((x->bufw[j]>>k&1)&&!isstk(x->buf[j][k])&&!same(A,B,x->buf[j][k],y->buf[j][k])){ out[0]=1; out[1]=7; out[2]=i; out[3]=x->target; out[4]=j; out[5]=x->buf[j][k]; out[6]=y->buf[j][k]; out[7]=k; goto end; }
            union{float f;u32 u;}p={x->f[j]},q={y->f[j]}; if((L>>(8+j)&1)&&!feq(p.u,q.u)){ out[0]=1; out[1]=2; out[2]=i; out[3]=x->target; out[4]=8+j; out[5]=p.u; out[6]=q.u; goto end; } } }
    if(A->ncalls!=B->ncalls){ out[14]=A->ncalls>n?A->calls[n].from:0; out[15]=B->ncalls>n?B->calls[n].from:0; out[0]=1; out[1]=1; out[2]=n; out[3]=A->ncalls>n?A->calls[n].target:0; out[4]=B->ncalls>n?B->calls[n].target:0; goto end; }
    if(A->status!=B->status){ out[0]=1; out[1]=5; goto end; }
    for(int k=0;k<2;k++) for(int i=0;i<HN;i++) for(Page*p=mm[k]->h[i];p;p=p->next){ u32 a=p->no<<12; if(isstk(a)||a>=LOCAL) continue; for(u32 o=0;o<4096;o+=4){ if(!(*(u32*)(p->w+o))) continue; u32 x=rd(A,a+o,4),y=rd(B,a+o,4); if(!same(A,B,x,y)){ out[0]=1; out[1]=3; out[2]=a+o; out[14]=page(A,a>>12)->by[o/4]; out[15]=page(B,a>>12)->by[o/4]; out[5]=x; out[6]=y; goto end; } } }
    if(rk){ u32 x=A->r[2][0],y=B->r[2][0]; if(rk==9){ x=A->f[0].u; y=B->f[0].u; } else if(rk==1||rk==2){ x&=255; y&=255; } else if(rk==3||rk==4){ x&=65535; y&=65535; } if(!same(A,B,x,y)){ out[0]=1; out[1]=4; out[5]=x; out[6]=y; } }
end: fr(A); fr(B); }
