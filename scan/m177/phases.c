/* Run 1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC from blank tape and print every "main phase" start
   P 1 y w: state A, head on a 0 with only 0s to its left, tape to the right = 10 00 (10)^y 110 0 1^w 0.
   usage: phases MAXSTEPS */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<23)
static unsigned char t[N];
int main(int c,char**v){
  const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC";
  int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r;
    if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  long long max=atoll(v[1]),i; long p=N/2,lo=p,hi=p; int s=0,np=0; long long prevy=-1;
  for(i=0;i<max;i++){int r=t[p];
    if(S[s][r]<0){printf("HALT at step %lld\n",i);return 0;}
    t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p; if(p>hi)hi=p;
    if(p<20||p>N-20){printf("tape full at %lld\n",i);return 1;}
    if(s==0&&t[p]==0&&t[p+1]==1&&t[p+2]==0&&t[p+3]==0&&t[p+4]==0){
      long k; for(k=p-1;k>=lo&&t[k]==0;k--); if(k>=lo) continue;
      long q=p+5,y=0; while(t[q]==1&&t[q+1]==0&&!(t[q+2]==0)){y++;q+=2;} /* (10)^y then 110 */
      if(!(t[q]==1&&t[q+1]==1&&t[q+2]==0&&t[q+3]==0)) continue;
      long w=0; q+=4; while(t[q]==1){w++;q++;}
      np++; printf("main phase %d at step %lld: y=%ld w=%ld",np,i+1,y,w);
      if(prevy>=0) printf("  3y_prev+4=%lld %s",3*prevy+4,(3*prevy+4==y)?"ok":"DIFFERENT");
      printf("  tape %ld cells\n",hi-lo+1); fflush(stdout); prevy=y;
    }
  }
  printf("no halt in %lld steps, %d main phases\n",max,np);
}
