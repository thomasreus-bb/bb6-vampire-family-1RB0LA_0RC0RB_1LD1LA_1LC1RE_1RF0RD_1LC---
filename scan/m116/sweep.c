// per left record: time, lo, state, rightmost cell reached since the previous left record (absolute), hi
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NT (1<<24)
static unsigned char t[NT];
int main(int argc,char**argv){
  const char*tm=argv[1]; long long maxs=atoll(argv[2]);
  int W[6][2],M[6][2],X[6][2];
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=tm+s*7+b*3;
    if(p[0]=='-'){X[s][b]=-1;W[s][b]=1;M[s][b]=1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;X[s][b]=p[2]-'A';}
  long h=NT/2,lo=h,hi=h,mx=h; int st=0;
  for(long long i=0;i<maxs;i++){
    int b=t[h],n=X[st][b]; if(n<0)break;
    int m=M[st][b]; t[h]=W[st][b]; h+=m; st=n; if(h>mx)mx=h; if(h>hi)hi=h;
    if(h<lo){ lo=h; printf("%lld %ld %c %ld %ld\n",i,lo-NT/2,'A'+st,mx-NT/2,hi-NT/2); mx=h; }
  }
}
