/* f1f2_check.c -- no. 177: find the starts of f1 (S: state A, blank to the left, 10 00 (10)^y 110 0 1^w 0 ...) and the ends of f1
   (E: state A, blank to the left, (10)^x 00 110 0 1^w 0 ...) */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<23)
static unsigned char t[N];
int main(int c,char**v){ const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC"; int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  long long max=atoll(v[1]),i; long p=N/2,lo=p; int s=0; long long lastS=-1; long sy=0,sw=0;
  for(i=0;i<max;i++){ int r=t[p]; t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p;
    if(s!=0||t[p]!=0||p>lo+0) { if(!(s==0&&t[p]==0)) continue; }
    if(s==0&&t[p]==0){ long k; for(k=p-1;k>=lo&&t[k]==0;k--); if(k>=lo) continue;
      long q=p+1, x=0; while(t[q]==1&&t[q+1]==0&&!(t[q+2]==0&&t[q+3]==0&&t[q+4]==1&&t[q+5]==1&&0)){ if(t[q+2]==0&&t[q+3]==0) {x++; q+=2; break;} x++; q+=2; }
      /* now expect 00 at q-? : we consumed (10)^x ending where next two cells are 00 */
      if(!(t[q]==0&&t[q+1]==0)) continue; q+=2;
      long y=0; while(t[q]==1&&t[q+1]==0){ y++; q+=2; }
      if(!(t[q]==1&&t[q+1]==1&&t[q+2]==0&&t[q+3]==0)) continue; q+=4;
      long w=0; while(t[q]==1){w++;q++;} if(t[q]!=0) continue;
      if(x==1&&y>0){ if(lastS>=0) printf("  f2 lasted %lld steps\n", i+1-lastS); printf("S at step %lld: y=%ld w=%ld\n",i+1,y,w); lastS=i+1; sy=y; sw=w; }
      else if(y==0&&lastS>=0){ printf("E at step %lld: x=%ld w=%ld | f1 took %lld steps, formula 14y^2+24y=%ld, x=3y+1? %s, w=w0+2y? %s\n",i+1,x,w,i+1-lastS,14*sy*sy+24*sy, x==3*sy+1?"yes":"no", w==sw+2*sy?"yes":"no"); lastS=i+1; }
    } }
}
