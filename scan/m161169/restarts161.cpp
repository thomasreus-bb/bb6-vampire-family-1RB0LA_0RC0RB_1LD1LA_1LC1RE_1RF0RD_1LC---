// restarts161: complete list of the restarts of BB(6) holdout 161169 (1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE) up to the predicted halt.
//   g++ -O3 -std=c++17 -march=native -pthread -o restarts161 restarts161.cpp        (needs AVX-512, e.g. Intel 11th generation or Xeon)
//   ./restarts161 test            about 1 minute, must end with ALL OK
//   ./restarts161 bench           speed and expected total time on this computer
//   ./restarts161 run             the search; Ctrl-C stops, the same command continues.   -t 8 threads   -s 600 seconds between status lines
//   ./restarts161 run 0 4194304    only the parts 0 .. 4194303 of 16777216 (to share the work between computers)
// Pass (N, q) with p = N-q-2 = 2^j u, u odd: j > q+1 is a restart; else T = u+q+2-j = 2^r w, next (N+2+r, (w+5)/2). For odd p: T = N.
// So the passes behind an odd p depend on N0 = N alone. The program follows all N0 <= HI until the next odd p; N0 is split by its low digits only
// as far as the chain needs. It prints every restart (N, q, j) that any N0 leads to, and the largest jump N-N0 of a chain.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include <immintrin.h>
using namespace std; typedef int64_t ll; typedef uint64_t u64; typedef __m512i V;
#include <csignal>
#include <cstring>
#include <string>
#include <mutex>
#include <algorithm>
static ll LO=1000,HI; struct Rec{ll N0,N,q;int j;bool operator<(const Rec&o)const{return N0<o.N0;}bool operator==(const Rec&o)const{return N0==o.N0&&N==o.N&&q==o.q&&j==o.j;}};
static const int CAP=1<<16;
#define S1(x) _mm512_set1_epi64(x)
static inline V tz(V x){ return _mm512_popcnt_epi64(_mm512_andnot_si512(x,_mm512_sub_epi64(x,S1(1)))); }
struct Stk{ // a, N, V0, V1, b
 alignas(64) ll a[CAP],N[CAP],x[CAP],y[CAP],b[CAP]; int n=0;
 inline void push(__mmask8 m,V A,V Nn,V X,V Y,V B){ _mm512_storeu_si512(a+n,_mm512_maskz_compress_epi64(m,A));_mm512_storeu_si512(N+n,_mm512_maskz_compress_epi64(m,Nn));_mm512_storeu_si512(x+n,_mm512_maskz_compress_epi64(m,X));_mm512_storeu_si512(y+n,_mm512_maskz_compress_epi64(m,Y));_mm512_storeu_si512(b+n,_mm512_maskz_compress_epi64(m,B)); n+=__builtin_popcount(m); } };
