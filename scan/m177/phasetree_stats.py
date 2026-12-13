#!/usr/bin/env python3
"""phasetree_stats.py PHASES -- rules of the phase tree, on the output of phasetree.c.
Only phases with at least one cycle are counted (k = 0 events are the head passing a frozen unit)."""
import sys, collections
P = []
for l in open(sys.argv[1]):
    x = l.split()
    if x[0] != 'P': continue
    v = list(map(int, x[1:]))
    P.append(dict(s=v[0], e=v[1], gl=v[2], ue=v[3], g0=v[4], x0=v[5], y0=v[6], w0=v[7], k=v[8], g1=v[9], x1=v[10], y1=v[11], w1=v[12]))
main = [p for p in P if p['g0'] == -1]
act = [p for p in P if p['g0'] != -1 and p['k'] >= 1]
print(f'{len(main)} main phases (f1), {len(act)} phases in gaps with at least one cycle, '
      f'{sum(1 for p in P if p["g0"] != -1 and p["k"] == 0)} events without a cycle')
for p in act:
    p['st'] = 'new' if p['x0'] == 1 else 'resumed'
    p['en'] = 'turn' if p['y1'] == 0 else ('gap used up' if p['g1'] <= 6 else 'other')
print('types (start, end):', dict(collections.Counter((p['st'], p['en']) for p in act)))
print('rest of the gap when it is used up:', dict(collections.Counter(p['g1'] for p in act if p['en'] == 'gap used up')))
print('check k = min(y0, (g0-2)//6):', collections.Counter(p['k'] == min(p['y0'], (p['g0'] - 2) // 6) for p in act))
bygap = collections.defaultdict(list)
for p in act: bygap[p['gl']].append(p)
cost = collections.Counter(); ex = {}
for gl, lst in bygap.items():
    lst.sort(key=lambda p: p['s'])
    for a, b in zip(lst, lst[1:]):
        key = (a['en'], a['g1'] - b['g0'], (b['x0'], b['y0'] - a['x1'], b['w0']))
        cost[key] += 1; ex.setdefault(key, (a['s'], a['g1'], a['x1'], b['s'], b['g0'], b['x0'], b['y0'], b['w0']))
print('successive phases in one gap: (end of the first, cells of the gap used in between, next unit as (x, y - x_old, w)):')
for k, c in cost.most_common(): print('  ', c, k, ' example (step, gap, x_old | step, gap, x, y, w):', ex[k])
