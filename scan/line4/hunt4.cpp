// hunt4: search for the halt of four BB(6) holdouts that halt on one line: 9516, 12891, 97525, 151878.
//   g++ -O3 -std=c++17 -march=native -pthread -o hunt4 hunt4.cpp
//   ./hunt4 test | ./hunt4 bench | ./hunt4 all | ./hunt4 12891 151878 ...      Ctrl-C stops, the same command continues
// State of every machine: tag t, one block length P, total length N. One round is one of two affine maps; which one depends on P/N.
//   9516   C(m,k,b) = 1^m (10)^k C> 1^b          P = m, N = m+b, t = k (0 or 1)     halt: m = 3b+1
//   12891  P(x,0,c) = 1111 0^x F> 0 1^c 011      P = x, N = x+c                    halt: c = 2x-2 or 2x-1
//   97525  1^a A> 10 1^r, or with 1110 in front  P = a, N = a+r, t = 1 with 1110   halt: a = 3r-5 (t=0), a = 3r-8 (t=1)
//   151878 B(x,y) = 1^2x F> 1^y                  P = y, N = 2x+y, t = parities     halt: y = 2x+1
// Fast part: the leading digits of P/N give a word of rounds, one remainder mod beta^g gives all roundings of the word.
// Close to the branch point (only there a halt is possible) single exact rounds are made.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <csignal>
using namespace std;
typedef int64_t ll; typedef uint64_t ull; typedef __int128 LL; typedef unsigned __int128 ULL;
static ll md(LL a,ll m){ll r=(ll)(a%m);return r<0?r+m:r;}
struct St{int t;ll P,N;bool operator==(const St&o)const{return t==o.t&&P==o.P&&N==o.N;}};
static const int ID[4]={9516,12891,97525,151878};
static const ll FARD=1000000000;
static const ll DW=1000; // distances to the halting line up to this are counted
// ---------- exact single rounds. return 1 ok, 0 halt. walls: +1 for a wall of 9516 -----------------
struct Fr{int f;bool c;ll l,j,r;};              // frames of 97525: f 0 z, 1 y, 2 w, 3 u; c = with 1110 in front
static bool frame(Fr&s){ ll l=s.l,j=s.j,r=s.r; auto S=[&](int f,bool c,ll a,ll b,ll d){s=Fr{f,c,a,b,d};return true;};
 if(!s.c)switch(s.f){
 case 0: if(r==0){ if(j==0)return l==0?S(2,0,0,0,4):S(1,0,l-1,0,2); return S(3,0,l,j-1,2);}
  if(l==0)return S(2,0,0,j,r);
  if(l==1){ if(j==0)return S(2,0,0,0,r+2);
   if(j==1){ if(r==1)return false; if(r==2)return S(1,1,1,0,1); if(r==3)return S(3,1,2,0,2); return S(1,1,3,0,r-3);}
   if(j==2){ if(r==1)return S(0,1,4,0,0); if(r==2)return S(1,1,2,0,2); return S(3,1,3,0,r-2);}
   return S(2,1,4,j-3,r);}
  return S(1,0,l-2,j,r);
 case 1: if(l==0){ if(r==0)return j==0?S(2,0,0,0,4):S(3,0,0,j-1,2); if(r==1)return S(3,0,0,j,2); return S(0,0,0,j+1,r-1);}
  if(r==0)return S(3,0,l-1,j,2); if(r==1)return S(3,0,l-1,j+1,2); return S(0,0,l-1,j+2,r-1);
 case 2: if(j==0){ if(r==0)return l==0?S(2,0,0,0,4):S(1,0,l-1,0,2); if(r==1)return false; if(r==2)return S(1,0,l+1,0,1); if(r==3)return S(3,0,l+2,0,2); return S(1,0,l+3,0,r-3);}
  if(j==1){ if(r==0)return false; if(r==1)return S(0,0,l+4,0,0); if(r==2)return S(1,0,l+2,0,2); return S(3,0,l+3,0,r-2);}
  if(r==0)return j==2?S(0,0,l+4,0,0):S(2,0,l+4,j-3,1);
  return S(2,0,l+4,j-2,r);
 default: if(j==0)return l==0?S(2,0,0,0,r+4):S(1,0,l-1,0,r+2); return S(3,0,l,j-1,r+2);}
 switch(s.f){
 case 0: if(l==0){ if(r==0)return S(3,0,2,j,2); return S(1,0,0,j+1,r);}
  if(r==0)return j==0?S(1,1,l-1,0,2):S(3,1,l,j-1,2);
  if(l==1)return j==0?S(3,0,2,0,r):S(1,0,5,j,r);
  return S(1,1,l-2,j,r);
 case 1: if(l==0){ if(r==0)return S(1,0,0,1,2*j+4); if(r==1)return S(1,0,0,1,2*j+6); return S(2,0,3,j+1,r-1);}
  if(l==1){ if(r==0)return S(3,0,2,j+1,2); if(r==1)return S(3,0,2,j+2,2); return S(0,0,2,j+3,r-1);}
  if(r==0)return S(3,1,l-1,j,2); if(r==1)return S(3,1,l-1,j+1,2); return S(0,1,l-1,j+2,r-1);
 case 2: if(j==0){ if(r==0)return l==0?S(3,0,2,0,2):S(1,1,l-1,0,2); if(r==1)return false; if(r==2)return S(1,1,l+1,0,1); if(r==3)return S(3,1,l+2,0,2); return S(1,1,l+3,0,r-3);}
  if(j==1){ if(r==0)return false; if(r==1)return S(0,1,l+4,0,0); if(r==2)return S(1,1,l+2,0,2); return S(3,1,l+3,0,r-2);}
  if(r==0)return j==2?S(0,1,l+4,0,0):S(2,1,l+4,j-3,1);
  return S(2,1,l+4,j-2,r);
 default: if(l==0)return S(3,0,2,j,r+2); if(j==0)return S(1,1,l-1,0,r+2); return S(3,1,l,j-1,r+2);} }
