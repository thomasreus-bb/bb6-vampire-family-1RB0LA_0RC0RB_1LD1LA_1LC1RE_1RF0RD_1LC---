# own check of the pass map of id 161169 against the plain Turing machine
import sys
tm="1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE"
D=[[None if r[3*b]=='-' else (int(r[3*b]),1 if r[3*b+1]=='R' else -1,ord(r[3*b+2])-65) for b in(0,1)] for r in tm.split('_')]
def events(N):
    T={};p=0;s=0;hi=0;lo=0;o=[]
    for n in range(N):
        q=D[s][T.get(p,0)]
        if q is None: return o,n
        T[p]=q[0];p+=q[1];s=q[2]
        if p<lo: lo=p
        if p>hi:
            hi=p
            if s==2:
                a=lo
                while not T.get(a,0):a+=1
                w=[T.get(i,0) for i in range(a,hi)]
                x=0
                while w[2*x:2*x+2]==[1,0]:x+=1
                if not any(w[2*x:]): o.append((x,len(w)-2*x,n))
    return o,None
def v2(n):return (n&-n).bit_length()-1
def step(N,q):  # event (x,y): N=x+y/2-2, q=y/2
    p=N-q-2; j=v2(p)
    if j>q+1: return None
    T=(p>>j)+q+2-j; r=v2(T); return N+2+r,((T>>r)+5)//2
if __name__=='__main__':
    ev,h=events(30000000); ok=bad=0; print(len(ev),ev[:6])
    for (x,y,_),(X,Y,_) in zip(ev,ev[1:]):
        if x<12 or y%2 or y<6: continue
        r=step(x+y//2-2,y//2)
        if r==(X+Y//2-2,Y//2): ok+=1
        else: bad+=1; print('bad',x,y,X,Y,r)
    print('ok',ok,'bad',bad)
    x,y,_=ev[60];N,q=x+y//2-2,y//2;k=0
    while True:
        s=step(N,q)
        if s is None: break
        N,q=s;k+=1
    print('first restart at',N,'q',q,'after',k)
