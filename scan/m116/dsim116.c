// dsim2.c - fast exact sweep simulator for BB(6) candidate no. 116
//   1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB
//
// Tape model (at the start of every sweep, head at the new leftmost cell in state D):
//   c[0] B^g[0] c[1] B^g[1] ... c[m-1] B^g[m-1] c[m]      (B = 1111111100, c[m] = right end)
// c[i] are short exact cell strings ("units": the digits and the end word), g[i] block counts.
// One sweep is computed by running the real TM on a window that contains c[0], the units the
// head will reach, one guard unit, and every gap shortened to T(g) = g if g < GT, otherwise
// GT + (g-GT) mod 3 blocks.  The result is mapped back, long gaps get their surplus blocks back,
// and the step count gets (g-T(g))*CB extra steps for every shortened gap the head crossed.
// Windows are memoised.  The only modelling assumption is that a long block run behaves the
// same as a run of GT..GT+2 blocks with the same length mod 3; this is checked against the
// exact backsymbol simulator (bs2) Bell by Bell.
//
// usage: dsim2 init.txt nbells        init.txt: "n lo m" / c0 / then m lines "g c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef long long ll;
#define GT 12
#define MAXU 512
static const char *TMs="1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB";
static int TW[6][2],TMv[6][2],TN[6][2];
static const char *BB="1111111100";
static char *c[MAXU]; static ll g[MAXU]; static int m;   // units c[0..m], gaps g[0..m-1]
static ll lo;                 // absolute position of the head (leftmost cell) at sweep start
static long double steps_total;
static ll CB=0;               // extra steps per removed block (calibrated)
static char *sdup(const char*s){size_t n=strlen(s);char*r=malloc(n+1);memcpy(r,s,n+1);return r;}
static char *sndup(const char*s,size_t n){char*r=malloc(n+1);memcpy(r,s,n);r[n]=0;return r;}
static int T(ll gg){ return gg<GT? (int)gg : GT+(int)((gg-GT)%3); }
// ---------------- memo ----------------
typedef struct E { char *key; char *out; int start; ll steps; int res; int reach; int ng; int *gi; ll *dl; struct E*next; } E;
#define HB (1<<20)
static E *ht[HB]; static ll nmemo=0,hits=0,miss=0;
static uint64_t hsh(const char*s){uint64_t h=1469598103934665603ULL; while(*s){h^=(unsigned char)*s++; h*=1099511628211ULL;} return h;}
// ---------------- TM on window ----------------
static unsigned char *cell; static int cellcap=0;
// run sweep on window w (length n), head at 0 in state D.
// res: 0 = normal end (D at new min, after A), 1 = bell end (passed through state B at a new min),
//      2 = head reached index 'guard' (abort)
// out: tape from new min to the end of the visited/used area
static int runwin(const char*w,int n,int guard,char**out,int*start,ll*st,int*reach){
  int pad=64, cap=n+2*pad+4096;
  if(cap>cellcap){ free(cell); cell=malloc(cap); cellcap=cap; }
  memset(cell,0,cap);
  for(int i=0;i<n;i++) cell[pad+i]=w[i]-'0';
  int h=pad, s=3, mn=pad, mx=pad, bell=0; ll k=0;
  while(1){
    int b=cell[h], ns=TN[s][b]; if(ns<0){fprintf(stderr,"HALT in window\n");exit(2);}
    cell[h]=TW[s][b]; h+=TMv[s][b]; s=ns; k++;
    if(h>mx) mx=h;
    if(guard>=0 && h>=pad+guard){ *reach=h-pad; return 2; }
    if(h<mn){ mn=h; if(s==1) bell=1; if(s==3) break; }
    if(h<2||h>=cap-2){fprintf(stderr,"window overflow\n");exit(2);}
    if(k>4000000000LL){fprintf(stderr,"window too long\n");exit(2);}
  }
  int hiend = mx>pad+n-1? mx : pad+n-1; int L=hiend-mn+1; char*o=malloc(L+1); for(int i=0;i<L;i++) o[i]='0'+cell[mn+i]; o[L]=0;
  *out=o; *start=mn-pad; *st=k; *reach=mx-pad; return bell;
}
// ---------------- tape parsing ----------------
// split s into c0, (t, c)*; returns count of units (>=1). Greedy: a block = "1111111100".
typedef struct { int pos,len; } Seg;
static int isblk(const char*s,int n,int p){ return p+10<=n && !memcmp(s+p,BB,10); }
static int parse(const char*s,int n,Seg*cs,Seg*gs){
  int k=0,p=0;
  cs[0].pos=0;
  while(1){
    int q=p; while(q<n && !isblk(s,n,q)) q++;
    cs[k].pos=p; cs[k].len=q-p;
    if(q>=n){ return k+1; }
    int r=q; while(isblk(s,n,r)) r+=10;
    gs[k].pos=q; gs[k].len=(r-q)/10; k++; p=r;
    if(p>=n){ cs[k].pos=p; cs[k].len=0; return k+1; }
  }
}
// ---------------- one sweep ----------------
static int predict_pass(const char*u); static void learn_pass(const char*u,int p);
static int sweep(int *isbell){
  int j=1; // index of the last unit included as "reached" candidate
  while(j<m && predict_pass(c[j])==1) j++;
  for(;;){
    int guard = (j<m)? j+1 : -1;
    // build window
    size_t cap=64; for(int i=0;i<=m;i++) cap+=strlen(c[i])+10*(GT+3);
    char*w=malloc(cap); int n=0; int gstart=-1;
    int tpos[MAXU],tlen[MAXU];
    int last=(guard>=0)?guard:m;
    for(int i=0;i<=last;i++){
      if(i==guard) gstart=n;
      int L=strlen(c[i]); memcpy(w+n,c[i],L); n+=L;
      if(i<last){ int t=T(g[i]); tpos[i]=n; tlen[i]=t; for(int q=0;q<t;q++){memcpy(w+n,BB,10);n+=10;} }
    }
    w[n]=0;
    // memo lookup
    uint64_t h=hsh(w); E*e=ht[h&(HB-1)]; while(e&&strcmp(e->key,w)) e=e->next;
    char*out; int start,res,reach; ll st;
    if(e){ hits++; out=e->out; start=e->start; st=e->steps; res=e->res; reach=e->reach; }
    else {
      miss++;
      res=runwin(w,n,gstart,&out,&start,&st,&reach);
      if(res!=2){ e=malloc(sizeof(E)); e->key=sdup(w); e->out=out; e->start=start; e->steps=st; e->res=res; e->reach=reach;
        // per-gap step cost: rerun with 3 extra blocks in each shortened gap that was crossed
        e->ng=0; e->gi=malloc(sizeof(int)*(last+1)); e->dl=malloc(sizeof(ll)*(last+1));
        for(int i=0;i<last;i++) if(tlen[i]>=GT && tpos[i]+10*tlen[i]<=reach){
          char*w2=malloc(n+31); memcpy(w2,w,tpos[i]); memcpy(w2+tpos[i],"111111110011111111001111111100",30); memcpy(w2+tpos[i]+30,w+tpos[i],n-tpos[i]); w2[n+30]=0;
          char*o2; int s2,r2,rc2; ll st2; rc2=runwin(w2,n+30,gstart>=0?gstart+30:-1,&o2,&s2,&st2,&r2);
          if(rc2!=res){fprintf(stderr,"delta run differs\n");exit(7);} free(o2); free(w2);
          if((st2-st)%3){fprintf(stderr,"delta not multiple of 3\n");}
          e->gi[e->ng]=i; e->dl[e->ng]=(st2-st)/3; e->ng++; }
        e->next=ht[h&(HB-1)]; ht[h&(HB-1)]=e; nmemo++; }
    }
    if(res==2){ free(w); j++; if(j>m) {fprintf(stderr,"guard logic\n");exit(3);} continue; }
    // which units were reached: those whose window start <= reach
    // learn pass flags: units 1..(last reached-1) passed, last reached turned (unless bell)
    { int lr=0; int pos=0; for(int i=0;i<=last;i++){ int L=strlen(c[i]); if(pos<=reach) lr=i; pos+=L; if(i<last) pos+=10*tlen[i]; }
      for(int i=1;i<lr;i++) learn_pass(c[i],1); if(lr>=1 && !res) learn_pass(c[lr],0); if(res) for(int i=1;i<=m;i++) learn_pass(c[i],1); }
    // steps: add surplus for crossed shortened gaps
    long double add=0; for(int q=0;q<e->ng;q++){ int i=e->gi[q]; add+=(long double)(g[i]-tlen[i])*e->dl[q]; }
    steps_total+= (long double)st+add; if(getenv("DBG")) fprintf(stderr,"sweep st=%lld add=%.0Lf reach=%d lo=%lld total=%.0Lf\n",st,add,reach,lo+start,steps_total);
    // parse output (out is in window coordinates starting at 'start')
    int L=strlen(out);
    Seg cs[MAXU*2],gs[MAXU*2]; int k=parse(out,L,cs,gs);
    // map long gaps: original long gaps i (g[i]>=GT) at window [tpos,tpos+10*tlen); find output gap covering middle
    ll ng[MAXU*2]; for(int q=0;q<k-1;q++) ng[q]=gs[q].len;
    for(int i=0;i<last;i++) if(g[i]>=GT){
      int mid=tpos[i]+5*tlen[i]-start; int f=-1;
      for(int q=0;q<k-1;q++) if(gs[q].pos<=mid && mid<gs[q].pos+10*gs[q].len){f=q;break;}
      if(f<0){fprintf(stderr,"long gap lost\n");exit(4);}
      ng[f]+=g[i]-tlen[i];
    }
    // rebuild: replace units 0..last and gaps 0..last-1 by output
    int tail=m-last; // units after 'last'
    char *nc[MAXU*2]; ll ngg[MAXU*2]; int nm=0;
    for(int q=0;q<k;q++){ nc[nm]=sndup(out+cs[q].pos,cs[q].len); if(q<k-1) ngg[nm]=ng[q]; nm++; }
    // drop an empty final unit created when the window ended in a block run (cannot happen: window ends with a unit)
    int emptytail=0;
    if(cs[k-1].len==0){ if(tail==0){fprintf(stderr,"empty tail at end\n");exit(5);} emptytail=1; }
    nm--; // nm = index of last new unit
    // append the gap after 'last' and the remaining units
    for(int i=0;i<=m;i++) if(i<=last) free(c[i]);
    char *rc[MAXU*2]; ll rg[MAXU*2]; int rm=0;
    for(int q=0;q<=nm;q++){ rc[rm]=nc[q]; if(q<nm) rg[rm]=ngg[q]; rm++; }
    rm--; // index of last
    if(emptytail){ ll extra=ngg[nm-1]; free(rc[rm]); rm--; g[last]+=extra; }
    if(tail>0){ rg[rm]=g[last]; for(int i=last+1;i<=m;i++){ rm++; rc[rm]=c[i]; if(i<m) rg[rm]=g[i]; } }
    if(rm>=MAXU){fprintf(stderr,"too many units\n");exit(6);}
    for(int i=0;i<=rm;i++){ c[i]=rc[i]; if(i<rm) g[i]=rg[i]; }
    m=rm;
    lo+=start;
    *isbell=res;
    if(!e) {} // out owned by memo when stored
    free(w);
    return 0;
  }
}
// pass prediction memo (by unit string)
typedef struct P { char*k; int v; struct P*next; } P;
static P *pt[1<<16];
static int predict_pass(const char*u){ uint64_t h=hsh(u)&((1<<16)-1); for(P*p=pt[h];p;p=p->next) if(!strcmp(p->k,u)) return p->v; return 1; }
static void learn_pass(const char*u,int v){ uint64_t h=hsh(u)&((1<<16)-1); for(P*p=pt[h];p;p=p->next) if(!strcmp(p->k,u)){p->v=v;return;} P*p=malloc(sizeof(P)); p->k=sdup(u); p->v=v; p->next=pt[h]; pt[h]=p; }
// ---------------- output ----------------
static void dump(int n,ll sw){
  ll hi=lo; for(int i=0;i<=m;i++){ hi+=strlen(c[i]); if(i<m) hi+=10*g[i]; }
  printf("BELL %d steps=%.0Lf lo=%lld width=%lld sweeps=%lld memo=%lld :",n,steps_total,lo,hi-lo,sw,nmemo);
  printf(" [%s]",c[0]); for(int i=1;i<=m;i++) printf(" %lld [%s]",g[i-1],c[i]); printf("\n"); fflush(stdout);
}
int main(int argc,char**argv){
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TMs+s*7+b*3; if(p[0]=='-'){TN[s][b]=-1;continue;}
    TW[s][b]=p[0]-'0';TMv[s][b]=p[1]=='R'?1:-1;TN[s][b]=p[2]-'A';}
  FILE*f=fopen(argv[1],"r"); int nb=atoi(argv[2]); CB=argc>3?atoll(argv[3]):0;
  int n0; char buf[100000];
  if(fscanf(f,"%d %lld %Lf %d",&n0,&lo,&steps_total,&m)!=4) return 1;
  fscanf(f,"%s",buf); c[0]=sdup(buf);
  for(int i=1;i<=m;i++){ fscanf(f,"%lld %s",&g[i-1],buf); c[i]=sdup(buf); }
  int n=n0; ll sw=0;
  while(n<n0+nb){
    int bell; sweep(&bell); sw++;
    if(bell){ n++; dump(n,sw); sw=0; }
  }
  fprintf(stderr,"memo %lld hits %lld miss %lld\n",nmemo,hits,miss);
}
