#include <gmp.h>
// No. 114 (bbchallenge 279): the countdown as a walk on ONE number.
// After a round k4 -> k4 the two numbers satisfy n = 2p + c, c in {1,3}. From one such "renewal" to a later one
//      p = x + 2^e u   ->   p' = y + A u        (A odd, e = number of low bits used)
// g(): x = low b bits of p; runs as many whole segments as these bits decide; returns e <= b, A, y, form c, rounds, loss.
#pragma once
#include "blk.h"
typedef struct {u64 e,rounds,loss; int c; fmpz_t A,y;} seg;
static void sinit(seg*r){fmpz_init(r->A);fmpz_init(r->y);} static void sclear(seg*r){fmpz_clear(r->A);fmpz_clear(r->y);}
typedef struct {u64 e,rounds,loss; int c; u128 A,y;} wseg;

typedef struct {u64 A,y;} tent; // A: bits 0..47 A, 48.. e, 53.. rounds(5), 58.. loss(5);  y: bits 0..62, bit 63 = (c==3)
#define TB 16
static tent *TAB;
// one segment on machine words; v = low rem bits (+ known higher part). returns 1 and updates if decided and in range
static inline int seg1(int*c,u128*v,int*rem,u128*Aseg,u64*r_,u64*l_){
  if(*rem<1)return 0; u128 n=2**v+*c,p=*v,AN=1,AP=2; int s=1,rm=*rem-1; u64 r=0,l=0;
  for(;;){ const rule*t=&T[s][(unsigned)n&3]; u128 m=n>>2;
    n=m*t->a+p*t->b+t->c; p=m*t->a2+p*t->b2+t->c2;
    u128 a1=AN*t->a+AP*t->b; AP=AN*t->a2+AP*t->b2; AN=a1; r++; l+=t->l;
    int ren=(s==1&&t->s==1); s=t->s;
    if((n>>121)||(p>>121)||(AP>>121)||(AN>>121)) return 0;
    if(ren) break;
    if(rm<2) return 0; 
    rm-=2; AP*=4; }
  *c=(int)(u64)(n-2*p);*v=p;*rem=rm;*Aseg=AP;*r_=r;*l_=l; return 1; }
static void mktab(void){ TAB=malloc(sizeof(tent)*(2ull<<TB)); 
  for(int c0=0;c0<2;c0++)for(u64 x=0;x<(1ull<<TB);x++){ int c=c0?3:1,rem=TB; u128 v=x,A=1,a; u64 R=0,L=0,r,l;
    while(rem&&seg1(&c,&v,&rem,&a,&r,&l)){A*=a;R+=r;L+=l;}
    if(A>>48||v>>63||R>31||L>31){fprintf(stderr,"table range\n");exit(4);}
    TAB[(u64)c0<<TB|x]=(tent){(u64)A|(u64)(TB-rem)<<48|R<<53|L<<58,(u64)v|(u64)(c==3)<<63}; } }
static inline void window(int c,u64 x,int rem0,wseg*o){
  u128 v=x,A=1; int rem=rem0; u64 R=0,L=0;
  for(;;){
    if(rem>=TB){ const tent*t=&TAB[(u64)(c==3)<<TB|((u64)v&((1<<TB)-1))]; int e=t->A>>48&31;
      if(e){ u64 a=t->A&((1ull<<48)-1); u128 A2; if(__builtin_mul_overflow(A,(u128)a,&A2)||(A2>>121))break;
        u128 h=v>>TB; // v < 2^121 always
        if((v>>64)&&((u64)(v>>64)>>(57))) break;
        u128 hv; if(__builtin_mul_overflow(h<<(TB-e),(u128)a,&hv)||(hv>>121))break;
        v=hv+(t->y&~(1ull<<63)); A=A2; c=(t->y>>63)?3:1; rem-=e; R+=t->A>>53&31; L+=t->A>>58&31; continue; } }
    u128 a,v1=v; int c1=c,rm=rem; u64 r,l; if(!seg1(&c1,&v1,&rm,&a,&r,&l))break;
    u128 A2; if(__builtin_mul_overflow(A,a,&A2)||(A2>>121))break;
    A=A2;v=v1;c=c1;rem=rm;R+=r;L+=l; }
  o->e=rem0-rem;o->rounds=R;o->loss=L;o->c=c;o->A=A;o->y=v; }
