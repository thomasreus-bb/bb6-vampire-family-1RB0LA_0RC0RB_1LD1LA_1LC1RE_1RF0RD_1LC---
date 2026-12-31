v2=lambda n:(n&-n).bit_length()-1
def buf(N,q):
    x=N-q+2;y=2*q;a,z,b,c=2,1,x-5,y//2+1
    while b%2: a+=(b-1)//2+1; z+=b-1; b=(z+3)//2; z=-1; c-=1
    a+=b//2+1; z+=b+4; J=-c; Y0=2**J*(z-4)+1; X=a-((2**J-1)*(z-4)+2*J+1)//2
    return X,Y0
def odd(N0): r=v2(N0); return N0+2+r,((N0>>r)+5)//2
def nx(N,q):
    p=N-q-2;j=v2(p)
    if j>q+1:return None
    T=(p>>j)+q+2-j;r=v2(T);return N+2+r,((T>>r)+5)//2
def window(Nstar,qstar,back,Y):
    X=Nstar-back; ent=set()
    for N0 in range(X-Y,X):
        s=odd(N0); 
        while s and s[0]<X and (s[0]-s[1]-2)%2==0: s=nx(*s)
        if s and s[0]>=X: ent.add(s)
    # every state that can be the first with N >= X, followed to N*
    res={}
    for s in ent:
        t=s
        while t and t[0]<Nstar: t=nx(*t)
        res[t]=res.get(t,0)+1
    return len(ent),res
if __name__=="__main__":
  for N,q in [(2497093,3),(164917633293320,6),(2270368501379637189,3)]:
      X,Y=buf(N,q); print('N',N,'q',q,'wall',X,'buffer',Y,'mod 3 =',Y%3)
      for back in (3000,100000,1000000):
          if back<N/2: print('   first states at N* - %d:'%back,window(N,q,back,5000))
