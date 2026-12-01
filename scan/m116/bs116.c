// Backsymbol macro simulator (exact). Tape = two stacks of runs of units (all units UL cells).
// A macro step: head at the boundary moving in direction d, "back" = the unit just behind the head, "cur" = the next unit.
// Simulate on the window (back,cur) until the head leaves the window. Exit through the far side of cur = pass;
// exit through the far side of back = turn. Passes through a run of equal units are chained by cycle detection on
// (state, modified cur). Near the tape ends (outer units) the simulation is cell by cell with absolute positions.
// Bell start = a new leftmost cell is reached in state B; the tape is printed then.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define NW 16
typedef struct { uint64_t w[NW]; } Unit;
static int UL=300;
static inline int ub(const Unit*u,int i){ return (u->w[i>>6]>>(i&63))&1; }
static inline void us(Unit*u,int i,int v){ if(v) u->w[i>>6]|=1ULL<<(i&63); else u->w[i>>6]&=~(1ULL<<(i&63)); }
static int ueq(const Unit*a,const Unit*b){ return !memcmp(a,b,sizeof *a); }
static int uz(const Unit*a){ for(int i=0;i<NW;i++) if(a->w[i]) return 0; return 1; }
typedef struct { Unit u; long long n; } Run;
static int W[6][2],M[6][2],X[6][2];
static Run*Ls,*Rs; static long long nL=0,nR=0,cap=1<<20;
static long long lo=0,hi=0,pos=0; static long double steps=0; static long long bells=0; static int bellflag=0;
static void push(Run*S,long long*n,const Unit*u,long long c){ if(c<=0) return; if(*n==0&&uz(u)) return; if(*n&&ueq(&S[*n-1].u,u)) S[*n-1].n+=c; else { S[*n].u=*u; S[*n].n=c; (*n)++; } }
static Unit pop(Run*S,long long*n){ Unit z; if(*n==0){ memset(&z,0,sizeof z); return z; } z=S[*n-1].u; if(--S[*n-1].n==0) (*n)--; return z; }
// window simulation. cells: window index 0..2UL-1; for d=1: back = [0,UL), cur=[UL,2UL), head enters at UL.
// for d=0: cur=[0,UL), back=[UL,2UL), head enters at UL-1. Returns exit: 1 = passed through cur, 0 = turned (left through back), <0 halt
typedef struct { Unit b,c; int s,d; int ok; Unit ob,oc; int os,pass; long long k; } Ent;
#define HS (1<<20)
static Ent*H;
static int wsim(const Unit*b,const Unit*c,int s,int d,Unit*ob,Unit*oc,int*os,long long*k,long long base,int absolute){
  static int t[4096]; int L=2*UL;
  for(int i=0;i<UL;i++){ if(d){ t[i]=ub(b,i); t[UL+i]=ub(c,i);} else { t[i]=ub(c,i); t[UL+i]=ub(b,i);} }
  int p= d? UL : UL-1; long long kk=0;
  if(absolute){ long long a=base+p; if(a<lo){ lo=a; if(s==1){bells++;bellflag=1;} } if(a>hi) hi=a; }
  while(p>=0&&p<L){ int v=t[p]; int n=X[s][v]; if(n<0) return -1; t[p]=W[s][v]; p+=M[s][v]; s=n; kk++;
    if(absolute&&p>=0&&p<L){ long long a=base+p; if(a<lo){ lo=a; if(s==1){bells++;bellflag=1;} } if(a>hi) hi=a; }
    if(kk>100000000) return -2; }
  memset(ob,0,sizeof *ob); memset(oc,0,sizeof *oc);
  for(int i=0;i<UL;i++){ if(d){ us(ob,i,t[i]); us(oc,i,t[UL+i]); } else { us(oc,i,t[i]); us(ob,i,t[UL+i]); } }
  *os=s; *k=kk; int passed = d? (p>=L) : (p<0); return passed; }
