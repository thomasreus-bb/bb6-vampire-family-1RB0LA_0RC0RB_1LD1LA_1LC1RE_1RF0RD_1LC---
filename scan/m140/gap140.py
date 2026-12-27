#!/usr/bin/env python3
"""gap140.py -- own program for the table of nos. 118, 129, 140 (and 144): a map on lists of gaps, run many passes at once.
The rules of a pass were published by the busy-beaver-explorer (page of 1RB---_0RC0LA_..., 27 Dec 2026); this code is written new
and is checked against the plain machine (`check`, `blank`).
Tape (naming of no. 140) when the head stands on a new cell at the right end in state B: single ones, gaps of zeros between them.
z = list of gaps, nearest first, without the leading 3.  A pass changes z and has a kind: S (a 3 is put in front) or F (1,1,1 in front).
L is z as a stack of [gap, count], front = end of the Python list."""
import sys, random, itertools, time
sys.setrecursionlimit(10**6)
TM='1RB---_0RC0LA_1LD0RB_1LE0LF_1RC1LF_0LC0LB'
START={'140':[3,1,0],'118':[1,0],'144':[1,1,1,1,0],'129':[1,0,1,1,0]}
T={}
for i,s in enumerate(TM.split('_')):
    for b in (0,1):
        x=s[3*b:3*b+3]; T[i,b]=None if x[0]=='-' else (int(x[0]),1 if x[1]=='R' else -1,ord(x[2])-65)
class Halt(Exception): pass
def machine_pass(z):
    t={-3:1}; p=-3
    for g in z: p-=g+1; t[p]=1
    h=0;q=1;hi=0
    while True:
        r=T[q,t.get(h,0)]
        if r is None: raise Halt
        t[h],d,q=r[0],r[1],r[2]; h+=d
        if h>hi:
            hi=h
            if q==1:
                o=sorted((k for k,v in t.items() if v),reverse=True)
                if o[0]==h-3:
                    y=[a-b-1 for a,b in zip(o,o[1:])]
                    return ('S',y[1:]) if y[0]==3 else ('F',y[3:])
def push(L,v,c=1):
    if c>0:
        if L and L[-1][0]==v: L[-1]=[v,L[-1][1]+c]
        else: L.append([v,c])
def pop(L):
    v,c=L[-1]
    if c==1: L.pop()
    else: L[-1]=[v,c-1]
    return v
def rle(z):
    L=[]
    for v in reversed(z): push(L,v)
    return L
def flat(L): return [v for v,c in reversed(L) for _ in range(c)]
def one(L):
    """one pass on L in place, returns the kind.  back = what is rebuilt on the way back, in order of reading"""
    back=[]
    def minus():                                   # go on with the next gap one smaller; the only halting place
        if L:
            g=pop(L)
            if g==0: raise Halt
            push(L,g-1)
    def front(*g):
        for v in reversed(g): push(L,v)
    while True:
        if not L: front(1,0); k='F'; break
        v,c=L[-1]
        if v==3: L.pop(); back.append((3,c)); continue
        if v==5: L.pop(); back.append((1,3*c)); continue
        pop(L)
        if v==1:
            if L: push(L,pop(L)+2)
            k='S'; break
        if v>=6: front(1,0,v-6); k='F'; break
        if v==4: back.append((1,3)); minus(); continue
        if v==0:
            if not L: front(1,0); k='S'; break
            g=pop(L)
            if g>=2: front(1,0,g-2); k='S'; break
            if g==0: minus()
            back.append('x'); continue
        # v == 2
        if not L: front(5,1,0); k='S'; break
        g=pop(L)
        if g==1: front(3,0); k='S'; break
        if g>=6: front(5,1,0,g-6); k='S'; break
        if g==5: back+=[(5,1),'x']; continue
        if g==4: minus(); back+=[(5,1),'x']; continue
        if g==3: back.append('23'); continue
        if g==2: back.append('22'); push(L,2); continue
        if not L: front(3,0); k='F'; break          # 2,0
        if L[-1][0]>=4: front(3,0,pop(L)-4); k='F'; break
        g=pop(L)
        if g in (0,2): minus()
        back+= [(5,1)] if g<2 else [(3,1),(1,2)]
    for e in reversed(back):
        if e=='x':
            if k=='F': k='S'; push(L,1,3)
            else: k='F'
        elif e=='23': front(*((5,3) if k=='F' else (3,0,1))); k='S'
        elif e=='22': front(*((5,) if k=='F' else (3,0,pop(L)-2))); k='S'
        else: push(L,*e)
    return k
