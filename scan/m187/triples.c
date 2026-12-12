#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF";
// record (left wall, block length mod 12, right wall) at R-instants, interior blocks only, standard digit walls
static char *wn[64]; static int nw=0; static long long C[64][64][12];
static int wid(const char*s,int len){ for(int i=0;i<nw;i++) if((int)strlen(wn[i])==len&&!strncmp(wn[i],s,len)) return i; if(nw<64){wn[nw]=strndup(s,len); return nw++;} return -1;}
int main(int argc,char**argv){ int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TM+s*7+b*3; if(p[0]=='-'){S[s][b]=-1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;S[s][b]=p[2]-'A';}
  long long N=atoll(argv[1]); int L=1<<23; unsigned char*t=calloc(L,1); int h=L/2,st=0,lo=h,hi=h; long long k=0; static char buf[64];
  int wl[100000],ws[100000],bl[100000];
  while(k<N){ int b=t[h]; t[h]=W[st][b]; h+=M[st][b]; st=S[st][b]; k++; if(h<lo)lo=h; if(h>hi)hi=h;
    if(st==3 && t[h]==1 && t[h-1]==1){ int r=h+1; while(r<=hi&&!t[r]) r++; if(r<=hi) continue;
      int first=lo; while(!t[first]) first++; int i=h-2, nwall=0, nb=0;
      // tokens right to left: blocks counted, walls identified
      int blk=0; int walls[2000],blks[2000],nt=0;
      while(i>=first+2){
        if(t[i-2]==1&&t[i-1]==0&&t[i]==0){ blk++; i-=3; continue; }
        int j=i; while(j>=first && !(j-2>=first && t[j-2]==1&&t[j-1]==0&&t[j]==0)) j--;
        if(j<first) break; int len=i-j; if(len>60) break; for(int q=0;q<len;q++) buf[q]='0'+t[j+1+q];
        if(nt<2000){ blks[nt]=blk; walls[nt]=wid(buf,len); nt++; } blk=0; i=j; }
      // walls[0] is the last wall; blks[q] = block to the right of walls[q]; block between walls[q+1] and walls[q] = blks[q+1]? 
      for(int q=0;q+1<nt;q++){ int wr=walls[q], wlft=walls[q+1], n=blks[q+1]; if(wr>=0&&wlft>=0) C[wlft][wr][n%12]++; }
    } }
  for(int a=0;a<nw;a++)for(int c=0;c<nw;c++){ long long s=0; for(int m=0;m<12;m++) s+=C[a][c][m]; if(s<50) continue;
    printf("%-10s %-10s:",wn[a],wn[c]); for(int m=0;m<12;m++) printf(" %lld",C[a][c][m]); printf("\n"); }
}
