# No. 148: `1RB0LB_1RC1LD_1LD0RD_1LE0RC_1LF---_0LA1RF` (bbchallenge id 66567)

Analysis of 27 Dec 2026. Status: **open, probably non-halting**. Same table as no. [116](../m116/README.md): no. 148 is that table, mirrored, started in state E.

## External work

* **busy-beaver-explorer** (commit 165ed969), folder of this machine: the "glider" model (defects moving through the background `1^8 0^2`),
  exact run to 5.3e19 steps, no halt. Three colliding defects can halt the machine: 143 of 16,807 close placements of three do.
  In 35 million returns of the head the last close triple was at return 5,017.
* **google-deepmind/cryptids** (commit b4d84c3): `SegmentedReduction` proved, stated reach 10^90.6 steps.
* busycoq has only equivalences to other machines, no decision. No page in the BusyBeaverWiki.

## Own results

1. **Simulator.** `bell116.c` with start state E (`near148.c`). Its first 53 Bells have exactly the step counts of a plain run of no. 148 (2.6e10 steps, `raw148.c`).
2. **Run to Bell 2295: 9.87e196 steps, tape width 3.44e98, no HALT**, every window certified. Quick Bells (see `m116/closure116.md`): never two in a row.
3. **Close triples.** Three defects within 40 blocks of each other occur 10 times, the last at **Bell 46**; none from there to Bell 950 (`tri148.c`, `triples_bell950.txt`).
   (A first count found many more. They were not real: one shifted block `11 .. 1100` had been counted as two defects.)
4. **Artificial start tapes do halt.** 2 to 8 defects at random distances up to S blocks, 12 Bells each (`ensu148.c`, `halt_by_scale.txt`):

   | S | 5 | 10 | 20 | 40 | 80 | 320 | 1280 |
   |---|---|---|---|---|---|---|---|
   | runs | 30,573 | 35,488 | 49,678 | 69,985 | 55,079 | 27,276 | 32,152 |
   | halts | 1.6 % | 1.7 % | 1.0 % | 0.64 % | 0.46 % | 0.14 % | 0.05 % |

   From S = 20 on the chance falls roughly like S^-0.75. 33 halts from the same kind of test with log-uniform distances (`ens148.c`) were replayed on the plain machine, all confirmed. Some come late:
   several small starts run into one common orbit that halts after about 8.08e8 steps (Bell 29).
5. **The right end is a slow counter.** There the distances between defects stay small for a long time, so this is the critical place.
   They shrink at constant rates per Bell, each 7/2 times the one before (1.5, 3.7, 15, 51, 181, 635, ... blocks per Bell).
   So the next collisions can be computed (`ahead148.py`, first order, without merges): the last gap (1,650 blocks) is empty near Bell 3,400, others near Bells 5,100, 5,600, 7,100, 10,400.
   **The smallest neighbouring distance at such a moment is about 25,500 blocks.** For a halt it would have to be about 6 or less.

## Halting chance

No halt is in sight in the next thousands of Bells. For all later time I estimate a total chance of the order of 1e-5 or less
(from the S^-0.75 law and distances of at least 1e4 to 1e6 blocks). This is a rough heuristic, not a proof.

## Comparison with the vampires

| | vampires (TM1, TM2, ...) | nos. 118, 129, 140 | no. 148 |
|---|---|---|---|
| what decides | the word S and a "coin" (parity) at every Bell | sizes of neighbouring digits when one runs empty | distances of three neighbouring defects when two meet |
| chance over time | **constant**, 8.9e-13 per Bell | falls, the digits get larger and larger | falls, the distances get larger and larger |
| chance of a halt, ever | 100 % in the model; **all four orbits did halt**, two of them at Bells 1.94e12 and 1.96e12 | below about 1e-9 | about 1e-5 or less |
| next chances | unpredictable, so one has to simulate | can be computed ahead: none | can be computed ahead: none up to about Bell 10,000 |
| weeks of simulation | worth it: about 59 % per orbit up to Bell 1e12 | **no sense** | **no sense** |

The basic difference: a vampire has a finite table with a halting entry that is drawn again and again with the same chance.
Here a halt needs a coincidence of growing numbers, and that gets rarer all the time.

## Files

`near148.c` (simulator, prints the smallest distances per Bell; needs `big.h`), `bells148.txt` (selected Bells), `tri148.c`, `ens148.c` / `ensu148.c` (random starts, log-uniform / uniform distances),
`chkhalt.py` (replay on the plain machine), `ahead148.py` (collisions ahead; reads the full output of `near148`), `raw148.c`.
Build: `gcc -O3 -o near148 near148.c -lm`.
