# the lists after the moment (moment2.py) followed for many more visits: does the irregular block ever halt the machine?  usage: after.py COUNT VISITS
import sys,pickle,random
from multiprocessing import Pool
from collections import Counter
from sim import *
import sim
from irr import info
def job(a):
    W,B,vis=a; v=0; ev=[]; last=None
    if len(sim.cache)>60000: sim.cache.clear()
    try:
        while v<vis:
            W,B,k,l=adv(W,B); v+=l
            if l and v%2==0:
                x=info(W,B); s=x[0] if x[0]!='std' else 'std%d'%len(x[1])
                if s!=last: ev.append((v,s)); last=s
        return 'ok',ev,(len(W),info(W,B)[:2])
    except Halt: return 'HALT',ev,v
if __name__=='__main__':
    R=[r for f in ('m2_plain.pkl','m2_outer.pkl') for r in pickle.load(open(f,'rb'))]; random.Random(3).shuffle(R); vis=int(sys.argv[2])
    C=Counter();E=Counter();n=0
    with Pool(2) as p:
        for z,ev,x in p.imap_unordered(job,[(r[5],r[6],vis) for r in R[:int(sys.argv[1])]],chunksize=8):
            C[z]+=1; E[ev[-1][1]]+=1; n+=1; E['irregular run-out seen']+=any(s[1]=='nonstd' or s[1]!=ev[0][1] for s in ev)
            if z=='HALT': print('HALT',ev,x,flush=True)
            if n%500==0: print(n,dict(C),dict(E),flush=True)
    print('end',n,dict(C),dict(E))
