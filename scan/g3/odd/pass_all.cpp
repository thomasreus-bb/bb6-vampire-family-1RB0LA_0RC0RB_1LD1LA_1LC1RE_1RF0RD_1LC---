#include <map>
// rounds of 1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE from left end to left end, after the solver of busycoq OddReturns.v (own C++ version), any start state
// edge(2+m, v): blank 1^(1+m) [head B on a 1] 1 1 v.   Words v: blank | odd(p,n,v) = packed odds, 1^(2n+1) 00 v | even(n,v) = 1^(2n) 00 v | single(b,n,v) = 1^(2n+b) 0 v
#include <cstdio>
#include <unistd.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <chrono>
#include <sys/resource.h>
#include <thread>
#include <pthread.h>
#include <sys/mman.h>
using namespace std; typedef long long ll;
struct Nd; static Nd*AR; struct P{ uint32_t i; inline operator Nd*()const; inline Nd*operator->()const; inline P&operator=(Nd*x); };
struct Nd{ uint32_t rc:28,k:4; uint32_t n; P a,b; }; P::operator Nd*()const{return i?AR+i:0;} Nd*P::operator->()const{return AR+i;} P&P::operator=(Nd*x){i=x?x-AR:0;return*this;}
static Nd*fl=0; static ll live=0,peak=0; static ll top_=1;
static Nd*mk(int k,ll n,Nd*a,Nd*b){ if(n<0||n>=(1LL<<32)){puts("n too large");exit(3);} Nd*x; if(fl){x=fl;fl=x->b;} else { if(top_>=(1LL<<32)-2){puts("nodes");exit(4);} x=AR+top_++; } x->rc=1;x->k=k;x->n=n;x->a=a;x->b=b; if(++live>peak)peak=live; return x; }
static inline Nd*up(Nd*x){if(x)x->rc++;return x;}
static void dn(Nd*x){ static vector<Nd*> st; size_t b0=st.size(); st.push_back(x); while(st.size()>b0){Nd*y=st.back();st.pop_back(); if(!y)continue; y->rc=y->rc-1; if(y->rc)continue; st.push_back(y->a);st.push_back(y->b); y->b=fl;fl=y;live--; } }
struct R{ Nd*p; R():p(0){} explicit R(Nd*q):p(q){} R(const R&o):p(up(o.p)){} R(R&&o):p(o.p){o.p=0;} R&operator=(R o){swap(p,o.p);return *this;} ~R(){if(p)dn(p);} Nd*rel(){Nd*q=p;p=0;return q;} };
static R node(int k,ll n,R a,R b){return R(mk(k,n,a.rel(),b.rel()));}
static R od(ll n,R v){return node(1,n,R(),move(v));}
static R push(R p,ll n,R v){ if(v.p&&v.p->k==1){ R a(up(v.p->a)),w(up(v.p->b)); ll m=v.p->n; return node(1,m,node(9,n,move(p),move(a)),move(w)); } return node(1,n,move(p),move(v)); }
static R unpack(R v){ if(!v.p||v.p->k!=1||!v.p->a)return v; // first odd digit of the block in front
  R l(up(v.p->a)); R t; ll n=v.p->n; R w(up(v.p->b)); // tree l, last digit n ; pull
  R a(up(l.p->a)),b(up(l.p->b)); ll x=l.p->n; while(a.p){ R a2(up(a.p->a)); ll y=a.p->n; R b2=node(9,x,R(up(a.p->b)),move(b)); b=move(b2); a=move(a2); x=y; }
  return od(x,node(1,n,move(b),move(w))); }
static bool fail=false; static const char*why="";
static R L(R v){ if(!v.p)return od(0,R()); return node(3,0,R(),move(v)); }
static R inc(R v){ v=unpack(move(v)); if(!v.p)return od(0,R()); ll n=v.p->n; R u(up(v.p->b)); switch(v.p->k){case 2:return push(R(),n,move(u));case 1:return node(2,n+1,R(),move(u));case 3:return node(4,n+1,R(),move(u));default:return node(3,n,R(),move(u));} }
enum{BB,FF,II}; struct Q{int q;ll n;R v;};
static Q send(Q a){ if(a.q==BB)return{BB,a.n+1,move(a.v)}; if(a.q==FF)return{II,a.n,move(a.v)}; return{FF,a.n+1,L(move(a.v))}; }
static Q sends(ll n,Q a){ if(a.q==BB){a.n+=n;return a;} while(n--)a=send(move(a)); return a; }

