# No. 177: `1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC` (bbchallenge id 154944)

Analysis of 12 Dec 2026.

## External work

fractal-geometry-explorer, busy-beaver-explorer, folder
[`holdouts/1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC`](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC)
(last change commit a567379, PR #903, 11 Dec 2026). Nothing on this machine or its sister no. 115 in busycoq (BB6 branch and PRs up to #170).

- **Units.** The tape is a row of units `U x y w = (10)^x 00 (10)^y 110 0 1^w 0`.
- **Phase.** With blank cells to its left a unit cycles: `0^6 A>0 U x (y+1) w -> A>0 U (x+3) y (w+2)` in 8x+4y+30 steps
  (one pair out of y, three pairs into x, two 1s into w, six blank cells used). Against a wall of 1s a slower cycle
  takes two 1s of the wall: `1 1 <A U (x+1) (y+1) w -> <A U (x+2) y (w+2)`.
- **Turn.** When y = 0: `0^9 A>0 U x 0 w -> 1^(2x+10) <A 1 0 1^(w+4) 0`: x becomes a wall of 1s, the w-block
  becomes the blank cells (gap) of the next unit to the right, which runs its own phase: nested levels.
- **Return.** When the gap is used up: `0^4 A>0 (10)^(x+1) 11 000 -> A>0 U 1 x 2`, a new unit whose y is the old x.
- **Main phases** at the left end (`P 1 y w`): y = 4, 14, 46, 142, 430, ..., y -> 3y+4, **except from no. 17 to 18**
  (488,413,207 = 3·229,582,510 + 4 − 200,334,327: the unit of level 1 went on 200,334,327 times against the wall of
  level 0 with the slower cycle). So y -> 3y+4 is not a law.
- **Table of 134 meeting rules** (one per kind of left turn), each proved in Lean for all sizes and any tape around
  (`meet_000` ... `meet_133`); every one of the 35.6 million left turns up to 5.1·10^36 steps is an instance of a rule
  or of a proved phase jump. Not known to be complete: new rules appeared at 1.3·10^14, 1.2·10^18 and 8.1·10^32 steps.
- **Lean (kernel):** cycle and phase at any depth, turn, return, `phase_gap`, `phase_ones`, `main_to_turn`,
  `main_from_ret`; reachability of the first three main phases (native_decide).
- **Run:** exact run-length simulator `c/macro.c`: no halt to 5.1·10^36 steps (37 main phases; 64-bit counters are the limit).
- **Closure attempts** (abstract runs, n-grams up to 8, lengths mod 6/12): either reach spurious halting frames or do
  not close; a closing language must describe the levels (walls with gaps, frozen units with joints).
- **Halting:** the only missing transition is F0; F is entered only from E1, E only from D0. A halt is a left sweep
  (C keeps a cell, D turns a 1 into 0, alternately) that finds `0 1 0` just left of a cell C passed, e.g. a sweep
  arriving in C on the right end of `(10)^2 1^m` with m odd (m even passes): a question of parities at the joints.
- **Sister:** no. 115 (`1RB1LE_0RC1RC_0RD0RB_1RE0RF_1LA0LE_---1RB`) is this table mirrored, started in state B;
  a different run (no common configuration in the first 10^7 steps), its own halting question.

## Own check

`phases.c`: plain simulation, prints every main-phase start `P 1 y w` (state A, blank to the left,
`10 00 (10)^y 110 0 1^w 0` to the right). `phases_2e10.txt`: 2·10^10 steps, no halt, main phases at steps
173, 1,225, 5,625, 42,717, 372,173, 3,254,457, 29,227,657, 261,912,685, 2,345,451,753 with
y = 4, 14, 46, 142, 430, 1294, 3886, 11662, 34990 (y -> 3y+4 from the second on, as the explorer says; an extra
start y = 0 at step 21 before them). Each main phase takes about 9 times as long as the one before (y triples,
the time grows like y²). w alternates between 2 and 3 from phase 430 on.

## Relation to the proof method of nos. 120/125/134/137

Macro layer: present (134 proved meeting rules plus the phase rules). Invariant layer: the number of levels grows
without bound and the table of meeting rules is not known to be closed; the 17 -> 18 exception shows that the
main-phase recursion is not a fixed rule, so a fixed-tier invariant like InvM5 does not fit.

## Right-end growth (fast simulator)

`rg177.c`: run-length simulator with the shift rules and the Lean-proved phase jumps, steps counted exactly in
256 bits; it lists every growth of the tape on the right (`--check N` compares the first N growths with a plain
simulation, `--lockstep S` compares the whole tape after every macro move up to step S; both pass for 19 growths
and 328,421 steps). `rg177_30min.txt`: a run of 26 minutes (stopped when the run stack reached 3·10^8 runs,
about 5 GB): **19 growths on the right, all by step 39,171; after that the right end stays 19 cells right of the
start cell up to 2.67·10^43 steps**. The tape grows only to the left (the units grow leftwards).
`rightgrow.c` / `rightgrow_first10.txt`: the same list from the plain simulator (first 10).

## Does the right end ever grow again? (attempt, 12 Dec 2026)

`rg177 --reach SECONDS` prints, at every main-phase start, the largest head position reached since the previous
main-phase start (`reach_mainphases.txt`, 42 main phases, 60 s, up to 3.0·10^41 steps). Positions are counted
from the start cell; the right end is cell 19.

- After step 40,625 the head never goes right of cell −35 (plain simulation to 3·10^9 steps, then the list).
- The reach of each trip is **strictly decreasing from main phase 5 on**: −53, −63, −99, −449, −2,279, ...,
  −4.47·10^18 (trip 41 to 42). It stays at about 0.7–2.4 % of the distance from the start cell to the left end,
  so it moves left about 3 times per main phase, but not evenly: the smallest ratio of two consecutive reaches
  is 1.024 (trips 19→20 and 20→21: −1.103·10^9, −1.130·10^9), the largest 46.
- So "the right end never grows" is the statement "every trip turns back before the previous one did". A trip
  goes one level deeper only when the unit of the level before it reaches y = 0 inside its gap; the depth of a
  trip is a question about the y values and gaps of all levels, i.e. the same nested dynamics whose table of
  meeting rules is not known to be closed. **Not proved.** The thin margin (1.024) shows that a simple
  size argument (e.g. "the reach shrinks by a fixed factor") is not true.

## Zooms of the turns (`sections/`)

`sections/section1..9.png`: space-time zooms (time downwards) of the first 9 turns of the main unit, at steps
739, 4,971, 38,363, 334,463, 2,989,231, 26,782,043, 240,898,155, 2,166,713,871, 19,487,962,571 (ratio ≈ 8.994);
cells from a little left of the erased block to the right end, steps from just before the erase to 12 % later.
From section 6 on each section looks like a reduced copy of the whole diagram. Made with `sections/zoom.c`
(input: step and erased cells) and `sections/render.py`.

## Turn rule T (12 Dec 2026)

    0^4 E> 00 (10)^n 100100 1^w 0   ->   1^(2n+7) 00 11 0^(w+1) A> 0      in 6n + w + 34 steps

for all n >= 0, w >= 0, whatever stands left of the 0^4 and right of the last 0 (the head stays inside).
It is the turn of a unit whose y has run out: (10)^n becomes the wall 1^(2n+7), the block 1^w is erased and
becomes the gap of the next unit. Composition of four parts, each fixed steps or a shift rule:
(1) A runs right, `A> 0 (10)^n -> 1^2n A> 0`, and B turns at the `00`; (2) C/D run left, `1^2k <C -> <C (01)^k`
alternating, and use two of the four 0s; (3) A runs right again over the new `(10)`s and makes the border `00 11`;
(4) `A> 1^w -> 0^w A>` erases the block (the white gap in the diagrams). Checked for all n, w < 60 by direct
simulation, and `turn_check.c` finds 87 occurrences in the run from blank tape up to 2·10^10 steps, all
following the rule exactly. Examples in section 3: the gap at step 38,363 (occurrence at step 37,490, n = 140,
w = 96) and the turn of the level-1 unit at step 40,416 (n = 23, w = 18). The explorer's Lean turn
`0^9 A>0 U x 0 w -> 1^(2x+10) <A 1 0 1^(w+4) 0` describes the same event cut at another moment.
A single rule like this is provable; the open part is that the set of rules (cycle/phase, turn, return,
meeting rules) is not known to cover every configuration reached from blank tape.

## Rule-learning simulator (`rulesim.py`, 12 Dec 2026)

A simulator that starts with nothing but the machine table and works only with rules it has proved itself
(details in the file header):
- **loop rules**: when the shape of the tape near the head (state, direction, kinds of the 10 nearest runs on
  each side, count 1 or larger) comes back, the window is run symbolically with the counts as variables
  (count = min + res + mod·v; minimums and residues are refined until every decision is forced). If the
  counts change by constants it is a **chain rule**, applied as often as possible at once with the steps
  summed in closed form;
- **macro rules**: a run of single machine steps between two rule applications seen twice in the same
  setting, or a sequence of 2–8 rule applications seen 3 times, is composed symbolically into one rule.
Each new rule is printed with the steps simulated so far. `--check N` compares the whole tape with a plain
simulation after every action up to N steps (passes for 2·10^6 steps).

`rulesim_10min.txt` (10 minutes): 1.9·10^25 steps, 29 rules. The rules it found by itself include the three
shift rules (`A> 0 (10)^n`, `1^2n <D`, `A> 1^n`) and the three phase rules of the units that the explorer
proved in Lean: the phase at the left end (#6), the phase in a gap of 0s (#11, six 0s per cycle, = phase_gap)
and the phase against a wall of 1s (#14, two 1s per cycle, = phase_ones); the last loop rule was found at step
335,019, the last macro rule at 3.0·10^21, none in the remaining 4 orders of magnitude. But 92 % of the
actions are still single machine steps in short pieces (6–76 steps) between the rules: these are the
meetings of units, which come in too many different settings for the simple macro learning (the explorer
needed 134 meeting rules); a rule set that covers everything is still not reached.

### Version 2: piece rules grouped by their sequence of states

Pieces of single machine steps between two rule applications are now filed under their sequence of states.
Whenever a piece was not covered by a rule, it is proved as a rule from the place where it happened, with
**all** counts in a window of 40 runs as variables; the proof keeps a count fixed only where the piece really
depends on it (minimum, residue, or exact value). Proofs get at most 30 % of the running time.

`rulesim_v2_10min.txt` (10 minutes, 1.5·10^27 steps, 187 rules: 6 loop rules, 66 piece rules, 115 macro rules):
- **all 1,639 single machine steps of the whole run happen at the beginning; the last piece rule was found
  at step 2.5·10^8; from there to 1.5·10^27 every action is one of the proved rules** (no single machine step
  and no new piece rule needed);
- the loop rules: the three shift rules, the phase at the left end (step 43,313), the phase in a gap of 0s
  (2,990,228) and the phase against a wall of 1s (1.05·10^16; before that the wall cycles were done by piece
  and macro rules); macro rules (accelerations made of known rules) were added up to 2.1·10^24.
- So about 70 proved rules (6 loop + 66 piece rules) carried the run over 19 orders of magnitude. This is
  evidence, not a proof, that the rule set is closed: a proof would have to show that every configuration
  reached is matched by one of them (the explorer saw new kinds of meetings at 1.3·10^14, 1.2·10^18 and
  8.1·10^32 steps; ours covers the first two without new piece rules, the last one is beyond this run).

### C version (`rsim.c`)

`rulesim.py` learns and proves the rules (Python); `--save BOOK --export RULES` writes them, `rsim.c` applies
them on the run-length tape (counts 128 bits, steps exact in 1024 bits), always the best-ranked matching rule
as in Python. Where no rule matches it makes single machine steps and writes the place to a dump file;
`rulesim.py --load BOOK --learn DUMP --save BOOK --export RULES` proves piece rules from the dumps.
Check: after 1.5 million actions (2.09·10^24 steps) step count, state, number of runs and a fingerprint of
the whole tape agree exactly with the Python version (`RSIM_ACTIONS=1500000 rsim rules_v2.txt 100`).

    gcc -O3 -march=native -o rsim rsim.c
    ./rsim rules_v2.txt 900 dump.txt          # rules_v2.txt: 192 rules from a 3-minute Python run (rules_v2.pkl)

`rsim_15min.txt` (15 minutes, stopped by the time limit; 1.5·10^8 runs on the tape, about 2.6 GB):
**3.03·10^41 steps, 1.46·10^9 rule applications, and only 62 single machine steps, all in two pieces at
steps 102 and 39,158** (the first steps of the Python run, before the rules existed; `--learn` turns them into
rules #193/#194). From step 39,158 to 3.03·10^41 every step was one of the proved rules; 81 of the 192 rules
were used. No new rule was needed beyond 8.1·10^32, where the explorer still found a new kind of meeting.
This is strong evidence that the learned rule set is closed for the run from blank tape; it is not a proof
(that would need a description of all configurations reached and a check that each one is matched).

## Closure attempt (`absproof.py`, 12 Dec 2026)

Goal: show that the proved rules cover every configuration reached from blank tape (then the machine never
halts). Method: an abstract closure at the level of rules. Abstract configuration = state, direction, the
runs nearest the head; counts exact up to K = 32 (the largest threshold in any rule) or a class
"≥ lb, ≡ r mod m" (m | 12), split only when a rule needs it; runs that drop out of the window are
remembered through n-grams of runs and restored in every way the n-grams allow. The best-ranked matching
rule is applied as in rsim.c, single machine steps where no rule matches; a closure without the halting
transition would be a proof (given correct rules and code).

Result so far: **no proof**. With parities only and with residues mod 12, n = 2 … 9, the abstraction reaches
the halting transition (`0 <F 0^4 …`) after 1,000–85,000 abstract configurations (n = 3 with mod 12 did not
finish in 250 s). The paths look spurious: when the window is restored from n-grams, a wall `1^k` is combined
with a gap of the wrong size, and the following sweep then leaves exactly four 0s in front of F. In the real
run these lengths are linked arithmetically over several runs (gap ↔ block of the unit that made it ↔ wall),
which an n-gram abstraction with independent counts cannot express. Next step would be a relational
abstraction: describe the tape as units with parameters and carry the invariant relations between them
(to be found from the theory of the turn/return/meeting rules or mined from rsim runs and then proved).

## Relations in the real run (12 Dec 2026)

`rsim.c` can now write snapshots of the whole tape (`RSIM_SNAP=a1,a2,... RSIM_SNAPBASE=prefix`, action numbers)
and the variable values of every rule application (`RSIM_ENVLOG=file`, first 20,000 uses per rule).
Run with `rules_v3` (194 rules): 3.8·10^39 steps in 400 s, no single machine step at all.

- **Shape of the tape** (snapshots at 1.2·10^29 and 5.7·10^35 steps, `tape_roles.py`, `tape_roles_out.txt`):
  left of the head a short active part: walls and gaps alternating, `1^W (10) 0 1 (10) 0^G`, with
  W, G huge (up to 10^18) and all even, sometimes `1^W (10) 0 1^W'` with W' odd; near the head the units
  `(10)^x 00 (10)^y 110 0 1^w`. **Right of the head (10.5 million runs at 5.7·10^35) the tape consists of
  only 78 different frozen pieces**, each repeated many times, e.g. `(10)^61 00 (10)^118 110 0 1^44`
  27,136 times, `(10)^511 00 (10)^674 110 0 1^344` 5,711 times: units that froze long ago and are copied
  as the counter goes on.
- **Relations between the counts a rule sees** (`relations.py`, `relations_out.txt`): many counts have a
  fixed parity (walls before `(10) 0 1 (10)` even, others odd), several are fixed mod 3 (e.g. always
  ≡ 2 mod 3); exact linear relations only in rare rules (e.g. #63/#65: l2 = 3·r4 − 4, the y → 3y + 4 of the
  main phases). Among the frequent rules no relation between two counts mod 12 holds in all uses.

Consequence for the closure proof: the far right part is a sequence over a finite set of frozen pieces, which
suggests describing the tape with these pieces as single symbols (n-grams over pieces instead of runs, exact
counts kept inside a piece); the spurious halts came from restoring forgotten tape run by run.

## Frozen pieces over time, and the closure check with real-run n-grams (12 Dec 2026)

- `pieces.py` on four snapshots (2.6·10^22, 1.2·10^29, 5.7·10^35, 4.2·10^38 steps): the right part (split after
  every long 1-block) has **38, 57, 78, 85 distinct pieces** (8 to 22 new ones each time; the largest count
  in a piece grows from 2·10^9 to 2·10^16), so the exact pieces are not a finite set. With counts above 32
  replaced by their parity there are **27, 37, 42, 44 piece shapes** (11, 6, 3 new: the growth slows down);
  with residues mod 12: 36, 54, 73, 80. About 27 pieces occur only once (one per level).
- The left part follows a simple pattern in all snapshots: a sequence of the two words
  `1^even (10) 0 1 (10) 0^even` and `1^odd (10) 0` (counts huge).
- `build_grams.py` collects the n-grams (n ≤ 8) of the real run (windows of 40 runs every 997 actions up to
  5.7·10^35 steps, plus three full snapshots), and `absproof.py --grams` checks the closure against this
  fixed set instead of learning n-grams. Result (mod 2, n = 4, 6, 8): the abstraction still reaches the
  halting transition; the path combines n-grams that each occur in the real run into a left context that
  does not (e.g. `0 (10) 0 1^odd (10) 1^even` next to the head, then a sweep that leaves four 0s before F).
  Local windows, even with the real n-grams, are not enough; a proof needs a global description of the
  tape (the word pattern of the left part, the piece shapes of the right part, the units near the head) as
  the language whose closure is checked.

## Closure check with a global description of the tape (`langproof.py`, 12 Dec 2026)

Instead of n-grams the far parts must belong to two fixed languages, read outward from the head:
left `(A | B)* END` with A = `1^even (10) 0 1 (10) 0^even`, B = `1^odd (10) 0` (as on the tape); right
`(S_1 | … | S_47)* T END` with the 47 piece shapes of the snapshots (counts > 32 by parity, `rightlang.pkl`)
and the fixed tail T. Windows are extended along the automata; runs that leave a window must be read by the
automaton (else: violation).
Result: after 751 abstract configurations the halting transition is reached. Cause: the left language
allows the far part to be empty at any word boundary, so the abstraction lets the head run into the left
end of the tape too early (`| 1 (10) 0 1^2 <D …`, then a sweep that ends with `| <F 0^4`). In the real run
the number of words on the left (one per level) is tied to the levels on the right; a description that
forgets how many words there are cannot exclude this. Two early violations (the early right end of the tape
is not yet the tail T) also show that the tail must be described with its history.
Next step would be a description that couples the two sides (e.g. one word on the left per frozen level
on the right), i.e. a counter-like (non-regular) invariant, which is beyond this kind of finite automaton.

## Recursive view: phases f1 and f2 (13 Dec 2026)

The run alternates between two phases (Thomas Reus' idea): f1, the growth of the main unit at the left end,
and f2, everything else (turn, trips to the deeper levels, return), the recursive part.

Forms at the phase boundaries (`0^∞` = blank to the left, the head reads the 0 left of the unit, R = rest):
- start of f1: S(y, w, R) = `0^∞ A>0 10 00 (10)^y 110 0 1^w 0 R`, y ≥ 1;
- end of f1 = start of f2: E(x, w, R) = `0^∞ A>0 (10)^x 00 110 0 1^w 0 R`.

**Lemma f1.** For all y ≥ 1, w ≥ 0 and any R: S(y, w, R) → E(3y+1, w+2y, R) in exactly 14y² + 24y steps,
without halting, R unchanged.
Proof: the cycle rule `0^6 A>0 (10)^x 00 (10)^(z+1) 110 0 1^w 0 → A>0 (10)^(x+3) 00 (10)^z 110 0 1^(w+2) 0` in
8x + 4z + 30 steps (Lean `phase_gap` in the explorer's repo; found and proved symbolically by `rulesim.py` as a
chain rule) applies y times, the blank tape supplying the six cells each time; after j cycles the unit is
(1+3j, y−j, w+2j); steps Σ_{j<y} (8(1+3j) + 4(y−j−1) + 30) = 14y² + 24y. The head stays inside the unit and
the blank cells to its left, so R is unchanged; the cycle never uses the missing transition F0. ∎

**Hypothesis H (f2).** From every configuration E(x, w, R) that occurs, the machine reaches some
S(y', w', R') with y' ≥ 1 after finitely many steps, without halting.

**Theorem.** If H holds, the machine never halts.
Proof: the first 173 steps are checked directly and end in S(4, 2, R₀). Induction: S_k → E_k (lemma) →
S_{k+1} (H); every segment is finite and halt-free, every f1 segment takes ≥ 14y² > 0 steps, so the segments
cover every step number. ∎

So everything rests on H, and only on termination of f2 in the form S without halting (the value of y' is not
needed). Observed: y' = x + 3 = 3y + 4 (except 13 → 14 at the start, and main phase 17 → 18 according to the
explorer), w ∈ {2, 3}, f2 takes 8–15 % of the preceding f1. f2 starts with E(3y+1, w+2y, R), then the turn
(rule T): the block 1^(w+2y) becomes the gap in which the unit of the next level runs its own f1-like phase,
now in a finite gap instead of the blank tape; the recursion is whether this ends on every level.

`f1f2_check.c` / `f1f2_check_out.txt`: plain simulation to 3·10^9 steps; all 8 f1 phases confirm the step
count 14y² + 24y, x = 3y + 1 and w' = w + 2y exactly, and the lengths of the f2 phases.

### Phase tree over the whole run (`phasetree.c`, 13 Dec 2026)

`phasetree.c` lists every phase of a unit in a gap (cycle starts: state A, head on the 0 left of a unit
`(10)^x 00 (10)^y 110 0 1^w 0`, gap `0^g` to the left), `phasetree_stats.py` checks the rules
(`phases_3e10.txt`, `phasetree_stats_out.txt`; plain simulation to 3·10^10 steps, 130 s):
- 11 main phases (f1), 108 phases in gaps with at least one cycle (3,845 further events are the head passing
  a frozen unit without a cycle).
- **Corrected phase lemma:** a cycle needs at least 6 + 2 zeros; the number of cycles is
  **k = min(y, ⌊(g − 2)/6⌋)** (all 108 phases). So a used-up gap leaves **r ∈ {2, 4, 6}** zeros
  (16×, 12×, 22×), not always 4.
- Types: resumed unit → turn 21, new unit → turn 37, new unit → gap used up 50.
- **16-cell rule:** between two phases in the same gap (turn, everything below, return) the gap shrinks by
  exactly 16 cells in 86 of 90 cases (20 and 10 cells twice each, early, around step 3.4·10^5).
- **New unit after a return:** x = 1 always (except 2 early cases), w = 2 (mostly), 3 (8×) or 1 (2×); but
  y = x_old + 3 only in 8 of 90 cases; often x_old + 2 (16×) or x_old − 1 (9×), sometimes much less
  (x_old − 2886): below the turn a unit grows against the returned wall and eats part of it (the phase
  against a wall of 1s, two 1s per cycle). The new y therefore depends on the recursion below.
- **Where the exceptions are:** all exceptions to the 16-cell rule and to the form (1, ·, 2 or 3) up to
  3·10^10 steps come in two identical pairs, at steps 344,777 / 351,913 and 28,013,473 / 28,020,609, in the gap
  starting at cell −449 / −443, with units in the old small structure near the right end (cells −359 … −68).
  After the start of main phase 7 (step **29,227,657**, y = 3,886) the head never goes right of cell −449 again
  (`reach_mainphases.txt`; observed to 3·10^41 steps, not proved), and from there to 3·10^10 there is no
  exception at all; the main phases also follow y' = 3y + 4 exactly from there (3886 → 11662 → 34990 → 104974
  → 314926). (The explorer's exception from main phase 17 to 18 lies far beyond, around 10^19 steps.)

## Transitions between phases (`trdump.c`, `blocksym.py`, `transitions.py`, 13 Dec 2026)

Step 1 of the plan: prove every transition from the end of a phase (a unit that cannot make another cycle:
y = 0 or gap ≤ 7) to the start of the next phase. `trdump.c` writes the configuration at the end of each
phase after step 29,227,657 (3,839 transitions up to 3·10^10) as blocks around the head; `blocksym.py` is a
symbolic simulator on block tapes (a block w^n is crossed at once when one copy of w is crossed in the same
state; counts are variables, minimums and parities refined until every decision is forced); it runs each
configuration with all counts as variables until the step count (evaluated on the real values) reaches the
next phase start. `transitions.py` groups the proved rules (untouched far parts cut off).
Result (`transitions_out.txt`): **all 3,839 transitions proved, 25 different rules**, linear step counts
(no hidden phases inside). The most frequent one (3,640×) is the head passing a frozen unit. Several rules
form families that differ only in the number of walls `0^2 1^(2v+c)` swept over: a return can go up
several levels at once (a cascade), turning each wall back into a new unit; such a family is infinite but
regular (one more wall per level) and must be proved by induction over the number of walls.

### Transitions split at the wall checkpoints (segments.py)

`segments.py` takes the 3,839 proved transitions (`transitions_out.txt`) and splits each one again at every
checkpoint K: the head is in state D, moving left, and directly left of it lies `0^a` (a >= 2) followed by a
block of 1s (the head arrives at a wall). Each piece is written as a local rule: only the blocks that are
touched during the piece are shown; `u0, u1, ...` are the start counts. Result in `segments_out.txt`:
81 different pieces, 0 failures. The three most frequent pieces cover almost everything (about 3,650 times each):
the start `A> (01)^u 0^3`, the step down over a wall `1^u 0^2 <D -> 1^(u-1) 0^2 A>`, and the pass over a frozen unit.
The rest are cascades over several walls. Many of them still contain fixed numbers (for example `1^14 0^7`), and
some end counts could not be written in terms of the start counts (`?l...`). So the piece list is not yet a
finite set of general rules; the cascades need a second abstraction (a rule for one wall with general
counts, and an induction over the number of walls).

Second pass: the piece boundaries found by `segments.py` (`python3 segments.py trans_dumps kpairs_3e10.txt`)
are dumped again as fresh configurations (`trdump 60 < kpairs_3e10.txt`) and every piece is proved on its own
with general counts (`transitions.py`). Result in `kseg_rules_out.txt`: **all 12,251 pieces proved, 43 local
rules, every one with general counts and a linear step count**, no fixed numbers any more. Coverage: all
transitions between phases from step 29,227,657 up to 3*10^10. Still missing for a proof: that every
configuration that can occur is covered by one of these rules (closure / invariant), and that this list stays
complete for larger counts and deeper cascades (rules with 2 or 3 walls appear; deeper ones may exist later).

Extension to 4*10^11: `phasetree 400000000000` (`phases_4e11.txt`, about 28 min) covers the complete f2 phase of
main phase y = 104,974 and the start of main phase y = 314,926 = 3*104,974+4 at step 190,501,526,173. Its 810 new
transitions (`pairs`: phase end -> next phase start, from step 175,492,866,401 on) were all proved with
`blocksym.py`, split at the wall checkpoints (2,923 pieces, `kpairs_3e10_4e11.txt`) and proved again piece by piece.
Together: **15,174 pieces proved, still exactly the same 43 local rules** (`kseg_rules_out.txt`); no new rule and no
deeper cascade (at most 20 pieces per transition, as before).