struct SS{ alignas(64) ll a[CAP],N[CAP],T[CAP]; int n=0; inline void push(__mmask8 m,V A,V Nn,V X){ _mm512_storeu_si512(a+n,_mm512_maskz_compress_epi64(m,A));_mm512_storeu_si512(N+n,_mm512_maskz_compress_epi64(m,Nn));_mm512_storeu_si512(T+n,_mm512_maskz_compress_epi64(m,X)); n+=__builtin_popcount(m);} };
struct W{ Stk t,p; SS s; u64 nodes=0,singles=0,steps=0; V mg=_mm512_setzero_si512(); vector<Rec> rec; 
 inline void rek(ll a,ll N,ll q,int j){ if(a>=LO&&a<=HI)rec.push_back({a,N,q,j}); }
 // singles: one N0, T known
 void drain(int keep){ while(s.n>keep){ int k=min(8,s.n); __mmask8 al=(1u<<k)-1; s.n-=k; V a=_mm512_loadu_si512(s.a+s.n),N=_mm512_loadu_si512(s.N+s.n),T=_mm512_loadu_si512(s.T+s.n); singles+=k;
   while(al){ V r=tz(T); V q=_mm512_srli_epi64(_mm512_add_epi64(_mm512_srlv_epi64(T,r),S1(5)),1); N=_mm512_add_epi64(N,_mm512_add_epi64(r,S1(2))); V p=_mm512_sub_epi64(_mm512_sub_epi64(N,q),S1(2)); steps+=__builtin_popcount(al);
    mg=_mm512_mask_max_epi64(mg,al,mg,_mm512_sub_epi64(N,a));
    V j=tz(p); __mmask8 ev=_mm512_mask_cmpgt_epi64_mask(al,j,_mm512_setzero_si512()); ev=_mm512_mask_cmpgt_epi64_mask(ev,p,_mm512_setzero_si512());
    V q2=_mm512_add_epi64(q,S1(2)); __mmask8 re=_mm512_mask_cmpge_epi64_mask(ev,j,q2); if(__builtin_expect(re,0)){ alignas(64) ll A[8],M[8],Q[8],J[8]; _mm512_store_si512(A,a);_mm512_store_si512(M,N);_mm512_store_si512(Q,q);_mm512_store_si512(J,j); for(int i=0;i<8;i++)if(re>>i&1)rek(A[i],M[i],Q[i],J[i]); ev&=~re; }
    T=_mm512_sub_epi64(_mm512_add_epi64(_mm512_srlv_epi64(p,j),q2),j); al=ev;
    int fr=8-__builtin_popcount(al); if(fr>=1&&s.n>keep){ int g=min(fr,s.n); __mmask8 f=(__mmask8)~al; if(g<fr)f=(__mmask8)_pdep_u32((1u<<g)-1,f); s.n-=g; singles+=g; a=_mm512_mask_expandloadu_epi64(a,f,s.a+s.n);N=_mm512_mask_expandloadu_epi64(N,f,s.N+s.n);T=_mm512_mask_expandloadu_epi64(T,f,s.T+s.n); al|=f; } } } }
 inline __mmask8 load(Stk&k,V&a,V&N,V&x,V&y,V&b){ int c=min(8,k.n); k.n-=c; a=_mm512_loadu_si512(k.a+k.n);N=_mm512_loadu_si512(k.N+k.n);x=_mm512_loadu_si512(k.x+k.n);y=_mm512_loadu_si512(k.y+k.n);b=_mm512_loadu_si512(k.b+k.n); return (1u<<c)-1; }
 // value x + y t undetermined in the lanes nd: the child with valuation e goes on in place, the other one is pushed
 inline __mmask8 split(Stk&k,bool isT,__mmask8 al,__mmask8 nd,V&a,V&N,V&x,V&y,V&b,V e){ nodes+=__builtin_popcount(nd); V s=_mm512_sllv_epi64(S1(1),b); __mmask8 has=_mm512_mask_test_epi64_mask(nd,_mm512_srlv_epi64(x,e),S1(1)); // has: t even has valuation e
   V a1=_mm512_add_epi64(a,s),N1=_mm512_add_epi64(N,s),x1=_mm512_add_epi64(x,y); V b1=_mm512_add_epi64(b,S1(1)),y2=_mm512_add_epi64(y,y);
   V ua=_mm512_mask_mov_epi64(a,has,a1),uN=_mm512_mask_mov_epi64(N,has,N1),ux=_mm512_mask_mov_epi64(x,has,x1); // the undetermined child
   __mmask8 go=nd&~has; a=_mm512_mask_mov_epi64(a,go,a1);N=_mm512_mask_mov_epi64(N,go,N1);x=_mm512_mask_mov_epi64(x,go,x1); y=_mm512_mask_mov_epi64(y,nd,y2);b=_mm512_mask_mov_epi64(b,nd,b1);
   V H=S1(HI); __mmask8 in=_mm512_mask_cmple_epi64_mask(nd,ua,H); __mmask8 mul=_mm512_mask_cmple_epi64_mask(in,_mm512_add_epi64(ua,_mm512_sllv_epi64(S1(1),b1)),H);
   k.push(mul,ua,uN,ux,y2,b1); __mmask8 si=in&~mul; if(si){ if(isT)s_push(si,ua,uN,ux); else p1(si,ua,uN,ux); }
   return al&_mm512_cmple_epi64_mask(a,H); }
 inline void s_push(__mmask8 m,V a,V N,V T){ m=_mm512_mask_cmpgt_epi64_mask(m,T,_mm512_setzero_si512()); s.push(m,a,N,T); }
 // single with p known
 inline void p1(__mmask8 m,V a,V N,V p){ V j=tz(p); m=_mm512_mask_cmpgt_epi64_mask(m,j,_mm512_setzero_si512()); m=_mm512_mask_cmpgt_epi64_mask(m,p,_mm512_setzero_si512()); V q2=_mm512_sub_epi64(N,p); // q+2
   __mmask8 re=_mm512_mask_cmpge_epi64_mask(m,j,q2); if(__builtin_expect(re,0)){ alignas(64) ll A[8],M[8],Q[8],J[8]; _mm512_store_si512(A,a);_mm512_store_si512(M,N);_mm512_store_si512(Q,q2);_mm512_store_si512(J,j); for(int i=0;i<8;i++)if(re>>i&1)rek(A[i],M[i],Q[i]-2,J[i]); m&=~re; }
   s.push(m,a,N,_mm512_sub_epi64(_mm512_add_epi64(_mm512_srlv_epi64(p,j),q2),j)); }
 void run(){ const int LIM=CAP/2; while(t.n||p.n){ if(s.n>4096)drain(0);
   if(t.n>=8||(p.n<8&&t.n)){ V a,N,x,y,b; __mmask8 al=load(t,a,N,x,y,b); V r=tz(x),e=tz(y); __mmask8 nd=_mm512_mask_cmpge_epi64_mask(al,r,e); if(nd){ al=split(t,true,al,nd,a,N,x,y,b,e); r=_mm512_mask_mov_epi64(r,nd,e);} if(!al)continue;
     __mmask8 one=_mm512_mask_cmpgt_epi64_mask(al,_mm512_add_epi64(a,_mm512_sllv_epi64(S1(1),b)),S1(HI)); if(one){ s_push(one,a,N,x); al&=~one; if(!al)continue; }
     N=_mm512_add_epi64(N,_mm512_add_epi64(r,S1(2))); V q0=_mm512_srli_epi64(_mm512_add_epi64(_mm512_srlv_epi64(x,r),S1(5)),1),q1=_mm512_srli_epi64(_mm512_srlv_epi64(y,r),1);
     V p0=_mm512_sub_epi64(_mm512_sub_epi64(N,q0),S1(2)),pp=_mm512_sub_epi64(_mm512_sllv_epi64(S1(1),b),q1);
     // odd for all t: closed
     __mmask8 cl=_mm512_mask_test_epi64_mask(al,p0,S1(1))&_mm512_testn_epi64_mask(pp,S1(1)); p.push(al&~cl,a,N,p0,pp,b);
   } else { V a,N,x,y,b; __mmask8 al=load(p,a,N,x,y,b); V j=tz(x),e=tz(y); __mmask8 nd=_mm512_mask_cmpge_epi64_mask(al,j,e); if(nd){ al=split(p,false,al,nd,a,N,x,y,b,e); j=_mm512_mask_mov_epi64(j,nd,e);} al=_mm512_mask_cmpgt_epi64_mask(al,j,_mm512_setzero_si512()); if(!al)continue;
     __mmask8 one=_mm512_mask_cmpgt_epi64_mask(al,_mm512_add_epi64(a,_mm512_sllv_epi64(S1(1),b)),S1(HI)); if(one){ p1(one,a,N,x); al&=~one; if(!al)continue; }
     V q2=_mm512_sub_epi64(N,x),q1=_mm512_sub_epi64(_mm512_sllv_epi64(S1(1),b),y); __mmask8 sm=_mm512_mask_cmplt_epi64_mask(al,q2,S1(66));
     if(__builtin_expect(sm,0)){ alignas(64) ll A[8],M[8],Q[8],J[8],Q1[8],B[8]; _mm512_store_si512(A,a);_mm512_store_si512(M,N);_mm512_store_si512(Q,q2);_mm512_store_si512(J,j);_mm512_store_si512(Q1,q1);_mm512_store_si512(B,b); for(int i=0;i<8;i++)if(sm>>i&1)for(ll z=0;Q[i]+Q1[i]*z<=J[i]&&A[i]+(z<<B[i])<=HI;z++)rek(A[i]+(z<<B[i]),M[i]+(z<<B[i]),Q[i]-2+Q1[i]*z,J[i]); }
     t.push(al,a,N,_mm512_sub_epi64(_mm512_add_epi64(_mm512_srlv_epi64(x,j),q2),j),_mm512_add_epi64(_mm512_srlv_epi64(y,j),q1),b); }
   if(t.n>LIM||p.n>LIM){fprintf(stderr,"stack\n");exit(1);} } }
 void add(ll a,int b){ if(a>HI)return; if(a+((ll)1<<b)>HI){ s.a[s.n]=s.N[s.n]=s.T[s.n]=a; s.n++; } else { t.a[t.n]=t.N[t.n]=t.x[t.n]=a;t.y[t.n]=(ll)1<<b;t.b[t.n]=b;t.n++; } }
 void addzero(int B){ add((ll)1<<B,B+1); for(int b=B+1;b<62&&((ll)1<<b)<=HI;b++)add((ll)1<<b,b+1); } };

