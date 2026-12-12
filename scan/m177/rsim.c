/* rsim.c -- fast simulator for no. 177 that works only with proved rules exported by rulesim.py.

   The rules (loop/chain rules, piece rules, macro rules) are learned and proved in rulesim.py and written
   with --export; this program applies them on the run-length tape (runs 0^n, 1^n, (10)^n) exactly like
   rulesim.py does: the matching rule with the best rank is applied, a chain rule as often as possible at
   once, steps evaluated from the rule's polynomial (exact, big integers).
   When no rule matches, it makes single machine steps and writes the place where this piece started to a
   dump file (the 40 runs on each side of the head); `rulesim.py --load BOOK --learn DUMP` proves piece rules
   from these dumps, so the next run needs no single step there.

   usage: rsim RULES SECONDS [DUMPFILE [MAXDUMPS]]
   counts in 128 bits (checked below 1e37), steps in 1024 bits. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef __int128 i128; typedef unsigned __int128 u128; typedef unsigned long long u64; typedef long long ll;

/* ---------------- big integers: sign + magnitude, 16 x 64 bits ---------------- */
#define NW 16
typedef struct { int neg; u64 w[NW]; } Big;
static void bzero_(Big*a){ memset(a,0,sizeof *a); }
static int bmag_cmp(const Big*a,const Big*b){ for(int i=NW-1;i>=0;i--){ if(a->w[i]!=b->w[i]) return a->w[i]<b->w[i]?-1:1; } return 0; }
static void bmag_add(Big*r,const Big*a,const Big*b){ u128 c=0; for(int i=0;i<NW;i++){ c+=(u128)a->w[i]+b->w[i]; r->w[i]=(u64)c; c>>=64; } if(c){fprintf(stderr,"big overflow\n");exit(3);} }
static void bmag_sub(Big*r,const Big*a,const Big*b){ /* |a|>=|b| */ u128 br=0; for(int i=0;i<NW;i++){ u128 x=(u128)a->w[i]-b->w[i]-br; r->w[i]=(u64)x; br=(x>>64)?1:0; } }
static void badd(Big*a,const Big*b){ /* a += b, signed */
  if(a->neg==b->neg){ bmag_add(a,a,b); return; }
  if(bmag_cmp(a,b)>=0){ bmag_sub(a,a,b); } else { Big t; bmag_sub(&t,b,a); t.neg=b->neg; *a=t; }
  int z=1; for(int i=0;i<NW;i++) if(a->w[i]) z=0; if(z) a->neg=0; }
static void bmul_u128(Big*a,u128 m){ /* |a| *= m */
  u64 m0=(u64)m, m1=(u64)(m>>64); Big r; memset(&r,0,sizeof r); r.neg=a->neg;
  u128 c=0; for(int i=0;i<NW;i++){ c+=(u128)a->w[i]*m0+r.w[i]; r.w[i]=(u64)c; c>>=64; } if(c){fprintf(stderr,"big overflow\n");exit(3);}
  if(m1){ c=0; for(int i=0;i+1<NW;i++){ c+=(u128)a->w[i]*m1+r.w[i+1]; r.w[i+1]=(u64)c; c>>=64; } }
  *a=r; }
static void bmul_i128(Big*a,i128 m){ if(m<0){ a->neg=!a->neg; m=-m; } bmul_u128(a,(u128)m); }
static u64 bdiv_u64(Big*a,u64 d){ u128 r=0; for(int i=NW-1;i>=0;i--){ u128 cur=(r<<64)|a->w[i]; a->w[i]=(u64)(cur/d); r=cur%d; } return (u64)r; }
static void bset_i128(Big*a,i128 v){ bzero_(a); if(v<0){a->neg=1; v=-v;} a->w[0]=(u64)v; a->w[1]=(u64)((u128)v>>64); }
static char* bstr(const Big*a0){ static char buf[4][400]; static int k=0; char*b=buf[k=(k+1)%4]; Big a=*a0; char tmp[400]; int n=0;
  int z=1; for(int i=0;i<NW;i++) if(a.w[i]) z=0; if(z){ strcpy(b,"0"); return b; }
  while(1){ int z2=1; for(int i=0;i<NW;i++) if(a.w[i]) z2=0; if(z2) break; u64 r=bdiv_u64(&a,10); tmp[n++]='0'+(int)r; }
  int p=0; if(a0->neg) b[p++]='-'; while(n) b[p++]=tmp[--n]; b[p]=0; return b; }
