"""realcoin.py SECONDS -- the critical moments (left word 0 1 0 or 0 1^2 0) in the real run: right digit X behind 0 1^b"""
import sys,time,collections; T=float(sys.argv[1]); sys.argv=['x']
from acc188 import *; from haz import arrival
A=Acc(); t=time.time(); C=collections.Counter(); arr=0; done=False; co=[]
while time.time()-t<T:
    A.step()
    if A.m==-1: print('HALT'); break
    if arrival(A): arr+=1; done=False
    elif A.m==0 and not done and fmt(A.L) in('0 1 0','0 1^2 0'):
        done=True; r=[(d,n) for d,n in reversed(A.R.r)]; j=2 if len(r)>1 and r[1][0]==1 else 1
        X='right end' if j>=len(r) or (j==len(r)-1 and r[j][0]==0) else r[j][0]; C[X]+=1
        if X in(0,'right end'): co.append((arr,A.n,fmt(A.L),fmt(A.R)[:60]))
print('arrivals',arr,'digits of cells',len(str(A.len())),'X:',dict(C)); print('coincidences:',co)
