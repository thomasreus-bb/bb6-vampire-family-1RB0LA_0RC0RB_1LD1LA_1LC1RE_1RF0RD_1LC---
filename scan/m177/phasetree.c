/* phasetree.c -- no. 177: list every phase of a unit in a gap (Thomas Reus' f1/f11/f12 view).
   A cycle start is: state A, head on a 0, to the left 0^g (1 <= g <= GMAX) and then a 1, to the right a unit
   (10)^x 00 (10)^y 110 0 1^w 0.  Consecutive cycle starts of the same unit (same right end, g - 6, y - 1)
   form one phase.  Output, one line per phase:
     P start_step end_step gapleft unit_right_end g0 x0 y0 w0 cycles g1 x1 y1 w1
   gapleft = cell of the first 0 of the gap (identifies the gap).  The main unit at the left end (blank to the
   left) is reported with g0 = -1.   usage: phasetree MAXSTEPS > out */
#include <stdio.h>
#include <stdlib.h>
#define N (1<<24)
#define GMAX 4000000
static unsigned char t[N];
int main(int c,char**v){ const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC"; int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  long long max=atoll(v[1]),i; long p=N/2,st0=p,lo=p; int s=0;
  /* current phase */
  int act=0; long long ps=0,pe=0; long pgl=0,pend=0,pg0=0,px0=0,py0=0,pw0=0,pg=0,px=0,py=0,pw=0,pk=0;
  for(i=0;i<max;i++){ int r=t[p]; if(S[s][r]<0){printf("HALT %lld\n",i);return 0;} t[p]=W[s][r]; p+=M[s][r]; s=S[s][r]; if(p<lo)lo=p;
    if(p<64||p>N-64){fprintf(stderr,"tape full at %lld\n",i);break;}
    if(s!=0||t[p]!=0||t[p+1]!=1||t[p+2]!=0) continue;
    long k=p-1,g=0; while(k>=lo&&t[k]==0&&g<GMAX){g++;k--;}
    long gl; if(k<lo) { g=-1; gl=lo; } else { if(g>=GMAX||g<1) continue; gl=k+1; }
    long q=p+1,x=0; while(t[q]==1&&t[q+1]==0){x++;q+=2;} if(!(t[q]==0&&t[q+1]==0)||x<1) continue; q+=2;
    long y=0; while(t[q]==1&&t[q+1]==0){y++;q+=2;} if(!(t[q]==1&&t[q+1]==1&&t[q+2]==0&&t[q+3]==0)) continue; q+=4;
    long w=0; while(t[q]==1){w++;q++;} if(t[q]!=0) continue;
    long end=q-st0;
    if(act && end==pend && y==py-1 && (g==-1 ? pg==-1 : g==pg-6)){ pg=g;px=x;py=y;pw=w;pk++;pe=i+1; continue; }
    if(act) printf("P %lld %lld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n",ps,pe,pgl,pend,pg0,px0,py0,pw0,pk,pg,px,py,pw);
    act=1; ps=pe=i+1; pgl= g==-1? -1000000000L : gl-st0; pend=end; pg0=pg=g; px0=px=x; py0=py=y; pw0=pw=w; pk=0;
  }
  if(act) printf("P %lld %lld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n",ps,pe,pgl,pend,pg0,px0,py0,pw0,pk,pg,px,py,pw);
  printf("END %lld\n",i);
}