// one segment with big numbers, for the rare long ones
static int slowseg(int c,const fmpz_t x,u64 b,seg*o){
  fmpz_t n,p,an,ap,m,q; fmpz_init(n);fmpz_init(p);fmpz_init_set_ui(an,1);fmpz_init_set_ui(ap,2);fmpz_init(m);fmpz_init(q);
  fmpz_set(p,x);fmpz_mul_2exp(n,x,1);fmpz_add_ui(n,n,c); u64 rem=b,r=0,l=0; int s=1,ok=0;
  while(1){ if(r==0){if(rem<1)break;rem-=1;} else {if(rem<2)break;rem-=2;fmpz_mul_2exp(ap,ap,2);}
    const rule*t=&T[s][fmpz_fdiv_ui(n,4)]; fmpz_fdiv_q_2exp(m,n,2);
    fmpz_mul_ui(n,m,t->a);fmpz_addmul_ui(n,p,t->b);fmpz_add_ui(n,n,t->c);
    fmpz_mul_ui(p,p,t->b2);fmpz_addmul_ui(p,m,t->a2);fmpz_add_ui(p,p,t->c2);
    fmpz_mul_ui(q,an,t->a);fmpz_addmul_ui(q,ap,t->b);fmpz_mul_ui(ap,ap,t->b2);fmpz_addmul_ui(ap,an,t->a2);fmpz_swap(an,q); r++;l+=t->l;
    int ren=(s==1&&t->s==1); s=t->s; if(ren){ok=1;break;} }
  if(ok){fmpz_submul_ui(n,p,2);o->c=fmpz_get_ui(n);fmpz_set(o->A,ap);fmpz_set(o->y,p);o->e=b-rem;o->rounds=r;o->loss=l;}
  fmpz_clear(n);fmpz_clear(p);fmpz_clear(an);fmpz_clear(ap);fmpz_clear(m);fmpz_clear(q); return ok; }
#ifndef BB
#define BB 2048
#endif
#define NL (4*BB/64+8)

// ---- products with check mod 2^61-1; large ones in the FFT with shared tables; helper thread for the A product ----
void sh_init(ulong);void sh_mul(int,ulong*,const ulong*,ulong,const ulong*,ulong);void sh_free(int);int w_post(int,void(*)(void*),void*);void w_join(int);void w_idle_until(int,int(*)(void*),void*);
#define M61 ((1ull<<61)-1)
static inline u64 fold(u128 x){u64 r=(u64)(x&M61)+(u64)(x>>61); r=(r&M61)+(r>>61); return r>=M61?r-M61:r;}
static u64 res61(const u64*a,u64 n){ // sum a_i 2^(64 i) mod M61, 2^64 = 8 ; four lanes, 2^256 = 2^12
  u64 r[4]={0,0,0,0}; u64 k=n&~3ull; for(u64 i=k;i-->0;){ if((i&3)==3){ for(int q=3;q>=0;q--){u64 x=a[i-3+q]; u64 v=((r[q]<<12)&M61)+(r[q]>>49)+(x&M61)+(x>>61); r[q]=(v&M61)+(v>>61);} i-=3; } }
  u64 t=0; for(int q=3;q>=0;q--)t=fold((u128)t*8+r[q]); u64 top=0; for(u64 i=n;i-->k;)top=fold((u128)top*8+fold(a[i]));
  u64 pw=1; u64 e=(3*k)%61; pw=1ull<<e; return fold((u128)top*pw%M61+t); }
static double chk_n=0;
static void rawmul(int who,u64*z,const u64*a,u64 an,const u64*b,u64 bn){ sh_mul(who,z,a,an,b,bn);
  if(fold((u128)res61(a,an)*res61(b,bn))!=res61(z,an+bn)){fprintf(stderr,"CHECK FAILED in a product of %llu x %llu limbs\n",(unsigned long long)an,(unsigned long long)bn);exit(7);} }
