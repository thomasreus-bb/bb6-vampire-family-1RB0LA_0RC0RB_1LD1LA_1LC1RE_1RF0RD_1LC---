# replay the halting start tapes with the plain table of no. 116 / 148 (state D at the left end)
import re,subprocess
CC=["01111100"]
src=r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c,char**v){const char*tm="1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB";int w[12],m[12],s[12];for(int i=0;i<12;i++){const char*x=tm+(i/2)*7+(i%2)*3;w[i]=x[0]-48;m[i]=x[1]=='R'?1:-1;s[i]=x[0]=='-'?-1:x[2]-65;}
long N=1L<<24,p=N/2;unsigned char*t=calloc(N,1);for(int i=0;v[1][i];i++)t[p+i]=v[1][i]-48;int q=3;long n=0;while(n<4000000000L){int j=2*q+t[p];if(s[j]<0){printf("%ld",n+1);return 0;}t[p]=w[j];p+=m[j];q=s[j];n++;}printf("no");}
'''
open('ph.c','w').write(src); subprocess.run('gcc -O3 -o ph ph.c',shell=True)
ok=bad=0
for l in open('hs.txt'):
    if not l.startswith('HALT'): continue
    st=int(re.search(r'far (\d+)',l).group(1)); 
    if st>3e9: continue
    d=l.split(' :',1)[1].split(); tape=C0='01111100'
    tape=None
    body=''
    for x in d: body+= '1111111100'*int(x[2:]) if x.startswith('B^') else x
    r=subprocess.run(['./ph','C0'+body],capture_output=True,text=True).stdout if False else None
    for c0 in CC:
        r=subprocess.run(['./ph',c0+body],capture_output=True,text=True).stdout
    h = r!='no' and st<=int(r)
    ok+=h; bad+=not h
    if not h and bad<4: print(l[:200],r)
print('halts confirmed by the plain machine',ok,'not confirmed',bad)
