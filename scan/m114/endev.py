# the last events after the countdown, with only the low digits shown
import sys,random
from evmap import *; from fin import last
R,s,f,n,p,V=last(sys.argv[1]); n+=random.getrandbits(90)<<V; p+=random.getrandbits(90)<<V
e=ev(s,n,p,f,103352228709)
for k in range(60):
    print(k,e[0],[x if x<10**15 else "big(mod 2^20=%d)"%(x%2**20) for x in e[1:]]); t=nxt(e)
    if t is None: print("HALT"); break
    e=t
    if e[0]=='k4' and min(e[3],e[4])>10**15 or e[0] in('k3','k8') and min(e[-2],e[-1])>10**15: print(k+1,e[0],[x if x<10**15 else "big(mod 2^20=%d)"%(x%2**20) for x in e[1:]],"NEW COUNTER"); break
