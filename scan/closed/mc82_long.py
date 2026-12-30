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
X='1001010001011'; loc={}
def frule(E,v,c):
    if len(E)<=16: return rule(E,v,c)
    P,S=E[:12],E[12:]
    if (P,v,c) not in loc:
        x=rule(P+X,v,c); loc[P,v,c]=(x[0],x[1],x[2][:-len(X)]) if x[0] not in('H','?') and x[2].endswith(X) else x if x[0] in ('H','?') else ('?','nonlocal '+P,0)
    x=loc[P,v,c]
    if x[0]=='?': x=rule(E,v,c)
    return x if x[0] in('H','?') else (x[0],x[1],x[2]+S)
# locality check
for _ in range(25):
    P='1'+''.join(rd.choice(('0','00','000','1','01')) for _ in range(12)); P=P[:12]; S='1'+''.join(rd.choice('0010') for _ in range(9))+'1'; v=rd.randrange(2);c=rd.randrange(4)
    a=rule(P+S,v,c); b=frule(P+S+'',v,c); 
    if a[:1]!=('?',) and a!=b: print('not local',P,S,v,c,a,b)
HM=int(sys.argv[3]); EL=[]
print('check real: 35->',rule('1',0,3),'971 V1 ->',rule('1',1,3))
tot=0; C=Counter(); ha=Counter(); L=Counter(); walks=0
while time.time()-t0<T:
    b,E,v=1458,'10001',1; walks+=1; end='alive'
    for k in range(1,HM+1):
        if time.time()-t0>T: end='time'; break
        if tot%2000==0 and tot: print('..',tot,'bells',C['halt'],'halts; len E',len(E),'rules',len(memo),len(loc),round(time.time()-t0),flush=True)
        tot+=1; x=frule(E,v,b%4)
        if x[0]=='H': end='halt'; ha[k]+=1; break
        if x[0]=='?': end='unclear'; L[str(x[1])[:80]]+=1; break
        b=x[1]+(b-x[0])//4*(6 if v else 12); E=x[2]; v=rd.randrange(2)
    C[end]+=1; EL.append(len(E))
print('walks',walks,dict(C),'rules',len(memo)); print('halt after k bells',sorted(ha.items())[:25]); print(L.most_common(4))

print('end length of E: mean',sum(EL)/len(EL),'bells',HM); h=[0]*4
for k,n in ha.items(): h[0 if k<=10 else 1 if k<=100 else 2 if k<=1000 else 3]+=n
print('halts in bells 1-10, 11-100, 101-1000, later:',h)

n=C['halt']; print('inner Bells in all',tot,'halts',n,'one halt per',round(tot/max(n,1)))
