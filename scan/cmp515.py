import re,sys
def parse(tm):
    g=tm.split('_'); T={}
    for i,s in enumerate(g):
        for b in (0,1):
            x=s[3*b:3*b+3]; T[(i,b)]=None if x[0]=='-' else (x[0],x[1],ord(x[2])-65)
    return T,len(g)
def fmt(T,n):
    out=[]
    for i in range(n):
        s=''
        for b in (0,1):
            t=T[(i,b)]; s+='---' if t is None else t[0]+t[1]+chr(65+t[2])
        out.append(s)
    return '_'.join(out)
def mirror(T): return {k:(None if v is None else (v[0],'L' if v[1]=='R' else 'R',v[2])) for k,v in T.items()}
def renum(T,n):
    order=[0]; i=0
    while i<len(order):
        s=order[i]
        for b in (0,1):
            t=T[(s,b)]
            if t and t[2] not in order: order.append(t[2])
        i+=1
    for s in range(n):
        if s not in order: order.append(s)
    m={s:j for j,s in enumerate(order)}
    return {(m[s],b):(None if v is None else (v[0],v[1],m[v[2]])) for (s,b),v in T.items()}
def canon(tm):
    T,n=parse(tm)
    return min(fmt(renum(X,n),n) for X in (T,mirror(T)))
H=[l.strip() for l in open('scan/holdouts_515.txt') if l.strip()]
HC={canon(h) for h in H}
print('holdouts',len(H),len(HC))
lines=open(sys.argv[1] if len(sys.argv) > 1 else 'scan/bell_candidates.md').read().split('\n')
for ln,l in enumerate(lines):
    m=re.search(r'<a id="t(\d+)"></a>',l)
    if not m: continue
    cells=l.split('|')
    codes=re.findall(r'`([01][LR][A-F]|---)?([^`]*)`',cells[3])
    code=''.join(a+b for a,b in codes).replace('`','')
    code='_'.join(re.findall(r'`([^`]*)`',cells[3]))
    mark='green' if '🟩' in cells[1] else ('red' if 'mark_red' in cells[1] else (re.search(r'alt="(\w+)"',cells[1]).group(1) if 'alt=' in cells[1] else 'none'))
    inH=canon(code) in HC if re.fullmatch(r'([01][LR][A-F]|---){2}(_([01][LR][A-F]|---){2}){5}',code) else None
    print(ln+1,m.group(1),mark,code,'IN' if inH else ('NOT' if inH is False else 'BADCODE'))
