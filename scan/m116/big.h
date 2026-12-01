// big.h - small signed big-integer arithmetic (fixed capacity, no external library)
#ifndef BIG_H
#define BIG_H
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef NL
#define NL 80              // 80 limbs of 32 bits = 2560 bits
#endif
typedef long long ll;
typedef struct { int neg, n; uint32_t d[NL]; } big;   // value = (neg?-1:1) * sum d[i]*2^(32i), n = used limbs

static void big_norm(big*a){ while(a->n>0 && a->d[a->n-1]==0) a->n--; if(a->n==0) a->neg=0; }
static big big_ll(ll v){ big a; a.neg=v<0; unsigned long long u = v<0 ? (unsigned long long)(-(v+1))+1 : (unsigned long long)v;
  a.n=0; while(u){ a.d[a.n++]=(uint32_t)u; u>>=32; } return a; }
static int mag_cmp(const big*a,const big*b){ if(a->n!=b->n) return a->n<b->n?-1:1; for(int i=a->n-1;i>=0;i--) if(a->d[i]!=b->d[i]) return a->d[i]<b->d[i]?-1:1; return 0; }
static big mag_add(const big*a,const big*b){ big r; int n=a->n>b->n?a->n:b->n; uint64_t c=0; for(int i=0;i<n;i++){ uint64_t s=c+(i<a->n?a->d[i]:0)+(i<b->n?b->d[i]:0); r.d[i]=(uint32_t)s; c=s>>32; }
  r.n=n; if(c){ if(n>=NL){fprintf(stderr,"big overflow\n");exit(9);} r.d[r.n++]=(uint32_t)c; } r.neg=0; return r; }
static big mag_sub(const big*a,const big*b){ big r; int64_t c=0; for(int i=0;i<a->n;i++){ int64_t s=(int64_t)a->d[i]-(i<b->n?b->d[i]:0)+c; if(s<0){s+=((int64_t)1<<32);c=-1;}else c=0; r.d[i]=(uint32_t)s; } r.n=a->n; r.neg=0; big_norm(&r); return r; }
static big big_add(big a,big b){ big r; if(a.neg==b.neg){ r=mag_add(&a,&b); r.neg=a.neg; } else { int c=mag_cmp(&a,&b); if(c==0) return big_ll(0); if(c>0){ r=mag_sub(&a,&b); r.neg=a.neg; } else { r=mag_sub(&b,&a); r.neg=b.neg; } } big_norm(&r); return r; }
static big big_neg(big a){ if(a.n) a.neg=!a.neg; return a; }
static big big_sub(big a,big b){ return big_add(a,big_neg(b)); }
static big big_mul(big a,big b){ big r; memset(r.d,0,sizeof(r.d)); if(a.n+b.n>NL){ if(a.n&&b.n){fprintf(stderr,"big overflow (mul)\n");exit(9);} }
  for(int i=0;i<a.n;i++){ uint64_t c=0; for(int j=0;j<b.n;j++){ uint64_t t=(uint64_t)a.d[i]*b.d[j]+r.d[i+j]+c; r.d[i+j]=(uint32_t)t; c=t>>32; } if(b.n) r.d[i+b.n]=(uint32_t)c; }
  r.n=a.n+b.n; r.neg=a.neg^b.neg; big_norm(&r); return r; }
static big big_addll(big a,ll v){ return big_add(a,big_ll(v)); }
static big big_mulll(big a,ll v){ return big_mul(a,big_ll(v)); }
static int big_sgn(const big*a){ return a->n==0?0:(a->neg?-1:1); }
static int big_cmp(big a,big b){ big d=big_sub(a,b); return big_sgn(&d); }
static int big_cmpll(big a,ll v){ return big_cmp(a,big_ll(v)); }
// floor division by positive small m: q = floor(a/m), r = a - q*m in [0,m)
static big big_divll(big a,ll m,ll*rem){ big q; uint64_t r=0; q.n=a.n; for(int i=a.n-1;i>=0;i--){ uint64_t cur=(r<<32)|a.d[i]; q.d[i]=(uint32_t)(cur/(uint64_t)m); r=cur%(uint64_t)m; }
  q.neg=0; big_norm(&q);
  if(a.neg){ if(r){ q=big_addll(q,1); r=m-r; } q=big_neg(q); }
  if(rem)*rem=(ll)r; return q; }
static int big_fitsll(big a){ return a.n<=1 || (a.n==2 && a.d[1]<0x7fffffffu); }
static ll big_toll(big a){ if(!big_fitsll(a)){fprintf(stderr,"big_toll overflow\n");exit(9);} unsigned long long u=0; for(int i=a.n-1;i>=0;i--) u=(u<<32)|a.d[i]; return a.neg?-(ll)u:(ll)u; }
static char *big_str(big a,char*buf){ char tmp[1000]; int k=0; big t=a; t.neg=0; if(t.n==0){ strcpy(buf,"0"); return buf; }
  while(t.n){ ll r; t=big_divll(t,1000000000LL,&r); for(int i=0;i<9;i++){ tmp[k++]='0'+r%10; r/=10; } }
  while(k>1&&tmp[k-1]=='0') k--; int p=0; if(a.neg) buf[p++]='-'; while(k) buf[p++]=tmp[--k]; buf[p]=0; return buf; }
static big big_max(big a,big b){ return big_cmp(a,b)>=0?a:b; }
static big big_min(big a,big b){ return big_cmp(a,b)<=0?a:b; }
#endif
