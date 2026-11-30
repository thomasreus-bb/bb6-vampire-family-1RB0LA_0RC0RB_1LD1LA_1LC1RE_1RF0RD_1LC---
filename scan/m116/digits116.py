# Derive the per-sweep transition table of the defects of no. 116 from a direct run.
# usage: ./ledge TM 30000000 6200 > le.txt; ./sweep TM 30000000 > sw.txt; python3 digits116.py le.txt sw.txt
import re,sys
from collections import Counter
rows=[l.split() for l in open(sys.argv[1])]
sw=[l.split() for l in open(sys.argv[2])]
tape_at={int(r[0]):r for r in rows}
def defects(seg):
    ones=[(m.start(),len(m.group())) for m in re.finditer(r'1+',seg)]
    res=[];cur=None
    for i,(s,L) in enumerate(ones):
        if i==0: continue
        if L!=8:
            if cur and s-cur[2]<=4: cur[1].append(L); cur[2]=s+L
            else: cur=[s,[L],s+L]; res.append(cur)
    return [(c[0],'.'.join(map(str,c[1]))) for c in res]
A=[i for i,x in enumerate(sw) if x[2]=='A']
seq=[]
for a,b in zip(A,A[1:]):
    t=int(sw[a][0]); lo=int(sw[a][1])
    reach=max(int(x[3]) for x in sw[a+1:b+1])-lo
    r=tape_at[t]; w=int(r[1]); seg=r[3][:w-1]
    seq.append((t,defects(seg),reach,w))
T=Counter()
for (t,d,reach,w),(t2,d2,_,w2) in zip(seq,seq[1:]):
    if len(d)!=len(d2) or w2-w!=2: continue
    for (p,f),(p2,f2) in zip(d,d2):
        passed = reach > p+30
        T[(f,'pass' if passed else 'turn',f2,p2-p-2)]+=1
        if not passed: break
for k,v in sorted(T.items(),key=lambda kv:-kv[1]): print(v,*k)
