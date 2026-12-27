// bell116.c - Bell-level simulator for BB(6) candidate no. 116
//   1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB
//
// Build:  gcc -O2 -o bell116 bell116.c
// Run:    ./bell116 [-n BELLS] [-w] [-q]
//           -n BELLS  number of Bell starts to compute (default 200)
//           -w        window mode only (every sweep with the TM window, no formulas; for checking)
//           -q        quiet: print only one summary line per Bell (no tape)
//   Each line also shows the HALT indicator: quick=1 if the leftmost defect is < 12 blocks from the left end,
//   run = current number of quick Bells in a row, maxrun = longest run so far (see closure116.md).
//
// How it works (details in README_bell116.md):
//  * The tape at the start of a sweep (head at a new leftmost cell in state D) is
//      c0 B^g0 c1 B^g1 ... c(m-1) B^g(m-1) cm        B = 1111111100,
//    where c0 is the left end, cm the right end word E and c1..c(m-1) the defects ("digits").
//  * Three shift rules are verified at start-up by running the TM (translated cycles):
//      F : state D enters a block B from the left             -> 30 steps, next block
//      RN: state B returns over a converted block (no Bell)   -> 76 steps
//      RR: state A returns over a converted block (Bell sweep)-> 38 steps
//    With them, a window in which every long gap is cut to GT blocks behaves exactly like the real
//    tape, provided the head reaches the canonical F context J0 blocks into the gap and the canonical
//    RN/RR context J0 blocks before its end.  This is checked in every window run ("certified").
//  * Window sweeps: like dsim116.c, one sweep at a time on a certified window (memoised).
//  * Formula steps: every defect is a deterministic automaton (its isolated arrival rule is
//    computed once on a certified window).  As long as all gaps stay >= GT blocks (checked with
//    conservative bounds) the next n sweeps are summed in closed form: arrivals, passes, positions,
//    and the exact step count (106 steps per crossed block plus a constant per defect transition).
//    Collisions, the start of each Bell (new defect at the left end), the Bell sweep itself and any
//    unknown word are done with window sweeps.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "big.h"

#define GT 12          // gaps >= GT blocks are cut to GT in windows
#define J0 3           // canonical contexts must be reached J0 blocks into / before the end of a gap
#define MAXU 1024
static const char *TMs="1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB";
static int TW[6][2],TMv[6][2],TN[6][2];
static const char *BB="1111111100";
#ifndef START
#define START 4   // table of no. 116 started in state E = no. 148 mirrored
#endif
static int quiet=0, winonly=0;

// ---------------------------------------------------------------- state
static char *c[MAXU]; static big g[MAXU]; static int m;   // units c[0..m], gaps g[0..m-1]
static big lo;            // absolute cell of c[0][0] (= head position at sweep start)
static big steps;         // TM steps so far
static big sweeps_bell;   // sweeps in the current Bell interval
static ll nwin=0, nform=0, nformsweeps_small=0;
static char *sdup(const char*s){size_t n=strlen(s);char*r=malloc(n+1);memcpy(r,s,n+1);return r;}
static char *sndup(const char*s,size_t n){char*r=malloc(n+1);memcpy(r,s,n);r[n]=0;return r;}
static uint64_t hsh(const char*s){uint64_t h=1469598103934665603ULL; while(*s){h^=(unsigned char)*s++; h*=1099511628211ULL;} return h;}

// ---------------------------------------------------------------- TM on a window
static unsigned char *cell; static int cellcap=0;
static char Fctx[21],RNctx[21],RRctx[21];  // canonical contexts (cells x-10..x+9 at arrival at boundary x)
static int ctx_ready=0;
static int memcmp_ctx(const unsigned char*cl,const char*ctx){ for(int i=0;i<20;i++) if(cl[i]!=ctx[i]-'0') return 1; return 0; }
typedef struct { int tpos,t; } Gap;        // a cut gap in a window: first block at tpos, t blocks
// run one sweep: head at window index 0 in state D until it reaches a new minimum in state D.
// res: 0 normal, 1 Bell (a new minimum was reached in state B), 2 head reached index 'guard' (abort)
// per cut gap: crossed (0/1), per-block surplus cost (106 or 68)
static int runwin(const char*w,int n,int guard,Gap*gp,int ng,char**out,int*start,ll*st,ll*bellst,int*reach,int*crossed,int*blkcost){
  int pad=64, cap=n+2*pad+4096;
  if(cap>cellcap){ free(cell); cell=malloc(cap); cellcap=cap; }
  memset(cell,0,cap);
  for(int i=0;i<n;i++) cell[pad+i]=w[i]-'0';
  int h=pad, s=3, mn=pad, mx=pad, bell=0; ll k=0; *bellst=-1;
  static int okf[MAXU],okr[MAXU],mid[MAXU],farseen[MAXU],fdone[MAXU],rdone[MAXU],rstate[MAXU],retf[MAXU],midafter[MAXU];
  for(int q=0;q<ng;q++){okf[q]=okr[q]=mid[q]=farseen[q]=fdone[q]=rdone[q]=retf[q]=midafter[q]=0;rstate[q]=-1;}
  while(1){
    int b=cell[h], ns=TN[s][b]; if(ns<0){fprintf(stderr,"HALT reached inside a window! (window: %s)\n",w);exit(2);}
    int oh=h;
    cell[h]=TW[s][b]; h+=TMv[s][b]; s=ns; k++;
    if(h>mx) mx=h;
    if(ng && ctx_ready) for(int q=0;q<ng;q++){
      int x0=pad+gp[q].tpos, t=gp[q].t;
      int xf=x0+10*J0, xr=x0+10*(t-J0), xm=x0+10*(t/2), xe=x0+10*t;
      if(h==xm){ mid[q]=1; if(retf[q]) midafter[q]=1; }
      if(h>=xe) farseen[q]=1;
      if(!fdone[q] && oh==xf-1 && h==xf){ fdone[q]=1; okf[q]= (s==3) && !memcmp_ctx(cell+xf-10,Fctx); }
      if(!rdone[q] && farseen[q] && oh==xr+1 && h==xr){ rdone[q]=1; rstate[q]=s;
        okr[q]= (s==1 && !memcmp_ctx(cell+xr-10,RNctx)) || (s==0 && !memcmp_ctx(cell+xr-10,RRctx)); }
      if(rdone[q] && !retf[q] && oh==xf+1 && h==xf) retf[q]=1;
    }
    if(guard>=0 && h>=pad+guard){ *reach=h-pad; return 2; }
    if(h<mn){ mn=h; if(s==1){ if(!bell) *bellst=k; bell=1; } if(s==3) break; }
    if(h<2||h>=cap-2){fprintf(stderr,"window overflow\n");exit(2);}
    if(k>4000000000LL){fprintf(stderr,"window too long\n");exit(2);}
  }
  for(int q=0;q<ng;q++){
    crossed[q]=0; blkcost[q]=0;
    if(!mid[q]) continue;
    if(!(okf[q] && farseen[q] && okr[q] && retf[q] && !midafter[q])){
      fprintf(stderr,"window not certified (gap %d: F %d far %d R %d back %d again %d)\nwindow %s\n",q,okf[q],farseen[q],okr[q],retf[q],midafter[q],w); exit(3); }
    crossed[q]=1; blkcost[q]= rstate[q]==1 ? 106 : 68;
  }
  int hiend = mx>pad+n-1? mx : pad+n-1; int L=hiend-mn+1; char*o=malloc(L+1);
  for(int i=0;i<L;i++) o[i]='0'+cell[mn+i]; o[L]=0;
  *out=o; *start=mn-pad; *st=k; *reach=mx-pad; return bell;
}

