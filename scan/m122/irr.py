# state after the moment: which blocks are irregular?  R = B - (G(left digit)+H(right digit)) mod 6 in the word cut of sim.py at a left-end visit (inner digits 0)
import pickle
from collections import Counter
from sim import *
def info(W,B):
    F={(0,0):7,(0,1):5,(1,0):5,(1,1):3,(2,0):4,(2,1):2,(3,0):2,(3,1):0}
    d=[dig(w) for w in W[1:]]
    if None in d: return 'nonstd',[w for w in W[1:] if dig(w) is None]
    k=len(d); return 'std',tuple((k-1-i,(B[i+1]-F[d[i],d[i+1]//2])%6) for i in range(k-1) if (B[i+1]-F[d[i],d[i+1]//2])%6), B[0]%4, W[0]
if __name__=='__main__':
    for f in ('m2_outer.pkl','m2_plain.pkl'):
        C=Counter()
        for r in pickle.load(open(f,'rb')):
            x=info(r[5],r[6]); C[x[0],len(x[1]) if x[0]=='std' else x[1][0] , tuple(q[1] for q in x[1]) if x[0]=='std' else '',x[2:] ]+=1
        for a,b in C.most_common(14): print(f,b,a)
