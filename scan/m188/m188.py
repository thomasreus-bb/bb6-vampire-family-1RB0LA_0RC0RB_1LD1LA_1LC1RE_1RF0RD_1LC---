import sys
TM='1RB1RF_1LC1LF_---1LD_1LE0RA_1RE1LB_1RD0LD'
def bn(s): return (s[0]+1,s[1:]) if s else (0,[])
def bh(s): return [s[0]+1]+s[1:] if s else [0]
def runF(L,R):
    while True:
        if not R: a,b=bn(L); return ('L',a,b,0,[])
        r=R[0]
        if r==0:
            a,b=bn(L); return ('L',a,b,2,[]) if len(R)==1 else ('L',a,b,0,R[1:])
        if r==1: L=[0]+bh(L); R=R[1:]; continue
        if r==2: a,b=bn(bh(bh(L))); d,e=bn(bh(R[1:])); return ('L',a,b,d,e)
        return ('E',bh(L),[r-3]+R[1:])
def runE0(L,R):
    while True:
        if not L: return runF([0,0],R)
        if L==[0]: return runF([0,1,0],R)
        if L[0]==0: return ('L',L[1],L[2:],0,[1]+R)
        if L[0]==1: L=L[1:]; R=[1]+R; continue
        return ('L',L[0]-2,L[1:],0,[1]+R)
def peel(k,R):
    for _ in range(min(k,1)): R=[0]+bh(bh(R))
    if k>=2: R=[0]+[2]*(k-1)+R[1:]
    return R
def nxt(s):
    if s[0]=='E': return runE0(s[1],s[2])
    _,a,L,d,R=s; R1=peel(a//4,[d]+R); m=a%4
    if m==0:
        if not L: return None
        p,q=bn(R1)
        if L==[0]: return ('L',1,[],p+2,q)
        if L[0]==0: return ('L',L[1],L[2:],p+3,q)
        if L==[1]: return ('E',[],[p]+q)
        if L[0]==1: return runF([0,L[1]+1]+L[2:],[p]+q)
        return ('E',[L[0]-2]+L[1:],[p]+q)
    B=bh(bh(R1))
    if m==1: return runF(L,B)
    if m==2: return ('E',[],B) if not L else ('L',L[0],L[1:],0,B)
    return ('E',L,B)
def raw(maxs):
    """yield (step, state) at every '<E' config; compare tapes"""
    T={}
    for i,x in enumerate(TM.split('_')):
        for b in (0,1):
            y=x[3*b:3*b+3]; T[(i,b)]=None if y[0]=='-' else (int(y[0]),1 if y[1]=='R' else -1,ord(y[2])-65)
    t={};p=0;s=0
    for n in range(maxs):
        if s==4: yield n,p,t
        b=t.get(p,0); w,m,s2=T[(s,b)]; t[p]=w; p+=m; s=s2
def tape(s):
    enc=lambda S:[c for x in S for c in [1]*(x+1)+[0]]
    if s[0]=='L': L,R=[s[1]]+s[2],[s[3]]+s[4]; l,r=enc(L),enc(R); return l,r,'L'
    l,r=enc(s[1]),[0]+enc([0]+s[2]); return l,r,'E'
if __name__=='__main__':
    # check: every state of the map occurs in order in the raw run
    s=('L',1,[],1,[]); k=0; steps=[]
    st=lambda x:(lambda y:y[:len(y)-next((i for i,c in enumerate(reversed(y)) if c),len(y))])(x)
    for n,p,t in raw(300000):
        l,r,f=tape(s); q=p if f=='L' else p-1
        L=[t.get(q-i,0) for i in range(len(l)+3)]; Rr=[t.get(q+1+i,0) for i in range(len(r)+3)]
        lo=min(t) if t else 0; hi=max(t) if t else 0
        if st(L)==st(l) and st(Rr)==st(r) and sum(t.values())==sum(l)+sum(r): steps.append(n); k+=1; s=nxt(s)
    print('states of the map found in order in the raw run:',k,'last step',steps[-1],steps[:12])
