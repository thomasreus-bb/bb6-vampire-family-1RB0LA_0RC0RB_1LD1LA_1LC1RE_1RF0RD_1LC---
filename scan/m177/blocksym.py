#!/usr/bin/env python3
"""blocksym.py -- symbolic simulation of no. 177 on block tapes, used to prove the transitions between phases.

Tape: two sides, each a list of blocks (word, count) read outward from the head (side[0] is next to the
head); a word is a short string of cells in outward order, the count is a linear expression in variables
(count = min + v, v >= 0).  The head faces one side and reads its first cell.
A block w^n can be crossed at once when one copy of w, entered in state s, is left on the far side in the
same state s without the head going back: then n copies are crossed in n*t steps and the opposite side gets
the written copies.  Everything else is single machine steps; a decision that depends on an unknown count
raises NeedSmall (the minimums are raised and the proof is repeated, as in rulesim.py).

prove_transition(dump_line): the configuration at the end of a phase (from trdump.c) with all counts as
variables is run until the step count, evaluated on the concrete values, reaches the next phase start; the
result is a rule  start blocks -> end blocks  in a polynomial number of steps, valid for all values of the
variables (>= the minimums found).
"""
import sys, importlib.util
from fractions import Fraction
spec = importlib.util.spec_from_file_location('rs', __file__.replace('blocksym.py', 'rulesim.py'))
rs = importlib.util.module_from_spec(spec); spec.loader.exec_module(rs)
Lin, Poly = rs.Lin, rs.Poly
TM = rs.parse_tm('1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC')

class NeedSmall(Exception):
    def __init__(self, vars_=()): self.vars_ = list(vars_)
class NeedDiv(Exception):
    def __init__(self, vars_, d): self.vars_, self.d = list(vars_), d
class Fail(Exception): pass
BLANK, UNK = 'B', 'U'

def L_(c): return c if isinstance(c, Lin) else Lin(c)
def simp(c): return c.c if isinstance(c, Lin) and c.isconst() else c
def ev(c, env): return c if isinstance(c, int) else c.ev(env)

class Side:
    __slots__ = ('b', 'end', 'minlen')
    def __init__(self, blocks, end): self.b = list(blocks); self.end = end; self.minlen = len(self.b)
    def copy(self):
        s = Side(self.b, self.end); s.minlen = self.minlen; return s
    def touch(self): self.minlen = min(self.minlen, len(self.b))

def norm_word(w, n):
    if len(set(w)) == 1 and len(w) > 1: return w[0], simp(L_(n).scale(len(w)))
    return w, n

def push_front(side, w, n):
    n = simp(n)
    if isinstance(n, int) and n == 0: return
    w, n = norm_word(w, n)
    if not side.b and side.end == BLANK and set(w) == {'0'}: return        # 0s at the end of the tape vanish
    if side.b and side.b[0][0] == w:
        side.b[0] = (w, simp(L_(side.b[0][1]) + n)); return
    side.b.insert(0, (w, n))

def dec(n):
    """n - 1 for a count that must be >= 1"""
    if isinstance(n, int):
        assert n >= 1; return n - 1
    if not n.nonneg_coefs() or n.c < 1: raise NeedSmall(n.a)
    m = n + (-1)
    if not m.isconst() and m.c < 1: raise NeedSmall(m.a)     # the block might be empty now
    return simp(m)

def pop_cell(side):
    if not side.b:
        if side.end == UNK: raise Fail('left the window')
        return '0'
    w, n = side.b[0]
    c = w[0]
    m = dec(n)
    side.b.pop(0); side.touch()
    if not (isinstance(m, int) and m == 0): side.b.insert(0, (w, m))
    if len(w) > 1: side.b.insert(0, (w[1:], 1))
    return c

class Cfg:
    __slots__ = ('L', 'R', 'st', 'face', 'steps')
    def __init__(self, L, R, st, face, steps): self.L, self.R, self.st, self.face, self.steps = L, R, st, face, steps

def single_step(cfg):
    src, dst = (cfg.R, cfg.L) if cfg.face == 1 else (cfg.L, cfg.R)
    c = pop_cell(src)
    tr = TM[(cfg.st, int(c))]
    if tr is None: raise Fail('HALT')
    w, d, ns = tr
    if d == 1: push_front(cfg.L, str(w), 1); cfg.face = 1
    else: push_front(cfg.R, str(w), 1); cfg.face = -1
    cfg.st = ns; cfg.steps = cfg.steps + Poly.const(1)

def cross_copy(st, face, w):
    """simulate one copy of word w (outward order on the facing side); -> (written word in writing order, steps) or None"""
    cells = [int(x) for x in w]; j = 0; s = st; t = 0; written = {}
    while 0 <= j < len(cells):
        tr = TM[(s, cells[j])]
        if tr is None: return None
        wb, d, ns = tr
        cells[j] = wb; written[j] = wb
        outward = (d == face)
        j += 1 if outward else -1
        s = ns; t += 1
        if t > 200: return None
    if j < 0 or s != st: return None
    return ''.join(str(x) for x in cells), t

