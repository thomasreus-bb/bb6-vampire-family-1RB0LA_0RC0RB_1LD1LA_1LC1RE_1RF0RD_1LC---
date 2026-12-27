# last rounds: walk from the checkpoint with the low digits until the counter is < 4; prints the exact event and the known digits
import sys
from walk import *
def last(d):
    i,f,e,R,N,res,c,tr=map(int,open(d+'/ckpt').read().split()); x=int.from_bytes(open(f'{d}/X.{i}','rb').read(8*N),'little'); V=64*N
    # keep only what is needed
    V=min(V,8*f+4000); x%=1<<V
    s=1;p=x;n=2*x+c
    while f>=4:
        s,n,p,l=rnd(s,n,p); f-=l; R+=1; V-=2
        if R%200==0: M=1<<V; n%=M;p%=M
    return R,"k3 k4 k6 k7 a b".split()[s],f,n%(1<<V),p%(1<<V),V
if __name__=="__main__":
    for d in sys.argv[1:]:
        R,s,f,n,p,V=last(d); print("round",R,"form",s,"f",f,"valid bits",V,"n mod 2^64",n%2**64,"p mod 2^64",p%2**64)
