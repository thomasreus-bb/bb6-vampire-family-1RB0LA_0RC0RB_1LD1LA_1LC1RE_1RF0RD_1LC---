// map188 NSTEPS : fast run of the two-stack map of no. 188 (DeepMind Lean rules), logs every state with |L| <= 2
// digits on two array stacks (top at the end).  Also counts raw TM steps by a potential-free direct sum is not done.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N (1<<28)
static int *L,*R; static long l,r; static long long hist[64]; static int mx;
static inline void bL(){ if(l) L[l-1]++; else L[l++]=0; }
static inline void bR(){ if(r) R[r-1]++; else R[r++]=0; }
static void show(const char*t,long long n,long long sinceL){ printf("%s %lld  L=[",t,n); for(long i=l-1;i>=0;i--)printf("%d ",L[i]); printf("] R=["); for(long i=r-1,c=0;i>=0&&c<12;i--,c++)printf("%d ",R[i]); printf("...] |R|=%ld\n",r); }
int main(int c,char**v){ long long NS=atoll(v[1]); int lim=c>2?atoi(v[2]):1; L=malloc(4L*N);R=malloc(4L*N);
 // state EL: a = top of L, d = top of R (both always present)
 L[l++]=1; R[r++]=1; int mode=0; long long n; long maxl=0; 
 for(n=0;n<NS;n++){
  if(mode==0){ // EL
   if(l<=lim) show("EL",n,0);
   int a=L[--l]; int k=a/4,m=a%4; if(a>mx)mx=a;
   if(k){ R[r-1]+=2; for(int i=1;i<k;i++)R[r++]=2; R[r++]=0; }   // peel: 0,2^(k-1),d+2
   if(m==0){
     if(l==0){ L[l++]=a; show("HALT",n,0); return 0; }
     R[r-1]++; int x=L[--l];
     if(x==0){ if(l==0){ L[l++]=1; R[r-1]+=2; } else R[r-1]+=3; }
     else if(x==1){ if(l==0) mode=1; else { L[l-1]++; L[l++]=0; mode=2; } }
     else { L[l++]=x-2; mode=1; }
   } else { R[r-1]+=2; if(m==1) mode=2; else if(m==2){ if(l==0) mode=1; else R[r++]=0; } else mode=1; }
  } else if(mode==1){ // E0(L,R)
   if(l<=lim-1) show("E0",n,0);
   if(l==0){ L[l++]=0;L[l++]=0; mode=2; }
   else if(l==1&&L[0]==0){ L[0]=0;L[1]=1;L[2]=0;l=3;mode=2; }
   else { int x=L[--l]; if(x==0){ R[r++]=1;R[r++]=0; mode=0; } else if(x==1) R[r++]=1; else { L[l++]=x-2; R[r++]=1;R[r++]=0; mode=0; } }
  } else { // runF
   if(r==0){ bL(); R[r++]=0; mode=0; }
   else { int x=R[--r]; if(x==0){ bL(); if(r==0) R[r++]=2; else R[r++]=0; mode=0; }
    else if(x==1){ bL(); L[l++]=0; }
    else if(x==2){ bL();bL();bL(); bR();bR(); mode=0; }
    else { bL(); R[r++]=x-3; mode=1; } }
  }
  if(l>maxl)maxl=l;
 }
 printf("end n=%lld |L|=%ld |R|=%ld max a=%d\n",n,l,r,mx); long h[64]={0}; for(long i=0;i<l;i++)h[L[i]&63]++; for(long i=0;i<r;i++)h[R[i]&63]++; for(int i=0;i<64;i++)if(h[i])printf("digit %d: %ld\n",i,h[i]);
}
