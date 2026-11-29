"""Exact symbolic closure for no. 83: base world E' plus excursions.
State (r, par, P): P = explicit prefix of S (block, gap, ..., block), entries exact ints <= SMALL or ('B', c) = any
value > SMALL with value = c (mod 4); after P comes an ARBITRARY E'-tail (gaps/blocks satisfying E').
N symbolic: N = 4n + c0, c0 in {101,103} (par 1) or {100,102} (par 0).
Each transition is computed exactly by symbell for all values in the classes; outputs are abstracted, then cut
after the last element that violates E' (the remainder is E' and is re-generalised to an arbitrary E'-tail).
E' (from Part 9): N odd, r in {1,3}; blocks even >= 6 or odd >= 11; gap behind an odd block = 1 mod 4, >= 5;
other gaps even."""
import sys, os, pickle, time
sys.path.insert(0, '/tmp/an83')
from sym import Lin, L, Halt, Touched, NeedSplit, REST
import symbell
from collections import deque, Counter
SMALL = 12; MOD = 4
MAXLEN = int(os.environ.get('MAXLEN', '9'))
LIMIT = int(os.environ.get('LIMIT', '200000'))
def B(c): return ('B', c)
def base(c):
    v = SMALL + 1
    while v % MOD != c: v += 1
    return v
def isodd(x): return (x % 2 == 1) if isinstance(x, int) else (x[1] % 2 == 1)
def m4(x): return x % 4 if isinstance(x, int) else x[1]
def blkok(x): return not ((isinstance(x, int) and x < 6) or (isodd(x) and isinstance(x, int) and x < 11))
def gapok(prev, x):
    if isodd(prev): return m4(x) == 1 and x != 1
    return not isodd(x)
def inE(r, par, P):
    if par != 1 or r == 2: return False
    for i, x in enumerate(P):
        if i % 2 == 0:
            if not blkok(x): return False
        elif not gapok(P[i - 1], x): return False
    return True
def cut(P):
    last = 0
    for i, x in enumerate(P):
        if (i % 2 == 0 and not blkok(x)) or (i % 2 == 1 and not gapok(P[i - 1], x)): last = i
    k = last + 1 if last % 2 == 0 else last + 2
    return tuple(P[:max(k, 1)])
VALS = list(range(1, SMALL + 1)) + [B(c) for c in range(MOD)]
def ext_pairs(prev):
    for g in VALS:
        if not gapok(prev, g): continue
        for b in VALS:
            if blkok(b): yield (g, b)
class Ambig(Exception): pass
def absval(e):
    if not e.v: return e.c if e.c <= SMALL else B(e.c % MOD)
    if e.c > SMALL and all(x % MOD == 0 for x in e.v.values()): return B(e.c % MOD)
    raise Ambig(e)
def trans_vals(r, par, vals, depth=0):
    succ = set()
    c0s = (101, 103) if par else (100, 102)
    for c0 in c0s:
        succ |= one(r, c0, vals, depth)
    return succ
def one(r, c0, vals, depth):
    try:
        M, r2, out = symbell.symbell(L(c0, n=4), r, vals)
    except NeedSplit as ns:
        w, e = ns.args[0]
        vs = [k for k in sorted(e.v) if k != 'n']
        if not vs or depth > 12: raise ValueError(('needsplit', str(e)))
        return split(r, c0, vals, vs[0], depth)
    if not out or out[0][0] != '1' or len(out) % 2 == 0: raise Touched()
    pars = (0, 1) if any(x % 2 for x in M.v.values()) else (M.c % 2,)
    try:
        P2 = tuple(absval(e) for w, e in out)
    except Ambig as a:
        e = a.args[0]; v = sorted(k for k in e.v if k != 'n')
        if not v or depth > 12: raise ValueError(('ambig', str(e)))
        return split(r, c0, vals, v[0], depth)
    return {(r2, p2, P2) for p2 in pars}
def split(r, c0, vals, v, depth):
    res = set()
    for sub in (0, 1):
        vals2 = []
        for x in vals:
            if v in x.v:
                k = x.v[v]; rest = Lin(x.c, {a: b for a, b in x.v.items() if a != v})
                vals2.append(rest + Lin(k, {v: k}) if sub else rest)
            else: vals2.append(x)
        res |= one(r, c0, vals2, depth + 1)
    return res
def work(st):
    r, par, P = st
    vals = [Lin(x) if isinstance(x, int) else Lin(base(x[1]), {'v%d' % i: MOD}) for i, x in enumerate(P)]
    try:
        return st, 'OK', trans_vals(r, par, vals)
    except Touched: return st, 'UNFOLD', None
    except Halt: return st, 'HALT', None
    except Exception as e: return st, type(e).__name__, str(e)[:200]
def main():
    from multiprocessing import Pool
    pool = Pool(2)
    starts = [(r, 1, (a,)) for r in (1, 3) for a in VALS if blkok(a)]
    seen = set(starts); q = list(starts); stats = Counter(); ev = Counter(); edges = {}
    t0 = time.time(); lev = 0
    while q and len(seen) < LIMIT:
        nxt = []
        for st, kind, res in pool.imap_unordered(work, q, chunksize=8):
            stats[kind] += 1
            r, par, P = st
            if kind == 'UNFOLD':
                if len(P) >= MAXLEN: stats['DEEP'] += 1; ev[('DEEP',) + st[:2] + P[:5]] += 1; continue
                for g, b in ext_pairs(P[-1]):
                    t = (r, par, P + (g, b))
                    if t not in seen: seen.add(t); nxt.append(t)
                continue
            if kind != 'OK': ev[(kind,) + st] += 1; continue
            for r2, p2, P2 in res:
                if inE(r2, p2, P2): stats['inE'] += 1; continue
                t = (r2, p2, cut(P2))
                edges.setdefault(t, st)
                if t not in seen: seen.add(t); nxt.append(t); stats['newexc'] += 1
        lev += 1
        print('level', lev, dict(stats), 'next', len(nxt), 'seen', len(seen), '%.0fs' % (time.time() - t0), flush=True)
        pickle.dump((stats, ev, edges, seen), open('/tmp/an83/excsym.pkl', 'wb'))
        q = nxt
    print('RESULT', dict(stats), Counter(k[0] for k in ev))
if __name__ == '__main__': main()
