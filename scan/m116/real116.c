// collect the distinct clusters (defects closer than GT blocks) that occur in the real run
#include "bell116_lib.c"
typedef struct H2 { char*s; char t; ll first; struct H2*next; } H2; static H2 *hs[1<<20]; static ll nreal=0;
static void rec(char t,const char*s,int bell){ uint64_t h=(hsh(s)*31+t)&((1<<20)-1); for(H2*x=hs[h];x;x=x->next) if(x->t==t&&!strcmp(x->s,s)) return;
  H2*x=malloc(sizeof(H2)); x->s=sdup(s); x->t=t; x->first=bell; x->next=hs[h]; hs[h]=x; nreal++; printf("CL %d %c %s\n",bell,t,s); }
static void scan_clusters(int bell){
  static char buf[1<<16]; int st=0;
  for(int i=0;i<=m;i++){
    if(i==m || big_cmpll(g[i],GT)>=0){
      char t='M'; if(st==0) t='L'; if(i==m) t=(t=='L')?'X':'R';
      int n=0; for(int j=st;j<=i;j++){ int L=strlen(c[j]); memcpy(buf+n,c[j],L); n+=L; if(j<i){ ll gg=big_toll(g[j]); for(int q=0;q<gg;q++){memcpy(buf+n,BB,10);n+=10;} } } buf[n]=0;
      if(t!='X') rec(t,buf,bell);
      st=i+1; }
  }
}
int main(int argc,char**argv){
  int target=argc>1?atoi(argv[1]):300; quiet=1;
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
    scan_clusters(bell);
    if(formula_step()) continue;
    big bs; int r=window_sweep(&bs);
    if(r==1){ bell++; if(bell%100==0) fprintf(stderr,"bell %d distinct clusters %lld\n",bell,nreal); }
  }
  fprintf(stderr,"distinct clusters %lld\n",nreal);
}