static bool jump(Fr&s){ // whole sweeps at once, single frames otherwise
 if(s.f==2&&s.r>=1&&s.j>=4){ll k=s.j/2-1;s.l+=4*k;s.j-=2*k;return true;}
 if(s.f==3&&s.j>=2&&(!s.c||s.l>=1)){ll k=s.j-1;s.j-=k;s.r+=2*k;return true;}
 if(s.f==1&&s.l>=9&&s.r>=9){ll k=min(s.l/3-2,s.r-3);if(k>0){s.l-=3*k;s.j+=2*k;s.r-=k;return true;}}
 return frame(s);}
static const int GT[2][3][3]={{{0,2,1},{0,7,4},{1,2,1}},{{0,5,1},{0,11,5},{1,10,3}}};
static int step(int M,St&s,ll*d=0,ll*walls=0){ ll P=s.P,N=s.N; if(d)*d=FARD;
 if(M==0){ ll m=P,b=N-P,k=s.t; if(d)*d=m-3*b-1; ll q=m/3;
  if(q>=b){ if(walls)++*walls; ll m2=m-3*b+1,b2=2*(k+2*b)+2;
   if(m2==2)return 0;                              // C(2,0,b2) halts 7 steps later, taken here so that the tables never see it
   if(m2==1){s=St{1,0,b2};return 1;}               // C(1,0,b) -> C(0,0,b+2) -> C(2,1,b) -> C(0,1,b)
   s=St{0,m2,m2+b2}; return 1;}
  ll e=m%3,K=k+2*q,B=b-q; ll a,kk,bb;
  if(e==0){ if(B==1){a=2*K+3;kk=0;bb=2;}else{a=2*K+2;kk=1;bb=B-2;} }
  else if(e==1){ if(K==0){a=0;kk=0;bb=B+2;} else if(B==1){a=2*K+5;kk=0;bb=2;} else {a=2*K+4;kk=1;bb=B-2;} }
  else { if(K==0){ if(B>=2)return 0; a=0;kk=1;bb=0;} else if(K==1){a=0;kk=1;bb=B;} else if(B==1){a=2*K+3;kk=0;bb=2;} else {a=2*K+2;kk=1;bb=B-2;} }
  s=St{(int)kk,a,a+bb}; return 1; }
 if(M==1){ ll x=P,c=N-P; if(d)*d=c-2*x+2; if(c>=2*x){s=St{0,3*x+3,N+5};return 1;} if(c>=2*x-2)return 0;
  ll h=c/2,e=c&1; ll x2=x-h-2; s=St{0,x2,x2+3*h+5+3*e}; return 1; }
 if(M==2){ ll a=P,r=N-P; ll q=a/3,e=a%3; if(d)*d=(e==1)?(a-3*r+(s.t?8:5))/3:FARD;
  if(a>=3&&r>=2){ if(r<=q-1){s=St{s.t,a-3*r+1,a+r+3};return 1;}
   if(r>=q+7&&!(s.t&&e==2&&r<q+12)){const int*g=GT[s.t][e]; ll a2=4*q+g[1]; s=St{g[0],a2,a2+r-q-g[2]}; return 1;} }
  Fr f{1,(bool)s.t,a,0,r}; for(;;){ if(!jump(f))return 0; if(f.f==1&&f.j==0&&f.l>=3&&f.r>=2){s=St{f.c,f.l,f.l+f.r};return 1;} } }
 { ll y=P,x=(N-P)/2,h=y/2; if(d)*d=y-2*x-1; ll a,b; if(y==2*x+1)return 0;
  if(y==2*x+2){a=2*x+1;b=0;} else if(y==2*x-1){a=2;b=4*x-2;} else if(y>2*x){a=2*x+2;b=y-2*x-3;} else if(y&1){a=2*h+4;b=2*x-2*h-4;} else {a=2*h+2;b=2*x-2*h;}
  ll n=2*a+b; s=St{(int)((b&1)|((n&1)<<1)),b,n}; return 1; } }
