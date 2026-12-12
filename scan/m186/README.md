# No. 186: `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---` (bbchallenge id 173562)

Analysis of 12 Dec 2026.

## External work

fractal-geometry-explorer, busy-beaver-explorer, folder
[`holdouts/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---`](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---)
(last change: commit a567379, PR #903, 11 Dec 2026). Summary:

- **Conjugacy.** No. 186 is the mirror image of the frame-A table
  `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RA---` (= our no. 184) with states renamed
  A->D, B->E, C->A, D->B, E->C, F->F, started in that table's state C (Lean: `step_img`, `halts_iff`).
- **Nested block counter in base 5.** Frame A, at an event: `0^inf (1000)^q tail A> 0 (10)^b1 1 (10)^b2 1 ... (10)^bk 1 0^inf`,
  tail in one of five phases. A clean visit to [b1..bk] makes five visits to [b2+1, b3, ...] and gives
  (b1-5, b2-18, b3-90, ..., bk + 12·5^(k-2)). Proved in Lean for every depth (`go_spec`, `go_closed`, `visit_closed`),
  plus births `[2k+4] -> [2k+2, 8]` and `visit_conserves` (residue of block i mod 18·5^(i-2) and the drift
  b(i+1) - 5·b(i) are conserved by clean visits).
- **The halting transition.** F is entered only by D1 = 0LF (frame A; here B1 = 0RF). Every F-event seen
  is of one kind (an unclean visit exits in C onto a phase-1 tail); Lean `fevent_reads_zero` proves that this kind
  always reads 0. A halt needs another kind of F-entry. From random block lists the machine does halt
  (about 1 in 150 F-entries, e.g. `[15, 31, 17, 59, 31]` after 63,153 steps).
- **Runs.** Exact block-list map (`hybrid.py`): no halt to 1.0·10^200 steps, 505 left-end events,
  278 F-events, all reading 0, 143 blocks at the end. Smallest drift |b(i+1) - 5·b(i)| at left-end events
  after 10^100 steps: 521,954; halting would need a drift near 0 when its block runs out.
- **Start twin.** Nos. 184 and 186 are one table started in A and in C; from the 4th left-end event on the
  start-C run has the first block 16 longer and is 80 steps slower per round; Lean `halt_together` (conditional on
  `RoundGood`), block lists agree to 10^600 steps.
- **Family F05.** 40 holdouts share the five-state core; they differ in D1, F0 and the start state.
  All 40 are candidates in `bell_candidates.md`.
- **Open:** an invariant on the block lists reached from blank tape that excludes an F-entry onto a 1.

## Own checks

- `fevents.c`: plain simulation, lists every F-entry with the cell read and its surroundings.
  `fevents_3e10.txt`: 3·10^10 steps, no halt, 11 F-events, all reading 0, at exactly the steps the explorer gives
  (40,899 ... 24,683,409,772), tape 473,537 cells. Surroundings `101010101010[0]001000100010` (8x) and
  `010101101010[0]001000100010` (3x), the mirror images of the explorer's two contexts.
- `fevents_184_2e9.txt`: the frame-A table (no. 184) from A: 5 F-events in 2·10^9 steps, mirrored contexts identical;
  started in C it gives exactly the step numbers of no. 186 (conjugacy confirmed). The offset between the
  start-A and start-C F-events grows 1165, 1165, 1485, 1565, 1645, in steps of 80, as the start-twin statement says.
- Holdout Guide #586 says that the differing table entry "stops firing after about 1e8 steps". In our run F is
  still entered at 2·10^10 steps, but very rarely (F-events get rarer as the blocks grow).

## Relation to the proof method of nos. 120/125/134/137

Macro layer: present and proved (visit rule for every depth). Invariant layer: the number of blocks is unbounded
(143 at 10^200 steps), so a fixed-tier invariant like InvM5 does not fit; the conserved residues and drifts per
depth (`visit_conserves`) are the natural candidate for an invariant over the whole list.
