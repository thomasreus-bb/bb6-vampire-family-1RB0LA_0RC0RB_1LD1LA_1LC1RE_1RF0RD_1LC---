// block engine for the walk of no. 114: k rounds from the low 2k bits of (n,p)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <flint/flint.h>
#include <flint/fmpz.h>
#include <flint/mpn_extras.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
typedef struct {uint8_t s; uint8_t a,b,c,a2,b2,c2,l;} rule;
static const rule T[6][4]={
 {{2,3,0,1,3,1,0,0},{2,3,0,0,3,1,1,0},{1,3,2,4,3,1,3,0},{1,3,2,3,3,1,4,0}},
 {{1,6,2,21,3,1,10,1},{5,3,0,3,0,1,2,0},{4,3,0,2,0,1,2,0},{1,6,2,27,3,1,12,1}},
 {{0,3,0,1,3,1,7,0},{3,3,2,1,3,1,0,0},{3,3,2,0,3,1,1,0},{0,3,0,5,3,1,9,0}},
 {{3,3,2,16,3,1,12,1},{0,3,0,11,3,1,20,1},{0,3,0,10,3,1,21,1},{3,3,2,20,3,1,14,1}},
 {{1,7,2,9,7,1,11,1},{2,7,0,13,7,1,11,1},{2,7,0,13,7,1,13,1},{1,7,2,16,7,1,16,1}},
 {{1,7,2,7,7,1,9,1},{2,7,0,11,7,1,9,1},{2,7,0,11,7,1,11,1},{1,7,2,14,7,1,14,1}}};
// 32 rounds on u128; M entries < 2^120
static inline void base32(int *s,u64 n0,u64 p0,u128*yn,u128*yp,u128 M[4],u64*loss){
  u128 n=n0,p=p0,a=1,b=0,c=0,d=1; int st=*s; u64 L=0;
  for(int i=0;i<32;i++){ const rule*t=&T[st][(unsigned)n&3]; u128 m=n>>2;
    n=m*t->a+p*t->b+t->c; p=m*t->a2+p*t->b2+t->c2; L+=t->l; st=t->s;
    u128 a1=a*t->a+4*t->b*c,b1=b*t->a+4*t->b*d; c=a*t->a2+4*t->b2*c; d=b*t->a2+4*t->b2*d; a=a1;b=b1; }
  *s=st;*yn=n;*yp=p;M[0]=a;M[1]=b;M[2]=c;M[3]=d;*loss=L; }
