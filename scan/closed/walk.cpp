// Closed-set search in the style of busycoq Bell22.v, for any 6-state machine.
// Family: head just outside the tape (side s, state q); the tape read from the head is A u^n B 0^inf, A and u fixed, B short.
// Return: the next time the same family is met with n' >= 1.1 n.  If the result depends on n only through n mod M (n -> n+M gives the same B' and n'+al),
// the search keeps (B, n mod g), g = gcd(M,al), and follows ALL residues mod M that fit.  Closed without halt: the machine never halts (tested, not proved).
// usage: close TM [seconds] [detect steps] [max |B|]
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <deque>
#include <algorithm>
#include <chrono>
#include <numeric>
#include <random>
using namespace std; typedef unsigned char u8;
static int WR[12],MV[12],NX[12]; static double T0; static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
static int PM=30,AMAX=80,BMAX=200;
struct Dec{string A,u,B; long n;};
struct Sim{ vector<u8> t; long p,lo,hi; int s; long steps; // lo..hi: nonblank range (lo>hi if blank)
  void init(const string&w,long cap,int side,int q){ t.assign(cap,0); long a=cap/2-(long)w.size()/2; for(size_t i=0;i<w.size();i++)t[a+(side?(long)w.size()-1-(long)i:(long)i)]=w[i]-'0'; lo=a;hi=a+w.size()-1; while(lo<=hi&&!t[lo])lo++; while(hi>=lo&&!t[hi])hi--; p=side?hi+1:lo-1; if(!side&&w.size()&&w[0]=='0')p=a-1; if(side&&w.size()&&w[0]=='0')p=a+w.size(); s=q; steps=0; }
  void grow(){ long n=t.size(),k=n/2; vector<u8> v(n*2,0); memcpy(&v[k],&t[0],n); t.swap(v); p+=k;lo+=k;hi+=k; }
  // 0: halt, 1: event at the left edge, 2: event at the right edge, 3: limit
  int go(long lim){ for(;;){ if(steps>=lim)return 3; int k=2*s+t[p]; if(WR[k]<0)return 0; int o=t[p]; t[p]=WR[k]; if(WR[k]!=o){ if(WR[k]){ if(lo>hi)lo=hi=p; else {if(p<lo)lo=p; if(p>hi)hi=p;} } else { if(p==lo)while(lo<=hi&&!t[lo])lo++; if(p==hi)while(hi>=lo&&!t[hi])hi--; } }
      p+=MV[k]; s=NX[k]; steps++; if(p<4||p+4>(long)t.size())grow(); if(lo<=hi){ if(p==lo-1&&MV[k]<0)return 1; if(p==hi+1&&MV[k]>0)return 2; } } }
  inline int at(int side,long i)const{return side?t[hi-i]:t[lo+i];}
  bool dec(int side,Dec&d,int bmax)const{ long L=hi-lo+1; if(L<60)return false; long m=L/2; for(int per=1;per<=PM;per++){ int w=min<long>(3*per+20,L/2-per-1); if(w<2*per)break; bool ok=true; for(long i=m-w/2;i<m+w/2;i++)if(at(side,i)!=at(side,i+per)){ok=false;break;} if(!ok)continue;
      long a=m,z=m+per; while(a>0&&at(side,a-1)==at(side,a-1+per))a--; while(z<L&&at(side,z)==at(side,z-per))z++; if(a>AMAX)return false; long n=(z-a)/per; if(L-a-n*per>bmax||n*per*2<L)return false;
      d.A.resize(a);for(long i=0;i<a;i++)d.A[i]='0'+at(side,i); d.u.resize(per);for(int i=0;i<per;i++)d.u[i]='0'+at(side,a+i); d.n=n; long b=L-a-n*per; d.B.resize(b);for(long i=0;i<b;i++)d.B[i]='0'+at(side,a+n*per+i); return true; } return false; } };
