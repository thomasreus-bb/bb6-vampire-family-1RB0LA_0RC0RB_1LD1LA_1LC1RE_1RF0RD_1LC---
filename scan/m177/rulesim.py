#!/usr/bin/env python3
"""rulesim.py -- a simulator that works only with a growing set of proved rules (no. 177 by default).

The tape is two stacks of runs Z n = 0^n, O n = 1^n, T n = (10)^n with the head between them (as in rg177.c).
At the start the simulator knows nothing but the machine table. It learns rules while it runs:

* Loop rules.  After every action it files the shape of the tape near the head (state, direction, the kinds
  of the WIN nearest runs on each side, and whether each count is 1 or larger).  When a shape comes back it
  tries to prove a general rule: the window is copied with every count >= 2 replaced by a variable
  (count = min + res + mod*v, v >= 0) and run symbolically (single machine steps and the loop rules known so
  far) until the same shape comes back.  A rule is accepted only if every decision on the way was forced by
  the constants, never by an unknown variable; if a decision needs a larger minimum or a residue modulo 2,
  3, ... the variables are refined and the proof is repeated.  Runs that were never touched are cut off, so
  the rule only names what it uses.  If the new counts are the old ones plus constants, it is a chain rule:
  it is applied k times at once (k as large as the counts allow), the steps summed in closed form
  (Faulhaber sums).  Examples it finds by itself: A> 1^n -> 0^n A>, and the phase rules of the units.
* Piece rules.  A run of single machine steps between two rule applications is filed under its sequence of
  states.  Whenever such a piece was not covered by a rule, it is proved as one rule from the place where it
  happened, with all counts of a window of 40 runs as variables; the proof fixes only the counts that the
  piece really depends on (minimums, residues, or exact values).
* Macro rules.  (a) (see piece rules)  (b) A sequence of 2..8 rule applications seen 3 times is
  composed symbolically into one rule (counts affine in the variables, steps a polynomial).
  Macro rules are applied after the chain rules have had their chance.

Every new rule is printed with the number of machine steps simulated so far, at the end a table with how
often each rule was used.  `--check STEPS` compares the whole tape with a plain simulation after every action
up to STEPS machine steps.

usage: rulesim.py [--tm TM] [--seconds S] [--maxsteps N] [--check N] [--no-macros] [--progress S] [--quiet]
       environment: RSWIN (window for loop rules, default 10), RSPIECEWIN (window for piece rules, 40),
       RSTRIES (proofs per state sequence, 40), RSBUDGET (share of time for proofs, 0.3), RSDEBUG=1
"""
import sys, time, argparse
from fractions import Fraction
from math import comb

# ---------------------------------------------------------------- linear expressions and polynomials
class Lin:
    """c + sum a_v * v with integer coefficients; variables are >= 0"""
    __slots__ = ('c', 'a')
    def __init__(self, c=0, a=None): self.c = c; self.a = a or {}
    @staticmethod
    def var(v, c=0): return Lin(c, {v: 1})
    def __add__(self, o):
        if isinstance(o, int): return Lin(self.c + o, dict(self.a))
        a = dict(self.a)
        for v, k in o.a.items():
            a[v] = a.get(v, 0) + k
            if a[v] == 0: del a[v]
        return Lin(self.c + o.c, a)
    def scale(self, k): return Lin(self.c * k, {v: x * k for v, x in self.a.items()} if k else {})
    def isconst(self): return not self.a
    def nonneg_coefs(self): return all(x > 0 for x in self.a.values())
    def ev(self, env): return self.c + sum(x * env[v] for v, x in self.a.items())
    def __eq__(self, o): return isinstance(o, Lin) and self.c == o.c and self.a == o.a
    def __repr__(self):
        s = ' + '.join((f'{x}*{v}' if x != 1 else v) for v, x in sorted(self.a.items()))
        if self.c or not s: s = (s + ' + ' if s else '') + str(self.c)
        return s.replace('+ -', '- ')
    def poly(self):
        p = {(): Fraction(self.c)} if self.c else {}
        for v, x in self.a.items(): p[(v,)] = Fraction(x)
        return Poly(p)