mpz_ptr _fmpz_promote(fmpz_t);void _fmpz_demote_val(fmpz_t);
#define FFTL 3000   // limbs of the smaller factor from which rawmul is used
typedef struct {int who;u64*z;const u64*a,*b;u64 an,bn;} mjob; static void mrun(void*v){mjob*J=v;rawmul(J->who,J->z,J->a,J->an,J->b,J->bn);}
static mjob mprep(int who,fmpz_t z,const fmpz_t a,const fmpz_t b){ mjob J; J.who=who;J.an=fmpz_size(a);J.bn=fmpz_size(b);J.a=mpz_limbs_read(COEFF_TO_PTR(*a));J.b=mpz_limbs_read(COEFF_TO_PTR(*b)); mpz_ptr m=_fmpz_promote(z); J.z=mpz_limbs_write(m,J.an+J.bn); return J; }
static void mfin(fmpz_t z,mjob*J){ mpz_limbs_finish(COEFF_TO_PTR(*z),J->an+J->bn); _fmpz_demote_val(z); }
static int bigp(const fmpz_t a,const fmpz_t b){return fmpz_size(a)>FFTL&&fmpz_size(b)>FFTL;}
static void mulc(fmpz_t z,const fmpz_t a,const fmpz_t b){ if(bigp(a,b)){mjob J=mprep(0,z,a,b);mrun(&J);mfin(z,&J);} else fmpz_mul(z,a,b); } // z not a,b
#define PARL 12000
#define PARH 7000000 // memory: the helper's own FFT buffer stays small
static inline void compose(seg*r,seg*q,u64 rem){ // r: state with y; q ran on the low rem bits of r->y
  if(!q->e)return; fmpz_t u,A,w; fmpz_init(u);fmpz_init(A);fmpz_init(w); fmpz_fdiv_q_2exp(u,r->y,rem);
  if(bigp(r->A,q->A)&&bigp(u,q->A)&&fmpz_size(q->A)>PARL&&fmpz_size(q->A)<PARH){ mjob J=mprep(1,A,r->A,q->A),K=mprep(0,w,q->A,u); int hh=w_post(0,mrun,&J); mrun(&K); if(hh)w_join(0); else {J.who=0;mrun(&J);} mfin(A,&J);mfin(w,&K); }
  else { mulc(A,r->A,q->A); mulc(w,q->A,u); }
  fmpz_swap(A,r->A);fmpz_clear(A);fmpz_clear(u); fmpz_mul_2exp(r->y,w,rem-q->e); fmpz_clear(w); fmpz_add(r->y,r->y,q->y);
  r->e+=q->e;r->rounds+=q->rounds;r->loss+=q->loss;r->c=q->c; }
static void base1(int c,const fmpz_t x,u64 b,seg*o){
  u64 X[NL],A[NL],t[NL+4]; int xn,An=1; A[0]=1; xn=fmpz_size(x); if(xn)fmpz_get_ui_array(X,xn,x);
  u64 rem=b; o->rounds=o->loss=0; 
  while(rem){ int w=rem<64?rem:64; u64 lo=xn?X[0]:0; if(w<64)lo&=(1ull<<w)-1; wseg q; window(c,lo,w,&q); if(!q.e){ if(w<64)break; // a segment of more than 64 bits
      fmpz_t z;fmpz_init(z); if(xn)fmpz_set_ui_array(z,X,xn); fmpz_t lz;fmpz_init(lz);fmpz_fdiv_r_2exp(lz,z,rem); seg k; sinit(&k); int ok=slowseg(c,lz,rem,&k);
      if(ok){ fmpz_fdiv_q_2exp(lz,z,rem);fmpz_mul(lz,lz,k.A);fmpz_mul_2exp(lz,lz,rem-k.e);fmpz_add(z,k.y,lz); xn=fmpz_size(z);fmpz_get_ui_array(X,xn,z); fmpz_set_ui_array(lz,A,An);fmpz_mul(lz,lz,k.A);An=fmpz_size(lz);fmpz_get_ui_array(A,An,lz); rem-=k.e;c=k.c;o->rounds+=k.rounds;o->loss+=k.loss; }
      sclear(&k);fmpz_clear(z);fmpz_clear(lz); if(!ok||An>NL-6||xn>NL-6)break; continue; }
    // u = X >> w
    u64*U; int un; if(w==64){U=X+1;un=xn>0?xn-1:0;}else{ if(xn){mpn_rshift(X,X,xn,w);} U=X;un=xn;} while(un&&!U[un-1])un--;
    u64 a[2]={(u64)q.A,(u64)(q.A>>64)}; int aln=a[1]?2:1; int tn=0;
    if(un){ if(un>=aln)mpn_mul(t,U,un,a,aln);else mpn_mul(t,a,aln,U,un); tn=un+aln; int sh=w-q.e; if(sh){ t[tn]=mpn_lshift(t,t,tn,sh); tn++; } }
    while(tn<3)t[tn++]=0; u64 y[2]={(u64)q.y,(u64)(q.y>>64)}; t[tn]=mpn_add(t,t,tn,y,2); tn++; while(tn&&!t[tn-1])tn--;
    memcpy(X,t,8*tn); xn=tn;
    if(An>=aln)mpn_mul(t,A,An,a,aln);else mpn_mul(t,a,aln,A,An); An+=aln; while(!t[An-1])An--; memcpy(A,t,8*An);
    rem-=q.e;c=q.c;o->rounds+=q.rounds;o->loss+=q.loss; if(An>NL-6||xn>NL-6)break; }
  o->e=b-rem;o->c=c;fmpz_set_ui_array(o->A,A,An); if(xn)fmpz_set_ui_array(o->y,X,xn);else fmpz_zero(o->y);
}

