// random tapes of no. 142: k digits (a b c d e) with gaps of 0..G words 0001, head in D at the left end; share of halts within N steps
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF"; 
int main(int c,char**v){ int runs=atoi(v[1]),G=atoi(v[2]); long long N=atof(v[3]); srand(7); int W[12],M[12],S[12]; for(int i=0;i<12;i++){const char*p=TM+7*(i/2)+3*(i%2); if(*p=='-'){S[i]=-1;continue;}W[i]=*p-'0';M[i]=p[1]=='R'?1:-1;S[i]=p[2]-'A';}
 static unsigned char T[1<<22]; const char*X[5]={"0011","0011001","001101","00111","00101"}; int h=0; double lh=0;
 for(int r=0;r<runs;r++){ memset(T,0,sizeof T); long p=1<<21,q=p; q+=2; int k=3+rand()%5; for(int j=0;j<=k;j++){ int g=rand()%(G+1); for(int i=0;i<g;i++){T[q+3]=1;q+=4;} if(j<k){const char*x=X[rand()%5];for(;*x;x++)T[q++]=*x-'0';} } T[q+2]=1;
  int s=3; long long t; for(t=0;t<N;t++){ int i=2*s+T[p]; if(S[i]<0){h++; if(t>lh)lh=t; break;} T[p]=W[i];p+=M[i];s=S[i]; if(p<9||p>(1<<22)-9)break; } }
 printf("gaps 0..%d: %d of %d halt within %.0e steps (latest after %.0f)\n",G,h,runs,(double)N,lh); }
