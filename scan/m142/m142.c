// no. 142 plain machine: every visit of state A reading 0 with the next cell 1 ("near miss"); halt = next cells 1 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF";
int main(int c,char**v){ unsigned long long N=atof(v[1]),t=0; int L=1<<24; unsigned char*T=calloc(L,1); long p=L/2,lo=p,hi=p; int s=0; int W[12],D[12],S[12];
 for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*q=TM+7*i+3*j; if(*q=='-'){S[2*i+j]=-1;continue;} W[2*i+j]=*q-'0';D[2*i+j]=q[1]=='R'?1:-1;S[2*i+j]=q[2]-'A';}
 for(;t<N;t++){ int k=2*s+T[p]; if(k==0&&T[p+1]){printf("step %llu: ",t);for(int d=-12;d<14;d++)printf(d==0?"[%d]":"%d",T[p+d]);printf("  pos-from-left %ld width %ld\n",p-lo,hi-lo);fflush(stdout);} 
  if(S[k]<0){printf("HALT after %llu steps\n",t+1);return 0;} T[p]=W[k];p+=D[k];s=S[k]; if(p<lo)lo=p; if(p>hi)hi=p; if(p<20||p>L-20){puts("edge");return 1;}}
 printf("no halt in %llu steps, width %ld\n",t,hi-lo); }
