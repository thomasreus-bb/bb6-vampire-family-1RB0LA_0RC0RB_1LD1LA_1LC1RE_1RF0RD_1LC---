#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std; typedef long long ll;
int main(int c,char**v){ const char*t="1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE"; int D[12][3]; for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*q=t+i*7+b*3; if(q[0]=='-')D[2*i+b][0]=-1; else{D[2*i+b][0]=q[0]-'0';D[2*i+b][1]=q[1]=='R'?1:-1;D[2*i+b][2]=q[2]-'A';}}
 const ll W=400000000; unsigned char*T=(unsigned char*)calloc(W,1); ll p=W/2,lo=p,hi=p; int s=v[1][0]-'A'; ll mx=atoll(v[2]); ll r=0; ll R=atoll(v[3]); 
 for(ll n=0;n<mx;n++){ if(s==1&&T[p]&&T[p+1]&&T[p+2]&&p-lo<200){ ll q=p; while(T[q])q--; bool e=p-q>=2; for(ll z=q;e&&z>=lo;z--)if(T[z])e=false; if(e){ printf("%lld",p-q-2); ll h=hi; while(!T[h])h--; ll a=p+3; while(a<=h){ ll k=0;while(T[a]){k++;a++;} ll g=0; while(!T[a]&&a<=h){g++;a++;} if(a>h)g=2; if(g==2||a>h)printf(" %lld",k); else printf(" %c%lld",k&1?'s':'t',k); } puts(""); if(++r>=R)return 0; } }
  int*q=D[2*s+T[p]]; if(q[0]<0){puts("HALT");return 0;} T[p]=q[0];p+=q[1];s=q[2]; if(p<lo)lo=p;if(p>hi)hi=p; } }
