#!/usr/bin/env python3
"""segments.py DUMPS -- split every proved transition (blocksym.py) at the checkpoints K (state D facing left,
next to it 0^a with a >= 2 and then a block of 1s, i.e. the head arrives at a wall) and group the pieces as
local rules: counts of the start are renamed u0, u1, ...; counts of the end are written in terms of them;
untouched far blocks are cut off."""
import sys, collections, importlib.util, time
spec = importlib.util.spec_from_file_location('bs', __file__.replace('segments.py', 'blocksym.py'))
bs = importlib.util.module_from_spec(spec); spec.loader.exec_module(bs)
Lin = bs.Lin
CUTSTEPS = []

def is_K(cfg):
    L = cfg.L.b
    if cfg.st != 3 or cfg.face != -1 or len(L) < 2: return False
    w0, n0 = L[0]; w1, n1 = L[1]
    if w0 != '0' or w1 != '1': return False
    return not (isinstance(n0, int) and n0 < 2)

def snap(cfg):
    s = (list(cfg.L.b), cfg.L.end, list(cfg.R.b), cfg.R.end, cfg.st, cfg.face, cfg.steps, cfg.L.minlen, cfg.R.minlen)
    cfg.L.minlen = len(cfg.L.b); cfg.R.minlen = len(cfg.R.b)      # the next piece starts here
    return s

def express(c, table):
    """write count c in terms of the start counts (table: str(expr) -> name), as name + const if possible"""
    c = bs.L_(c)
    if c.isconst(): return str(c.c)
    for key, (expr, nm) in table.items():
        d = c + expr.scale(-1)
        if d.isconst(): return nm + (f'{d.c:+d}' if d.c else '')
        for k in (2, 3):
            d2 = c + expr.scale(-k)
            if d2.isconst(): return f'{k}{nm}' + (f'{d2.c:+d}' if d2.c else '')
    return '?' + str(c)

def piece_sig(a, b):
    La, Lea, Ra, Rea, sta, fa, stepsa, _, _ = a
    Lb, Leb, Rb, Reb, stb, fb, stepsb, mL, mR = b      # mL, mR: smallest number of blocks during the piece
    out = []
    table = {}
    def name_start(blocks):
        s = []
        for w, n in blocks:
            if isinstance(n, int) and n <= 3: s.append(f'{w}^{n}' if len(w) == 1 else f'({w})^{n}')
            else:
                key = str(n)
                if key not in table: table[key] = (bs.L_(n), f'u{len(table)}')
                nm = table[key][1]; s.append(f'{w}^{nm}' if len(w) == 1 else f'({w})^{nm}')
        return s
    sides = []
    for A, B, m in ((La, Lb, mL), (Ra, Rb, mR)):
        A, B = list(A), list(B)
        keep = max(0, m - 1)               # the far blocks that were never touched
        for _ in range(keep):
            assert A[-1][0] == B[-1][0] and str(A[-1][1]) == str(B[-1][1]), (A[-1], B[-1])
            A.pop(); B.pop()
        sides.append((A, B))
    sl = name_start(sides[0][0]); sr = name_start(sides[1][0])
    def name_end(blocks):
        return [(f'{w}^' if len(w) == 1 else f'({w})^') + express(n, table) for w, n in blocks]
    el = name_end(sides[0][1]); er = name_end(sides[1][1])
    d = stepsb + stepsa.scale(-1)
    # steps in terms of start names (only for the linear part)
    dl = {}
    steps = str(d)
    h = lambda st, f: ('ABCDEF'[st] + '>') if f == 1 else ('<' + 'ABCDEF'[st])
    return f"[{' '.join(reversed(sl))}] {h(sta, fa)} [{' '.join(sr)}]  ->  [{' '.join(reversed(el))}] {h(stb, fb)} [{' '.join(er)}]"

def pieces(line):
    r = bs.prove_transition(line)
    if 'fail' in r: return None, r['fail']
    step, target, st, (Lb, Le), (Rb, Re) = bs.parse_dump(line)
    Ls, Le_, Rs_, Re_ = r['start']; mins, mods, fixed, conc = r['mins'], r['mods'], r['fixed'], r['conc']
    inst = lambda blocks: [(w, fixed[v] if v in fixed else Lin(mins[v] + mods[v][1], {v: mods[v][0]})) for w, v in blocks]
    env = {v: (conc[v] - mins[v] - mods[v][1]) // mods[v][0] for v in conc if v not in fixed}
    cfg = bs.Cfg(bs.Side(inst(Ls), Le_), bs.Side(inst(Rs_), Re_), st, 1, bs.Poly())
    cuts = [snap(cfg)]; T = target - step
    while cfg.steps.ev(env) < T:
        save = (cfg.L.copy(), cfg.R.copy(), cfg.st, cfg.face, cfg.steps)
        if bs.try_cross(cfg):
            if cfg.steps.ev(env) > T:
                cfg.L, cfg.R, cfg.st, cfg.face, cfg.steps = save; bs.single_step(cfg)
        else: bs.single_step(cfg)
        if is_K(cfg) and cfg.steps.ev(env) < T: cuts.append(snap(cfg))
    cuts.append(snap(cfg))
    CUTSTEPS.append([step + c[6].ev(env) for c in cuts])
    return [piece_sig(a, b) for a, b in zip(cuts, cuts[1:])], None

if __name__ == '__main__':
    groups = collections.defaultdict(list); fails = collections.Counter(); npieces = collections.Counter()
    t0 = time.time()
    lines = open(sys.argv[1]).readlines()
    for i, line in enumerate(lines):
        ps, f = pieces(line)
        if f: fails[f] += 1; continue
        npieces[len(ps)] += 1
        for s in ps: groups[s].append(int(line.split()[1]))
    if len(sys.argv) > 2:
        with open(sys.argv[2], 'w') as f:
            for cs in CUTSTEPS:
                for a, b in zip(cs, cs[1:]): f.write(f'{a} {b}\n')
    print(f'{len(lines)} transitions, failed {dict(fails)}; pieces per transition {dict(sorted(npieces.items()))}; {len(groups)} different pieces, {time.time() - t0:.0f} s')
    for s, st in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        print(f'{len(st):6d}x first at {min(st):,}: {s}')
