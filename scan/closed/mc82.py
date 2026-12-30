from n82 import *
import n82,time,random
from collections import Counter
n82.I=re.compile(r'^(0001001|000100001)(0{12,})(1[01]*|)$')
T=float(sys.argv[1]); rd=random.Random(int(sys.argv[2])); t0=time.time(); memo={}; miss=0
def rule(E,v,c):
    global miss
    if (E,v,c) not in memo:
        miss+=1; b0=41+(c-41)%4
        if len(n82.cache)>200000: n82.cache.clear()
        o=reload(('0001001','000100001')[v]+'0'*b0+E,1); x=[y for y in o]
        if any(y[0]=='HALT' for y in x): memo[E,v,c]=('H',len({y[0] for y in x}),0)
        elif any(y[0] in('FAIL','MANY') for y in x) or len({(y[1],y[2]) for y in x})!=1: memo[E,v,c]=('?',x[:3],0)
        else: memo[E,v,c]=(b0,x[0][1],x[0][2])
    return memo[E,v,c]
print('check real: 35->',rule('1',0,3),'971 V1 ->',rule('1',1,3))
C=Counter(); ha=Counter(); L=Counter(); walks=0
while time.time()-t0<T:
    b,E,v=1458,'10001',1; walks+=1; end='alive'
    for k in range(1,61):
        x=rule(E,v,b%4)
        if x[0]=='H': end='halt'; ha[k]+=1; break
        if x[0]=='?': end='unclear'; L[str(x[1])[:80]]+=1; break
        b=x[1]+(b-x[0])//4*(6 if v else 12); E=x[2]; v=rd.randrange(2)
        if len(E)>60: end='E>60'; break
    C[end]+=1
print('walks',walks,dict(C),'rules',len(memo)); print('halt after k bells',sorted(ha.items())[:40]); print(L.most_common(4))
