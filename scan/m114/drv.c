#define _GNU_SOURCE
// No. 114: runs the present countdown to its end. Thread 0 computes blocks (e,A,y) from the low b bits of p; thread 1 applies them to
// the whole number, chunk by chunk from file to file, keeping only the bits that can still matter. Checkpoint after every block.
#include "eng2.h"
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <math.h>
#include <pthread.h>
#include <malloc.h>
extern pthread_mutex_t wm; extern pthread_cond_t wc;
typedef struct { ulong np,bits,an,wn,atrunc,ztrunc,depth,stride; void*f; double*A,*B; } mulfix_struct;
int mulfix_init(mulfix_struct*,const ulong*,ulong,ulong,ulong); void mulfix_mul(mulfix_struct*,ulong*,const ulong*,ulong); ulong mulfix_capacity(ulong,ulong,ulong);
static void rssp(const char*w){ if(!getenv("RSS"))return; FILE*f=fopen("/proc/self/status","r");char l[200];while(fgets(l,200,f))if(!strncmp(l,"VmRSS",5)||!strncmp(l,"VmHWM",5)){l[strlen(l)-1]=0;fprintf(stderr,"%s %s; ",w,l);}fclose(f);fprintf(stderr,"\n");}
void mulfix_free(void);
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static char DIR_[200]; static u64 BL=1u<<24; static int DEP=25,NP=6; static double MARG=2e8; static int SEQ=1; /* SEQ: blocks and passes one after the other, both threads on each */ static u64 FSTOP=200000;
static u64 need(u64 f){ return (u64)((f*3.66772*1.0005+MARG)/64)+2; }
typedef struct {u64 i,f,e,rounds,N,res; int c,trunc;} st; // p = file X.i, N limbs; trunc: only the low N limbs are known
static void fname(char*s,u64 i){sprintf(s,"%s/X.%llu",DIR_,(unsigned long long)i);}
static void save(st*s){ char a[256],b[256]; sprintf(a,"%s/ckpt.tmp",DIR_);sprintf(b,"%s/ckpt",DIR_); FILE*f=fopen(a,"w"); fprintf(f,"%llu %llu %llu %llu %llu %llu %d %d\n",s->i,s->f,s->e,s->rounds,s->N,s->res,s->c,s->trunc); fflush(f);fsync(fileno(f));fclose(f);rename(a,b); }
static int load(st*s){ char b[256]; sprintf(b,"%s/ckpt",DIR_); FILE*f=fopen(b,"r"); if(!f)return 0; int r=fscanf(f,"%llu %llu %llu %llu %llu %llu %d %d",&s->i,&s->f,&s->e,&s->rounds,&s->N,&s->res,&s->c,&s->trunc); fclose(f); return r==8; }
static void rd(int fd,void*p,u64 n,u64 off){ char*q=p; while(n){ssize_t r=pread(fd,q,n>(1u<<30)?(1u<<30):n,off); if(r<=0){perror("read");exit(5);} q+=r;off+=r;n-=r;} }
static void wr(int fd,const void*p,u64 n,u64 off){ const char*q=p; while(n){ssize_t r=pwrite(fd,q,n>(1u<<30)?(1u<<30):n,off); if(r<=0){perror("write");exit(5);} q+=r;off+=r;n-=r;} }
static u64 mulp(u64 a,u64 b){return fold((u128)a*b);} static u64 pw8(u64 k){return 1ull<<((3*k)%61);} // 2^(64k)
// handoff
static struct {int ready; u64 i,f,rounds; int c; u64 bl; fmpz_t x;} FR; // front for thread 0
static struct {int ready; u64 bl; seg r; double t;} JB; // block for thread 1
static int done=0; static st S; static double t0idle=0,t1idle=0,tstart;
static int p_front(void*u){return FR.ready||done;} static int p_slot(void*u){return !JB.ready;} static int p_job(void*u){return JB.ready;}
static u64 blk_limbs(u64 f){ u64 b=(f-8)/64; return b<BL?b:BL; }
static void* thr0(void*u){ for(;;){ double t=now(); w_idle_until(0,p_front,0); t0idle+=now()-t; if(done)return u;
    u64 bl=FR.bl; int c=FR.c; fmpz_t x; fmpz_init(x); pthread_mutex_lock(&wm); fmpz_swap(x,FR.x); FR.ready=0; pthread_mutex_unlock(&wm);
    seg r; sinit(&r); t=now(); g(c,x,64*bl,&r); t=now()-t; fmpz_clear(x); rssp("block done"); if(SEQ){sh_free(0);sh_free(1);} malloc_trim(0); rssp("trimmed");
    double q=now(); w_idle_until(0,p_slot,0); t0idle+=now()-q; pthread_mutex_lock(&wm); JB.r=r;JB.bl=bl;JB.t=t;JB.ready=1; pthread_cond_broadcast(&wc); pthread_mutex_unlock(&wm); } }
