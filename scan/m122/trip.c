// one trip of no. 122 on a plain tape: start in F on the 0 right of the tape; returns new right end, -1 halt, -2 no result; *left: leftmost cell visited
#define X(w,m,q) {w,m,q}
static const signed char T[6][2][3]={{{1,1,1},{0,-1,3}},{{1,1,2},{0,1,5}},{{0,-1,3},{0,-1,4}},{{1,1,5},{1,-1,2}},{{0,-1,1},{1,-1,4}},{{0,1,0},{9,0,0}}};
// A:1RB0LD B:1RC0RF C:0LD0LE D:1RF1LC E:0LB1LE F:0RA---
long trip(unsigned char*t,long n,long p,long lim,long*left,long*steps){ int q=5; long hi=p,lo=p,k; for(k=0;k<lim;k++){ const signed char*r=T[q][t[p]]; if(r[0]==9){*left=lo;*steps=k;return -1;} t[p]=r[0]; p+=r[1]; q=r[2]; if(p<lo)lo=p; if(p<2||p>n-3)return -3; if(p>hi)hi=p; if(q==5&&p==hi&&!t[p]){*left=lo;*steps=k+1;return p;} } return -2; }
