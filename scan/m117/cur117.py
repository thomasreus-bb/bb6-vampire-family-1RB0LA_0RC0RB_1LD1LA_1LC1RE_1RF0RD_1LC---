#!/usr/bin/env python3
"""cur117.py -- own exact list simulator for the four tables of the group around no. 117 (15 machines).
All four in one frame: at a "round start" (head in state A on a new leftmost cell) the tape is a list of items
   n = (01)^n 00110 (a run with its separator),   ('R',n) = (01)^n without separator,   single cells '0','1' (cursors).
One round changes the first run and the surroundings of the first cursor only.  It is computed by the machine itself (round.c) on a short tape:
long runs are cut to 10/11 pairs, and items that are only crossed are left out.  How the result depends on a cut run is found by repeating the
round with the run 2 and 4 pairs longer (must be affine).  If the head reaches the end of the short tape, the tape is made longer.
Periods of such rounds with constant changes of the numbers (seen twice, all shrinking numbers stay large) are applied many times at once."""
import ctypes,sys,time,os
if hasattr(sys,"set_int_max_str_digits"): sys.set_int_max_str_digits(0)
CORE='1RB0LC_1RC0RA_1LA0LD_1LE0RB_%s1LF_0LA---'; T43='1RB0LE_1LC0RA_1LD0RC_1LE1LF_1LA0LC_0LA---'
TMS=[CORE%'1LC',CORE%'1RD',CORE%'1RB',T43]
START={'117':(0,'D'),'138':(0,'A'),'132':(1,'A'),'156':(2,'C'),'136':(2,'A'),'154':(3,'D'),'172':(3,'A')}
lib=ctypes.CDLL(os.path.join(os.path.dirname(os.path.abspath(__file__)),'round.so'))
for k,s in enumerate(TMS): lib.settm(k,s.encode())
_o=ctypes.create_string_buffer(1<<20); _n=ctypes.c_int(); _r=ctypes.c_int()
class Halt(Exception): pass
class Guard(Exception): pass
class Odd(Exception): pass
def rnd(k,s,guard):
    r=lib.roundtm(k,s.encode(),len(s),guard,_o,ctypes.byref(_n),ctypes.byref(_r),ctypes.c_long(200000000))
    if r==1: raise Halt
    if r==2: raise Guard
    if r==3: raise Odd('round too long')
    return _o.value.decode()
def items(s):
    o=[];i=0;n=len(s)
    while i<n:
        j=i
        while s.startswith('01',j): j+=2
        a=(j-i)//2
        if s.startswith('00110',j): o.append(a); i=j+5
        elif a: o.append(('R',a)); i=j
        else: o.append(s[i]); i+=1
    return o
def txt(ts):
    o=[]
    for t in ts:
        if isinstance(t,int): o.append('01'*t+'00110')
        elif t[0]=='R': o.append('01'*t[1])
        elif t[0]=='g': o.append(''.join('01'*n+'00110' for n in t[1])*t[2])
        else: o.append(t)
    return ''.join(o)
CUT=10
GC=6
def big(t): return isinstance(t,int) and t>=CUT or isinstance(t,tuple) and (t[0]=='R' and t[1]>=CUT or t[0]=='g' and t[2]>=GC)
def val(t): return t if isinstance(t,int) else t[2] if t[0]=='g' else t[1]
def new(t,v): return v if isinstance(t,int) else ('g',t[1],v) if t[0]=='g' else ('R',v)
def cutof(t): return (GC if isinstance(t,tuple) and t[0]=='g' else CUT)+val(t)%2
def add(P,t):
    """append a clean item (int or group) to P and fold repetitions"""
    if isinstance(t,tuple):
        if t[2]==0: return
        if P and isinstance(P[-1],tuple) and P[-1][1]==t[1]: g=P.pop(); t=('g',t[1],t[2]+g[2])
        P.append(t); return
    P.append(t); p=1
    while p<=3:
        n=len(P)
        if n<p+1 or not all(isinstance(x,int) for x in P[-p:]): return
        pat=tuple(P[-p:]); q=P[-p-1]
        if isinstance(q,tuple) and q[1]==pat: del P[-p-1:]; add(P,('g',pat,q[2]+1)); return
        if n>=3*p and tuple(P[-2*p:-p])==pat==tuple(P[-3*p:-2*p]) and all(isinstance(x,int) for x in P[-3*p:]): del P[-3*p:]; add(P,('g',pat,3)); return
        p+=1
