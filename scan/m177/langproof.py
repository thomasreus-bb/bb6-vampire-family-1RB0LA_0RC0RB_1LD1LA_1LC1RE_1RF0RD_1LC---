#!/usr/bin/env python3
"""langproof.py -- closure check for no. 177 with a global description of the tape (instead of n-grams).

The far parts of the tape (beyond the windows next to the head) must belong to two fixed languages, read
outward from the head:
  left:   (A | B)* END     A = 0^even (10) 1 0 (10) 1^even,  B = 0 (10) 1^odd
          (on the tape, left to right: A = 1^even (10) 0 1 (10) 0^even, B = 1^odd (10) 0)
  right:  (S_1 | ... | S_k)* T END   S_i = the frozen piece shapes seen in the real run (counts > K replaced
          by their parity), T = the fixed tail at the right end of the tape.
An abstract configuration is: state, direction, the two windows (runs, counts exact or classes as in
absproof.py) and for each side the automaton state of the far part (or END inside the window).
Rules are applied as in absproof.py.  When a rule needs more runs, the window is extended along the
automaton.  When a window grows beyond D runs, its deepest runs move into the far part: there must be an
automaton state that reads them and then continues in the old state -- if not, the description is not
closed (a "violation", reported with an example).
No halting transition and no violation in the closure => the machine never halts (given correct rules and
code).

usage: langproof.py RULES.pkl RIGHTLANG.pkl [--DL 14] [--DR 24] [--seconds S]
"""
import sys, pickle, argparse, time, collections, importlib.util
spec = importlib.util.spec_from_file_location('ap', __file__.replace('langproof.py', 'absproof.py'))
ap = importlib.util.module_from_spec(spec); spec.loader.exec_module(ap)
import __main__
for _n in dir(ap.rs):
    if not _n.startswith('__'): setattr(__main__, _n, getattr(ap.rs, _n))
END = ap.END; isA = ap.isA

# ---------------------------------------------------------------- labels and automata
# a label is (t, spec): spec = int (exact count) or ('P', p, lb): all counts >= lb with parity p
def fits(c, spec):
    """-> True (all values of count c fit), False (none), or a list of split options of c"""
    if isinstance(spec, int):
        if not isA(c): return c == spec
        _, lb, m, r = c
        if lb > spec or (spec - r) % m: return False
        return ap.split_at(c, spec + 1)
    _, p, lb0 = spec
    if not isA(c): return c >= lb0 and c % 2 == p
    _, lb, m, r = c
    if m % 2 == 0:
        if r % 2 != p: return False
        if lb >= lb0: return True
        return ap.split_at(c, lb0)
    return ap.split_mod(c, 2)
def label_count(spec):
    if isinstance(spec, int): return spec
    _, p, lb0 = spec
    return ap.canon(lb0, 2, p)

class Auto:
    """words over labels; states: (word index, position) and 'root'; reading outward from the head"""
    def __init__(self, words, final_word=None):
        self.words = words; self.final = final_word      # final word: after it comes END
        self.delta = collections.defaultdict(list)       # state -> [(label, next state or END)]
        allw = list(enumerate(words)) + ([('F', final_word)] if final_word is not None else [])
        for wi, w in allw:
            for i, lab in enumerate(w):
                src = 'root' if i == 0 else (wi, i)
                if i == len(w) - 1: dst = END if wi == 'F' else 'root'
                else: dst = (wi, i + 1)
                self.delta[src].append((lab, dst))
        self.root_end = final_word is None              # END directly at the root (left side)
        self.rev = collections.defaultdict(list)
        for s, lst in self.delta.items():
            for lab, d in lst:
                if d != END: self.rev[d].append((lab, s))

P0 = lambda lb=1: ('P', 0, lb); P1 = lambda lb=1: ('P', 1, lb)
LEFT = Auto([[(0, P0(2)), (2, 1), (1, 1), (0, 1), (2, 1), (1, P0(2))],
             [(0, 1), (2, 1), (1, P1(1))]])

