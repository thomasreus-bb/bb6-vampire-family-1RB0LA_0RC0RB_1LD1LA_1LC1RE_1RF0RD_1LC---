# halting chance of the counter of nos. 118/129/140/144 when its far digits have random sizes up to S
import sys,random,time,copy
from gap140 import *
import gap140
seed=int(sys.argv[1]); mins=float(sys.argv[2]); S=int(sys.argv[3]); K=int(sys.argv[4]) if len(sys.argv)>4 else 5
r=random.Random(seed); tm=[]
for n in START:
    L=rle(START[n])
    for e in range(400):
        era(L)
        if e%7==3 and e>40 and len(digits(L))>=K+2: tm.append([list(x) for x in L])
from math import log,exp
t0=time.time(); runs=halts=slow=0; hist={}; ex=[]
while time.time()-t0<60*mins:
    L=[list(x) for x in r.choice(tm)]; idx=[i for i,x in enumerate(L) if x[0]==3 and x[1]>3][:K]; ds=[]
    for i in idx: L[i][1]=int(exp(r.random()*log(S+1))) ; ds.append(L[i][1])          # 1..S, log-uniform
    L0=[list(x) for x in L]; gap140.budget[0]=60000; runs+=1
    try:
        e=0
        while e<min(2*S+30,800):
            era(L); e+=1
    except Halt:
        halts+=1; b=len(str(e)); hist[b]=hist.get(b,0)+1
        if len(ex)<5: ex.append((e,ds))
    except Slow: slow+=1
print('S %d K %d: runs %d (cut %d) halts %d = %.2e'%(S,K,runs,slow,halts,halts/runs),'by number of digits of the era',hist,ex,flush=True)