// ---------------------------------------------------------------- shift rules (verified at start-up)
static void ctx_at(const unsigned char*cl,char*out){ for(int i=0;i<20;i++) out[i]='0'+cl[i]; out[20]=0; }
static void verify_rules(void){
  for(int mode=0;mode<2;mode++){
    char w[2000]; int n=0; strcpy(w,"01111100"); n=8; int NB=30;
    for(int i=0;i<NB;i++){memcpy(w+n,BB,10);n+=10;}
    if(mode==0){ strcpy(w+n,"111100111100"); n+=12; for(int i=0;i<5;i++){memcpy(w+n,BB,10);n+=10;} }
    else { strcpy(w+n,"111111111111"); n+=12; }
    w[n]=0;
    int pad=64,cap=n+2*pad+512; unsigned char*cl=calloc(cap,1); for(int i=0;i<n;i++) cl[pad+i]=w[i]-'0';
    int h=pad,s=3,mn=pad,far=0; ll k=0;
    ll fa[64],ra[64]; int fs[64],rs[64]; char fc[64][21],rc[64][21]; int fmin[64],fmax[64],rmin[64],rmax[64];
    for(int b=0;b<=NB;b++){fa[b]=ra[b]=-1;}
    int curf=-1,curr=-1;
    while(1){
      int bit=cl[h],ns=TN[s][bit]; int oh=h; cl[h]=TW[s][bit]; h+=TMv[s][bit]; s=ns; k++;
      if(curf>=0){ if(oh<fmin[curf])fmin[curf]=oh; if(oh>fmax[curf])fmax[curf]=oh; }
      if(curr>=0){ if(oh<rmin[curr])rmin[curr]=oh; if(oh>rmax[curr])rmax[curr]=oh; }
      for(int b=0;b<=NB;b++){ int x=pad+8+10*b;
        if(fa[b]<0 && oh==x-1 && h==x){ fa[b]=k; fs[b]=s; ctx_at(cl+x-10,fc[b]); curf=b; fmin[b]=1<<30; fmax[b]=-1; }
        if(far && ra[b]<0 && oh==x+1 && h==x){ ra[b]=k; rs[b]=s; ctx_at(cl+x-10,rc[b]); curr=b; rmin[b]=1<<30; rmax[b]=-1; } }
      if(h>=pad+8+10*NB) far=1;
      if(h<mn){ mn=h; if(s==3) break; }
    }
    for(int b=5;b<NB-5;b++){ int x=pad+8+10*b;
      if(fs[b]!=3||strcmp(fc[b],fc[b+1])||fa[b+1]-fa[b]!=30||fmin[b]<x-10||fmax[b]>x+9){fprintf(stderr,"forward rule check failed at block %d\n",b);exit(4);}
      if(rs[b]!=(mode?0:1)||strcmp(rc[b],rc[b+1])||ra[b]-ra[b+1]!=(mode?38:76)||rmin[b+1]<x+1||rmax[b+1]>x+19){fprintf(stderr,"return rule check failed at block %d mode %d\n",b,mode);exit(4);} }
    strcpy(Fctx,fc[10]); if(mode==0) strcpy(RNctx,rc[10]); else strcpy(RRctx,rc[10]);
    free(cl);
  }
  ctx_ready=1;
  if(!quiet) fprintf(stderr,"shift rules verified: F (state D, 30 steps/block), RN (state B, 76), RR (state A, 38)\n  F ctx %s\n  RN ctx %s\n  RR ctx %s\n",Fctx,RNctx,RRctx);
}

