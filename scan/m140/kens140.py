# how many neighbouring far digits must be small together for a halt?  k neighbouring digits get 0..8, all others stay large
import sys,random,time
from gap140 import *
import gap140
seed=int(sys.argv[1]); mins=float(sys.argv[2]); r=random.Random(seed); tm=[]
for n in START:
    L=rle(START[n])
    for e in range(420):
        era(L)
        if e%5==3 and e>60: tm.append([list(x) for x in L])
for k in (1,2,3,4,5):
    t0=time.time(); runs=halts=slow=0; pos={}
    while time.time()-t0<60*mins:
        L=[list(x) for x in r.choice(tm)]; idx=[i for i,x in enumerate(L) if x[0]==3 and x[1]>3][:10]
        for i in idx: L[i][1]+=2000                                   # the others really large
        p=r.randrange(0,min(4,len(idx)-k)+1); ds=[]
        for i in idx[p:p+k]: L[i][1]=r.randrange(0,9); ds.append(L[i][1])
        L=[x for x in L if x[1]>0]; M=[]
        for v,c in L: push(M,v,c)
        L=M; gap140.budget[0]=30000; runs+=1
        try:
            for e in range(40): era(L)
        except Halt: halts+=1; pos[p]=pos.get(p,0)+1
        except Slow: slow+=1
    print('small neighbours %d: runs %d (cut %d) halts %d = %.1e ; by place of the first one (0 = farthest digit) %s'%(k,runs,slow,halts,halts/runs,pos),flush=True)
