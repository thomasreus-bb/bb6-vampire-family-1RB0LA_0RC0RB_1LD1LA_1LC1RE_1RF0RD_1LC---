// id 161169, backward search: from every possible restart (N, q, j >= q+2) with N <= HI back through passes with even p to an odd pass at N0.
// Pass: p = N-q-2 = 2^j u, T = u+q+2-j = 2^r w, next (N+2+r, (w+5)/2).
// Backward from (N,q): w = 2q-5, N' = N-2-r, T = 2^r w, M = N'-T. j = 0: M = 0 (T = N', the odd pass). j >= 1: u = (M-j)/(2^j-1) odd, q' = T-2+j-u >= 3.
// A node is a family N = Nc+Ns s, q = qc+qs s, 0 <= s < n.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
using namespace std; typedef int64_t ll; typedef __int128 LL; static ll HI,LO; static ll INV[64][1];
static mutex mu; struct C{uint64_t fam=0,sing=0,cand=0;int depth=0;};
static ll fl(LL a,LL b){ if(b<0){a=-a;b=-b;} LL q=a/b; if(a%b!=0&&a<0)q--; return (ll)q; }
static ll cl(LL a,LL b){ return -fl(-a,b); }
static ll eg(ll a,ll b,ll&x,ll&y){ if(!b){x=1;y=0;return a;} ll x1,y1,g=eg(b,a%b,x1,y1); x=y1;y=x1-a/b*y1; return g; }
struct Tg{ll q;int j;}; 
static void out(ll N0,ll Nstar,int d){ if(N0<LO)return; lock_guard<mutex> g(mu); printf("restart N0 %ld N %ld depth %d\n",N0,Nstar,d); }
static void single(C&c,ll N,ll q,ll Ns,int d){ c.sing++; if(d>c.depth)c.depth=d; ll w=2*q-5; for(int r=0;;r++){ ll T=w<<r,Np=N-2-r; if(T>Np||T<=0||(T>>r)!=w)break; ll M=Np-T; if(M==0){out(Np,Ns,d);break;}
  // u <= T+j-5, u = (M-j)/(2^j-1)
  int j=1; if(M>T){ j=64-__builtin_clzll((M-1)/(T+1)+1)-1; if(j<1)j=1; }
  for(;j<62;j++){ ll D=((ll)1<<j)-1; if(M-j<D)break; ll u=(M-j)/D; if(u*D!=M-j)continue; if(!(u&1))continue; ll q2=T-2+j-u; if(q2<3)continue; if(j>q2+1)continue; single(c,Np,q2,Ns,d+1); } } }
static void fam(C&c,ll Nc,ll Ns,ll qc,ll qs,ll n,ll Sc,ll Ss,int d){ // Sc+Ss s: the restart this family belongs to
 if(n<=0)return; if(n<=2){ for(ll s=0;s<n;s++)single(c,Nc+Ns*s,qc+qs*s,Sc+Ss*s,d); return; } c.fam++;
 LL wc=2*(LL)qc-5,ws=2*(LL)qs; 
 for(int r=0;r<62;r++){ LL Tc=wc<<r,Ts=ws<<r; LL Mc=(LL)Nc-2-r-Tc,Ms=(LL)Ns-Ts; // need M>=0
  // range of s with M >= 0
  LL lo=0,hi=(LL)n-1; if(Ms==0){ if(Mc<0){ if(ws>=0&&wc>0&&Mc<0){ if(ws==0)break; } continue; } } else if(Ms>0) lo=max(lo,(LL)cl(-Mc,Ms)); else hi=min(hi,(LL)fl(-Mc,Ms)); 
  if(lo>hi){ LL w0=min(wc,wc+ws*(n-1)); if((w0<<r)>(LL)HI)break; continue; }
  if(Ms!=0){ if(Mc%Ms==0){ LL s=-Mc/Ms; if(s>=0&&s<n)out((ll)(Nc+Ns*s-2-r),(ll)(Sc+Ss*s),d); } } else if(Mc==0)for(ll s=0;s<n;s++)out(Nc+Ns*s-2-r,Sc+Ss*s,d);
  for(int j=1;j<62;j++){ ll D=((ll)1<<j)-1; LL mc=Mc-j; LL mmax=max(mc+Ms*lo,mc+Ms*hi); if(mmax<D)break;
   // s = s0 + m s'
   ll m=1,s0=0; if(D>1){ ll a=(ll)((Ms%D+D)%D),b=(ll)(((-mc)%D+D)%D); ll x,y; ll g=eg(a?a:D,D,x,y); if(a==0){ if(b)continue; } else { if(b%g)continue; m=D/g; s0=(ll)((((LL)x*(b/g))%m+m)%m); } }
   LL uc=(mc+Ms*s0)/D,us=Ms*m/D; if(us&1){ if(!(uc&1)){s0+=m;} m*=2; if(m<=0)continue; uc=(mc+Ms*(LL)s0)/D;us=Ms*(LL)m/D; } else if(!(uc&1))continue;
   LL l=lo<=s0?0:cl(lo-s0,m),h=fl(hi-s0,m); if(l>h)continue;
   // u >= 1
   if(us>0)l=max(l,(LL)cl(1-uc,us)); else if(us<0)h=min(h,(LL)fl(1-uc,us)); else if(uc<1)continue; if(l>h)continue;
   LL Q0=Tc+Ts*s0-2+j-uc,Q1=Ts*m-us; int qm=max(3,j-1); if(Q1>0)l=max(l,(LL)cl(qm-Q0,Q1)); else if(Q1<0)h=min(h,(LL)fl(qm-Q0,Q1)); else if(Q0<qm)continue; if(l>h)continue;
   ll st=s0+(ll)l*m; fam(c,Nc-2-r+Ns*st,Ns*m,(ll)(Q0+Q1*l),(ll)Q1,(ll)(h-l+1),Sc+Ss*st,Ss*m,d+1); } } }
int main(int a,char**v){ LO=atoll(v[1]);HI=atoll(v[2]);int cut=a>3?atoi(v[3]):1; C c; auto t0=chrono::steady_clock::now();
 for(ll q=3;q<60;q++){ ll st=(ll)1<<(q+2); if(q+2+st>HI)break; ll n=(HI-q-2)/st; fam(c,q+2+st,st,q,0,n/cut,q+2+st,st,0); }
 double s=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); printf("backward up to %ld: families %.5g singles %.5g depth %d time %.2f s, %.1f ns per item\n",HI,(double)c.fam,(double)c.sing,c.depth,s,s*1e9/(c.fam+c.sing)); }
