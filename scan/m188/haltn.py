import sys; sys.argv=['x']
from acc188 import *; from haz import one
from concurrent.futures import ProcessPoolExecutor as P
tails={'0':[(0,1)],'2 1^34 5 1^42 0':[(0,1),(1,42),(5,1),(1,34),(2,1)],'5 1^66 2 1^34 5 1^42 0':[(0,1),(1,42),(5,1),(1,34),(2,1),(1,66),(5,1)],
 '2 1^1001 5 1^300 2 1^77 0':[(0,1),(1,77),(2,1),(1,300),(5,1),(1,1001),(2,1)]}
def f(x):
    k,t,n=x; A,c=one(k,tails[t]+[(1,n)]); return A.m==-1
if __name__=='__main__':
    N=6000
    with P(2) as p:
        for t in tails:
            for k in ('E0','L1'):
                r=list(p.map(f,[(k,t,n) for n in range(1,N+1)],chunksize=200)); H=[i+1 for i,b in enumerate(r) if b]
                b=[sum(1 for h in H if lo<=h<2*lo) for lo in (1,2,4,8,16,32,64,128,256,512,1024,2048)]
                print(k,'1^n',t,'| HALT:',len(H),H[:45],'per doubling',b); sys.stdout.flush()
