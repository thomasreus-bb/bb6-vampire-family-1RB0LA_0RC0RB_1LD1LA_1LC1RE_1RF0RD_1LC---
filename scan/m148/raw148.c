// plain run of no. 148; prints steps of new right maxima entered in the mirrored "Bell" state
#include <stdio.h>
#include <stdlib.h>
int main(){const char*tm="1RB0LB_1RC1LD_1LD0RD_1LE0RC_1LF---_0LA1RF";int w[12],m[12],s[12];for(int i=0;i<12;i++){const char*x=tm+(i/2)*7+(i%2)*3;w[i]=x[0]-48;m[i]=x[1]=='R'?1:-1;s[i]=x[2]-65;}
 long N=1L<<22,p=N/2,mx=p;unsigned char*t=calloc(N,1);int q=0;long n=0;int k=0;while(n<30000000000L){int j=2*q+t[p];t[p]=w[j];p+=m[j];q=s[j];n++;if(p>mx){mx=p;if(q==3){k++;printf("%d %ld\n",k,n);}}}}
