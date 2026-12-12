/* rg177.c -- fast simulator for no. 177 = 1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC (bbchallenge 154944)
   that lists the moments where the tape grows on the right (the head enters a new cell right of all
   cells visited before).

   Method (the rules are those of fractal-geometry-explorer/busy-beaver-explorer, holdouts/1RB0RA_..., whose
   c/macro.c does the same kind of run; this file is written independently for our listing):
   - the tape is two stacks of runs Z n = 0^n, O n = 1^n, T n = (10)^n, the head between them, facing the
     stack it reads next;
   - six shift rules of the machine cross a whole run in one move:
       A> 1^n -> 0^n A>      A> 0 (10)^n -> 1^2n A> 0      B> (10)^n -> 1^2n B>
       1^2n <C -> <C (01)^n  (10)^n <C -> <C 0^2n          1^2n <D -> <D (10)^n
   - phase jumps (Lean phase_gap / phase_ones in the explorer's lean/Levels.lean):
       0^6k A>0 (10)^x 00 (10)^y 110 0 1^w 0 -> A>0 (10)^(x+3k) 00 (10)^(y-k) 110 0 1^(w+2k) 0
           in k(8x+4y+26) + 10k(k-1) steps, head 6k cells further left
       1^2k <A (10)^x 00 (10)^y 110 0 1^w 0  -> <A (10)^(x+k) 00 (10)^(y-k) 110 0 1^(w+2k) 0   (x >= 1)
           in k(8x+4y+18) + 2k(k-1) steps, head 2k cells further left
     The right end of the tape is never touched by a shift rule or a jump, so every growth on the right
     is a single machine step and is seen exactly.
   - steps are counted exactly in 256 bits, run lengths and positions in 128 bits (checked below 1e37).

   usage: rg177 MAXEVENTS SECONDS [FULLTAPES]
     prints one line per growth on the right: number, step, new right end (cells right of the start cell),
     state, number of runs, and for the first FULLTAPES events (default 40) the whole tape in run form;
     stops after MAXEVENTS events or SECONDS seconds of run time.
   Test: rg177 --check N compares the first N events with a plain simulation (step, position, tape). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef __int128 i128; typedef unsigned __int128 u128; typedef unsigned long long u64;

/* ---------- 256-bit unsigned step counter ---------- */
typedef struct { u64 w[4]; } U256;
static void add256(U256*a, const U256*b){ u128 c=0; for(int i=0;i<4;i++){ c+=(u128)a->w[i]+b->w[i]; a->w[i]=(u64)c; c>>=64; } }
static void addu(U256*a, u128 v){ U256 b={{(u64)v,(u64)(v>>64),0,0}}; add256(a,&b); }
static void addmul(U256*a, u128 x, u128 y){ /* a += x*y */
  u64 xs[2]={(u64)x,(u64)(x>>64)}, ys[2]={(u64)y,(u64)(y>>64)}; U256 p={{0,0,0,0}};
  for(int i=0;i<2;i++){ u128 c=0; for(int j=0;j<2;j++){ c+=(u128)xs[i]*ys[j]+p.w[i+j]; p.w[i+j]=(u64)c; c>>=64; } p.w[i+2]+=(u64)c; }
  add256(a,&p); }
static char* dec256(U256 a){ static char buf[8][100]; static int r=0; char*b=buf[r=(r+1)%8]; int i=99; b[i]=0;
  int zero=1; for(int k=0;k<4;k++) if(a.w[k]) zero=0; if(zero){ b[--i]='0'; return b+i; }
  for(;;){ int nz=0; u128 rem=0; for(int k=3;k>=0;k--){ u128 cur=(rem<<64)|a.w[k]; a.w[k]=(u64)(cur/10); rem=cur%10; if(a.w[k]) nz=1; }
    b[--i]='0'+(int)rem; if(!nz) break; }
  return b+i; }
static char* dec128(i128 s){ static char buf[8][60]; static int r=0; char*b=buf[r=(r+1)%8]; int i=59, neg=s<0; b[i]=0;
  if(neg) s=-s; if(s==0) b[--i]='0'; while(s>0){ b[--i]='0'+(int)(s%10); s/=10; } if(neg) b[--i]='-'; return b+i; }