static int wstop(const Unit*b,const Unit*c,int s,int d,long long base,long long lo0,int*cells,long long*kout){
  int L=2*UL; for(int i=0;i<UL;i++){ if(d){ cells[i]=ub(b,i); cells[UL+i]=ub(c,i);} else { cells[i]=ub(c,i); cells[UL+i]=ub(b,i);} }
  int p= d? UL : UL-1; long long kk=0; long long lw=lo0;
  { long long a=base+p; if(a<lw){ lw=a; if(s==1){ *kout=kk; return p; } } }
  while(p>=0&&p<L){ int v=cells[p]; int n=X[s][v]; cells[p]=W[s][v]; p+=M[s][v]; s=n; kk++;
    if(p>=0&&p<L){ long long a=base+p; if(a<lw){ lw=a; if(s==1){ *kout=kk; return p; } } } }
  return -1; }
static Ent* get(const Unit*b,const Unit*c,int s,int d){
  uint64_t key=(s*2+d)*0x9E3779B97F4A7C15ULL; for(int i=0;i<NW;i++){ key=(key^b->w[i])*0x100000001B3ULL; key=(key^c->w[i])*0x100000001B3ULL; }
  uint64_t h=(key*0x9E3779B97F4A7C15ULL)>>44;
  while(H[h].ok && !(H[h].s==s&&H[h].d==d&&ueq(&H[h].b,b)&&ueq(&H[h].c,c))) h=(h+1)&(HS-1);
  if(!H[h].ok){ H[h].b=*b; H[h].c=*c; H[h].s=s; H[h].d=d; int r=wsim(b,c,s,d,&H[h].ob,&H[h].oc,&H[h].os,&H[h].k,0,0); H[h].ok= r<0? -1:1; H[h].pass= r==1; }
  return &H[h]; }
static void dump(void){
  printf("BELL %lld steps=%.12Le lo=%lld hi=%lld |",bells,steps,lo,hi);
  for(long long i=0;i<nL;i++){ printf(" "); for(int j=0;j<UL;j++) putchar('0'+ub(&Ls[i].u,j)); printf("^%lld",Ls[i].n); }
  printf(" ||");
  for(long long i=nR-1;i>=0;i--){ printf(" "); for(int j=0;j<UL;j++) putchar('0'+ub(&Rs[i].u,j)); printf("^%lld",Rs[i].n); }
  printf("\n"); fflush(stdout); }
