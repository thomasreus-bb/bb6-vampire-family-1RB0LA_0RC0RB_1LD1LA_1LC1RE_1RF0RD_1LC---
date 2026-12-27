// law.cpp -- one front crossing a group of equal runs: arrivals, departures, new run length (for every r up to 2000)
#define LIB
#include "grp124.cpp"
int main(){ long bad=0; for(int r=2;r<=2000;r++) for(int f: {3,4}) for(int sh=0;sh<2;sh++) { W Q; front1(Q,L(1)); front1(Q,{A,r,1}); front1(Q,{G,r,12}); if(sh) front1(Q,{G,r-1,1}); Q.push_back(L(f)); Q.push_back(L(4));
  quiet=1; long h=r/2+1; W d; Out o; feed(Q,W2,(N)4*h*8,&o,1); // 8 walls
  N dep=0; bool w2=true; for(auto&x:o){dep+=x.second; if(!(x.first==W2)) w2=false;} strip(Q,d); size_t i=0; while(i<d.size()&&!(d[i].v==G&&d[i].k>=4)) i++;
  bool ok = w2 && dep==8*h && i<d.size() && d[i].r==4*(r/2)+2+r%2 ; if(!ok){ bad++; if(bad<6) printf("r=%d dep %s (h=%ld) w2 %d : %s\n",r,str(dep).c_str(),h,w2,show(W(d.rbegin(),d.rend())).c_str()); } }
 printf("bad %ld\n",bad); }
