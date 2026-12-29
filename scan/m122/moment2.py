# as moment.py, but older blocks also run out during the stretch: one or two outer blocks with u in {4..24}, on every form
import sys,pickle,random
from multiprocessing import Pool
from moment import build
from sim import *
from collections import Counter
def job(a):
    idx,win,out,n,vis,e0=a; rnd=random.Random(idx); bl=[(rnd.randint(1,3),64*rnd.randint(500,5000)+40)]+[(rnd.randint(1,2),u) for u in out]
    for ag,w,u in win: bl.append((w,u if u>=0 else 64*rnd.randint(20,400)+(-1-u)))
    W,B=build(n,e0,bl); v=0
    try:
        while v<vis: W,B,k,l=adv(W,B); v+=l
        return idx,out,e0,'ok',v,W,B
    except Halt: return idx,out,e0,'HALT',v,W,B
if __name__=='__main__':
    S=sorted(pickle.load(open(sys.argv[1],'rb')),key=str); vis=int(sys.argv[2]); n=int(sys.argv[3]); cnt=int(sys.argv[4]); mode=sys.argv[5]
    random.Random(5).shuffle(S); S=S[:cnt]; U=[4,8,12,16,20,24]
    outs=[()]+[(u,) for u in U]+[(u,x) for u in U for x in U] if mode=='outer' else [()]
    E=[2] if mode=='outer' else [2]
    jobs=[(i,s[1],o,n,vis,e) for i,s in enumerate(S) for o in outs for e in E]; C=Counter(); H=[]; res=[]
    with Pool(2) as p:
        for r in p.imap_unordered(job,jobs,chunksize=16):
            C[r[3]]+=1
            if r[3]=='HALT': H.append(r)
            elif len(res)<20000: res.append(r)
    print(sys.argv[1:],dict(C)); [print(h[:5],S[h[0]]) for h in H[:8]]
    pickle.dump(res,open('m2_%s.pkl'%mode,'wb'))
