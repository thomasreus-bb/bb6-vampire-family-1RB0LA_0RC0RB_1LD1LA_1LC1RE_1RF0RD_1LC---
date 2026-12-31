# own versions of the four maps, checked against direct simulation
def m12891(s):
    x,c=s
    if c>=2*x: return (3*x+3,c-2*x+2)
    if c in(2*x-2,2*x-1): return None
    h=c//2
    return (x-h-2,3*h+(5 if c%2==0 else 8))
def m151878(s):
    x,y=s
    if y==2*x+1: return None
    if y==2*x+2: return (2*x+1,0)
    if y==2*x-1 and x>=2: return (2,4*x-2)
    h=y//2
    if y>2*x: return (2*x+2,y-2*x-3)
    return (2*h+2,2*x-2*h) if y%2==0 else (2*h+4,2*x-2*h-4)
def m9516(s):   # one clause
    m,k,b=s
    if b==0: return (m+1,0,2*k+2)
    if m>=3: return (m-3,k+2,b-1)
    if m==0: return (2*k+3,0,2) if b==1 else (2*k+2,1,b-2)
    if m==1:
        if k==0: return (0,0,b+2)
        return (2*k+5,0,2) if b==1 else (2*k+4,1,b-2)
    if k==0: return (0,1,0) if b==1 else None
    if k==1: return (0,1,b)
    return (2*k+3,0,2) if b==1 else (2*k+2,1,b-2)
G={('y',0):('y',2,1),('y',1):('y',7,4),('y',2):('Y',2,1),('Y',0):('y',5,1),('Y',1):('y',11,5)}
def m97525(s):  # far from the line only; 'near' otherwise
    t,a,r=s; q,e=divmod(a,3)
    if r<=q-1: return (t,a-3*r+1,4*r+2)
    if r>=q+7:
        if (t,e)==('Y',2): return ('Y',4*q+10,r-q-3)
        T,c,d=G[t,e]; return (T,4*q+c,r-q-d)
    return 'near'
