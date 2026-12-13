/* trdump.c -- for a list of steps (stdin: "step target" per line, increasing), write the configuration of
   no. 177 at each step as runs around the head: "C step target state  nl (c len)... L|U  nr (c len)... R|U"
   left runs listed from the head outward, the head cell is the first right run's first cell;
   L/R = the tape end is inside (only blank beyond), U = more runs beyond.  usage: trdump NRUNS < list;  tokens: 'c len' = c^len, 'Pxy k' = (xy)^k, both read outward from the head */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<24)
static unsigned char t[N];
int main(int c,char**v){ const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC"; int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  int NR=atoi(v[1]); long p=N/2,lo=p,hi=p; int s=0; long long i=0, st, tg;
  while(scanf("%lld %lld",&st,&tg)==2){
    while(i<st){ int r=t[p]; t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p; if(p>hi)hi=p; i++; }
    printf("C %lld %lld %d",st,tg,s);
    /* left: cells p-1, p-2, ... down to lo */
    long q=p-1; int n=0; char buf[1<<16]; int bl=0; bl+=0;
    printf(" |");
    while(q>=lo && n<NR){ int x=t[q];
      if(q-3>=lo && t[q-1]!=x && t[q-2]==x && t[q-3]!=x){ long k=0; int y=t[q-1]; while(q-1>=lo && t[q]==x && t[q-1]==y){k++;q-=2;} printf(" P%d%d %ld",x,y,k); n++; continue; }
      long len=0; while(q>=lo && t[q]==x){len++;q--;} printf(" %d %ld",x,len); n++; }
    printf(" %c |", q<lo? 'L':'U');
    q=p; n=0;
    while(q<=hi && n<NR){ int x=t[q];
      if(q+3<=hi && t[q+1]!=x && t[q+2]==x && t[q+3]!=x){ long k=0; int y=t[q+1]; while(q+1<=hi && t[q]==x && t[q+1]==y){k++;q+=2;} printf(" P%d%d %ld",x,y,k); n++; continue; }
      long len=0; while(q<=hi && t[q]==x){len++;q++;} printf(" %d %ld",x,len); n++; }
    printf(" %c\n", q>hi? 'R':'U');
  }
}
