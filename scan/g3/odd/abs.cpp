// abstract interpretation of the return map: word = first k digit classes + the set F of all windows of k+1 classes; exact on n<N.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <deque>
#include <unordered_map>
#include <unordered_set>
#include <chrono>
using namespace std; typedef uint64_t u; typedef uint32_t W;
int k,N,K; // digit code 4 bit: 0 = $, odd n:1..5, even n>=1: 6..9, t0: 10, t>=1: 11, f1: 12, f>=2: 13
// N<=4: odd class 0..N ; even 1..N; t: 0, >=1 ; f: 1, >=2
int cap(int n){return n<N?n:N;}
int mm(int m){return m<=K?m:(m&1?K+1:K+2);}
enum{O,E,T_,F_}; struct D{int t,n;}; 
int enc(int t,int n){ if(t==O)return 1+cap(n); if(t==E)return 5+cap(n); if(t==T_)return n?11:10; return n>1?13:12; }
void dec1(int c,vector<D>&r){ r.clear(); if(c<=5)r.push_back({O,c-1}); else if(c<=9)r.push_back({E,c-5}); else if(c==10)r.push_back({T_,0}); else if(c==11){for(int i=1;i<=N;i++)r.push_back({T_,i});} else if(c==12)r.push_back({F_,1}); else for(int i=2;i<=max(N,2);i++)r.push_back({F_,i}); }
W top; int hd(W w){return w>>(4*(k-1));} int ls(W w){return w&15;}
enum{kT,kN,kR,kP,kC,kW,kK,kG}; // T tails, N inc
u key(int t,int c,int m,int q,int n,W w){return (u)t<<60|(u)c<<56|(u)m<<48|(u)q<<44|(u)n<<40|w;}
struct Re{int q,n;W w;}; static u pk(Re a){return (u)a.q<<36|(u)a.n<<32|a.w;} static Re up(u x){return{(int)(x>>36),(int)(x>>32&15),(W)x};}
struct Co{int kind,p,c;int tgt;};
struct Key{u id;int par;vector<u> res;vector<Co> subs;unordered_set<u> has,hs;}; vector<Key*> T; unordered_map<u,int> ix; struct Ev{int key;int sub;u r;}; deque<Ev> q; vector<int> fresh_; deque<int> st;
int get(u id,int par){auto it=ix.find(id);if(it!=ix.end())return it->second;int i=T.size();Key*x=new Key;x->id=id;x->par=par;T.push_back(x);ix[id]=i;st.push_back(i);return i;}
void sub(int i,Co c){ u h=(u)c.kind<<56|(u)c.p<<48|(u)c.c<<44|(u)(uint32_t)c.tgt; Key*x=T[i]; if(!x->hs.insert(h).second)return; x->subs.push_back(c); int s=x->subs.size()-1; for(u r:x->res)q.push_back({i,s,r}); }
long nres=0; void emit(int i,Re a){ Key*x=T[i]; u p=pk(a); if(!x->has.insert(p).second)return; nres++; x->res.push_back(p); for(size_t s=0;s<x->subs.size();s++)q.push_back({i,(int)s,p}); }
long nwin=0; W pre(int d,W w){ W nw=(W)d<<(4*(k-1))|w>>4; if(hd(w)==0)nw=(W)d<<(4*(k-1)); int l=ls(w); if(ls(nw)!=0){ int i=get(key(kT,0,0,0,0,nw),-1); W t=(nw<<4&top)|l; size_t b=T[i]->res.size(); emit(i,{0,0,t}); nwin+=T[i]->res.size()-b; } return nw; }
W L(W w){return hd(w)==0?pre(enc(O,0),0):pre(enc(T_,0),w);}
int nbad=0; string wd(W w){string s;const char*nm[]={"$","1","3","5","7","9+","2","4","6","8","0","t1","f1","f2"};for(int i=k-1;i>=0;i--){int c=w>>(4*i)&15;s+=nm[c];s+=" ";if(!c)break;}return s;}
string ks(u id){char b[200];int t=id>>60;const char*n="TNRPCWKG";snprintf(b,200,"%c c%d m%d %c%d  %s",n[t],(int)(id>>56&15),(int)(id>>48&255),"BFI"[id>>44&15],(int)(id>>40&15),wd((W)id).c_str());return b;}
int maxbad=1; bool stop=false; void bad(const char*t,int i){ static unordered_set<string> S; if(!S.insert(string(t)+ks(T[i]->id)).second)return; if(++nbad<=maxbad){ printf("BAD %s at %s\n",t,ks(T[i]->id).c_str()); for(int z=0,j=T[i]->par;z<14&&j>=0;z++,j=T[j]->par)printf("    <- %s\n",ks(T[j]->id).c_str()); } if(nbad>=maxbad)stop=true; }
Re send(Re a){ if(a.q==0)return{0,cap(a.n+1),a.w}; if(a.q==1)return{2,a.n,a.w}; return{1,cap(a.n+1),L(a.w)}; }
vector<int> dm(int m){ if(m<=K)return{m-1}; if(m==K+1)return{K,K+2}; return{K+1}; }
enum{cRT,cRADD,cREMF,cRS,cSK,cAX,cSN,cWR,cPT,cPPUSH,cPN,cEM,cCK,cWL,cKR,cG1,cG2,cNT,cSKe};
void doK(int c,int m,Re a,int tgt){ // after Read in Back
 if(m>0){ Re b=send(a); for(int j:dm(m))sub(get(key(kW,c,j,b.q,b.n,b.w),tgt),{cEM,0,0,tgt}); } else if(a.q!=0)bad("back m=0 not B",tgt); else if(c)emit(tgt,a); else emit(tgt,{1,a.n,a.w}); }