static char* sci(const Big*a){ static char buf[4][64]; static int k=0; char*b=buf[k=(k+1)%4]; char*s=bstr(a); int n=strlen(s);
  if(n<=6) snprintf(b,64,"%s",s); else snprintf(b,64,"%c.%c%ce%d",s[0],s[1],s[2],n-1); return b; }

/* ---------------- tape ---------------- */
typedef struct __attribute__((packed)) { unsigned char t; i128 n; } Run;      /* t: 0 = Z (0^n), 1 = O (1^n), 2 = T ((10)^n) */
typedef struct { Run*a; long n, cap; } Stack;
static Stack Ls, Rs; static int st=0, face=1;
static const i128 LIMIT=(i128)1000000000000000000LL*(i128)10000000000000000000ULL;
static void spush_raw(Stack*S,int t,i128 c){ if(S->n==S->cap){ S->cap=S->cap?S->cap*2:1024; S->a=realloc(S->a,S->cap*sizeof(Run)); if(!S->a){fprintf(stderr,"no memory\n");exit(2);} } S->a[S->n].t=t; S->a[S->n].n=c; S->n++; }
static void spush(Stack*S,int t,i128 c){
  if(c==0) return; if(c<0||c>LIMIT){ fprintf(stderr,"count out of range\n"); exit(2); }
  if(S->n==0 && t==0) return;
  if(S->n>0 && S->a[S->n-1].t==t){ S->a[S->n-1].n+=c; return; }
  spush_raw(S,t,c); }
static void dectop(Stack*S){ if(--S->a[S->n-1].n==0) S->n--; }
static int popbit(Stack*S,int right){ if(S->n==0) return 0; int t=S->a[S->n-1].t; dectop(S);
  if(t==0) return 0; if(t==1) return 1; if(right){ spush(S,0,1); return 1; } spush(S,1,1); return 0; }
static void pushbit(Stack*S,int right,int b){
  if(right){ if(b==0){ spush(S,0,1); return; } if(S->n>0&&S->a[S->n-1].t==0){ dectop(S); spush(S,2,1); return; } spush(S,1,1); }
  else { if(b==1){ spush(S,1,1); return; } if(S->n>0&&S->a[S->n-1].t==1){ dectop(S); spush(S,2,1); return; } spush(S,0,1); } }
/* machine */
static int TW[6][2],TD[6][2],TS[6][2];
static void parse_tm(const char*tm){ for(int s=0;s<6;s++)for(int r=0;r<2;r++){ const char*q=tm+7*s+3*r;
  if(q[0]=='-'){TS[s][r]=-1;continue;} TW[s][r]=q[0]-'0'; TD[s][r]=q[1]=='R'?1:-1; TS[s][r]=q[2]-'A'; } }
static Big steps;
static int base_step(void){ int b= face==1? popbit(&Rs,1) : popbit(&Ls,0); if(TS[st][b]<0) return 0;
  int w=TW[st][b], d=TD[st][b]; st=TS[st][b];
  if(d==1){ pushbit(&Ls,0,w); face=1; } else { pushbit(&Rs,1,w); face=-1; }
  Big one; bset_i128(&one,1); badd(&steps,&one); return 1; }

/* ---------------- rules ---------------- */
typedef struct { int t, kind; ll a, mn, md, rs; } Pat;        /* kind 0: count == a; 1: count = mn+rs+md*v_a */
typedef struct { int t; ll c; int nt; int var[16]; ll coef[16]; } Out;
typedef struct { ll coef; int deg; int idx[12]; } Term;
typedef struct { int rid, rank, st, face, Lend, Rend, nst, nface, chain, nv, level;
  int nLp, nRp, nLo, nRo; Pat *Lp, *Rp; Out *Lo, *Ro; ll *delta; ll D; int nterm; Term*term; long long uses; } Rule;
