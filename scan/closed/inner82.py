"""No. 82: one step = one inner Bell.
Tape at the start of an inner Bell: 10 (001)^n 0001 (0|00) 01 0^b E, seen from the right end (state E of the mirrored machine).
Outer Bell with n = 2m-1:  m -> ceil(3m/2).  The inner Bell moves on only when m was even; it ends with the K-th even m (there m -> 3m/2+1),
then one more step (even: 3m/2-1, next variant 1; odd: (3m-1)/2, next variant 0).  K is linear in b for b fixed mod 4; K, the next b and E come from
small copies of the same situation, run on the real machine (srv)."""
import sys,time,random,pickle,os
from gmpy2 import mpz,f_mod_2exp,t_div_2exp,bit_length
import gmpy2
sys.setrecursionlimit(10000)
P3={}
def p3(s):
    if s not in P3: P3[s]=mpz(3)**s
    return P3[s]
def low(x,s):
    """s steps m -> ceil(3m/2) for 0 <= x < 2^s: (value, number of even m)"""
    if s<=24:
        x=int(x); c=0
        for _ in range(s):
            if x&1: x=(3*x+1)>>1
            else: x=3*x>>1; c+=1
        return mpz(x),c
    a=s>>1; b=s-a; v,c=low(f_mod_2exp(x,a),a); y=p3(a)*(x>>a)+v; w,d=low(f_mod_2exp(y,b),b); return p3(b)*(y>>b)+w,c+d
def jump(m,s):
    v,c=low(f_mod_2exp(m,s),s); return p3(s)*(m>>s)+v,c
def until(m,K):
    """run until exactly K even values have been met and the last one is still to come; returns m (even, the K-th), steps"""
    t=0; K-=1
    while K>0:
        s=K if K>64 else 1
        if s>1: s=1<<(s.bit_length()-1)
        P3k=[k for k in P3 if k>4*s]; 
        for k in P3k: del P3[k]
        m,c=jump(m,s); K-=c; t+=s
    while m&1: m=(3*m+1)>>1; t+=1
    return m,t
if __name__=='__main__':
    from n82 import *
    I2=re.compile(r'^(0001001|000100001)(0{12,})(1[01]*|)$')
    def path(V,b,E,seed):
        rd=random.Random(seed); B=('0001001','000100001')[V]+'0'*b+E; K=0; ends=0
        while True:
            rr=rd.choice((1,3)); s=90+(4*len(B)+3)//3; s+=(rr-s)%4
            p.stdin.write(f'{s} {B}\n'); st,m,B=p.stdout.readline().split(); c=2*int(m)-3*s
            if st!='1': return ('HALT',K,ends)
            if ends==0:
                K+=rr==3
                if c==5: assert rr==3; ends=1
                else: assert c==(1 if rr==3 else 3),(c,rr)
            else:
                assert c==(-3 if rr==3 else -1),('end',c,rr); x=I2.match(B); assert x,B; assert (len(x[1])==9)==(rr==3); return (K,len(x[2]),x[3])
    memo={}
    def rule(V,b,E):
        k=(V,b%4,E)
        if k not in memo:
            b0=41+(b-41)%4; R=[]
            for q in (b0,b0+4):
                o={path(V,q,E,sd) for sd in range(4)}
                if any(x[0]=='HALT' for x in o): return ('HALT',o)
                assert len(o)==1,(V,q,E,o); R.append(o.pop())
            assert R[0][2]==R[1][2],R
            memo[k]=(b0,R[0],R[1])
        b0,x,y=memo[k]; j=(b-b0)//4; return x[0]+j*(y[0]-x[0]),x[1]+j*(y[1]-x[1]),x[2]
    LIMT=float(sys.argv[1]); ck='inner82.ckpt'; t0=time.time()
    if os.path.exists(ck) and '-new' not in sys.argv: m,b,E,V,k,d=pickle.load(open(ck,'rb')); m=mpz(m)
    else:
        # first inner Bell from the real run: root of real82.py, n = 125, 22 outer Bells by the machine
        n=125; B='00010001001010000000001'
        for d in range(1,23):
            s=90+(4*len(B)+3)//3; s+=(n-s)%4; s=n if n<=s+400 else s
            p.stdin.write(f'{s} {B}\n'); st,q,B=p.stdout.readline().split(); n=int(q)+(n-s)//4*6
        x=I2.match(B); V=int(len(x[1])==9); b=len(x[2]); E=x[3]; m=mpz((n+1)//2); k=1; d=22
    print('inner Bell',k,'outer',d,'V',V,'b',b,'b mod 4',b%4,'E',E,'n mod 2^61-1:',(2*m-1)%(2**61-1),flush=True)
    while time.time()-t0<LIMT:
        r=rule(V,b,E)
        if r[0]=='HALT': print('*** HALT in inner Bell',k,'V',V,'b',b,'E',E,r); break
        K,b1,E1=r; t1=time.time(); m,t=until(m,K); m=3*m//2+1; d+=t+2
        if m&1: m=(3*m-1)//2; V=0
        else: m=3*m//2-1; V=1
        b,E=b1,E1; k+=1
        print('inner Bell',k,'outer',d,'V',V,'b',b,'b mod 4',b%4,'E',E,'n bits',bit_length(m)+1,'n mod 2^61-1:',(2*m-1)%(2**61-1),'%.1f s'%(time.time()-t1),flush=True)
        pickle.dump((int(m) if bit_length(m)<10**6 else m,b,E,V,k,d),open(ck,'wb'))