void start(int i){ u id=T[i]->id; int t=id>>60,c=id>>56&15,m=id>>48&255,qq=id>>44&15,n=id>>40&15; W w=(W)id; int h=hd(w);
 switch(t){
 case kT: if(h==0)emit(i,{0,0,w}); else if(ls(w)==0)emit(i,{0,0,(w<<4)&top}); break;
 case kN: if(h==0)emit(i,{0,0,pre(enc(O,0),0)}); else sub(get(key(kT,0,0,0,0,w),i),{cNT,0,0,i}); break;
 case kR: if(h==0)emit(i,{0,0,pre(enc(O,0),0)}); else sub(get(key(kT,0,0,0,0,w),i),{cRT,0,0,i}); break;
 case kP: if(h>=1&&h<=5)sub(get(key(kT,0,0,0,0,w),i),{cPT,0,0,i}); else sub(get(key(kR,0,0,0,0,w),i),{cPN,0,0,i}); break;
 case kC: if(qq==0){ if(n==0)bad("cross B0",i); else if(n<N)emit(i,{0,0,pre(enc(O,n-1),w)}); else{emit(i,{0,0,pre(enc(O,N-1),w)});emit(i,{0,0,pre(enc(O,N),w)});} } else if(qq==1)sub(get(key(kN,0,0,0,0,w),i),{cSK,mm(2*n),0,i}); else emit(i,{0,cap(n+2),L(w)}); break;
 case kW: { Re a={qq,n,w}; if(m==0){ if(c){if(qq)bad("left end not B",i);else emit(i,a);} else emit(i,send(a)); } else for(int j:dm(m)){ if(qq==0&&n==0)sub(get(key(kK,c,j,0,0,w),i),{cEM,0,0,i}); else sub(get(key(kC,0,0,qq,n,w),i),{cWL,j,c,i}); } break; }
 case kK: sub(get(key(kR,0,0,0,0,w),i),{cKR,m,c,i}); break;
 case kG: sub(get(key(kN,0,0,0,0,w),i),{cG1,m,0,i}); break; } }
