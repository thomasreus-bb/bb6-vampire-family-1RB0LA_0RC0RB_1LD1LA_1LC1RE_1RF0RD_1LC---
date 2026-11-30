// Macro simulator: blocks of K cells (K<=30), runs of equal blocks, chain steps through runs; transitions cached in a hash table.
// Outer blocks (next to the blank) are simulated directly with absolute positions, so that new tape records are seen exactly.
// Bell start (no. 116) = the head reaches a new leftmost cell in state B. At every Bell start the tape is printed as runs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int K=20;
typedef struct { uint32_t sym; long long n; } Run;
static int W[6][2],M[6][2],X[6][2];
#define HS (1<<22)
typedef struct { uint64_t key; uint32_t ns; int8_t st,dir,ok; long long steps; } Ent;
static Ent *H;
static Run *Ls,*Rs; static long long nL=0,nR=0,cap=1<<24, sumL=0; // sumL = number of blocks left of the head
static long long lo=0,hi=0,bidx=0; static long double steps=0; static long long bells=0,maxbells;
static void push(Run*S,long long*n,uint32_t sym,long long c){ if(*n==0 && sym==0) return; if(*n && S[*n-1].sym==sym) S[*n-1].n+=c; else { S[*n].sym=sym; S[*n].n=c; (*n)++; } }
static void dump(void){
  printf("BELL %lld steps=%.10Le lo=%lld hi=%lld |",bells,steps,lo,hi);
  for(long long i=0;i<nL;i++) printf(" %x^%lld",Ls[i].sym,Ls[i].n);
  printf(" ||");
  for(long long i=nR-1;i>=0;i--) printf(" %x^%lld",Rs[i].sym,Rs[i].n);
  printf("\n"); fflush(stdout); }
// simulate inside one block; if absolute, track records. returns ok (1), -1 halt
static int sim(uint32_t sym,int s,int d,long long base,int absolute,uint32_t*ns,int*nst,int*nd,long long*nsteps){
  int c[32]; for(int i=0;i<K;i++) c[i]=(sym>>(K-1-i))&1;
  int p= d? 0:K-1; long long k=0; int st=s;
  if(absolute){ long long a=base*K+p; if(a<lo){ lo=a; if(st==1) bells++; } if(a>hi) hi=a; }
  while(p>=0&&p<K){ int b=c[p]; int n=X[st][b]; if(n<0) return -1;
    c[p]=W[st][b]; p+=M[st][b]; st=n; k++;
    if(absolute && p>=0 && p<K){ long long a=base*K+p; if(a<lo){ lo=a; if(st==1) bells++; } if(a>hi) hi=a; }
    if(k>10000000) return -2; }
  uint32_t v=0; for(int i=0;i<K;i++) v=v*2+c[i];
  *ns=v; *nst=st; *nd= p>=K; *nsteps=k; return 1; }
static Ent* get(uint32_t sym,int s,int d){
  uint64_t key=((uint64_t)sym<<4)|(s<<1)|d; uint64_t h=(key*0x9E3779B97F4A7C15ULL)>>42;
  while(H[h].ok && H[h].key!=key) h=(h+1)&(HS-1);
  if(!H[h].ok){ uint32_t ns; int nst,nd; long long k=0; int r=sim(sym,s,d,0,0,&ns,&nst,&nd,&k); H[h].key=key; H[h].ok=r==1?1:-1; H[h].ns=ns; H[h].st=nst; H[h].dir=nd; H[h].steps=k; }
  return &H[h]; }
int main(int argc,char**argv){
  const char*tm=argv[1]; maxbells=atoll(argv[2]); if(argc>3) K=atoi(argv[3]);
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=tm+s*7+b*3;
    if(p[0]=='-'){X[s][b]=-1;W[s][b]=1;M[s][b]=1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;X[s][b]=p[2]-'A';}
  H=calloc(HS,sizeof(Ent)); Ls=malloc(cap*sizeof(Run)); Rs=malloc(cap*sizeof(Run));
  int st=0,d=1; lo=0; hi=0;
  while(bells<maxbells){
    Run*S= d? Rs:Ls; long long*n= d? &nR:&nL; uint32_t sym; long long cnt; int outer;
    if(*n==0){ sym=0; cnt=1; outer=1; } else { sym=S[*n-1].sym; cnt=S[*n-1].n; outer=(*n==1) || (d && nL==0) || (!d && nR==0); }
    long long blk= d? bidx : bidx-1;
    uint32_t ns; int nst,nd; long long k=1; long long ts;
    long long b0=bells;
    if(outer){ long long tmp=0; int r=sim(sym,st,d,blk,1,&ns,&nst,&nd,&tmp); if(r<0){ printf("HALT/loop %d at %.6Le\n",r,steps); return 0; } ts=tmp; }
    else { Ent*e=get(sym,st,d); if(e->ok<0){ printf("HALT/loop at %.6Le\n",steps); return 0; } ns=e->ns; nst=e->st; nd=e->dir; ts=e->steps; if(nd==d && nst==st) k=cnt; }
    if(*n>0){ S[*n-1].n-=k; if(S[*n-1].n==0) (*n)--; }
    steps+=(long double)ts*k;
    if(nd==1) push(Ls,&nL,ns,k); else push(Rs,&nR,ns,k);
    if(nd==d) bidx+= d? k : -k;
    st=nst; d=nd;
    if(bells>b0) dump();
    if(nL>=cap-2||nR>=cap-2){ printf("overflow\n"); return 1; }
  }
}