struct Fam{int side,q;string A,u;};
static bool operator<(const Fam&a,const Fam&b){return tie(a.side,a.q,a.A,a.u)<tie(b.side,b.q,b.A,b.u);}
static string build(const Fam&f,long n,const string&B){string w=f.A;for(long i=0;i<n;i++)w+=f.u;return w+B;}
struct Ret{int st;long n;string B;long steps;}; // st 0 halt,1 ok,2 fail
static int MODE=1; // 1: return at the local maximum of n, 0: at the first n' >= 1.1 n
static Ret ret(const Fam&f,long n,const string&B,long lim,int bmax){ Ret L{2,0,"",0};  Sim S; string w=build(f,n,B); S.init(w,w.size()*6+2000,f.side,f.q); Dec d; for(;;){ int e=S.go(lim); if(e==0)return L.st==1?L:Ret{0,0,"",S.steps}; if(e==3)return L.st==1?L:Ret{2,0,"",S.steps}; if(e==1+f.side&&S.s==f.q&&(L.st==1||(S.hi-S.lo+1)*10>=(long)f.u.size()*n*11)&&S.dec(f.side,d,bmax)&&d.u==f.u&&d.A==f.A){ if(L.st==1&&d.n<=L.n)return L; if(d.n*10>=n*11){L=Ret{1,d.n,d.B,S.steps}; if(!MODE)return L; lim=min(lim,S.steps*3);} } } }
static int work(int c,char**v){ string tm=v[1]; double LIM=c>2?atof(v[2]):30; long DS=c>3?atof(v[3]):3e8;  for(int q=0;q<6;q++)for(int b=0;b<2;b++){const char*x=&tm[q*7+3*b];int k=2*q+b;if(x[0]=='-')WR[k]=-1;else WR[k]=x[0]-'0',MV[k]=x[1]=='R'?1:-1,NX[k]=x[2]-'A';} T0=now();
  // 1. families met by the real run
  struct Rec{long tot=0,ln=0;string lb; long rec=0;int cnt=0;long lastn=0;size_t mb=0,lastb=0;vector<pair<long,string>> l;}; map<Fam,Rec> F; { Sim S; S.init("",4000,0,0); S.lo=2000;S.hi=1999;S.p=2000; Dec d; long len=0; while(S.steps<DS&&now()-T0<20){ int e=S.go(DS); if(e==0){printf("%s HALT at %ld\n",tm.c_str(),S.steps);return 1;} if(e==3)break; long L=S.hi-S.lo+1; if(L<60)continue; (void)len; if(!S.dec(e-1,d,BMAX))continue; Fam f{e-1,S.s,d.A,d.u}; if(F.size()>20000)continue; Rec&r=F[f]; r.tot++; if(MODE?(d.n<=r.ln&&r.ln*10>=r.rec*11&&r.ln>r.rec):(d.n*10>=r.rec*11&&d.n>r.rec)){ if(!MODE){r.ln=d.n;r.lb=d.B;} r.rec=r.ln;r.cnt++;r.mb=max(r.mb,r.lb.size());r.lastb=r.lb.size();r.l.push_back({r.ln,r.lb});} r.ln=d.n;r.lb=d.B; } }
  vector<pair<double,Fam>> G; long top=0; for(auto&x:F)top=max(top,x.second.rec*(long)x.first.u.size()); for(auto&x:F){auto&r=x.second; if(r.cnt<4||r.rec*(long)x.first.u.size()*4<top)continue; G.push_back({200*min(5.0,(double)r.tot/r.cnt)+r.lastb+0.5*r.mb+x.first.A.size()*0.3+x.first.u.size(),x.first});} sort(G.begin(),G.end(),[](auto&a,auto&b){return a.first<b.first;});
  if(G.empty()){printf("%s NOFAMILY classes=%zu\n",tm.c_str(),F.size());return 0;}
  string best="";int tried=0,uni=0; for(auto&g:G){ if(++tried>12)break; const Fam&f=g.second; auto&R=F[f]; int P=f.u.size(); long lim=3e7;
    // 2. the rule: smallest M so that n -> n+M is uniform, on up to 4 tails of the real run
    vector<string> tails; for(size_t i=R.l.size();i-->0&&tails.size()<4;)if(find(tails.begin(),tails.end(),R.l[i].second)==tails.end())tails.push_back(R.l[i].second); int M=0;long al=0; auto base=[&](const string&B){return (240+4*(long)B.size()+(long)f.A.size())/P+4;};
    bool ok=true; vector<vector<Ret>> X; const int W=72; double t1=now(); for(auto&B:tails){ vector<Ret> x; long n0=base(B); for(int i=0;i<W&&ok;i++){ x.push_back(ret(f,n0+i,B,lim,100000)); if(x.back().st==2||now()-t1>25)ok=false; } X.push_back(x); if(!ok)break; } if(!ok)continue;
    for(int m=1;m<=24&&!M;m++){ bool good=true; long a=-1; for(auto&x:X)for(int i=0;i+m<W&&good;i++){ if(x[i].st!=x[i+m].st||x[i].B!=x[i+m].B)good=false; else if(x[i].st==1){long D=x[i+m].n-x[i].n; if(a<0)a=D; if(D!=a)good=false;} } if(good&&a>0)M=m,al=a; }
    if(!M)continue; uni++;
    // the rule must also hold for much larger n
    { bool big=true; for(size_t k=0;k<tails.size()&&big;k++){ long n0=base(tails[k]); for(int mul:{2,3,6,11}){ int i=mul*7%M; long n=n0+i+M*((n0*(mul-1))/M); if(X[k][i].st==2)break; Ret r=ret(f,n,tails[k],1500000000L,100000); if(r.st==2)break; long want=X[k][i].n+(n-n0-i)/M*al; if(r.st!=X[k][i].st||(r.st==1&&(r.n!=want||r.B!=X[k][i].B))){big=false;break;} } } if(!big){ printf("%s sizedep side=%d q=%c A=%s u=%s M=%d al=%ld levels=%d\n",tm.c_str(),f.side,'A'+f.q,f.A.c_str(),f.u.c_str(),M,al,R.cnt); fflush(stdout); uni--; continue; } }
    // 3. closed set, with the modulus refined step by step
    for(int t:{1,2,3,4,6,8,12}){ int MM=M*t; if(MM>96)break; long AL=al*t; int gg=__gcd((long)MM,AL); struct St{string B;int r;int dep;}; vector<St> st; unordered_map<string,int> id; auto add=[&](const string&B,int r,int dep){string k=B+","+to_string(r); if(id.count(k))return; id[k]=st.size(); st.push_back({B,r,dep});}; 
      // root: first record of the real run that is long enough
      int root=-1; for(size_t i=0;i<R.l.size();i++)if(R.l[i].first>=base(R.l[i].second)){root=i;break;} if(root<0)break; add(R.l[root].second,R.l[root].first%gg,0);
      size_t i=0,mb=0; int bad=0,halts=0,hd=-1; string hB; double t2=now(); size_t edges=0; for(;i<st.size()&&!bad&&!halts;i++){ if(now()-t2>LIM||now()-T0>LIM*3)break; St s=st[i]; if(getenv("PROG")&&i%2000==0&&i){fprintf(stderr,"%zu/%zu depth %d maxB %zu\n",i,st.size(),s.dep,mb);} long n0=base(s.B); mb=max(mb,s.B.size()); for(int r=0;r<MM&&!bad&&!halts;r++){ if(r%gg!=s.r)continue; long n=n0+((r-n0)%MM+MM)%MM; Ret a=ret(f,n,s.B,lim,100000); edges++; Ret b=a; if(edges%8==1||st.size()<200)b=ret(f,n+MM,s.B,lim,100000); else b.n+=AL; if(a.st!=b.st||a.st==2||(a.st==1&&(a.B!=b.B||b.n-a.n!=AL))){bad=1;break;} if(a.st==0){halts=1;hd=s.dep;hB=s.B;break;} if(a.B.size()>3000){bad=2;break;} add(a.B,((a.n%gg)+gg)%gg,s.dep+1); } }
      if(getenv("WALK")&&!halts&&!bad){ mt19937_64 g(atoi(getenv("WALK"))); struct E{int st;int r;string B;}; unordered_map<string,E> memo; double t9=now(); long walks=0,stp=0,h=0,fail=0,maxlen=0; string hs; double W=60; while(now()-t9<W){ string B=st[0].B;int r=st[0].r; walks++; for(int d=0;d<4000&&now()-t9<W;d++){ int res; do res=g()%MM; while(res%gg!=r); string k=B+","+to_string(res); auto it=memo.find(k); if(it==memo.end()){ long n0=base(B); long n=n0+((res-n0)%MM+MM)%MM; Ret a=ret(f,n,B,lim*3L,100000); if(memo.size()>2000000)memo.clear(); it=memo.emplace(k,E{a.st,(int)((a.n%gg+gg)%gg),a.B}).first; } stp++; if(it->second.st==0){h++; if(hs.empty())hs=B; break;} if(it->second.st==2||it->second.B.size()>4000){fail++;break;} B=it->second.B; r=it->second.r; maxlen=max(maxlen,(long)B.size()); } } printf("WALK M=%d walks %ld bells %ld halts %ld fail %ld maxB %ld first halt from B=%s\n",MM,walks,stp,h,fail,maxlen,hs.c_str()); return 1; } const char*res=halts?"haltreach":bad==1?"notuniform":bad==2?"longtail":i==st.size()?"CLOSED":"open"; printf("%s %s side=%d q=%c A=%s u=%s M=%d al=%ld g=%d states=%zu done=%zu maxB=%zu depth=%d haltdepth=%d levels=%d\n",tm.c_str(),res,f.side,'A'+f.q,f.A.c_str(),f.u.c_str(),MM,AL,gg,st.size(),i,mb,st.back().dep,hd,R.cnt); fflush(stdout); best=res; if(!strcmp(res,"CLOSED"))return 1; if(bad||now()-T0>LIM*3)break; if(!strcmp(res,"open")&&t>=4)break; }
    if(uni>=6||now()-T0>LIM*3)break; }
  if(!uni)printf("%s NORULE families=%zu best A=%s u=%s cnt=%d\n",tm.c_str(),G.size(),G[0].second.A.c_str(),G[0].second.u.c_str(),F[G[0].second].cnt); return 0; }
int main(int c,char**v){ for(int m:{0,1}){ MODE=m; printf("mode%d ",m); if(work(c,v))break; } }