static const ll TARGET=2270368501379637189ll; static const int B=24; static const ll PARTS=1ll<<B;
static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static ll cls(ll z,int b){return (ll)(((unsigned __int128)z*0x9E3779B1ull)&((1ull<<b)-1));}
struct Res{u64 nodes=0,singles=0;ll mg=0;vector<Rec> rec;};
static void part(W&w,ll z,int b,Res&r){ u64 n0=w.nodes,s0=w.singles; w.rec.clear(); ll a=cls(z,b); if(a==0)w.addzero(b); else w.add(a,b); w.run(); w.drain(0); r.nodes+=w.nodes-n0; r.singles+=w.singles-s0; r.mg=max(r.mg,(ll)_mm512_reduce_max_epi64(w.mg)); r.rec.insert(r.rec.end(),w.rec.begin(),w.rec.end()); }
static Res all(ll hi,int b,int th){ HI=hi; atomic<ll> nx{0}; mutex m; Res R; vector<thread> T; for(int i=0;i<th;i++)T.emplace_back([&]{ W*w=new W(); Res r; for(;;){ll z=nx.fetch_add(1);if(z>=(1ll<<b))break;part(*w,z,b,r);} lock_guard<mutex> g(m); R.nodes+=r.nodes;R.singles+=r.singles;R.mg=max(R.mg,r.mg);R.rec.insert(R.rec.end(),r.rec.begin(),r.rec.end()); delete w;}); for(auto&t:T)t.join(); sort(R.rec.begin(),R.rec.end()); return R; }
static Res brute(ll lo,ll hi){ Res R; for(ll N0=max(lo,LO);N0<=hi;N0++){ ll T=N0,N=N0; for(;;){int r=__builtin_ctzll(T);ll q=((T>>r)+5)/2;N+=2+r;R.mg=max(R.mg,N-N0);ll p=N-q-2;if((p&1)||p<=0)break;int j=__builtin_ctzll(p);if(j>q+1){R.rec.push_back({N0,N,q,j});break;}T=(p>>j)+q+2-j;} } return R; }
static bool test(int th){ bool ok=true; auto rep=[&](const char*n,bool k){printf("  %-70s %s\n",n,k?"ok":"FAILED");fflush(stdout);ok&=k;};
 { Res a=all(1ll<<28,12,th),b=brute(1,1ll<<28); rep("all N0 up to 2^28 one by one: same restarts, same largest jump",a.rec==b.rec&&a.mg==b.mg&&a.rec.size()==5); }
 { Res a=all(1ll<<34,10,th),b=all(1ll<<34,14,th); rep("other division into parts up to 2^34: same restarts, same counts",a.rec==b.rec&&a.mg==b.mg); }
 { Res a=all(1099511627776ll,14,th); bool k=false; for(auto&r:a.rec)k|=r.N==2497093&&r.q==3&&r.j==6; rep("up to 2^40: 10 restarts, among them N = 2497093",k&&a.rec.size()==10&&a.mg==123); }
 { // high range: parts that contain the known restarts, with the full HI
   HI=TARGET; W*w=new W(); bool k1=false,k2=false; for(ll N:{(ll)164917633293320ll,(ll)TARGET}){ for(ll N0=N-300;N0<N;N0++){ Res o=brute(N0,N0); if(o.rec.empty()||o.rec[0].N!=N)continue; // find a part b bits deep around this N0
      int b=36; ll a=N0&((1ll<<b)-1); w->rec.clear(); w->add(a,b); w->run(); w->drain(0); for(auto&r:w->rec)if(r.N0==N0&&r.N==N){ if(N==TARGET)k2=true; else k1=true; } } } rep("the published restarts at 1.649e14 and 2.270e18 are found",k1&&k2); delete w; }
 { // single rounds against the tables in the high range
   HI=TARGET; W*w=new W(); u64 s=88172645463325252ull; bool k=true; for(int t=0;t<200;t++){ s^=s<<13;s^=s>>7;s^=s<<17; ll a=(ll)(s&((1ll<<46)-1)); w->rec.clear(); w->mg=_mm512_setzero_si512(); w->add(a,46); w->run(); w->drain(0); ll g=0; vector<Rec> v; for(ll N0=a;N0<=HI;N0+=1ll<<46){Res o=brute(N0,N0);g=max(g,o.mg);v.insert(v.end(),o.rec.begin(),o.rec.end());} sort(v.begin(),v.end());sort(w->rec.begin(),w->rec.end()); ll gw=(ll)_mm512_reduce_max_epi64(w->mg); if(!(v==w->rec)||gw>g||(g>70&&gw!=g))k=false; } rep("200 random classes mod 2^46 up to 2.27e18 = one by one",k); delete w; }
 puts(ok?"ALL OK":"ERROR - do not use"); return ok; }
