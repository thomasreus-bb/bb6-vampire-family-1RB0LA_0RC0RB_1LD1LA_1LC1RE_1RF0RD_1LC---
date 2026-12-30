# chance of a halt within the next inner Bells, from the state reached (random variants, exact b), rules from inner82.memo style: uses mc82 rule
import re,sys
s=open('mc82.py').read(); i=s.index("C=Counter(); ha"); exec(s[:i].replace("sys.argv[1]","'200'").replace("sys.argv[2]","'7'"))
import pickle
from fractions import Fraction
m,b,E,v,k0,d=pickle.load(open('inner82.ckpt','rb')); print('start',k0,b%4,E,v)
D={(b,E,v):1.0}; tot=0.0
for k in range(1,15):
    N={}
    for (b,E,v),pr in D.items():
        x=rule(E,v,b%4)
        if x[0]=='H': tot+=pr; continue
        if x[0]=='?': print('?',E); continue
        nb=x[1]+(b-x[0])//4*(6 if v else 12)
        for w in (0,1): N[nb,x[2],w]=N.get((nb,x[2],w),0)+pr/2
    D=N; print('after inner Bell',k0+k,'chance of a halt so far %.4f'%tot,len(D),flush=True)
    if time.time()-t0>230: break