// ---------------------------------------------------------------- window memo
typedef struct ME { char *key; char *out; int start; ll st,bellst; int res,reach,ng; int *crossed,*blkcost; struct ME*next; } ME;
#define HB (1<<20)
static ME **ht; static ll nmemo=0;
static void memo_clear(void){ for(int i=0;i<HB;i++){ ME*e=ht[i]; while(e){ME*n=e->next; free(e->key);free(e->out);free(e->crossed);free(e->blkcost);free(e);e=n;} ht[i]=0;} nmemo=0; }
static ME *run_memo(const char*w,int n,int guard,Gap*gp,int ng){
  uint64_t h=hsh(w); ME*e=ht[h&(HB-1)]; while(e&&strcmp(e->key,w)) e=e->next;
  if(e) return e;
  e=calloc(1,sizeof(ME)); e->crossed=malloc(sizeof(int)*(ng+1)); e->blkcost=malloc(sizeof(int)*(ng+1)); e->ng=ng;
  e->res=runwin(w,n,guard,gp,ng,&e->out,&e->start,&e->st,&e->bellst,&e->reach,e->crossed,e->blkcost);
  if(e->res==2){ free(e->crossed);free(e->blkcost);free(e); return NULL; }
  e->key=sdup(w); e->next=ht[h&(HB-1)]; ht[h&(HB-1)]=e; nmemo++;
  if(nmemo>3000000){ /* keep memory bounded */ }
  return e;
}

// ---------------------------------------------------------------- parsing
typedef struct { int pos,len; } Seg;
static int isblk(const char*s,int n,int p){ return p+10<=n && !memcmp(s+p,BB,10); }
static int parse(const char*s,int n,Seg*cs,Seg*gs){
  int k=0,p=0;
  while(1){
    int q=p; while(q<n && !isblk(s,n,q)) q++;
    cs[k].pos=p; cs[k].len=q-p;
    if(q>=n) return k+1;
    int r=q; while(isblk(s,n,r)) r+=10;
    gs[k].pos=q; gs[k].len=(r-q)/10; k++; p=r;
    if(p>=n){ cs[k].pos=p; cs[k].len=0; return k+1; }
  }
}

// ---------------------------------------------------------------- pass prediction (only to choose window size)
typedef struct P { char*k; int v; struct P*next; } P;
static P *pt[1<<16];
static int predict_pass(const char*u){ uint64_t h=hsh(u)&((1<<16)-1); for(P*p=pt[h];p;p=p->next) if(!strcmp(p->k,u)) return p->v; return 1; }
static void learn_pass(const char*u,int v){ uint64_t h=hsh(u)&((1<<16)-1); for(P*p=pt[h];p;p=p->next) if(!strcmp(p->k,u)){p->v=v;return;} P*p=malloc(sizeof(P)); p->k=sdup(u); p->v=v; p->next=pt[h]; pt[h]=p; }

// ---------------------------------------------------------------- one sweep on a window
static int Tcut(big gg){ return big_cmpll(gg,GT)>=0 ? GT : (int)big_toll(gg); }
static int window_sweep(big *bellsteps){
  int j=1;
  while(j<m && predict_pass(c[j])==1) j++;
  for(;;){
    int guard=(j<m)? j+1 : -1;
    int last=(guard>=0)?guard:m;
    size_t cap=64; for(int i=0;i<=last;i++) cap+=strlen(c[i])+10*(GT+1);
    char*w=malloc(cap); int n=0, gstart=-1;
    static int tpos[MAXU],tlen[MAXU],cut[MAXU]; Gap gp[MAXU]; int ngp=0; static int gidx[MAXU];
    for(int i=0;i<=last;i++){
      if(i==guard) gstart=n;
      int L=strlen(c[i]); memcpy(w+n,c[i],L); n+=L;
      if(i<last){ int t=Tcut(g[i]); tpos[i]=n; tlen[i]=t; cut[i]=big_cmpll(g[i],GT)>=0;
        if(cut[i]){ gp[ngp].tpos=n; gp[ngp].t=t; gidx[i]=ngp; ngp++; }
        for(int q=0;q<t;q++){memcpy(w+n,BB,10);n+=10;} }
    }
    w[n]=0;
    if(ngp>MAXU-2){fprintf(stderr,"too many gaps in a window\n");exit(5);}
    ME*e=run_memo(w,n,gstart,gp,ngp);
    if(!e){ free(w); j++; continue; }
    nwin++;
    { int lr=0,pos=0; for(int i=0;i<=last;i++){ int L=strlen(c[i]); if(pos<=e->reach) lr=i; pos+=L; if(i<last) pos+=10*tlen[i]; }
      for(int i=1;i<lr;i++) learn_pass(c[i],1); if(lr>=1 && !e->res) learn_pass(c[lr],0); if(e->res) for(int i=1;i<=m;i++) learn_pass(c[i],1); }
    big add=big_ll(0);
    for(int i=0;i<last;i++) if(cut[i] && e->crossed[gidx[i]]) add=big_add(add,big_mulll(big_addll(g[i],-tlen[i]),e->blkcost[gidx[i]]));
    if(e->res==1) *bellsteps=big_add(big_addll(steps,e->bellst),add);
    steps=big_add(big_addll(steps,e->st),add);
    const char*out=e->out; int L=strlen(out);
    static Seg cs[2*MAXU],gs[2*MAXU]; int k=parse(out,L,cs,gs);
    static big ng[2*MAXU]; for(int q=0;q<k-1;q++) ng[q]=big_ll(gs[q].len);
    for(int i=0;i<last;i++) if(cut[i]){
      int mid=tpos[i]+5*tlen[i]-e->start; int f=-1;
      for(int q=0;q<k-1;q++) if(gs[q].pos<=mid && mid<gs[q].pos+10*gs[q].len){f=q;break;}
      if(f<0){fprintf(stderr,"long gap lost\n");exit(4);}
      ng[f]=big_add(ng[f],big_addll(g[i],-tlen[i]));
    }
    int tail=m-last;
    int emptytail=0; if(cs[k-1].len==0){ if(tail==0){fprintf(stderr,"empty tail at end\n");exit(5);} emptytail=1; }
    static char *rc[2*MAXU]; static big rg[2*MAXU]; int rm=0;
    for(int q=0;q<k;q++){ rc[rm]=sndup(out+cs[q].pos,cs[q].len); if(q<k-1) rg[rm]=ng[q]; rm++; }
    rm--;
    for(int i=0;i<=last;i++) free(c[i]);
    if(emptytail){ big extra=rg[rm-1]; free(rc[rm]); rm--; g[last]=big_add(g[last],extra); }
    if(tail>0){ rg[rm]=g[last]; for(int i=last+1;i<=m;i++){ rm++; rc[rm]=c[i]; if(i<m) rg[rm]=g[i]; } }
    if(rm>=MAXU){fprintf(stderr,"too many units\n");exit(6);}
    for(int i=0;i<=rm;i++){ c[i]=rc[i]; if(i<rm) g[i]=rg[i]; }
    m=rm;
    lo=big_addll(lo,e->start);
    free(w);
    return e->res;
  }
}

