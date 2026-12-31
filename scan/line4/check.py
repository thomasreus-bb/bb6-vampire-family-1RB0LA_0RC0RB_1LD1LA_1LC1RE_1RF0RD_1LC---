import subprocess,re
from maps import *
def runs(tm,N,st,mode):
    for l in subprocess.run(['./sim',tm,str(N),st,str(mode)],capture_output=True,text=True).stdout.split('\n'):
        w=l.split()
        if len(w)>2: yield int(w[0]),int(w[1]),[(int(z[0]),int(z[2:])) for z in w[2:]]
# 151878: B(x,y)=1^(2x) F> 1^y ; all of F at state F with solid block
seq=[]
import collections
def bt(tm,N,st):
    p=0;T=collections.defaultdict(int);s=0
def direct(tm,N,cb):
    R=tm.split('_');D={(i,b):(None if R[i][3*b]=='-' else (int(R[i][3*b]),1 if R[i][3*b+1]=='R' else -1,ord(R[i][3*b+2])-65)) for i in range(6) for b in(0,1)}
    T=[0]*20001;p=10000;s=0;lo=hi=p
    for n in range(N):
        cb(n,s,p,T,lo,hi)
        q=D[s,T[p]]
        if q is None: print('halt',n);return
        T[p]=q[0];p+=q[1];s=q[2];lo=min(lo,p);hi=max(hi,p)
def trim(T,lo,hi):
    while lo<=hi and not T[lo]:lo+=1
    while hi>=lo and not T[hi]:hi-=1
    return lo,hi
def test(name,tm,N,parse,st,mp,start):
    got=[]
    def cb(n,s,p,T,lo,hi):
        if s!=st: return
        r=parse(p,T,lo,hi)
        if r is not None: got.append(r)
    direct(tm,N,cb)
    s=start;i=0;k=0
    # orbit must appear in order
    while True:
        try: j=got.index(s,i)
        except ValueError: break
        i=j+1;k+=1;s=mp(s)
        if s in(None,'near'): break
    print(name,'matched',k,'orbit states; next',s,'forms seen',len(got), 'last seen',got[-1] if got else None)
def p151(p,T,lo,hi):
    a,b=trim(T,lo,hi)
    if a>b: return None
    if any(T[i]==0 for i in range(a,b+1)): return None
    if not(a<=p<=b+1): return None
    return ((p-a)//2,b+1-p) if (p-a)%2==0 else None
def p128(p,T,lo,hi):   # F> 0^? : P(x,0,c)=1111 0^x F> 0 1^c 011
    a,b=trim(T,lo,hi)
    if b-a<7 or T[p] or T[a:a+4]!=[1]*4 or T[b-2:b+1]!=[0,1,1]: return None
    if any(T[a+4:p]): return None
    if not all(T[p+1:b-2]): return None
    return (p-a-4,b-2-p-1)
def p95(p,T,lo,hi):    # 1^m (10)^k C> 1^b
    a,b=trim(T,lo,hi); 
    if p<a: return (0,0,b-a+1) if p==a-1+1 else None
    i=a
    if not all(T[p:b+1]) : return None
    bb=max(0,b+1-p); L=T[a:p]; k=0
    while len(L)>=2 and L[-2:]==[1,0]: L=L[:-2];k+=1
    return (len(L),k,bb) if all(L) else None
test('151878','1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE',3000000,p151,5,m151878,(1,0))
test('12891','1RB0LD_0RC1RB_0RD0RA_1LE0RD_1LF---_0LA1LA',3000000,p128,5,m12891,(4,11))
test('9516','1RB0LE_1LC1RA_1RA1LD_0LC0LA_0RE1RF_0RC---',3000000,p95,2,m9516,(0,0,2))
def p975(p,T,lo,hi):   # y: 1^a A> 10 (10)^j 1^r ;  Y with 1110 in front ; only j=0
    a,b=trim(T,lo,hi); 
    if p<=a and p<a: return None
    if T[p:p+2]!=[1,0] or not all(T[p+2:b+1]): return None
    r=b+1-p-2; L=T[a:p]
    if all(L): return ('y',len(L),r)
    if L[:4]==[1,1,1,0] and all(L[4:]): return ('Y',len(L)-4,r)
    return None
got=[]
def cb(n,s,p,T,lo,hi):
    if s==0:
        z=p975(p,T,lo,hi)
        if z and z[1]>=3 and z[2]>=2: got.append(z)
direct('1RB0RC_1LC1RE_1RA1LD_0LC0LA_1RF1RD_---0RD',6000000,cb)
ok=bad=near=0
for i,s in enumerate(got[:-3]):
    n=m97525(s)
    if n=='near': near+=1
    elif n in got[i+1:i+4]: ok+=1
    else: bad+=1; print('bad',s,n,got[i+1:i+4])
print('97525 start',got[0],'passes ok',ok,'near',near,'bad',bad)