class Poly:
    """multivariate polynomial with rational coefficients: {sorted tuple of variable names: coefficient}"""
    __slots__ = ('t',)
    def __init__(self, t=None): self.t = {m: c for m, c in (t or {}).items() if c}
    @staticmethod
    def const(c): return Poly({(): Fraction(c)})
    def __add__(self, o):
        t = dict(self.t)
        for m, c in o.t.items(): t[m] = t.get(m, 0) + c
        return Poly(t)
    def __mul__(self, o):
        t = {}
        for m1, c1 in self.t.items():
            for m2, c2 in o.t.items():
                m = tuple(sorted(m1 + m2)); t[m] = t.get(m, 0) + c1 * c2
        return Poly(t)
    def scale(self, k): return Poly({m: c * k for m, c in self.t.items()})
    def subst(self, env):
        """env: var -> Poly (variables not in env stay)"""
        out = Poly()
        for m, c in self.t.items():
            term = Poly.const(c)
            for v in m: term = term * (env[v] if v in env else Poly({(v,): Fraction(1)}))
            out = out + term
        return out
    def ev(self, env):
        s = Fraction(0)
        for m, c in self.t.items():
            x = c
            for v in m: x *= env[v]
            s += x
        return s
    def deg_in(self, v): return max((m.count(v) for m in self.t), default=0)
    def coef_in(self, v, p):
        return Poly({tuple(x for x in m if x != v): c for m, c in self.t.items() if m.count(v) == p})
    def __repr__(self):
        if not self.t: return '0'
        parts = []
        for m, c in sorted(self.t.items(), key=lambda mc: (-len(mc[0]), mc[0])):
            mon = '*'.join(f'{v}^{m.count(v)}' if m.count(v) > 1 else v for v in sorted(set(m)))
            cs = str(c) if c.denominator == 1 else f'({c})'
            parts.append(mon if (c == 1 and mon) else (cs + ('*' + mon if mon else '')))
        return ' + '.join(parts).replace('+ -', '- ')

_bern = [Fraction(1)]
def bern(n):
    while len(_bern) <= n:
        m = len(_bern); _bern.append(-sum(comb(m + 1, j) * _bern[j] for j in range(m)) / (m + 1))
    return _bern[n]
_faul = {}
def faulhaber(p):
    """coefficients of F_p(k) = sum_{j=0}^{k-1} j^p as a polynomial in k (list index = power)"""
    if p not in _faul:
        c = [Fraction(0)] * (p + 2)
        for m in range(p + 1): c[p + 1 - m] += Fraction(comb(p + 1, m)) * bern(m) / (p + 1)
        _faul[p] = c
    return _faul[p]

def chain_sum_poly(S, J, kpoly):
    """sum_{J=0}^{k-1} S(J) where S is a Poly containing variable J; k given as Poly"""
    out = Poly()
    for p in range(S.deg_in(J) + 1):
        cp = S.coef_in(J, p)
        if not cp.t: continue
        fk = Poly(); kp = Poly.const(1)
        for i, a in enumerate(faulhaber(p)):
            if a: fk = fk + kp.scale(a)
            kp = kp * kpoly
        out = out + cp * fk
    return out

def chain_sum_int(S, J, env, k):
    tot = Fraction(0)
    for p in range(S.deg_in(J) + 1):
        cp = S.coef_in(J, p)
        if not cp.t: continue
        v = cp.ev(env)
        if v: tot += v * sum(a * k ** i for i, a in enumerate(faulhaber(p)))
    return tot

# ---------------------------------------------------------------- machine
def parse_tm(s):
    T = {}
    for i, part in enumerate(s.split('_')):
        for r in (0, 1):
            x = part[3 * r:3 * r + 3]
            T[(i, r)] = None if x[0] in '-' else (int(x[0]), 1 if x[1] == 'R' else -1, ord(x[2]) - 65)
    return T

class TStack(list):
    """symbolic stack that remembers how far down it was touched (minlen)"""
    def __init__(self, it):
        super().__init__(it); self.minlen = len(self)
    def pop(self, *a):
        x = super().pop(*a); self.minlen = min(self.minlen, len(self)); return x
    def __delitem__(self, k):
        super().__delitem__(k); self.minlen = min(self.minlen, len(self))

class NeedSmall(Exception):         # a count might be too small: raise the minimums of these variables
    def __init__(self, vars_=()): self.vars_ = list(vars_)
class NeedDiv(Exception):           # a count must be known modulo d: refine the variables
    def __init__(self, vars_, d): self.vars_, self.d = vars_, d
class Fail(Exception): pass         # cannot be proved this way (head leaves the window, ...)
BLANK, UNK = 'BLANK', 'UNK'

def L_(c): return c if isinstance(c, Lin) else Lin(c)
def simp(c): return c.c if isinstance(c, Lin) and c.isconst() else c

# ---------------------------------------------------------------- tape operations (counts: int or Lin)
def is_zero(c): return c == 0 if isinstance(c, int) else (c.isconst() and c.c == 0)

def push(S, t, c):
    """push run (t, c) on stack S; S[0] is the end marker BLANK (true end) or UNK (unknown beyond)"""
    c = simp(c)
    if is_zero(c): return
    if len(S) == 1 and t == 'Z' and S[0] == BLANK: return
    if len(S) > 1 and S[-1][0] == t:
        x = S[-1][1]; S[-1] = (t, simp(x + c) if isinstance(x, int) and isinstance(c, int) else simp(L_(x) + c)); return
    S.append((t, c))