// ---------------------------------------------------------------- digit automaton (isolated arrival rule)
static char *C0canon; static const char *S3c="11110000111100";
typedef struct { char *c; int last; int ok,pass,bell,len,shift; ll cost; char *nc; int next; int walked; } Ent;
static Ent *ent; static int nent=0,capent=0;
typedef struct EH { int idx; struct EH*next; } EH; static EH *eh[1<<16];
static ll tauS3; static int haveS3=0;
static int get_entry(const char*cc,int last);
static int compute_entry(const char*cc,int last){
  if(nent==capent){ capent=capent?2*capent:1024; ent=realloc(ent,sizeof(Ent)*capent); }
  int id=nent++; Ent*E=&ent[id]; memset(E,0,sizeof(Ent)); E->c=sdup(cc); E->last=last; E->len=strlen(cc); E->next=-1;
  uint64_t h=hsh(cc)^(last?0x9e3779b97f4a7c15ULL:0); EH*x=malloc(sizeof(EH)); x->idx=id; x->next=eh[h&0xffff]; eh[h&0xffff]=x;
  int L0=strlen(C0canon), n=0; char*w=malloc(L0+E->len+40*GT+64);
  memcpy(w,C0canon,L0); n=L0; Gap gp[2]; int ngp=0;
  gp[ngp].tpos=n; gp[ngp].t=GT; ngp++; for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;}
  int upos=n; memcpy(w+n,cc,E->len); n+=E->len;
  if(!last){ gp[ngp].tpos=n; gp[ngp].t=GT; ngp++; for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;} memcpy(w+n,S3c,14); n+=14; }
  w[n]=0;
  char*out; int start,reach,crossed[2],blk[2]; ll st,bst;
  int res=runwin(w,n,-1,gp,ngp,&out,&start,&st,&bst,&reach,crossed,blk);
  E->ok=0;
  if(res==1){ if(last){ E->ok=1; E->pass=1; E->bell=1; } free(out); free(w); return id; }
  int Lo=strlen(out); Seg cs[16],gs[16]; int k=parse(out,Lo,cs,gs);
  if(k==(last?2:3) && start==-2 && cs[0].len==L0 && !memcmp(out,C0canon,L0) && gs[0].len>=GT-1 && (last || gs[1].len>=GT-1)){
    E->ok=1; E->pass= last?0:crossed[1];
    E->shift = (start+cs[1].pos) - upos;
    E->nc=sndup(out+cs[1].pos,cs[1].len);
    if(E->pass) E->cost = st - 106LL*2*GT - tauS3;
    else E->cost = st - 106LL*GT;
  }
  free(out); free(w); return id;
}
static int get_entry(const char*cc,int last){
  uint64_t h=hsh(cc)^(last?0x9e3779b97f4a7c15ULL:0);
  for(EH*x=eh[h&0xffff];x;x=x->next) if(ent[x->idx].last==last && !strcmp(ent[x->idx].c,cc)) return x->idx;
  return compute_entry(cc,last);
}
static int entry_next(int id){ Ent*E=&ent[id]; if(E->next<0 && E->ok && !E->bell){ int nx=get_entry(E->nc,E->last); ent[id].next=nx; } return ent[id].next; }

