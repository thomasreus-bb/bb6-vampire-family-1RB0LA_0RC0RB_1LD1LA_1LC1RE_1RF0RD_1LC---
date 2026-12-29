# all possible newest windows at clock R, whatever the older blocks do: at every clock = 0 mod 4^J any number z of older blocks may die.
import sys
R=6234536; J=int(sys.argv[1]); A=int(sys.argv[2]); N=int(sys.argv[3]); ZM=int(sys.argv[4]); CAP=1000; MOD=64
# block (age parity implicit): (born_age, width, u or -1-res)
def dec(u): return u-1 if u>=0 else -1-((-1-u-1)%MOD)
def mul(u,z):
    if z==0: return u
    if u>=0:
        v=u<<2*z
        return v if v<=CAP else -1-v%MOD
    return -1-((-1-u)<<2*z)%MOD
par=0
S=set()
for ux in range(0,8): S.add((ux,()))          # start: no window blocks, small unknown last block
hist=[]
for t in range(N,0,-1):                        # clock before visit: R+t -> after: R+t-1
    c=R+t-1; O=(0,) if c%4**J else tuple(range(ZM+1)); X=set()
    for ux,b in S:
        ux=ux+1 if ux>=0 else -1-((-1-ux+1)%MOD); b=[(a+1,w,dec(u)) for a,w,u in b]
        if t%2==1: b.append((0,0,ux)); ux=0     # birth parity: births when c even
        for z0 in O:
            z=z0; o=[]
            for a,w,u in b:
                if u==0:
                    z+=1
                    if o: o[-1]=(o[-1][0],o[-1][1]+w+1,o[-1][2])
                    continue
                o.append((a,w,mul(u,z)))
            o=[q for q in o if q[0]<=A]
            X.add((mul(ux,z) if ux else 0,tuple(o)))
    S=X
    hist.append(len(S))
    if len(S)>2000000: print('too many at',t); break
print('J',J,'A',A,'N',N,'zmax',ZM,'states max',max(hist),'final',len(S))
import pickle; pickle.dump(S,open('clos_%d_%d.pkl'%(J,A),'wb'))
for s in sorted(S,key=lambda s:len(s[1]))[:12]: print(s)
