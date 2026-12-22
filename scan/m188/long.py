import sys,time,json; T=float(sys.argv[1]); sys.argv=['x']
from acc188 import *; from haz import arrival
def sci(n): s=str(n); return s if len(s)<8 else f'{s[0]}.{s[1:5]}e{len(s)-1}'
A=Acc(); t=time.time(); k=0; out=open('arrivals188.txt','w'); L=0;E=0; near=[]
while time.time()-t<T:
    A.step(); k+=1
    if A.m==-1: print('HALT',A.n); break
    if arrival(A):
        R=[x for x in reversed(A.R.r)]; ones=[n for d,n in R if d==1]; 
        if A.m==0: L+=1
        else: E+=1
        df=[d for d,n in R if d not in (0,1)][1 if A.m==0 else 0:]
        out.write(f"{L+E} {'L1' if A.m==0 else 'E0'} mapstep {sci(A.n)} cells {sci(A.len())} defects {len(df)} first runs {' '.join('%d'%n for n in ones[:3])} right end {fmt(St(A.R.r[:9],None,None,False))}\n")
        if len(ones)>1: near.append((ones[1]/ones[0] if ones[0] else 9,L+E,ones[1]))
out.close(); print('actions',k,'map steps',sci(A.n),'cells',sci(A.len()),'arrivals L1',L,'E0',E,'loop rules',len(A.rules))
print('smallest second run at an arrival after no. 20:',sorted((c,b) for a,b,c in near if b>20)[:5]); print('digits on the tape:',sorted({d for d,n in A.L.r+A.R.r}))