// walk of the automaton from a state
typedef struct { int mu,lam,lim,bellAt,closed; int *st; ll *cs,*ps,*co,*ee; ll cycS,cycP,cycC,drop,rise; } Walk;
static Walk *walks; static int capw=0;
static Walk *get_walk(int id){
  if(id>=capw){ int nc=capw?capw:1024; while(nc<=id) nc*=2; walks=realloc(walks,sizeof(Walk)*nc); memset(walks+capw,0,sizeof(Walk)*(nc-capw)); capw=nc; }
  Walk*W=&walks[id]; if(W->st) return W;
  int cap=64,n=0; int *st=malloc(sizeof(int)*cap); ll*cs=malloc(sizeof(ll)*cap),*ps=malloc(sizeof(ll)*cap),*co=malloc(sizeof(ll)*cap),*ee=malloc(sizeof(ll)*cap);
  st[0]=id; cs[0]=ps[0]=co[0]=0; ee[0]=ent[id].len; n=1;
  W->mu=-1; W->lam=0; W->lim=-1; W->bellAt=-1; W->closed=0;
  while(1){
    int cur=st[n-1]; Ent*E=&ent[cur];
    if(!E->ok){ W->lim=n-1; break; }              // arrival n cannot be done by formula
    if(E->bell){ W->bellAt=n; W->lim=n-1; break; }  // arrival n is the Bell
    int nx=entry_next(cur); E=&ent[cur];
    if(n==cap){ cap*=2; st=realloc(st,sizeof(int)*cap); cs=realloc(cs,sizeof(ll)*cap); ps=realloc(ps,sizeof(ll)*cap); co=realloc(co,sizeof(ll)*cap); ee=realloc(ee,sizeof(ll)*cap); }
    st[n]=nx; cs[n]=cs[n-1]+E->shift; ps[n]=ps[n-1]+E->pass; co[n]=co[n-1]+E->cost; ee[n]=cs[n]+ent[nx].len;
    n++;
    int rep=-1; for(int i=0;i<n-1;i++) if(st[i]==nx){rep=i;break;}
    if(rep>=0){ W->mu=rep; W->lam=n-1-rep; break; }
    if(n>100000){ W->lim=n-1; break; }
  }
  W->st=st; W->cs=cs; W->ps=ps; W->co=co; W->ee=ee;
  if(W->lam>0){ W->cycS=cs[W->mu+W->lam]-cs[W->mu]; W->cycP=ps[W->mu+W->lam]-ps[W->mu]; W->cycC=co[W->mu+W->lam]-co[W->mu];
    W->closed = (W->cycP>=1 && W->cycS>0); }
  // bounds: max drop of the start, max rise of the end, over two cycles
  int len = W->lam>0 ? W->mu+W->lam : W->lim; ll drop=0,rise=0;
  // extend to two cycles if needed
  ll xs[4096],xe[4096]; int N=0;
  if(W->lam>0){ for(int r=0;r<=W->mu+2*W->lam && N<4096;r++){ int i=r<=W->mu+W->lam? r : W->mu+((r-W->mu)%W->lam); ll k=r<=W->mu+W->lam?0:1;
      xs[N]=cs[i]+k*W->cycS; xe[N]=ee[i]+k*W->cycS; N++; } }
  else { for(int r=0;r<=len && N<4096;r++){ xs[N]=cs[r]; xe[N]=ee[r]; N++; } }
  for(int a=0;a<N;a++) for(int b=a;b<N;b++){ if(xs[a]-xs[b]>drop) drop=xs[a]-xs[b]; if(xe[a]-xe[b]>rise) rise=xe[a]-xe[b]; }
  W->drop=drop; W->rise=rise;
  return W;
}
// state after r arrivals (r <= limit for open walks)
typedef struct { int st; big cs,ps,co; ll ee; } At;
static At walk_at(Walk*W,big r){
  At a;
  if(W->lam==0 || big_cmpll(r,W->mu+W->lam)<=0){ ll ri=big_toll(r); if(W->lam==0 && ri>W->lim){fprintf(stderr,"walk beyond limit\n");exit(7);}
    a.st=W->st[ri]; a.cs=big_ll(W->cs[ri]); a.ps=big_ll(W->ps[ri]); a.co=big_ll(W->co[ri]); a.ee=W->ee[ri]-W->cs[ri]; return a; }
  ll rem; big k=big_divll(big_addll(r,-W->mu),W->lam,&rem); int i=W->mu+(int)rem;
  a.st=W->st[i]; a.cs=big_add(big_ll(W->cs[i]),big_mulll(k,W->cycS)); a.ps=big_add(big_ll(W->ps[i]),big_mulll(k,W->cycP));
  a.co=big_add(big_ll(W->co[i]),big_mulll(k,W->cycC)); a.ee=W->ee[i]-W->cs[i]; return a;
}
// arrival index of the p-th pass (p>=1); returns -1 (as big) if impossible
static big walk_rpass(Walk*W,big p){
  if(W->bellAt>0){ if(big_cmpll(p,1)==0) return big_ll(W->bellAt); return big_ll(-1); }
  if(W->lam==0) return big_ll(-1);
  ll n=W->mu+W->lam;
  if(big_cmpll(p,W->ps[n])<=0){ ll pi=big_toll(p); for(ll i=1;i<=n;i++) if(W->ps[i]>=pi) return big_ll(i); }
  big pp=big_addll(p,-W->ps[W->mu]); ll rem; big k=big_divll(big_addll(pp,-1),W->cycP,&rem); ll need=rem+1;
  for(ll i=W->mu+1;i<=n;i++) if(W->ps[i]-W->ps[W->mu]>=need) return big_add(big_ll(i),big_mulll(k,W->lam));
  return big_ll(-1);
}
static ll gcdll(ll a,ll b){ while(b){ll t=a%b;a=b;b=t;} return a; }
// sum_{j=1..p} h(j) with h(j) = cR(j-1) - eL(q_j - 1)  (cells), using periodicity
static big gapsum_pair(Walk*WL,Walk*WR,big p){
  if(big_sgn(&p)==0) return big_ll(0);
  if(WR->lam==0 || WL->lam==0){ if(big_cmpll(p,100000)>0){fprintf(stderr,"open walk with many arrivals\n");exit(8);}
    #define HJ0(j) ({ big _q=walk_rpass(WL,big_ll(j)); At _a=walk_at(WL,big_addll(_q,-1)); At _b=walk_at(WR,big_ll((j)-1)); big_add(_b.cs, big_neg(big_addll(_a.cs,_a.ee))); })
    big sum=big_ll(0); ll pp=big_toll(p); for(ll j=1;j<=pp;j++) sum=big_add(sum,HJ0(j)); return sum; }
  // j0: both walks in their cycles
  ll j0=WR->mu+1; { ll j=1; while(1){ big q=walk_rpass(WL,big_ll(j)); if(big_cmpll(q,WL->mu+1)>=0) break; j++; } if(j>j0) j0=j; }
  ll J = WR->lam / gcdll(WR->lam,WL->cycP) * WL->cycP;
  ll DJ = (J/WR->lam)*WR->cycS - (J/WL->cycP)*WL->cycS;
  #define HJ(j) ({ big _q=walk_rpass(WL,big_ll(j)); At _a=walk_at(WL,big_addll(_q,-1)); At _b=walk_at(WR,big_ll((j)-1)); \
                  big_add(_b.cs, big_neg(big_addll(_a.cs,_a.ee))); })
  big sum=big_ll(0);
  if(big_cmpll(p,j0+J)<0){ ll pp=big_toll(p); for(ll j=1;j<=pp;j++) sum=big_add(sum,HJ(j)); return sum; }
  for(ll j=1;j<j0;j++) sum=big_add(sum,HJ(j));
  big N=big_addll(p,-(j0-1)); ll rem; big K=big_divll(N,J,&rem);
  big H=big_ll(0); big hr=big_ll(0);
  for(ll t=0;t<J;t++){ big v=HJ(j0+t); H=big_add(H,v); if(t<rem) hr=big_add(hr,v); }
  sum=big_add(sum,big_mul(K,H));
  big KK=big_divll(big_mul(K,big_addll(K,-1)),2,NULL);
  sum=big_add(sum,big_mulll(KK,DJ*J));
  sum=big_add(sum,big_add(hr,big_mulll(K,DJ*rem)));
  return sum;
}
// sum_{s=0..n-1} (c1(s) + 2s)
static big gapsum_left(Walk*W,big n){
  if(big_sgn(&n)==0) return big_ll(0);
  ll s0=W->mu; ll J=W->lam; ll DJ=W->cycS+2*J;
  #define HS(s) big_addll(walk_at(W,big_ll(s)).cs,2*(s))
  big sum=big_ll(0);
  if(W->lam==0){ ll nn=big_toll(n); for(ll s=0;s<nn;s++) sum=big_add(sum,HS(s)); return sum; }
  if(big_cmpll(n,s0+J)<0){ ll nn=big_toll(n); for(ll s=0;s<nn;s++) sum=big_add(sum,HS(s)); return sum; }
  for(ll s=0;s<s0;s++) sum=big_add(sum,HS(s));
  big N=big_addll(n,-s0); ll rem; big K=big_divll(N,J,&rem);
  big H=big_ll(0),hr=big_ll(0);
  for(ll t=0;t<J;t++){ big v=HS(s0+t); H=big_add(H,v); if(t<rem) hr=big_add(hr,v); }
  sum=big_add(sum,big_mul(K,H));
  big KK=big_divll(big_mul(K,big_addll(K,-1)),2,NULL);
  sum=big_add(sum,big_mulll(KK,DJ*J));
  sum=big_add(sum,big_add(hr,big_mulll(K,DJ*rem)));
  return sum;
}

