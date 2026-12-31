import json,re,html,sys
sys.path.insert(0,'/home/claude/abgleich')
from cmp import *
O=dict(l.split()[:2] for l in open('/home/claude/w6/open.txt'))
A=dict(l.split()[:2] for l in open(R+'scan/holdouts_465_annotated.txt') if l[0].isdigit())
C={norm(l.split()[1])[0]:l.split()[0] for l in open('/home/claude/w6/cands.txt')}
import itertools,os
def T(t): return [[r[:3],r[3:]] for r in t.split('_')]
def close(a,b):
    X=T(a);Y=T(b);best=(9,)
    for p in itertools.permutations(range(6)):
        for m in(0,1):
            f=lambda c:c if c=='---' else c[0]+(c[1] if not m else 'LR'[c[1]=='L'])+'ABCDEF'[p[ord(c[2])-65]]
            k=0
            for i in range(6):
                for q in(0,1): k+=f(X[i][q])!=Y[p[i]][q]
                if k>=min(best[0],3): break
            else: best=(k,'ABCDEF'[p[0]],'mirror' if m else '')
    return best
if __name__=='__main__':
    cl=[l.split() for l in open('/home/claude/w6/cands.txt')]
    for i in sys.argv[1:]:
        t=O[i]; v=None
        for d in (t,): 
            p='/home/claude/ext/bbe/holdouts/'+d+'/status.json'
            if os.path.exists(p): v=json.load(open(p))
        n=[]
        for c,u in cl:
            b=close(t,u)
            if b[0]<=2: n.append('no. %s (%d diff%s)'%(c,b[0],', start '+b[1] if b[0]==0 else ''))
        for j,u in O.items():
            if j!=i:
                b=close(t,u)
                if b[0]==0: n.append('same table as open %s'%j)
        s=html.unescape(re.sub('<[^>]+>','',' '.join(v['verdict']))) if v else 'no folder'; h=(v or {}).get('halting_odds') or {}
        print('##',i,t,'| near:',', '.join(n) or '-','\n  ',s[:620],'\n   ODDS',h.get('p_ever'),'|',h.get('outlook'),h.get('route'))