def right_auto(fn, K):
    d = pickle.load(open(fn, 'rb'))
    def conv(w): return [(t, c if not isinstance(c, tuple) else ('P', c[1], K + 1)) for t, c in w]
    return Auto([conv(w) for w in d['shapes']], conv(d['tails'][0]))

# ---------------------------------------------------------------- main
def main():
    a = argparse.ArgumentParser()
    a.add_argument('rules'); a.add_argument('rightlang'); a.add_argument('--DL', type=int, default=14)
    a.add_argument('--DR', type=int, default=24); a.add_argument('--seconds', type=float, default=1800)
    a.add_argument('--maxconf', type=int, default=3000000)
    args = a.parse_args()
    book = pickle.load(open(args.rules, 'rb'))
    order = sorted(book.rules, key=lambda r: (r.chain is None, -r.level, -r.rid))
    ap.K = max((sp[1] if sp[0] == 'eq' else sp[2] + sp[4]) for r in book.rules for _, sp in r.Lp + r.Rp)
    ap.MOD = 2
    RIGHT = right_auto(args.rightlang, ap.K)
    AUT = {0: LEFT, 1: RIGHT}
    cands = collections.defaultdict(list)
    for r in order: cands[(r.st, r.face)].append(r)
    Lend = {r.rid: r.Lend == ap.rs.BLANK for r in order}; Rend = {r.rid: r.Rend == ap.rs.BLANK for r in order}
    D = {0: args.DL, 1: args.DR}
    print(f'{len(order)} rules, K = {ap.K}; right language: {len(RIGHT.words)} piece shapes + tail; windows L {D[0]} / R {D[1]}', flush=True)
    violations = collections.Counter(); vex = {}

    def extend1(w, q, side):
        """one more run from the far part: list of (window, q)"""
        if w and w[-1] == END: return []
        A = AUT[side]; out = []
        if q == 'root' and A.root_end: out.append((w + [END], None))
        for (t, spec), q2 in A.delta[q]:
            if w and w[-1] != END and w[-1][0] == t: continue          # adjacent runs of one kind would be one run
            nw = w + [(t, label_count(spec))]
            if q2 == END: nw = nw + [END]; q2 = None
            out.append((nw, q2))
        return out

    def shrink(w, q, side, info):
        """move the deepest runs beyond D into the far part: list of (window, q)"""
        if w and w[-1] == END:
            if len(w) - 1 <= D[side]: return [(w, None)]
            # the window holds the end: the far part becomes the tail of the tape -> must be read by the automaton
            runs = w[:-1]; keep, drop = runs[:D[side]], runs[D[side]:]
            states = [s for s in final_states(side)]
        else:
            if len(w) <= D[side]: return [(w, q)]
            keep, drop = w[:D[side]], w[D[side]:]
            states = [q]
        A = AUT[side]
        # read the dropped runs backwards: deepest first
        todo = [(len(drop) - 1, s, keep, drop) for s in states]; out = []
        while todo:
            i, s, kp, dr = todo.pop()
            if i < 0: out.append((kp, s)); continue
            t, c = dr[i]; found = False
            for (lt, spec), s0 in A.rev[s]:
                if lt != t: continue
                f = fits(c, spec)
                if f is True: todo.append((i - 1, s0, kp, dr)); found = True
                elif f is False: continue
                else:
                    for o in f:
                        d2 = list(dr); d2[i] = (t, o); todo.append((i, s, kp, d2))
                    found = True; break
            if not found:
                key = (side, i == 0 and (kp[-1][0] if kp else None), t, str(c), str(s)[:20])
                violations[key] += 1; vex.setdefault(key, info)
        return out

    def final_states(side):
        A = AUT[side]
        if A.root_end: return ['root']
        return [s for s, lst in A.delta.items() for lab, d in lst if d == END][:0] or ['__end']

    # the right automaton: a window that holds the END can only be dropped if the dropped runs are the tail;
    # handle by giving '__end' the reverse edges of the tail's last label
    RIGHT.rev['__end'] = [(lab, s) for s, lst in RIGHT.delta.items() for lab, d in lst if d == END]

    start = (0, 1, (END,), None, (END,), None)
    seen = set(); parent = {start: None}; todo = [start]; t0 = time.time(); nsingle = 0; halted = None
    lastp = time.time(); used = collections.Counter()
    while todo and not halted:
        cfg = todo.pop()
        if cfg in seen: continue
        seen.add(cfg)
        if time.time() - lastp > 60:
            lastp = time.time()
            print(f'  ... {len(seen):,} configurations, {len(todo):,} waiting, {sum(violations.values())} violations, {time.time() - t0:.0f} s', flush=True)
        if len(seen) > args.maxconf or time.time() - t0 > args.seconds:
            print(f'stopped: {len(seen):,} configurations'); break
        st, face, Lw, Lq, Rw, Rq = cfg
        cl = cands[(st, face)]
        work = [(list(Lw), Lq, list(Rw), Rq, 0)]
        while work and not halted:
            L, lq, R, rq, idx = work.pop()
            done = False
            while idx < len(cl):
                r = cl[idx]
                try:
                    eL = ap.match_side(L, r.Lp, Lend[r.rid], 0)
                    if eL is ap.NEED:
                        for L2, q2 in extend1(L, lq, 0): work.append((L2, q2, R, rq, idx))
                        done = True; break
                    if eL is None: idx += 1; continue
                    eR = ap.match_side(R, r.Rp, Rend[r.rid], 1)
                    if eR is ap.NEED:
                        for R2, q2 in extend1(R, rq, 1): work.append((L, lq, R2, q2, idx))
                        done = True; break
                    if eR is None: idx += 1; continue
                except ap.Split as s:
                    W = L if s.side == 0 else R
                    for o in s.options:
                        W2 = list(W); W2[s.pos] = (W[s.pos][0], o)
                        work.append((W2, lq, R, rq, idx) if s.side == 0 else (L, lq, W2, rq, idx))
                    done = True; break
                env = dict(eL); env.update(eR)
                for L2, R2 in ap.apply_abstract(r, L, R, env):
                    for L3, q3 in shrink(L2, lq, 0, f'rule #{r.rid}'):
                        for R3, q4 in shrink(R2, rq, 1, f'rule #{r.rid}'):
                            c2 = (r.nst, r.nface, tuple(L3), q3, tuple(R3), q4)
                            if c2 not in parent: parent[c2] = (cfg, f'rule #{r.rid}'); todo.append(c2)
                used[r.rid] += 1; done = True; break
            if done: continue
            src = R if face == 1 else L
            if not src:
                for w2, q2 in extend1(src, rq if face == 1 else lq, 1 if face == 1 else 0):
                    work.append((L, lq, w2, q2, len(cl)) if face == 1 else (w2, q2, R, rq, len(cl)))
                continue
            nsingle += 1
            res = ap.abstract_step(st, face, L, R)
            if res == 'HALT': halted = (cfg, L, R); break
            for s2, f2, L2, R2 in res:
                for L3, q3 in shrink(L2, lq, 0, 'single step'):
                    for R3, q4 in shrink(R2, rq, 1, 'single step'):
                        c2 = (s2, f2, tuple(L3), q3, tuple(R3), q4)
                        if c2 not in parent: parent[c2] = (cfg, 'single step'); todo.append(c2)
    print(f'{len(seen):,} abstract configurations, {nsingle:,} single-step expansions, {len(used)} rules used, '
          f'{sum(violations.values())} violations ({len(violations)} kinds), {time.time() - t0:.0f} s')
    if violations:
        print('violations (side, -, kind, count, automaton state) and an example of where:')
        for k, c in violations.most_common(12): print('  ', c, k, vex[k])
    if halted:
        cfg, L, R = halted
        print('HALT reached at', ap.fmt(cfg[0], cfg[1], L, R))
        path = []; c = cfg
        while c is not None and len(path) < 30:
            p = parent.get(c); path.append((c, p[1] if p else 'start')); c = p[0] if p else None
        for c, how in reversed(path): print('   ', how, '->', ap.fmt(c[0], c[1], c[2], c[4]), ' far', c[3], c[5])
    elif not violations and not todo:
        print('CLOSED: no halting transition and no violation.')

if __name__ == '__main__':
    main()
