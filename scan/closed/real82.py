# no. 82: real run, exact n, inner Bells; checked start: root of the closed set = record of the real run
from n82 import *
import n82,time,subprocess
T=float(sys.argv[1]); t0=time.time()
J=re.compile(r'^(0001001|000100001)(0{9,})(1[01]*)$')
def exact(B,n):
    s=90+(4*len(B)+3)//3; s+=(n-s)%4
    if n<=s+400: s=n
    p.stdin.write(f'{s} {B}\n'); st,m,C=p.stdout.readline().split(); return int(st),int(m)+(n-s)//4*6,C
# real n of the root: find it from the event list of the real run
ev=subprocess.run(['./ev2',TM],capture_output=True,text=True).stdout.split('\n')
root='00010001001010000000001'; n=None
for l in ev:
    f=l.split()
    if len(f)==2 and f[1]==root: n=int(f[0]); break
print('root n =',n); B=root; k=0; d=0
while time.time()-t0<T:
    st,n,B=exact(B,n); d+=1
    if st!=1: print('*** st',st,'after',d,B[:80]); break
    m=J.match(B)
    if m: k+=1; print('inner Bell',k,'outer',d,'V%d'%(0 if len(m[1])==7 else 1),'b',len(m[2]),'b mod 4',len(m[2])%4,'E',m[3],'n bits',n.bit_length(),round(time.time()-t0),flush=True)
print(d,len(B))
