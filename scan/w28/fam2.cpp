// own accelerated run of the family of id 65140: two binary counters around the head in state B; runs of counts are jumped, all else cell by cell
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>
#include <gmpxx.h>
using namespace std; typedef mpz_class Z;
int D[6][2][3]; vector<unsigned char> T(6000000,0); long O=2000000,p=O,lo=O,hi=O; int s; long pB=0;
static bool stp(){int*q=D[s][T[p]]; if(q[0]<0)return false; T[p]=q[0];p+=q[1];s=q[2];if(p<lo)lo=p;if(p>hi)hi=p;return true;}
int main(int c,char**v){const char*t=v[1];s=v[2][0]-'A';long maxr=atol(v[3]);long maxw=atol(v[4]);bool mir=c>5&&v[5][0]=='m';bool plain=c>6;
 for(int i=0;i<6;i++)for(int b=0;b<2;b++){const char*q=t+i*7+b*3;if(q[0]=='-')D[i][b][0]=-1;else{D[i][b][0]=q[0]-'0';D[i][b][1]=(q[1]=='R')!=mir?1:-1;D[i][b][2]=q[2]-'A';}}
 int B=v[2][1]?v[2][1]-'A':1; // letter that plays state B
 long rounds=0;double steps=0;long work=0;long trans=0; Z total=0; long next=1; long far_=0,rwl=1; double best=0; long cnt[6]={0};
 for(;;){ if(s==B&&T[p-1]==0&&T[p-2]==1){ pB=p; // parse left
   vector<int> L; long q=p-1; bool ok=true; for(;;){ if(T[q]==0&&T[q-1]==0){ok=false;break;} if(T[q]==1&&T[q-1]==0){ // end marker 1 then blank
        bool blank=true; if(q-1>=lo)for(long z=q-1;z>=lo&&z>q-40;z--)if(T[z]){blank=false;break;} ok=blank; break;} if(T[q]==0&&T[q-1]==1){L.push_back(1);q-=2;continue;} if(T[q]==1&&T[q-1]==1){L.push_back(0);q-=2;continue;} }
   // the lowest digit is the pair (0,1) left of the head: fixed '0 1' in front, digits behind it
   if(ok&&L.size()>=1&&L[0]==1){ vector<int> R; long e=p; while(T[hi]==0&&hi>p)hi--; bool open=false; long need=L.size()+3; for(;;){R.push_back(T[e]); if(e>hi){ if((long)R.size()>need){open=true;break;} e+=3; continue;} if(T[e+1]||T[e+2])break; e+=3; }
     // k = digits L[1..], low first
     Z k=0,cc=0; string a; for(long i=L.size()-1;i>=1;i--)a+=char('0'+L[i]); if(a.empty())a="0"; k=Z(a,2); a.clear(); for(long i=R.size()-1;i>=0;i--)a+=char('0'+R[i]); cc=Z(a,2); Z room=(Z(1)<<R.size())-1-cc; Z n=k<room?k:room; 
     if(k==0){rounds++; long lw=(p-lo),rw=0; while(T[hi]==0&&hi>p)hi--; rw=hi-p; { double f=rwl>300?(double)(far_)/rwl:0; if(f>best)best=f; if(rwl>300){cnt[0]++;for(int z=1;z<6;z++)cnt[z]+=f>z*0.15;} far_=0; rwl=rw; } if(rounds>=next||rounds>=maxr||rw+lw>maxw){if(rounds>=next&&0||rounds>=maxr||rw+lw>maxw)printf("round %ld: left %ld cells, right %ld cells, steps ~2^%zu, other events %ld\n",rounds,lw,rw,mpz_sizeinbase(total.get_mpz_t(),2),trans); if(rounds>=maxr||rw+lw>maxw)printf(" deepest reach right / width: %.3f ; rounds %ld, reach >15%%:%ld >30%%:%ld >45%%:%ld >60%%:%ld >75%%:%ld\n",best,cnt[0],cnt[1],cnt[2],cnt[3],cnt[4],cnt[5]);fflush(stdout);next=next<20?next+1:next*5/4;} if(rounds>=maxr||rw+lw>maxw)return 0; }
     else trans++;
     if(n>1){ n-=1; k-=n;cc+=n;total+=n; for(size_t i=1;i<L.size();i++){int b=mpz_tstbit(k.get_mpz_t(),i-1); long z=p-1-2*(long)i; T[z]=b?0:1;} for(size_t i=0;i<R.size();i++){long z=p+3*(long)i; T[z]=mpz_tstbit(cc.get_mpz_t(),i); if(z>hi&&T[z])hi=z;} } } }
  total+=1; {long bb=p;(void)bb;} if(s!=B||1){ if(p-pB>far_)far_=p-pB; } if(!stp()){printf("HALT after %ld rounds, steps ~2^%zu\n",rounds,mpz_sizeinbase(total.get_mpz_t(),2));return 0;}
  if(++work>30000000000ll){puts("work limit");return 0;} } }
