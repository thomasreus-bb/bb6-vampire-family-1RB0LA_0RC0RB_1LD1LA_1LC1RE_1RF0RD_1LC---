import itertools
def tab(t): return [[r[0:3],r[3:6]] for r in t.split('_')]
A=dict(l.split()[:2] for l in open('/home/claude/bb6-vampire-family-1rb0la_0rc0rb_1ld1la_1lc1re_1rf0rd_1lc---/scan/holdouts_465_annotated.txt') if l[0].isdigit())
base=tab(A['65140'])
def usage(t,N,s0=0):
    T={};D=tab(t);s=s0;p=0;u={}
    for n in range(N):
        b=T.get(p,0);u[s,b]=u.get((s,b),0)+1;c=D[s][b]
        if c=='---':return n,u
        T[p]=int(c[0]);p+=1 if c[1]=='R' else -1;s=ord(c[2])-65
    return None,u
for i in ['140108','152797','98225','132322','67116','70169']:
    X=tab(A[i])
    for p in itertools.permutations(range(6)):
        for mir in(0,1):
            f=lambda c:c if c=='---' else c[0]+(c[1] if not mir else 'LR'[c[1]=='L'])+'ABCDEF'[p[ord(c[2])-65]]
            Y=[None]*6
            for k in range(6): Y[p[k]]=[f(c) for c in X[k]]
            df=[('ABCDEF'[k]+str(b),base[k][b],Y[k][b]) for k in range(6) for b in(0,1) if base[k][b]!=Y[k][b]]
            if len(df)<=2:
                h,u=usage('_'.join(a+b for a,b in Y),3000000,p[0]); h0,u0=usage(A['65140'],3000000)
                print(i,A[i],'mirrored' if mir else '','start','ABCDEF'[p[0]],'diff',df,'uses',[ (u.get((ord(d[0][0])-65,int(d[0][1])),0),u0.get((ord(d[0][0])-65,int(d[0][1])),0)) for d in df])
