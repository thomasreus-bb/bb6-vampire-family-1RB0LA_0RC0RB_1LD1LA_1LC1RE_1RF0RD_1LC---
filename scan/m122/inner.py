"""no. 122: an irregular block (remainder o) runs out at place P behind the first block; does it halt?  All small walls, remainders, phases, right sides."""
import sys,itertools,random
from multiprocessing import Pool
from collections import Counter
from sim import *
import sim
def job(a):
    if len(sim.cache)>60000: sim.cache.clear()
    P,o,p,q,rt,n,life,ph=a; rnd=random.Random(hash(a[:5]))
    # inner blocks 0..P-2 regular and long-lived, block P-1 irregular; right side rt=list of (width,u) ; last block grows
    W=['1' if ph else '']; B=[n]; k=0; W.append('10'*(2*(2 if P>1 else p-1))+'1')
    for i in range(P-1):
        B.append(12*4**i*64*rnd.randint(200,900)+1); W.append('10'*(2*(p-1 if i==P-2 else rnd.randint(0,2)))+'1')
    i=P-1; B.append(3*4**i*life//2+1+o) ; W.append('10'*(2*(q-1))+'1')      # life in moves (8 per visit)
    for j,(w,u) in enumerate(rt): B.append(12*4**(i+1+j)*u+1); W.append('10'*(2*w)+'1')
    W[-1]=W[-1][:-1]+'0'; 
    if not rt and False: pass
    B[-1]+=0; B.append(1); v=0
    try:
        while v<45:
            W,B,m,l=adv(W,B); v+=l
        return a,'ok'
    except Halt: return a,'HALT %d'%v
    except AssertionError as e: return a,'?'
if __name__=='__main__':
    P=[int(x) for x in sys.argv[1].split(',')]
    R=[(),((0,64),),((0,16),),((1,48),(0,24)),((0,3000),(1,20),(0,8))]
    jobs=[(pp,o,p,q,rt,n,life,ph) for pp in P for o in range(1,6) for p in (1,2,3,4,5) for q in (1,2,3,4,5) for rt in R for n in (4001,4002,4003,4004) for life in (64,72,80,68) for ph in (1,0)]
    random.Random(7).shuffle(jobs); jobs=jobs[:int(sys.argv[2])]; C=Counter(); H=[]
    with Pool(2) as pool:
        for a,z in pool.imap_unordered(job,jobs,chunksize=32):
            C[a[0],z.split()[0]]+=1
            if z[0]=='H': H.append((a,z))
    print(dict(C)); print(H[:6]); print('halts by (place,o,p,q>1):',Counter((h[0][0],h[0][1],h[0][2],h[0][3]>1) for h in H).most_common(12))
