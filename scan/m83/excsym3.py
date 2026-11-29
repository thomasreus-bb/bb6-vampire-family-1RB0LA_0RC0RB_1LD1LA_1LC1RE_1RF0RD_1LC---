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
GEN = {'GE': (2, 2), 'G1': (5, 4), 'BE': (6, 2), 'BO': (11, 2), 'BW': (14, 2)}   # generic classes: (min, step)
def isodd(x):
    if isinstance(x, int): return x % 2 == 1
    if isinstance(x, str): return GEN[x][0] % 2 == 1
    return x[1] % 2 == 1
def m4(x):
    if isinstance(x, int): return x % 4
    if isinstance(x, str): return GEN[x][0] % 4 if GEN[x][1] == 4 else None
    return x[1]
def blkokW(x):
    """blocks behind the front in W: 6, 12, even >= 14, odd >= 11"""
    if x in ('GE', 'G1', 'BE'): return False
    if isinstance(x, int): return x in (6, 11, 12) or (x % 2 == 0 and x >= 14)
    if isinstance(x, tuple): return x[1] % 2 == 0
    return x == 'BW'
def gapokW(prev, x):
    if isodd(prev): return x == 5
    return not isodd(x)
def blkok(x):
    if x in ('GE', 'G1'): return False
    return not ((isinstance(x, int) and x < 6) or (isodd(x) and isinstance(x, int) and x < 11))
def gapok(prev, x):
    if isodd(prev): return m4(x) == 1 and x != 1
    return not isodd(x)
def inE(r, par, P):
    if par != 1 or r == 2: return False
    for i, x in enumerate(P):
        if i % 2 == 0:
            if not (blkok(x) if i == 0 else blkokW(x)): return False
        elif not (gapok(P[i - 1], x) if i == 1 else gapokW(P[i - 1], x)): return False
    return True
def cut(P):
    last = 0
    for i, x in enumerate(P):
        if (i % 2 == 0 and not (blkok(x) if i == 0 else blkokW(x))) or (i % 2 == 1 and not (gapok(P[i - 1], x) if i == 1 else gapokW(P[i - 1], x))): last = i
    k = last + 1 if last % 2 == 0 else last + 2
    return tuple(P[:max(k, 1)])
VALS = list(range(1, SMALL + 1)) + [B(c) for c in range(MOD)]
def ext_pairs(prev):
    g = 5 if isodd(prev) else 'GE'
    for b in (6, 11, 12, 'BW'): yield (g, b)
class Ambig(Exception): pass
def refine(x):
    lo, step = GEN[x]
    out = [v for v in range(lo, SMALL + 1) if (v - lo) % step == 0]
    out += [B(c) for c in range(MOD) if (c - lo) % step == 0 % step or (c - lo) % step == 0]
    return out
from math import gcd
def absval(e, i):
    if not e.v: return e.c if e.c <= SMALL else B(e.c % MOD)
    d = 0
    for x in e.v.values(): d = gcd(d, x)
    if d % MOD == 0 and e.c > SMALL: return B(e.c % MOD)
    if d % 2 == 0:
        if i % 2 == 1:
            if e.c % 2 == 0 and e.c >= 2: return 'GE'
            if d % 4 == 0 and e.c % 4 == 1 and e.c >= 5: return 'G1'
        else:
            if e.c % 2 == 0 and e.c >= 14: return 'BW'
            if e.c % 2 == 0 and e.c >= 6: return 'BE'
            if e.c % 2 == 1 and e.c >= 11: return 'BO'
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
        if not vs or depth > 8: raise ValueError(('needsplit', str(e)))
        return split(r, c0, vals, vs[0], depth)
    if not out or out[0][0] != '1' or len(out) % 2 == 0: raise Touched()
    pars = (0, 1) if any(x % 2 for x in M.v.values()) else (M.c % 2,)
    try:
        P2 = tuple(absval(e, i) for i, (w, e) in enumerate(out))
    except Ambig as a:
        e = a.args[0]; v = sorted(k for k in e.v if k != 'n')
        if not v or depth > 8: raise ValueError(('ambig', str(e)))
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
def _alarm(*a): raise TimeoutError()
def work(st):
    import signal
    signal.signal(signal.SIGALRM, _alarm); signal.alarm(int(os.environ.get('TMO','5')))
    try:
        return work0(st)
    except TimeoutError:
        return st, 'TIMEOUT', None
    finally:
        signal.alarm(0)
def work0(st):
    r, par, P = st
    vals = []
    for i, x in enumerate(P):
        if isinstance(x, int): vals.append(Lin(x))
        elif isinstance(x, str): vals.append(Lin(GEN[x][0], {'v%d' % i: GEN[x][1]}))
        else: vals.append(Lin(base(x[1]), {'v%d' % i: MOD}))
    try:
        return st, 'OK', trans_vals(r, par, vals)
    except Touched: return st, 'UNFOLD', None
    except Halt: return st, 'HALT', None
    except Exception as e: return st, type(e).__name__, str(e)[:200]
def main():
    from multiprocessing import Pool
    pool = Pool(2)
    starts = [(r, 1, (a,)) for r in (1, 3) for a in ('BE', 'BO')]
    seen = set(starts); q = list(starts); stats = Counter(); ev = Counter(); edges = {}
    t0 = time.time(); lev = 0
    while q and len(seen) < LIMIT:
        nxt = []
        for ii, (st, kind, res) in enumerate(pool.imap_unordered(work, q, chunksize=8)):
            stats[kind] += 1
            if ii % 2000 == 0: print('  ..', ii, len(q), dict(stats), flush=True)
            r, par, P = st
            if kind in ('UNFOLD', 'ValueError') and any(isinstance(x, str) for x in P):
                i = min(j for j, x in enumerate(P) if isinstance(x, str))
                stats['refine'] += 1
                for v in refine(P[i]):
                    t = (r, par, P[:i] + (v,) + P[i + 1:])
                    if t not in seen: seen.add(t); nxt.append(t)
                continue
            if kind == 'UNFOLD':
                if len(P) >= MAXLEN: stats['DEEP'] += 1; ev[('DEEP',) + st] += 1; continue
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
        pickle.dump((stats, ev, edges, seen), open('/tmp/an83/excsym3.pkl', 'wb'))
        q = nxt
    print('RESULT', dict(stats), Counter(k[0] for k in ev))
if __name__ == '__main__': main()
