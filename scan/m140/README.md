# Nos. 118, 129, 140 (and 144): one table, a ternary counter

| no. | id | machine | this table started in state (naming of no. 140) |
|---|---|---|---|
| 140 | 49413 | `1RB---_0RC0LA_1LD0RB_1LE0LF_1RC1LF_0LC0LB` | A |
| 118 | 5788 | `1RB0LD_1RC0RF_1LA1RF_0LA0RE_1LD---_0RA0RD` | C (mirrored) |
| 144 | | see chapter 144 | D (mirrored) |
| 129 | 26895 | `1RB1LD_1LC0RE_1LA0LD_0LB0LE_0RB0LF_1RE---` | E |

Analysis of 27 Dec 2026. Status: **open, very probably non-halting**. They are different runs: deciding one does not decide the others.

## External work (the main part is theirs)

* **fractal-geometry-explorer/busy-beaver-explorer** (commit 165ed969), `holdouts/` folders of the machines:
  exact counter model; the counter rule is proved in Lean; **no halt in the first 10^2500 steps, proved in Lean with compiled code (27 Dec 2026)**.
  The page of no. 140 has the rules of a pass on the list of gaps. Their estimate: the odds of a halt are below about 1e-9 (heuristic).
* **google-deepmind/cryptids** (commit b4d84c3): `SegmentedReduction` proved for all of them; halting left open.
* No page in the BusyBeaverWiki, no proof in busycoq.

## Structure in short

The tape is a list of digits; each digit has a value (0, 1, 2) and a size (a run of gaps 3). One pass of the head adds 1 in base 3.
All sizes shrink: far digit j loses 6*3^j per period (1 period = about 0.24 powers of ten of steps). When a digit is empty, its two neighbours merge (a "collapse"),
and new, much larger digits are born at the near end. A halt needs a gap 0 next to other very small gaps, so **several neighbouring digits must run empty together**.

## Own checks and results

1. `gap140.py`: own program on the gap list, many passes at once. Checked against the plain machine: 37,449 short lists (1,261 halting) and
   1,500 random lists; the blank-tape runs of all four machines agree for 3 million steps.
2. `drain140.py`: the drain law predicts my own runs from era 1500 to era 2600 (about 400 periods, for nos. 129 and 140 through collapses).
   The remaining differences grow like 3^j, i.e. they are a constant fraction of a period.
3. `kens140.py`: k neighbouring far digits set to 0..8, all others large, 40 eras each:

   | small neighbours | runs | halts |
   |---|---|---|
   | 1, 2, 3 | 11,150 | 0 |
   | 4, 5 | 9,802 | 3 |

   So about four nearly empty digits are needed at the same time in these tests, and even then a halt is rare. With all five far digits random up to 10: 30 halts in 10,051 (`ens140.py`).
4. `ahead140.py`: collapses ahead, computed with the drain law from my own states (about 10^370 to 10^440 steps). Smallest digit next to an empty one:
   **105,040** (no. 118), **2,620,972** (no. 129), **31,140,816** (no. 140). None comes near the critical size (below 10).

## Halting chance, and does a long simulation make sense?

* In the computed future there is no dangerous collapse. Later collapses have even larger digits. I agree with the external estimate (below about 1e-9 for all time).
* **A simulator running for weeks makes no sense here.** It would pass a few more collapses whose outcome can already be computed (without a halt), and add practically no halting chance.
  See the comparison table in [`../m148/README.md`](../m148/README.md#comparison-with-the-vampires).
* What would help is a proof that neighbouring digits never run empty together.