static atomic<bool> stop_{false}; static void onsig(int){stop_=true;}
int main(int c,char**v){ int th=thread::hardware_concurrency(); double ev=600; vector<string> w; for(int i=1;i<c;i++){string s=v[i]; if(s=="-t")th=atoi(v[++i]); else if(s=="-s")ev=atof(v[++i]); else w.push_back(s);} string cmd=w.empty()?"":w[0];
 if(cmd=="test")return test(th)?0:1;
 HI=TARGET;
 if(cmd=="bench"){ atomic<ll> nx{1}; double t=now(); atomic<ll> n{0}; vector<thread> T; for(int i=0;i<th;i++)T.emplace_back([&]{W*w=new W();Res r;while(now()-t<30){ll z=nx.fetch_add(1);if(!w)break; ll a=cls(z,26); w->add(a,26); w->run(); w->drain(0); n++;}}); for(auto&x:T)x.join(); double d=now()-t; printf("%d threads: %.0f parts of 2^26 in %.0f s, whole search about %.1f days\n",th,(double)n,d,d/n*(1ll<<26)/86400); return 0; }
 if(cmd!="run"){puts("use: restarts161 test | bench | run [from to]   [-t threads] [-s seconds]");return 1;}
 ll from=w.size()>2?atoll(w[1].c_str()):0,to=w.size()>2?atoll(w[2].c_str()):PARTS; if(from<0||to>PARTS||from>=to){puts("bad range");return 1;}
 char fn[80],ft[80]; snprintf(fn,80,"restarts161_%lld_%lld.ckpt",(long long)from,(long long)to); snprintf(ft,80,"%s.tmp",fn); vector<char> done(to-from,0); Res R; double sec=0; mutex m;
 if(FILE*f=fopen(fn,"r")){ unsigned long long n,s,h; long long g; int k; if(fscanf(f,"%llu %llu %lld %lf %d",&n,&s,&g,&sec,&k)!=5){puts("checkpoint damaged");return 1;} R.nodes=n;R.singles=s;R.mg=g; for(int i=0;i<k;i++){long long a,b,q;int j;if(fscanf(f,"%lld %lld %lld %d",&a,&b,&q,&j)!=4){puts("checkpoint damaged");return 1;}R.rec.push_back({a,b,q,j});} vector<char> bits((to-from+3)/4+2); fscanf(f,"%*1[\n]"); if(fscanf(f,"%s",bits.data())!=1||strlen(bits.data())!=(size_t)((to-from+3)/4)){puts("checkpoint damaged");return 1;} for(ll i=0;i<to-from;i++){char ch=bits[i/4];int x=ch<='9'?ch-'0':ch-'a'+10;done[i]=x>>(i%4)&1;} fclose(f);(void)h; }
 auto save=[&]{ FILE*f=fopen(ft,"w"); if(!f){perror(ft);return;} fprintf(f,"%llu %llu %lld %.1f %zu\n",(unsigned long long)R.nodes,(unsigned long long)R.singles,(long long)R.mg,sec,R.rec.size()); for(auto&r:R.rec)fprintf(f,"%lld %lld %lld %d\n",(long long)r.N0,(long long)r.N,(long long)r.q,r.j); for(ll i=0;i<to-from;i+=4){int x=0;for(int z=0;z<4&&i+z<to-from;z++)x|=done[i+z]<<z;fputc("0123456789abcdef"[x],f);} fputc('\n',f); fclose(f); rename(ft,fn); };
 signal(SIGINT,onsig);signal(SIGTERM,onsig); for(auto&r:R.rec)printf("restart: N0 %lld N %lld q %lld j %d\n",(long long)r.N0,(long long)r.N,(long long)r.q,r.j); atomic<ll> nx{0}; atomic<bool> bad{false}; double t0=now(),s0=sec; ll d0=0; for(char x:done)d0+=x; atomic<ll> nd{d0}; vector<thread> T; atomic<int> live{th};
 for(int i=0;i<th;i++)T.emplace_back([&]{ W*w=new W(); while(!stop_&&!bad){ ll z; do z=nx.fetch_add(1); while(z<to-from&&done[z]); if(z>=to-from)break; Res r; part(*w,from+z,B,r); if(z%5000==7){ Res r2; part(*w,from+z,B,r2); if(r2.nodes!=r.nodes||!(r2.rec==r.rec))bad=true; }
    lock_guard<mutex> g(m); R.nodes+=r.nodes;R.singles+=r.singles;R.mg=max(R.mg,r.mg); for(auto&e:r.rec){R.rec.push_back(e);printf("restart: N0 %lld N %lld q %lld j %d\n",(long long)e.N0,(long long)e.N,(long long)e.q,e.j);} done[z]=1;nd++; } live--; });
 double tl=t0; while(live>0){ this_thread::sleep_for(chrono::milliseconds(200)); double t=now(); if(t-tl>=ev||live==0){ lock_guard<mutex> g(m); sec=s0+t-t0; save(); double fr=(double)nd/(to-from); double rate=(nd-d0)/(t-t0); printf("parts %lld of %lld (%.3f %%)  nodes %.4e  restarts %zu  largest jump %lld  time %.2f h  about %.1f h left\n",(long long)nd,(long long)(to-from),100*fr,(double)R.nodes,R.rec.size(),(long long)R.mg,sec/3600,rate>0?(to-from-nd)/rate/3600:0.0); fflush(stdout); tl=t; } }
 for(auto&x:T)x.join(); sec=s0+now()-t0; save(); if(bad){puts("a repeated part gave a DIFFERENT result - hardware problem? stopped");return 1;} if(nd==to-from)printf("COMPLETE: parts %lld..%lld, nodes %llu, %zu restarts, largest jump %lld. Keep %s\n",(long long)from,(long long)to-1,(unsigned long long)R.nodes,R.rec.size(),(long long)R.mg,fn); else printf("stopped and saved: %lld of %lld parts\n",(long long)nd,(long long)(to-from)); return 0; }