def dec_top(S):
    t, c = S[-1]
    if isinstance(c, int):
        c -= 1
    else:
        if not c.nonneg_coefs() or c.c < 1: raise NeedSmall(c.a)
        c = simp(c + (-1))
        if isinstance(c, Lin) and c.c < 1: raise NeedSmall(c.a)     # the run might be empty now
    if is_zero(c): S.pop()
    else: S[-1] = (t, c)

def popbit(S, right):
    if len(S) == 1:
        if S[0] == UNK: raise Fail()
        return 0
    t = S[-1][0]
    dec_top(S)
    if t == 'Z': return 0
    if t == 'O': return 1
    if right: push(S, 'Z', 1); return 1
    push(S, 'O', 1); return 0

def pushbit(S, right, b):
    if right:
        if b == 0: push(S, 'Z', 1); return
        if len(S) > 1 and S[-1][0] == 'Z': dec_top(S); push(S, 'T', 1); return
        push(S, 'O', 1)
    else:
        if b == 1: push(S, 'O', 1); return
        if len(S) > 1 and S[-1][0] == 'O': dec_top(S); push(S, 'T', 1); return
        push(S, 'Z', 1)

# ---------------------------------------------------------------- configurations
class Cfg:
    __slots__ = ('L', 'R', 'st', 'face', 'steps')
    def __init__(self, L, R, st, face, steps):
        self.L, self.R, self.st, self.face, self.steps = L, R, st, face, steps

def base_step(cfg, TM):
    b = popbit(cfg.R, True) if cfg.face == 1 else popbit(cfg.L, False)
    tr = TM[(cfg.st, b)]
    if tr is None: return False
    w, d, ns = tr
    if d == 1: pushbit(cfg.L, False, w); cfg.face = 1
    else: pushbit(cfg.R, True, w); cfg.face = -1
    cfg.st = ns
    cfg.steps = cfg.steps + Poly.const(1) if isinstance(cfg.steps, Poly) else cfg.steps + 1
    return True

import os
WIN = int(os.environ.get('RSWIN', 10))
DEBUG = bool(os.environ.get('RSDEBUG'))
MAXTRIES = int(os.environ.get('RSTRIES', 40))
BUDGET = float(os.environ.get('RSBUDGET', 0.3))
PIECEWIN = int(os.environ.get('RSPIECEWIN', 40))
PST = {'segs': 0, 'try': 0, 'fail': 0, 'dup': 0, 'capped': 0}
def bucket(c): return 1 if c == 1 else 2
def shape_key(cfg):
    L = cfg.L; R = cfg.R
    lk = tuple((t, bucket(c)) for t, c in L[-1:max(0, len(L) - 1 - WIN):-1])
    rk = tuple((t, bucket(c)) for t, c in R[-1:max(0, len(R) - 1 - WIN):-1])
    return (cfg.st, cfg.face, lk, len(L) - 1 <= WIN, rk, len(R) - 1 <= WIN)

def window(cfg, allvars=False, win=None):
    """copy of the window; counts >= 2 (all counts if allvars) get variable names. returns (L0, R0, {var: count})"""
    conc = {}
    W = win or WIN
    def side(S, name):
        blocks = S[max(1, len(S) - W):]
        out = [BLANK if len(S) - 1 <= W else UNK]
        for i, (t, c) in enumerate(blocks):
            if c == 1 and not allvars: out.append((t, 1))
            else:
                v = f'{name}{len(blocks) - 1 - i}'; out.append((t, v)); conc[v] = c
        return out
    return side(cfg.L, 'l'), side(cfg.R, 'r'), conc

# ---------------------------------------------------------------- rules
# a variable v of a rule stands for a count  min + res + mod*v  (v >= 0)
class Rule:
    def __init__(self, rid, kind, st, face, Lp, Rp, Lend, Rend, nst, nface, Lo, Ro, steps, chain, level, parts):
        self.rid, self.kind, self.st, self.face = rid, kind, st, face
        self.Lp, self.Rp, self.Lend, self.Rend = Lp, Rp, Lend, Rend     # lists bottom..top of (t, spec)
        self.nst, self.nface, self.Lo, self.Ro, self.steps = nst, nface, Lo, Ro, steps
        self.chain, self.level, self.parts = chain, level, parts         # chain: {var: change of var per application}
        self.uses = 0; self.apps = 0
    def index_key(self):
        return (self.st, self.face, self.Lp[-1][0] if self.Lp else None, self.Rp[-1][0] if self.Rp else None)
    def fmt(self):
        sym = lambda t: '0' if t == 'Z' else '1' if t == 'O' else '(10)'
        def cnt_spec(spec):
            if spec[0] == 'eq': return str(spec[1])
            _, v, mn, md, rs = spec
            return (f'{md}{v}' if md != 1 else v) + (f'+{mn + rs}' if mn + rs else '')
        def runs(P, rev):
            s = [sym(t) + (f'^({cnt_spec(sp)})' if cnt_spec(sp) != '1' else '') for t, sp in P]
            return ' '.join(reversed(s) if rev else s)
        def outs(O, rev):
            s = [sym(t) + (f'^({c!r})' if repr(c) != '1' else '') for t, c in O]
            return ' '.join(reversed(s) if rev else s)
        h = lambda st, f: (f'{"ABCDEF"[st]}>' if f == 1 else f'<{"ABCDEF"[st]}')
        lhs = f'{"|" if self.Lend == BLANK else "..."} {runs(self.Lp, False)} {h(self.st, self.face)} {runs(self.Rp, True)} {"|" if self.Rend == BLANK else "..."}'
        rhs = f'{outs(self.Lo, False)} {h(self.nst, self.nface)} {outs(self.Ro, True)}'
        ch = ''
        if self.chain is not None:
            ch = '   [chain, per application: ' + ', '.join(f'{v} {d:+d}' for v, d in sorted(self.chain.items()) if d) + ']'
        return f'{lhs}  ->  {rhs}   steps {self.steps}{ch}'

