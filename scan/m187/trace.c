#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF";
int main(int argc,char**argv){ int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TM+s*7+b*3; if(p[0]=='-'){S[s][b]=-1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;S[s][b]=p[2]-'A';}
  const char*init=argv[1]; long long N=atoll(argv[2]); int st=argv[3][0]-'A'; int hoff=atoi(argv[4]); int keep=atoi(argv[5]);
  int L=1<<22; unsigned char*t=calloc(L,1); int base=L/2; int n=strlen(init); for(int i=0;i<n;i++) t[base+i]=init[i]-'0';
  int h=base+hoff,lo=base,hi=base+n; long long k=0; char**ring=calloc(keep,sizeof(char*)); long long*rs=calloc(keep,8); int ri=0;
  while(k<N){ int b=t[h],ns=S[st][b];
    if(ns<0){ printf("HALT at step %lld, state %c reading %d at %d\n",k,'A'+st,b,h-base);
      for(int q=0;q<keep;q++){ int x=(ri+q)%keep; if(ring[x]) printf("R@%lld %s\n",rs[x],ring[x]); }
      printf("NOW     "); for(int i=lo;i<=hi;i++){ if(i==h)putchar('['); putchar('0'+t[i]); if(i==h)putchar(']'); } printf("\n"); return 0; }
    t[h]=W[st][b]; h+=M[st][b]; st=ns; k++; if(h<lo)lo=h; if(h>hi)hi=h;
    if(st==3 && t[h]==1 && t[h-1]==1){ int r=h+1; while(r<=hi && !t[r]) r++; if(r>hi){ free(ring[ri]); ring[ri]=malloc(hi-lo+3); int q=0; for(int i=lo;i<=hi;i++) ring[ri][q++]='0'+t[i]; ring[ri][q]=0; rs[ri]=k; ri=(ri+1)%keep; } }
  } printf("no halt\n"); }
