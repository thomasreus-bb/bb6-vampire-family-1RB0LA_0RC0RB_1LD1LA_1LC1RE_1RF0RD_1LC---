#!/usr/bin/env python3
"""relations.py ENVLOG RULES.pkl -- relations between the counts each rule sees in a real run.
ENVLOG: written by rsim with RSIM_ENVLOG=file (rule id and variable values, first 20000 uses per rule).
For every rule and every count > 100: the residues mod 12 that occur; for pairs of counts: an exact linear
relation u*a + v*b = c (|u|,|v| <= 6) if one holds in all uses, else a relation mod 12 (|u|,|v| <= 3)."""
import sys, pickle, importlib.util, collections
spec = importlib.util.spec_from_file_location('rs', __file__.replace('relations.py', 'rulesim.py'))
rs = importlib.util.module_from_spec(spec); spec.loader.exec_module(rs)
import __main__
for n in dir(rs):
    if not n.startswith('__'): setattr(__main__, n, getattr(rs, n))
book = pickle.load(open(sys.argv[2], 'rb')); rules = {r.rid: r for r in book.rules}
data = collections.defaultdict(list)
for l in open(sys.argv[1]):
    x = l.split(); data[int(x[0])].append(list(map(int, x[1:])))
M = 12
for rid, rows in sorted(data.items(), key=lambda kv: -len(kv[1])):
    r = rules[rid]; spec = {sp[1]: sp for _, sp in r.Lp + r.Rp if sp[0] == 'ge'}; nm = sorted(spec)
    cnt = [[spec[v][2] + spec[v][4] + spec[v][3] * row[i] for i, v in enumerate(nm)] for row in rows]
    big = [i for i in range(len(nm)) if max(c[i] for c in cnt) > 100]
    rels = []
    for i in big:
        res = sorted(set(c[i] % M for c in cnt))
        if len(res) < M: rels.append(f'{nm[i]} mod 12 in {res}')
    for a in range(len(big)):
        for b in range(a + 1, len(big)):
            i, j = big[a], big[b]
            ex = [(u, v, s.pop()) for u in range(1, 7) for v in range(-6, 7) if v and len(s := set(u * c[i] + v * c[j] for c in cnt)) == 1]
            if ex: u, v, k = ex[0]; rels.append(f'EXACT {u}*{nm[i]}{v:+d}*{nm[j]} = {k}'); continue
            md = [(u, v, s.pop()) for u in range(1, 4) for v in range(-3, 4) if v and len(s := set((u * c[i] + v * c[j]) % M for c in cnt)) == 1]
            if md: u, v, k = md[0]; rels.append(f'{u}*{nm[i]}{v:+d}*{nm[j]} = {k} mod 12')
    if rels: print(f'#{rid} ({len(rows)} uses{", chain" if r.chain is not None else ""}): {r.fmt()[:150]}\n     ' + '; '.join(rels))
