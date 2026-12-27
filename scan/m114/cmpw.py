# final state of drv against the walk made round by round
import sys
from walk import *
d,f0=sys.argv[1],int(sys.argv[2]); i,f,e,R,N,res,c,tr=map(int,open(d+'/ckpt').read().split()); x=int.from_bytes(open(f'{d}/X.{i}','rb').read(8*N),'little')
s,n,p,g=0,F0,0,f0
for k in range(R): s,n,p,l=rnd(s,n,p); g-=l
print("rounds",R,"f",f,g,"form",s,"c",c,n-2*p,"digits equal:",(p-x)%(1<<(64*N))==0 if tr else p==x,"trunc",tr,"limbs",N,"of",p.bit_length()//64+1)
