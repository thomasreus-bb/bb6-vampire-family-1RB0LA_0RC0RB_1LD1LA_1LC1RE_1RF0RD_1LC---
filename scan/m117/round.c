// one round of the machine on a short tape: from a new leftmost cell in state A to the next one.  0 ok, 1 halt, 2 guard reached, 3 too long
#include <string.h>
static int W[4][6][2],D[4][6][2],Q[4][6][2];
void settm(int k,const char*s){for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*x=s+7*i+3*b;if(x[0]=='-'){Q[k][i][b]=-1;continue;}W[k][i][b]=x[0]-'0';D[k][i][b]=x[1]=='R'?1:-1;Q[k][i][b]=x[2]-'A';}}
static unsigned char t[1<<20];
int roundtm(int k,const char*in,int n,int guard,char*out,int*outn,int*reach,long lim){
  const int B=4096; if(n+3*B>(1<<20)) return 3; memset(t,0,n+3*B); for(int i=0;i<n;i++) t[B+i]=in[i]-'0';
  int p=B,q=0,lo=B,mx=B; long st=0; int hi=B+n-1;
  for(;;){ int b=t[p],q2=Q[k][q][b]; if(q2<0) return 1; t[p]=W[k][q][b]; p+=D[k][q][b]; q=q2; if(++st>lim) return 3;
    if(p>mx){ mx=p; if(guard&&p>=B+guard) return 2; if(p>=B+n+2*B-8) return 3; }
    if(p<lo){ lo=p; if(q==0) break; if(lo<8) return 3; } }
  if(mx>hi) hi=mx; if(!guard) while(hi>p&&!t[hi]) hi--;
  int m=0; for(int i=p;i<=hi;i++) out[m++]='0'+t[i]; out[m]=0; *outn=m; *reach=mx-B; return 0; }