static Q bad(const char*w){ if(!fail){fail=true;why=w;} return{BB,0,R()}; }
struct Fr{uint32_t t,m; P p;}; static Fr*ST; static size_t sp=0,spk=0;
enum{fB,fBc,fW,fWc,fAX,fSN,fR1,fP1,fP0};
static inline void ps(int t,ll m,Nd*p=0){ if(m<0||m>=(1LL<<32)){puts("m too large");exit(3);} Fr&f=ST[sp++]; f.t=t;f.m=m;f.p=p; if(sp>spk)spk=sp; }
static Q fresh(bool c0,ll m0,R v0,int mode=0){ size_t base=sp; Q a; R v=mode?move(v0):inc(move(v0)); bool c=c0; ll m=m0; if(mode==1)goto PASS; if(!mode)ps(c?fBc:fB,m);
 READ: v=unpack(move(v)); if(!v.p){a={BB,0,od(0,R())};goto RET;} { ll n=v.p->n; R u(up(v.p->b)); int k=v.p->k; v=move(u); switch(k){
   case 1: ps(fR1,n); goto PASS; case 2: a={BB,n,L(move(v))}; goto RET; case 4: a={BB,n,inc(move(v))}; goto RET;
   default:{ v=unpack(move(v)); if(!v.p)return bad("single then blank"); ll j=v.p->n; R w(up(v.p->b)); int k2=v.p->k; v=move(w); ps(fAX,n);
     if(k2==1){ v=inc(move(v)); ps(fB,j*2); goto READ; } if(k2==2){ if(j==0)return bad("1000: halt"); v=inc(move(v)); ps(fB,j*2-1); goto READ; }
     ps(fW,k2==3?1+2*j:2*j); goto READ; } } }
 PASS: if(v.p&&v.p->k==1){ Nd*p=up(v.p->a); ps(fP1,v.p->n,p); R u(up(v.p->b)); v=move(u); goto PASS; } ps(fP0,0); goto READ;
 CROSS: if(a.q==BB){ if(a.n==0)return bad("cross B0"); a={BB,0,push(R(),a.n-1,move(a.v))}; goto RET; } if(a.q==FF){ v=inc(move(a.v)); ps(fB,a.n*2); goto READ; } a={BB,a.n+2,L(move(a.v))}; goto RET;
 WALK: if(m==0){ if(c){ if(a.q!=BB)return bad("left end not in B"); goto RET; } a=send(move(a)); goto RET; } m--; if(a.q==BB){ if(a.n==0){ v=move(a.v); ps(c?fBc:fB,m); goto READ; } a={BB,0,push(R(),a.n-1,move(a.v))}; goto WALK; } if(a.q==II){ a={BB,a.n+2,L(move(a.v))}; goto WALK; } ps(c?fWc:fW,m); goto CROSS;
 RET: if(sp==base)return a; { Fr f=ST[--sp]; switch(f.t){
   case fB: case fBc: c=f.t==fBc; if(f.m>0){ a=send(move(a)); m=f.m-1; goto WALK; } if(a.q!=BB)return bad("back: not B"); if(!c)a.q=FF; goto RET;
   case fW: case fWc: c=f.t==fWc; m=f.m; goto WALK;
   case fAX: ps(fSN,f.m); goto CROSS; case fSN: a=sends(f.m,move(a)); goto RET;
   case fR1: if(a.q!=BB)return bad("pass not B"); a.n+=f.m; goto RET;
   case fP1: if(a.q!=BB)return bad("pass not B"); a={BB,0,push(R((Nd*)f.p),a.n+f.m,move(a.v))}; goto RET;
   default: a=send(move(a)); goto CROSS; } } }