static Rule*rules; static int nrules;
static int *bucket[6][2][4][4], bcount[6][2][4][4];
static void readpat(FILE*f,int*n,Pat**P){ fscanf(f,"%d",n); *P=calloc(*n+1,sizeof(Pat)); for(int i=0;i<*n;i++){ char k[4]; Pat*p=&(*P)[i];
  fscanf(f,"%d %3s %lld %lld %lld %lld",&p->t,k,&p->a,&p->mn,&p->md,&p->rs); p->kind = k[0]=='g'; } }
static void readout(FILE*f,int*n,Out**O){ fscanf(f,"%d",n); *O=calloc(*n+1,sizeof(Out)); for(int i=0;i<*n;i++){ Out*o=&(*O)[i];
  fscanf(f,"%d %lld %d",&o->t,&o->c,&o->nt); if(o->nt>16){fprintf(stderr,"too many terms\n");exit(2);} for(int j=0;j<o->nt;j++) fscanf(f,"%d %lld",&o->var[j],&o->coef[j]); } }
static void load_rules(const char*fn){
  FILE*f=fopen(fn,"r"); if(!f){perror(fn);exit(1);} fscanf(f,"%d",&nrules); rules=calloc(nrules,sizeof(Rule));
  for(int i=0;i<nrules;i++){ Rule*r=&rules[i]; char tag[4];
    fscanf(f,"%3s %d %d %d %d %d %d %d %d %d %d %d",tag,&r->rid,&r->rank,&r->st,&r->face,&r->Lend,&r->Rend,&r->nst,&r->nface,&r->chain,&r->nv,&r->level);
    readpat(f,&r->nLp,&r->Lp); readpat(f,&r->nRp,&r->Rp); readout(f,&r->nLo,&r->Lo); readout(f,&r->nRo,&r->Ro);
    r->delta=calloc(r->nv+1,sizeof(ll)); char tok[64];
    if(r->chain){ for(int j=0;j<r->nv;j++) fscanf(f,"%lld",&r->delta[j]); } else fscanf(f,"%63s",tok);
    fscanf(f,"%lld %d",&r->D,&r->nterm); r->term=calloc(r->nterm+1,sizeof(Term));
    for(int j=0;j<r->nterm;j++){ Term*t=&r->term[j]; fscanf(f,"%lld %d",&t->coef,&t->deg); if(t->deg>12){fprintf(stderr,"degree\n");exit(2);} for(int q=0;q<t->deg;q++) fscanf(f,"%d",&t->idx[q]); }
    int fa = r->face==1;
    int lt = r->nLp? r->Lp[r->nLp-1].t : 3, rt = r->nRp? r->Rp[r->nRp-1].t : 3;
    int*cnt=&bcount[r->st][fa][lt][rt]; bucket[r->st][fa][lt][rt]=realloc(bucket[r->st][fa][lt][rt],(*cnt+1)*sizeof(int)); bucket[r->st][fa][lt][rt][(*cnt)++]=i; }
  fclose(f); }
static int matchside(Stack*S,Pat*P,int n,int end,i128*env){
  if(S->n<n) return 0; if(end && S->n!=n) return 0;
  for(int i=0;i<n;i++){ Run*x=&S->a[S->n-n+i]; Pat*p=&P[i]; if(x->t!=p->t) return 0;
    if(p->kind==0){ if(x->n!=p->a) return 0; }
    else { i128 e=x->n-p->mn-p->rs; if(e<0||e%p->md) return 0; env[p->a]=e/p->md; } }
  return 1; }
static int match(Rule*r,i128*env){ if(r->st!=st||r->face!=face) return 0;
  return matchside(&Ls,r->Lp,r->nLp,r->Lend,env) && matchside(&Rs,r->Rp,r->nRp,r->Rend,env); }
