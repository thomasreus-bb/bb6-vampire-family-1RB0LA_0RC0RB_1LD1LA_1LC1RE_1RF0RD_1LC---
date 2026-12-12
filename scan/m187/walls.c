// no. 187: run the TM from a given start tape, collect wall shapes at every R-instant
// usage: walls TAPE maxsteps   (TAPE = cells string; head starts on its first char in state A unless "@state:pos")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char*TM="1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF";
#define NS 100000
static char*seen[NS]; static long long cnt[NS]; static int nseen=0;
static void addw(const char*w,int len){ for(int i=0;i<nseen;i++) if((int)strlen(seen[i])==len && !strncmp(seen[i],w,len)){cnt[i]++;return;}
  if(nseen<NS){ seen[nseen]=strndup(w,len); cnt[nseen]=1; nseen++; } }
int main(int argc,char**argv){
  int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TM+s*7+b*3; if(p[0]=='-'){S[s][b]=-1;continue;} W[s][b]=p[0]-'0';M[s][b]=p[1]=='R'?1:-1;S[s][b]=p[2]-'A';}
  const char*init=argv[1]; long long N=atoll(argv[2]); int st=argc>3?argv[3][0]-'A':0; int hoff=argc>4?atoi(argv[4]):0;
  int L=1<<22; unsigned char*t=calloc(L,1); int base=L/2; int n=strlen(init); for(int i=0;i<n;i++) t[base+i]=init[i]-'0';
  int h=base+hoff,lo=base,hi=base+n; long long k=0, rinst=0; static char buf[1<<21];
  while(k<N){ int b=t[h],ns=S[st][b]; if(ns<0){ printf("HALT at step %lld\n",k); return 0; }
    t[h]=W[st][b]; h+=M[st][b]; st=ns; k++; if(h<lo)lo=h; if(h>hi)hi=h;
    if(st==3 && t[h]==1 && t[h-1]==1){ int r=h+1; while(r<=hi && !t[r]) r++; if(r>hi){ rinst++;
        // parse s = t[lo..h-2] right to left
        int e=h-2; while(e>=lo && 0) e--; int i=e;
        int first=lo; while(!t[first]) first++;
        while(i>=first){
          if(i-2>=first && t[i-2]==1 && t[i-1]==0 && t[i]==0){ i-=3; continue; }
          int j=i; // wall: remove chars until the remaining ends with 100 or reaches the left end
          while(j>=first && !(j-2>=first && t[j-2]==1 && t[j-1]==0 && t[j]==0)) j--;
          int len=i-j; if(j<first) { len=i-first+1; for(int q=0;q<len;q++) buf[q]='0'+t[first+q]; buf[len]=0; char tmp[64]; snprintf(tmp,64,"LEFT:"); char*w=malloc(len+6); strcpy(w,"LEFT:"); strcat(w,buf); addw(w,strlen(w)); free(w); break; }
          for(int q=0;q<len;q++) buf[q]='0'+t[j+1+q]; buf[len]=0; addw(buf,len); i=j; }
    } }
  }
  printf("steps %lld R-instants %lld\n",k,rinst);
  for(int i=0;i<nseen;i++) printf("%10lld %s\n",cnt[i],seen[i]);
}