static void show(const R&v,int mx){ R w=v; string s; int c=0; while(w.p&&c<mx){ w=unpack(move(w)); ll n=w.p->n; char b[40]; switch(w.p->k){case 1:snprintf(b,40,"%lld ",2*n+1);break;case 2:snprintf(b,40,"%lld ",2*n);break;case 3:snprintf(b,40,n?"s%lld ":"0 ",2*n+1);break;default:snprintf(b,40,"t%lld ",2*n);} s+=b; w=R(up(w.p->b)); c++; } printf("%s%s\n",s.c_str(),w.p?"...":"."); }
static uint64_t sig(const R&v,int K,string*out){ R w=v; uint64_t h=1469598103934665603ull; bool on=false; int c=0,g=0; while(w.p&&c<K&&g<K+20){ w=unpack(move(w)); ll n=w.p->n; int k=w.p->k; g++; ll d=k==1?2*n+1:k==2?2*n:k==3?(n?1000000+n:0):2000000+n; if(on){h=(h^(uint64_t)(d+7))*1099511628211ull;h^=h>>29;c++; if(out){char b[32];snprintf(b,32,"%lld ",d);*out+=b;}} else if(k<3&&d>100)on=true; w=R(up(w.p->b)); } return on?h:0; }
#include <set>
static set<ll> DS; static void dump(ll r,ll m,const R&v){ char nm[64]; extern char S0x; snprintf(nm,64,"d_%c_%lld.txt",S0x,r); FILE*f=fopen(nm,"w"); fprintf(f,"%lld",m); R w=v; ll c=0; while(w.p&&c<3000000){ w=unpack(move(w)); ll n=w.p->n; int k=w.p->k; if(k==1)fprintf(f," %lld",2*n+1); else if(k==2)fprintf(f," %lld",2*n); else if(k==3)fprintf(f," s%lld",2*n+1); else fprintf(f," t%lld",2*n); w=R(up(w.p->b)); c++; } fprintf(f,"%s\n",w.p?" ...":""); fclose(f); }
static void front(const R&v,int K,vector<ll>&o){ o.clear(); R w=v; bool on=false; int g=0; while(w.p&&(int)o.size()<K&&g<K+30){ w=unpack(move(w)); ll n=w.p->n; int k=w.p->k; g++; ll d=k==1?2*n+1:k==2?2*n:k==3?(n?1000000000000LL+n:0):2000000000000LL+n; if(on)o.push_back(d); else if(k<3&&d>100)on=true; w=R(up(w.p->b)); } }
static volatile ll curR=0; char S0x; static char S0;static ll RR;static int MODE;


#include <functional>
static void*en(void*){ int LEN=atoi(getenv("LEN")); vector<pair<int,int>> al; string A=getenv("AL"); char*t=strtok(&A[0]," "); while(t){ int k=t[0]=='o'?1:t[0]=='e'?2:t[0]=='s'?3:4; al.push_back({k,atoi(t+1)}); t=strtok(0," "); } int B=al.size();
 auto mkw=[&](vector<int>&w){ R v; for(int i=w.size()-1;i>=0;i--){auto p=al[w[i]]; v=p.first==1?push(R(),p.second,move(v)):node(p.first,p.second,R(),move(v));} return v; };
 auto nm=[&](vector<int>&w){ string r; for(int x:w){ auto p=al[x]; char b[16]; if(p.first==1)snprintf(b,16,"%d ",2*p.second+1); else if(p.first==2)snprintf(b,16,"%d ",2*p.second); else snprintf(b,16,"%c%d ",p.first==3?'s':'t',p.first==3?2*p.second+1:2*p.second); r+=b;} return r; };
 // minimal bad words of Pass: no proper suffix bad, and bad for (almost) all continuations is not checked; print result class
 set<vector<int>> badw; map<string,ll> C;
 for(int L=1;L<=LEN;L++){ ll n=1;for(int i=0;i<L;i++)n*=B; ll nb=0,nm2=0; for(ll x=0;x<n;x++){ vector<int> w(L); ll y=x; for(int i=L-1;i>=0;i--){w[i]=y%B;y/=B;} if(al[w[L-1]].first!=1)continue; fail=false;why="";sp=0; Q a=fresh(false,0,mkw(w),1); bool b=fail||a.q!=BB; if(b){ nb++; vector<int> z(w.begin()+1,w.end()); bool mi=!badw.count(z); badw.insert(w); if(mi){ nm2++; if(nm2<=60)printf("  %-28s -> %s\n",nm(w).c_str(),fail?why:a.q==FF?"F":"I"); } } } printf("length %d: words %lld, pass not B or fail %lld, minimal %lld\n",L,n/B,nb,nm2); fflush(stdout); } _exit(0); return 0; }