// ---------------------------------------------------------------- formula steps
static big Ppos[MAXU]; static int eid[MAXU]; static Walk *wk[MAXU];
static void positions(void){ Ppos[0]=lo; for(int i=1;i<=m;i++) Ppos[i]=big_add(big_addll(Ppos[i-1],strlen(c[i-1])),big_mulll(g[i-1],10)); }
// arrivals of units 1..rho-1 for n sweeps
static int arrivals(big n,int rho,big*a){
  a[1]=n; for(int i=1;i<rho;i++){ At x=walk_at(wk[i],a[i]); a[i+1]=x.ps; } return 1; }
static int safe(big n,int rho){
  static big a[MAXU]; a[1]=n;
  for(int i=1;i<rho;i++){ if(wk[i]->lam==0 && big_cmpll(a[i],wk[i]->lim)>0) return 0; At x=walk_at(wk[i],a[i]); a[i+1]=x.ps; }
  if(rho<=m && rho>=1){ /* unit rho must get no arrival */ if(big_sgn(&a[rho])!=0) return 0; }
  // left end vs unit 1
  { big Pmin=big_addll(Ppos[1],-wk[1]->drop); big Emax=big_addll(lo,strlen(c[0]));
    if(big_cmpll(big_sub(Pmin,Emax),10*GT)<0) return 0; }
  for(int i=1;i<rho && i<m;i++){
    big Emax; if(big_sgn(&a[i])){ At x=walk_at(wk[i],a[i]); Emax=big_addll(big_add(Ppos[i],x.cs),x.ee+wk[i]->rise); } else Emax=big_addll(Ppos[i],strlen(c[i]));
    big Pmin; if(i+1<rho && big_sgn(&a[i+1])) Pmin=big_addll(Ppos[i+1],-wk[i+1]->drop); else Pmin=Ppos[i+1];
    if(big_cmpll(big_sub(Pmin,Emax),10*GT)<0) return 0;
  }
  return 1;
}
static void deliver(big n,int rho){
  static big a[MAXU]; a[1]=n;
  big cells=big_ll(0), cost=big_ll(0);
  // gap 0
  { big base=big_sub(Ppos[1],big_addll(lo,strlen(c[0]))); cells=big_add(cells,big_add(big_mul(n,base),gapsum_left(wk[1],n))); }
  for(int i=1;i<rho;i++){
    At x=walk_at(wk[i],a[i]); a[i+1]=x.ps; cost=big_add(cost,x.co);
    if(i+1<=m && big_sgn(&a[i+1])){ // gap i crossed a[i+1] times
      big base=big_sub(Ppos[i+1],Ppos[i]);
      cells=big_add(cells,big_add(big_mul(a[i+1],base),gapsum_pair(wk[i],wk[i+1],a[i+1]))); }
  }
  ll r10; big blocks=big_divll(cells,10,&r10); if(r10){fprintf(stderr,"gap sum not a multiple of 10\n");exit(8);}
  steps=big_add(steps,big_add(big_mulll(blocks,106),cost));
  // update units
  for(int i=1;i<rho;i++){ At x=walk_at(wk[i],a[i]); Ppos[i]=big_add(Ppos[i],x.cs); free(c[i]); c[i]=sdup(ent[x.st].c); }
  lo=big_addll(lo,0); lo=big_sub(lo,big_mulll(n,2)); Ppos[0]=lo;
  for(int i=0;i<m;i++){ big d=big_sub(Ppos[i+1],big_addll(Ppos[i],strlen(c[i]))); ll r; g[i]=big_divll(d,10,&r); if(r||big_sgn(&g[i])<0){fprintf(stderr,"bad gap after formula step\n");exit(8);} }
  sweeps_bell=big_add(sweeps_bell,n); nform++;
}
// try to advance by formulas; returns 0 if a window sweep is needed
static int formula_step(void){
  if(winonly) return 0;
  if(strcmp(c[0],C0canon)) return 0;
  positions();
  int rho=m+1;   // first unit that must not be reached
  for(int i=1;i<=m;i++){
    if(big_cmpll(g[i-1],GT)<0){ rho=i-1; break; }
    eid[i]=get_entry(c[i],i==m); wk[i]=get_walk(eid[i]);
    if(i<m && !wk[i]->closed){ rho=i; break; }
    if(i==m && wk[i]->bellAt<0){ rho=i; break; }
  }
  if(rho<=1) return 0;
  big nmax;
  if(rho==m+1){ // all fine: sweeps up to (excluding) the Bell sweep
    big p=big_ll(1); for(int i=m;i>=1;i--){ p=walk_rpass(wk[i],p); if(big_sgn(&p)<=0) return 0; }
    nmax=big_addll(p,-1); rho=m; // unit m (E) gets arrivals but never its Bell arrival
    // E receives arrivals: treat rho=m+1 for arrivals; handled below
    rho=m+1;
  } else {
    big p=big_ll(1); for(int i=rho-1;i>=1;i--){ p=walk_rpass(wk[i],p); if(big_sgn(&p)<=0) return 0; }
    nmax=big_addll(p,-1);
  }
  if(big_sgn(&nmax)<=0) return 0;
  int R=rho>m?m+1:rho;
  // binary search for the largest safe n
  big n=nmax;
  if(!safe(n,R)){
    big lo_=big_ll(0),hi_=nmax;  // safe(lo_) assumed (0), find max
    while(big_cmp(big_addll(lo_,1),hi_)<0){ big mid=big_divll(big_add(lo_,hi_),2,NULL); if(safe(mid,R)) lo_=mid; else hi_=mid; }
    n=lo_;
  }
  if(big_sgn(&n)<=0) return 0;
  deliver(n,R);
  return 1;
}

