/* space-time zooms of no. 177 around given events.
   input lines on stdin: T0 A B   (event step, erased cells A..B; window cells A-0.3L .. 20, steps T0-0.005T0 .. T0+0.05T0)
   output: zoomK.bin = ROWS x BINS bytes (255*fraction of 1s per bin) followed by ROWS int32 head bins and ROWS int64 steps */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N (1<<24)
#define ROWS 800
#define BINS 1000
#ifndef POST
#define POST 0.12
#endif
static unsigned char t[N];
typedef struct { long long t0,ts,te; long xa,xb; long long next; int row; unsigned char *img; int *hb; long long *stp; } Win;
int main(int c,char**v){
  const char*tm="1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC";
  int W[6][2],M[6][2],S[6][2];
  for(int s=0;s<6;s++)for(int r=0;r<2;r++){const char*q=tm+7*s+3*r; if(q[0]=='-'){S[s][r]=-1;continue;} W[s][r]=q[0]-'0';M[s][r]=q[1]=='R'?1:-1;S[s][r]=q[2]-'A';}
  Win w[20]; int nw=0; long long T0; long A,B;
  while(scanf("%lld %ld %ld",&T0,&A,&B)==3){ Win*x=&w[nw++]; long L=B-A+1; x->t0=T0;
    x->ts=T0-(long long)(0.005*T0)-20; if(x->ts<0)x->ts=0; x->te=T0+(long long)(POST*T0)+400;
    x->xa=A-(long)(0.3*L)-2; x->xb=20; x->row=0; x->next=x->ts;
    x->img=calloc(ROWS*BINS,1); x->hb=calloc(ROWS,sizeof(int)); x->stp=calloc(ROWS,sizeof(long long)); }
  long long i=0, last=w[nw-1].te; long p=N/2,st0=p; int s=0;
  long long nextany=w[0].ts;
  for(i=0;i<=last;i++){
    if(i>=nextany){ nextany=last+1;
      for(int k=0;k<nw;k++){ Win*x=&w[k];
        if(x->row<ROWS && i>=x->next){
          long width=x->xb-x->xa+1; int bins = width<BINS? width : BINS;
          for(int b=0;b<bins;b++){ long c0=x->xa+(long)((double)b*width/bins), c1=x->xa+(long)((double)(b+1)*width/bins); int ones=0;
            for(long q=c0;q<c1;q++) ones+=t[st0+q]; x->img[x->row*BINS+b]=(unsigned char)(255.0*ones/(c1-c0)+0.5); }
          long hp=p-st0; x->hb[x->row]= (hp>=x->xa&&hp<=x->xb)? (int)((double)(hp-x->xa)*bins/width) : -1;
          x->stp[x->row]=i; x->row++;
          long long span=x->te-x->ts; long long dt= span/ROWS; if(dt<1)dt=1; x->next=x->ts+(long long)x->row*dt;
        }
        if(x->row<ROWS && x->next<nextany) nextany=x->next; }
    }
    int r=t[p]; if(S[s][r]<0){printf("HALT\n");return 1;} t[p]=W[s][r]; p+=M[s][r]; s=S[s][r];
    if(p<16||p>N-16){printf("tape full\n");return 1;}
  }
  for(int k=0;k<nw;k++){ char fn[64]; sprintf(fn,"zoom%d.bin",k+1); FILE*f=fopen(fn,"wb");
    long width=w[k].xb-w[k].xa+1; int bins= width<BINS?width:BINS; int rows=w[k].row;
    fwrite(&rows,4,1,f); fwrite(&bins,4,1,f); fwrite(&w[k].xa,8,1,f); fwrite(&w[k].xb,8,1,f); fwrite(&w[k].t0,8,1,f);
    fwrite(w[k].img,1,ROWS*BINS,f); fwrite(w[k].hb,4,ROWS,f); fwrite(w[k].stp,8,ROWS,f); fclose(f); }
  printf("done at step %lld\n",i);
}