def rule_from(rid, kind, L0, R0, V, st, face, cfg1, level, parts):
    """V: var -> (min, mod, res)"""
    mL = getattr(cfg1.L, 'minlen', 1) - 1; mR = getattr(cfg1.R, 'minlen', 1) - 1
    Lend = L0[0] if mL == 0 else UNK; Rend = R0[0] if mR == 0 else UNK
    def pat(blocks):
        out = []
        for t, c in blocks:
            if isinstance(c, str): out.append((t, ('ge', c) + V[c]))
            else: out.append((t, ('eq', c)))
        return out
    Lp = pat(L0[max(1, mL):]); Rp = pat(R0[max(1, mR):])
    Lo = [(t, simp(c)) for t, c in cfg1.L[max(1, mL):]]; Ro = [(t, simp(c)) for t, c in cfg1.R[max(1, mR):]]
    chain = None
    if cfg1.st == st and cfg1.face == face and len(Lo) == len(Lp) and len(Ro) == len(Rp):
        chain = {}
        for (tp, spec), (to, co) in zip(Lp + Rp, Lo + Ro):
            if tp != to: chain = None; break
            co = L_(co)
            if spec[0] == 'eq':
                if not (co.isconst() and co.c == spec[1]): chain = None; break
            else:
                _, v, mn, md, rs = spec
                if co.a != {v: md} or (co.c - mn - rs) % md: chain = None; break
                chain[v] = (co.c - mn - rs) // md
        if chain is not None and not any(d < 0 for d in chain.values()): chain = None   # (would never end)
    return Rule(rid, kind, st, face, Lp, Rp, Lend, Rend, cfg1.st, cfg1.face, Lo, Ro, cfg1.steps, chain, level, parts)