// ---------- description of the two branches for the tables ---------------------------------------
struct Br{int beta,mu,nu;};                       // P' = (mu P + nu N + f)/beta
static Br br(int M,bool up){ static const Br G[4]={{3,4,0},{2,3,-1},{3,4,0},{1,-2,1}},U[4]={{1,4,-3},{1,3,0},{1,4,-3},{1,2,-1}}; return up?U[M]:G[M]; }
static bool isup(int M,double u){ return M==0||M==2? u>0.75 : M==1? u<1/3. : u>0.5; }
static double theta(int M){return M==0||M==2?0.75:M==1?1/3.:0.5;}
static int tags(int M){return M==0?2:M==1?1:M==2?2:4;}
static void forced(int M,bool up,int&t,LL&P,LL&N){ Br b=br(M,up); LL f=0,dl=0; int t2=0;
 if(M==0){ if(up){f=1;dl=2*t+3;t2=0;} else {int e=md(P,3);f=-4*e+3*(2*t+2+2*(e==1));dl=-e+2*t+2*(e==1);t2=1;} }
 if(M==1){ if(up){f=3;dl=5;} else {int e=md(N-P,2);f=e-4;dl=3+2*e;} }
 if(M==2){ if(up){f=1;dl=3;t2=t;} else {int e=md(P,3);const int*g=GT[t][e];f=-4*e+3*g[1];dl=-e+g[1]-g[2];t2=g[0];} }
 if(M==3){ if(up){f=-3;dl=1;} else {int e=t&1;f=-3*e;dl=4-e;} }
 LL num=(LL)b.mu*P+(LL)b.nu*N+f; if(md(num,b.beta)){fprintf(stderr,"table error\n");exit(1);} P=num/b.beta; N+=dl;
 if(M==3){int py=md(P,2),pn=md(N,2);t2=py|(pn<<1);} t=t2; }
struct Ent{int32_t K;int16_t dN;int16_t t;};
struct Word{ll A,B;ull inv,bar;ull rho;uint32_t D,g;uint32_t k,walls;uint32_t off;uint32_t pad;};
struct UC{ull su,iu;};
struct Tab{int M,cb,nt;double mar;vector<uint16_t> cell;vector<Word> w;vector<Ent> e;vector<UC> uc;double avg;};
static void build(Tab&T,int M,int cb,int gmax,int kmax){ T.M=M;T.cb=cb;T.nt=tags(M);int C=1<<cb;T.cell.assign(2*C+2,0);T.w.clear();T.e.clear();T.w.push_back(Word{});
 map<string,int> ix; double tot=0; ull rs=12345; auto rnd=[&]{rs=rs*6364136223846793005ull+1442695040888963407ull;return rs>>20;};
 int beta=br(M,false).beta; const double mar=M==3?1e-4:M==1?1e-5:1e-6; T.mar=mar;
 for(int c=0;c<C;c++){ double lo=(double)c/C-mar,hi=(double)(c+1)/C+mar; string s; int g=0; double th=theta(M);
  while((int)s.size()<kmax){ double m=mar*(1+0.0); if(lo-m<=th&&hi+m>=th)break; bool up=isup(M,(lo+hi)/2); if(!up&&beta>1&&g==gmax)break;
   Br b=br(M,up); double x=(b.mu*lo+b.nu)/b.beta,y=(b.mu*hi+b.nu)/b.beta; if(x>y)swap(x,y); lo=x-m;hi=y+m; s+=up?'U':'G'; if(!up&&beta>1)g++; }
  if(s.empty()){T.cell[c]=0;continue;}
  tot+=s.size(); auto it=ix.find(s); if(it!=ix.end()){T.cell[c]=it->second;continue;}
  Word w{}; w.k=s.size(); w.g=g; ll D=1; for(int i=0;i<g;i++)D*=beta; w.D=D; LL A=1,B=0; for(char ch:s){Br b=br(M,ch=='U'); ll u=1; // common denominator grows with every G
    if(b.beta>1){A=A*b.mu;B=B*b.mu;} else {A=A*b.mu;B=B*b.mu;} (void)u; }
  // B: sum of nu terms, computed with the denominators kept as powers of beta
  { LL a=1,bb=0,den=1; for(char ch:s){Br b=br(M,ch=='U'); a*=b.mu; bb=bb*b.mu+(LL)b.nu*den; den*=b.beta;} A=a;B=bb; }
  w.A=(ll)A;w.B=(ll)B; ll rho=0; for(int i=(int)s.size()-1;i>=0;i--){Br b=br(M,s[i]=='U'); // rho = (nu + beta rho')/mu mod D
    LL v=b.nu+(LL)b.beta*rho; ll inv=0; if(D==1){rho=0;continue;} for(ll q=0;q<D;q++)if(md((LL)q*b.mu,D)==1){inv=q;break;} rho=md(md(v,D)*(LL)inv,D);}
  w.rho=rho; if(beta==3){ull i=1;for(int q=0;q<7;q++)i*=2-(ull)D*i;w.inv=i;} w.bar=D>1?(ull)(((ULL)1<<64)/D):~0ull; for(char ch:s)if(M==0&&ch=='U')w.walls++;
  w.off=T.e.size();
  for(int t=0;t<T.nt;t++)for(ll z=0;z<D;z++){ Ent en{}; for(int rep=0;rep<3;rep++){ LL N,P; do{N=(LL)(rnd()%1000000)*D*2+rnd()%(2*D)+1000000;P=(LL)(rnd()%100000)*D+md((LL)z-(LL)rho*N,D);
        if(M==3)break;}while(0); if(M==3){ int py=t&1,pn=t>>1; P=2*P+py; N=2*N+pn; }
      LL p=P,n=N;int tt=t; for(char ch:s)forced(M,ch=='U',tt,p,n); LL K=(LL)D*p-A*P-B*N; Ent x{(int32_t)K,(int16_t)(n-N),(int16_t)tt};
      if((LL)x.K!=K){fprintf(stderr,"K too large\n");exit(1);} if(rep&&(x.K!=en.K||x.dN!=en.dN||x.t!=en.t)){fprintf(stderr,"table not a function of the remainder: %d %s\n",M,s.c_str());exit(1);} en=x; } T.e.push_back(en); }
  ix[s]=T.w.size(); T.cell[c]=T.w.size(); T.w.push_back(w); if(T.w.size()>65000){fprintf(stderr,"too many words\n");exit(1);} }
 T.avg=tot/C;
 // the same words for the leading digits u = P/N as 64-bit fractions (unit 2^-60 or 2^-63), used to look some words ahead; dead cells stay dead
 T.uc.assign(2*C,UC{0,M==3?1ull<<60:1ull<<63}); LL one=(LL)1<<64; if(M==1||M==3)for(int c=0;c<C;c++)if(T.cell[c]){const Word&w=T.w[T.cell[c]]; if(M==3)T.uc[c]=UC{(ull)w.A,(ull)((LL)w.B<<60)}; else T.uc[c]=UC{(ull)(((LL)w.A<<52)/w.D),(ull)(ll)((LL)w.B*(one/2/w.D))};} }
