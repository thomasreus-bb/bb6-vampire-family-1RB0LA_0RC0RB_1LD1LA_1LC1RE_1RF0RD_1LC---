# No. 116: closure analysis and a HALT indicator (1 Dec 2026)

Question: can a local situation ever make no. 116 halt (C reads a 1, i.e. B on a 0 with a 1 to its right)?

## 1. What really occurs (`real116.c`)
A *cluster* is a group of defects whose gaps are all < 12 blocks (left end and right end included).
Recording every cluster at every sweep start of the real run (with `bell116.c`):

| up to Bell | distinct clusters |
|---|---|
| 100 | 863 |
| 200 | 881 |
| 400 | 904 |
| 1100 / 1200 | 904 |

No new local situation since Bell ≈ 400 (85 at the left end, 694 in the middle, 125 at the right end;
list in `real_clusters116.txt`). None of them halts.

## 2. Naive closure does not work (`closure116.c`)
Abstraction: clusters separated by long gaps; moves = an arrival in a normal sweep, an arrival in the Bell sweep,
and the merge of two neighbouring clusters when a long gap shrinks below 12 blocks (gap 11 or 12−1…).
Every move is a certified TM window (as in `bell116.c`).

- With all merges (`./closure116 600`) the set explodes (> 400,000 clusters) and contains halting clusters.
- Even with only elementary collisions (two single defects, `./closure116 600 1`) halting clusters appear in the
  first round, e.g. the word `1^8 0 1^4 0^2 1^4` (normal arrival → HALT).
- The set of real clusters is not closed either: one normal/Bell move from the 904 real clusters gives 47 new ones
  (mostly Bell-sweep results of clusters that in reality are never in a passing state at a Bell).

Reason: the abstraction forgets the **timing of the counter**. It allows a Bell sweep whenever one cluster could
pass, but in reality a Bell needs all defects to pass at the same time.

## 3. What the halting derivations need
All derivations to HALT found (shortest ones listed by `closure116`) have the same shape: the left-end cluster gets
**4–7 Bell sweeps in quick succession, only 8–30 sweeps apart**, so that several new defects pile up within
12 blocks of the left end, collide there, and finally produce a word like `1^8 0 1^4 0^2 1^4` that halts.

## 4. Indicator ("distance to HALT")
Quick Bells in the real run (Bells 23–1200):
- A Bell start with a defect closer than 12 blocks to the left end happens 84 times; the gap is then always 2 blocks
  (5 sweeps after the previous Bell, 66 times) or 10 blocks (19 sweeps after, 18 times).
- **Never two such Bells in a row**: quick Bells come at most as a pair (normal Bell + one extra Bell).
- The halting derivations need at least 4 quick Bells in a row.

Indicator: the length of the longest run of quick Bells (Bell starts with the leftmost defect < 12 blocks from the
left end). Real value: 1 (up to Bell 1200). In the abstract derivations HALT needs ≥ 4.
This is a heuristic gap, not a proof: the minimal halting run length in the abstraction is not determined, and the
abstraction does not show that 4 quick Bells are impossible. A proof would need a refined abstraction that keeps
the counter timing (for example: the left-end cluster together with the number of sweeps until the next Bell).

## 5. Can two quick Bells follow each other? (`quick116.c`, 1 Dec 2026)
At every quick Bell up to Bell 1200 the program records the left part of the tape (exact cells from the left end up
to the first gap of at least 60 blocks) and then runs the TM exactly for 60 further sweeps on
`left part · B^60 · (Y · B^20)^6 · E` (the right side only has to send the head back normally).

- In 84 quick Bells only **2 different left parts** occur: one 40 cells long (66 times, first at Bell 39, the
  5-sweep case) and one 120 cells long (18 times, first at Bell 75, the 19-sweep case).
- For both, the 60 following sweeps produce **no further Bell** (no new leftmost cell in state B).
- So a second quick Bell right after a quick one could only come from an overflow of the counter within 19 sweeps.
  This is not excluded by the local check. In all 84 cases the next Bell came at least 1,759 sweeps later; at
  Bell 1200 a Bell interval has about 10³² sweeps, so if the timing of an extra Bell were independent of the
  counter, an overflow within 19 sweeps would have a chance of the order of 19/10³² per quick Bell.
- Correction to section 4: quick Bells do not always follow a regular overflow. Bells 37–39 are a chain of extra
  Bells (37 and 38 are not quick, 39 is), and the tape at a quick Bell can show defects in the middle of their cycle.

(The check of the right side in `quick116.c` assumes X/Y defects at the right end; this assumption does not hold at
quick Bells and is not used for the conclusion above.)

## 6. Test: closure with timing rules (1 Dec 2026, `closure2.c`, `closure3.c`)
Question: if "no two quick Bells in a row" were proved, would the closure become finite and HALT-free?

- `closure2 600 1 1`: the left-end cluster carries the number of sweeps since its last Bell; a Bell is not allowed
  if this and the previous interval are both ≤ 19 sweeps. Result: still explodes (> 250,000 clusters after round 2),
  5 halting clusters, and the abstraction itself produces 97 pairs of quick extra Bells (it is too coarse even to
  reproduce the rule).
- `closure3 600 1 1 200`: stronger rule, an overflow Bell at the left end only ≥ 200 sweeps after the previous
  overflow (in reality ≥ 1,759 sweeps, and from the counter at least 69 sweeps as soon as 3 X/Y defects sit far
  apart before E). The halting derivations through repeated Bells at the left end disappear, but the closure still
  explodes and 5 halting clusters remain. Their derivations contain middle clusters that get a Bell sweep every
  7–20 arrivals. That only happens to the defects next to E (rank 1 gets 6–7 arrivals per Bell, rank 2 about 21).

**Answer:** No. Proving "no two quick Bells in a row" alone would not prove nonhalting. The abstraction then still
allows halting routes, now through collisions at the right end (defects merging with each other or with E while
Bell sweeps come every few arrivals). A proof would need an abstraction that keeps the counter timing per rank,
for example the right end (rank 1, rank 2, E) as an exact finite system and the left end with a minimum distance
between overflows. In the real run none of the 125 right-end clusters halts.
