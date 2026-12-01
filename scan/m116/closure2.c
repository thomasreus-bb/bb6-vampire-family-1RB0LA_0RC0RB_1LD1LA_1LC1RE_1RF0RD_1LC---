// closure116.c - closure analysis for no. 116 (1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB)
// A "cluster" is a group of defects whose gaps are all < GT blocks; clusters are separated by long gaps (>= GT).
// Types: L = contains the left end, M = middle, R = contains the right end word.
// Abstract moves (each one is a certified TM window, see README_bell116.md):
//   N : an arrival in a normal sweep (head comes from the left, returns normally)
//   B : an arrival in the Bell sweep (only for clusters the head passes)
//   merge: a long gap between two clusters shrinks below GT -> A B^s B with s in [GT+dmin, GT-1]
// Starting from the real tape after Bell 22, all clusters reachable by these moves are collected.
// If the set is finite and no window halts, no configuration of this kind can ever halt.
#include "bell116_lib.c"
#define MAXCL 400000
static char *cl[MAXCL]; static char ty[MAXCL]; static int tsn[MAXCL],tpq[MAXCL]; static int cur_sn=0,cur_pq=0; static ll nforbid=0,nviol=0; static int timing=0; static int par[MAXCL],how[MAXCL],pa[MAXCL],pb[MAXCL],psb[MAXCL]; static int curpar=-1,curhow=-1,cura=-1,curb=-1,curs=-1; static int elem=0; static int ncl=0, done_[MAXCL];
static int maxlen=2000;
typedef struct H { int id; struct H*next; } H; static H *hh[1<<20];
static int dmin=0,dmax=0; static ll nwins=0,nhalt=0,ntrap=0,ntoolong=0,nnotcanon=0;
static int add(char t,const char*s){
  uint64_t h=(hsh(s)*31+t)&((1<<20)-1);
  int sn= t=='L'?cur_sn:0, pq= t=='L'?cur_pq:0;
  for(H*x=hh[h];x;x=x->next) if(ty[x->id]==t && tsn[x->id]==sn && tpq[x->id]==pq && !strcmp(cl[x->id],s)) return x->id;
  if((int)strlen(s)>maxlen){ ntoolong++; return -1; }
  if(ncl>=MAXCL){ fprintf(stderr,"too many clusters\n"); exit(1); }
  cl[ncl]=sdup(s); ty[ncl]=t; tsn[ncl]=sn; tpq[ncl]=pq; done_[ncl]=0; par[ncl]=curpar; how[ncl]=curhow; pa[ncl]=cura; pb[ncl]=curb; psb[ncl]=curs; H*x=malloc(sizeof(H)); x->id=ncl; x->next=hh[h]; hh[h]=x; return ncl++;
}
static void build_units(char*dst,const char*out,Seg*cs,Seg*gs,int a,int b){ // units a..b with their gaps
  int n=0; for(int i=a;i<=b;i++){ memcpy(dst+n,out+cs[i].pos,cs[i].len); n+=cs[i].len; if(i<b){ for(int q=0;q<gs[i].len;q++){memcpy(dst+n,BB,10);n+=10;} } } dst[n]=0; }