static void evalpoly(Rule*r,i128*vals,Big*out){ Big acc; bzero_(&acc);
  for(int j=0;j<r->nterm;j++){ Term*t=&r->term[j]; Big m; bset_i128(&m,t->coef); for(int q=0;q<t->deg;q++) bmul_i128(&m,vals[t->idx[q]]); badd(&acc,&m); }
  if(acc.neg){ fprintf(stderr,"negative steps in rule %d\n",r->rid); exit(4); }
  if(r->D!=1){ u64 rem=bdiv_u64(&acc,(u64)r->D); if(rem){ fprintf(stderr,"steps not integral in rule %d\n",r->rid); exit(4);} }
  *out=acc; }
static void apply(Rule*r,i128*env){
  i128 last[64], vals[65]; int nv=r->nv; i128 k=1;
  if(r->chain){ int first=1; for(int v=0;v<nv;v++) if(r->delta[v]<0){ i128 kv=env[v]/(-r->delta[v])+1; if(first||kv<k){k=kv;first=0;} } }
  for(int v=0;v<nv;v++){ vals[v]=env[v]; last[v]= r->chain? env[v]+(k-1)*r->delta[v] : env[v]; }
  vals[nv]=k;
  Big add; evalpoly(r,vals,&add); badd(&steps,&add);
  Ls.n-=r->nLp; Rs.n-=r->nRp;
  for(int i=0;i<r->nLo;i++){ Out*o=&r->Lo[i]; i128 c=o->c; for(int j=0;j<o->nt;j++) c+=(i128)o->coef[j]*last[o->var[j]]; spush(&Ls,o->t,c); }
  for(int i=0;i<r->nRo;i++){ Out*o=&r->Ro[i]; i128 c=o->c; for(int j=0;j<o->nt;j++) c+=(i128)o->coef[j]*last[o->var[j]]; spush(&Rs,o->t,c); }
  st=r->nst; face=r->nface; r->uses++; }
static Rule* find(i128*env){
  int fa=face==1, lt=Ls.n?Ls.a[Ls.n-1].t:3, rt=Rs.n?Rs.a[Rs.n-1].t:3;
  int keys[4][2]={{lt,rt},{3,rt},{lt,3},{3,3}}; Rule*best=NULL; static i128 tmp[64];
  for(int q=0;q<4;q++){ int dup=0; for(int p=0;p<q;p++) if(keys[p][0]==keys[q][0]&&keys[p][1]==keys[q][1]) dup=1; if(dup) continue;
    int a=keys[q][0], b=keys[q][1]; int c=bcount[st][fa][a][b]; int*B=bucket[st][fa][a][b];
    for(int i=0;i<c;i++){ Rule*r=&rules[B[i]]; if(best && r->rank>=best->rank) continue; if(match(r,tmp)){ best=r; memcpy(env,tmp,sizeof(i128)*(r->nv+1)); } } }
  return best; }

/* main-phase starts (state A, facing left, nothing to the left, tape 1000 (10)^y ... to the right), for comparison
   with rg177 --reach (reach_mainphases.txt) */
static char* d128(i128 v);
static FILE*envf=NULL; static FILE*winf=NULL; static long long winevery=1000; static long long envmax=20000;
static i128 lastmain=-1; static int nmain=0; static FILE*mainf=NULL;
static void main_check(void){
  if(!(st==0&&face==-1&&Ls.n==0&&Rs.n>0)) return;
  int bits[4], nb=0; long i=Rs.n-1; i128 off=0;
  while(nb<4 && i>=0){ Run*x=&Rs.a[i]; i128 len= x->t==2? 2*x->n : x->n;
    for(; off<len && nb<4; off++) bits[nb++]= x->t==0?0: x->t==1?1: (off%2==0);
    if(off>=len){ i--; off=0; } }
  if(nb<4||bits[0]!=1||bits[1]||bits[2]||bits[3]) return;
  /* pairs after: the cursor is at run i, offset off */
  i128 y=0;
  while(i>=0){ Run*x=&Rs.a[i]; if(x->t==2 && off==0){ y+=x->n; i--; continue; } break; }
  if(y<1||y==lastmain) return; lastmain=y; nmain++;
  if(mainf) fprintf(mainf,"main phase %d | step %s | y %s\n",nmain,bstr(&steps),d128(y)); }