static void*mainrun(void*){ const char*t="1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE"; int D[6][2][3]; for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*q=t+i*7+b*3;if(q[0]=='-')D[i][b][0]=-1;else{D[i][b][0]=q[0]-'0';D[i][b][1]=q[1]=='R'?1:-1;D[i][b][2]=q[2]-'A';}}
 R v; ll m=-1,n=0;
 if(S0=='W'){ FILE*g=fopen(getenv("WF"),"r"); fscanf(g,"%lld",&m); vector<string> d; char bb[64]; while(fscanf(g,"%63s",bb)==1)d.push_back(bb); fclose(g); for(int i=d.size()-1;i>=0;i--){ const char*z=d[i].c_str(); ll x=atoll(z+(z[0]=='s'||z[0]=='t')); if(z[0]=='s')v=node(3,x/2,R(),move(v)); else if(z[0]=='t')v=node(4,x/2,R(),move(v)); else if(x&1)v=push(R(),x/2,move(v)); else v=node(2,x/2,R(),move(v)); } } else {
vector<unsigned char> T(200000,0); int p=100000,s=S0-'A',lo=p,hi=p;  
 for(;n<100000000;n++){ if(s==1&&T[p]==1&&T[p+1]&&T[p+2]){ int q=p;while(T[q])q--; bool left=true; for(int z=lo;z<q;z++)if(T[z]){left=false;break;} if(left&&p-q>=2){ // edge: 1^(p-q) then B on p
      int a=p+3; vector<pair<int,int>> dg; bool ok=true; int e=hi; while(e>p&&!T[e])e--; if(e>p+2){ while(a<=e){ int k=0; while(T[a]){k++;a++;} int g=0; while(!T[a]&&a<=e){g++;a++;} if(a>e)g=2; if(g>2){ok=false;break;} dg.push_back({k,g}); if(k==0){ok=false;break;} } } 
      if(ok){ m=p-q-2; for(int i=dg.size()-1;i>=0;i--){ int k=dg[i].first,g=dg[i].second; if(g==2)v=k&1?push(R(),k/2,move(v)):node(2,k/2,R(),move(v)); else v=node(k&1?3:4,k/2,R(),move(v)); } break; } } }
   int*q=D[s][T[p]]; if(q[0]<0){printf("halt at %lld\n",n);return 0;} T[p]=q[0];p+=q[1];s=q[2]; if(p<lo)lo=p;if(p>hi)hi=p; if(lo<9||hi>199990){puts("no edge found");return 0;} }
  }
 printf("start %c: edge after %lld steps, m %lld, word ",S0,n,m); show(v,40);
 int hitn=0; vector<int> M; vector<uint64_t> G; auto t0=chrono::steady_clock::now(); ll nx=1LL<<60; for(ll r=0;r<RR;r++){ M.push_back((int)m); G.push_back(sig(v,60,0)); curR=r; if(DS.count(r))dump(r,m,v);
    if(m==0){} Q a=fresh(true,m,v); if(fail){printf("round %lld: no rule (%s), m %lld word ",r,why,m);show(v,60);break;} if(a.q!=BB){puts("not B");break;} m=1+2*a.n; v=move(a.v);
   if(r+1==nx){ // period of the m sequence at the end
     int N=M.size(),best=0; for(int per=5;per<N/4&&per<60000;per+=5){ bool ok=true; for(int z=1;z<=3*per+300;z++)if(!G[N-z]||G[N-z]!=G[N-z-per]){ok=false;break;} if(ok){best=per;break;} }
     printf("round %lld time %.1f s nodes %lld m %lld period %d | ",r+1,chrono::duration<double>(chrono::steady_clock::now()-t0).count(),live,m,best); {string o;sig(v,24,&o);puts(o.c_str());} fflush(stdout); if(best&&MODE==0&&++hitn>=6)break; nx=nx*5/4; } }
 if(MODE==1){FILE*f=fopen("m.txt","w");for(int x:M)fprintf(f,"%d\n",x);fclose(f);} return 0; }
static void*watch(void*){ for(int i=0;;i++){ sleep(S0x=='X'?1:60); long rs=0; {FILE*f=fopen("/proc/self/statm","r");long x;fscanf(f,"%ld %ld",&x,&rs);fclose(f);} if(S0x=='X'&&rs/256>1500){printf("MEM round %lld\n",(ll)curR);fflush(stdout);_exit(0);} fprintf(stderr,"%c min %d round %lld nodes %lld peak %lld stack %lld rss %ld MB arena %lld MB\n",S0x,i+1,(ll)curR,live,peak,(ll)spk,rs/256,top_*16>>20); } return 0; }
int main(int c,char**v){ ST=(Fr*)mmap(0,(size_t)64<<30,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0); if((void*)ST==MAP_FAILED){perror("st");return 1;} AR=(Nd*)mmap(0,(size_t)16<<32,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0); if((void*)AR==MAP_FAILED){perror("ar");return 1;} S0=v[1][0];RR=atoll(v[2]);MODE=c>3?atoi(v[3]):0; S0x=S0; for(int i=4;i<c;i++)DS.insert(atoll(v[i])); pthread_attr_t a;pthread_attr_init(&a);size_t SS=(size_t)32<<30; void*ms=mmap(0,SS,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0); if(ms==MAP_FAILED){perror("mmap");return 1;} pthread_attr_setstack(&a,ms,SS);pthread_t t; if(pthread_create(&t,&a,getenv("LEN")?en:mainrun,0)){puts("thread");return 1;} pthread_t w; pthread_create(&w,0,watch,0); pthread_join(t,0); return 0; }