static const ll NMIN=200000000000ll;
struct Run{St s;ll rounds,walls;bool halt;St before;};
struct NearRec{ll round;St s;ll d;};
template<int M> static void fastrun(const Tab&T,Run&R,ll maxr,vector<NearRec>&near){
 const int cb=T.cb; const uint16_t*cell=T.cell.data(); const Word*W=T.w.data(); const Ent*E=T.e.data(); St s=R.s; ll left=maxr,walls=R.walls; const ll maxk=64;
 auto slow=[&]()->bool{ ll d; St b=s; int ok=step(M,s,&d,&walls); if(d>=-DW&&d<=DW)near.push_back({R.rounds+(maxr-left),b,d}); if(!ok){R.halt=true;R.before=b;R.s=b;return false;} left--; return true;};
 while(left>0){ if(s.N<NMIN||left<maxk){ if(!slow()){R.rounds+=maxr-left;R.walls=walls;return;} continue; }
  ull inv=(ull)((((ULL)1)<<(64+cb))/(ULL)s.N); ull P=s.P,N=s.N; uint32_t t=s.t; int blocks=1024;
  while(blocks-->0&&left>=maxk){ uint32_t c=(uint32_t)(((ULL)P*inv)>>64); uint32_t wi=cell[c];
   if(__builtin_expect(wi==0,0)){ s=St{(int)t,(ll)P,(ll)N}; if(!slow()){R.rounds+=maxr-left;R.walls=walls;return;} P=s.P;N=s.N;t=s.t; continue; }
   const Word&w=W[wi]; ull zz=0;
   if(M==0||M==2){ ull z=P+w.rho*N; ull q=(ull)(((ULL)z*w.bar)>>64); zz=z-q*w.D; if(zz>=w.D)zz-=w.D; }
   else if(M==1) zz=(P+w.rho*N)&(w.D-1);
   const Ent&e=E[w.off+t*w.D+zz];
   if(M==0||M==2) P=((ull)w.A*P+(ull)w.B*N+(ull)(ll)e.K)*w.inv;
   else if(M==1){ LL v=(LL)w.A*(ll)P+(LL)w.B*(ll)N+e.K; P=(ull)(ll)(v>>w.g); }
   else P=(ull)w.A*P+(ull)w.B*N+(ull)(ll)e.K;
   N+=(ll)e.dN; t=(uint32_t)e.t; left-=w.k; if(M==0)walls+=w.walls; }
  s=St{(int)t,(ll)P,(ll)N}; }
 R.s=s;R.rounds+=maxr-left;R.walls=walls; }