// ---- fast base case: 4 rounds per table step on two numbers, 32 rounds per 64-bit window ----
typedef struct {uint16_t m11,k12,m21,k22; uint32_t yn,yp; uint8_t s,l; } t4;  // n' = yn + m11 (n>>8) + k12 (p>>5)
static t4 *T4;
static void mkt4(void){ T4=malloc(sizeof(t4)*6*256*32);
  for(int s0=0;s0<6;s0++)for(int n0=0;n0<256;n0++)for(int p0=0;p0<32;p0++){ u64 v[3][2]={{n0,p0},{n0+256,p0},{n0,p0+32}}; int s=0,l=0;
    for(int k=0;k<3;k++){ s=s0;l=0; u64 n=v[k][0],p=v[k][1]; for(int i=0;i<4;i++){const rule*t=&T[s][n&3];u64 m=n>>2;n=m*t->a+p*t->b+t->c;p=m*t->a2+p*t->b2+t->c2;l+=t->l;s=t->s;} v[k][0]=n;v[k][1]=p; }
    t4*e=&T4[(s0*256+n0)*32+p0]; e->yn=v[0][0];e->yp=v[0][1];e->m11=v[1][0]-v[0][0];e->m21=v[1][1]-v[0][1];e->k12=v[2][0]-v[0][0];e->k22=v[2][1]-v[0][1];e->s=s;e->l=l; } }
static void mpair(u64*z,int*zn,const u64*a,int an,const u128 A,const u64*b,int bn,const u128 B,const u128 y){ // z = a*A + b*B + y
  static __thread u64 t[NL+8]; u64 w[2]; int n=(an>bn?an:bn)+3;
  w[0]=A;w[1]=A>>64; if(an==0)memset(z,0,8*n);else{ if(an>=2)mpn_mul(z,a,an,w,2);else{u64 q[2]={a[0],0};u128 l=(u128)q[0]*w[0],h=(u128)q[0]*w[1]+(l>>64);z[0]=l;z[1]=h;z[2]=h>>64;} for(int i=an+2;i<n;i++)z[i]=0; }
  w[0]=B;w[1]=B>>64; if(bn){ if(bn>=2)mpn_mul(t,b,bn,w,2);else{u128 l=(u128)b[0]*w[0],h=(u128)b[0]*w[1]+(l>>64);t[0]=l;t[1]=h;t[2]=h>>64;} mpn_add(z,z,n,t,bn+2);}
  w[0]=y;w[1]=y>>64; mpn_add(z,z,n,w,2); while(n&&!z[n-1])n--; *zn=n; }
