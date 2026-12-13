#!/usr/bin/env python3
"""transitions.py DUMPS -- prove every transition between phases (trdump.c output) with blocksym.py and
group the proved rules: the untouched far parts of both sides are cut off, variables renamed."""
import sys, collections, importlib.util, time, pickle
spec = importlib.util.spec_from_file_location('bs', __file__.replace('transitions.py', 'blocksym.py'))
bs = importlib.util.module_from_spec(spec); spec.loader.exec_module(bs)
Lin = bs.Lin

def count_str(c, ren):
    c = bs.L_(c)
    parts = []
    for v, x in sorted(c.a.items(), key=lambda kv: ren.setdefault(kv[0], f'v{len(ren)}')):
        parts.append((f'{x}*' if x != 1 else '') + ren.setdefault(v, f'v{len(ren)}'))
    if c.c or not parts: parts.append(str(c.c))
    return '+'.join(parts)

def signature(r):
    Ls, Le, Rs, Re = r['start']
    mins, mods, fixed = r['mins'], r['mods'], r['fixed']; end = r['end']
    def inst(blocks):
        return [(w, fixed[v] if v in fixed else Lin(mins[v] + mods[v][1], {v: mods[v][0]})) for w, v in blocks]
    sides = []
    for start_blocks, endside, e0 in ((inst(Ls), end.L.b, Le), (inst(Rs), end.R.b, Re)):
        a, b = list(start_blocks), list(endside)
        # cut the common far part
        while a and b and a[-1][0] == b[-1][0] and str(a[-1][1]) == str(b[-1][1]): a.pop(); b.pop()
        sides.append((a, b, e0 if not a or len(a) == len(start_blocks) else 'U'))
    ren = {}
    def fmt_side(blocks):
        return ' '.join(f'({w})^{count_str(n, ren)}' if len(w) > 1 else f'{w}^{count_str(n, ren)}' for w, n in blocks)
    st = 'ABCDEF'[r['st0']]
    lhs = f"[{fmt_side(sides[0][0])}] {st}> [{fmt_side(sides[1][0])}]"
    conds = []
    for v in ren:
        if v in mods and mods[v][0] > 1: conds.append(f"{ren[v]}: count = {mins[v] + mods[v][1]} mod {mods[v][0]}")
    rhs = f"[{fmt_side(sides[0][1])}] {'ABCDEF'[end.st]}{'>' if end.face == 1 else '<'} [{fmt_side(sides[1][1])}]"
    steps = str(end.steps.subst({}))
    for v, nm in ren.items(): steps = steps.replace(v, nm)
    return f"{lhs}  ->  {rhs}   steps {steps}" + (f"   ({'; '.join(conds)})" if conds else '')

if __name__ == '__main__':
    lines = open(sys.argv[1]).readlines()
    groups = collections.defaultdict(list); fails = collections.Counter(); t0 = time.time()
    for i, line in enumerate(lines):
        r = bs.prove_transition(line)
        if 'fail' in r: fails[r['fail']] += 1; continue
        groups[signature(r)].append(r['step'])
        if i % 500 == 0: print(f'  {i} / {len(lines)}, {time.time() - t0:.0f} s, {len(groups)} rules', flush=True)
    print(f'{sum(len(v) for v in groups.values())} transitions proved, {sum(fails.values())} failed {dict(fails)}; {len(groups)} different rules')
    for sig, steps in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        print(f'{len(steps):5d}x  first at step {min(steps):,}:  {sig}')
