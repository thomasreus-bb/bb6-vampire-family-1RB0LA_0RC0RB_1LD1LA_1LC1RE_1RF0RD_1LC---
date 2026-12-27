// ensc.c -- random start lists on the plain machine: 3..8 runs of 1..S pairs with separators 00110, c cursor cells put into random runs, small tail.
// argv: TM k S c minutes seed steps(per list)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static unsigned long long x=88172645463325252ULL; static unsigned R(unsigned n){x^=x<<13;x^=x>>7;x^=x<<17;return (x>>16)%n;}
#define N (1<<18)
static unsigned char t[N]; static int w[12],m[12],q[12]; static int e; static char desc[4096];
static void run(int n){for(int i=0;i<n;i++){t[e++]=0;t[e++]=1;}} static void sep(void){const char*s="00110";for(int i=0;i<5;i++)t[e++]=s[i]-48;}
int main(int c,char**v){for(int i=0;i<12;i++){const char*y=v[1]+(i/2)*7+(i%2)*3;w[i]=y[0]-48;m[i]=y[1]=='R'?1:-1;q[i]=y[0]=='-'?-1:y[2]-65;}
int k=atoi(v[2]),S=atoi(v[3]),C=atoi(v[4]);double mins=atof(v[5]);x^=atoll(v[6])*0x9e3779b97f4a7c15ULL;long lim=atol(v[7]);long runs=0,h=0,early=0,b[8]={0};time_t t0=time(0);char ex[8192]="";
while(time(0)-t0<60*mins){ for(int z=0;z<64;z++){ memset(t,0,sizeof t); int B=N/2; e=B; int n=3+R(6); int dp=0; int pos[16]={0}; int cc=C>n-1?n-1:C; while(cc){int i=1+R(n-1); if(!pos[i]){pos[i]=1;cc--;}}
 for(int i=0;i<n;i++){int a=S+R(S); if(pos[i]){int l=R(a+1); run(l); char wd[8]; int wl=1+R(4); for(int y=0;y<wl;y++){int bit=R(2);t[e++]=bit;wd[y]='0'+bit;} wd[wl]=0; dp+=sprintf(desc+dp,"%d'%s' ",l,wd); a-=l;} run(a); sep(); dp+=sprintf(desc+dp,"%d | ",a);} int tl=3+R(25),u=k==3?2:1; for(int i=0;i<tl;i++){run(u);sep();} run(u); sprintf(desc+dp,"(%d |)x%d %d",u,tl,u);
 int p=B,s=0;long st=0;int hal=0;while(st<lim&&p>4&&p<N-4){int j=2*s+t[p];if(q[j]<0){hal=1;break;}t[p]=w[j];p+=m[j];s=q[j];st++;}
 runs++; if(hal){h++; int d=0;long y=st;while(y>=10){y/=10;d++;} b[d>7?7:d]++; if(!ex[0]&&d>=4) sprintf(ex,"%s (halts at step %ld)",desc,st+1);} } }
printf("table %d S %d cursors %d lists %ld halts %ld = %.2e | halts by digits of the step number",k,S,C,runs,h,h/(double)runs);for(int i=0;i<8;i++)printf(" %ld",b[i]);printf(" | %s\n",ex);return 0;}