/* ---------- tape ---------- */
typedef struct __attribute__((packed)) { char t; i128 n; } Run;   /* 17 bytes */
#define LCAP (1L<<22)
#define RCAP (300000000L)
static Run *Ls, *Rs;   /* allocated in main (untouched pages cost nothing) */ static long ln=0, rn=0;
static U256 steps; static i128 pos=0, maxpos=0; static int st=0, face=1; static long long jumps=0, msteps=0;
static const i128 LIMIT=(i128)1000000000000000000LL*(i128)10000000000000000000ULL; /* 1e37 */
static void die(const char*s);
static void push(Run*S,long*n,char t,i128 c){ if(c<=0) return; if(c>LIMIT) die("count above 1e37");
  if(*n==0 && t=='Z') return;                      /* blank beyond the end */
  if(*n>0 && S[*n-1].t==t){ S[*n-1].n+=c; return; }
  if(*n >= (S==Ls?LCAP:RCAP)-8) die("stack full"); S[*n].t=t; S[*n].n=c; (*n)++; }
/* right stack: T reads 1,0 outwards from the head; left stack: T reads 0,1 outwards (tape ...10 left of head) */
static int popbit(Run*S,long*n,int right){ if(*n==0) return 0; Run*r=&S[*n-1]; char t=r->t;
  if(--r->n==0) (*n)--;
  if(t=='Z') return 0; if(t=='O') return 1;
  if(right){ push(S,n,'Z',1); return 1; } else { push(S,n,'O',1); return 0; } }
static void pushbit(Run*S,long*n,int right,int b){
  /* pushing b next to the head; a 1 in front of a Z (right) or a 0 in front of an O (left) makes a pair */
  if(right){ if(b==0){ push(S,n,'Z',1); return; }
    if(*n>0 && S[*n-1].t=='Z'){ if(--S[*n-1].n==0) (*n)--; push(S,n,'T',1); return; } push(S,n,'O',1); }
  else { if(b==1){ push(S,n,'O',1); return; }
    if(*n>0 && S[*n-1].t=='O'){ if(--S[*n-1].n==0) (*n)--; push(S,n,'T',1); return; } push(S,n,'Z',1); } }

/* machine: A0 1RB A1 0RA B0 1LC B1 1RA C0 0LD C1 1LD D0 0LE D1 0LC E0 1LA E1 0LF F0 --- F1 1LC */
static const int TW[6][2]={{1,0},{1,1},{0,1},{0,0},{1,0},{-1,1}}, TD[6][2]={{1,1},{-1,1},{-1,-1},{-1,-1},{-1,-1},{0,-1}},
  TS[6][2]={{1,0},{2,0},{3,3},{4,2},{0,5},{-1,2}};
static int halted=0;
static void die(const char*s){ fprintf(stderr,"%s at step %s, runs L %ld R %ld, state %c face %d\n",s,dec256(steps),ln,rn,"ABCDEF"[st],face);
  for(long i=(rn>12?rn-12:0);i<rn;i++) fprintf(stderr," R[%ld]=%c%s",i,Rs[i].t,dec128(Rs[i].n)); fprintf(stderr,"\n");
  for(long i=(ln>12?ln-12:0);i<ln;i++) fprintf(stderr," L[%ld]=%c%s",i,Ls[i].t,dec128(Ls[i].n)); fprintf(stderr,"\n"); exit(2); }

/* ---------- cursor over the right stack (for matching the unit pattern) ---------- */
typedef struct { long i; i128 off; } Cur;   /* run index from the top (rn-1 down), cell offset in it */
static int cbit(Cur c){ if(c.i<0) return 0; Run r=Rs[c.i]; if(r.t=='Z') return 0; if(r.t=='O') return 1; return (c.off%2)==0; }
static void cadv(Cur*c,i128 k){ while(k>0 && c->i>=0){ Run r=Rs[c->i]; i128 len = r.t=='T'?2*r.n:r.n; i128 left=len-c->off;
    if(k<left){ c->off+=k; return; } k-=left; c->i--; c->off=0; } if(c->i<0) c->off+=k; }
static i128 cpairs(Cur*c){ i128 p=0; for(;;){ if(c->i>=0 && c->off==0 && Rs[c->i].t=='T'){ p+=Rs[c->i].n; c->i--; continue; }
    Cur d=*c; if(cbit(d)!=1) return p; cadv(&d,1); if(cbit(d)!=0) return p; cadv(&d,1); *c=d; p++; } }
static i128 cones(Cur*c){ i128 p=0; for(;;){ if(c->i<0) return p; if(c->off==0 && Rs[c->i].t=='O'){ p+=Rs[c->i].n; c->i--; continue; }
    if(cbit(*c)!=1) return p; cadv(c,1); p++; } }

