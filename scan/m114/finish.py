# what happens at the end of a countdown: from the last state of the walk (form, n, p with V known low bits, f, e) with the event map
import random,sys
from evmap import *
def fate(form,n,p,f,e,maxev=5000):
    s=ev(form,n,p,f,e); k=0
    while k<maxev:
        t=nxt(s); k+=1
        if t is None: return "HALT",k,s
        s=t
        if s[0]=='k4' and s[3]>10**15 and s[4]>10**15 or s[0] in('k3','k8') and min(s[-2],s[-1])>10**15: return "NEW COUNTER",k,s
    return "?",k,s
def known(form,n,p,f,e,V): # same answer for two different unknown upper parts -> decided by the known digits
    r=[fate(form,n+(random.getrandbits(90)<<V),p+(random.getrandbits(90)<<V),f,e)[:2] for _ in range(4)]
    return r[0] if all(x==r[0] for x in r) else "undecided"
if __name__=="__main__":
    if sys.argv[1]=="stat":
        N=int(sys.argv[2]); random.seed(1)
        for f in (1,3,10,40):
            c={}; 
            for _ in range(N): r=fate('k3',random.getrandbits(700)|1<<699,random.getrandbits(700)|1<<699,f,random.getrandbits(80)|1<<79)[0]; c[r]=c.get(r,0)+1
            print("counter",f,c,"halting share %.4f"%(c.get("HALT",0)/N))
    else:
        from fin import last
        for d in sys.argv[1:]:
            R,s,f,n,p,V=last(d); print(d,"last round",R,s,"f",f,"known bits",V,"->",known(s,n,p,f,103352228709,V))