int main(int argc,char**argv){
  const char*tm=argv[1]; long long maxbells=atoll(argv[2]); if(argc>3) UL=atoi(argv[3]);
  if(2*UL>4096||UL>64*NW){ fprintf(stderr,"UL too large\n"); return 1; }
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=tm+s*7+b*3;
    if(p[0]=='-'){X[s][b]=-1;W[s][b]=1;M[s][b]=1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;X[s][b]=p[2]-'A';}
  H=calloc(HS,sizeof(Ent)); Ls=malloc(cap*sizeof(Run)); Rs=malloc(cap*sizeof(Run));
  int st=0,d=1; long long macro=0,chains=0;
  // start: head at boundary 0 moving right; back = blank unit to the left (held in L as nothing)
  while(bells<maxbells){
    Run*F= d? Rs:Ls; long long*nf= d? &nR:&nL;   // front stack
    Run*Bk= d? Ls:Rs; long long*nb= d? &nL:&nR;  // back stack
    int outer = (*nf<=1) || (*nb<=1);
    Unit b=pop(Bk,nb); Unit c;
    long long cnt = *nf? F[*nf-1].n : 1; Unit cu; if(*nf) cu=F[*nf-1].u; else memset(&cu,0,sizeof cu);
    if(outer){
      c=pop(F,nf);
      long long base= d? pos-UL : pos-UL;  // window starts one unit left of pos for d=1; for d=0 window = [pos-UL-UL? ]
      // absolute index of window cell 0: d=1: back=[pos-UL,pos), cur=[pos,pos+UL) -> base=pos-UL
      //                                   d=0: cur=[pos-2UL? ] careful: head at boundary pos moving left: back=[pos,pos+UL), cur=[pos-UL,pos) -> base=pos-UL
      Unit ob,oc; int os; long long k; bellflag=0; long long lo0=lo;
      int r=wsim(&b,&c,st,d,&ob,&oc,&os,&k,base,1);
      if(bellflag){ static int cells[4096]; long long kk=0; int hp=wstop(&b,&c,st,d,base,lo0,cells,&kk);
        printf("BELL %lld steps=%.12Le lo=%lld hi=%lld |",bells,steps+kk,lo,hi);
        for(long long i=0;i<nL;i++){ printf(" "); for(int j=0;j<UL;j++) putchar('0'+ub(&Ls[i].u,j)); printf("^%lld",Ls[i].n); }
        printf(" "); for(int j=0;j<2*UL;j++) putchar('0'+cells[j]); printf("^1 ||");
        for(long long i=nR-1;i>=0;i--){ printf(" "); for(int j=0;j<UL;j++) putchar('0'+ub(&Rs[i].u,j)); printf("^%lld",Rs[i].n); }
        printf("\n"); fflush(stdout); bellflag=0; (void)hp; } if(r<0){ printf("HALT/loop at %.12Le\n",steps); return 0; }
      steps+=k; macro++;
      if(r==1){ // passed through cur: back goes behind, cur becomes new back (pushed behind too)
        push(Bk,nb,&ob,1); push(Bk,nb,&oc,1); pos+= d? UL:-UL; }
      else { // turned: head left the window through the far side of back -> both units now in front
        push(F,nf,&oc,1); push(F,nf,&ob,1); pos+= d? -UL: UL; d=!d; }
      st=os; if(bellflag) dump(); continue; }
    // inner: chain over the run of cu
    Ent*e=get(&b,&cu,st,d); if(e->ok<0){ printf("HALT at %.12Le\n",steps); return 0; }
    if(!e->pass){ c=pop(F,nf); push(F,nf,&e->oc,1); push(F,nf,&e->ob,1); pos+= d? -UL:UL; d=!d; st=e->os; steps+=e->k; macro++; continue; }
    // passes: iterate windows over copies, detect cycle of (state, back)
    int ss[40]; Unit bb[40]; Unit pushed[40]; long long kk[40]; int n=0; ss[0]=st; bb[0]=b; int cyc=-1;
    while(n<39 && n<cnt){ Ent*f=get(&bb[n],&cu,ss[n],d); if(f->ok<0||!f->pass) break; pushed[n]=f->ob; kk[n]=f->k; ss[n+1]=f->os; bb[n+1]=f->oc; n++;
      for(int q=0;q<n;q++) if(ss[q]==ss[n]&&ueq(&bb[q],&bb[n])){ cyc=q; break; } if(cyc>=0) break; }
    if(n==0){ // first window does not pass -> handled above; safety
      c=pop(F,nf); Ent*f=get(&b,&c,st,d); push(F,nf,&f->oc,1); push(F,nf,&f->ob,1); pos+= d? -UL:UL; d=!d; st=f->os; steps+=f->k; continue; }
    long long used; 
    if(cyc<0){ // no cycle found: apply the n windows
      for(int q=0;q<n;q++){ push(Bk,nb,&pushed[q],1); steps+=kk[q]; }
      used=n; st=ss[n]; b=bb[n]; }
    else {
      int p=n-cyc; long long m=(cnt-cyc)/p; if(m<1) m=0;
      for(int q=0;q<cyc;q++){ push(Bk,nb,&pushed[q],1); steps+=kk[q]; }
      long long cst=0; for(int q=cyc;q<n;q++) cst+=kk[q];
      for(long long r=0;r<(m>0?1:0);r++){} 
      if(p==1){ push(Bk,nb,&pushed[cyc],m); }
      else { for(long long r=0;r<m;r++){ for(int q=cyc;q<n;q++) push(Bk,nb,&pushed[q],1); if(r>64) { /* fall back: too many small runs */ } } }
      steps+=(long double)cst*m; chains++;
      used=cyc+(long long)p*m; st=ss[cyc]; b=bb[cyc];
      if(m==0){ used=cyc; st=ss[cyc]; b=bb[cyc]; }
    }
    // remove used copies from the front run, put the held back unit b behind
    F[*nf-1].n-=used; if(F[*nf-1].n==0) (*nf)--;
    push(Bk,nb,&b,1);       // the current back unit goes behind (it will be popped again as back)
    pos+= (d?1:-1)*used*UL; macro++;
    if(nL>=cap-4||nR>=cap-4){ printf("overflow\n"); return 1; }
  }
  fprintf(stderr,"macro %lld chains %lld\n",macro,chains);
}