static int tryjump(void){ /* state A, facing left: head cell = top of left stack */
  i128 g; int wall=0;
  if(ln==0) g=-1; else if(Ls[ln-1].t=='Z') g=(Ls[ln-1].n-1)/6; else if(Ls[ln-1].t=='O'){ g=Ls[ln-1].n/2; wall=1; } else return 0;
  if(g==0 || rn==0) return 0;
  Cur c={rn-1,0}; i128 x=cpairs(&c); if(x<1 && wall) return 0; if(x<1) return 0;
  if(cbit(c)!=0) return 0; cadv(&c,1); if(cbit(c)!=0) return 0; cadv(&c,1);
  i128 y=cpairs(&c); if(y<1) return 0;
  int need[4]={1,1,0,0}; for(int q=0;q<4;q++){ if(cbit(c)!=need[q]) return 0; cadv(&c,1); }
  i128 w=cones(&c); if(cbit(c)!=0) return 0; cadv(&c,1);
  i128 k = (g<0 || g>y) ? y : g;
  /* steps */
  if(wall){ addmul(&steps,(u128)k,(u128)(8*x+4*y+18)); addmul(&steps,(u128)(2*k),(u128)(k-1)); }
  else    { addmul(&steps,(u128)k,(u128)(8*x+4*y+26)); addmul(&steps,(u128)(10*k),(u128)(k-1)); }
  i128 nx = wall? x+k : x+3*k, ny=y-k, nw=w+2*k;
  /* rebuild the right stack: remove everything up to the cursor, put back the rest of the cursor's run */
  Run rest; int hasrest=0; char restz=0;
  if(c.i>=0){ Run r=Rs[c.i]; i128 len = r.t=='T'?2*r.n:r.n; i128 left=len-c.off; rn=c.i;
    if(r.t=='T'){ if(c.off%2==0){ rest.t='T'; rest.n=left/2; hasrest=1; } else { rest.t='T'; rest.n=(left-1)/2; hasrest=1; restz=1; } }
    else { rest.t=r.t; rest.n=left; hasrest=1; } }
  else rn=0;
  if(hasrest){ push(Rs,&rn,rest.t,rest.n); if(restz) push(Rs,&rn,'Z',1); }
  push(Rs,&rn,'Z',1); push(Rs,&rn,'O',nw); push(Rs,&rn,'Z',2); push(Rs,&rn,'O',2);
  push(Rs,&rn,'T',ny); push(Rs,&rn,'Z',2); push(Rs,&rn,'T',nx);
  if(rn==0) die("empty");
  if(g>=0){ i128 used = wall? 2*k : 6*k; Ls[ln-1].n-=used; if(Ls[ln-1].n==0) ln--; pos-=used; }
  else pos-=6*k;
  jumps++; return 1; }

static void step(void){ msteps++;
  if(face==1){
    if(st==0 && rn>0 && Rs[rn-1].t=='O'){ i128 n=Rs[rn-1].n; rn--; push(Ls,&ln,'Z',n); addu(&steps,n); pos+=n; return; }
    if(st==0 && rn>1 && Rs[rn-1].t=='Z' && Rs[rn-1].n==1 && Rs[rn-2].t=='T'){ i128 n=Rs[rn-2].n; Rs[rn-2]=Rs[rn-1]; rn--; push(Ls,&ln,'O',2*n); addu(&steps,2*n); pos+=2*n; return; }
    if(st==1 && rn>0 && Rs[rn-1].t=='T'){ i128 n=Rs[rn-1].n; rn--; push(Ls,&ln,'O',2*n); addu(&steps,2*n); pos+=2*n; return; }
  } else {
    if(st==0 && (ln==0 || Ls[ln-1].t!='T') && tryjump()) return;
    if(st==2 && ln>0 && Ls[ln-1].t=='O' && Ls[ln-1].n>=2){ i128 n=Ls[ln-1].n/2; Ls[ln-1].n-=2*n; if(Ls[ln-1].n==0) ln--;
      pushbit(Rs,&rn,1,1); push(Rs,&rn,'T',n-1); pushbit(Rs,&rn,1,0); addu(&steps,2*n); pos-=2*n; return; }
    if(st==2 && ln>0 && Ls[ln-1].t=='T'){ i128 n=Ls[ln-1].n; ln--; push(Rs,&rn,'Z',2*n); addu(&steps,2*n); pos-=2*n; return; }
    if(st==3 && ln>0 && Ls[ln-1].t=='O' && Ls[ln-1].n>=2){ i128 n=Ls[ln-1].n/2; Ls[ln-1].n-=2*n; if(Ls[ln-1].n==0) ln--;
      push(Rs,&rn,'T',n); addu(&steps,2*n); pos-=2*n; return; }
  }
  int b = face==1 ? popbit(Rs,&rn,1) : popbit(Ls,&ln,0);
  if(TS[st][b]<0){ halted=1; return; }
  int w=TW[st][b], d=TD[st][b]; st=TS[st][b]; addu(&steps,1);
  if(d==1){ pushbit(Ls,&ln,0,w); face=1; pos++; } else { pushbit(Rs,&rn,1,w); face=-1; pos--; } }