def match(rule, cfg):
    """values of the rule's variables (int or Lin) in cfg, or None"""
    if cfg.st != rule.st or cfg.face != rule.face: return None
    env = {}
    for S, P, end in ((cfg.L, rule.Lp, rule.Lend), (cfg.R, rule.Rp, rule.Rend)):
        n = len(P)
        if len(S) - 1 < n: return None
        if end == BLANK and (len(S) - 1 != n or S[0] != BLANK): return None
        for (t, c), (tp, spec) in zip(S[len(S) - n:], P):
            if t != tp: return None
            if spec[0] == 'eq':
                if c != spec[1]: return None
                continue
            _, v, mn, md, rs = spec
            if isinstance(c, int):
                e = c - mn - rs
                if e < 0 or e % md: return None
                env[v] = e // md
            else:
                e = c + (-mn - rs)
                if not e.nonneg_coefs(): raise NeedSmall(e.a)
                if e.c < 0: raise NeedSmall(e.a)
                bad = [u for u, x in e.a.items() if x % md]
                if bad: raise NeedDiv(bad, md)
                if e.c % md: return None
                env[v] = Lin(e.c // md, {u: x // md for u, x in e.a.items()})
    return env

def apply_rule(rule, cfg, env, symbolic):
    """apply the rule (a chain rule as often as possible); returns the number of applications"""
    if rule.chain is not None:
        neg = [(v, d) for v, d in rule.chain.items() if d < 0]
        if symbolic:
            if len(neg) != 1: raise Fail()
            v, d = neg[0]; dd = -d; e = L_(env[v])
            bad = [u for u, x in e.a.items() if x % dd]
            if bad: raise NeedDiv(bad, dd)
            k = Lin(e.c // dd + 1, {u: x // dd for u, x in e.a.items()})
        else:
            k = min(env[v] // (-d) + 1 for v, d in neg)
        J = '__j'
        if symbolic:
            sub = {v: L_(env[v]).poly() + Poly({(J,): Fraction(rule.chain.get(v, 0))}) for v in env}
            add = chain_sum_poly(rule.steps.subst(sub), J, k.poly())
            last = {v: L_(env[v]) + (k + (-1)).scale(rule.chain.get(v, 0)) for v in env}
        else:
            sub = {v: Poly.const(env[v]) + Poly({(J,): Fraction(rule.chain.get(v, 0))}) for v in env}
            add = chain_sum_int(rule.steps.subst(sub), J, {}, k)
            last = {v: env[v] + (k - 1) * rule.chain.get(v, 0) for v in env}
        apps = k
    else:
        if symbolic: add = rule.steps.subst({v: L_(env[v]).poly() for v in env})
        else: add = rule.steps.ev(env)
        last = env; apps = 1
    for S, P, O in ((cfg.L, rule.Lp, rule.Lo), (cfg.R, rule.Rp, rule.Ro)):
        del S[len(S) - len(P):]
        for t, c in O:
            c = L_(c)
            if symbolic:
                cnt = Lin(c.c)
                for v, x in c.a.items(): cnt = cnt + L_(last[v]).scale(x)
                cnt = simp(cnt)
            else:
                cnt = c.c + sum(x * last[v] for v, x in c.a.items())
            push(S, t, cnt)
    cfg.st, cfg.face = rule.nst, rule.nface
    if symbolic: cfg.steps = cfg.steps + add
    else:
        assert add.denominator == 1, add
        cfg.steps += int(add)
    return apps

# ---------------------------------------------------------------- the rule book
class Book:
    def __init__(self, TM):
        self.TM, self.rules, self.idx = TM, [], {}
    def candidates(self, cfg):
        lt = cfg.L[-1][0] if len(cfg.L) > 1 else None
        rt = cfg.R[-1][0] if len(cfg.R) > 1 else None
        out = []
        for key in ((cfg.st, cfg.face, lt, rt), (cfg.st, cfg.face, None, rt), (cfg.st, cfg.face, lt, None), (cfg.st, cfg.face, None, None)):
            out.extend(self.idx.get(key, ()))
        out.sort(key=lambda r: (r.chain is None, -r.level, -r.rid))
        return out
    def add(self, rule):
        self.rules.append(rule); self.idx.setdefault(rule.index_key(), []).append(rule)
    def find(self, cfg):
        for r in self.candidates(cfg):
            env = match(r, cfg)
            if env is not None: return r, env
        return None, None
    def try_rules(self, cfg, symbolic, loops_only=False):
        for r in self.candidates(cfg):
            if loops_only and r.kind != 'loop': continue
            env = match(r, cfg)
            if env is None: continue
            return r, apply_rule(r, cfg, env, symbolic)
        return None, 0

def sym_shape(cfg):
    side = lambda S: (S[0],) + tuple((t, c if isinstance(c, int) else 'v') for t, c in S[1:])
    return (cfg.st, cfg.face, side(cfg.L), side(cfg.R))

def symbolic_run(book, L0, R0, st, face, V, seq=None, limit=4000):
    def inst(S):
        out = [S[0]]
        for t, c in S[1:]:
            if isinstance(c, str):
                mn, md, rs = V[c]; out.append((t, Lin(mn + rs, {c: md})))
            else: out.append((t, c))
        return TStack(out)
    cfg = Cfg(inst(L0), inst(R0), st, face, Poly())
    start = sym_shape(cfg); level = 0; parts = []
    if seq is not None:
        for rid in seq:
            if rid == 0:
                if not base_step(cfg, book.TM): raise Fail()
            else:
                r = book.rules[rid - 1]; env = match(r, cfg)
                if env is None: raise Fail()
                apply_rule(r, cfg, env, True); level = max(level, r.level)
            parts.append(rid)
        return cfg, level + 1, parts
    for n in range(limit):
        r, apps = book.try_rules(cfg, True, loops_only=True)
        if r is None:
            if not base_step(cfg, book.TM): raise Fail()
            parts.append(0)
        else:
            level = max(level, r.level); parts.append(r.rid)
        if sym_shape(cfg) == start: return cfg, level + 1, parts
    raise Fail()

PROOF = {'time': 0.0, 'start': None, 'skipped': 0}
def prove(book, win, st, face, rid, seq=None, limit=4000):
    """time budget: proofs may use at most BUDGET of the running time (after the first 5 seconds)"""
    now = time.time()
    if PROOF['start'] is None: PROOF['start'] = now
    el = now - PROOF['start']
    if el > 5 and PROOF['time'] > BUDGET * el:
        PROOF['skipped'] += 1; return None
    try: return _prove(book, win, st, face, rid, seq, limit)
    finally: PROOF['time'] += time.time() - now

def _prove(book, win, st, face, rid, seq=None, limit=4000):
    L0, R0, conc = win
    V = {v: (1, 1, 0) for v in conc}
    fixed = set()
    def fix_window(S):
        return [S[0]] + [(t, conc[c]) if isinstance(c, str) and c in fixed else (t, c) for t, c in S[1:]]
    for attempt in range(24):
        try:
            L1, R1 = fix_window(L0), fix_window(R0)
            end, level, parts = symbolic_run(book, L1, R1, st, face, V, seq, limit)
            return rule_from(rid, 'macro' if seq else 'loop', L1, R1, V, st, face, end, level, parts)
        except NeedSmall as e:
            grew = False
            targets = [v for v in e.vars_ if v in V and v not in fixed] or [v for v in V if v not in fixed]
            for v in targets:
                mn, md, rs = V[v]
                if mn < conc[v]:
                    mn = min(conc[v], mn * 2 + 1); V[v] = (mn, md, (conc[v] - mn) % md); grew = True
                elif e.vars_:
                    fixed.add(v); grew = True          # this count has to stay as it is
            if not grew:
                if DEBUG: print('  proof failed (small)', 'seq' if seq else 'loop', st, face, L0, R0)
                return None
        except NeedDiv as e:
            ok = False
            for v in e.vars_:
                if v not in V: continue
                mn, md, rs = V[v]
                md2 = md * e.d
                if md2 > 64: continue
                V[v] = (mn, md2, (conc[v] - mn) % md2); ok = True
            if not ok:
                if DEBUG: print('  proof failed (div)', 'seq' if seq else 'loop', st, face, L0, R0)
                return None
        except (Fail, RecursionError, KeyError, ZeroDivisionError) as e:
            if DEBUG: print('  proof failed', type(e).__name__, 'seq' if seq else 'loop', st, face, L0, R0)
            return None
    return None

# ---------------------------------------------------------------- main loop
def run(args):
    TM = parse_tm(args.tm)
    book = Book(TM)
    cfg = Cfg([BLANK], [BLANK], 0, 1, 0)
    history = {}; seqbuf = []; ngram = {}; tried = set(); failed = set()
    seg_snap = None; seg_n = 0; seg_prev = -1; groups = {}; seg_trace = []
    t0 = time.time(); actions = 0; lastp = t0; nbase = 0
    plain = {'t': {}, 'p': 0, 's': 0, 'n': 0} if args.check else None
    say = lambda m: print(m, flush=True)
    say(f'machine {args.tm}; rules are proved symbolically before they are used')
    while True:
        if args.maxsteps and cfg.steps >= args.maxsteps: break
        if time.time() - t0 > args.seconds: break
        pre_state = (cfg.st, cfg.face)
        r, env = book.find(cfg)
        if r is None:
            pre = None
            pre_all = (window(cfg, True, PIECEWIN), cfg.st, cfg.face) if (seg_n == 0 and args.macros) else None
            if not base_step(cfg, TM):
                say(f'HALT after {cfg.steps:,} steps'); break
            rid = 0; nbase += 1
        else:
            pre = (window(cfg), cfg.st, cfg.face) if args.macros else None
            apps = apply_rule(r, cfg, env, False)
            r.uses += 1; r.apps += apps; rid = r.rid
        actions += 1
        if plain is not None: check_plain(plain, cfg, TM, args.check)
        key = shape_key(cfg)
        if key in history and key not in failed:
            win, st, face, then = history[key]
            nr = prove(book, win, st, face, len(book.rules) + 1, limit=2 * (actions - then) + 10)
            if nr is not None and not any(o.fmt() == nr.fmt() for o in book.rules):
                book.add(nr)
                say(f'step {cfg.steps:,} (action {actions:,}): new rule #{nr.rid}, level {nr.level}, '
                    f'{"chain" if nr.chain else "single"}, loop of {len(nr.parts)} actions: {nr.fmt()}')
                history.clear(); ngram.clear(); failed.clear()
            elif nr is None: failed.add(key)
        history[key] = (window(cfg), cfg.st, cfg.face, actions)
        if len(history) > 100000: history.clear()
        seqbuf.append((rid, pre))
        if len(seqbuf) > 8: seqbuf.pop(0)
        # macro rules for runs of single machine steps between two rule applications, grouped by their
        # sequence of states: a run whose sequence is known but which no rule covered here is proved again
        # from this place, with all counts as variables (counts that matter are fixed by the proof)
        if rid == 0:
            if seg_n == 0: seg_snap = pre_all; seg_trace = []
            seg_trace.append(pre_state)
            seg_n += 1
        else:
            if seg_n >= 2 and args.macros and seg_snap is not None:
                tk = tuple(seg_trace)
                g = groups.setdefault(tk, {'seen': 0, 'tries': 0, 'rules': []})
                g['seen'] += 1
                PST['segs'] += 1
                if g['tries'] >= MAXTRIES: PST['capped'] += 1
                if g['tries'] < MAXTRIES:
                    g['tries'] += 1
                    win, st, face = seg_snap
                    mr = prove(book, win, st, face, len(book.rules) + 1, seq=(0,) * seg_n)
                    PST['try'] += 1
                    if mr is None: PST['fail'] += 1
                    elif any(o.fmt() == mr.fmt() for o in book.rules): PST['dup'] += 1
                    if mr is not None and not any(o.fmt() == mr.fmt() for o in book.rules):
                        mr.kind = 'piece'; book.add(mr); g['rules'].append(mr.rid)
                        if not args.quiet:
                            say(f'step {cfg.steps:,} (action {actions:,}): new piece rule #{mr.rid} '
                                f'({seg_n} machine steps, state sequence {"".join("ABCDEF"[x] for x, _ in tk)}, rule {len(g["rules"])} of this sequence): {mr.fmt()}')
            seg_n = 0; seg_prev = rid
        if rid and args.macros:
            for n in range(2, len(seqbuf) + 1):
                ids = tuple(x[0] for x in seqbuf[-n:])
                if ids[0] == 0 or ids.count(0) * 2 > n: continue
                ngram[ids] = ngram.get(ids, 0) + 1
                if ngram[ids] == 3 and ids not in tried:
                    tried.add(ids)
                    win, st, face = seqbuf[-n][1]
                    mr = prove(book, win, st, face, len(book.rules) + 1, seq=ids)
                    if mr is not None and not any(o.fmt() == mr.fmt() for o in book.rules):
                        book.add(mr)
                        say(f'step {cfg.steps:,} (action {actions:,}): new macro rule #{mr.rid}, level {mr.level}, '
                            f'{"chain" if mr.chain else "single"}, = rules {"+".join(map(str, ids))}: {mr.fmt()}')
                        ngram.clear(); break
        if time.time() - lastp > args.progress:
            lastp = time.time()
            say(f'progress: {time.time() - t0:.0f} s, step {cfg.steps:,} (~1e{len(str(cfg.steps)) - 1}), {actions:,} actions '
                f'({nbase:,} single machine steps), {len(book.rules)} rules, tape runs {len(cfg.L) + len(cfg.R) - 2}')
    say(f'piece statistics: {PST}, sequences of states: {len(groups)}; proof time {PROOF["time"]:.0f} s, proofs skipped for time: {PROOF["skipped"]:,}')
    say(f'stopped at step {cfg.steps:,} after {actions:,} actions ({nbase:,} single machine steps), {time.time() - t0:.1f} s; {len(book.rules)} rules')
    rules_table(book, say)
    return book

def rules_table(book, say):
    for r in book.rules:
        say(f'  #{r.rid:<3d} level {r.level} {"chain " if r.chain else "single"} used {r.uses:>9,}x ({r.apps:,} applications): {r.fmt()}')

def check_plain(P, cfg, TM, limit):
    if cfg.steps > limit: return
    t = P['t']
    while P['n'] < cfg.steps:
        r = t.get(P['p'], 0); w, d, ns = TM[(P['s'], r)]; t[P['p']] = w; P['p'] += d; P['s'] = ns; P['n'] += 1
    cells = {}; h = P['p']
    q = h - 1 if cfg.face == 1 else h
    for tt, c in reversed(cfg.L[1:]):
        for _ in range(c):
            if tt == 'Z': cells[q] = 0; q -= 1
            elif tt == 'O': cells[q] = 1; q -= 1
            else: cells[q] = 0; cells[q - 1] = 1; q -= 2
    q = h if cfg.face == 1 else h + 1
    for tt, c in reversed(cfg.R[1:]):
        for _ in range(c):
            if tt == 'Z': cells[q] = 0; q += 1
            elif tt == 'O': cells[q] = 1; q += 1
            else: cells[q] = 1; cells[q + 1] = 0; q += 2
    keys = {k for k, v in t.items() if v} | {k for k, v in cells.items() if v}
    bad = [k for k in keys if t.get(k, 0) != cells.get(k, 0)]
    if bad or P['s'] != cfg.st:
        raise SystemExit(f'CHECK FAILED at step {cfg.steps}: cells {sorted(bad)[:10]}, state plain {P["s"]} fast {cfg.st}')


# ---------------------------------------------------------------- export for the C simulator (rsim.c) and learning from its dumps
from math import lcm
def export_rules(book, path):
    """text format, one rule per block; see rsim.c"""
    order = sorted(book.rules, key=lambda r: (r.chain is None, -r.level, -r.rid))
    rank = {r.rid: i for i, r in enumerate(order)}
    T = {'Z': 0, 'O': 1, 'T': 2}
    with open(path, 'w') as f:
        f.write(f'{len(book.rules)}\n')
        for r in book.rules:
            names = sorted({sp[1] for _, sp in r.Lp + r.Rp if sp[0] == 'ge'})
            vi = {v: i for i, v in enumerate(names)}
            def pat(P):
                out = [str(len(P))]
                for t, sp in P:
                    if sp[0] == 'eq': out.append(f'{T[t]} e {sp[1]} 0 0 0')
                    else: out.append(f'{T[t]} g {vi[sp[1]]} {sp[2]} {sp[3]} {sp[4]}')
                return ' '.join(out)
            def outs(O):
                out = [str(len(O))]
                for t, c in O:
                    c = L_(c); out.append(f'{T[t]} {c.c} {len(c.a)} ' + ' '.join(f'{vi[v]} {x}' for v, x in c.a.items()))
                return ' '.join(out)
            if r.chain is not None:
                J = '__j'
                sub = {v: Poly({(v,): Fraction(1)}) + Poly({(J,): Fraction(r.chain.get(v, 0))}) for v in names}
                P = chain_sum_poly(r.steps.subst(sub), J, Poly({('__k',): Fraction(1)}))
            else:
                P = r.steps
            D = 1
            for c in P.t.values(): D = lcm(D, c.denominator)
            terms = []
            for m, c in P.t.items():
                idx = [len(names) if v == '__k' else vi[v] for v in m]
                terms.append(f'{int(c * D)} {len(idx)} ' + ' '.join(map(str, idx)))
            ch = ' '.join(str(r.chain.get(v, 0)) for v in names) if r.chain is not None else ''
            f.write(f'R {r.rid} {rank[r.rid]} {r.st} {r.face} {int(r.Lend == BLANK)} {int(r.Rend == BLANK)} {r.nst} {r.nface} '
                    f'{int(r.chain is not None)} {len(names)} {r.level}\n')
            f.write(pat(r.Lp) + '\n' + pat(r.Rp) + '\n' + outs(r.Lo) + '\n' + outs(r.Ro) + '\n')
            f.write((ch or '-') + '\n')
            f.write(f'{D} {len(terms)} ' + ' '.join(terms) + '\n')

def learn_from_dumps(book, path):
    """dump lines from rsim.c: step state face n_single  nL (t c)*  Lend  nR (t c)*  Rend   (runs listed top first)"""
    new = []
    for line in open(path):
        x = line.split()
        if not x or x[0] != 'D': continue
        step, st, face, n = x[1], int(x[2]), int(x[3]), int(x[4])
        p = 5
        def side(p, name):
            k = int(x[p]); p += 1; runs = []
            for i in range(k): runs.append(('ZOT'[int(x[p])], int(x[p + 1]))); p += 2
            end = BLANK if x[p] == 'B' else UNK; p += 1
            out = [end]; conc = {}
            for i, (t, c) in enumerate(reversed(runs)):
                v = f'{name}{k - 1 - i}'; out.append((t, v)); conc[v] = c
            return p, out, conc
        p, L0, cl = side(p, 'l'); p, R0, cr = side(p, 'r')
        conc = dict(cl); conc.update(cr)
        PROOF['start'] = None; PROOF['time'] = 0.0
        mr = prove(book, (L0, R0, conc), st, face, len(book.rules) + 1, seq=(0,) * n)
        if mr is not None and not any(o.fmt() == mr.fmt() for o in book.rules):
            mr.kind = 'piece'; book.add(mr); new.append((step, mr))
    return new

if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--tm', default='1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC')
    ap.add_argument('--seconds', type=float, default=60)
    ap.add_argument('--maxsteps', type=int, default=0)
    ap.add_argument('--check', type=int, default=0)
    ap.add_argument('--progress', type=float, default=30)
    ap.add_argument('--quiet', action='store_true', help='do not print each piece rule')
    ap.add_argument('--no-macros', dest='macros', action='store_false')
    ap.add_argument('--save', help='pickle the rule book at the end')
    ap.add_argument('--export', help='write the rules for rsim.c at the end')
    ap.add_argument('--load', help='load a pickled rule book')
    ap.add_argument('--learn', help='prove piece rules from an rsim.c dump file (with --load), then save/export')
    a = ap.parse_args()
    import pickle
    if a.learn:
        book = pickle.load(open(a.load, 'rb')); book.TM = parse_tm(a.tm)
        new = learn_from_dumps(book, a.learn)
        for step, r in new: print(f'step {step}: new piece rule #{r.rid}: {r.fmt()}')
        print(f'{len(new)} new rules, {len(book.rules)} in all')
        if a.save: pickle.dump(book, open(a.save, 'wb'))
        if a.export: export_rules(book, a.export)
    else:
        book = run(a)
        if a.save: pickle.dump(book, open(a.save, 'wb'))
        if a.export: export_rules(book, a.export)
