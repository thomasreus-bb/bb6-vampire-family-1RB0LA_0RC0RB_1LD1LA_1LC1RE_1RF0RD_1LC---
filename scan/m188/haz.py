import random,sys,collections,time
from acc188 import *
def arrival(A): return (A.m==1 and not A.L.r) or (A.m==0 and len(A.L.r)==1 and A.L.r[0]==(1,1))   # L=[0] is not an arrival: it halts in the next step
def one(kind,R,cap=400000):
    A=Acc([(1,1)],R+[(3,1)],0) if kind=='L1' else Acc([],R,1)
    A.step(); c=0
    while A.m!=-1 and not arrival(A) and c<cap: A.step(); c+=1
    return A,c
if __name__=='__main__':
    rng=random.Random(5); T0=time.time()
    for nmax in (20,60,200,1000,10**4,10**6,10**9):
        for kind in ('L1','E0'):
            res=collections.Counter(); t=time.time(); n=0; cs=0
            while time.time()-t<18 and n<4000:
                R=[(0,1)]
                for i in range(rng.randint(3,9)): R+=[(1,int(nmax**rng.uniform(.5,1))+1),(rng.choice([2,5]),1)]
                R.append((1,rng.randint(nmax//2,nmax)))
                A,c=one(kind,R); n+=1; cs+=c
                res['HALT' if A.m==-1 else 'L1' if A.m==0 and arrival(A) else 'E0' if arrival(A) else 'none']+=1
            print(nmax,kind,n,dict(res),'halt %.4f'%(res['HALT']/n),'actions/run',cs//n); sys.stdout.flush()
