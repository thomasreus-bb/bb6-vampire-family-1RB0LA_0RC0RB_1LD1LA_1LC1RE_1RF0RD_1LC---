# No. 83 (`1RB1RA_1LC0RB_1LD0LB_1RA0LE_---1LF_1LB0LA`): Bell map, exact orbit, HALT condition, coin model (27 Nov 2026)

Mirrored TM `1LB1LA_1RC0LB_1RD0RB_1LA0RE_---1RF_1RB0RA` (the rare records are on the left).
The scripts were run in `/tmp/an83/`; paths are hard-coded.

## Bell structure

A Bell starts at a left record in state B with the tape

    0 1^N 0^r S        (N odd and large, r ∈ {1, 3}; once r = 2)

1. **Sweep:** the head runs right through 1^N, turns it into 0^(N−1) and rewrites the front of S (about 5N steps).
2. **Slow phase:** A/B left records alternate; every pair eats 4 zeros and adds 6 ones on the left (about N² steps).
   S is not touched.
3. The next Bell has N' = 6·⌊(N−1)/4⌋ + 3 and r' = 1 if N ≡ 1 (mod 4), r' = 3 if N ≡ 3 (mod 4)
   (normal mode; in rarer modes the sweep also merges blocks of S, then N' = a·N + b with other a, b).

So N grows by a factor 3/2 per Bell (Collatz-like, N ≡ 3 mod 6), and r is a pseudo-random bit of N.
S is a list of 1-blocks separated by zero gaps. It grows by about 4.5 cells per Bell, and each Bell changes only
its first 10 to 100 cells: new blocks are pushed at the front, the old part stays.

## Tools

| file | purpose |
|---|---|
| `cyc83.c` | `cyc83 N r S maxsteps`: one full Bell from `0 1^N 0^r S` to the next Bell (or HALT) |
| `mac83.py`, `it83.py` | first version (sweep only, slow phase analytically); checked against the direct run |
| `orb83b.py` | exact orbit: each Bell with three representatives n ≡ N (mod 96), fit M = a·n + b, then M = a·N + b with big integers; writes `orb83.txt` (Bell, log10 N, N mod 96, r, S as run lengths) |
| `coin83.py`, `coin83log.py` | coin model: r random in {1, 3}, N replaced by a random small representative ≡ 3 (mod 6), S truncated to 600 cells |
| `front83.py`, `clos83.py` | tests of the HALT condition and of the front-block bound on synthetic S |

**Check:** the first 22 Bells of the direct simulation (to 4·10⁹ steps) agree exactly with the Bell map.

## Results

- **Exact orbit:** 1,079 Bells, N ≈ 10^190 at the end (the steps per Bell are of the order N², so the orbit
  covers far more than 10^300 TM steps). No HALT. S has 4,790 cells and 203 blocks at the end.
  All blocks have even length ≥ 6, the front block is always ≥ 6; r = 1 and r = 3 occur 538 times each, r = 2 once.
- **HALT condition** (grid: front block a ≤ 15, gap ≤ 12, next block 6 or 12, six values of N):
  the next Bell halts **exactly when the front block of S has length h(r)** with h(1) = 2, h(2) = 3, h(3) = 1,
  independent of the gap. Every non-halting Bell in this grid writes a new front block of length **≥ 5**.
  (For arbitrary S with short inner blocks other halts exist, but such S never occur in the orbit.)
- **Coin model:** 24 runs × 4,000 Bells plus 12 runs × 4,000 Bells = 144,000 random Bells: **0 HALT**.
  A front block shorter than 6 appeared in very few Bells (one logged case: front 5 after an odd gap 1), never the
  halting length h(r).

## Assessment

HALT needs a front block of length 1, 2 or 3 matched to r. The sweep always writes at least 5 ones at the front,
and S keeps blocks of length ≥ 6. So HALT is not a lottery here: the per-Bell chance is 0 in all observed and
sampled Bells. **Probably nonhalting.** A proof path: describe the reachable S language (blocks ≥ 6, even, gaps
≥ 2, with the rare odd cases) and show that the Bell map keeps it and never writes a front block ≤ 3.

## Towards a nonhalting proof: invariant language (27 Nov 2026, afternoon)

Idea: the coin model shows that the Collatz part (N, r) does not matter. So replace N by "N ≡ 3 (mod 6), large"
and let r ∈ {1, 3} be arbitrary. Then it is enough to find a language L of S words that the Bell map keeps and that
contains no halting front. Tests with `cyc83` on random words (`lang83*.py`, `exc83.py`):

| language tested | result |
|---|---|
| L2: blocks even ≥ 6, gaps even ≥ 2, r ∈ {1, 3} | 5,943 of 6,000 random words stay in L2. **All 57 escapes have first gap = 2** (r = 1: 49, r = 3: 8). No HALT. |
| L2 with r = 2 allowed | many escapes (r = 2 breaks the parity), as expected |
| blocks ≥ 6 of any parity, gaps ≥ 1 | 2,868 of 3,000 stay; 2 escapes (gap 1 before a 6-block → 5-block); 130 runs end in another mode (odd front block: the 1-run and S merge into one block that grows forever, nonhalting) |

**Excursions** (`exc83.py`, exact Bell steps with random 60-digit N ≡ 3 mod 6): from 600 random L2 words with first
gap 2 and r ∈ {1, 3}:
- 588 return to L2 within 1 to 13 Bells (via odd gaps and r = 2);
- 12 leave a buried odd pair (odd block followed by an odd gap, e.g. `1^25 0^9`, `1^37 0^5`) deeper in S, while
  the front goes on in the even mode for 30 Bells;
- **0 HALT, 0 other failures.**

**Status.** L2 is almost closed; the only leak is the gap-2 front, and its excursions end without HALT. A proof
needs a language L ⊇ L2 that also contains the excursion states and the buried odd pairs, and the finite list of
parametric Bell rules on the front of S (front block a, gap g, next blocks, each as linear rules with residues),
proved by induction like shift rules. This is a sizeable but finite case analysis; it has not been done yet.

## Rule catalogue for the front of S (27 Nov 2026, evening)

Measured with `cyc83` on parameter grids (`rules83.py`, `rules83g2.py`, `rules83odd.py`; raw output in `r1.txt`,
`r3.txt`, `g2.txt`, `odd.txt`). Notation: S = 1^a 0^g 1^b 0^h T, T = untouched rest; r = gap before S.
All results were the same for several N (903, 905, 1203) unless "r' from N" is noted; every output is linear
in the parameters. These are the candidate lemmas for induction proofs (each is a shift-rule statement).

**Main rules (g ≥ 4; tested a = 6…30, g = 4…20, b = 12):**

| r | condition | S' | r' |
|---|---|---|---|
| 1 | g = 4 | 1^(a+b+8) 0^h T | from N |
| 1 | g ≥ 6 | 1^(a+8) 0^(g−4) 1^b … | from N |
| 3 | g = 4 | 1^6 0^(a−2) 1^(b+6) 0^h T | from N |
| 3 | g ≥ 6 | 1^6 0^(a−2) 1^6 0^(g−4) 1^b … | from N |

**Gap 2 (tested a = 6…14, b = 6, 8, 12, h = 4…20):**

| r | condition | S' | r' |
|---|---|---|---|
| 1 | a ≡ 2 (mod 4) | 1^6 0^(h−4) T | fixed: 3 if b ≡ 2, 1 if b ≡ 0 (mod 4) |
| 1 | a ≡ 0 (mod 4) | 1^6 0^(b−3) 1^6 0^(h−4) T | 2 |
| 1 | a odd | 1^(a+5) 0^(b−1) 1^6 0^(h−4) T | from N |
| 3 | a even | 1^6 0^(h−4) T | fixed: 1 if b ≡ 2, 3 if b ≡ 0 (mod 4) |
| 3 | a odd | 1^6 0^(a−3) 1^6 0^(b−3) 1^6 0^(h−4) T | from N |

(h = 4 means that 0^(h−4) is empty and the new 1^6 merges with the next block of T.)

**r = 2 and odd gaps (tested a = 6, 8, 12, g = 1…13 odd, b = 6, 12):**

| r | condition | S' |
|---|---|---|
| 2 | g = 1 | 1^(b−1) … (a 5-block if b = 6) |
| 2 | g = 3 | 1^6 0^(b−4) 1^6 0^(h−4) … (merges into T) |
| 2 | g ≥ 5 | 1^6 0^(a−3) 1^6 0^(g−4) 1^b … |
| 1 | g = 5 | 1^(a+8) 0^1 1^b … |
| 1 | g ∈ {1, 3} | merges into T, r' = 2 |
| 3 | g = 1 | 1^(b−1) … |
| 3 | g = 5 | 1^6 0^(a−2) 1^6 0^1 1^b … |

**What this shows.**
1. In the even world L2 (r ∈ {1, 3}, blocks even ≥ 6, gaps even ≥ 4) the four main rules stay in L2 except that
   g = 6 produces a gap of 2. HALT is impossible there: the new front block is a + 8, a + b + 8 or 6.
2. Gap 2 is the only exit. With a ≡ 0 (mod 4) and r = 1 it starts the odd excursion (gap b − 3, r' = 2).
3. In the odd excursion the rules produce gaps 1, 3, 5 and, via gap 1, blocks b − 1 (e.g. 5). This is where the
   case list grows; the halting fronts (1, 2, 3) did not appear in any of these cases.

**Next steps for a proof.** Close the excursion: follow the r = 2 / odd-gap rules (including blocks of length 5
and b − 1, and the merges with T) until the word is back in L2, and check that every branch avoids the halting
fronts h(1) = 2, h(2) = 3, h(3) = 1. Then each table row becomes one inductive lemma (run lengths as parameters),
plus the two shift rules for the sweep and the slow phase.

## Symbolic proofs of the Bell rules (27 Nov 2026, night)

New tools (all exact, no sampling):

| file | purpose |
|---|---|
| `sym.py` | symbolic TM simulator: tape segments `word^e` with linear exponents e = c + Σ k·x (x ≥ 0), shift rules found and checked on the fly (a plain one over `word`, and one with look-ahead: `c u^K → v c u^(K−1)` with the head inside the window); an unknown tape part `REST` that may never be read |
| `sp83.py` | proves the slow-phase lemma |
| `symbell.py` | exact symbolic Bell step: from `0^∞ B> 1^N 0^r S REST` to the next Bell, N = 4n + c0 symbolic, with SP applied k times (k symbolic) |
| `rows83.py`, `rows83_out.txt` | the rule catalogue, proved symbolically for all parameter values |
| `valsym83.py` | cross-check: symbolic results instantiated at random values against `cyc83`: 193 of 194 agree; the one difference is a gap of length 0 (two runs merge), an artefact of the comparison |

A shift rule is proved by simulating one period on a finite window (the head never leaves the window), so applying
it e times is an induction on e. A symbolic run therefore proves its result for **all** values of the variables.

**Slow-phase lemma (SP).** For every even m ≥ 14 and every z ≥ 0, with an arbitrary unread rest R:

    0^∞ A> 1^m 0^(z+4) R   →   0^∞ A> 1^(m+6) 0^z R        (63 steps plus two shift-rule applications)

**Proved rules** (N = 4n + 101 or 4n + 103; a, b, g, h ≥ 0 are free variables; T is never read):

| r | S (front) | N' | r' | S' (front) |
|---|---|---|---|---|
| 1 | 1^(2a+30) 0^4 1^(2b+30) | 6n+153 | N mod 4 | 1^(2a+2b+68) |
| 1 | 1^(2a+30) 0^(2g+30) 1^(2b+30) | 6n+153 | N mod 4 | 1^(2a+38) 0^(2g+26) 1^(2b+30) |
| 3 | 1^(2a+30) 0^4 1^(2b+30) | 6n+153 | N mod 4 | 1^6 0^(2a+28) 1^(2b+36) |
| 3 | 1^(2a+30) 0^(2g+30) 1^(2b+30) | 6n+153 | N mod 4 | 1^6 0^(2a+28) 1^6 0^(2g+26) 1^(2b+30) |
| 1 | 1^(4a+30) 0^2 1^(4b+30) 0^(2h+30) 1^6 | 6a+6b+4n+187(+2) | 3 | 1^6 0^(2h+26) 1^6 |
| 1 | 1^(4a+30) 0^2 1^(4b+32) 0^(2h+30) 1^6 | 6a+6b+4n+193(+2) | 1 | 1^6 0^(2h+26) 1^6 |
| 1 | 1^(4a+32) 0^2 1^(2b+30) 0^(2h+30) 1^6 | 6a+4n+145(+2) | 2 | 1^6 0^(2b+27) 1^6 0^(2h+26) 1^6 |
| 3 | 1^(2a+30) 0^2 1^(4b+30) 0^(2h+30) 1^6 | 2a+6b+4n+179(+2) | 1 | 1^6 0^(2h+26) 1^6 |
| 3 | 1^(2a+30) 0^2 1^(4b+32) 0^(2h+30) 1^6 | 2a+6b+4n+179(+2) | 3 | 1^6 0^(2h+26) 1^6 |
| 2 | 1^(2a+30) 0^(2g+31) 1^(2b+30) | 6n+153 | N mod 4 | 1^6 0^(2a+27) 1^6 0^(2g+27) 1^(2b+30) |
| 2 | 1^(2a+30) 0^1 1^(2b+30) | 2a+4n+136(+2) | 1 | 1^(2b+29) |

("(+2)" = for N = 4n + 103.) These are the rows of the measured catalogue, now proved for all large parameters;
small parameter values are finitely many cases and are computed exactly by the same program. Note the last row:
N' can be **even**, so the parity of N has to be part of the state.

## Closing the excursion: status

The exact symbolic step was put into an exploration of abstract states (r, N mod 2, explicit front runs with
exact small values or residue classes mod 4, unknown tail T) (`absym83.py`, `absym2.py`, `absym3.py`).
No HALT and no failing step was found, but **the exploration does not close yet**:
- With the tail language of the real orbit (deep blocks only 6 and 12, deep gaps ≥ 4, plus the unit
  `1^6 0^2 1^6`) the abstract map (with r free) pushes new clusters into the tail: chains `6 2 6 2 6 …` of any
  length and odd clusters (`11`, gaps 1, 3, 5).
- With a free tail (any gaps, blocks ≥ 5) the number of abstract states explodes (> 180,000 after 8,000 steps).

**What is still needed:** a tail language with unbounded clusters, given as a finite automaton (as in CTL/FAR
deciders), and an exploration over (r, N mod 2, front runs, automaton state of the tail). The rules above are the
building blocks: every step of such an exploration is one exact symbolic Bell step.

## Closure attempts, part 2 (27 Nov 2026, late evening)

**1. Simple invariant L\* is not invariant.** `inv83.py` checks one Bell step for every front prefix (tree search,
prefix extended only where the step reads the rest) for L\* = {front block ≥ 5, all other blocks ≥ 6, gaps ≥ 1,
r ∈ {1, 2, 3}, N ≥ 100 of either parity}. Counterexamples (exact):
- r = 1, N even, front 5 → front 4;
- front a odd (5, 7, …), gap 1, block 6, r = 1, N odd → 1^(a+5) 0^1 1^5 (the second block becomes 5);
- front a, gap 1, block 6, r = 2 or 3 → new front 1^5.

**2. New exact rules for small fronts** (front a ≤ 6 with several tails, all N residues):
- **N even:** then r = 1 and the front block shrinks by one (a → a − 1); afterwards N is odd and r' = 1.
- N becomes even only after an r = 2 Bell (gap 1 behind the front, or front 5 with gap 5).
- **HALT:** front 3 with r = 2 halts for every N and every tail tested. Front 3 or 4 with r = 1 or 3 does not
  halt (front grows or a fresh 1^6 is written).
- So a path to HALT would need several decrements of the front without regrowth: (even N) steps and gap-1 rules.

**3. Exact branching search** (`halt83.py`): from fronts with gap 1 or gap 2, all r branches (both residues of N in
every Bell) for 9 Bells: **no HALT**.

**4. Reachability closure with a learned window language** (`absym4.py`): the tail is any word whose windows of
K runs lie in a set F (seeded from the real orbit and from exact coin chains `coinsym2.py`; extended when the
exploration needs it); start = the real configuration at Bell 1,079. No HALT so far, but it does not converge in
reasonable time: the abstract map with r free produces many front patterns (states up to 15 runs), and about 20 %
of the transitions exceed the split budget (classes mod 4 must be split many times).

**Next steps:** a C port of the symbolic Bell step (about 50× faster), and a hand-built invariant that tracks only
what can make the front shrink: the parity of N, gap-1 patterns and blocks of length 5.

## Part 3 (27 Nov 2026, night): where HALT could come from

**Small blocks are dangerous.** Exact search over all r branches (`halt83b.py`) from synthetic fronts
`1^a 0^1 1^b` with a = 5…9:
- b = 4 (a 4-block behind a gap 1) leads to HALT with probability 1/4 to 1 within 6 Bells;
- b = 5 with r = 2 and N even also leads to HALT (probability 1/4).
The halting chains end with front 2 and r = 1 (N odd) or front 3 and r = 2, after several decrements
(even-N steps and gap-1 rules).

**But these patterns are not reached from the real orbit** (so far):
- `halt83c.py`, exact halting horizon from the real configurations at Bells 1,070, 1,074 and 1,078, over all
  2^D residue branches: P(HALT within 16 Bells) = **0** (95,002 distinct configurations at depth 16).
- `beam83.py`, best-first search that steers towards gap-1 and small-block patterns (20,000 configurations
  from each of three real starts): **no HALT**. The most dangerous configurations found are front 5 with N even,
  then front 4 with N odd and a large gap behind it, which regrow to 12, 20, ….
- Example of a forced chain: `1^11 0^5 1^6` (an odd pair reaching the front) → r = 2, `1^6 0^1 1^6` → N even,
  front 5 → front 4 (N odd) → 12 → 20 → …: the front shrinks to 4 only once, with a large gap behind it.

**Invariance check with a window language** (`inv2.py`, CTL-style: all windows of 3 runs, tagged by position and
by (r, N mod 2) at the front, must lie in a set F learned from 40,000 exact coin-model Bells and the real orbit):
the prefix tree does not close (levels with 1,500 → 10,000 → 40,000 → 67,000 → 200,000 prefixes); about a quarter
of the prefixes need a longer context, because merges (gaps 2 and 4) eat into the tail.

**Conclusion so far.** HALT is not impossible in the abstract system: 4-blocks behind a gap 1 lead to HALT. A proof
of nonhalting therefore has to show that such patterns never arise, i.e. an invariant about the odd structures
(odd gaps 1, 3, 5 appear only in specific contexts created by the gap-2 excursion). The automatic closure attempts
over-approximate too much (r free, generic tails) and explode. Next: describe the odd structures exactly (which
contexts produce gap 1 and gap 5) and check by hand-built cases that a gap 1 is never followed by a block ≤ 5.

## Part 4 (28 Nov 2026): the odd structures, case analysis of gap 1

**Chains of gap 2 are handled by one Bell, for any length (proved symbolically).** `sym.py` got a shift rule with
look-ahead for words of several cells; `chain83.py` runs the Bell step on `1^a 0^2 (1^6 0^2)^(2k+c) 1^6 …` with k
symbolic. Result (a = 34…40, r = 1 or 3, both N residues): the chain `6 2 6 2 … 6` becomes a chain
`11 5 11 5 … 6` of the same length (the word `0^5 1^11` repeated k + 2 times). This explains the odd blocks 11
and gaps 5 in the tail.

**Coin model with exact N parity** (`coinpar.py`, C simulator `cyc83`, next N representative ≡ M (mod 8), so
forced residues and parities are kept): 8 runs × 150,000 = **1,200,000 Bells, 0 HALT**. N even in 119 Bells,
front ≤ 4 in 101 Bells (always front 4 with r = 1 and N odd), a gap 1 in 345 Bells (counted once per Bell), and
**never a block ≤ 5 behind a gap 1** (one reported case was an artefact of cutting the tape at 300 cells).

**Where a gap 1 comes from** (`coinpar3.py`, every Bell that creates a new gap 1, `gap1_producers.txt`), 120 events:

| count | input (r, front, gap, block) | output |
|---|---|---|
| 51 + 5 + 2 | r = 1, odd front A, gap 5, block 6 | r' = 2 (forced), `6 0^1 6` |
| 8 + 1 + 1 | r = 1, odd front A, gap 5, block 12 / 18 | r' = 2, `6 0^1 12` / `6 0^1 18` |
| 31 + 5 | r = 3, front 6, gap 3, block 6 / 12 | r' = 2, `6 0^1 6` / `6 0^1 12` |
| 12 + 3 | r = 1, front 6, gap 3, block 12 | r' = 2, `6 0^1 6` / `6 0^1 12` |
| 1 | r = 3, even front, gap 2, block 11 | r' = 1, deep `… 19 0^1 12 …` |

So a gap 1 appears (a) at the front as `6 0^1 b` with b ∈ {6, 12, 18} and r = 2 forced, or (b) deep behind a
block 19, followed by 12.

**What happens next (exact rules, all N residues):**
- (a) `6 0^1 b`, r = 2 → front b − 1, N even, r' = 1 → front b − 2, N odd, r' = 1 → the front grows again
  (r = 1: + 8) or is replaced by 1^6 (r = 3). With b ≥ 6 the front never goes below 4; HALT needs front 2 with
  r = 1 (N odd) or front 3 with r = 2.
- (b) When the front reaches `19 0^1 12`: odd front, gap 1, 12 → r = 1: `A+5 0^1 11` (the block behind the gap
  shrinks once, then the gap is consumed in the next Bell); r = 3: `6 0^(A−3) 20`.
- Rule (A odd, 0^1, b) → (A+5, 0^1, b−1) under r = 1 can shrink a block behind a gap 1 by one, but only once:
  afterwards the front is even and the next Bell consumes the gap.

**Exhaustive check from the observed contexts** (`g1case.py`): from all 174 gap-1 contexts of the coin model,
all branches (both N residues in every Bell) while a gap 1 is among the first 9 runs (up to 14 Bells): **no HALT,
the block behind a gap 1 is always ≥ 6**, fronts 4 and 5 occur only with r = 1.

**Status of the proof.** The danger (a block ≤ 4 behind a gap 1, or 5 behind a gap 1 with r = 2 and N even) needs
a gap 1 in front of a block ≤ 5. By the case analysis, gaps 1 arise only in the two ways above, always in front
of a block ≥ 6 (6, 12, 18 or 12), and the block can shrink by at most one before the gap disappears.
Still missing for a complete proof: (1) a symbolic proof that the producer list is complete, i.e. that every
input of the tail language that creates a gap 1 is of type (a) or (b) (so far observed in 1.2 M Bells, not proved);
(2) that tail blocks stay ≥ 6 (multiples of 6, or 11, 17, 19, … from chains). Both are finite symbolic checks over
the front windows; the C port would make them fast.

## Part 5 (28 Nov 2026, afternoon): towards the finite check

**Tools.** `cycb.c`: batch version of `cyc83` (many Bell steps per process, about 25× faster than the symbolic
step). `inv4h.py`–`inv7h.py`: fast heuristic invariance checks (transitions from several concretizations of each
abstract prefix, 4 representatives of N, a second tail to detect reads beyond the prefix); a closed language from
them would afterwards be verified with the exact symbolic step.

**New behaviour found: "eat-all" fronts.** With front `1^6 0^3 1^b` and a large even gap behind b, the Bell with
r = 3 (b = 12) or r = 1 (b = 6) does not stop after a few runs: the 1-run of N absorbs S run after run (only N
bounds it). Real configurations avoid this: in 240,000 coin-model Bells, the front `6 0^3 b g` occurs with r = 2
(forced) for many g, but with r = 1 or 3 **only with g = 5** (23 cases). An invariant must therefore keep the
context "gap 3 at the front with r ∈ {1, 3} ⇒ the next gap is 5" exactly; coarser languages let the eat-all mode in.

**Attempts and why they did not close yet:**

| language | result |
|---|---|
| windows of 3 runs, tags for the first positions | prefix tree explodes (contexts too long) |
| windows of 3 runs, only front/deep tags | `6 0^3 …` fronts read deep (eat-all mode admitted by the coarse windows) |
| windows of 5 runs | chains `6 2 6 2 …` too deep (585 cases), window set grows by about 2,000 per round |
| local constraints of radius 2 around special runs (gaps ≠ even ≥ 4, blocks ≠ even ≥ 6) | chains still too deep |
| + chain tokens `6 (2 6)^k`, `11 (5 11)^k` (k = 2, 3, large even, large odd) | no deep cases any more, no HALT; but the window set grows (1,668 → 4,461 missing windows per round), because the normal neighbours of special runs are recorded exactly |
| + normal neighbours as wildcards | language too large (600,000 prefixes in one level) |

**Next step.** Middle ground between exact neighbours and wildcards: special windows with coarse classes for
normal neighbours (gaps 4 / 6 / ≥ 8 even, blocks 6 / 12 / other even), plus chain tokens; then verify the closed set
with the exact symbolic step.

## Part 6 (28 Nov 2026, evening): semi-manual invariant

Idea: a short list of global conditions instead of a learned language; the machine only checks one Bell step
for **all** front prefixes of a broad class (front ≥ 3, blocks ≥ 5, any gaps, any r, any N parity, prefixes
extended only when the step reads further, up to 5 runs; heuristic oracle `cycb`). Tools: `local83b.py`,
`local83c.py`.

**Facts from the broad check (`local83b.py`, 435,000 prefixes, fronts ≥ 4, other blocks ≥ 6):**
- no HALT in one Bell; the new front is never ≤ 2;
- the new front is 3 or 4 **only** by the even-N rule (r = 1, N even: front 4 → 3, 5 → 4; afterwards N odd,
  r' = 1);
- new blocks ≤ 5 (not at the front) are always a 5 directly behind a gap 1;
- gaps 1 are created from gaps 2, 3, 5 or 9 in the first two gaps (many contexts).

**Candidate invariant and the counterexamples found so far** (`local83c.py`):

| version | conditions | counterexample (one Bell) |
|---|---|---|
| 1 | N even ⇒ r = 1; front ≥ 4 (front 3 only with r = 1, N odd); non-front blocks ≥ 6 except a 5 behind a gap 1 | odd front, gap 1, 5, r = 1 → a 4 behind a gap 1; r = 2 with front 5 → N even with r = 2 |
| 2 | + the 5 behind a gap 1 only at position 2 with even front and r ≠ 2; front 3, 4 ⇒ r = 1, N odd; front 5 ⇒ r = 1 | r = 2, odd front, gap 6 → N even with r' = 2 |
| 3 | + r = 2 ⇒ front 6 | odd front with a gap ≡ 2 (mod 4) (or gap 4 with r = 1) → r' = 2 with front ≠ 6 |

The counterexamples are inputs that probably never occur (e.g. odd fronts followed by a gap ≡ 2 mod 4), so the
next condition has to describe which gaps can follow odd fronts. Each round of this refinement takes about
10 minutes of computation; when no counterexample is left, the transitions are verified with the exact
symbolic step and the conditions give the proof (HALT needs front 3 with r = 2 or front ≤ 2, excluded by I3).

## Part 7 (29 Nov 2026): refinement rounds and a near-HALT path

**Refinement rounds** (`local83d.py`, one Bell for all front prefixes up to 5 runs of the class allowed by the
conditions, heuristic oracle `cycb`). Conditions after 11 rounds:

| | condition |
|---|---|
| I2 | N even ⇒ r = 1 |
| I3 | front ≥ 4; front 4 ⇒ r = 1 and N odd; front 5 ⇒ r = 1 and N even |
| I4 | r = 2 ⇒ front 6 and the first gap is odd |
| I5 | every odd block ≥ 7 is followed by a gap ≡ 1 (mod 4) |
| I6 | a gap 1 at a position ≥ 3 has an odd block ≥ 7 in front of it and a block ≥ 7 behind it |
| I7 | an even block is followed by an even gap, except front 6 with r = 2 |
| I8 | a gap 1 directly behind the front with r ≠ 2 is followed by a block ≥ 7 |
| I9 | odd blocks behind the front are ≥ 11 |
| I1 | blocks behind the front are ≥ 6, except a 5 at position 2 behind a gap 1 (even front, r ≠ 2) |

Remaining counterexamples (889 of 11,237 checked prefixes in round 11) come mainly from one realistic state.

**The near-HALT path.** Exact steps (both residues of N):

    front ≡ 0 (mod 4), 0^2, 6 2 6 2 6, 20 …   r = 1  →  r' = 2:  6 0^3 11 0^5 6 0^16 …   (gap-2 chain of length 2)
    6 0^3 11 0^5 6 …                            r = 2  →  r' ∈ {1, 3}:  6 0^3 20 0^1 6 …
    6 0^3 20 0^1 6 …                            r = 1  →  34 0^1 5 …        (a 5 behind a gap 1)
                                                r = 3  →  6 0^4 26 0^1 5 …   (buried 26 1 5)

So **a 5 behind a gap 1 can be produced from a chain `6 2 6 2 6`** (the coin model never produced it in 1.2 M
Bells, but chains of length 2 do occur). What happens next depends on the gap in front of the block X before
`0^1 5`:
- gap 4 (as produced): all branches safe — P(HALT within 12 Bells) = 0 from `34 1 5 …`, `40 1 5 …`,
  `6 4 26 1 5 …`, `6 3 20 1 6 …`, `6 3 11 5 6 …` (exact over all residue branches);
- gap ≡ 2 (mod 4), e.g. `A 0^6 26 0^1 5`: **HALT with probability up to 1/8 within 10 Bells** (r = 1 makes the
  gap 2, and the gap-2 rule then meets the gap 1).

**Consequence.** The proof has to show an additional invariant: a block followed by `0^1 5` is always preceded by
a gap ≡ 0 (mod 4) (r = 3 keeps the gap 4 in front of it, r = 1 merges it into the front). If such a gap could ever
be ≡ 2 (mod 4), no. 83 would halt with probability 1 in the random model. This is the next condition to add and
check.

### Part 8: the tenth condition (I10) and an orbit filter

**I10:** a block X at position ≥ 2 that is followed by `0^1 5` is preceded by a gap ≡ 0 (mod 4).
(Special case: behind the front `6 0^3` with r ≠ 2 the block X is followed by `0^1 6`, X ≥ 12.)
In addition, **I11**: a 5 behind a gap 1 is followed by an even gap.

**Result of the local check (`local83e.py`, prefixes up to length 5, heuristic oracle):** among 285 remaining
counterexample transitions there is **none of I10 type** — no step produces an even block followed by `0^1 5`
with a gap ≢ 0 (mod 4) in front of it. I10 therefore holds as far as this check reaches.

**Orbit filter (`coinval.py`).** New method step: every refined invariant is first tested against all states of
the coin model (40 runs × 6,000 Bells = 240,000 states). This showed that earlier versions were wrong on
real states:
- `75 0^1 6 …` with r = 3 occurs (odd front, gap 1, block 6) — the old I8 required a block ≥ 8;
- `11 0^22 6 …` with r = 1, N even occurs (odd front with even gap, produced by the even-N rule);
- `6 0^3 6 0^11 …` and `6 0^3 6 0^3 …` with r = 3 occur;
- `54 0^2 11 0^5 6 …` occurs (even front, gap 2, odd block) and leads via `75 1 6` → `80 1 5` → front 4.
The current version (rules relaxed accordingly) accepts all 240,000 orbit states.

**Remaining counterexamples (285 transitions)** all sit directly behind the front; the main clusters:
- `6 3 X 5 8` (r = 2) → `6 3 Y 1 8`: the front-(6,3) rule only allows `0^1 6`; probably harmless (allow even ≥ 6);
- `even 2 11 5 11` (r = 1) → `odd 1 11`: odd front, gap 1, odd block — not yet covered;
- `odd 1 8` → `12 1 7`: produces a 7 behind a gap 1 (I9); needs to be checked whether `odd 1 8` is reachable at all;
- `even 2 odd 5 6` (r = 3) → `6 g odd 1 6`: an odd block followed by a gap 1 and a 6 (I6).

Status: I10 is confirmed locally; the invariant as a whole is not yet closed. The open clusters concern the
front region only (positions 0–2), where an exact finite case analysis with the symbolic step is feasible.

### Part 9: front region — base world and excursions

**Patching the front rules does not converge.** Relaxing the four front clusters of Part 8 (version f) raised
the counterexamples from 285 to 583; every relaxation admits new front shapes. Exact all-branch HALT horizons
(`front1.py`, `front2.py`) for the cluster states themselves (fronts 4–15 and large, r ∈ {1, 3}) give
P(HALT within 10 Bells) = 0, so the clusters are not dangerous in themselves; the problem is only the description.

**Change of approach: base world plus excursions.**
- **Base world E′:** N odd, r ∈ {1, 3}; every block is even ≥ 6 or odd ≥ 11; a gap behind an odd block is
  ≡ 1 (mod 4) and ≥ 5; all other gaps are even.
- **Orbit:** 239,552 of 240,000 coin-model states (99.8 %) lie in E′ (`coinvalh.py`). The remaining states are
  almost all r = 2 states `6 0^3 6 …` (single-Bell excursions).
- **Local check of E′ (`local83h.py`, prefixes up to length 5):** E′ is closed except for **two exit types**:
  1. *the gap-2 rule:* r = 1, front ≡ 0 (mod 4), gap 2, block b → r′ = 2, `6 0^(b−3) …`;
  2. r = 3, `F 0^2 X 0^5 6 …` with X odd → `6 0^(F−2) X 0^1 6 …` (gap 1 behind an odd block).
     This source shape (gap 2 directly in front of an odd block with r = 3) never occurs in the orbit.
  In addition, 72 prefixes read deeper than length 5: gap-2 fronts followed by `6 2 6 2 …` chains, i.e. the
  chain lemma of Part 4.
  (The pure even world E without odd blocks is closed except for exit 1 alone, `local83g.py`.)
- **Excursion closure (`exclh.py`):** exploring all abstract states outside E′ reachable from the exits until
  they return to E′ explodes (2,462 → 15,480 → 99,868 states after three levels), because every exact small
  value in the kept prefix multiplies the state count.

**Consequence for the proof.** The proof splits into (a) closure of E′ (two exits, finite and local) and
(b) one lemma per exit type saying that the excursion returns to E′ without HALT. (b) cannot be done by blind
enumeration; it needs symbolic excursion lemmas in the style of the chain lemma (the excursion of exit 1 with
a general gap 2b−3 and a general E′ tail), or a coarser abstraction of the values in the front region.

### Part 10: exact symbolic excursion lemmas and the symbolic closure

`symbell.py` accepts symbolic run lengths (linear expressions in variables ≥ 0), so lemmas for whole families
can be proved exactly by one symbolic run per residue class of N.

**Exit-1 lemma (exact).** For F ≡ 0 (mod 4), F ≥ 8, b even ≥ 6, g ≡ 0 (mod 4), g ≥ 4, any c, both residues of N:

    r = 1:  F 0^2 b 0^g c …   →   r' = 2:  6 0^(b−3) 6 0^(g−4) c …      (N' odd)

(g ≡ 2 (mod 4) needs a split: g = 2 is the chain case.)

**Loop lemma (exact).** For X = 12 + 6j (any j ≥ 0) and any tail:

    r = 3:  6 0^4 X 0^1 11 …   →   r' ∈ {1, 3}:  6 0^4 (X+6) 0^1 11 …
    r = 1:  6 0^4 X 0^1 11 …   →   r' ∈ {1, 3}:  (X+14) 0^1 11 …

This explains the long excursions seen in the exact all-branch traces (`exc1.py`: from exit 1 with fronts 8, 12,
40 and many b, g, c — no HALT, no read of the tail, but excursions of up to 12 Bells and more, mostly this loop).

**Symbolic closure (`excsym2.py`).** Exact successors by `symbell` (with automatic case splits), abstract values
(exact ≤ 12, residue classes mod 4 above), tail = an arbitrary E′ tail introduced lazily with generic classes, cut
after the last non-E′ element. Result: no HALT and no error in about 40,000 exact transitions, but the set of
excursion states grows without bound (31,357 → 84,342 seen states after 12 levels, still growing).

**Why it grows.** The excursion states are mostly E′ fronts with a **buried residue** behind them: an odd block
followed by a gap 1, or a block 6 followed by a gap ≡ 1 (mod 4). These residues stay until the front eats them,
so they combine with every front state. They do not occur in the orbit (E′ holds for 99.8 % of the orbit
states), so they come from the over-approximation: an arbitrary E′ tail allows configurations (odd blocks
followed by small gaps in any position) that the machine never produces.

**Next step.** Use a narrower deep tail that matches the orbit (deep blocks 6 and 12, even gaps) and prove that it is
preserved, so that the buried residues cannot form; or add the observed residue types to the base world.

### Part 11: narrower tail model W

**Orbit statistics of the deep tape** (`coindeep.py`, 240,000 coin-model states, positions ≥ 4):
- blocks: 6 (≈ 90 %), 12 (≈ 10 %), even ≥ 14 (≈ 0.4 %), 11 (≈ 0.01 %); **never 8 or 10**;
- gaps: always even behind an even block, and exactly 5 behind an 11.

At position 2 (the first block behind the front) the same holds, plus a few odd blocks ≥ 13 (14 of 240,000).

**World W:** the front as in E′; behind the front only the blocks 6, 12, even ≥ 14 and 11; gap 5 behind an 11, even
gaps otherwise. The symbolic closure with tail W (`excsym3.py`) again finds no HALT, but it grows as before
(55,147 states after 11 levels).

**Residues:** the new excursion states mostly carry an **odd block ≥ 13 followed by a gap 1** at depth ≥ 4. Such a
front configuration (for example `75 0^1 6`, which does occur in the orbit) is pushed deeper when an exit creates
new blocks in front of it (exit-1 lemma: `F 0^2 b → 6 0^(b−3) 6 …`), and then it stays as a buried residue.
So the residues are not only artefacts of the over-approximation: every front configuration can be buried. A
closed description therefore needs the set of front configurations to be closed under "being buried and later
eaten again". This is the same open problem as before, in a different form.

Status: no HALT found in any exact symbolic computation; no closed invariant yet.
