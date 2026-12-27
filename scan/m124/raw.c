#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int main(){const char*tm="1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC";int w[12],m[12],s[12];for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*x=tm+i*7+3*b;w[2*i+b]=x[0]-48;m[2*i+b]=x[1]=='R'?1:-1;s[2*i+b]=x[2]-65;}
long N=1L<<24;unsigned char*t=calloc(N,1);long p=N-200000,lo=p,hi=p,n=0,nx=1000000;int q=0;while(n<20000000000L){int k=2*q+t[p];t[p]=w[k];p+=m[k];q=s[k];n++;if(p<lo)lo=p;if(p>hi)hi=p;if(n==nx){printf("steps %.3g width %ld width^2/steps %.3f left %ld\n",(double)n,hi-lo+1,(double)(hi-lo+1)*(hi-lo+1)/n,N-200000-lo);nx=nx*4;}if(lo<10||hi>N-10)break;}}