/* tape in run form, left to right; the head as "X>" before the cell it reads (facing right) or "<X" after it.
   Big tapes: the 8 leftmost runs, "...", and the 40 runs nearest the head on each side. */
static void prun(FILE*f,char t,i128 n){ if(t=='T') fprintf(f,"(10)^%s ",dec128(n)); else if(n<=2){ for(int j=0;j<(int)n;j++) fputc(t=='Z'?'0':'1',f); fputc(' ',f);} else fprintf(f,"%c^%s ",t=='Z'?'0':'1',dec128(n)); }
static void printtape(FILE*f){
  long K=40;
  if(ln>K+8){ for(long i=0;i<8;i++) prun(f,Ls[i].t,Ls[i].n); fprintf(f,"... [%ld runs] ... ",ln-K-8); for(long i=ln-K;i<ln;i++) prun(f,Ls[i].t,Ls[i].n); }
  else for(long i=0;i<ln;i++) prun(f,Ls[i].t,Ls[i].n);
  fprintf(f, face==1? "%c> " : "<%c ", "ABCDEF"[st]);
  for(long i=rn-1;i>=0 && i>=rn-K;i--) prun(f,Rs[i].t,Rs[i].n);
  if(rn>K) fprintf(f,"... [%ld runs]",rn-K);
  fputc('\n',f); }

/* plain simulator for --check */
static void plaincheck(int nev){
  static unsigned char t[1<<22]; long p=1<<21, mx=p, start=p; int s=0, k=0; long long i=0;
  /* run both, compare at each event */
  while(k<nev){
    /* advance fast sim to next event */
    i128 oldmax=maxpos; while(maxpos==oldmax && !halted){ step(); if(pos>maxpos) maxpos=pos; }
    /* advance plain sim to its next event */
    for(;;){ int r=t[p]; t[p]=TW[s][r]; p+=TD[s][r]; s=TS[s][r]; i++; if(p>mx){ mx=p; break; } }
    k++;
    char a[64]; snprintf(a,sizeof a,"%lld",i);
    int ok = !strcmp(a,dec256(steps)) && (i128)(p-start)==pos && s==st;
    printf("event %d: plain step %lld pos %ld state %c | fast step %s pos %s state %c  %s\n",k,i,p-start,'A'+s,dec256(steps),dec128(pos),'A'+st, ok?"ok":"DIFFERENT");
    if(!ok) exit(1);
  }
}


/* --lockstep N: after every macro move compare the whole tape, head and state with a plain simulation */
static void lockstep(long long maxs){
  static unsigned char t[1<<20], u[1<<20]; long p=1<<19, start=p; int s=0; long long i=0;
  while(i<maxs && !halted){
    step(); if(pos>maxpos) maxpos=pos;
    long long target=(long long)steps.w[0];
    while(i<target){ int r=t[p]; t[p]=TW[s][r]; p+=TD[s][r]; s=TS[s][r]; i++; }
    /* build fast tape: cell at head position = pos; left stack occupies cells < pos (facing right) ... */
    memset(u,0,sizeof u);
    long hp = start + (long)pos;   /* pos = head position */
    /* facing right: head reads top of right stack at hp; left stack cells hp-1, hp-2, ...
       facing left: head reads top of left stack at hp; right stack cells hp+1, ... */
    long q = face==1 ? hp-1 : hp;
    for(long a=ln-1;a>=0;a--){ Run r=Ls[a]; for(i128 j=0;j<r.n;j++){ if(r.t=='Z'){u[q--]=0;} else if(r.t=='O'){u[q--]=1;} else {u[q--]=0; u[q--]=1;} } }
    q = face==1 ? hp : hp+1;
    for(long a=rn-1;a>=0;a--){ Run r=Rs[a]; for(i128 j=0;j<r.n;j++){ if(r.t=='Z'){u[q++]=0;} else if(r.t=='O'){u[q++]=1;} else {u[q++]=1; u[q++]=0;} } }
    int same = memcmp(t,u,sizeof t)==0 && s==st;
    long phead = p; long fhead = hp;  /* plain: head reads t[p]; fast: reads cell hp */
    if(!same || phead!=fhead){ printf("MISMATCH after step %lld (macro %lld): plain head %ld state %c, fast head %ld state %c face %d\n",i,msteps,phead-start,'A'+s,fhead-start,'A'+st,face);
      long lo=start-40, hi=start+40; for(long z=lo;z<hi;z++) putchar('0'+t[z]); putchar('\n'); for(long z=lo;z<hi;z++) putchar('0'+u[z]); putchar('\n'); exit(1); }
  }
  printf("lockstep ok to %lld steps\n",i); }