static void put_front(int c,u64 f,const u64*lo,u64 n){ u64 bl=blk_limbs(f); if(n>bl)n=bl; while(n&&!lo[n-1])n--; pthread_mutex_lock(&wm); if(n)fmpz_set_ui_array(FR.x,lo,n);else fmpz_zero(FR.x); FR.c=c;FR.f=f;FR.bl=bl;FR.ready=1;pthread_cond_broadcast(&wc);pthread_mutex_unlock(&wm); }
int main(int ac,char**av){ // dir f0 [BL DEP NP MARG FSTOP maxblocks]
  strcpy(DIR_,av[1]); u64 f0=strtoull(av[2],0,10); if(ac>3)BL=strtod(av[3],0); if(ac>4)DEP=atoi(av[4]); if(ac>5)NP=atoi(av[5]); if(ac>6)MARG=strtod(av[6],0); if(ac>7)FSTOP=strtod(av[7],0); u64 maxb=ac>8?atoi(av[8]):~0ull;
  {extern int sh_np; sh_np=NP;} mktab();mkt4();sh_init(DEP);rssp("tables"); fmpz_init(FR.x); char fn[256],fo[256];
  if(!load(&S)){ S=(st){0,f0-14,0,40,1,0,1,0}; u64 x=3070256625843509549ull; S.res=fold(x); fname(fn,0); int fd=open(fn,O_CREAT|O_TRUNC|O_WRONLY,0644); wr(fd,&x,8,0); close(fd); save(&S); }
  tstart=now(); { u64 bl=blk_limbs(S.f),n=S.N<bl?S.N:bl; u64*lo=malloc(8*n+8); fname(fn,S.i); int fd=open(fn,O_RDONLY); rd(fd,lo,8*n,0); close(fd); put_front(S.c,S.f,lo,n); free(lo); }
  pthread_t th; pthread_create(&th,0,thr0,0);
  while(S.f>FSTOP && maxb--){ double t=now(); w_idle_until(1,p_job,0); double ti=now()-t; t1idle+=ti; seg r=JB.r; u64 bl=JB.bl; double tb=JB.t; pthread_mutex_lock(&wm);JB.ready=0;pthread_cond_broadcast(&wc);pthread_mutex_unlock(&wm); t=now();
    u64 rem=64*bl-r.e; fmpz_t A; fmpz_init(A); fmpz_mul_2exp(A,r.A,rem); fmpz_clear(r.A); u64 an=fmpz_size(A);
    u64 *Al=malloc(8*an); fmpz_get_ui_array(Al,an,A); fmpz_clear(A); u64 rA=res61(Al,an);
    if(r.loss>=S.f-4||rem>4000000){fprintf(stderr,"bad block\n");exit(6);}
    st Q={S.i+1,S.f-r.loss,S.e+r.e,S.rounds+r.rounds,0,0,r.c,0}; u64 nd=need(Q.f);
    u64 un=S.N>bl?S.N-bl:0; if(S.trunc&&S.N<bl){fprintf(stderr,"out of digits\n");exit(6);}
    u64 unu=un; int tr=S.trunc; if(unu>nd){unu=nd;tr=1;} // digits above are never needed
    u64 yn=fmpz_size(r.y),Cn=an+8; if(yn>Cn){fprintf(stderr,"y too long\n");exit(6);} u64*C=calloc(Cn,8); if(yn)fmpz_get_ui_array(C,yn,r.y); fmpz_clear(r.y);
    fname(fn,S.i);fname(fo,Q.i); int fi=open(fn,O_RDONLY),fd=open(fo,O_CREAT|O_TRUNC|O_RDWR,0644); u64 pos=0,rin=0,rout=0; int fronted=0; u64 w=0; mulfix_struct X; u64*z=NULL; u64 nbl=blk_limbs(Q.f);
    if(unu){ u64 cap=mulfix_capacity(NP,an,DEP); w=cap-an; w=w/2*2; if(w>unu)w=unu; if(!mulfix_init(&X,Al,an,w,NP)){fprintf(stderr,"mulfix_init an %llu w %llu\n",an,w);exit(6);} z=malloc(8*(an+w+16)); }
    rssp("mulfix ready"); free(Al); { u64 q=0; if(S.N){ u64 n=S.N<bl?S.N:bl; u64*lo=malloc(8*n); rd(fi,lo,8*n,0); q=res61(lo,n); free(lo);} rin=q; }
    while(pos<unu){ u64 cn=unu-pos<w?unu-pos:w; rd(fi,z,8*cn,8*(bl+pos)); if(pos+2*w<=unu)posix_fadvise(fi,8*(bl+pos+w),8*w,POSIX_FADV_WILLNEED); posix_fadvise(fi,0,8*(bl+pos+cn),POSIX_FADV_DONTNEED);
      u64 ru=res61(z,cn); rin=fold((u128)rin+mulp(ru,pw8(bl+pos))); mulfix_mul(&X,z,z,cn); if(mulp(ru,rA)!=res61(z,an+cn)){fprintf(stderr,"CHECK FAILED in chunk\n");exit(7);}
      memset(z+an+cn,0,8*8); if(mpn_add(z,z,an+cn+8,C,Cn)){fprintf(stderr,"carry\n");exit(6);} memcpy(C,z+cn,8*Cn);
      if(!SEQ&&!fronted&&pos==0&&cn>=nbl){fronted=1; if(Q.f>FSTOP)put_front(Q.c,Q.f,z,nbl);}
      wr(fd,z,8*cn,8*pos); rout=fold((u128)rout+mulp(res61(z,cn),pw8(pos))); pos+=cn; sync_file_range(fd,0,0,SYNC_FILE_RANGE_WRITE); posix_fadvise(fd,0,8*(pos>w?pos-w:0),POSIX_FADV_DONTNEED); }
    free(z); if(!getenv("NORES")&&unu==un&&rin!=S.res){fprintf(stderr,"CHECK FAILED: file %s\n",fn);exit(7);}
    if(!tr){ while(Cn&&!C[Cn-1])Cn--; u64 k=Cn; if(pos+k>nd){k=nd-pos;tr=1;} if(k){wr(fd,C,8*k,8*pos); rout=fold((u128)rout+mulp(res61(C,k),pw8(pos)));} pos+=k; }
    free(C); Q.N=pos;Q.res=rout;Q.trunc=tr; fsync(fd);
    if(SEQ)mulfix_free();
    if(!fronted&&Q.f>FSTOP){ u64 n=pos<nbl?pos:nbl; if(tr&&n<nbl){fprintf(stderr,"out of digits (front)\n");exit(6);} u64*lo=malloc(8*n+8); rd(fd,lo,8*n,0); put_front(Q.c,Q.f,lo,n); free(lo);}
    close(fi);close(fd); save(&Q); unlink(fn); S=Q; malloc_trim(0);
    if(getenv("DBGRES")||1){ printf("%llu f %llu e %llu rounds %llu limbs %llu%s | block %.1fs apply %.1fs | idle %.0f %.0f | total %.0fs loss/e %.7f\n",S.i,S.f,S.e,S.rounds,S.N,S.trunc?"t":"",tb,now()-t,t0idle,t1idle,now()-tstart,(double)(f0-14-S.f)/S.e); fflush(stdout); } }
  pthread_mutex_lock(&wm);done=1;pthread_cond_broadcast(&wc);pthread_mutex_unlock(&wm);
  printf("STOP i %llu f %llu rounds %llu c %d limbs %llu trunc %d\n",S.i,S.f,S.rounds,S.c,S.N,S.trunc); fflush(stdout); _exit(0); }