static void base(int c,const fmpz_t x,u64 b,seg*o){
  if(b<448){base1(c,x,b,o);return;}
  u64 B1[NL+8],B2[NL+8],B3[NL+8],B4[NL+8],C1[NL+8],C2[NL+8],C3[NL+8],C4[NL+8]; u64*N=B1,*P=B2,*N2=B3,*P2=B4,*a=C1,*d=C2,*a2=C3,*d2=C4; int nn,pn,an=1,dn=1,q;
  memset(B1,0,16);memset(B2,0,16); pn=fmpz_size(x); if(pn)fmpz_get_ui_array(P,pn,x);
  if(pn){N[pn]=mpn_lshift(N,P,pn,1);} else N[0]=0;  nn=pn+1; {u64 cy=mpn_add_1(N,N,nn,c); (void)cy;} if(!N[nn-1])nn--; a[0]=2;d[0]=1;
  u64 rem=b,R=0,L=0; int s=1;
  for(;;){ int ph2=rem<64+128; if(rem<64)goto slow;
    u128 n=nn?N[0]:0,p=pn?P[0]:0,m1=1,m2=0,m3=0,m4=1; int e=0,ren=0;
    if(!ph2){ for(int i=0;i<8;i++){ const t4*t=&T4[(s*256+(int)((u64)n&255))*32+((u64)p&31)]; u128 u=n>>8,v=p>>5;
        n=t->yn+u*t->m11+v*t->k12; p=t->yp+u*t->m21+v*t->k22; u64 k12=t->k12*8ull,k22=t->k22*8ull;
        u128 h1=m1*t->m11+m3*k12,h2=m2*t->m11+m4*k12; m3=m1*t->m21+m3*k22;m4=m2*t->m21+m4*k22;m1=h1;m2=h2; s=t->s;L+=t->l; } e=64;R+=32; }
    else while(e<64&&!ren){ const rule*t=&T[s][(unsigned)n&3]; u128 u=n>>2; n=u*t->a+p*t->b+t->c; p=u*t->a2+p*t->b2+t->c2;
        u128 h1=m1*t->a+4*t->b*m3,h2=m2*t->a+4*t->b*m4; m3=m1*t->a2+4*t->b2*m3;m4=m2*t->a2+4*t->b2*m4;m1=h1;m2=h2; ren=(s==1&&t->s==1);s=t->s;L+=t->l;R++;e+=2; }
    // apply: high parts N>>64, P>>64 come with the factor 2^(64-e)
    int hn=nn>1?nn-1:0,hp=pn>1?pn-1:0; int sh=64-e;
    mpair(N2,&q,N+1,hn,m1<<0,P+1,hp,m2,0); int qn=q; mpair(P2,&q,N+1,hn,m3,P+1,hp,m4,0); int qp=q;
    if(sh){ if(qn){N2[qn]=mpn_lshift(N2,N2,qn,sh);qn++;} if(qp){P2[qp]=mpn_lshift(P2,P2,qp,sh);qp++;} }
    while(qn<3)N2[qn++]=0; while(qp<3)P2[qp++]=0; u64 w[2]={(u64)n,(u64)(n>>64)}; N2[qn]=mpn_add(N2,N2,qn,w,2);qn++; w[0]=p;w[1]=p>>64;P2[qp]=mpn_add(P2,P2,qp,w,2);qp++;
    while(qn&&!N2[qn-1])qn--; while(qp&&!P2[qp-1])qp--;
    mpair(a2,&q,a,an,m1,d,dn,m2,0); int ra=q; mpair(d2,&q,a,an,m3,d,dn,m4,0); int rd=q;
    u64*t_; t_=N;N=N2;N2=t_;t_=P;P=P2;P2=t_;t_=a;a=a2;a2=t_;t_=d;d=d2;d2=t_; nn=qn;pn=qp;an=ra;dn=rd; rem-=e;
    { u64 o2=a[0]|d[0]; int tz=o2?__builtin_ctzll(o2):63; if(tz){ mpn_rshift(a,a,an,tz);while(an&&!a[an-1])an--; mpn_rshift(d,d,dn,tz);while(dn&&!d[dn-1])dn--; rem+=tz; } } // a renewal costs one bit, not two
    if(ren)break; if(an>NL-8||nn>NL-8)goto slow; }
  { // renewed: n = 2p + c, and the factor of p is d (times 2^k: one bit less was needed at the start)
    int c2=(int)((N[0]-2*(pn?P[0]:0))&7); u64 dd=__builtin_ctzll(d[0]); if(!d[0]||dd>2){goto slow;}
    // p = P + d*2^rem*u, d = 2^dd * d' : rem' = rem + dd
    if(dd){mpn_rshift(d,d,dn,dd); if(!d[dn-1])dn--;} rem+=dd;
    fmpz_t z,lo; fmpz_init(z);fmpz_init(lo); if(pn)fmpz_set_ui_array(z,P,pn); fmpz_set_ui_array(o->A,d,dn); fmpz_set(o->y,z); o->e=b-rem;o->rounds=R;o->loss=L;o->c=c2;
    seg k; sinit(&k); fmpz_fdiv_r_2exp(lo,z,rem); base1(c2,lo,rem,&k); compose(o,&k,rem); sclear(&k);fmpz_clear(z);fmpz_clear(lo); return; }
  slow: base1(c,x,b,o); }
static void g(int c,const fmpz_t x,u64 b,seg*o){
  if(b<=BB){base(c,x,b,o);return;}
  u64 h=b/2; fmpz_t t,u; fmpz_init(t);fmpz_init(u); fmpz_fdiv_r_2exp(t,x,h); g(c,t,h,o);
  if(!o->e){fprintf(stderr,"no progress at b=%llu\n",(unsigned long long)b);exit(3);}
  fmpz_fdiv_q_2exp(u,x,h); mulc(t,o->A,u); fmpz_zero(u); fmpz_mul_2exp(t,t,h-o->e); fmpz_add(o->y,o->y,t); 
  u64 rem=b-o->e; seg q; sinit(&q); fmpz_fdiv_r_2exp(t,o->y,rem); g(o->c,t,rem,&q); fmpz_clear(t);fmpz_clear(u);
  compose(o,&q,rem); sclear(&q); }
