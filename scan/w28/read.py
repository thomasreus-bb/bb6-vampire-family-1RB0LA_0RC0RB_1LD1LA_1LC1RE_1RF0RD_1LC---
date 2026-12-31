# readings of 65140 after busycoq PR #176, W28Defs.v (own Python version of `next`)
import sys
sys.set_int_max_str_digits(0)
def parse(n):
    l=[];z=0
    while True:
        lo=n&3; m=n>>2
        if n==1 or n==0: return None
        if lo==0: z+=2;n=m
        elif lo==1: l.append((z+2,1));z=0;n=m
        elif lo==2: l.append((z+2,2));return l,m
        else: l.append((z+2,3));return l,m
def nxt(s):
    M,A,h,p,aux=s; r=parse(A)
    if r is None: return None
    l,u=r; ln=sum(d for d,_ in l); eta={2:1,3:4,1:0}[l[-1][1]]
    rest=ln; e=eta
    for i,(d,c) in enumerate(l):
        rest_=sum(x for x,_ in l[i:]); k=d-1+(1 if c==2 else 0); e+=2**(3*rest_//2)*(2**(k+2)-(3 if i==0 else 1))
    q=ln;D=M+3*q//2+1;L=p-q
    def ret(d,v,a):
        J=a//2;b=a%2;n=d+J+1;M2=n+b
        if not(0<v<=2**d):return None
        return (M2,2**(J-1)*(2**(d+1)-2*v+1),'S' if b else '-',M2-1,False)
    if h=='S': return ret(D,e+2*(3*2**L-u-1),3*(L+1)+1)
    if h=='H': return ret(D,e+2*(2**L-u-1),3*L) if 2**(L-1)<u else None
    Y=2**(D-1)+u-(e+1)//2; f=Y.bit_length()-1
    if e%2==0: return (D,Y+1-2**f,'S',f,True)
    if f==D-1: return (D+1,Y+1,'H',D,True)
    return ret(D+1,2*(2**D-Y-1),3*(D-1)+1)
s=(6,6,'S',5,False);out=[]
for i in range(26):
    out.append((s[0],parse(s[1])and sum(d for d,_ in parse(s[1])[0]),(s[1]&-s[1]).bit_length(),s[2],s[4]))
    s=nxt(s)
    if s is None: print('stuck',i);break
print('65140: M, digits read, trailing zeros+1, mark, aux'); print(*out,sep='\n')
