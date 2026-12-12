import collections,sys
def load(fn):
    lines=open(fn).read().split('\n'); hdr=lines[0]; runs=[]; head=None
    for l in lines[1:]:
        if not l: continue
        if l=='H': head=len(runs); continue
        t,c=l.split(); runs.append((int(t),int(c)))
    return hdr,runs,head
B=33
sym=lambda t,c: ('0','1','T')[t]+(f'^{c}' if c>1 else '')
def short(con): return con if len(con)<40 else con[:18]+'…'+con[-18:]
roles=collections.defaultdict(collections.Counter); pairs=collections.defaultdict(collections.Counter)
M=12
for fn in sys.argv[1:]:
    hdr,runs,head=load(fn)
    big=[]; con=[]
    for i,(t,c) in enumerate(runs):
        if c>=B: big.append([' '.join(con), t, c, i]); con=[]
        else: con.append(sym(t,c))
    for j,b in enumerate(big):
        after = big[j+1][0] if j+1<len(big) else 'END'
        side = 'L' if b[3] < head else 'R'
        key=(side, short(b[0]), ('0','1','T')[b[1]], short(after))
        roles[key][b[2]%M]+=1
        if j+1<len(big) and big[j+1][3]-b[3]<=6:
            nb=big[j+1]; k2=(side, ('0','1','T')[b[1]], short(after), ('0','1','T')[nb[1]])
            pairs[k2][(b[2]%M, nb[2]%M)]+=1
print('residues mod 12 of big counts by role (side, connector before, kind, connector after):')
for k,v in sorted(roles.items(), key=lambda kv:-sum(kv[1].values()))[:25]:
    print(sum(v.values()), k, dict(sorted(v.items())))
print('\nresidue pairs (mod 12) of neighbouring big counts:')
for k,v in sorted(pairs.items(), key=lambda kv:-sum(kv[1].values()))[:15]:
    print(sum(v.values()), k, len(v), 'combinations:', dict(sorted(v.items())[:12]))