memo=[{} for _ in TMS]
class Sim:
    def __init__(s,k,its):
        s.k=k; s.rounds=0; s.ops=0; s.hist=[]; s.last={}; s.base=0; s.jumps=0; s.sj=0; s.raw={}; s.births=0
        s.P=[]; s.Q=[]; s.place(its,[])
    def place(s,first,rest):
        """items `first` then the reversed list `rest`: clean items go to P up to the first cursor"""
        s.Q=rest; i=0
        while i<len(first) and (isinstance(first[i],int) or first[i][0]=='g'): add(s.P,first[i]); i+=1
        if i<len(first): s.Q.extend(reversed(first[i:])); return
        while s.Q and (isinstance(s.Q[-1],int) or s.Q[-1][0]=='g'): add(s.P,s.Q.pop())
    def list(s): return s.P+s.Q[::-1]
    def fuel(s): return s.P[0] if s.P and isinstance(s.P[0],int) else None
    def openfront(s,n):
        P=s.P; i=0
        while i<min(n,len(P)):
            if isinstance(P[i],tuple): g=P[i]; P[i:i+1]=list(g[1])+([('g',g[1],g[2]-1)] if g[2]>1 else [])
            i+=1
    def openback(s,n):
        P=s.P
        while True:
            i=len(P)-1
            while i>=0 and i>=len(P)-n and isinstance(P[i],int): i-=1
            if i<0 or i<len(P)-n: return
            g=P[i]; P[i:i+1]=([('g',g[1],g[2]-1)] if g[2]>1 else [])+list(g[1])
    def step(s):
        s.ops+=1; P,Q=s.P,s.Q; f=s.fuel(); small=f is None or f<CUT+2
        NF=5 if small else 1; NB=2
        s.openfront(NF); s.openback(NB)
        if len(P)<=NF+NB+1:
            s.openfront(len(P)) if all(not isinstance(x,tuple) or x[2]<4 for x in P) else None
        if len(P)>NF+NB or any(isinstance(x,tuple) for x in P):
            nb=NB
            front=P[:NF]; back=P[-nb:]
            if NF+nb>len(P): back=P[NF:]
            mid=P[NF:len(P)-len(back)]
        else: front=P[:]; back=[]; mid=[]
        assert all(isinstance(x,int) for x in front+back)
        look=5
        while True:
            zone=[]; cnt=0; i=len(Q)-1; seen=False
            while i>=0 and cnt<look:
                t=Q[i]
                if isinstance(t,tuple) and t[0]=='g' and not (look>20 and t[2]>=GC and max(t[1])<200):
                    Q[i:i+1]=([('g',t[1],t[2]-1)] if t[2]>1 else [])+list(reversed(t[1])); i=i+(1 if t[2]>1 else 0)+len(t[1])-1; continue
                zone.append(t); i-=1
                if t not in ('0','1'): cnt+=1
            guard=i>=0; ts=front+back+zone
            try: out,key=s.local(ts,guard); break
            except Guard:
                look+=6
                if look>600: raise Odd('lookahead P end %r zone %r restQ %r'%(P[-3:],zone[:24],Q[:i+1][-4:]))
        restQ=Q[:i+1]; nf=len(front); tail=back+zone
        s.P=[]
        if not mid: s.place(out,restQ)
        elif len(out)>=nf and isinstance(out[0],int) and out[1:nf]==front[1:]:
            s.P=[out[0]]+front[1:]+mid; s.place(out[nf:],restQ)
        else:                                            # the front changed: the unchanged items 3..5 of the front mark the place of the left-out part
            f=front[2:]; hs=[h for h in range(len(f),len(out)+1) if out[h-len(f):h]==f] if f else []
            if len(hs)>1:                                # several places are fine if they give the same list: u+mid = mid+u for what stands between
                M=[y for x in mid for y in (list(x[1])*min(x[2],6) if isinstance(x,tuple) else [x])]
                good=[h for h in hs if out[hs[0]:h]+M==M+out[hs[0]:h]]
                if len(good)!=len(hs):                    # otherwise the items behind the place must be those of the back part
                    hs=[h for h in hs if out[h:h+len(back)]==back]
                    if len(hs)!=1: hs=[]
            if not hs and len(out)>=len(tail) and out[len(out)-len(tail):]==tail and not all(x==tail[-1] for x in tail): hs=[len(out)-len(tail)]
            if not hs: raise Odd('front and back changed %r mid %r -> %r'%(ts,mid[:6],out))
            s.place(out[:hs[0]],restQ+out[hs[0]:][::-1]+mid[::-1])
        s.rounds+=1; s.record(key,1)
    @staticmethod
    def flatmid(mid): return [y for x in mid for y in (x[1] if isinstance(x,tuple) else (x,))]
    def local(s,ts,guard):
        cut=tuple(new(t,cutof(t)) if big(t) else t for t in ts); key=(cut,guard); m=memo[s.k].get(key)
        if m is None: m=s.learn(cut,ts,guard); memo[s.k][key]=m
        off=[val(t)-val(c) for t,c in zip(ts,cut) if big(t)]; o=[]
        for b,w in m:
            if b=='ins':
                if off[w[1]]: o.append(('g',w[0],off[w[1]]))
            else: o.append(new(b,val(b)+sum(off[j]*c for j,c in w)) if w else b)
        return o,key
    def learn(s,cut,ts,guard):
        def run(c): a=txt(c); return items(rnd(s.k,a,len(a) if guard else 0))
        base=run(cut); resp=[[] for _ in base]; j=-1; ins=[]
        for i,t in enumerate(ts):
            if not big(t): continue
            j+=1; r=[]
            for e in (2,4):
                c=list(cut); c[i]=new(c[i],val(c[i])+e); r.append(run(c))
            if isinstance(t,tuple) and t[0]=='g':        # two more copies must put the same copies of one word in one place
                y,z=r; L=len(y)-len(base); h=0
                while h<len(base) and base[h]==y[h]: h+=1
                w=y[h:h+L//2]
                if L<=0 or L%2 or y!=base[:h]+w*2+base[h:] or z!=base[:h]+w*4+base[h:] or not all(isinstance(q,int) for q in w): raise Odd('group response %r %r %r'%(cut,base,y))
                ins.append((h,tuple(w),j)); continue
            if any(len(x)!=len(base) for x in r): raise Odd('shape depends on a cut run %r : %r'%(cut,[base]+r))
            for h,(x,y,z) in enumerate(zip(base,*r)):
                if x==y==z: continue
                if x in('0','1') or type(x)!=type(y) or type(x)!=type(z): raise Odd('shape %r : %r'%(cut,[base]+r))
                d=val(y)-val(x)
                if d%2 or val(z)-val(y)!=d: raise Odd('not affine')
                resp[h].append((j,d//2))
        m=list(zip(base,resp))
        for h,w,j in sorted(ins,reverse=True): m.insert(h,('ins',(w,j)))
        return m
    # ---- repetitions
    def view(s):
        P=s.P; Q=s.Q; a=P[-4:] if len(P)>4 else P[1:]; b=Q[-9:]
        sh=[];v=[P[0] if P and isinstance(P[0],int) else 0]
        for t in a+b:
            if isinstance(t,int): sh.append('n' if t>=CUT+2 else t); v.append(t if t>=CUT+2 else 0)
            elif t[0]=='R': sh.append('R' if t[1]>=CUT+2 else t); v.append(t[1] if t[1]>=CUT+2 else 0)
            elif t[0]=='g': sh.append(('g',t[1])); v.append(t[2])
            else: sh.append(t); v.append(0)
        return (len(P),len(Q),tuple(sh)),v
    def record(s,key,k):
        sh,v=s.view(); shape=(key,k,sh); h=s.hist; h.append((shape,v,s.rounds)); n=s.base+len(h)-1
        if len(h)>400: del h[:200]; s.base+=200
        l=s.last.setdefault(shape,[]); l.append(n)
        if len(l)>6: del l[0]
        if len(s.last)>20000: s.last={}
        for m in l[-2:-6:-1]:
            p=n-m
            if m-p<s.base: return
            i=n-s.base
            if h[i-2*p][0]!=shape: continue
            if any(h[i-x][0]!=h[i-x-p][0] for x in range(1,p)): continue
            a,b,c=h[i][1],h[i-p][1],h[i-2*p][1]; d=[x-y for x,y in zip(a,b)]
            if d!=[x-y for x,y in zip(b,c)]: continue
            R=h[i][2]-h[i-p][2]
            if R!=h[i-p][2]-h[i-2*p][2]: continue
            # smallest values inside the period, so that every step of it stays valid
            kk=None; low=[min(h[i-x][1][0] for x in range(p))]
            for j,(x,dd) in enumerate(zip(a,d)):
                if dd<0:
                    isg=j>0 and isinstance(sh[2][j-1],tuple) and sh[2][j-1][0]=='g'
                    q=(x-(3 if isg else CUT+3)-(-dd if j else 0))//-dd-1
                    kk=q if kk is None else min(kk,q)
            if kk is None or kk<1 or d[0]>0 and s.P: continue
            s.apply(d,kk); s.rounds+=kk*R; s.jumps+=1; s.sj+=p>4
            s.record(('J',p),(kk,p)) if False else s.hist.append(((('J',p,kk),0,s.view()[0]),s.view()[1],s.rounds))
            s.last.setdefault(s.hist[-1][0],[]).append(s.base+len(s.hist)-1)
            return
    def apply(s,d,k):
        P=s.P;Q=s.Q; j=1
        if d[0]: P[0]+=k*d[0]
        idx=[(P,x) for x in (range(len(P)-4,len(P)) if len(P)>4 else range(1,len(P)))]+[(Q,x) for x in range(max(0,len(Q)-9),len(Q))]
        for L,x in idx:
            if d[j]:
                t=L[x]; L[x]=('g',t[1],t[2]+k*d[j]) if isinstance(t,tuple) and t[0]=='g' else new(t,val(t)+k*d[j])
            j+=1
def start(name,steps=20000):
    k,q=START[name]; T=[[None if x[3*b]=='-' else (int(x[3*b]),1 if x[3*b+1]=='R' else -1,ord(x[3*b+2])-65) for b in(0,1)] for x in TMS[k].split('_')]
    t={};p=lo=hi=0;q=ord(q)-65;n=0
    while True:
        w,d,q2=T[q][t.get(p,0)];t[p]=w;p+=d;q=q2;n+=1
        if p>hi:hi=p
        if p<lo:
            lo=p
            if q==0 and n>=steps: break
    return k,''.join(str(t.get(i,0)) for i in range(p,hi+1)).rstrip('0'),n
def main():
    name=sys.argv[1]
    if sys.argv[2]=='check':
        k,x,n=start(name); S=Sim(k,items(x)); R=x; r=0; ok=0; T=int(sys.argv[3])
        while r<T:
            S.step()
            while r<S.rounds: R=rnd(k,R,0); r+=1
            y=txt(S.list()).rstrip('0')
            if y!=R.rstrip('0'): print('DIFF at round',r,'op',S.ops); print(items(R.rstrip('0'))[:40]); print(items(y)[:40]); return
            ok+=1
        print(name,'start step',n,': compared',ok,'states up to round',r,'all equal; ops',S.ops,'jumps',S.jumps,'long periods',S.sj)
    if sys.argv[2]=='run':
        k,x,n=start(name); S=Sim(k,items(x)); t0=time.time(); nx=1
        try:
            while time.time()-t0<float(sys.argv[3]):
                S.step()
                if S.rounds.bit_length()>nx: nx=S.rounds.bit_length()+int(sys.argv[4]) if len(sys.argv)>4 else S.rounds.bit_length()+12; print(name,'rounds 10^%.1f'%(S.rounds.bit_length()*.30103),'ops',S.ops,'items',len(S.P)+len(S.Q),'%.0fs'%(time.time()-t0),flush=True)
        except Halt: print('HALT')
        except Odd as e: print('STOP',str(e)[:600])
        print(name,'end: rounds 10^%.1f'%(S.rounds.bit_length()*.30103),'ops',S.ops,'jumps',S.jumps,S.sj,'memo',len(memo[k])); print(str(S.list())[:700])
if __name__=='__main__': main()
