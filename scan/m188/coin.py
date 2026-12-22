"""coin.py -- at the moment when the clean left word 1^n 0 has run down to n = 1 or 2 (EL(0,[1,0],..), EL(0,[1,1,0],..)):
which digit X stands on the right behind 0 1^b ?  X = 0 means that the right run being consumed ends exactly now."""
import sys,collections,random,time; sys.argv=['x']
import acc188; from acc188 import *; from haz import arrival
acc188.BIG=12
rng=random.Random(7); t=time.time(); tab=collections.defaultdict(collections.Counter); N=collections.Counter()
while time.time()-t<200:
    R=[(0,1)]; nm=rng.choice([10,30,100,300])
    for i in range(rng.randint(2,6)): R+=[(1,rng.randint(1,nm)),(rng.choice([2,5]),1)]
    R.append((1,rng.randint(1,nm))); A=Acc([],R,1) if rng.random()<.5 else Acc([(1,1)],R+[(3,1)],0)
    A.step(); first=None; k=0
    while A.m!=-1 and not arrival(A) and k<200000:
        if A.m==0 and first is None and fmt(A.L) in('0 1 0','0 1^2 0','0'):
            r=[(d,n) for d,n in reversed(A.R.r)]          # 0 1^b X ...
            j=2 if len(r)>1 and r[1][0]==1 else 1
            m='right end' if j>=len(r) or (j==len(r)-1 and r[j][0]==0) else r[j][0]
            first=(fmt(A.L),m)
        A.step(); k+=1
    o='HALT' if A.m==-1 else 'ok'; N[o]+=1
    if first:
        tab[first][o]+=1
    else: tab[('none',None)][o]+=1
print(dict(N))
for k,c in sorted(tab.items(),key=lambda x:-x[1]['HALT']): print('left',k[0],'| right digit X behind 0 1^b:',k[1],'|',dict(c))
