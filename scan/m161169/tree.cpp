// id 161169: all chains of passes that start behind a pass with odd p at N0 in [LO, HI], followed until the next odd p.
// Prints every restart met (N, q, j) and the longest chain. N0 is split by its low bits only as far as the chain needs.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
using namespace std; typedef uint64_t u64; typedef int64_t ll;
static ll LO,HI; static mutex mu;
struct Rec{ll N0,N,q;int j;};
struct Ctx{u64 nodes=0,singles=0,steps=0;int maxk=0;ll maxkN0=0;int maxg=0;vector<Rec> rec;};
static inline int v2(u64 x){return __builtin_ctzll(x);}
// one N0, T known
static inline void single(Ctx&c,ll N0,ll N,ll T,int k){ c.singles++; for(;;){ int r=v2(T); ll q=((T>>r)+5)>>1; N+=2+r; k++; c.steps++; ll p=N-q-2; if(p&1)break; if(p<=0)break; int j=v2(p); if(__builtin_expect(j>q+1,0)){ if(N0>=LO)c.rec.push_back({N0,N,q,j}); break; } T=(p>>j)+q+2-j; }
 if(k>c.maxk){c.maxk=k;c.maxkN0=N0;} if(N-N0>c.maxg)c.maxg=N-N0; }
// N0 = a + 2^b t. state T: T = T0 + T1 t, N = N + 2^b t
static void atT(Ctx&c,ll a,int b,ll N,ll T0,ll T1,int k);
static void atP(Ctx&c,ll a,int b,ll N,ll q0,ll q1,int k){ // p = N-q-2
 for(;;){ ll p0=N-q0-2,p1=((ll)1<<b)-q1; if(p0&1){ if(!(p1&1))return; } // odd for all t
  int e=v2(p1); if(p0!=0&&v2(p0)<e){ int j=v2(p0); // j fixed
    if(__builtin_expect(q0<62,0)){ for(ll t=0;q0+q1*t+1<j&&a+(t<<b)<=HI;t++) if(a+(t<<b)>=LO)c.rec.push_back({a+(t<<b),N+(t<<b),q0+q1*t,j}); }
    atT(c,a,b,N,(p0>>j)+q0+2-j,(p1>>j)+q1,k); return; }
  // split
  c.nodes++; ll s=(ll)1<<b; b++; if(a+s<=HI){ // child t odd
     ll a2=a+s; if(a2+((ll)1<<b)>HI){ // single
        ll N2=N+s,q2=q0+q1; ll p=N2-q2-2; if(!(p&1)&&p>0){int j=v2(p); if(j>q2+1){if(a2>=LO)c.rec.push_back({a2,N2,q2,j});} else single(c,a2,N2,(p>>j)+q2+2-j,k);} }
     else atP(c,a2,b,N+s,q0+q1,2*q1,k); }
  if(a+((ll)1<<b)>HI){ ll p=N-q0-2; if(!(p&1)&&p>0){int j=v2(p); if(j>q0+1){if(a>=LO)c.rec.push_back({a,N,q0,j});} else single(c,a,N,(p>>j)+q0+2-j,k);} return; }
  q1*=2; } }
static void atT(Ctx&c,ll a,int b,ll N,ll T0,ll T1,int k){
 for(;;){ int e=v2(T1); if(T0!=0&&v2(T0)<e){ int r=v2(T0); atP(c,a,b,N+2+r,((T0>>r)+5)>>1,(T1>>r)>>1,k+1); return; }
  c.nodes++; ll s=(ll)1<<b; b++; if(a+s<=HI){ if(a+s+((ll)1<<b)>HI)single(c,a+s,N+s,T0+T1,k); else atT(c,a+s,b,N+s,T0+T1,2*T1,k); }
  if(a+((ll)1<<b)>HI){ if(T0>0)single(c,a,N,T0,k); return; }
  T1*=2; } }
int main(int c,char**v){ LO=atoll(v[1]);HI=atoll(v[2]);int B=atoi(v[3]);int th=atoi(v[4]); ll part=c>5?atoll(v[5]):(1ll<<B); // classes N0 mod 2^B; only the first `part` of them (timing)
 atomic<ll> next{0}; vector<Ctx> C(th); auto t0=chrono::steady_clock::now(); vector<thread> T;
 for(int i=0;i<th;i++)T.emplace_back([&,i]{ Ctx&x=C[i]; for(;;){ ll a0=next.fetch_add(64); if(a0>=part)break; for(ll z=a0;z<a0+64&&z<part;z++){ ll a=(ll)(((unsigned __int128)z*0x9E3779B1ull)&((1ull<<B)-1)); // spread
    if(a==0){ atT(x,(ll)1<<B,B+1,(ll)1<<B,(ll)1<<B,(ll)1<<(B+1),0); for(int b=B+1;((ll)1<<b)<=HI;b++) atT(x,(ll)1<<b,b+1,(ll)1<<b,(ll)1<<b,(ll)1<<(b+1),0); }
    else atT(x,a,B,a,a,(ll)1<<B,0); } } });
 for(auto&t:T)t.join(); double s=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); Ctx S; for(auto&x:C){S.nodes+=x.nodes;S.singles+=x.singles;S.steps+=x.steps;if(x.maxk>S.maxk){S.maxk=x.maxk;S.maxkN0=x.maxkN0;}S.maxg=max(S.maxg,x.maxg);S.rec.insert(S.rec.end(),x.rec.begin(),x.rec.end());}
 printf("N0 %lld..%lld part %.3g: nodes %.4g singles %.4g steps %.4g longest chain %d (N0 %lld, +%d) time %.1f s, %.2f ns per node and thread\n",LO,HI,(double)part/(1ll<<B),(double)S.nodes,(double)S.singles,(double)S.steps,S.maxk,S.maxkN0,S.maxg,s,s*1e9*th/(S.nodes+1));
 for(auto&r:S.rec)printf("restart N0 %lld N %lld q %lld j %d\n",r.N0,r.N,r.q,r.j); }
