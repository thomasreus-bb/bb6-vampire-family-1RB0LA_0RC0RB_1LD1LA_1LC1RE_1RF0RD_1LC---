/* trdump.c -- for a list of steps (stdin: "step target" per line, increasing), write the configuration of
   no. 177 at each step as runs around the head: "C step target state  nl (c len)... L|U  nr (c len)... R|U"
   left runs listed from the head outward, the head cell is the first right run's first cell;
   L/R = the tape end is inside (only blank beyond), U = more runs beyond.  usage: trdump NRUNS [k] < list  (with k: split every transition at the K checkpoints);  tokens: 'c len' = c^len, 'Pxy k' = (xy)^k, both read outward from the head */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<24)
static unsigned char t[N];
int main(int c,char**v){ const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC"; int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  int NR=atoi(v[1]); int kmode = c>2; long p=N/2,lo=p,hi=p; int s=0; long long i=0, st, tg;
  static long long cps[1<<16]; int ncp=0, icp=0;
  while(1){
    if(kmode){
      /* checkpoints inside the transition [st, tg): st, every K event (state D on a 0 whose 0-run is bounded on
         the left by at least two 1s), tg */
      if(icp>=ncp){ if(scanf("%lld %lld",&st,&tg)!=2) break;
        while(i<st){ int r=t[p]; t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p; if(p>hi)hi=p; i++; }
        ncp=0; icp=0; cps[ncp++]=st;
        /* scan ahead on a copy is expensive: instead record K events while running to tg, then replay */
        static unsigned char *bak=0; if(!bak) bak=malloc(N);
        long sp=p, slo=lo, shi=hi; int ss=s; long long si=i;
        for(long k=lo-2;k<=hi+2;k++) bak[k]=t[k];
        while(i<tg){ int r=t[p]; t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p; if(p>hi)hi=p; i++;
          if(i<tg && s==3 && t[p]==0 && t[p-1]==0){ long q=p; while(q>=lo && t[q]==0) q--; if(q-1>=lo && t[q]==1 && t[q-1]==1 && ncp<(1<<16)-2) cps[ncp++]=i; } }
        cps[ncp++]=tg;
        for(long k=slo-2;k<=hi+2;k++) t[k]= (k>=slo-2 && k<=shi+2)? bak[k] : 0;
        p=sp; lo=slo; hi=shi; s=ss; i=si; }
      st=cps[icp]; tg=cps[icp+1]; icp++; if(icp>=ncp-1) icp=ncp;
    } else if(scanf("%lld %lld",&st,&tg)!=2) break;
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
