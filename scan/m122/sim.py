"""own exact list simulator for no. 122.  State: words W[0..k], blocks B[0..k]: tape = W0 (010)^B0 W1 (010)^B1 ... , head in F right of it.
Single trips: plain machine on shortened blocks, once per long block again with two more copies -> exact linear map (cached).
Many trips: base-4 counting of the lowest standard digits (rules proved in Lean in the explorer folder; own code, tested below)."""
import ctypes,re,os
lib=ctypes.CDLL(os.path.join(os.path.dirname(os.path.abspath(__file__)),'trip.so')); lib.trip.restype=ctypes.c_long; lib.trip.argtypes=[ctypes.c_char_p]+[ctypes.c_long]*3+[ctypes.POINTER(ctypes.c_long)]*2
class Halt(Exception): pass
RUN=re.compile(r'(?:010){3,}')
def parse(s):
    s=s.lstrip('0')
    if s.startswith('10010') or s=='10': s='0'+s     # leading 0 of a block at the left end
    m=re.search(r'(?:010)*$',s); body=s[:m.start()]; x=len(m.group())//3; W=[];B=[];p=0
    for g in RUN.finditer(body): W.append(body[p:g.start()]); B.append(len(g.group())//3); p=g.end()
    W.append(body[p:]); B.append(x); return W,B
def raw(W,B):
    s=''.join(w+'010'*b for w,b in zip(W,B)); n=len(s)+400; pad=200
    buf=ctypes.create_string_buffer(bytes(pad)+bytes(map(int,s))+bytes(n-pad-len(s)),n); l=ctypes.c_long();st=ctypes.c_long()
    r=lib.trip(buf,n,pad+len(s),4000*n+10**6,l,st)
    if r==-1: raise Halt
    assert r>0,('trip',r,W,B)
    return ''.join('1' if z else '0' for z in buf.raw[:r]),l.value<=pad+len(W[0])+1
cache={}; LONG=13
def one(W,B):
    """one trip; returns W,B,left (whether the head reached the left end)"""
    S=[b if b<LONG+2 else LONG+(b-LONG)%2 for b in B]; key=(tuple(W),tuple(S))
    if key not in cache:
        try:
            s0,l=raw(W,S); W0,B0=parse(s0); D=[]
            for j,b in enumerate(S):
                if b>=LONG:
                    Q=list(S);Q[j]+=2; W1,B1=parse(raw(W,Q)[0]); assert W1==W0,(W,S,j)
                    d=[x-y for x,y in zip(B1,B0)]; assert sum(d)==2 and all(x>=0 for x in d),(W,S,d); D.append((j,[(i,x//2) for i,x in enumerate(d) if x]))
            cache[key]=(W0,B0,D,l)
        except Halt: cache[key]=None
    c=cache[key]
    if c is None: raise Halt
    W0,B0,D,l=c; R=list(B0)
    for j,d in D:
        for i,x in d: R[i]+=(B[j]-S[j])*x
    return list(W0),R,l
STD=re.compile(r'(011)?((?:1010)*)([01])$')
dc={}
def dig(w):
    if w not in dc:
        m=STD.match(w); dc[w]=None if not m else (2 if m[1] else 0)+(m[3]=='0')
    return dc[w]
def setdig(w,d):
    c=w[3:-1] if dig(w)>1 else w[:-1]; return ('011' if d>1 else '')+c+('0' if d&1 else '1')
def hits(v,n,i,r):  # how many x in (v,v+n] are carries into digit i arriving at value r: x = r*4^i mod 4^(i+1)
    m=4**(i+1); a=r*4**i; return (v+n-a)//m-(v-a)//m
def jump(W,B,limit=None):
    k=len(W); m=0
    while m<k-1 and dig(W[k-1-m]) is not None: m+=1
    # digits 0..m-1 are words k-1-i; block right of digit i is B[k-1-i], left B[k-2-i]
    while m>=1:
        v=sum(dig(W[k-1-i])*4**i for i in range(m)); n=4**m-1-v
        def change(n):
            C={}
            for i in range(m):
                R=k-1-i
                C[R]=C.get(R,0)+hits(v,n,i,2)+hits(v,n,i,0); C[R-1]=C.get(R-1,0)-2*hits(v,n,i,2)
            C[k-1]=C.get(k-1,0)+n; return C
        ok=lambda n: all(B[j]+c>=4 for j,c in change(n).items())
        if n>0 and ok(n):
            C=change(n); B=list(B); W=list(W)
            for j,c in C.items(): B[j]+=c
            for i in range(m): W[k-1-i]=setdig(W[k-1-i],3)
            return W,B,n
        m-=1
    return W,B,0
def adv(W,B):
    W1,B1,n=jump(W,B)
    if n: return W1,B1,n,False
    W1,B1,l=one(W,B); return W1,B1,1,l
def text(W,B): return ''.join(w+'010'*b for w,b in zip(W,B)).lstrip('0')
if __name__=='__main__':
    import random,sys
    rnd=random.Random(int(sys.argv[1])); steps=jumps=halts=0
    for it in range(int(sys.argv[2])):
        k=rnd.randint(1,4); W=[rnd.choice(['','1','10','110'])];B=[rnd.randint(0,30)]
        for _ in range(k):
            d=rnd.randint(0,3); W.append(('011' if d>1 else '')+'10'*(2*rnd.choice([0,0,0,1,2]))+str(1-d%2)); B.append(rnd.randint(1,45))
        s=text(W,B); trips=0
        try:
            while trips<600:
                P=(W,B); W,B,n,l=adv(W,B); trips+=n; jumps+=n>1
                if trips>5000: break
                for _ in range(n): s=raw([s],[0])[0].lstrip('0')
                if text(W,B)!=s: print("DIFF",it,trips,n,P,"->",W,B,"true",parse(s)); sys.exit(1)
                steps+=n
        except Halt:
            try: raw([s],[0]); print('mismatch: only list halts',it)
            except Halt: halts+=1
    print('trips equal',steps,'jumps',jumps,'halts',halts,'of',it+1,'cache',len(cache))
