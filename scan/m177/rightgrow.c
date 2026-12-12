/* 1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC from blank tape: print the tape each time the head
   reaches a new cell on the right (the visited part grows to the right). usage: rightgrow COUNT MAXSTEPS */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<24)
static unsigned char t[N];
int main(int c,char**v){
  const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC";
  int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r;
    if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  int cnt=atoi(v[1]),k=0; long long max=atoll(v[2]),i; long p=N/2,lo=p,hi=p,start=p; int s=0;
  for(i=0;i<max&&k<cnt;i++){int r=t[p]; if(S[s][r]<0){printf("HALT\n");return 0;}
    t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p;
    if(p>hi){hi=p;k++;
      printf("%2d  step %lld  right end now at cell %+ld  state %c  tape: ",k,i+1,hi-start,'A'+s);
      for(long q=lo;q<=hi;q++){ if(q==p)printf("%c>",'A'+s); putchar('0'+t[q]); } putchar('\n');}
  }
}
