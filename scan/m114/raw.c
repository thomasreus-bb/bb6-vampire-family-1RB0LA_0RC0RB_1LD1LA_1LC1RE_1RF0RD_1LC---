// plain machine no. 114 from a run list (head: state D on the 0 left of the first run), prints the run list at every visit of a new leftmost cell in state D
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC"; static unsigned char T[1<<26];
int main(int c,char**v){ long L=sizeof T,p=L/2,q; unsigned long long t=0,N; int W[12],D[12],S[12]; char line[1<<16];
 for(int i=0;i<6;i++)for(int j=0;j<2;j++){const char*x=TM+7*i+3*j; if(*x=='-'){S[2*i+j]=-1;continue;} W[2*i+j]=*x-'0';D[2*i+j]=x[1]=='R'?1:-1;S[2*i+j]=x[2]-'A';}
 int show=atoi(v[1]); while(fgets(line,sizeof line,stdin)){ char*s=line; N=strtoull(s,&s,10); memset(T,0,L); p=L/2;q=p+1; long r;char*e; int first=1; while(r=strtol(s,&e,10),e!=s){ if(!first)q++; first=0; for(long k=0;k<r;k++)T[q++]=1; s=e; } long lo=p; int st=first?0:3,halt=0; t=0;
  while(t<N){ int k=2*st+T[p]; if(S[k]<0){halt=1;break;} T[p]=W[k];p+=D[k];st=S[k];t++; if(p<lo){lo=p; if(show&&st==3){ long hi=L-1;hi=q+2000>L-1?L-1:0; printf("V"); long i=p+1,z=0,run=0; for(;;){ if(T[i]){run++;z=0;} else { z++; if(z>=4)break; printf(" %ld",run);run=0;} i++; } printf("\n"); } } if(p<10||p>L-10){halt=2;break;} }
  printf("%s %llu\n",halt==1?"HALT":halt==2?"EDGE":"OPEN",t); fflush(stdout);} }