// split units a..b at gaps >= GT and add the pieces
static void add_region(const char*out,Seg*cs,Seg*gs,int a,int b,char firstT,char lastT){
  static char buf[1<<16]; int st=a;
  for(int i=a;i<=b;i++){
    if(i==b || gs[i].len>=GT){
      char t='M'; if(st==a && firstT=='L') t='L'; if(i==b && lastT=='R') t=(t=='L')?'X':'R';
      if(t!='X'){ build_units(buf,out,cs,gs,st,i); add(t,buf); }
      st=i+1; }
  }
}
static int nunits(const char*s){ static Seg cs[4096],gs[4096]; return parse(s,strlen(s),cs,gs); }
static void chain(int id){ while(id>=0){ printf("   <- [%d] %c %s  via %s",id,ty[id],cl[id],how[id]==0?"N":how[id]==1?"Bell":how[id]==2?"merge":"seed"); if(how[id]==2) printf(" of %d + B^%d + %d",pa[id],psb[id],pb[id]); printf("\n"); if(how[id]==2){ chain(pa[id]); printf("   and\n"); id=pb[id]; } else id=par[id]; } }
static const char *E12="111111111111";
// one abstract move; mode 0 = normal arrival, 1 = Bell sweep. returns 1 if the head passed the cluster
static int move(int id,int mode){
  char t=ty[id]; const char*s=cl[id]; int L=strlen(s), L0=strlen(C0canon);
  char*w=malloc(L+L0+40*GT+64); int n=0; Gap gp[2]; int ng=0;
  if(t!='L'){ memcpy(w,C0canon,L0); n=L0; gp[ng].tpos=n; gp[ng].t=GT; ng++; for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;} }
  int cpos=n; memcpy(w+n,s,L); n+=L;
  if(t!='R'){ gp[ng].tpos=n; gp[ng].t=GT; ng++; for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;}
    const char*tail= mode? E12 : S3c; memcpy(w+n,tail,strlen(tail)); n+=strlen(tail); }
  w[n]=0; (void)cpos;
  char*out; int start,reach,crossed[2],blk[2]; ll st,bst; int res;
  jmp_buf jb; trap=&jb; int code=setjmp(jb);
  if(code){ trap=NULL; if(code==2){ nhalt++; printf("HALT: type %c cluster %s mode %d\n",t,s,mode); chain(id); } else { ntrap++; printf("TRAP %d: %s",code,traptext); } free(w); return -1; }
  res=runwin(w,n,-1,gp,ng,&out,&start,&st,&bst,&reach,crossed,blk); trap=NULL; nwins++;
  int passed = (t=='R')? res==1 : crossed[ng-1];
  if(mode==1 && res!=1){ free(out); free(w); return 0; }       // not a Bell sweep for this cluster
  if(t=='L'){
    int sn=tsn[id], pq=tpq[id];
    if(res==1){ int iv=sn+1; if(timing && pq && iv<=19){ if(mode==0) nviol++; else nforbid++; free(out); free(w); return passed; }
      cur_sn=0; cur_pq=(iv<=19); }
    else { cur_sn= sn+1>20?20:sn+1; cur_pq=pq; }
  }
  if(mode==0 && res==1 && t!='R'){ printf("unexpected Bell in normal mode: %c %s\n",t,s); }
  int Lo=strlen(out); static Seg cs[4096],gs[4096]; int k=parse(out,Lo,cs,gs);
  int f[2]; for(int q=0;q<ng;q++){ int mid=gp[q].tpos+5*GT-start; f[q]=-1;
    for(int i=0;i<k-1;i++) if(gs[i].pos<=mid && mid<gs[i].pos+10*gs[i].len){f[q]=i;break;}
    if(f[q]<0){ printf("long gap lost: %c %s\n",t,s); free(out); free(w); return -1; }
    int d=gs[f[q]].len-GT; if(d<dmin) dmin=d; if(d>dmax) dmax=d; }
  if(t!='L'){ if(cs[0].len!=L0 || memcmp(out,C0canon,L0)) nnotcanon++; }
  int a,b; char fT='M',lT='M';
  if(t=='L'){ a=0; b=f[0]; fT='L'; }
  else if(t=='M'){ a=f[0]+1; b=f[1]; }
  else { a=f[0]+1; b=k-1; lT='R'; }
  if(a<=b) add_region(out,cs,gs,a,b,fT,lT);
  free(out); free(w);
  return passed;
}
int main(int argc,char**argv){
  if(argc>1) maxlen=atoi(argv[1]); if(argc>2) elem=atoi(argv[2]); if(argc>3) timing=atoi(argv[3]);
  quiet=1;
  for(int s=0;s<6;s++)for(int b=0;b<2;b++){const char*p=TMs+s*7+b*3; if(p[0]=='-'){TN[s][b]=-1;continue;}
    TW[s][b]=p[0]-'0';TMv[s][b]=p[1]=='R'?1:-1;TN[s][b]=p[2]-'A';}
  ht=calloc(HB,sizeof(ME*));
  verify_rules();
  { char *c0=sdup("01111100");
    for(int it=0;it<10;it++){ int L0=strlen(c0); char w[4000]; int n=0; memcpy(w,c0,L0); n=L0; Gap gp[1]={{n,GT}};
      for(int q=0;q<GT;q++){memcpy(w+n,BB,10);n+=10;} memcpy(w+n,S3c,14); n+=14; w[n]=0;
      char*out; int start,reach,cr[1],bk[1]; ll st,bst; runwin(w,n,-1,gp,1,&out,&start,&st,&bst,&reach,cr,bk);
      Seg cs[8],gs[8]; parse(out,strlen(out),cs,gs); char*n0=sndup(out,cs[0].len); free(out);
      if(!strcmp(n0,c0) && start==-2){ free(n0); break; } free(c0); c0=n0; }
    C0canon=c0; }
  // seed: real tape at the first sweep start after Bell 22
  { int NT=1<<16; unsigned char*t=calloc(NT,1); int h=NT/2,s=0,mn=h,nb=0; ll k=0;
    while(1){ int b=t[h]; t[h]=TW[s][b]; int ns=TN[s][b]; h+=TMv[s][b]; s=ns; k++; if(h<mn){ mn=h; if(s==1) nb++; if(s==3&&nb>=22) break; } }
    int hi=NT-1; while(!t[hi]) hi--; int L=hi-h+1; char*str=malloc(L+1); for(int i=0;i<L;i++) str[i]='0'+t[h+i]; str[L]=0;
    static Seg cs[4096],gs[4096]; int kk=parse(str,L,cs,gs); cur_sn=0; cur_pq=0; add_region(str,cs,gs,0,kk-1,'L','R'); }
  printf("seed clusters: %d\n",ncl);
  int changed=1, round=0;
  while(changed){
    changed=0; round++;
    for(int i=0;i<ncl;i++){ if(done_[i]) continue; done_[i]=1; changed=1;
      curpar=i; curhow=0; int p=move(i,0); if(p==1 && ty[i]!='R'){ curhow=1; move(i,1);} }
    // merges among all pairs (A in L/M, B in M/R) for s in [GT+dmin, GT-1]
    static char buf[1<<17]; int n0=ncl;
    for(int a=0;a<n0;a++){ if(ty[a]=='R') continue; if(elem && nunits(cl[a])>2) continue; if(elem && ty[a]=='M' && nunits(cl[a])>1) continue;
      for(int b=0;b<n0;b++){ if(ty[b]=='L') continue; if(elem && nunits(cl[b])>(ty[b]=='R'?2:1)) continue;
        for(int sb=GT+dmin; sb<GT; sb++){
          int la=strlen(cl[a]); if(la+10*sb+(int)strlen(cl[b])>maxlen){ ntoolong++; continue; }
          memcpy(buf,cl[a],la); int n=la; for(int q=0;q<sb;q++){memcpy(buf+n,BB,10);n+=10;} strcpy(buf+n,cl[b]);
          char t=(ty[a]=='L')?'L':(ty[b]=='R'?'R':'M'); if(ty[a]=='L'&&ty[b]=='R') continue;
          int before=ncl; curhow=2; cura=a; curb=b; curs=sb; cur_sn=tsn[a]; cur_pq=tpq[a]; add(t,buf); if(ncl>before) changed=1; } } }
    int nl=0,nm=0,nr=0; for(int i=0;i<ncl;i++){ if(ty[i]=='L')nl++; else if(ty[i]=='M')nm++; else nr++; }
    printf("round %d: clusters %d (L %d, M %d, R %d), windows %lld, forbidden Bells %lld, pair-violations %lld, halts %lld, traps %lld, too long %lld, dmin %d dmax %d, left end not canonical %lld\n",
      round,ncl,nl,nm,nr,nwins,nforbid,nviol,nhalt,ntrap,ntoolong,dmin,dmax,nnotcanon); fflush(stdout);
    if(ncl>200000) break;
  }
  return 0;
}
