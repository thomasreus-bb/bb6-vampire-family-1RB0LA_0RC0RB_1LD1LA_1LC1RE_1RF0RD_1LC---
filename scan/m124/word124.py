#!/usr/bin/env python3
"""word124.py -- the word map of no. 124 (own implementation) and its check against the plain machine.
Rules: DeepMind's stack reduction (Lean).  One trip = BR at the left end with L=[c], word M on the right.
A trip reads pairs (1,u) and carries a state (x,p): x = run entry just built, p = pending value for the next output."""
TM='1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC'
def block(a): return [1]*(a//2) if a%2==0 else [2]+[1]*((a-3)//2)
def emit(x,p,out):
    if x==1: return p+3
    b=block(x); b[0]+=p; out+=b; return 2
def trip(x,p,M,blank):
    """read M from state (x,p).  Returns (out, state or None, halted).  state None: the trip turned inside M.
    blank: M is followed by the empty tape"""
    out=[]; i=0; n=len(M); g=lambda j: M[j] if j<n else 0
    while True:
        if not blank and i>=n: return out,(x,p),False
        t=g(i)
        if not blank and i+1>=n and t<2: raise IndexError
        if t==1: p=emit(x,p,out); x=g(i+1)+1; i+=2; continue
        if t>=2: p=emit(x,p,out); out+= [1+p,t-2]; out+=M[i+1:]; return out,None,False
        u=g(i+1)
        if u>=1:
            b=block(x+1+2); b[0]+=p; out+=b+[u]; out+=M[i+2:]; return out,None,False
        if not blank and i+2>=n: raise IndexError
        if g(i+2)==0: p=emit(x+1,p,out); out+=[1+p]; out+=M[i+3:]; return out,None,False
        return out,None,True
def full(c,M):
    out,s,h=trip(c,0,M,True)
    if h: return None
    while out and out[-1]==0: out.pop()
    return out[0],out[1:]
if __name__=='__main__':
    T={}
    for i,x in enumerate(TM.split('_')):
        for b in (0,1):
            y=x[3*b:3*b+3]; T[(i,b)]=None if y[0]=='-' else (int(y[0]),1 if y[1]=='R' else -1,ord(y[2])-65)
    # find every trip start (state B, everything left of the head = 1^(c+1) preceded by blank) in the plain run
    t={};p=s=0;lo=0;c,M=2,[1,3]; k=0; steps=[]
    def want(c,M): return [1]*(c+1)+[z for u in M for z in [1]*u+[0]]
    n=0
    while n<3000000 and k<1500:
        if s==1:
            w=want(c,M); q=p-(c+1)
            if all(t.get(q+j,0)==w[j] for j in range(min(6,len(w)))) and t.get(q-1,0)==0:
                nz=[i for i,v in t.items() if v]; 
                if min(nz)==q and [t.get(i,0) for i in range(q,max(nz)+1)]==w[:max(j for j,v in enumerate(w) if v)+1]:
                    k+=1; steps.append(n); c,M=full(c,M)
        w1,m,s2=T[(s,t.get(p,0))]; t[p]=w1;p+=m;s=s2;n+=1
    print('trips found in order in the plain run:',k,'first/last step',steps[:4],steps[-1])
