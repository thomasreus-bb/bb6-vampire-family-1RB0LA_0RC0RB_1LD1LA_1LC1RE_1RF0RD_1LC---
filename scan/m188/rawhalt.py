"""plain TM simulation from E0([], 1^n 0): does it halt exactly for the n found with the map?"""
from m188 import TM,tape
T={}
for i,x in enumerate(TM.split('_')):
    for b in (0,1):
        y=x[3*b:3*b+3]; T[(i,b)]=None if y[0]=='-' else (int(y[0]),1 if y[1]=='R' else -1,ord(y[2])-65)
def run(n,maxs):
    l,r,f=tape(('E',[],[1]*n+[0])); t={}
    for i,c in enumerate(r):                      # head on the separator 0, state E
        t[i]=c
    p=0;s=4
    for k in range(maxs):
        z=T[(s,t.get(p,0))]
        if z is None: return k
        t[p]=z[0]; p+=z[1]; s=z[2]
    return None
print('halts within 3,000,000 steps for n =',[(n,k) for n in range(1,61) for k in [run(n,300000)] if k is not None], 'n=117:',run(117,3000000))