static int LAH[4]={0,4,0,3};
// look ahead: the words of the next LA blocks come from the leading digits alone, the exact numbers follow behind
template<int M> static void aheadrun(const Tab&T,Run&R,ll maxr,vector<NearRec>&near){
 const int LA=LAH[M],cb=T.cb; const ull mask=(2ull<<cb)-1; const uint16_t*cell=T.cell.data(); const Word*W=T.w.data(); const Ent*E=T.e.data(); const UC*uc=T.uc.data(); St s=R.s; ll left=maxr;
 const ll need=LA*64; const double nmin=25.0*pow(2.0,(double)cb*(LA-1))/T.mar;
 while(left>need&&(double)s.N>nmin&&!R.halt){ ull P=s.P,N=s.N; uint32_t t=s.t; const int sh=M==3?60:63; // u in units 2^-sh
  int ps=__builtin_clzll(N); ull RR=(ull)((((ULL)1)<<(sh+64-ps))/(ULL)N), R2=RR/N; int it=2048; bool dead=false;
  while(it-->0&&left>need){ ull U=(ull)(((ULL)(P<<ps)*RR)>>64); ull N0=N;
   for(int q=0;q<LA;q++){ uint32_t ci=(U>>(sh-cb))&mask; uint32_t wi=cell[ci]; if(__builtin_expect(wi==0,0)){dead=true;break;} const Word&w=W[wi];
    if(M==3)U=U*uc[ci].su+uc[ci].iu; else U=((ull)(((ULL)U*uc[ci].su)>>64)<<12)+uc[ci].iu;
    if(M==3){ const Ent&e=E[w.off+t]; P=(ull)w.A*P+(ull)w.B*N+(ull)(ll)e.K; N+=(ll)e.dN; t=(uint32_t)e.t; }
    else { ull zz=(P+w.rho*N)&(w.D-1); const Ent&e=E[w.off+zz]; LL v=(LL)w.A*(ll)P+(LL)w.B*(ll)N+e.K; P=(ull)(ll)(v>>w.g); N+=(ll)e.dN; }
    left-=w.k; }
   RR-=(N-N0)*R2;
   if(__builtin_expect(dead,0)){ dead=false; s=St{(int)t,(ll)P,(ll)N}; ll d; St b=s; int ok=step(M,s,&d); if(d>=-DW&&d<=DW)near.push_back({R.rounds+(maxr-left),b,d}); if(!ok){R.halt=true;R.before=R.s=b;R.rounds+=maxr-left;return;} left--; ull n1=N; P=s.P;N=s.N;t=s.t; RR-=(N-n1)*R2; } }
  s=St{(int)t,(ll)P,(ll)N}; }
 R.s=s;R.rounds+=maxr-left; if(left>0)fastrun<M>(T,R,left,near); }
static void go(const Tab&T,Run&R,ll n,vector<NearRec>&v){ if(R.halt)return; switch(T.M){case 0:fastrun<0>(T,R,n,v);break;case 1:aheadrun<1>(T,R,n,v);break;case 2:fastrun<2>(T,R,n,v);break;default:aheadrun<3>(T,R,n,v);} }
static void slowrun(int M,Run&R,ll n){ for(ll i=0;i<n&&!R.halt;i++){St b=R.s; if(!step(M,R.s,0,&R.walls)){R.halt=true;R.s=R.before=b;} else R.rounds++;} }
static const int PAR[4][3]={{11,5,64},{9,7,64},{11,5,64},{10,0,60}};
static void mk(Tab&T,int M){build(T,M,PAR[M][0],PAR[M][1],PAR[M][2]);}
// blank tape: first state of each map;  far: published states of busy-beaver-explorer (Dec 2026), used as start of the search
static Run blank(int M){ static const St b[4]={{0,0,2},{0,4,15},{0,3,8},{0,0,2}}; Run r{};r.s=b[M];r.halt=false;return r; }
static Run farst(int M){ Run r{}; if(M==0){r.s=St{0,80401645836884ll,80401645836884ll+88792257963184ll};r.walls=21149243146240ll;}
 if(M==1){r.s=St{0,1597551765214821ll,1597551765214821ll+2269814769982142ll};}
 if(M==2){r.s=St{0,95036009611036ll,95036009611036ll+216502457343130ll};}
 if(M==3){ll x=36780592201878ll,y=393105454255902ll,n=2*x+y;r.s=St{(int)((y&1)|((n&1)<<1)),y,n};} return r; }
