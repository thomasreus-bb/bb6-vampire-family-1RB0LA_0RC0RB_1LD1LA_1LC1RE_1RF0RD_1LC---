/* Run 1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD--- from blank tape and list every entry into F
   (= transition B1 -> 0RF) with the cell F reads and 12 cells on each side. usage: fevents MAXSTEPS [TM [START]] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N (1<<22)
static unsigned char t[N];
int main(int c,char**v){
  const char*tm=c>2?v[2]:"1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---";
  int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*p=tm+7*s+3*r;
    if(p[0]=='-'){S[s][r]=-1;continue;} W[s][r]=p[0]-'0';M[s][r]=p[1]=='R'?1:-1;S[s][r]=p[2]-'A';}
  long long max=atoll(v[1]),i; long p=N/2,lo=p,hi=p; int s=c>3?v[3][0]-'A':0,nf=0;
  for(i=0;i<max;i++){int r=t[p]; if(S[s][r]<0){printf("HALT at step %lld\n",i);return 0;}
    t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p; if(p>hi)hi=p;
    if(p<20||p>N-20){printf("tape full at %lld\n",i);return 1;}
    if(s==5){nf++; printf("F-event %d at step %lld reads %d  ",nf,i+1,t[p]);
      for(long k=p-12;k<=p+12;k++){ if(k==p)putchar('[');putchar('0'+t[k]); if(k==p)putchar(']');} putchar('\n');}
  }
  printf("no halt in %lld steps, %d F-events, tape %ld cells\n",max,nf,hi-lo+1);
}