static char* d128(i128 v){ static char buf[4][50]; static int k=0; char*b=buf[k=(k+1)%4]; char t[50]; int n=0; int neg=v<0; if(neg)v=-v; if(!v)t[n++]='0'; while(v){t[n++]='0'+(int)(v%10); v/=10;} int p=0; if(neg)b[p++]='-'; while(n)b[p++]=t[--n]; b[p]=0; return b; }

int main(int c,char**v){
  if(c<3){ fprintf(stderr,"usage: rsim RULES SECONDS [DUMPFILE [MAXDUMPS]]\n"); return 1; }
  parse_tm("1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC");
  if(getenv("RSIM_MAIN")) mainf=fopen(getenv("RSIM_MAIN"),"w");
  if(getenv("RSIM_WINLOG")){ winf=fopen(getenv("RSIM_WINLOG"),"w"); if(getenv("RSIM_WINEVERY")) winevery=atoll(getenv("RSIM_WINEVERY")); }
  if(getenv("RSIM_ENVLOG")) envf=fopen(getenv("RSIM_ENVLOG"),"w");   /* rule id and variable values, first 20000 uses per rule */
  load_rules(v[1]); double secs=atof(v[2]); FILE*df= c>3? fopen(v[3],"w") : NULL; long maxd= c>4? atol(v[4]) : 2000;
  printf("%d rules loaded\n",nrules);
  long long stopat = getenv("RSIM_ACTIONS")? atoll(getenv("RSIM_ACTIONS")) : 0;
  /* snapshots: RSIM_SNAP="a1,a2,..." (action numbers, increasing), RSIM_SNAPBASE=file prefix */
  long long snapact[64]; int nsnap=0, isnap=0; const char*snapbase=getenv("RSIM_SNAPBASE")?getenv("RSIM_SNAPBASE"):"snap";
  if(getenv("RSIM_SNAP")){ char buf[1024]; strncpy(buf,getenv("RSIM_SNAP"),1023); buf[1023]=0; for(char*p=strtok(buf,",");p&&nsnap<64;p=strtok(NULL,",")) snapact[nsnap++]=atoll(p); }
  bzero_(&steps); clock_t t0=clock(); long long actions=0, singles=0, pieces=0, dumps=0; double lastp=0;
  int seg_n=0; char segbuf[20000]; int seglen=0; Big segstep; int segst=0, segface=0;
  i128 env[65];
  for(;;){
    Rule*r=find(env);
    if(r){
      if(seg_n){ pieces++;
        if(df && dumps<maxd){ fprintf(df,"D %s %d %d %d %s\n",bstr(&segstep),segst,segface,seg_n,segbuf); dumps++;
          if(dumps<=30) printf("uncovered piece of %d single steps at step %s (written to the dump file)\n",seg_n,bstr(&segstep)); }
        seg_n=0; }
      if(envf && r->uses < envmax){ fprintf(envf,"%d",r->rid); for(int q=0;q<r->nv;q++) fprintf(envf," %s",d128(env[q])); fprintf(envf,"\n"); }
      apply(r,env); if(mainf) main_check();
    } else {
      if(seg_n==0){ /* remember the place: 40 runs each side, top first */
        segstep=steps; segst=st; segface=face; seglen=0;
        int k= Ls.n<40?Ls.n:40; seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen,"%d",k);
        for(int i=0;i<k;i++){ Run*x=&Ls.a[Ls.n-1-i]; seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen," %d %s",x->t,d128(x->n)); }
        seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen," %c",Ls.n<=40?'B':'U');
        k= Rs.n<40?Rs.n:40; seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen," %d",k);
        for(int i=0;i<k;i++){ Run*x=&Rs.a[Rs.n-1-i]; seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen," %d %s",x->t,d128(x->n)); }
        seglen+=snprintf(segbuf+seglen,sizeof segbuf-seglen," %c",Rs.n<=40?'B':'U'); }
      if(!base_step()){ printf("HALT at step %s\n",bstr(&steps)); break; }
      singles++; seg_n++; if(mainf) main_check();
      if(seg_n>5000){ printf("more than 5000 single steps in one piece at step %s: stopping\n",bstr(&steps)); break; }
    }
    actions++;
    if(nsnap && actions==snapact[isnap]){ /* whole tape, left to right: runs as t:count, head marked */
      char fn[256]; snprintf(fn,sizeof fn,"%s.%d.txt",snapbase,isnap); FILE*sf=fopen(fn,"w");
      fprintf(sf,"actions %lld step %s state %d face %d\n",actions,bstr(&steps),st,face);
      for(long i=0;i<Ls.n;i++) fprintf(sf,"%d %s\n",Ls.a[i].t,d128(Ls.a[i].n));
      fprintf(sf,"H\n");
      for(long i=Rs.n-1;i>=0;i--) fprintf(sf,"%d %s\n",Rs.a[i].t,d128(Rs.a[i].n));
      fclose(sf); printf("snapshot %d at step %s written to %s\n",isnap,sci(&steps),fn); fflush(stdout);
      if(++isnap>=nsnap) nsnap=0; }
    if(winf && actions%winevery==0){ /* the 40 runs nearest the head on each side, top first; B = end of tape */
      int k=Ls.n<40?Ls.n:40; fprintf(winf,"L %d",k); for(int i=0;i<k;i++){ Run*x=&Ls.a[Ls.n-1-i]; fprintf(winf," %d %s",x->t,d128(x->n)); } fprintf(winf," %c",Ls.n<=40?'B':'U');
      k=Rs.n<40?Rs.n:40; fprintf(winf," R %d",k); for(int i=0;i<k;i++){ Run*x=&Rs.a[Rs.n-1-i]; fprintf(winf," %d %s",x->t,d128(x->n)); } fprintf(winf," %c\n",Rs.n<=40?'B':'U'); }
    if(stopat && actions>=stopat){ u64 h=1469598103934665603ULL; const u64 P=2305843009213693951ULL;
      for(long i=0;i<Ls.n;i++){ h=(u64)(((u128)h*1000003ULL+Ls.a[i].t+1)%P); h=(u64)(((u128)h*1000003ULL+(u64)(Ls.a[i].n%P))%P); }
      h=(h*7+12345)%P;
      for(long i=0;i<Rs.n;i++){ h=(u64)(((u128)h*1000003ULL+Rs.a[i].t+1)%P); h=(u64)(((u128)h*1000003ULL+(u64)(Rs.a[i].n%P))%P); }
      printf("after %lld actions: step %s state %d face %d runs %ld/%ld fingerprint %llu\n",actions,bstr(&steps),st,face,Ls.n,Rs.n,h); break; }
    if((actions&0xFFFF)==0){ double el=(double)(clock()-t0)/CLOCKS_PER_SEC;
      if(el-lastp>=30){ lastp=el; printf("progress: %.0f s, step %s, %lld actions, %lld single machine steps in %lld uncovered pieces, runs %ld\n",el,sci(&steps),actions,singles,pieces,Ls.n+Rs.n); fflush(stdout); }
      if(el>secs) break; }
  }
  double el=(double)(clock()-t0)/CLOCKS_PER_SEC;
  printf("stopped at step %s (%s) after %lld actions, %.1f s; %lld single machine steps in %lld uncovered pieces; runs %ld\n",bstr(&steps),sci(&steps),actions,el,singles,pieces,Ls.n+Rs.n);
  for(int i=0;i<nrules;i++) if(rules[i].uses) printf("  rule #%d used %lld x\n",rules[i].rid,rules[i].uses);
  if(df) fclose(df);
  return 0; }
