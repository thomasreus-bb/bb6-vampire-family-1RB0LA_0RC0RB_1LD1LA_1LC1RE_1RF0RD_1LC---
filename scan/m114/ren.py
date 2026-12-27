# after a k4 -> k4 round: n = 2p+c, c in {1,3}. A segment = renewal to renewal is p -> (A p + B)/2^e with A odd.
from walk import *
import random,collections,math,sys
def segment(c,x,maxbits=10**9):
    """x = low bits of p (int). returns c',A,e,y,rounds,loss with p' = y + A*u for p = x + 2^e u (x reduced to e bits)."""
    # p = known + 2^e*q ; n = bn+an*q, p=bp+ap*q
    s=1; e=1; b=x&1; bn=2*b+c; an=4; bp=b; ap=2; # n=2p+c = 4q+2b+c
    R=0;L=0
    while True:
        r=bn%4; assert an%4==0
        t=T[s][r]; L+=LOSS[s][r]; R+=1; m=bn//4; am=an//4
        bn2=t[1]*m+t[2]*bp+t[3]; an2=t[1]*am+t[2]*ap
        bp2=t[4]*m+t[5]*bp+t[6]; ap2=t[4]*am+t[5]*ap
        ren = s==1 and t[0]==1
        s,bn,an,bp,ap=t[0],bn2,an2,bp2,ap2
        if ren:
            assert (bn-2*bp) in (1,3) and an==2*ap and ap%2==1
            return bn-2*bp,ap,e,bp,R,L
        # next round needs n mod 4 : an is odd here
        need=0
        while (an<<need)%4: need+=1
        j=(x>>e)&((1<<need)-1); bn+=an*j; bp+=ap*j; an<<=need; ap<<=need; e+=need
def start():
    s,n,p,f=0,F0,0,F0;R=0
    while True:
        s0=s; s,n,p,l=rnd(s,n,p); f-=l;R+=1
        if s0==1 and s==1: return n-2*p,p,R,F0-f
if __name__=="__main__":
    c,p,R,L=start(); print("start",c,p,R,L)
    # check against the walk
    s,n,q,LL=1,2*p+c,p,L; RR=R; mx=0;E=0;N=0;H=collections.Counter()
    while R<60000:
        c,A,e,y,r,l=segment(c,p); p=y+A*(p>>e); R+=r;L+=l;E+=e;N+=1;mx=max(mx,e)
        while RR<R:
            s,n,q,d=rnd(s,n,q);LL+=d;RR+=1
        assert s==1 and q==p and n==2*p+c and L==LL
    print("ok",R,L,"bits",E,"segments",N,"max e",mx,"bits/round",E/R,"loss/round",L/R,"size bits/round",p.bit_length()/R)
    # random statistics
    random.seed(1); R=L=E=0;lA=0;Emax=0;c=1;N=1000000
    for i in range(N):
        c,A,e,y,r,l=segment(c,random.getrandbits(600)); R+=r;L+=l;E+=e;lA+=math.log2(A);Emax=max(Emax,e)
    print("random: e/seg",E/N,"r/e",R/E,"loss/e",L/E,"log2A/e",lA/E,"max e",Emax)
    f=F0; Etot=f/(L/E); print("total bits %.4g rounds %.4g"%(Etot,Etot*R/E)); g=lA/E-1; print("peak size GB",Etot*g/(1+g)/8e9)
