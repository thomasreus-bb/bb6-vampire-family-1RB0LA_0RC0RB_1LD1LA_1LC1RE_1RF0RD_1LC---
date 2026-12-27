// plain run from a round start: argv: TM, tape, maxsteps -> prints the halting step or "no"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c,char**v){int w[12],m[12],q[12];for(int i=0;i<12;i++){const char*x=v[1]+(i/2)*7+(i%2)*3;w[i]=x[0]-48;m[i]=x[1]=='R'?1:-1;q[i]=x[0]=='-'?-1:x[2]-65;}
long N=1L<<26,p=N/2,lim=atol(v[3]),n=0;unsigned char*t=calloc(N,1);for(long i=0;v[2][i];i++)t[p+i]=v[2][i]-48;int s=0;
while(n<lim&&p>4&&p<N-4){int j=2*s+t[p];if(q[j]<0){printf("%ld\n",n+1);return 0;}t[p]=w[j];p+=m[j];s=q[j];n++;}printf("no\n");}
