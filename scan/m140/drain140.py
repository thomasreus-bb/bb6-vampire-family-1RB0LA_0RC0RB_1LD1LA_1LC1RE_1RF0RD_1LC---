# own check of the drain law and list of the collapses ahead (law published by the busy-beaver-explorer)
import sys,time
from gap140 import *
from fractions import Fraction as Fr
def state(name,eras):
    L=rle(START[name])
    for e in range(eras): era(L)
    return L
def predict(a,t,log=None,K=60):
    """a = far digits (top first).  digit j loses 6*3^j per period; an empty digit k: k-1 and k+1 merge; empty top digit: dropped"""
    a=[Fr(x) for x in a[:K]]; now=Fr(0)
    while True:
        k=min(range(len(a)-3),key=lambda j:a[j]/3**j); dt=a[k]/(6*3**k)
        if t is not None and now+dt>t: return [x-6*3**j*(t-now) for j,x in enumerate(a)],now
        a=[x-6*3**j*dt for j,x in enumerate(a)]; now+=dt
        if log is not None:
            nb=[int(a[i]) for i in range(max(0,k-2),min(len(a),k+3)) if i!=k]
            log.append((float(now),k,nb))
        if k==0: a=a[1:]
        else: a=a[:k-1]+[a[k-1]+a[k+1]]+a[k+2:]
        if len(a)<8: return a,now
if __name__=='__main__':
    for name,e1,e2 in (('129',1500,2600),('140',1500,2600),('118',1500,2600)):
        A=digits(state(name,e1)); B=digits(state(name,e2)); 
        best=None
        # periods between: fit on the first digits
        lo,hi=Fr(0),Fr(4000)
        for t in [Fr(i,2) for i in range(0,3000)]:
            try: p,_=predict(A,t)
            except Exception: break
            n=min(10,len(p)-8); d=sum(abs(float(p[j])-B[j])/3**j for j in range(n))
            if best is None or d<best[0]: best=(d,t,[int(p[j])-B[j] for j in range(8)])
        print('no.',name,'eras',e1,'->',e2,'periods',float(best[1]),'prediction minus run, far digits 0..7:',best[2],'| run',B[:4],flush=True)
