// quick116.c - can two quick Bells follow each other?  (no. 116)
// Part 1: run the Bell simulator; at every quick Bell record
//   (a) the left part: exact cells from the left end up to the first gap >= 60 blocks,
//   (b) whether the 3 rightmost defects before E are X/Y with gaps >= 40 blocks (then the counter cannot overflow
//       within 69 sweeps after the regular Bell: E needs 2 arrivals -> rank 1 must pass twice -> >= 6 arrivals
//       -> rank 2 passes >= 6 times -> >= 20 arrivals -> rank 3 passes >= 20 times -> >= 69 arrivals).
// Part 2: for every distinct left part, run the TM exactly for 60 sweeps on  left part · B^60 · (Y · B^20)^6 · E
//   (the right side only has to send the head back normally) and check that no new leftmost cell is reached in state B.
#include "bell116_lib.c"
typedef struct Q { char*s; int cnt, first; struct Q*next; } Q; static Q *qs=NULL; static int nq=0;
static int badright=0, nquick=0;
static void record(int n){
  if(!(m>=1 && big_cmpll(g[0],GT)<0 && strcmp(c[1],"1111001111"))) return;
  nquick++;
  static char buf[1<<16]; int len=0; int i=0;
  for(;;){ int L=strlen(c[i]); memcpy(buf+len,c[i],L); len+=L; if(i==m || big_cmpll(g[i],60)>=0) break;
    ll gg=big_toll(g[i]); for(int q=0;q<gg;q++){memcpy(buf+len,BB,10);len+=10;} i++; }
  buf[len]=0;
  int ok = m>=4;
  for(int k=1;k<=3 && ok;k++){ const char*u=c[m-k]; if(strcmp(u,"111100111100")&&strcmp(u,"11110011001100")) ok=0; if(big_cmpll(g[m-k],40)<0) ok=0; }
  if(!ok){ badright++; printf("right side condition fails at Bell %d\n",n); }
  for(Q*x=qs;x;x=x->next) if(!strcmp(x->s,buf)){ x->cnt++; return; }
  Q*x=malloc(sizeof(Q)); x->s=sdup(buf); x->cnt=1; x->first=n; x->next=qs; qs=x; nq++;
}
static int check_left(const char*s,int *sweeps_done){
  static char tape[1<<17]; int n=0; int L=strlen(s); memcpy(tape,s,L); n=L;
  for(int q=0;q<60;q++){memcpy(tape+n,BB,10);n+=10;}
  for(int k=0;k<6;k++){ memcpy(tape+n,"111100111100",12); n+=12; for(int q=0;q<20;q++){memcpy(tape+n,BB,10);n+=10;} }
  memcpy(tape+n,"1111001111",10); n+=10;
  int pad=4000, cap=n+2*pad; unsigned char*cl=calloc(cap,1); for(int i=0;i<n;i++) cl[pad+i]=tape[i]-'0';
  int h=pad,st=3,mn=pad,sw=0; ll k=0; int bell=0;
  while(sw<60){ int b=cl[h],ns=TN[st][b]; if(ns<0){ printf("HALT!\n"); free(cl); return -1; }
    cl[h]=TW[st][b]; h+=TMv[st][b]; st=ns; k++;
    if(h<mn){ mn=h; if(st==1){ bell=1; break; } if(st==3) sw++; }
    if(h>=cap-2||h<2){ printf("tape overflow\n"); free(cl); return -1; }
    if(k>2000000000LL){ printf("too long\n"); free(cl); return -1; } }
  free(cl); *sweeps_done=sw; return bell;
}
int main(int argc,char**argv){
  int target=argc>1?atoi(argv[1]):1200; quiet=1;
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TMs+s*7+b*3; if(p[0]=='-'){TN[s][b]=-1;continue;}
    TW[s][b]=p[0]-'0';TMv[s][b]=p[1]=='R'?1:-1;TN[s][b]=p[2]-'A';}
  ht=calloc(HB,sizeof(ME*)); verify_rules();
  { char *c0=sdup("01111100");
    for(int it=0;it<10;it++){ int L0=strlen(c0); char w[4000]; int n=0; memcpy(w,c0,L0); n=L0; Gap gp[1]={{n,GT}};
      for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;} memcpy(w+n,S3c,14); n+=14; w[n]=0;
      char*out; int start,reach,cr[1],bk[1]; ll st,bst; runwin(w,n,-1,gp,1,&out,&start,&st,&bst,&reach,cr,bk);
      Seg cs[8],gs[8]; parse(out,strlen(out),cs,gs); char*n0=sndup(out,cs[0].len); free(out);
      if(!strcmp(n0,c0) && start==-2){ free(n0); break; } free(c0); c0=n0; }
    C0canon=c0; }
  { int s3=get_entry(S3c,0); tauS3=ent[s3].cost; }
  int NT=1<<16; unsigned char*t=calloc(NT,1); int h=NT/2, s=0, mn=h, nb=0; ll k=0;
  while(1){ int b=t[h],ns=TN[s][b]; t[h]=TW[s][b]; h+=TMv[s][b]; s=ns; k++; if(h<mn){ mn=h; if(s==1) nb++; if(s==3 && nb>=22) break; } }
  { int hi=NT-1; while(t[hi]==0) hi--; int L=hi-h+1; char*str=malloc(L+1); for(int i=0;i<L;i++) str[i]='0'+t[h+i]; str[L]=0;
    Seg cs[MAXU],gs[MAXU]; int kk=parse(str,L,cs,gs); m=kk-1;
    for(int i=0;i<kk;i++){ c[i]=sndup(str+cs[i].pos,cs[i].len); if(i<kk-1) g[i]=big_ll(gs[i].len); }
    lo=big_ll(h-NT/2); steps=big_ll(k); }
  sweeps_bell=big_ll(0); int bell=22;
  while(bell<target){
    if(formula_step()) continue;
    big bs; int r=window_sweep(&bs);
    if(r==1){ bell++; record(bell); }
  }
  printf("quick Bells %d, distinct left parts %d, right-side condition failed %d times\n",nquick,nq,badright);
  int fails=0;
  for(Q*x=qs;x;x=x->next){ int sw=0; int r=check_left(x->s,&sw);
    printf("left part first at Bell %d, seen %d times, length %d cells: %s after %d sweeps\n",x->first,x->cnt,(int)strlen(x->s),r==0?"no further Bell":"BELL/ERROR",sw);
    if(r!=0) fails++; }
  printf("left parts with a second Bell within 60 sweeps: %d\n",fails);
}