/* --reach SECONDS: at every main-phase start (head at the left end, state A, tape 0 10 00 (10)^y ...) print y,
   the left end and the largest head position reached since the previous main-phase start */
static i128 lastmain=-1, reachmax=-((i128)1<<100), leftmost=0;
static void reach_check(void){
  if(!(st==0 && face==-1 && ln==0 && rn>0)) return;
  Cur c={rn-1,0}; int pat[4]={1,0,0,0}; for(int q=0;q<4;q++){ if(cbit(c)!=pat[q]) return; cadv(&c,1); }
  i128 y=cpairs(&c); if(y<1 || y==lastmain) return; lastmain=y;
  static int nm=0; nm++;
  printf("main phase %d | step %s | y %s | head %s | max head position since previous main phase %s\n", nm, dec256(steps), dec128(y), dec128(pos), dec128(reachmax));
  fflush(stdout); reachmax=pos; }
static void reach(double secs){ clock_t t0=clock();
  while(!halted){ step(); if(pos>reachmax) reachmax=pos; if(pos>maxpos) maxpos=pos; reach_check();
    if((msteps&0xFFFFF)==0 && (double)(clock()-t0)/CLOCKS_PER_SEC>secs) break; }
  printf("stopped at step %s, right end %s\n",dec256(steps),dec128(maxpos)); }
int main(int c,char**v){
  Ls=malloc(sizeof(Run)*LCAP); Rs=malloc(sizeof(Run)*RCAP); if(!Ls||!Rs) die("no memory");
  if(c>=3 && !strcmp(v[1],"--reach")){ Ls=malloc(sizeof(Run)*LCAP); Rs=malloc(sizeof(Run)*RCAP); reach(atof(v[2])); return 0; }
  if(c>=3 && !strcmp(v[1],"--lockstep")){ lockstep(atoll(v[2])); return 0; }
  if(c>=3 && !strcmp(v[1],"--check")){ plaincheck(atoi(v[2])); return 0; }
  if(c<3){ fprintf(stderr,"usage: rg177 MAXEVENTS SECONDS [FULLTAPES]\n"); return 1; }
  long maxev=atol(v[1]); double secs=atof(v[2]); long full = c>3? atol(v[3]) : 40;
  clock_t t0=clock(); long k=0;
  while(k<maxev && !halted){
    step();
    if(pos>maxpos){ maxpos=pos; k++;
      printf("%ld | step %s | right end %s | state %c | runs %ld | jumps %lld | t %.1fs", k, dec256(steps), dec128(maxpos), "ABCDEF"[st], ln+rn, jumps, (double)(clock()-t0)/CLOCKS_PER_SEC);
      if(k<=full){ printf(" | "); printtape(stdout); } else putchar('\n');
      fflush(stdout); }
    if(getenv("RGTRACE") && (msteps & 0xFFFFF)==0) fprintf(stderr,"trace macro %lld step %s L %ld R %ld jumps %lld\n",msteps,dec256(steps),ln,rn,jumps);
    if((msteps & 0xFFFFF)==0){ double el=(double)(clock()-t0)/CLOCKS_PER_SEC;
      static double lastp=0; if(el-lastp>=60){ lastp=el; printf("progress | t %.0fs | step %s | right end %s | runs L %ld R %ld | macro %lld | jumps %lld\n",el,dec256(steps),dec128(maxpos),ln,rn,msteps,jumps); fflush(stdout); }
      if(el > secs) break; } }
  printf("%s after %s steps, %ld right-end growths, %lld macro moves, %lld jumps, %.1f s\n", halted?"HALT":"stopped", dec256(steps), k, msteps, jumps, (double)(clock()-t0)/CLOCKS_PER_SEC);
  return 0; }
