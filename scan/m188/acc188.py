#!/usr/bin/env python3
"""acc188.py -- accelerated exact run of the two-stack map of no. 188 on run-length lists.

State: mode (0 = EL, 1 = E0, 2 = runF) and two stacks of runs [digit, count], top last (map188.c).
Runs of digit 1 with count >= BIG are treated symbolically: the cycle that starts in a mode-0 state is run with
these counts as unknowns; every decision "is the run still non-empty" is recorded as a condition
(unknown + const >= 0).  If the same shape comes back and every count has changed by a constant, the cycle is a
proved rule and is applied as often as its conditions allow.  Everything else is done one map step at a time.
"""
import sys, time
BIG=6; W=4
class Sym:            # unknown i (or None) + const
    __slots__=('i','c')
    def __init__(s,i,c): s.i=i; s.c=c
class Fail(Exception): pass
class St:
    """stack of runs; counts int or Sym; conds collects conditions; floor = the runs below must not be touched"""
    def __init__(s,runs,conds,vals,cut): s.r=runs; s.k=conds; s.v=vals; s.cut=cut
    def empty(s):
        if not s.r:
            if s.cut: raise Fail
            return True
        return False
    def pop(s):
        d,n=s.r[-1]
        if isinstance(n,Sym):
            val=s.v[n.i]+n.c
            if val<2: raise Fail                 # the run must stay non-empty after the pop
            s.k.append((n.i,n.c-2)); s.r[-1]=(d,Sym(n.i,n.c-1))
        elif n==1: s.r.pop()
        else: s.r[-1]=(d,n-1)
        return d
    def push(s,d,n=1):
        if s.r and s.r[-1][0]==d:
            m=s.r[-1][1]
            if isinstance(m,Sym) and isinstance(n,Sym): raise Fail
            if isinstance(n,Sym): m,n=n,m
            s.r[-1]=(d,Sym(m.i,m.c+n) if isinstance(m,Sym) else m+n)
        elif not s.r and s.cut: raise Fail
        else: s.r.append((d,n))
    def bump(s):
        if s.empty(): s.push(0)
        else: s.push(s.pop()+1)
    def popones(s):
        """take the whole top run (digit known to be 1)"""
        return s.r.pop()[1]
    def one(s): return len(s.r)==1 and not isinstance(s.r[0][1],Sym) and s.r[0][1]==1 and not s.cut
def step(m,L,R):
    if m==0:
        a=L.pop(); k,q=divmod(a,4)
        if k:
            R.push(R.pop()+2)
            if k>1: R.push(2,k-1)
            R.push(0)
        if q==0:
            if L.empty(): return -1
            R.push(R.pop()+1); x=L.pop()
            if x==0:
                if L.empty(): L.push(1); R.push(R.pop()+2)
                else: R.push(R.pop()+3)
                return 0
            if x==1:
                if L.empty(): return 1
                L.push(L.pop()+1); L.push(0); return 2
            L.push(x-2); return 1
        R.push(R.pop()+2)
        if q==1: return 2
        if q==2:
            if L.empty(): return 1
            R.push(0); return 0
        return 1
    if m==1:
        if L.empty(): L.push(0,2); return 2
        d,n=L.r[-1]
        if d==1: L.popones(); R.push(1,n); return 1
        x=L.pop()
        if x==0:
            if L.empty(): L.push(0); L.push(1); L.push(0); return 2
            R.push(1); R.push(0); return 0
        L.push(x-2); R.push(1); R.push(0); return 0
    if R.empty(): L.bump(); R.push(0); return 0
    d,n=R.r[-1]
    if d==1:                                     # x ones: bump, 0 | bump, 0 ... = bump, 1^(x-1), 0
        L.bump(); R.popones()
        if isinstance(n,Sym):
            L.push(1,Sym(n.i,n.c-1)); 
        elif n>1: L.push(1,n-1)
        L.push(0); return 2
    x=R.pop()
    if x==0:
        L.bump()
        if R.empty(): R.push(2)
        else: R.push(0)
        return 0
    if x==2: L.bump();L.bump();L.bump(); R.bump();R.bump(); return 0
    L.bump(); R.push(x-3); return 1
