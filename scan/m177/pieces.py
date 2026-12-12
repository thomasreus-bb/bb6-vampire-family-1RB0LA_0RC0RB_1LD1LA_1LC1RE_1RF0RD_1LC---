import collections,sys
def load(fn):
    f=open(fn); hdr=f.readline().strip(); runs=[]; head=None
    for l in f:
        l=l.strip()
        if not l: continue
        if l=='H': head=len(runs); continue
        t,c=l.split(); runs.append((int(t),int(c)))
    return hdr,runs,head
allp={}
for fn in sys.argv[1:]:
    hdr,runs,head=load(fn); R=runs[head:]
    units=collections.Counter(); cur=[]
    for t,c in R:
        cur.append((t,c))
        if t==1 and c>=33: units[tuple(cur)]+=1; cur=[]
    new=[u for u in units if u not in allp]
    for u in units: allp.setdefault(u, hdr.split()[3])
    lens=[len(u) for u in units]
    print(f'{hdr.split()[3][:6]}e{len(hdr.split()[3])-1}: right part {len(R):,} runs, {sum(units.values()):,} pieces, {len(units)} distinct, {len(new)} new, longest {max(lens)} runs, tail {len(cur)} runs')
    print('   largest count inside a piece:', max(c for u in units for t,c in u))
