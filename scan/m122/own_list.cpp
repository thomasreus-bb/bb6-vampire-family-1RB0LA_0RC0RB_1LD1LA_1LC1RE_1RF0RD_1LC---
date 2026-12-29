// own version of the small list of no. 122 incl. first blocks; writes the blocks at the first-block end of visit AT:  own_list AT > file   (label high low as before)
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstdint>
typedef __int128 I; typedef long long ll; const I INF=((I)1)<<126;
struct B{I d,p;ll w;};            // d: time of death, p: prefix minimum, w: width of the digit on its right
int main(int c,char**v){ ll AT=atoll(v[1]); ll w0=3; std::vector<B> b; size_t h=0; ll u0[]={192,448,88,112,32},e0[]={1,2,2,1,0}; for(int i=0;i<5;i++)b.push_back({u0[i],0,e0[i]});
 ll N=192,lead=-1,ux=0; bool birth=false; I wait=0; // waiting block: remaining u in wait
 auto fix=[&](size_t i){ for(;i<b.size();i++){ I q=i>h?b[i-1].p:INF; b[i].p=b[i].d<q?b[i].d:q; } }; fix(0);
 for(ll t=1;t<=AT;t++){ if(lead<0)N--; else lead--; ux++; if(birth){ b.push_back({(I)t+ux,0,0}); ux=0; fix(b.size()-1);} birth=!birth;
  if(lead==0){ N=3*(ll)wait-(3*w0+1)/2; lead=-1; w0=b[h].w; h++; fix(h); fprintf(stderr,"visit %lld next first block 4*%lld\n",t,N); if(N<=0)return 1; }
  if(b.size()>h&&b.back().p<=t){ size_t lo=h,hi=b.size()-1; while(lo<hi){size_t m=(lo+hi)/2; if(b[m].p<=t)hi=m; else lo=m+1;} size_t j=lo,st=lo; int z=0; for(size_t i=lo;i<b.size();i++){ B x=b[i]; if(x.d==t){z++; if(j>h)b[j-1].w+=x.w+1; else w0+=x.w+1; continue;} if(x.d<INF){ if(((x.d-t)>>(120-2*z))>0){fprintf(stderr,"too large\n");return 1;} x.d=((x.d-t)<<(2*z))+t;} b[j++]=x; } b.resize(j); ux<<=2*z; fix(st); }
  if(lead<0&&N==0){ fprintf(stderr,"visit %lld first end, width %lld, blocks %zu\n",t,w0,b.size()-h);
   if(t==AT){ ll l=w0+1; for(size_t i=h;i<b.size();i++){ I u=b[i].d-t; printf("%lld %lld %lld\n",l,(ll)(u>>60),(ll)(u&((((I)1)<<60)-1))); l+=b[i].w+1; } return 0; }
   if(w0%2==0)return 2; lead=2*w0+1; ux*=4; wait=b[h].d-t; b[h].d=INF; for(size_t i=h+1;i<b.size();i++) b[i].d=((b[i].d-t)<<2)+t; fix(h); } } }
