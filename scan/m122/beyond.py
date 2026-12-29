# no. 122: ALL old blocks (left of and including the marked one) followed until none is left; left-end rules as in the sister folder.
# usage: beyond.py start   from the list at visit 3,178,918 (blocks.txt)  -> reports every run-out of the second kind
import sys,time,pickle
class Tree:                                # run-out times e; pending maps e -> 4^k e + b
    def __init__(s,a):
        n=1
        while n<len(a): n*=2
        s.n,s.top=n,n.bit_length()-1; s.mn=[None]*n+a+[None]*(n-len(a)); s.k=[0]*(2*n); s.b=[0]*(2*n)
        for i in range(n-1,0,-1): s.up(i)
    def up(s,x):
        a,b=s.mn[2*x],s.mn[2*x+1]; s.mn[x]=b if a is None else a if b is None or a<=b else b
    def app(s,x,k,b):
        if s.mn[x] is None: return
        s.mn[x]=(s.mn[x]<<2*k)+b
        if x<s.n: s.b[x]=(s.b[x]<<2*k)+b; s.k[x]+=k
    def push(s,x):
        if s.k[x]:
            s.app(2*x,s.k[x],s.b[x]); s.app(2*x+1,s.k[x],s.b[x]); s.k[x]=s.b[x]=0
    def first(s):
        x=1
        while x<s.n:
            s.push(x); a,b=s.mn[2*x],s.mn[2*x+1]; x=2*x if b is None or (a is not None and a<=b) else 2*x+1
        return x-s.n
    def get(s,p):
        for i in range(s.top,0,-1): s.push((s.n+p)>>i)
        return s.mn[s.n+p]
    def remove(s,p,t):                      # everything right of p: e -> t+4(e-t)
        s.get(p); x=s.n+p; s.mn[x]=None
        while x>1:
            if x%2==0: s.app(x+1,1,-3*t)
            x//=2; s.up(x)
def run(L,n1,r,y,vis0=0,report=print,maxsec=10**9):
    N=len(y); T=Tree(list(y)); nxt=list(range(1,N+1)); prv=[None]+list(range(N)); f=0; t=0; vis=vis0; fronts=merges=sec=0; out=[]
    def runouts(until):
        nonlocal f,merges
        while T.mn[1] is not None and T.mn[1]<=until:
            j=T.first(); q=nxt[j]; p=prv[j]; T.remove(j,T.mn[1]); merges+=1
            if q<=N: r[q]+=r[j]; prv[q]=p
            if p is None: f=q
            else: nxt[p]=q
    r=r+[None]; prv.append(N-1); r[N]=0
    while f<N:
        if L==1 and n1>20:
            q=(n1-8)//4; n1-=4*q; t+=8*q; vis+=q; runouts(t); continue
        zig=False; second=False
        if n1==0: t+=2; zig=True; r[f]-=L!=2; L=1 if L==2 else 2
        else:
            n1-=1; t+=4
            if L==2: L=0
            elif L==1 and n1: L=0; n1-=1
            elif L==1: zig=True; r[f]-=1; second=True
            elif n1: zig=True; L=1; n1-=1
            else: zig=True; L=2; r[f]-=1
        if r[f]==0:
            runouts(t-1); 
            if f>=N: break
            assert r[f]==0
            j=f; yy=T.get(j)-t; assert yy>0 and yy%2==0,yy
            n1=3*(yy//2); fronts+=1; T.remove(j,t); f=nxt[j]
            if f<=N: prv[f]=None
            runouts(t)
        else: runouts(t)
        vis+=zig
        if second:
            sec+=1; live=[]; j=f
            while j<N: live.append(T.get(j)-t); j=nxt[j]
            rec=dict(sec=sec,vis=vis,fronts=fronts,merges=merges,live=len(live),wall=r[f]+1,res=sorted({x%(8*4**40) for x in live})[:50],ncls=[len({x%4**k for x in live}) for k in (4,8,16,32,60)],m8={x%8 for x in live}); out.append(rec)
            report('second kind',sec,'visit ~2^%d'%(vis.bit_length()-1),'fronts',fronts,'live old',len(live),'wall behind',rec['wall'],'y mod 8',rec['m8'],'u mod 4^12',sorted({x//8%4**12 for x in live})[:3],'classes mod 4^(4,8,16,32,60)',rec['ncls'],flush=True)
            if sec>=maxsec: break
    report('end: visit ~2^%d'%(vis.bit_length()-1),'fronts',fronts,'merges',merges,'second kind',sec)
    return out,vis
if __name__=='__main__':
    bl=[]
    for l in open('blocks.txt'):
        a,h,w=map(int,l.split()); bl.append((a,h<<60|w))
    top=0
    for i,(a,u) in enumerate(bl):
        if u>top:
            top=u
            if a%2: bl=bl[:i+1]; break
    r=[]; p=0
    for a,u in bl: r.append(a-p); p=a
    t0=time.time()
    out,vis=run(1,11,r,[8*(u+3) for a,u in bl]); print('seconds',round(time.time()-t0))
    pickle.dump((out,vis),open('beyond.pkl','wb'))
