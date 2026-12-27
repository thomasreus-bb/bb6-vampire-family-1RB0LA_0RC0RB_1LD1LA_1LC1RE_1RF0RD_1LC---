# The group around no. 117 (15 machines), looked at through nos. 117, 132, 154, 156

Analysis of 27 Dec 2026. Status: **all open, very probably non-halting**.

## Four tables

Up to renaming of the states, mirroring and the start state the 15 machines are only four tables. One machine was taken from each.

| table | machines | analysed |
|---|---|---|
| 1 (E0 = 1LC) | 117, 138, 158, 164 | **117** |
| 2 (E0 = 1RD) | 132, 141, 152, 179, 182 | **132** |
| 3 | 130, 154, 172 | **154** |
| 4 (E0 = 1RB) | 136, 156, 157 | **156** |

Tables 1, 2 and 4 differ in one entry only (E0, state names of no. 136). Machines of one table have different runs: deciding one does not decide the others.

## External work (the main part is theirs)

* **fractal-geometry-explorer/busy-beaver-explorer** (commit 44559a11), `holdouts/` folders:
  * tables 1, 2, 4: crossing law of a cursor proved in Lean; runs of all 12 machines to more than 10^3700 rounds without a halt (computed);
    estimated chance of ever halting: about 1e-8 or less for each machine.
  * table 3: no. 154 run to 10^7500 steps without a halt (computed); a tape of the same form that halts is proved in Lean; estimate below 10^-2490.
  * all four tables: halting tapes with cursors put in by hand exist, so the form of the tape alone gives no proof.
* **google-deepmind/cryptids** (commit b4d84c3): `StackReduction` for all of them; halting left open.
* No page in the BusyBeaverWiki and no decision in busycoq found.

## Structure

Look at the tape when the head (state A of `cur117.py`) is on a new leftmost cell. It is a list of runs `(01)^n` with separators `00110` and a few **cursors**
(single cells that break the pattern). One round changes the first run and the first cursor only.
A cursor walks through the list. In tables 1, 2, 4 a run n becomes 3n, 3n+4 or 3n+8, in table 3 it becomes 4n+6. When the first run is used up, its separator becomes a new cursor.
So the numbers get larger and larger, and all of them come from one another.
**A halt needs several cursors that meet at the same place at exactly the right round**, with at most a few pairs between them.

## Own results

1. **Own simulator** (`cur117.py`, `round.c`), written new, the same program for all four tables. Every round is computed by the machine itself on a shortened tape;
   repeated rounds and repeated groups of runs are done at once. Checked against the plain machine for nos. 117, 132, 136, 138, 154, 156, 172:
   every computed state up to round 100,000 is equal.
2. **Own runs, 25 minutes each, no halt** (`long117.py`, `long_*.txt`; steps are about the square of the rounds):

   | no. | rounds | `1111` at the first cursor | `110` directly before a separator |
   |---|---|---|---|
   | 117 | 4.28e151 | 9 times | never |
   | 132 | 1.61e151 | 4 | never |
   | 156 | 9.46e166 | 5 | never |
   | 154 | 4.79e287 | 2 | never |

   For tables 1, 2, 4 every known halt needs `110` or `1110` directly before a separator. For table 3 it needs three cursor cells `111` together, plus more conditions.
   The two events of no. 154 (rounds 10^5.7 and 10^197.5) are the first two of the nine triples reported by the explorer (steps 1.057e11 and about 10^394): independent agreement.
3. **Such approaches do not stop.** `1111` still occurs at rounds 10^114 to 10^198. So "it never comes close again" would be wrong; what is missing each time is the second coincidence.
4. **Artificial lists do halt** on the plain machine (`random_lists.c`): 3 to 8 runs of random length up to S and three random cursor words, at most 1e6 steps:

   | S | table 1 | table 2 | table 4 | table 3 |
   |---|---|---|---|---|
   | 4 | 48 of 25,472 | 62 of 24,896 | 51 of 24,896 | 32 of 24,832 |
   | 8 | 30 of 25,344 | 40 of 24,448 | 38 of 25,280 | 31 of 27,520 |
   | 16 | 37 of 37,824 | 41 of 38,016 | 39 of 37,952 | 39 of 37,504 |

   With all runs between S and 2S (`random_lists_large.c`, about 12,000 lists each, at most 2e6 steps): table 1: 29, 20, 11, 1 halts and table 3: 19, 16, 0, 3 halts for S = 2, 4, 8, 16.
   So the chance falls when the numbers get larger. (With the step limit some late halts at S = 16 may be missed.)
   Lists with a single cursor cell never halted (about 2,500 lists per table, S = 5).

## Halting chance, and does a long simulation make sense?

* I found nothing against the external estimates: about 1e-8 or less for each machine of tables 1, 2, 4, and practically 0 for no. 154. They are heuristics, not proofs.
* The chance per doubling of the round number L = log2(round) falls roughly like 1/L^2 in the external model. The runs already made reach L of about 12,400.
  Everything that is left sums up to about 4e-9, and a run ten times as deep (in digits) would cover most of these 4e-9, not more.
* **A simulator running for weeks makes no sense**, unlike for the vampires, where the chance per Bell is constant
  ([comparison table](../m148/README.md#comparison-with-the-vampires)).
* A proof would need a law that keeps two exact stops of cursors apart. No such law is known.

Build: `gcc -O3 -shared -fPIC -o round.so round.c`, then `python3 cur117.py 117 check 100000` or `python3 cur117.py 154 run 60`.