static void pred(int M,St s,vector<St>&c){ // all states that go to s in one round
 for(int up=0;up<2;up++){Br b=br(M,up); double p=((double)b.beta*s.P-(double)b.nu*s.N)/b.mu; LL num=(LL)b.beta*s.P-(LL)b.nu*s.N; ll p0=(ll)(num/b.mu);(void)p;
  for(ll dp=-12;dp<=12;dp++)for(ll dn=-7;dn<=3;dn++)for(int t=0;t<tags(M);t++){St x{t,p0+dp,s.N+dn}; if(x.P<0||x.P>x.N)continue; if(M==3&&(((x.N-x.P)&1)||x.t!=(int)((x.P&1)|((x.N&1)<<1))))continue; St y=x; if(step(M,y)&&y==s)c.push_back(x);} }
}
static bool test(){ bool all=true; auto rep=[&](const char*n,int M,bool ok){printf("  %-7d %-58s %s\n",ID[M],n,ok?"ok":"FAILED");fflush(stdout);all&=ok;}; ull rs=88172645463325252ull; auto rnd=[&]{rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;};
 for(int M=0;M<4;M++){ Tab T; mk(T,M); vector<NearRec> v;
  { bool ok=true; // against the plain Turing machine
   static const char*TM[4]={"1RB0LE_1LC1RA_1RA1LD_0LC0LA_0RE1RF_0RC---","1RB0LD_0RC1RB_0RD0RA_1LE0RD_1LF---_0LA1LA","1RB0RC_1LC1RE_1RA1LD_0LC0LA_1RF1RD_---0RD","1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE"};
   vector<unsigned char> X(200001,0); int p=100000,q=0,lo=p,hi=p; const char*tm=TM[M]; Run r=blank(M); int hits=0; int hs=M==0?2:M==2?0:5;
   for(ll i=0;i<300000000&&hits<300;i++){ if(q==hs){ // does the tape show the state r.s ?
      St s=r.s; ll len= s.N*2+40; if(len<150000&&hi-lo<150000){ bool mt=true; ll a=0,b=0;
       if(M==0){a=s.P+2*s.t;b=s.N-s.P; for(ll z=1;z<=a&&mt;z++){int w=X[p-z];int e= z<=2*s.t?(z&1?0:1):1; mt=w==e;} if(mt)mt=!X[p-a-1]; for(ll z=0;z<b&&mt;z++)mt=X[p+z]; if(mt)mt=!X[p+b]&&p-a-1<=lo+4&&p+b+4>=hi-8;}
       if(M==1){a=s.P;b=s.N-s.P; for(ll z=1;z<=a&&mt;z++)mt=!X[p-z]; for(ll z=1;z<=4&&mt;z++)mt=X[p-a-z]; if(mt)mt=!X[p]; for(ll z=1;z<=b&&mt;z++)mt=X[p+z]; if(mt)mt=!X[p+b+1]&&X[p+b+2]&&X[p+b+3]&&!X[p+b+4];}
       if(M==2){a=s.P;b=s.N-s.P; for(ll z=1;z<=a&&mt;z++)mt=X[p-z]; if(mt)mt=!X[p-a-1]&&(s.t?(X[p-a-2]&&X[p-a-3]&&X[p-a-4]&&!X[p-a-5]):!X[p-a-2]); if(mt)mt=X[p]&&!X[p+1]; for(ll z=0;z<b&&mt;z++)mt=X[p+2+z]; if(mt)mt=!X[p+2+b];}
       if(M==3){a=s.N-s.P;b=s.P; for(ll z=1;z<=a&&mt;z++)mt=X[p-z]; if(mt)mt=!X[p-a-1]; for(ll z=0;z<b&&mt;z++)mt=X[p+z]; if(mt)mt=!X[p+b];}
       if(mt){hits++; slowrun(M,r,1);} } }
     const char*c=tm+q*7+X[p]*3; if(c[0]=='-'){ok=false;break;} X[p]=c[0]-'0'; p+=c[1]=='R'?1:-1; q=c[2]-'A'; if(p<lo)lo=p;if(p>hi)hi=p; if(lo<10||hi>199990)break; }
   rep("300 states found on the plain Turing machine",M,ok&&hits>=300); }
  { bool ok=true; ll tot=0; for(int i=0;i<200&&ok;i++){ ll N=NMIN*(1+(ll)(rnd()%60000)); if(M==3)N&=~1ll; ll P=rnd()%N; if(M==3)P&=~1ll; if(M==2&&P<3)P=3; Run a{};a.s=St{M==3?0:(int)(rnd()%tags(M)),P,N}; Run b=a; ll n=100000+rnd()%200000; go(T,a,n,v); slowrun(M,b,n); ok=a.s==b.s&&a.rounds==b.rounds&&a.walls==b.walls&&a.halt==b.halt; tot+=n; }
   rep("tables = single rounds, 200 random starts, 4e7 rounds",M,ok);
    Run a=farst(M),b=a; go(T,a,300000000,v); slowrun(M,b,300000000); rep("tables = single rounds, 3e8 rounds from the start state",M,a.s==b.s&&a.walls==b.walls&&a.rounds==b.rounds); }
  { const size_t LEN=200; int f=0,want=0,tries=0; while(want<100&&tries<20000){ tries++; ll N=NMIN*(2+(ll)(rnd()%5000)); St h; if(M==0){ll b=N/4;h=St{(int)(rnd()%2),3*b+1,4*b+1};} else if(M==1){ll x=N/3;h=St{0,x,x+2*x-2+(ll)(rnd()%2)};} else if(M==2){ll r=N/4;int t=rnd()%2;h=St{t,3*r-(t?8:5),4*r-(t?8:5)};} else {ll x=N/4;h=St{3,2*x+1,4*x+1};}
     ll sh=rnd()%100000; if(M==0){h.P+=3*sh;h.N+=4*sh;} else if(M==1){h.P+=sh;h.N+=3*sh;} else if(M==2){h.P+=3*sh;h.N+=4*sh;} else {h.P+=2*sh;h.N+=4*sh;h.t=(int)((h.P&1)|((h.N&1)<<1));}
     vector<St> g{h}; size_t gen=0; while(gen<LEN&&!g.empty()){vector<St> n;for(auto&z:g){pred(M,z,n);if(n.size()>300)break;}g=n;gen++;} if(g.empty())continue;
     want++; Run r{};r.s=g[rnd()%g.size()]; go(T,r,3000,v); if(r.halt&&r.rounds==(ll)LEN)f++; }
   char b[99];snprintf(b,99,"finds %d of %d halts planted 200 rounds ahead",f,want); rep(b,M,want==100&&f==want); }
  if(M==2){ Run r=blank(M); go(T,r,10000000000ll,v); const St want[2]={St{1,18669849162ll,18669849162ll+2099341822ll},St{0,184676324319ll,184676324319ll+23016354114ll}}; r=blank(M); bool ok=true; for(int i=0;i<1;i++){ while(r.s.N<want[i].N-200000&&!r.halt)go(T,r,max<ll>(1,(want[i].N-r.s.N)/12),v); bool f=false; for(int z=0;z<400000&&!f&&!r.halt;z++){slowrun(M,r,1);f=r.s==want[i];} ok&=f; } rep("published state of 1e10 passes is met",M,ok); }
  if(M==3){ // published near miss B(31690290, 63380583) and end state of 1e9 single rules
    Run a=blank(M),b=a; go(T,a,1500000000ll,v); slowrun(M,b,1500000000ll); rep("1.5e9 rules from blank tape = single rules",M,a.s==b.s); bool f=false; for(auto&z:v)if(z.s.P==63380583&&z.s.N==2*31690290ll+63380583)f=true; rep("published near miss B(31690290, 63380583) found",M,f); }
  if(M==1){ Run r=blank(M); vector<NearRec> w; go(T,r,2100000000ll,w); bool a=false,b=false; for(auto&z:w){if(z.d==-1&&z.round>=6056790&&z.round<=6056805)a=true; if(z.d==-1&&z.round>=2012212660ll&&z.round<=2012212675ll)b=true;} rep("published near misses at rounds 6,056,799 and 2,012,212,667",M,a&&b); }
 }
 puts(all?"ALL OK":"ERROR - do not use"); return all; }
