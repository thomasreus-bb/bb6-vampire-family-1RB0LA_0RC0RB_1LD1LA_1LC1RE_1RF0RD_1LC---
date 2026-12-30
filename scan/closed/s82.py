from n82 import *
import n82,time
n82.I=re.compile(r'^(0001001|000100001)(0{12,})(1[01]*|)$')
from collections import defaultdict
T=float(sys.argv[1]); t0=time.time()
# start: b=35, E=1 (depth 10 of the real closure), both variants
start=[('1',v,1) for v in (0,1)]; prev={s:None for s in start}; Q=list(start); i=0; memo={}
def rule(E,v,b):
    k=(E,v,b)
    if k not in memo:
        if len(n82.cache)>300000: n82.cache.clear()
        memo[k]=reload(('0001001','000100001')[v]+'0'*b+E,1)
    return memo[k]
bad=0
while i<len(Q) and time.time()-t0<T:
    s=Q[i]; i+=1; E,v,p=s
    for b in (41,42,43,44):
        if b%2!=p: continue
        for x in rule(E,v,b):
            if x[0] in ('HALT','FAIL','MANY'):
                path=[(s,b)]; q=s
                while prev[q]: path.append(prev[q]); q=prev[q][0]
                print(x[0],'after',len(path),'inner bells:',path[::-1]); bad=1; break
            n=(x[2],int(len(x[0])==9),x[1]%2)
            if n not in prev: prev[n]=(s,b); Q.append(n)
        if bad: break
    if bad: break
print('nodes',len(Q),'done',i,'max E',max(len(q[0]) for q in Q),'CLOSED' if i==len(Q) and not bad else '')
