# gaps near the right end of no. 148 shrink linearly per Bell; when does each run out, and how large are the neighbours then?
import re
rows={}
for l in open('near2600.txt'):
    if ' : ' in l: rows[int(l.split()[1])]=([int(x) for x in re.findall(r'B\^(\d+)',l)],re.findall(r'width=(\d+)',l)[0])
bs=sorted(rows); last=bs[-1]
def series(B1,B2):            # constant-rate gaps from the right end between two Bells; best alignment
    g1,g2=rows[B1][0][::-1],rows[B2][0][::-1]; bm=(B1+B2)//2; gm=rows[bm][0][::-1]; best=[]
    for a in (0,1,2):
        for b in (0,1,2):
            for c in (0,1,2):
                o=[]
                for i in range(60):
                    if max(i+a,i+b,i+c)>=min(len(g1),len(gm),len(g2)): break
                    x,y,z=g1[i+a],gm[i+b],g2[i+c]; r1=(x-y)/(bm-B1); r2=(y-z)/(B2-bm)
                    if r1<=0 or r2<=0 or abs(r1-r2)>0.35*r1+0.4: break
                    o.append((z,(x-z)/(B2-B1)))
                if len(o)>len(best): best=o
    return best
cand=[(len(series(p,q)),p,q) for p in range(1500,1640,20) for q in range(last-30,last+1,3)]
n,b1,b2=max(cand); best=series(b1,b2)
print('Bell',b1,'..',b2,'width 10^%d'%(len(rows[b2][1])-1),'gaps with a nearly constant rate, from the right end:',len(best))
for i,(c,r) in enumerate(best[:14]): print('  gap %d: %d blocks, -%.2f per Bell, empty near Bell %d'%(i,c,r,b2+c/r))
ev=[]
for i,(c,r) in enumerate(best):
    t=c/r; nb=[best[j][0]-best[j][1]*t for j in (i-1,i+1) if 0<=j<len(best)]
    ev.append((b2+t,i,[int(x) for x in nb if x>0]))
ev.sort()
print('next runs out (first order, before any merge):')
for e in ev[:12]: print('  Bell %d gap %d neighbours then %s'%(e[0],e[1],e[2]))
print('smallest neighbour in this list:',min(min(e[2]) for e in ev if e[2]))
