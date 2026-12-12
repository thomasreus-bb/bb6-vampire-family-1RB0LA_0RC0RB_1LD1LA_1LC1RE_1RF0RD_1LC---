/* check rule T: 0000 E> 00 (10)^n 100100 1^w 0  ->  1^(2n+7) 00 11 0^(w+1) A> 0   in 6n+w+34 steps,
   at every occurrence in the run from blank tape (left of the 0000 and right of the final 0 arbitrary) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N (1<<23)
static unsigned char t[N];
int W[6][2],M[6][2],S[6][2];
int main(int c,char**v){ const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC";
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  long long max=atoll(v[1]),i; long p=N/2; int s=0; long long found=0,bad=0;
  struct { long long due; long start; long n,w; int active; } P={0,0,0,0,0};
  for(i=0;i<max;i++){
    if(P.active && i==P.due){ /* check */
      long q=P.start; int ok=1; for(long k=0;k<2*P.n+7;k++) ok&=t[q++]==1; ok&=t[q]==0&&t[q+1]==0&&t[q+2]==1&&t[q+3]==1; q+=4;
      for(long k=0;k<P.w+1;k++) ok&=t[q++]==0; ok&= (p==q) && s==0 && t[q]==0;
      if(!ok){ bad++; if(bad<5) printf("MISMATCH at step %lld n=%ld w=%ld\n",i,P.n,P.w); }
      P.active=0; }
    if(!P.active && s==4 && t[p]==0 && t[p+1]==0 && t[p-1]==0&&t[p-2]==0&&t[p-3]==0&&t[p-4]==0){
      long q=p+2,n=0; while(t[q]==1&&t[q+1]==0&&!(t[q+2]==0&&t[q+3]==1&&t[q+4]==0&&t[q+5]==0)){n++;q+=2;}
      if(t[q]==1&&t[q+1]==0&&t[q+2]==0&&t[q+3]==1&&t[q+4]==0&&t[q+5]==0){ long w=0; q+=6; while(t[q]==1){w++;q++;}
        if(t[q]==0 && w>=1){ found++; P.active=1; P.due=i+6*n+w+34; P.start=p-4; P.n=n; P.w=w;
          if(found<=12) printf("occurrence %lld at step %lld: n=%ld w=%ld\n",found,i,n,w); } } }
    int r=t[p]; t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; }
  printf("%lld occurrences, %lld mismatches, up to step %lld\n",found,bad,max); }
