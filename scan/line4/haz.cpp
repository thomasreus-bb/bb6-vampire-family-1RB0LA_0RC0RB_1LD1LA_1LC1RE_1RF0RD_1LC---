// hazard: hits of each offset d around the halting line per unit of sum 1/N, random starts of size ~N0
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <thread>
#include <vector>
using namespace std; typedef int64_t ll; const int W=16;
struct R{uint64_t s;uint64_t n(){s+=0x9e3779b97f4a7c15ull;uint64_t z=s;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}};
int main(int c,char**v){ int mach=atoi(v[1]); ll N0=atoll(v[2]); double rounds=atof(v[3]); int T=4;
 vector<vector<double>> H(T,vector<double>(4*W+4)); vector<double> sum(T),sum2(T),gr(T);
 auto work=[&](int id){ R r{(uint64_t)(id*7919+mach*31+N0)}; auto&h=H[id]; double Rn=0; const int burn=80,len=600;
  while(Rn<rounds/T){ ll N=N0+r.n()%(N0/2); ll x,y,t=0,k=0; x=r.n()%N; y=N-x; 
   if(mach==1){x/=2;y=N-2*x;} if(mach==3)t=r.n()%2;
   for(int i=0;i<burn+len;i++){ ll d; bool hal=false; ll S;
    if(mach==0){ S=x+y; d=y-2*x+2; hal=(d==0||d==1); }
    else if(mach==1){ S=2*x+y; d=y-2*x-1; hal=d==0; }
    else if(mach==2){ S=x+2*k+y; d=x-3*y-1; hal=d==0; }
    else { S=x+y; d=y-x/3-(t?3:2); if(x%3!=1)d=999; hal=d==0; }
    if(i>=burn){ if(d>=-W&&d<=W)h[d+W+(mach==3&&t?2*W+1:0)]++; sum[id]+=1.0/S; Rn++; if(i==burn)gr[id]-=S; if(i==burn+len-1){gr[id]+=S;sum2[id]+=len-1;} }
    if(hal){ if(i>=burn){gr[id]+=S;sum2[id]+=i-burn;} break; }
    if(mach==0){ if(y>=2*x){ll Y=y-2*x+2;x=3*x+3;y=Y;} else {ll q=y/2; x=x-q-2; y=3*q+(y%2?8:5);} }
    else if(mach==1){ if(d==1){x=2*x+1;y=0;} else if(d==-2){y=4*x-2;x=2;} else if(d>0){ll Y=y-2*x-3;x=2*x+2;y=Y;} else {ll q=y/2; if(y%2){y=2*x-2*q-4;x=2*q+4;}else{y=2*x-2*q;x=2*q+2;}} }
    else if(mach==2){ // one side switch at a time
      ll q=x/3; if(q>=y){ x=x-3*y+1; y=2*(k+2*y)+2; k=0; } else { ll e=x%3,K=k+2*q; y-=q; x=e;
        if(y<3||K<3)break; if(e==1){x=2*K+4;} else x=2*K+2; k=1; y-=2; } }
    else { ll q=x/3,e=x%3; if(y<=q-1){ll X=x-3*y+1;y=4*y+2;x=X;} else if(y>=q+7){ if(t&&e==2){x=4*q+10;y=y-q-3;t=1;} else {
        static const int T0[2][3][3]={{{0,2,1},{0,7,4},{1,2,1}},{{0,5,1},{0,11,5},{0,0,0}}}; const int*g=T0[t][e]; x=4*q+g[1];y=y-q-g[2];t=g[0];} } else break; }
    if(x<0||y<0)break;
   }} };
 vector<thread> th; for(int i=0;i<T;i++)th.emplace_back(work,i); for(auto&t:th)t.join();
 double s=0,g=0,g2=0; for(int i=0;i<T;i++){s+=sum[i];g+=gr[i];g2+=sum2[i];}
 printf("mach %d N0 %.0e growth/round %.3f  sum1/N %.1f\n",mach,(double)N0,g/g2,s);
 int rows=mach==3?2:1; for(int z=0;z<rows;z++){ printf("  "); for(int d=-W;d<=W;d++){double a=0;for(int i=0;i<T;i++)a+=H[i][d+W+z*(2*W+1)]; printf("%s%d:%.3f",d==0?" [":" ",d,a/s); if(d==0)printf("]");} puts(""); } }
