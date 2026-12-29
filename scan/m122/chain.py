# own chain of first blocks of no. 122: straightforward event replay with exact integers
import sys,pickle,time
def stretch(n,bl):
    """n left-end visits; bl=[(label,u)]; returns surviving list. deaths: sorted list of times of deaths further left"""
    D=[];out=[]
    for lab,u in bl:
        t=0; dead=False; i=0
        for i,d in enumerate(D):
            if u<=d-t:
                t+=u; dead=True; break
            u=(u-(d-t))<<2; t=d
        if not dead:
            if u<=n-t: t+=u; dead=True
            else: u-=n-t
        if dead:
            j=len(D)
            while j and D[j-1]>t: j-=1
            D.insert(j,t)
        else: out.append((lab,u))
    return out
bl=[]
for l in open('blocks.txt'):
    a,h,w=map(int,l.split()); bl.append((a,h<<60|w))
top=0
for i,(a,u) in enumerate(bl):
    if u>top:
        top=u
        if a%2: bl=bl[:i+1]; break
print('old blocks',len(bl),flush=True)
here=0;ends=0;V=0;t0=time.time()
while True:
    a,u=bl[0]; e=a-here-1
    if e%2==0: break
    r=stretch(2*e+1,[(x,4*y) for x,y in bl[1:]]); f=3*u-(3*e+1)//2; assert f>0
    bl=stretch(f,r); V+=2*e+1+f; here=a; ends+=1
    if ends%500==0: print(ends,e,len(bl),V.bit_length(),round(time.time()-t0),flush=True)
print('even width',e,'after',ends,'bits',V.bit_length())
n=12*u-6*e-2; r=stretch(2*e+1,[(x,4*y) for x,y in bl[1:]]); m=(n-14)//4
left=stretch(m,r); V+=2*e+1+m
print('first block words',n%4,'left',len(left),'width behind',left[0][0]-a-1,'total bits',V.bit_length())
q={y%4**40 for _,y in left}; print('u mod 4^40',q, 'min bits',min(y for _,y in left).bit_length())
for k in range(40,400,20): print(k,len({y%4**k for _,y in left}),end=' ')
pickle.dump((a,e,u,n,V,left),open('chain.pkl','wb'))
