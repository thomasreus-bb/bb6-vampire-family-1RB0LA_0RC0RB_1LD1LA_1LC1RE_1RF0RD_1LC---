# No. 124: `1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC` (bbchallenge id 23160)

Analysis of 27 Dec 2026 (about two hours). Status: **open**. No halt up to 4.2e37 trips (about 1e75 steps, estimated).
Everything under "Own results" is computation or statistics, not a proof, unless it says so.

## What was known (external work)

* **google-deepmind/cryptids** (commit b4d84c3), `BusyBeaver/BB6/Accelerations/StackReduction/M_1RB1RA_1RC0RE_0RD1LE_0LEHHH_1LF0LC_0RA1LC.lean`:
  the machine is reduced to a system on two stacks of small numbers (proved in Lean). Their stated reach is 10^31.7 steps.
* **fractal-geometry-explorer/busy-beaver-explorer** (commit 165ed969), `holdouts/1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC/`, mainly `decode/STACK.md`:
  a long investigation, parked on 25 Dec 2026 as "Collatz-like". Used here:
  * One trip of the head (left end, right, back) is one left-to-right map on a word of small numbers. **HALT iff a trip reads `0 0 x`, x >= 1.**
  * The word is a list of runs `(1 3)^r` divided by walls `1 4`, plus a few **fronts** (`3`, `1`, `3 1`, `1 1`). A front doubles the runs it crosses.
    A front lets one arrival in four pass, so the fronts are like the digits of a base 4 counter.
  * Proved there in Lean: without a `2 2` in the word the blank-tape run never halts.
  * They found a word of the same kind that does halt (six fronts at distances 3938, 984, 245, 61, 15, 6). Their run: 3e8 trips, no `2 2`.
* busycoq: no proof (only the enumeration list). Nothing else found on the web except holdout lists.

## Own results

1. **Independent check of the word map** (`word124.py`): the first 1,500 trips appear in the right order in a plain run of the machine.
2. **Accelerated simulator on groups of equal runs** (`grp124.cpp`, written from the word rules; no external code was run).
   `(r x k)` = k equal runs of r copies with their walls. The word stays short: 72 tokens at 3e8 trips, about 1,400 at 3e36.
   Checked with `chk2.py` against a plain simulation of the map: about 300 trips of the blank run and thousands of random words, halting ones included, no difference.
   The external halting word also halts here (near trip 33,990).
3. **Blank-tape run to 4.2e37 trips: no halt, no `2 2`, no `6 2`.** The tape grows by about one cell per trip, and steps are about width^2 / 1.9
   (measured with `raw.c` up to 1.6e10 steps), so this is about 1e75 steps. The number of fronts stays small (1 to 14).
4. **Front law** (`law.cpp`, checked for r = 2 to 2000): in a group of equal runs, after its first wall, a front needs exactly
   4(floor(r/2)+1) arrivals per run, sends floor(r/2)+1 of them on, and leaves runs of 2r+2 (r even) or 2r+1 (r odd).
   So 2^k - 2 and 2^k - 1 are kept as families, which is why most runs have these lengths.
5. **The first stage towards a halt does not die out.** A trip that crosses `1 0` occurs 17 times (`events_1_0.txt` lists those up to 2e30 trips),
   and about once in two to three decades even at the end. It mostly happens in short runs or at the right end.
6. **How many fronts does each stage need?** Random words, all arrivals until the fronts are gone (`fr.cpp`; `fr_ratio4.cpp` uses distances in ratio 4):

   | fronts | words, random distances | `1 0` | `6 2` | `2 2` | words, ratio 4 | `6 2` | `2 2` |
   |---|---|---|---|---|---|---|---|
   | 1 | 239,872 | 0 | 0 | 0 | | | |
   | 2 | 283,200 | 7 % | 0 | 0 | | | |
   | 3 | 213,824 | 8 % | 7 | 0 | 93,312 | 271 | 0 |
   | 4 | 157,696 | 11 % | 7 | 0 | 67,264 | 231 | 32 |
   | 5 | 56,064 | 13 % | 3 | 0 | 57,344 | 408 | 31 |
   | 6 | 71,104 | 14 % | 16 | 0 | 49,216 | 442 | 52 |

   None of these words halted. In these tests `2 2`, which a halt needs, takes **at least four fronts close together**.
7. **Distances between fronts in the blank run** (`sp124.cpp`, `fronts124.png`, `distances_blank_run.txt`). Two fronts meet in every decade.
   The smallest distance between three and between four neighbouring fronts grows almost like the number of trips
   (slope 1.03 in the log-log plot): for example 27,040 / 38,082 in decade 1e8 and 3.9e33 / 3.4e34 in decade 1e36.
8. **This is not a law for all start words.** One changed start word had three fronts within 11 copies in decade 1e20
   (`distances_changed_start_outlier.txt`); the fourth was 3.9e17 away. In 114 runs from changed real words
   (912 decades from 1e9 to 1e16, `trip.py`, `tripstat.py`; 18 more runs were cut off for time):
   three fronts closer than sqrt(T) in 21 cases (2 %), **four fronts never**. The 2 % does not clearly fall with T.
   A separate test, 5,847 start words over 5 decades each (`ens.cpp`): 12,051 crossings of `1 0`, no even pair, no `6 2`, no `2 2`.

## Judgement

* A halt needs several fronts at tuned distances at the same time. The blank run shows no sign of that and moves away from it.
  So it **very probably does not halt** in any range that can be reached.
* This is weaker than for no. 188. Because three fronts do come close in about 2 % of the decades, I cannot show that the chance per decade goes to zero.
  A very small constant chance per decade is not excluded by these data.
* **What a proof would need:** a law for the distances, for example "four neighbouring fronts never come closer than f(T)" in the blank run.
  Run lengths alone, or any rule on neighbouring entries, are not enough, since words of the right form do halt.
* **Compared with no. 177:** there the inequalities between neighbours are preserved by the map, and that gave the proof.
  Here the order of the fronts depends on remainders modulo 4, 16, 64, ... of the run lengths, and no preserved inequality is known.

## Files

`word124.py` map and check; `grp124.cpp` simulator (`words`, `from`, `births`, `ens`); `chk2.py` checks; `sp124.cpp` the same with distances of fronts;
`law.cpp` front law; `fr.cpp`, `fr_ratio4.cpp` words with a given number of fronts; `ens.cpp`, `trip.py`, `tripstat.py`, `trip_1.txt`, `trip_2.txt` changed start words
(`base2.txt`); `raw.c`, `width.py` steps and width; `births_every60.txt` words at every 60th birth (cut).
Build: `g++ -O3 -std=c++17 -o grp124 grp124.cpp`.
