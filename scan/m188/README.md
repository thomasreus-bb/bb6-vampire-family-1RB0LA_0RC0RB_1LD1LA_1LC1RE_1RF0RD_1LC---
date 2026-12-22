# No. 188: `1RB1RF_1LC1LF_---1LD_1LE0RA_1RE1LB_1RD0LD` (bbchallenge id 25899)

First analysis, 22 Dec 2026. Chosen because its space-time diagram has the same recursive look as no. 177:
the outer edge stops and a series of smaller bells runs inside before the next large bell (`overview188.png`).

## What was known (external work)

* **google-deepmind/cryptids** (commit b4d84c3), `BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1RF_1LC1LF_HHH1LD_1LE0RA_1RE1LB_1RD0LD.lean`:
  the machine is reduced to a map on two stacks of numbers, proved in Lean (`isHalt_iff_acceleration`).
  A number s stands for the block `1^(s+1) 0`. States: `EL(a, L, d, R)` and `E0(L, R)`; start `EL(1, [], 1, [])` after 5 steps.
  **The only halting case is `EL(4k, [], d, R)`**, i.e. the left stack is a single number divisible by 4. Whether it is reached is open.
  Their frontier file puts id 41716 (`1RB0LD_1RC1RE_1LA0RA_1LE1LC_1RF1RC_---1RA`) into the same class.
* **busycoq** `Eqv_v3.v`, module TM213: equivalent to no. 189, `1RB1RF_1LC1LF_---1LD_1LE0RA_1LF1LB_1RD0LD` (own check on the first 400,000 steps: `cmp189.py`).
* **Holdout Guide (3 Nov 2026)** #101: "Looks like a lottery", class "Quadratic Mess": "Slightly changed tapes do halt, so a proof has
  to use what the real run keeps." No halt to 1.4e79 steps.

So forms and transitions (steps 1 and 2 of the plan for no. 177) are already proved here.

## Own results

1. **Rules checked** (`m188.py`): the states of the map occur in the right order in a plain run of the machine (1,060 states, 298,961 steps).
2. **Shape of the tape.** Almost all numbers are 1 (tape `(110)^n`). They form long runs, separated by single other numbers
   ("defects"), mostly 2 and 5. The state is a short list of run lengths. The right part is frozen for long times,
   like the frozen units of no. 177.
3. **Accelerated run** (`acc188.py`, `long.py`): works on run lengths; a cycle is applied many times at once only after it has been
   run symbolically with unknown run lengths. Checked against the plain map (1,047 states in order; run lengths at the first arrivals
   also agree with `map188.c`). **No halt up to a tape length of 1.7e307 cells** (9.7e307 map steps; each is at least one machine step).
4. **Arrivals.** The left stack is used up again and again. In the real run this always happens as `EL(1, [], ..)` ("L1") or
   `E0([], ..)` ("E0"): 1,418 arrivals (`arrivals188.txt`). The number of defects falls by 0 or 1 (sometimes more) per arrival and then jumps up.
5. **HALT condition** (`coin.py`, statistics on 37,970 random visits, not a proof). Before an arrival the left word is `1^n 0`; n falls by 2
   per round. Look at the critical moment when it has come down to `EL(0, [1, 0], ..)` or `EL(0, [1, 1, 0], ..)`, and at the
   number X on the right behind `0 1^b`:
   * X != 0 (X = 2 or 5 mostly): **no halt in 35,920 visits**;
   * X = 0 (the right run that is being consumed ends at exactly this moment), or the right end is reached there: **HALT in 388 of 796 visits, about 1/2**.
     The left word is then a new long word `1^k` or `1^k 2 0`; a second descent follows, and it ends in HALT for even k.
   All 388 halts were of this kind. (1,254 visits had no such moment; none of them halted.)
6. **Real run:** 435 critical moments (`realcoin.py`, tape up to 1e98 cells): X = 5 (226), 2 (208), 4 (1), **never 0**.
7. **How rare are the hits?** For a fixed right side the halting n are sparse, up to about one per doubling of n (`haltn_out.txt`):
   `E0([], 1^n 0)` halts within one visit for n = 3, 28, 117, 477, 1994, 4674 (n <= 6000). The plain machine confirms n = 3, 28, 117 (`rawhalt.py`).
   Hazard per visit about 1/n or less, while n grows geometrically: the sum over the future after 1e307 cells is far below 1e-300.
   **Heuristic verdict: probviously non-halting.**

## Comparison with no. 177

| | no. 177 (proved, FT7Pair.v) | no. 188 |
|---|---|---|
| tape | walls and frozen units | runs of 1 (`(110)^n`) and defects 2, 5 |
| forms, transitions | proved | proved (Lean, DeepMind) |
| end of a run | remainder 2, 4 or 6, always harmless | remainder 0 is dangerous |
| enough for a proof | inequalities between neighbours ("enough room") | the exact hit X = 0 must be excluded |

The proof of no. 177 therefore does not carry over directly. A possible route has two parts:
**(A)** prove "X != 0 implies the next arrival is L1 or E0" for all run lengths (looks like a finite lemma);
**(B)** show that X = 0 does not occur in the real run, i.e. a conserved quantity or residue that keeps X in {2, 4, 5, ..}. (B) is the hard part;
if X behaves randomly, no such invariant exists and the machine is a cryptid of the "exact coincidence" type.

## Files

`m188.py` map and check, `map188.c` fast plain map, `acc188.py` accelerated run, `long.py` / `arrivals188.txt` arrivals of the real run,
`haz.py` halting rate per visit, `haltn.py` / `haltn_out.txt` halting n, `coin.py` / `coin_out.txt` HALT condition, `realcoin.py` / `realcoin_out.txt`
critical moments in the real run, `trace.py` traces of halting visits, `rawhalt.py` / `rawhalt_out.txt` check on the plain machine.