// ---- how close do 2, 3, 4 neighbouring defects (E not counted) come during a Bell interval
static big mn2,mn3,mn4; static int mnset=0;
static int cbell=0, epi=0; static int lastbell3=-1;
static void near_upd(void){
  { int hit=0; int big3=0; // real defects only: a pair "11 .. 1100" (gap 1) is one shifted block, counted as one defect
      static int st[MAXU],en[MAXU]; int n=0; for(int i=1;i<m;i++){ st[n]=i; if(i+1<m&&!strcmp(c[i],"11")&&!strcmp(c[i+1],"1100")) i++; en[n++]=i; }
      for(int q=0;q+2<n;q++){ big d1=g[en[q]],d2=g[en[q+1]]; if(big_cmpll(d1,40)<=0&&big_cmpll(d2,40)<=0){ hit=1; big3=q; } }
      if(hit&&!epi){ char z[900],y[900]; big rest=big_ll(0); for(int i=en[big3+2];i<m;i++) rest=big_add(rest,g[i]); printf("TRIPLE bell %d defect %d of %d gaps %lld %lld to the right end %s left %s words %s %s %s\n",cbell,big3+1,n,big_toll(g[en[big3]]),big_toll(g[en[big3+1]]),big_str(rest,z),big_str(g[st[big3]-1],y),c[st[big3]],c[st[big3+1]],c[st[big3+2]]); }
    epi=hit; }
  for(int i=1;i+1<m;i++){ if(mnset&&big_cmpll(g[i],0)<0) continue;
    if(!(mnset&1)||big_cmp(g[i],mn2)<0){mn2=g[i];mnset|=1;}
    if(i+2<m){ big a=big_add(g[i],g[i+1]); if(!(mnset&2)||big_cmp(a,mn3)<0){mn3=a;mnset|=2;}
      if(i+3<m){ a=big_add(a,g[i+2]); if(!(mnset&4)||big_cmp(a,mn4)<0){mn4=a;mnset|=4;} } } } }
// ---------------------------------------------------------------- output
static const char *uname(int i){ if(i==m && !strcmp(c[i],"1111001111")) return "E";
  if(!strcmp(c[i],"111100111100")) return "Y"; if(!strcmp(c[i],"11110011001100")) return "X"; return NULL; }
