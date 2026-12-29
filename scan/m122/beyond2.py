import sys,time,pickle
from beyond import run
n=int(sys.argv[1]); r=[];p=0;y=[]
for i,l in enumerate(open('blocks.txt')):
    if i>=n: break
    a,h,w=map(int,l.split()); r.append(a-p); p=a; y.append(8*((h<<60|w)+3))
t0=time.time(); out,vis=run(1,11,r,y); print(n,'blocks, seconds',round(time.time()-t0)); pickle.dump((out,vis),open('beyond_%d.pkl'%n,'wb'))
