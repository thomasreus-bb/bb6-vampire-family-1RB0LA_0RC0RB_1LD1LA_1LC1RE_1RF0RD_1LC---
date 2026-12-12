#!/usr/bin/env python3
"""absproof.py -- attempt to prove that no. 177 never halts, with the proved rules of rulesim.py and an
abstraction of the tape (an n-gram closed set at the level of rules).

Abstract configuration: state, direction, and on each side the runs nearest the head (at most D runs, or
fewer with the end of the tape).  A run is (kind, count); kind 0 = 0^n, 1 = 1^n, 2 = (10)^n; the count is an
exact number or a class (lb, m, r) = all numbers >= lb with n = r mod m (m = 1 or 2, lb <= K+2).  Classes are
split only when a rule needs it (a threshold, an exact value, a parity), so every decision taken here holds
for all tapes the abstract configuration stands for.
Runs that drop out of a window are remembered only through the set of n-grams (n consecutive runs) seen so
far; when a rule needs more runs the window is extended in every way the n-grams allow.

From the abstract blank tape the closure is computed: the best-ranked matching rule is applied (the same
choice as rulesim.py / rsim.c; a chain rule as often as possible, the number of applications abstracted);
where no rule matches, a single machine step is made.  When the closure (configurations and n-grams) is
complete without ever reaching the halting transition, the machine never halts -- provided the rules are
correct (each was proved symbolically) and this program is correct.  When the halting transition is
reached, the abstract path to it is printed: it may be real or an artefact of the abstraction.

usage: absproof.py RULES.pkl [--n 3] [--extraD 0] [--maxconf N] [--seconds S]
"""
import sys, pickle, argparse, importlib.util, time, collections

spec = importlib.util.spec_from_file_location('rs', __file__.replace('absproof.py', 'rulesim.py'))
rs = importlib.util.module_from_spec(spec); spec.loader.exec_module(rs)
import __main__
for _n in dir(rs):
    if not _n.startswith('__'): setattr(__main__, _n, getattr(rs, _n))

END = 'E'
TM = rs.parse_tm('1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC')
K = 32
T_OF = {'Z': 0, 'O': 1, 'T': 2}

