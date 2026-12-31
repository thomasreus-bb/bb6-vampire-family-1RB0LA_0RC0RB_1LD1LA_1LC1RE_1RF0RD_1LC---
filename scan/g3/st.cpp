// mode r: space-time diagram as PPM (time down, one pixel per cell); mode m: Bell measure of both tape ends
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
using namespace std; typedef long long ll;
int D[6][2][3]; const char*tm_;
static void load(const char*t){for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*q=t+i*7+b*3;if(q[0]=='-')D[i][b][0]=-1;else{D[i][b][0]=q[0]-'0';D[i][b][1]=q[1]=='R'?1:-1;D[i][b][2]=q[2]-'A';}}}
int main(int c,char**v){ load(v[2]); ll N=atoll(v[3]); const long SZ=1<<26; unsigned char*T=(unsigned char*)calloc(SZ,1); long O=SZ/2,p=O,lo=p,hi=p;int s=0;
 if(v[1][0]=='r'){ long W=atol(v[4]);int H=atoi(v[5]); ll n=0; for(;n<N;n++){int*q=D[s][T[p]];if(q[0]<0)break;T[p]=q[0];p+=q[1];s=q[2];if(p<lo)lo=p;if(p>hi)hi=p;if(hi-lo+1>=W)break;}
  ll tot=n; long L=lo,w=hi-lo+1; memset(T+lo-2,0,w+4); p=O;s=0; long sc=max(1l,W/w); FILE*f=fopen(v[6],"wb"); fprintf(f,"P6 %ld %d 255\n",w*sc,H); vector<unsigned char> row(w*sc*3); int y=0; ll nx=0;
  for(n=0;n<=tot&&y<H;n++){ while(y<H&&n==nx){ for(long x=0;x<w;x++){unsigned char*g=&row[x*sc*3];int b=T[L+x];for(int z=0;z<sc;z++){g[3*z]=255;g[3*z+1]=b?165:255;g[3*z+2]=b?0:255;}} fwrite(row.data(),1,row.size(),f);y++;nx=(ll)((__int128)tot*y/H); if(nx<=n)nx=n+1; }
   int*q=D[s][T[p]];if(q[0]<0)break;T[p]=q[0];p+=q[1];s=q[2]; }
  for(;y<H;y++)fwrite(row.data(),1,row.size(),f); fclose(f); printf("%s %lld %ld\n",v[2],tot,w); return 0; }
 // measure
 vector<pair<ll,long>> R[2]; ll n=0; for(;n<N;n++){int*q=D[s][T[p]];if(q[0]<0)break;T[p]=q[0];p+=q[1];s=q[2]; if(p<lo){lo=p;R[0].push_back({n,O-lo});} else if(p>hi){hi=p;R[1].push_back({n,hi-O});} if(p<4||p>SZ-4)break;}
 printf("%s steps %lld width %ld",v[2],n,hi-lo+1);
 for(int d=0;d<2;d++){ auto&r=R[d]; r.push_back({n,0}); vector<double> lt,lw; vector<long> cnt; long last=0; double maxrel=0; for(size_t i=0;i+1<r.size();i++){ if(r[i].first<2000){last=i;continue;} double rel=(double)(r[i+1].first-r[i].first)/r[i].first; if(rel>0.06){lt.push_back(log((double)r[i].first));lw.push_back(r[i].second);cnt.push_back(i-last);last=i;} }
   // consecutive pauses with >=8 records in between = a growth section
   int bells=0; double sl=0,sl2=0; int k=0; double pr=0; string g; for(size_t i=0;i<cnt.size();i++)if(cnt[i]>=8){bells++; if(pr>0){double q=lt[i]-pr;sl+=q;sl2+=q*q;k++;} pr=lt[i]; char b[40];snprintf(b,40," %.0f",lw[i]);g+=b;}
   double m=k?sl/k:0,sd=k>1?sqrt(max(0.0,sl2/k-m*m)):0; long half=0; for(auto&x:r)if(x.first<n/4)half=x.second; double ex=(half>0&&r.size()>1)?log((double)r[r.size()-2].second/half)/log(4.0):0;
   printf(" | %c ext %ld exp %.2f bells %d pauses %zu ratio %.2f sd %.2f:%s",d?'R':'L',r.size()>1?r[r.size()-2].second:0,ex,bells,cnt.size(),exp(m),sd,g.substr(0,90).c_str()); }
 puts(""); }
