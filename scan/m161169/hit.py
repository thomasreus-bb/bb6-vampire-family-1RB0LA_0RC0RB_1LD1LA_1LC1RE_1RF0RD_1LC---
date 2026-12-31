import re
from win import window,buf
for l in sorted(open('v47.txt').read().split('\n')[1:],key=lambda l:int(l.split()[4]) if l else 0):
    if not l: continue
    w=l.split();N,q=int(w[4]),int(w[6])
    b=min(200000,N//4); n,r=window(N,q,b,3000); hit=[k for k in r if k==(N,q)]
    X,Y=buf(N,q); print(N,'q',q,'wall',X,'buffer mod 3:',Y%3,'| entries',n,'orbits at N*:',len(r),'-> all hit' if len(r)==1 and hit else ('some hit' if hit else 'not on the way'))