def try_cross(cfg):
    src, dst = (cfg.R, cfg.L) if cfg.face == 1 else (cfg.L, cfg.R)
    if not src.b: return False
    cands = []
    w, n = src.b[0]
    if not (isinstance(n, int) and n <= 2): cands.append((0, w, n, None))
    if len(src.b) > 1 and src.b[0][1] == 1 and len(src.b[0][0]) == 1:
        c = src.b[0][0]; w2, n2 = src.b[1]
        if len(w2) > 1 and w2[-1] == c and not (isinstance(n2, int) and n2 <= 2):
            cands.append((1, c + w2[:-1], n2, w2[-1]))
    if len(w) == 1 and not (isinstance(n, int) and n <= 3):
        cands.append((2, w * 2, n, None))
    for kind, word, n, tailc in cands:
        r = cross_copy(cfg.st, cfg.face, word)
        if r is None: continue
        if kind == 2:
            nl = L_(n)
            odd = [u for u, x in nl.a.items() if x % 2]
            if odd: raise NeedDiv(odd, 2)
            half = Lin(nl.c // 2, {u: x // 2 for u, x in nl.a.items()})
            rest = nl.c % 2
            if half.isconst() and half.c == 0: continue
            src.b.pop(0); src.touch()
            if rest: src.b.insert(0, (w, 1))
            written, t = r
            push_front(dst, written[::-1], simp(half))
            cfg.steps = cfg.steps + half.poly().scale(t)
            return True
        written, t = r
        # remove from src
        if kind == 0: src.b.pop(0); src.touch()
        else:
            src.b.pop(0); src.b.pop(0); src.touch(); src.b.insert(0, (tailc, 1))
        # the written copies go to the opposite side; one copy written left-to-right in outward order,
        # pushed cell by cell -> reversed on the opposite side
        push_front(dst, written[::-1], n)
        cfg.steps = cfg.steps + L_(n).poly().scale(t)
        return True
    return False

def run_until(cfg, env, target, limit=200000):
    """run until steps(env) == target"""
    for _ in range(limit):
        s = cfg.steps.ev(env)
        if s == target: return
        if s > target: raise Fail('overshoot')
        save = (cfg.L.copy(), cfg.R.copy(), cfg.st, cfg.face, cfg.steps)
        if try_cross(cfg):
            if cfg.steps.ev(env) > target:
                cfg.L, cfg.R, cfg.st, cfg.face, cfg.steps = save
                single_step(cfg)
            continue
        single_step(cfg)
    raise Fail('limit')

# ---------------------------------------------------------------- dumps and proofs
def parse_dump(line):
    x = line.split(); assert x[0] == 'C'
    step, target, st = int(x[1]), int(x[2]), int(x[3])
    p = 4; assert x[p] == '|'; p += 1
    def side():
        nonlocal p
        blocks = []
        while x[p] not in ('L', 'R', 'U', '|'):
            tok = x[p]
            if tok.startswith('P'): blocks.append((tok[1:], int(x[p + 1])))
            else: blocks.append((tok, int(x[p + 1])))
            p += 2
        end = BLANK if x[p] in 'LR' else UNK; p += 1
        return blocks, end
    Lb, Le = side(); assert x[p] == '|'; p += 1
    Rb, Re = side()
    return step, target, st, (Lb, Le), (Rb, Re)

def prove_transition(line, maxtries=400):
    step, target, st, (Lb, Le), (Rb, Re) = parse_dump(line)
    conc = {}; names = []
    def mk(blocks, pre):
        out = []
        for i, (w, n) in enumerate(blocks):
            v = f'{pre}{i}'; conc[v] = n; names.append(v); out.append((w, v))
        return out
    Ls, Rs_ = mk(Lb, 'l'), mk(Rb, 'r')
    mins = {v: 1 for v in conc}; fixed = set(); mods = {v: (1, 0) for v in conc}
    for attempt in range(maxtries):
        env = {v: (conc[v] - mins[v] - mods[v][1]) // mods[v][0] for v in conc if v not in fixed}
        def inst(blocks):
            return [(w, conc[v] if v in fixed else Lin(mins[v] + mods[v][1], {v: mods[v][0]})) for w, v in blocks]
        cfg = Cfg(Side(inst(Ls), Le), Side(inst(Rs_), Re), st, 1, Poly())
        try:
            run_until(cfg, env, target - step)
            return dict(step=step, target=target, st0=st, start=(Ls, Le, Rs_, Re), mins=dict(mins), mods=dict(mods), fixed={v: conc[v] for v in fixed},
                        end=cfg, conc=conc)
        except NeedDiv as e:
            grew = False
            for v in e.vars_:
                if v in fixed or v not in mods: continue
                md, _ = mods[v]; md2 = md * e.d
                if md2 > 64: fixed.add(v); grew = True; continue
                mods[v] = (md2, (conc[v] - mins[v]) % md2); grew = True
            if not grew: return dict(step=step, fail='NeedDiv without progress')
        except NeedSmall as e:
            grew = False
            for v in (e.vars_ or list(mins)):
                if v in fixed or v not in mins: continue
                if mins[v] < conc[v]:
                    mins[v] = min(conc[v], mins[v] * 2 + 1); md = mods[v][0]; mods[v] = (md, (conc[v] - mins[v]) % md); grew = True
                elif e.vars_: fixed.add(v); grew = True
            if not grew: return dict(step=step, fail='NeedSmall without progress')
        except Fail as e:
            return dict(step=step, fail=str(e))
    return dict(step=step, fail='too many attempts')

def used_part(res):
    """the blocks of the start that were touched: compare start and end from the far ends"""
    return res

if __name__ == '__main__':
    import collections
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 50
    fails = collections.Counter(); ok = 0
    for i, line in enumerate(open(sys.argv[1])):
        if i >= n: break
        r = prove_transition(line)
        if 'fail' in r: fails[r['fail']] += 1; print('FAIL', r['step'], r['fail'])
        else:
            ok += 1
            print('OK', r['step'], 'steps', r['end'].steps, '| fixed', r['fixed'])
    print(ok, 'proved,', dict(fails))
