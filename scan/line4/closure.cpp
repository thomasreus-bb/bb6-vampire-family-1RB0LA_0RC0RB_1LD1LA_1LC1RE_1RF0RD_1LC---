// joint residues mod M: over-approximation of the orbit (size conditions dropped). Reports M where no halting residue is reachable.
#include <cstdio>
#include <vector>
#include <cstdlib>
using namespace std; typedef long long ll;
int M; vector<char> S; vector<int> st;
static inline int md(ll a){a%=M; return a<0?a+M:a;}
static void push(int t,ll x,ll y){int k=(t*M+md(x))*M+md(y); if(!S[k]){S[k]=1;st.push_back(k);}}
int main(int c,char**v){ int A=atoi(v[1]),B=atoi(v[2]);
 for(int mach=0;mach<4;mach++){ int found=0; double minfr=1; 
 for(M=A;M<=B;M++){ S.assign(2*M*M,0); st.clear(); bool halt=false; ll cnt=0;
  if(mach==0)push(0,4,11); if(mach==1)push(0,1,0); if(mach==2)push(0,4,2); /*9516: (m,b) after a left step or wall, k tagged*/ if(mach==3)push(0,3,5);
  while(!st.empty()){ int k=st.back(); st.pop_back(); cnt++; int t=k/M/M; ll x=k/M%M,y=k%M;
   if(mach==0){ if(md(y-2*x+2)==0||md(y-2*x+1)==0)halt=true; push(0,3*x+3,y-2*x+2);
     for(int l=0;l<2;l++){ll Y=y+l*(ll)M; ll h=Y/2; push(0,x-h-2,3*h+(Y%2?8:5));} if(M%2==0){} }
   if(mach==1){ if(md(y-2*x-1)==0)halt=true; push(0,2*x+2,y-2*x-3);
     if(md(y-2*x-2)==0)push(0,2*x+1,0); if(md(y-2*x+1)==0)push(0,2,4*x-2);
     for(int l=0;l<2;l++){ll Y=y+l*(ll)M,h=Y/2; if(Y%2)push(0,2*h+4,2*x-2*h-4); else push(0,2*h+2,2*x-2*h);} }
   if(mach==2){ // t=0: k=0 (after wall), t=1: k=1 (after left step)
     ll K=t; if(md(x-3*y-1)==0)halt=true;
     push(0,x-3*y+1,2*K+4*y+2);             // wall
     for(int l=0;l<3;l++){ll X=x+l*(ll)M,q=X/3,r=X%3; ll k2=K+2*q; // then left step, b-q>=2
        push(1,2*k2+(r==1?4:2),y-q-2); push(0,2*k2+(r==1?5:3),2);} }
   if(mach==3){ if(md(x-3*y+(t?8:5))==0)halt=true; push(t,x-3*y+1,4*y+2);
     static const int T[2][3][3]={{{0,2,1},{0,7,4},{1,2,1}},{{0,5,1},{0,11,5},{1,10,3}}};
     for(int l=0;l<3;l++){ll X=x+l*(ll)M,q=X/3,e=X%3; push(T[t][e][0],4*q+T[t][e][1],y-q-T[t][e][2]);} }
  }
  ll tot=(mach>=2?2:1)*(ll)M*M; double fr=(double)cnt/tot; if(fr<minfr)minfr=fr;
  if(!halt){printf("mach %d M=%d NO HALT RESIDUE reach %lld/%lld\n",mach,M,cnt,tot);found++;}
  if(M<=12)printf("  mach %d M=%d reach %.3f halt %d\n",mach,M,fr,halt);
 }
 printf("machine %d: M %d..%d, excluded %d, smallest reach %.4f\n",mach,A,B,found,minfr); fflush(stdout);} }
