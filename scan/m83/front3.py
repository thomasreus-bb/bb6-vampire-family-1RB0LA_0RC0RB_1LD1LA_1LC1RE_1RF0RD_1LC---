import sys,time,itertools,pickle; sys.path.insert(0,'/tmp/an83')
from multiprocessing import Pool
D=int(sys.argv[1]); tail=(24,6,32,6)
def job(args):
    from halt83c import prob
    f,r,g1,b2=args; out=[]
    for g2 in (1,2,3,4,5,6):
        for b3 in (5,6,11,12):
            S=(f,g1,b2,g2,b3)+tail
            try: p=prob(r,1,S,D)
            except Exception as e: p=-1
            if p!=0: out.append((p,r,S))
    return args,out
tasks=[(f,r,g1,b2) for f in list(range(4,16))+[40,41,42,43] for r in (1,2,3) for g1 in range(1,7) for b2 in range(5,14)
       if not (r==2 and f!=6)]
res={}
t=time.time()
with Pool(2) as p:
    for k,(a,o) in enumerate(p.imap_unordered(job,tasks,chunksize=4)):
        res[a]=o
        if k%200==0:
            pickle.dump(res,open('/tmp/an83/front3.pkl','wb')); print(k,len(tasks),'%.0fs'%(time.time()-t),sum(len(v) for v in res.values()),flush=True)
pickle.dump(res,open('/tmp/an83/front3.pkl','wb')); print('done',sum(len(v) for v in res.values()))
