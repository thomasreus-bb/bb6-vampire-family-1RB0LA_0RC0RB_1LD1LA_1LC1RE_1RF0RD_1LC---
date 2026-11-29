"""Trace excursions from exit 1 (gap-2 rule) exactly over all N-residue branches until return to E'."""
import sys, os; sys.path.insert(0, '/tmp/an83')
os.environ.setdefault('SMALL', '12')
from halt83c import stepc
src = open('/tmp/an83/local83h.py').read()
exec(src[src.index('def isodd'):src.index('LEVEL = []')].split('def main')[0])
from inv5h import cls
def inE(r, par, S):
    P = tuple(cls(x) for x in S)
    return okstate(r, par, P) is None
TAIL = (40, 6, 40, 6)
def tree(r, par, S, depth, path, out, maxd=12):
    if depth > 0 and inE(r, par, S): out.append(('BACK', depth, path)); return
    if depth >= maxd: out.append(('LONG', depth, path)); return
    c0s = (101, 103) if par else (100, 102)
    for c0 in c0s:
        res = stepc(r, c0, tuple(S) + TAIL)
        if res in ('HALT', 'ERR'): out.append((res, depth, path + [(r, par, tuple(S[:7]))])); continue
        r2, pars, o = res
        if tuple(o[-4:]) != TAIL[:4] and len(o) >= 4 and tuple(o[-len(TAIL):]) != TAIL: pass
        o = list(o)
        # strip tail
        if tuple(o[-4:]) == TAIL: o = o[:-4]
        else: out.append(('TOUCH', depth, path)); continue
        for p2 in pars:
            tree(r2, p2, o, depth + 1, path + [(r2, p2, tuple(o[:7]))], out, maxd)
if __name__ == '__main__':
    from collections import Counter
    tot = Counter(); ex = {}
    for F in (8, 12, 40):
        for b in range(6, 31, 2):
            for g in (2, 4, 6, 8, 10, 12, 22):
                for c in (6, 8, 12):
                    S = [F, 2, b, g, c, 20, 6, 24, 6]
                    out = []
                    tree(1, 1, S, 0, [], out)
                    for kind, d, p in out:
                        tot[(kind, d)] += 1
                        if kind != 'BACK' or d > 3: ex.setdefault((kind, d, b % 4), (S, p))
    print(sorted(tot.items()))
    for k, v in sorted(ex.items()): print(k, v)