void run(Ev e){ Co c=T[e.key]->subs[e.sub]; Re a=up(e.r); int i=c.tgt; static vector<D> ds,ds2; u id=T[i]->id; W w=(W)id; vector<D> d1;
 switch(c.kind){
 case cNT: dec1(hd(w),d1); for(D d:d1)emit(i,{0,0,pre(d.t==E?enc(O,d.n):d.t==O?enc(E,d.n+1):d.t==T_?enc(F_,d.n+1):enc(T_,d.n),a.w)}); break;
 case cRT: dec1(hd(w),d1); for(D d:d1){ if(d.t==O)sub(get(key(kP,0,0,0,0,a.w),i),{cRADD,d.n,0,i}); else if(d.t==E)emit(i,{0,d.n,L(a.w)}); else if(d.t==F_)sub(get(key(kN,0,0,0,0,a.w),i),{cREMF,d.n,0,i}); else if(hd(a.w)==0)bad("single then blank",i); else { vector<D> d2; dec1(hd(a.w),d2); for(D x:d2){ int ty=x.t; sub(get(key(kT,0,0,0,0,a.w),i),{cRS,d.n<<4|ty<<2,x.n,i}); } } } break;
 case cREMF: emit(i,{0,cap(c.p),a.w}); break;
 case cRADD: if(a.q)bad("pass not B",i); else emit(i,{0,cap(a.n+c.p),a.w}); break;
 case cRS: { int n=c.p>>4,ty=c.p>>2&3,j=c.c; if(ty==O)sub(get(key(kN,0,0,0,0,a.w),i),{cSKe,mm(2*j),n,i}); else if(ty==E)sub(get(key(kN,0,0,0,0,a.w),i),{cSKe,mm(2*j-1),n,i}); else sub(get(key(kR,0,0,0,0,a.w),i),{cWR,mm(2*j+(ty==T_)),n,i}); break; }
 case cSKe: sub(get(key(kK,0,c.p,0,0,a.w),i),{cAX,c.c,0,i}); break;
 case cWR: sub(get(key(kW,0,c.p,a.q,a.n,a.w),i),{cAX,c.c,0,i}); break;
 case cAX: sub(get(key(kC,0,0,a.q,a.n,a.w),i),{cSN,c.p,0,i}); break;
 case cSN: { int n=c.p; for(int z=0;z<n;z++)a=send(a); emit(i,a); if(n>=N&&n>0){ unordered_set<u> S; while(S.insert(pk(a)).second){emit(i,a);a=send(a);} } break; }
 case cPT: { int n=hd(w)-1; sub(get(key(kP,0,0,0,0,a.w),i),{cPPUSH,n,0,i}); break; }
 case cPPUSH: if(a.q)bad("pass not B",i); else emit(i,{0,0,pre(enc(O,c.p+a.n),a.w)}); break;
 case cPN: { Re b=send(a); sub(get(key(kC,0,0,b.q,b.n,b.w),i),{cEM,0,0,i}); break; }
 case cEM: emit(i,a); break;
 case cSK: sub(get(key(kK,0,c.p,0,0,a.w),i),{cEM,0,0,i}); break;
 case cWL: sub(get(key(kW,c.c,c.p,a.q,a.n,a.w),i),{cEM,0,0,i}); break;
 case cKR: doK(c.c,c.p,a,i); break;
 case cG1: sub(get(key(kK,1,c.p,0,0,a.w),i),{cG2,0,0,i}); break;
 case cG2: get(key(kG,0,mm(1+2*a.n),0,0,a.w),i); break; } }
int main(int c,char**v){ k=atoi(v[1]);N=atoi(v[2]);K=2*N-2;top=k==8?0xffffffffu:((1u<<(4*k))-1); double lim=atof(v[3]); maxbad=atoi(v[4]);
 for(int f=5;f<c;f++){ FILE*g=fopen(v[f],"r"); long m; fscanf(g,"%ld",&m); vector<int> d; char b[64]; while(fscanf(g,"%63s",b)==1){ long x=atol(b+(b[0]=='s'||b[0]=='t')); int n=min(x/2,100L); d.push_back(b[0]=='s'?enc(T_,n):b[0]=='t'?enc(F_,n):x&1?enc(O,n):enc(E,n)); } fclose(g); W w=0; for(int i=d.size()-1;i>=0;i--)w=pre(d[i],w); get(key(kG,0,mm(min(m,(long)(100+(m&1)))),0,0,w),-1); printf("start %s m %ld word %s (%zu digits)\n",v[f],m,wd(w).c_str(),d.size()); }
 auto t0=chrono::steady_clock::now(); long n=0; double el=0; while(!stop){ if(!st.empty()){int i=st.front();st.pop_front();start(i);} else if(!q.empty()){Ev e=q.front();q.pop_front();run(e);} else break; if(!(++n&((1<<16)-1))){ el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); if(el>lim)break; if(!(n&((1<<24)-1)))printf("  events %ld keys %zu results %ld windows %ld queue %zu %.0fs\n",n,T.size(),nres,nwin,q.size(),el),fflush(stdout); } }
 el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); printf("k %d N %d: %s, bad %d, keys %zu results %ld windows %ld queue %zu %.1fs\n",k,N,(st.empty()&&q.empty()&&!nbad)?"CLOSED, never a bad case":(st.empty()&&q.empty())?"closed with bad cases":"not finished",nbad,T.size(),nres,nwin,q.size(),el); }