def lead3(L): return L.pop()[1] if L and L[-1][0]==3 else 0
class Slow(Exception): pass
budget=[None]
def adv(L,N):
    """up to N passes (None: no limit) on L (no 3 in front), stops after the first pass of kind F.  Returns (passes, extra 3s for the front, kind)"""
    done=g=0; g+=lead3(L)
    while N is None or done<N:
        room=None if N is None else (N-done)//3
        if len(L)>1 and L[-1]==[1,1] and L[-2][0]==3 and L[-2][1]>=2 and room!=0:
            m=L[-2][1]; del L[-2:]                   # layer 1,3^m,z : 3 passes = 1 pass on z, one 3 of m used, one 3 to the front
            q=m-1 if room is None else min(m-1,room)
            d,a,k=adv(L,q)
            if k=='F':
                push(L,3,m+a-d); push(L,1,3)         # d-1 full rounds, the last one stops in its second pass
                return done+3*(d-1)+2, g+d-1, 'F'
            push(L,3,m+a-d); L.append([1,1]); done+=3*d; g+=d
            continue
        if len(L)>=4 and L[-1]==[1,1] and L[-2]==[0,1] and L[-3]==[1,1] and L[-4][0]==3 and L[-4][1]>=4 and room!=0:
            q=L[-4][1]-2 if room is None else min(L[-4][1]-2,room)   # layer 1,0,1,3^m : nothing behind it is reached
            L[-4]=[3,L[-4][1]-q]; g+=q; done+=3*q; continue
        if budget[0] is not None:
            budget[0]-=1
            if budget[0]<0: raise Slow
        k=one(L); done+=1
        if k=='F': return done,g,'F'
        g+=lead3(L)
    return done,g,'S'
def era(L):
    """all passes up to and including the next one of kind F (L = whole z), in place; returns their number"""
    n=lead3(L); d,g,k=adv(L,None); push(L,3,n+d-1+g); push(L,1,3); return d
def digits(L): return [c for v,c in L if v==3 and c>3]
def main():
    c=sys.argv[1]
    if c=='check':
        n=h=0
        for size in range(6):
            for z in itertools.product(range(8),repeat=size):
                try: a=machine_pass(list(z))
                except Halt: a='H'
                L=rle(z)
                try: k=one(L); b=(k,flat(L))
                except Halt: b='H'
                assert a==b,(z,a,b); n+=1; h+=a=='H'
        print(n,'lists: a pass equals the machine;',h,'halt')
        r=random.Random(1); n=h=0
        while n<1500:
            z=[]
            for _ in range(r.randrange(1,5)): z+=r.choice(([1],[1],[1]*3,[5],[0,1],[4,1],[1,0,1],[0],[2,1],[2]))+[3]*r.choice((0,1,2,3,6,12,20) if n%2 else (0,0,1,2,3))
            z+=r.choice(([],[0],[2],[4],[1,1,1,1,0],[1,0])); L=rle(z); lim=r.choice((40,150)); y=list(z)
            try: n0=lead3(L); d,g,k=adv(L,lim); res=([1,1,1] if k=='F' else [])+[3]*(n0+d-(k=='F')+g)+flat(L)
            except Halt: res='H'
            try:
                for i in range(lim if res=='H' else d): kk,y=machine_pass(y); y=([3] if kk=='S' else [1,1,1])+y
                if res=='H':
                    for i in range(100000): kk,y=machine_pass(y); y=([3] if kk=='S' else [1,1,1])+y
            except Halt: y='H'
            assert res==y,(z,res,y); n+=1; h+=res=='H'
        print(n,'random lists, up to 150 passes at once: equal to the machine;',h,'halt')
    if c=='blank':     # visits of the machine from blank tape
        for name,st in (('140',0),('118',2),('144',3),('129',4)):
            t={};h=0;q=st;hi=0;v=[]
            for n in range(1,3000001):
                r=T[q,t.get(h,0)]; t[h],d,q=r[0],r[1],r[2]; h+=d
                if h>hi:
                    hi=h
                    if q==1 and t.get(h-3) and not t.get(h-2) and not t.get(h-1):
                        o=sorted((k for k,x in t.items() if x),reverse=True); y=[a-b-1 for a,b in zip(o,o[1:])]
                        v.append((n,y))
            y=START[name]; idx=[i for i,x in enumerate(v) if x[1]==y]; assert idx,(name,v[:6]); i=idx[0]; L=rle(START[name]); ok=0
            y=START[name]
            L=rle(y); i0=i; tot=0
            while True:
                d=era(L); tot+=d
                if i0+tot>=len(v): break
                w=v[i0+tot][1]; assert w==flat(L),(name,tot,w,flat(L)); ok+=1
            print('no.',name,'start list after step',v[i0][0],'; eras compared with the plain machine:',ok,'equal; visits',len(v))
    if c=='run':
        name,sec=sys.argv[2],float(sys.argv[3]); L=rle(START[name]); t0=time.time(); n=0; e=0
        from math import log10
        nx=100
        while time.time()-t0<sec:
            n+=era(L); e+=1
            if e%2000==0 or n.bit_length()>nx: nx=n.bit_length()*1.5; print(name,'eras',e,'passes 10^%.1f'%(n.bit_length()*0.30103),'digits',len(digits(L)),'far digits',digits(L)[:4],flush=True)
if __name__=='__main__': main()
