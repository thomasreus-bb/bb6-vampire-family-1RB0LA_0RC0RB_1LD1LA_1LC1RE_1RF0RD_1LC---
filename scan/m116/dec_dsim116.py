import re,sys
NM={'111100111100':'Y','11110011001100':'X','1111001111':'E','011111':None}
def tok(cu):
    if cu in NM: return NM[cu]
    # split into known pieces greedily
    out=[];i=0
    while i<len(cu):
        for k in ('11110011001100','111100111100'):
            if cu.startswith(k,i): out.append(NM[k]); i+=len(k); break
        else:
            if cu[i:]=='1111001111': out.append('E'); break
            out.append('['+cu[i:]+']'); break
    return ' '.join(out)
for line in open(sys.argv[1]):
    m=re.match(r'BELL (\d+) steps=(\d+) lo=(-?\d+) width=(\d+) sweeps=(\d+) memo=\d+ : \[(\d*)\](.*)',line)
    if not m: continue
    n=int(m.group(1)); st=int(m.group(2))-13
    t=m.group(7).split(); parts=[]
    for i in range(0,len(t),2):
        g=int(t[i]); cu=t[i+1].strip('[]')
        parts.append('B^%d'%g if g>1 else ('B' if g==1 else '')); parts.append(tok(cu))
    s=' '.join(p for p in parts if p)
    print('Bell %d  steps=%d  sweeps=%s  width=%s: %s'%(n,st,m.group(5),m.group(4),s))
