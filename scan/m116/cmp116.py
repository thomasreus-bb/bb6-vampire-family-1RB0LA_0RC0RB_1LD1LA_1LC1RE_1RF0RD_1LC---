import sys,re
src=open(__import__('os').path.join(__import__('os').path.dirname(__file__),'decbs116.py')).read().split('for line in open')[0]
exec(src)
B='1111111100'
def gparse(t):
    cs=[];gs=[];p=0;n=len(t)
    while True:
        q=p
        while q<n and t[q:q+10]!=B: q+=1
        cs.append(t[p:q])
        if q>=n: break
        r=q
        while t[r:r+10]==B: r+=10
        gs.append((r-q)//10); p=r
    return cs,gs
ref={}
for line in open(sys.argv[2]):
    if not line.startswith('BELL'): continue
    f=line.split(); n=int(f[1]); st=float(f[2].split('=')[1])
    t=tape_of(line)
    cs,gs=gparse(t)
    ref[n]=(st,list(zip(gs,cs[1:])))
for line in open(sys.argv[1]):
    if not line.startswith('BELL'): continue
    m=re.match(r'BELL (\d+) steps=(\d+) lo=(-?\d+) width=(\d+) sweeps=(\d+) memo=(\d+) : \[(\d*)\](.*)',line)
    n=int(m.group(1)); st=int(m.group(2))-13
    toks=m.group(8).split(); us=[(int(toks[i]),toks[i+1].strip('[]')) for i in range(0,len(toks),2)]
    if n not in ref: print(n,'no ref steps',st); continue
    rs,ru=ref[n]
    # compare ignoring first gap (left end differs)
    ok_t = us[1:]==ru[1:] and us[0][1]==ru[0][1]
    print(n,'tape','OK' if ok_t else 'DIFF','steps %d ref %.0f %s'%(st,rs,'OK' if abs(st-rs)<0.5 else 'DIFF %d'%(st-rs)), 'gap0 %d/%d'%(us[0][0],ru[0][0]))
    if not ok_t: print('  mine',us[:8]); print('  ref ',ru[:8])