def shape(L,R): return tuple((d,'*' if isinstance(n,Sym) else n) for d,n in L.r),tuple((d,'*' if isinstance(n,Sym) else n) for d,n in R.r)
class Acc:
    def __init__(s,runsL=None,runsR=None,mode=0):
        s.L=St(runsL if runsL is not None else [(1,1)],None,None,False); s.R=St(runsR if runsR is not None else [(1,1)],None,None,False)
        s.m=mode; s.n=0; s.bad={}; s.rules={}; s.uses=0
    def window(s):
        vals=[]; 
        def mk(S):
            t=S.r[-W:]; o=[]
            for d,n in t:
                if d==1 and n>=BIG: vals.append(n); o.append((d,Sym(len(vals)-1,0)))
                else: o.append((d,n))
            return o,len(S.r)>W
        a,ca=mk(s.L); b,cb=mk(s.R); return a,ca,b,cb,vals
    def loop(s):
        """try to apply a proved cycle; returns True if something was done"""
        a,ca,b,cb,vals=s.window()
        if not vals: return False
        key=(tuple((d,'*' if isinstance(n,Sym) else n) for d,n in a),ca,tuple((d,'*' if isinstance(n,Sym) else n) for d,n in b),cb)
        ru=s.rules.get(key)
        if ru is None:
            if s.bad.get(key,0)>=6: 
                return False
            ru=s.prove(a,ca,b,cb,vals)
            if ru is None: s.bad[key]=s.bad.get(key,0)+1; return False
            s.rules[key]=ru
        cond,delta,cyc=ru
        k=None
        for (i,c) in cond:
            v=vals[i]+c
            if v<0: return False
            if delta[i]<0:
                t=v//(-delta[i])+1; k=t if k is None else min(k,t)
        if k is None: raise SystemExit('PERIODIC GROWTH FOR EVER: '+repr(key))
        j=0
        for S in (s.L,s.R):
            base=max(0,len(S.r)-W)
            for q in range(base,len(S.r)):
                d,n=S.r[q]
                if d==1 and n>=BIG: S.r[q]=(d,n+k*delta[j]); j+=1
        s.n+=k*cyc; s.uses+=1; return True
    def prove(s,a,ca,b,cb,vals):
        cond=[]; L=St(list(a),cond,vals,ca); R=St(list(b),cond,vals,cb); sh=shape(L,R); m=0
        try:
            for t in range(1,41):
                m=step(m,L,R)
                if m==-1: return None
                if m==0 and shape(L,R)==sh:
                    ids=[n.i for d,n in L.r+R.r if isinstance(n,Sym)]
                    if ids!=list(range(len(vals))): return None
                    dl=[n.c for d,n in L.r+R.r if isinstance(n,Sym)]
                    if not any(dl): return None
                    mc={}
                    for i,c in cond: mc[i]=min(mc.get(i,0),c)
                    for i in range(len(vals)): mc[i]=min(mc.get(i,0),-BIG, dl[i]-BIG if dl[i]<0 else -BIG)
                    return list(mc.items()),dl,t
        except Fail: return None
        return None
    def step(s):
        if s.m==0 and s.loop(): return
        s.m=step(s.m,s.L,s.R); s.n+=1
    def len(s): return sum((d+2)*n for d,n in s.L.r+s.R.r)
def fmt(S): return ' '.join(f'{d}^{n}' if n>1 else str(d) for d,n in reversed(S.r))
if __name__=='__main__':
    # check against the unaccelerated map
    from m188 import nxt
    A=Acc(); ex=lambda S:[d for d,n in reversed(S.r) for _ in range(n)]
    seen=0; s=('L',1,[],1,[]); 
    T=float(sys.argv[1]) if len(sys.argv)>1 else 20
    if T==0:
        want=[]
        while A.n<30000:
            A.step()
            if A.m==0: want.append((ex(A.L),ex(A.R)))
        it=iter(want); w=next(it); k=0
        for i in range(60000):
            if s[0]=='L' and [s[1]]+s[2]==w[0] and [s[3]]+s[4]==w[1]:
                k+=1; w=next(it,None)
                if w is None: break
            s=nxt(s)
        print('states',len(want),'found in order',k); sys.exit()
    t=time.time(); c=0
    while time.time()-t<T:
        A.step(); c+=1
        if A.m==-1: print('HALT at map step',A.n); break
        if (A.m==1 and not A.L.r) or (A.m==0 and len(A.L.r)==1 and A.L.r[0][1]==1):
            print(f'{A.n:.3e} m{A.m} len {A.len():.3e} L=[{fmt(A.L)}] runs {len(A.R.r)} R=[{fmt(A.R)[:230]}'); sys.stdout.flush()
    print('end',f'{A.n:.3e}',f'{A.len():.3e}','actions',c,'loop uses',A.uses,'rules',len(A.rules),'runs',len(A.L.r),len(A.R.r))