static atomic<bool> stop_{false}; static void onsig(int){stop_=true;} static mutex mu_;
static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static const double RATE[4]={0.284,0.354,0.269,0.33}; // expected halts per tenfold run length (random model)
static void save(int M,const Run&r,double sec){ char a[64],b[64];snprintf(a,64,"hunt4_%d.tmp",ID[M]);snprintf(b,64,"hunt4_%d.ckpt",ID[M]); FILE*f=fopen(a,"w"); if(!f){perror(a);return;} ull h=(ull)r.s.P*1000003u^(ull)r.s.N*998244353u^(ull)r.rounds*31u^(ull)r.walls*17u^r.s.t;
 fprintf(f,"%d %lld %lld %lld %lld %.1f %llu\n",r.s.t,(long long)r.s.P,(long long)r.s.N,(long long)r.rounds,(long long)r.walls,sec,(unsigned long long)h); fclose(f); rename(a,b); }
static bool load(int M,Run&r,double&sec){ char b[64];snprintf(b,64,"hunt4_%d.ckpt",ID[M]); FILE*f=fopen(b,"r"); if(!f)return false; long long P,N,R,W;int t;unsigned long long h; int n=fscanf(f,"%d %lld %lld %lld %lld %lf %llu",&t,&P,&N,&R,&W,&sec,&h); fclose(f); r=Run{};r.s=St{t,P,N};r.rounds=R;r.walls=W; ull k=(ull)P*1000003u^(ull)N*998244353u^(ull)R*31u^(ull)W*17u^t; if(n!=7||k!=h){fprintf(stderr,"%s is damaged\n",b);exit(1);} return true; }
static const double PERD[4]={1,0.5,1,1.5}; // expected passes per distance value, in units of the expected halts
struct Stat{long long n[3]={0,0,0};long long best=1000000,br=0;double e0=0;};
static bool loads(int M,Stat&q){ char b[64];snprintf(b,64,"hunt4_%d.dist",ID[M]); FILE*f=fopen(b,"r"); if(!f)return false; int n=fscanf(f,"%lld %lld %lld %lld %lld %lf",q.n,q.n+1,q.n+2,&q.best,&q.br,&q.e0); fclose(f); return n==6; }
static void saves(int M,const Stat&q){ char a[64],b[64];snprintf(a,64,"hunt4_%d.dtmp",ID[M]);snprintf(b,64,"hunt4_%d.dist",ID[M]); FILE*f=fopen(a,"w"); if(!f)return; fprintf(f,"%lld %lld %lld %lld %lld %.9f\n",q.n[0],q.n[1],q.n[2],q.best,q.br,q.e0); fclose(f); rename(a,b); }
static void hunt(int M,double every){ Tab T; mk(T,M); Run r; double sec=0; if(!load(M,r,sec))r=farst(M); double t0=now(),tl=t0; ll r0=r.rounds,done0=r.rounds; ll N0=farst(M).s.N; (void)done0; Stat q; if(!loads(M,q))q.e0=log10((double)r.s.N/N0); vector<NearRec> v; char nf[64];snprintf(nf,64,"hunt4_%d.near",ID[M]);
 while(!stop_&&!r.halt){ ll chunk=2000000000ll; // the last 5 million rounds of every chunk are made twice, by tables and one by one
  go(T,r,chunk,v); if(!r.halt){ Run a=r,b=r; vector<NearRec> u; go(T,a,5000000,u); slowrun(M,b,5000000); if(!(a.s==b.s)||a.halt!=b.halt){lock_guard<mutex> g(mu_);printf("%d: tables and single rounds DISAGREE - stopped, please report\n",ID[M]);return;} v.insert(v.end(),u.begin(),u.end()); r=a; }
  if(r.s.N>4000000000000000000ll/1000){printf("%d: limit of the program reached\n",ID[M]);break;}
  double t=now(); if(t-tl>=every||stop_||r.halt){ lock_guard<mutex> g(mu_); if(!v.empty()){FILE*f=fopen(nf,"a"); for(auto&z:v){ ll x=z.d<0?-z.d:z.d; q.n[0]++;q.n[1]+=x<=100;q.n[2]+=x<=10; if(x<(q.best<0?-q.best:q.best)){q.best=z.d;q.br=z.round;} if(x>3)continue; fprintf(f,"round %lld t %d P %lld N %lld d %lld\n",(long long)z.round,z.s.t,(long long)z.s.P,(long long)z.s.N,(long long)z.d);printf("%d near miss: d = %lld at round %lld\n",ID[M],(long long)z.d,(long long)z.round);} fclose(f);v.clear();}
   save(M,r,sec+t-t0); saves(M,q); printf("no. %-6d rounds %.6e  length %.6e  time %.2f h  %.2e rounds/s  expected halts since start %.3f%s\n",ID[M],(double)r.rounds,(double)r.s.N,(sec+t-t0)/3600,(r.rounds-r0)/(t-t0),RATE[M]*log10((double)r.s.N/N0),r.halt?"":"  no halt");
   { double e=PERD[M]*RATE[M]*(log10((double)r.s.N/N0)-q.e0); printf("           distance to HALT: <=1000: %lld (expected %.0f)  <=100: %lld (%.1f)  <=10: %lld (%.2f)",q.n[0],2001*e,q.n[1],201*e,q.n[2],21*e); if(q.best!=1000000)printf("  smallest %lld at round %lld",q.best,q.br); puts(""); } fflush(stdout); tl=t; } }
 if(r.halt){ lock_guard<mutex> g(mu_); char h[64];snprintf(h,64,"hunt4_%d.HALT",ID[M]); FILE*f=fopen(h,"w"); for(FILE*o:{f,stdout})if(o)fprintf(o,"*** HALT *** id %d after round %lld (walls %lld): t %d P %lld N %lld\nkeep all files hunt4_%d.*\n",ID[M],(long long)r.rounds,(long long)r.walls,r.before.t,(long long)r.before.P,(long long)r.before.N,ID[M]); if(f)fclose(f); fflush(stdout);} }
