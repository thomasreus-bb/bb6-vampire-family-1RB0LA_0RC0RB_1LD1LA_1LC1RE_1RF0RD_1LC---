"""no. 122: the dangerous moment on every form of the newest blocks.  usage: moment.py PKL VISITS [first words]"""
import sys,pickle,random,re
from multiprocessing import Pool
from sim import *
def build(n,e0,bl,ux0=0,p='1'):
    """just after a left-end visit with a birth. bl: (width right, u)"""
    W=[p,'10'*(2*e0)+'1'];B=[n]
    for i,(w,u) in enumerate(bl):
        B.append(12*4**i*u+1); last=i==len(bl)-1
        W.append('10'*(2*w)+('0' if last else '1'))
    B.append(1); return W,B
def follow(W,B,visits):
    v=0; log=[]
    while v<visits:
        W,B,n,l=adv(W,B)
        if l: v+=1
    return W,B
def job(a):
    idx,win,outer,n,vis=a; rnd=random.Random(idx)
    bl=[]
    for _ in range(outer): bl.append((rnd.randint(1,3),64*rnd.randint(500,5000)+(R0%64)))
    e0=2
    for ag,w,u in win: bl.append((w,u if u>=0 else 64*rnd.randint(20,400)+(-1-u)))
    W,B=build(n,e0,bl)
    v=0
    try:
        while v<vis:
            W,B,k,l=adv(W,B); v+=l
        return idx,outer,'ok',v,W,B
    except Halt: return idx,outer,'HALT',v,W,B
R0=6234536
if __name__=='__main__':
    # self test: the own run from its start gives the known list after visit 225,750
    W,B=[''],[15]; t=11
    while t<225750: W,B,n,l=adv(W,B); t+=n
    print('own run at',t,W,B); e=[3,1,2,2,1,0]; u=[192,448,88,112,32]; W2,B2=build(768,3,list(zip(e[1:],u))); print('built       ',W2,B2)
    S=sorted(pickle.load(open(sys.argv[1],'rb')),key=str); vis=int(sys.argv[2]); n=int(sys.argv[3]) if len(sys.argv)>3 else 14
    if len(sys.argv)>4: random.Random(5).shuffle(S); S=S[:int(sys.argv[4])]
    assert all(s[0]==0 for s in S)
    jobs=[(i,s[1],o,n,vis) for i,s in enumerate(S) for o in (0,1,2)]
    from collections import Counter; C=Counter(); H=[]; res=[]
    with Pool(2) as p:
        for r in p.imap_unordered(job,jobs,chunksize=8):
            C[r[1],r[2]]+=1; res.append(r)
            if r[2]=='HALT': H.append(r)
    print(dict(C)); 
    for r in H[:10]: print(r[:4],S[r[0]],r[4],r[5])
    pickle.dump((S,res),open('moment_out.pkl','wb'))
