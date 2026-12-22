import sys,collections,random,time; sys.argv=['x']
import acc188; from acc188 import *; from acc188 import step as st; from haz import arrival
rng=random.Random(8); got=0
while got<3:
    R=[(0,1)]
    for i in range(rng.randint(2,4)): R+=[(1,rng.randint(20,80)),(rng.choice([2,5]),1)]
    R.append((1,rng.randint(20,80))); R0=list(R); A=Acc([],R,1); A.step(); k=0; f=None
    while A.m!=-1 and not arrival(A):
        if A.m==0 and f is None and fmt(A.L) in('0 1 0','0 1^2 0'):
            r=[(d,n) for d,n in reversed(A.R.r)]; i=next((j for j,(d,n) in enumerate(r) if d not in(0,1)),None); f=r[i+1][1] if i is not None and i+1<len(r) and r[i+1][0]==1 else 0
        A.step(); k+=1
    if A.m==-1 and f and f>=8:
        got+=1; print('=== start R',fmt(St(R0,None,None,False)),' m at first end',f)
        A=Acc([],list(R0),1); H=[]
        while A.m!=-1: H.append((A.m,fmt(A.L),fmt(A.R))); A.m=st(A.m,A.L,A.R)
        i=[j for j,h in enumerate(H) if h[0]==0 and h[1] in('0 1 0','0 1^2 0')][0]
        for h in H[max(0,i-8):i+22]: print('  ',h)
        print('   ... total',len(H)-i,'steps later'); 
        for h in H[-6:]: print('  ',h)