int main(int c,char**v){ if(c<2){puts("use: hunt4 test | bench | all | 9516 12891 97525 151878   [-s seconds between status lines]");return 1;}
 string a=v[1]; if(a=="test")return test()?0:1;
 if(a=="bench"){ if(c>=6){for(int M=0;M<4;M++)if(atoi(v[2])==ID[M]){Tab T;build(T,M,atoi(v[3]),atoi(v[4]),atoi(v[5]));if(c>6)LAH[M]=atoi(v[6]);Run r=farst(M);vector<NearRec> n;Run a=r,b=r;go(T,a,20000000,n);slowrun(M,b,20000000);if(!(a.s==b.s))puts("WRONG");double t=now();go(T,r,2000000000ll,n);t=now()-t;printf("%d cells 2^%d g %d words %zu table %.0f KB avg %.2f: %.3e rounds/s\n",ID[M],atoi(v[3]),atoi(v[4]),T.w.size(),T.e.size()*8/1024.,T.avg,2e9/t);}return 0;}
  vector<thread> th; for(int M=0;M<4;M++)th.emplace_back([M]{Tab T;mk(T,M);Run r=farst(M);vector<NearRec> n;double t=now();go(T,r,5000000000ll,n);t=now()-t;ll n0=farst(M).s.N;double g=(double)(r.s.N-n0)/5e9; lock_guard<mutex> l(mu_); printf("%d: %.2e rounds/s, expected halts in the first week %.3f\n",ID[M],5e9/t,RATE[M]*log10(1+g*5e9/t*604800/n0));}); for(auto&x:th)x.join(); return 0; }
 signal(SIGINT,onsig);signal(SIGTERM,onsig); double every=600; vector<int> ms; for(int i=1;i<c;i++){string s=v[i]; if(s=="-s"&&i+1<c){every=atof(v[++i]);continue;} bool ok=false; for(int M=0;M<4;M++)if(s=="all"||atoi(v[i])==ID[M]){ms.push_back(M);ok=true;} if(!ok){printf("unknown: %s\n",v[i]);return 1;}}
 vector<thread> th; for(int M:ms)th.emplace_back(hunt,M,every); for(auto&x:th)x.join(); return 0; }