// HALT indicator (see closure116.md): a "quick Bell" is a Bell start whose leftmost defect is closer than
// GT blocks to the left end. Halting derivations in the closure analysis need >= 4 quick Bells in a row.
static int qrun=0,qmax=0,qcount=0,qmaxbell=0;
static void print_bell(int n,big bs){
  char b1[800],b2[800],b3[800];
  int quick = m>=1 && big_cmpll(g[0],GT)<0 && strcmp(c[1],"1111001111");
  if(quick){ qrun++; qcount++; if(qrun>qmax){ qmax=qrun; qmaxbell=n; } } else qrun=0;
  big width=big_ll(0); for(int i=0;i<=m;i++){ width=big_addll(width,strlen(c[i])); if(i<m) width=big_add(width,big_mulll(g[i],10)); }
  printf("BELL %d steps=%s sweeps=%s width=%s quick=%d run=%d maxrun=%d",n,big_str(bs,b1),big_str(sweeps_bell,b2),big_str(width,b3),quick,qrun,qmax);
  if(qrun>=3) fprintf(stderr,"*** HALT indicator: %d quick Bells in a row at Bell %d ***\n",qrun,n);
  { char z[800]; printf(" near2=%s",mnset&1?big_str(mn2,z):"-"); printf(" near3=%s",mnset&2?big_str(mn3,z):"-"); printf(" near4=%s",mnset&4?big_str(mn4,z):"-"); mnset=0; }
  if(!quiet){ printf(" :"); for(int i=1;i<=m;i++){ const char*nm=uname(i); printf(" B^%s %s",big_str(g[i-1],b1),nm?nm:"[raw]"); if(!nm) printf("=%s",c[i]); } }
  printf("\n"); fflush(stdout);
}

int main(int argc,char**argv){
  int target=200;
  for(int i=1;i<argc;i++){ if(!strcmp(argv[i],"-n")&&i+1<argc) target=atoi(argv[++i]); else if(!strcmp(argv[i],"-w")) winonly=1; else if(!strcmp(argv[i],"-q")) quiet=1;
    else { fprintf(stderr,"usage: %s [-n BELLS] [-w] [-q]\n",argv[0]); return 1; } }
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TMs+s*7+b*3; if(p[0]=='-'){TN[s][b]=-1;continue;}
    TW[s][b]=p[0]-'0';TMv[s][b]=p[1]=='R'?1:-1;TN[s][b]=p[2]-'A';}
  ht=calloc(HB,sizeof(ME*));
  verify_rules();
  // canonical left end: fixed point of a normal sweep
  { char *c0=sdup("01111100");
    for(int it=0;it<10;it++){ int L0=strlen(c0); char w[4000]; int n=0; memcpy(w,c0,L0); n=L0; Gap gp[1]={{n,GT}};
      for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;} memcpy(w+n,S3c,14); n+=14; w[n]=0;
      char*out; int start,reach,cr[1],bk[1]; ll st,bst; runwin(w,n,-1,gp,1,&out,&start,&st,&bst,&reach,cr,bk);
      Seg cs[8],gs[8]; parse(out,strlen(out),cs,gs); char*n0=sndup(out,cs[0].len); free(out);
      if(!strcmp(n0,c0) && start==-2){ free(n0); break; } free(c0); c0=n0; }
    C0canon=c0; }
  { int s3=get_entry(S3c,0); if(!ent[s3].ok||ent[s3].pass){fprintf(stderr,"S3 reference failed\n");return 1;} tauS3=ent[s3].cost; haveS3=1;
    // recompute nothing: S3 entry cost is tau' by definition
  }
  // direct simulation from the blank tape up to Bell 22 and the next sweep start
  int NT=1<<16; unsigned char*t=calloc(NT,1); int h=NT/2, s=START, mn=h, nb=0; ll k=0; int startbell=22;
  while(1){ int b=t[h],ns=TN[s][b]; if(ns<0){printf("HALT at step %lld\n",k+1);return 0;} t[h]=TW[s][b]; h+=TMv[s][b]; s=ns; k++;
    if(h<mn){ mn=h; if(s==1){ nb++; printf("BELL %d steps=%lld (direct simulation)\n",nb,k); }
      if(s==3 && nb>=startbell) break; } }
  { int hi=NT-1; while(t[hi]==0) hi--; int L=hi-h+1; char*str=malloc(L+1); for(int i=0;i<L;i++) str[i]='0'+t[h+i]; str[L]=0;
    Seg cs[MAXU],gs[MAXU]; int kk=parse(str,L,cs,gs); m=kk-1;
    for(int i=0;i<kk;i++){ c[i]=sndup(str+cs[i].pos,cs[i].len); if(i<kk-1) g[i]=big_ll(gs[i].len); }
    lo=big_ll(h-NT/2); steps=big_ll(k); free(str); free(t); }
  sweeps_bell=big_ll(0);
  int bell=startbell;
  while(bell<target){
    if(formula_step()){ near_upd(); continue; }
    big bs; int r=window_sweep(&bs); sweeps_bell=big_addll(sweeps_bell,1); near_upd();
    if(r==1){ bell++; cbell=bell; print_bell(bell,bs); sweeps_bell=big_ll(0); }
  }
  fprintf(stderr,"HALT indicator: %d quick Bells, longest run %d (at Bell %d); halting derivations need >= 4\n",qcount,qmax,qmaxbell);
  fprintf(stderr,"window sweeps %lld, formula steps %lld, memo windows %lld, automaton states %d\n",nwin,nform,nmemo,nent);
  return 0;
}