# ------------------------------------------------------------------ counts
# exact: int >= 0 (<= K).  class: ('A', lb, m, r): all n >= lb with n = r (mod m), m a divisor of MOD;
# lb is the smallest member and at most K + m.
from math import gcd
MOD = 12
def canon(lb, m, r):
    m = gcd(m, MOD) if m else MOD
    r %= m
    lb = max(lb, 0)
    lb += (r - lb) % m
    if lb > K + m: lb -= ((lb - (K + 1)) // m) * m
    return ('A', lb, m, r)
def isA(c): return isinstance(c, tuple)
def norm_exact(x): return x if x <= K else canon(x, MOD, x % MOD)
def as_class(a): return a[1:] if isA(a) else (a, MOD, a % MOD)

def c_add(a, b):
    if not isA(a) and not isA(b): return norm_exact(a + b)
    la, ma, ra = as_class(a); lb, mb, rb = as_class(b)
    m = gcd(ma, mb)
    return canon(la + lb, m, ra + rb)
def c_scale(a, k):
    if k == 0: return 0
    if not isA(a): return norm_exact(a * k)
    _, lb, m, r = a
    return canon(lb * k, gcd(MOD, m * k), r * k)
def c_sub_floor0(a, b):
    """a - b, known to be >= 0, b a class or int"""
    if not isA(a) and not isA(b): return a - b
    la, ma, ra = as_class(a); lb_, mb, rb = as_class(b)
    m = gcd(ma, mb)
    return canon(0, m, ra - rb)

def nonneg_options(c):
    """a run count that may be 0: options (0 = the run is absent)"""
    if not isA(c): return [c]
    _, lb, m, r = c
    if lb >= 1: return [c]
    return [0, canon(1, m, r)]

def split_at(c, thr):
    """split class c into its exact members below thr and the class of members >= thr"""
    _, lb, m, r = c
    out = [x for x in range(lb, thr) if (x - r) % m == 0]
    out.append(canon(max(lb, thr), m, r))
    return out
def split_mod(c, m2):
    """refine the modulus of class c to lcm(m, m2) (a divisor of MOD)"""
    _, lb, m, r = c
    L = m * m2 // gcd(m, m2)
    return [canon(lb, L, r + i * m) for i in range(L // m)]
def split_parity(c): return split_mod(c, 2)

# ------------------------------------------------------------------ matching
NEED = 'need'
class Split(Exception):
    def __init__(self, side, pos, options): self.side, self.pos, self.options = side, pos, options

def match_side(win, P, end_needed, side):
    """win top-first (may end with END); P bottom..top. -> env, None or NEED; raises Split"""
    n = len(P)
    hasend = bool(win) and win[-1] == END
    runs = win[:-1] if hasend else win
    env = {}
    for i, (tp, sp) in enumerate(reversed(P)):
        if i >= len(runs): return None if hasend else NEED
        t, c = runs[i]
        if t != T_OF[tp]: return None
        if sp[0] == 'eq':
            want = sp[1]
            if not isA(c):
                if c != want: return None
            else:
                _, lb, m, r = c
                if lb > want or (want - r) % m: return None
                raise Split(side, i, split_at(c, want + 1))
            continue
        _, v, mn, md, rsd = sp; thr = mn + rsd
        if not isA(c):
            if c < thr or (c - thr) % md: return None
            env[v] = (c - thr) // md
        else:
            _, lb, m, r = c
            if lb < thr: raise Split(side, i, split_at(c, thr))
            if m % md: raise Split(side, i, split_mod(c, md))
            if (r - thr) % md: return None
            env[v] = canon((lb - thr) // md, m // md if m // md else 1, (r - thr) // md if True else 0)
    if end_needed:
        if len(runs) > n: return None
        if not hasend: return NEED
    return env

# ------------------------------------------------------------------ window operations
def push_run(win, t, c):
    """push a run with a definite nonzero count"""
    if win and win[0] == END and t == 0: return win          # 0s at the end of the tape vanish
    if win and win[0] != END and win[0][0] == t:
        return [(t, c_add(win[0][1], c))] + win[1:]
    return [(t, c)] + win

def push_maybe(wins, t, c):
    out = []
    for o in nonneg_options(c):
        for w in wins: out.append(w if (not isA(o) and o == 0) else push_run(w, t, o))
    return out

def pop_bit(win, right):
    """-> list of (bit, window); the top run must be known (or END)"""
    if not win or win[0] == END: return [(0, win)]
    t, c = win[0]; rest = win[1:]
    if isA(c):
        _, lb, m, r = c
        if lb == 1:
            opts = [1, canon(2, m, r)]
            return [x for o in opts for x in pop_bit([(t, o)] + rest, right)]
        left = canon(lb - 1, m, r - 1)
    else:
        left = c - 1
    w = ([(t, left)] + rest) if (isA(left) or left > 0) else rest
    if t == 0: return [(0, w)]
    if t == 1: return [(1, w)]
    if right: return [(1, push_run(w, 0, 1))]
    return [(0, push_run(w, 1, 1))]

def push_bit(win, right, b):
    if right:
        if b == 0: return [push_run(win, 0, 1)]
        if win and win[0] != END and win[0][0] == 0:
            return [push_run(w, 2, 1) for _, w in pop_bit(win, True)]
        return [push_run(win, 1, 1)]
    else:
        if b == 1: return [push_run(win, 1, 1)]
        if win and win[0] != END and win[0][0] == 1:
            return [push_run(w, 2, 1) for _, w in pop_bit(win, False)]
        return [push_run(win, 0, 1)]

def abstract_step(st, face, L, R):
    out = []
    src = R if face == 1 else L
    for b, w in pop_bit(src, face == 1):
        tr = TM[(st, b)]
        if tr is None: return 'HALT'
        wb, d, ns = tr
        L2, R2 = (L, w) if face == 1 else (w, R)
        if d == 1:
            for l in push_bit(L2, False, wb): out.append((ns, 1, l, R2))
        else:
            for r in push_bit(R2, True, wb): out.append((ns, -1, L2, r))
    return out

# ------------------------------------------------------------------ applying a rule
def chain_lasts(rule, env):
    """values of the variables at the last application of a chain rule (list of possibilities)"""
    neg = [(v, -d) for v, d in rule.chain.items() if d < 0]
    dds = dict(neg)
    def lbfl(v):
        x = env[v]; dd = dds[v]; return (x // dd, True) if not isA(x) else (x[1] // dd, False)
    fl = {v: lbfl(v) for v, _ in neg}
    sure = [v for v, dd in neg if fl[v][1] and all(fl[u][0] >= fl[v][0] for u, _ in neg if u != v)]
    outs = []
    for lim in ([sure[0]] if sure else [v for v, _ in neg]):
        dd = dds[lim]; x = env[lim]
        if not isA(x):
            kk = [(x // dd, x % dd)]                                  # (k-1 exact, remainder)
            kcls = [x // dd]
        else:
            _, lb, m, r = x
            kk = []
            for rem in range(dd):
                # members of x with x = rem (mod dd): k-1 = (x - rem)/dd
                g = gcd(m, dd)
                if (rem - r) % g: continue
                L = m * dd // g
                # residue of x modulo L determined by r (mod m) and rem (mod dd)
                xr = next(t for t in range(L) if t % m == r % m and t % dd == rem)
                kcls_ = canon((max(lb, rem) - rem) // dd if True else 0, max(1, L // dd), (xr - rem) // dd)
                kk.append((kcls_, rem))
        for k1, rem in kk:
            last = {}; ok = True
            for v, y in env.items():
                d = rule.chain.get(v, 0)
                if v == lim: last[v] = rem; continue
                if d == 0: last[v] = y; continue
                step = c_scale(k1, abs(d)) if isA(k1) else k1 * abs(d)
                if d > 0: last[v] = c_add(y, step) if (isA(y) or isA(step)) else y + step
                else:
                    if not isA(y) and not isA(step):
                        last[v] = y - step
                        if last[v] < 0: ok = False
                    else: last[v] = c_sub_floor0(y, step)
            if ok: outs.append(last)
    return outs

def eval_out(c, last):
    c = rs.L_(c); val = c.c
    for v, x in c.a.items():
        assert x > 0
        val = c_add(val, c_scale(last[v], x)) if (isA(val) or isA(last[v])) else val + x * last[v]
    if not isA(val) and val > K: val = norm_exact(val)
    return val

def apply_abstract(rule, L, R, env):
    lasts = chain_lasts(rule, env) if rule.chain is not None else [env]
    results = []
    for last in lasts:
        wl = [L[len(rule.Lp):]]; wr = [R[len(rule.Rp):]]
        for t, c in rule.Lo: wl = push_maybe(wl, T_OF[t], eval_out(c, last))
        for t, c in rule.Ro: wr = push_maybe(wr, T_OF[t], eval_out(c, last))
        for a in wl:
            for b in wr: results.append((a, b))
    return results

# ------------------------------------------------------------------ closure
def fmt_run(x):
    if x == END: return '|'
    t, c = x; s = '0' if t == 0 else '1' if t == 1 else '(10)'
    if isA(c):
        _, lb, m, r = c; cs = f'>={lb}' + ('' if m == 1 else f',={r} mod {m}')
    else: cs = str(c)
    return s if cs == '1' else f'{s}^{cs}'

def fmt(st, face, L, R):
    def run(x):
        if x == END: return '|'
        t, c = x; s = '0' if t == 0 else '1' if t == 1 else '(10)'
        if isA(c):
            _, lb, m, r = c
            cs = f'>={lb}' + ('' if m == 1 else f',={r} mod {m}')
        else: cs = str(c)
        return s if cs == '1' else f'{s}^{cs}'
    h = f'{"ABCDEF"[st]}>' if face == 1 else f'<{"ABCDEF"[st]}'
    return ' '.join(run(x) for x in reversed(L)) + f' {h} ' + ' '.join(run(x) for x in R)

def main():
    global K, MOD
    ap = argparse.ArgumentParser()
    ap.add_argument('rules'); ap.add_argument('--n', type=int, default=3); ap.add_argument('--extraD', type=int, default=0)
    ap.add_argument('--maxconf', type=int, default=5000000); ap.add_argument('--mod', type=int, default=12)
    ap.add_argument('--grams', help='fixed n-grams from the real run (build_grams.py): check instead of learn'); ap.add_argument('--seconds', type=float, default=3600)
    a = ap.parse_args()
    book = pickle.load(open(a.rules, 'rb'))
    order = sorted(book.rules, key=lambda r: (r.chain is None, -r.level, -r.rid))
    K = max((sp[1] if sp[0] == 'eq' else sp[2] + sp[4]) for r in book.rules for _, sp in r.Lp + r.Rp)
    n = a.n; MOD = a.mod
    DL = max(len(r.Lp) for r in book.rules) + n + a.extraD; DR = max(len(r.Rp) for r in book.rules) + n + a.extraD
    print(f'{len(order)} rules, K = {K}, counts modulo {MOD}, windows at most L {DL} / R {DR} runs, n-grams of length {n}', flush=True)
    grams = {0: set(), 1: set()}
    byprefix = {0: collections.defaultdict(set), 1: collections.defaultdict(set)}
    cands = collections.defaultdict(list)
    for r in order: cands[(r.st, r.face)].append(r)
    Lend = {r.rid: r.Lend == rs.BLANK for r in order}; Rend = {r.rid: r.Rend == rs.BLANK for r in order}

    fixed = None
    if a.grams:
        fixed = pickle.load(open(a.grams, 'rb'))
        for side in (0, 1):
            for g in fixed[side]:
                if len(g) <= n:
                    grams[side].add(g); byprefix[side][g[:-1]].add(g[-1])
        print(f'fixed n-grams from the real run: L {len(grams[0])} R {len(grams[1])}', flush=True)
    violations = collections.Counter(); vexample = {}
    def canon_opts(x):
        """the data abstraction values a window entry stands for"""
        if x == END or not isA(x[1]): return [x]
        t, (_, lb, m, r) = x
        out = [(t, v) for v in range(lb, K + 1) if (v - r) % m == 0]
        for r2 in range(MOD):
            if (r2 - r) % m == 0: out.append((t, canon(K + 1, MOD, r2)))
        return out
    def check(win, side, cfg_info):
        import itertools
        for k in range(1, n + 1):
            for i in range(len(win) - k + 1):
                g = tuple(win[i:i + k])
                if END in g[:-1]: continue
                for inst in itertools.product(*[canon_opts(x) for x in g]):
                    if inst not in grams[side]:
                        key = (side, inst); violations[key] += 1
                        if key not in vexample: vexample[key] = cfg_info
    def record(win, side, info=None):
        if fixed is not None: return check(win, side, info)
        """all k-grams (2 <= k <= n) of the window; the extension uses the longest available context"""
        for k in range(1, n + 1):
            for i in range(len(win) - k + 1):
                g = tuple(win[i:i + k])
                if END in g[:-1]: continue
                if g not in grams[side]:
                    grams[side].add(g); byprefix[side][g[:-1]].add(g[-1])

    def extend1(w, side):
        if w and w[-1] == END: return []
        pass
        pre = tuple(w[max(0, len(w) - (n - 1)):])
        return [w + [x] for x in byprefix[side].get(pre, ())]

    def truncate(win, side, D, info=None):
        record(win, side, info)
        if win and win[-1] == END and len(win) - 1 <= D: return tuple(win)
        return tuple(win[:D])

    start = (0, 1, (END,), (END,))
    t0 = time.time(); rounds = 0
    while True:
        rounds += 1
        gsize = (len(grams[0]), len(grams[1]))
        seen = set(); todo = [start]; parent = {start: None}; halted = None; nrule = collections.Counter(); nsingle = 0
        lastp = time.time()
        while todo and not halted:
            cfg = todo.pop()
            if cfg in seen: continue
            seen.add(cfg)
            if time.time() - lastp > 60:
                lastp = time.time()
                print(f'  ... {len(seen):,} configurations, {len(todo):,} waiting, n-grams L {len(grams[0])} R {len(grams[1])}, {time.time() - t0:.0f} s', flush=True)
            if len(seen) > a.maxconf or time.time() - t0 > a.seconds:
                print(f'stopped: {len(seen):,} configurations, {time.time() - t0:.0f} s'); return
            st, face, Lw, Rw = cfg
            cl = cands[(st, face)]
            work = [(list(Lw), list(Rw), 0)]
            while work and not halted:
                L, R, idx = work.pop()
                done = False
                while idx < len(cl):
                    r = cl[idx]
                    try:
                        eL = match_side(L, r.Lp, Lend[r.rid], 0)
                        if eL is NEED:
                            for L2 in extend1(L, 0): work.append((L2, R, idx))
                            done = True; break
                        if eL is None: idx += 1; continue
                        eR = match_side(R, r.Rp, Rend[r.rid], 1)
                        if eR is NEED:
                            for R2 in extend1(R, 1): work.append((L, R2, idx))
                            done = True; break
                        if eR is None: idx += 1; continue
                    except Split as s:
                        W = L if s.side == 0 else R
                        for o in s.options:
                            W2 = list(W); W2[s.pos] = (W[s.pos][0], o)
                            work.append((W2, R, idx) if s.side == 0 else (L, W2, idx))
                        done = True; break
                    env = dict(eL); env.update(eR)
                    for L2, R2 in apply_abstract(r, L, R, env):
                        c2 = (r.nst, r.nface, truncate(L2, 0, DL, f'rule #{r.rid}'), truncate(R2, 1, DR, f'rule #{r.rid}'))
                        if c2 not in parent: parent[c2] = (cfg, f'rule #{r.rid}'); todo.append(c2)
                    nrule[r.rid] += 1; done = True; break
                if done: continue
                src = R if face == 1 else L
                if not src:
                    for w2 in extend1(src, 1 if face == 1 else 0):
                        work.append((L, w2, len(cl)) if face == 1 else (w2, R, len(cl)))
                    continue
                nsingle += 1
                res = abstract_step(st, face, L, R)
                if res == 'HALT': halted = (cfg, L, R); break
                for s2, f2, L2, R2 in res:
                    c2 = (s2, f2, truncate(L2, 0, DL, 'single step'), truncate(R2, 1, DR, 'single step'))
                    if c2 not in parent: parent[c2] = (cfg, 'single step'); todo.append(c2)
        print(f'round {rounds}: {len(seen):,} abstract configurations, n-grams L {len(grams[0])} R {len(grams[1])}, '
              f'{nsingle:,} single-step expansions, {len(nrule)} rules used, {time.time() - t0:.0f} s', flush=True)
        if halted:
            cfg, L, R = halted
            print('HALT reached in the abstraction at', fmt(cfg[0], cfg[1], L, R))
            path = []; c = cfg
            while c is not None and len(path) < 40:
                p = parent.get(c); path.append((c, p[1] if p else 'start')); c = p[0] if p else None
            for c, how in reversed(path): print('   ', how, '->', fmt(*c))
            return
        if fixed is not None:
            if violations:
                print(f'NOT CLOSED: {len(violations)} n-grams outside the real-run set were needed, e.g.:')
                for (side, g), c in violations.most_common(10):
                    print(f'   {"L" if side == 0 else "R"} {c}x ', ' '.join(fmt_run(x) for x in g), '   at', vexample[(side, g)])
            else:
                print(f'CLOSED with the real-run n-grams: {len(seen):,} abstract configurations, no halting transition.')
            return
        if (len(grams[0]), len(grams[1])) == gsize:
            print(f'CLOSED: {len(seen):,} abstract configurations, no halting transition reachable.')
            return

if __name__ == '__main__':
    main()
