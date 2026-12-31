// own check of the restart rules of id 161169 on the plain machine
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <map>
using namespace std; typedef long long ll;
int D[6][2][3]; static unsigned char T[1<<22];
static void load(const char*t){for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*q=t+i*7+b*3;if(q[0]=='-')D[i][b][0]=-1;else{D[i][b][0]=q[0]-'0';D[i][b][1]=q[1]=='R'?1:-1;D[i][b][2]=q[2]-'A';}}}
struct E{ll x,y;};
static bool ev(int x,int y,ll maxn,size_t maxe,vector<E>&o){ // true = halt
 memset(T,0,sizeof T); int O=1<<20; for(int i=0;i<x;i++)T[O+2*i]=1; int p=O+2*x+y,s=2,hi=p,lo=O; 
 for(ll n=0;n<maxn;n++){int*q=D[s][T[p]];if(q[0]<0)return true;T[p]=q[0];p+=q[1];s=q[2];if(p<4||p>(1<<22)-8){o.clear();return false;} if(p<lo)lo=p; if(p>hi){hi=p; if(s==2){int a=lo;while(!T[a])a++;int X=a;while(T[X]&&!T[X+1])X+=2;int z=X;while(z<hi&&!T[z])z++; if(z>=hi){o.push_back({(X-a)/2,hi-X}); if(o.size()>=maxe)return false;}}}}
 return false; }
int main(){ load("1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE"); vector<E> B={{1,0},{1,4}},b; ev(2,6,2000000000ll,1200,b); B.push_back({2,6}); for(auto&e:b)B.push_back(e); map<pair<int,int>,int> c; srand(5); int shown=0;
 for(int t=0;t<700;t++){ int q=3+rand()%4,j=q+2+rand()%4,u=2*(rand()%40)+1; ll x=((ll)u<<j)+4; if(x>4000)continue; int y=2*q;
  ll a=2,z=1,bb=x-5,cc=y/2+1; while(bb%2){a+=(bb-1)/2+1;z+=bb-1;bb=(z+3)/2;z=-1;cc--;} a+=bb/2+1;z+=bb+4;cc-=2;int J=-cc-0; cc+=2; J=-(cc); ll Y0=((1ll<<J)*(z-4))+1,X=a-(((1ll<<J)-1)*(z-4)+2*J+1)/2;
  vector<E> o; bool h=ev(x,y,600000000ll,1,o); if(!h&&o.empty()){c[{9,9}]++;continue;} int m=Y0%3,ok=-1; ll k=Y0/3; if(m==0){ok=0; for(ll i=k-2;i<=k+2;i++)if(i>=0&&i<(ll)B.size()&&!h&&o[0].x==X+B[i].x&&o[0].y==B[i].y)ok=10+(i-k);} else if(m==2)ok=h; else ok=h?100:101;
  if(m==1&&shown<6){shown++; printf("class 1: x %lld y %d wall %lld buffer %lld -> %s %lld %lld\n",x,y,X,Y0,h?"halt":"event",h?0:o[0].x,h?0:o[0].y);} c[{m,ok}]++; }
 for(auto&z:c)printf("buffer mod 3 = %d result %d: %d\n",z.first.first,z.first.second,z.second); }
