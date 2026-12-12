#!/usr/bin/env python3
"""build_grams.py OUT.pkl N MOD WINLOG [SNAPSHOT ...] -- k-grams (k <= N) of runs seen in the real run, in the
count abstraction of absproof.py (exact up to K, else the class of its residue mod MOD), for both sides read
outward from the head; END marks the end of the tape."""
import sys, pickle, importlib.util
spec = importlib.util.spec_from_file_location('ap', __file__.replace('build_grams.py', 'absproof.py'))
ap = importlib.util.module_from_spec(spec); spec.loader.exec_module(ap)
out, N, MOD = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
ap.MOD = MOD; ap.K = 32
def absc(c): return c if c <= ap.K else ap.canon(c, MOD, c % MOD)
G = {0: set(), 1: set()}
TOP = {0: set(), 1: set()}
def add(seq, side):
    """collect the maximal pieces (N-grams, and shorter ones at the ends); sub-grams are derived at the end"""
    L = len(seq)
    if L <= N: TOP[side].add(tuple(seq)); return
    for i in range(L - N + 1): TOP[side].add(tuple(seq[i:i + N]))
for l in open(sys.argv[4]):
    x = l.split(); p = 0
    for side in (0, 1):
        assert x[p] in 'LR'; k = int(x[p + 1]); p += 2; seq = []
        for i in range(k): seq.append((int(x[p]), absc(int(x[p + 1])))); p += 2
        if x[p] == 'B': seq.append(ap.END)
        p += 1; add(seq, side)
for fn in sys.argv[5:]:
    f = open(fn); f.readline(); runs = []; head = None
    for l in f:
        l = l.strip()
        if not l: continue
        if l == 'H': head = len(runs); continue
        t, c = l.split(); runs.append((int(t), absc(int(c))))
    add(list(reversed(runs[:head])) + [ap.END], 0); add(runs[head:] + [ap.END], 1)
for side in (0, 1):
    for g in TOP[side]:
        for i in range(len(g)):
            for j in range(i + 1, len(g) + 1):
                h = g[i:j]
                if ap.END not in h[:-1]: G[side].add(h)
pickle.dump(G, open(out, 'wb'))
print(f'{len(G[0])} left and {len(G[1])} right grams (k <= {N}, counts exact up to {ap.K}, else mod {MOD})')
