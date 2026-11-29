"""Local claims for no. 83 (heuristic oracle cycb): over ALL front prefixes of a broad input class
(front a >= 4, other blocks >= 6, any gaps, r in 1..3, any N parity), extended only when the step reads further,
record: creation of gaps of length 1, of blocks <= 5 (not at the front), fronts <= 5, HALT, deep reads."""
import sys, os, pickle, time
sys.path.insert(0, '/tmp/an83')
os.environ.setdefault('SMALL', '12')
import inv5h, random
from inv5h import cls, B, SMALL, MOD, runb, conc, TAIL1, TAIL2
from collections import Counter
MAXLEN = int(sys.argv[1]) if len(sys.argv) > 1 else 7
MAXLEVEL = int(sys.argv[2]) if len(sys.argv) > 2 else 99
FRONT = list(range(4, SMALL + 1)) + [B(c) for c in range(MOD)]
BLK = list(range(6, SMALL + 1)) + [B(c) for c in range(MOD)]
GAP = list(range(1, SMALL + 1)) + [B(c) for c in range(MOD)]
def work(task):
    """like inv5h.work but only requires that the unknown rest is not read (no context condition)"""
    r, par, P = task
    rnd = random.Random(hash(task) & 0xffffffff)
    succ = set()
    try:
        for mode in (0, 1, 2):
            vals = conc(P, rnd, mode)
            Ns = [8 * b + c for b in (60 + rnd.randrange(10), 90 + rnd.randrange(10)) for c in ((1, 3) if par else (0, 2))]
            first = {}
            for tail in (TAIL1, TAIL2):
                for N in (Ns if tail is TAIL1 else Ns[:1]):
                    o = runb(N, r, vals + list(tail))
                    if o[0] == 'HALT': return task, 'HALT', (vals, N)
                    if o[0] != 'BELL': return task, o[0], (vals, N)
                    M, r2, R = o[1:]
                    if len(R) < len(tail) or tuple(R[-len(tail):]) != tail: return task, 'TOUCH', None
                    R = tuple(R[:-len(tail)])
                    if N == Ns[0]: first[tail] = (M, r2, R)
                    if tail is TAIL1:
                        if not R or len(R) % 2 == 0: return task, 'TOUCH', None
                        if M <= N: return task, 'NGROW', (vals, N, M)
                        succ.add((r2, M % 2, tuple(cls(x) for x in R)))
            if first[TAIL1] != first[TAIL2]: return task, 'TOUCH', None
        return task, 'OK', succ
    except Exception as e:
        return task, type(e).__name__, str(e)[:200]
def g1count(P): return sum(1 for i in range(1, len(P), 2) if P[i] == 1)
def isodd(x): return (x % 2 == 1) if isinstance(x, int) else (x[1] % 2 == 1)
def gm4(g): return g % 4 if isinstance(g, int) else g[1]
def ival(x): return x if isinstance(x, int) else None
def okstate(r, par, P):
    """base world E': N odd, r in {1,3}; blocks even >= 6 or odd >= 11; gap after odd block = 1 mod 4 and >= 5;
    other gaps even"""
    if par != 1: return 'Epar'
    if r == 2: return 'Er2'
    for i, x in enumerate(P):
        if i % 2 == 0:
            if isinstance(x, int) and x < 6: return 'Esmallblk'
            if isodd(x) and isinstance(x, int) and x < 11: return 'Eodd<11'
        else:
            prev = P[i - 1]
            if isodd(prev):
                if gm4(x) != 1 or x == 1: return 'Eoddgap1'
            elif isodd(x): return 'Eoddgap'
    return None
LEVEL = []
def main():
    from multiprocessing import Pool
    pool = Pool(2)
    FR = [3] + FRONT
    BL = [5] + BLK
    todo = [(r, par, (a,)) for r in (1, 2, 3) for par in (0, 1) for a in FR if okstate(r, par, (a,)) is None]
    stats = Counter(); events = Counter()
    while todo:
        nxt = []
        for task, kind, res in pool.imap_unordered(work, todo, chunksize=32):
            r, par, P = task
            stats[kind] += 1
            if kind == 'TOUCH':
                if len(P) >= MAXLEN: stats['DEEP'] += 1; events[('DEEP', r, par) + P[:3]] += 1; continue
                for g in GAP:
                    for b in BL:
                        P2 = P + (g, b)
                        if okstate(r, par, P2) is None: nxt.append((r, par, P2))
                continue
            if kind == 'HALT': events[('HALT', r, par) + P] += 1; continue
            if kind != 'OK': events[(kind, r, par) + P] += 1; continue
            for r2, p2, P2 in res:
                v = okstate(r2, p2, P2)
                if v: events[('VIOL', v, r, par) + P + ('->', r2, p2) + tuple(P2[:6])] += 1
        print('level', dict(stats), 'next', len(nxt), flush=True)
        pickle.dump((stats, events), open('/tmp/an83/local83h.pkl', 'wb'))
        todo = nxt
        if len(stats) and sum(1 for _ in [0]) and LEVEL.append(1) is None and len(LEVEL) >= MAXLEVEL: break
    kinds = Counter((k[0], k[1]) if k[0] == 'VIOL' else k[0] for k in events)
    print('RESULT', dict(stats), dict(kinds))
main()
