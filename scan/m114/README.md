# No. 114: `1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC` (bbchallenge id 279)

Analysis of 27 to 29 Dec 2026. Open. **The countdown that started at 131,245,843,096 has been computed to its end: no halt.** A new counter
with about 2.1e11 binary digits has started; its end cannot be reached by computing. The machine probably halts sooner or later (heuristic).

## Result (29 Dec 2026)

- The counter is used up after 262,492,070,047 rounds. The machine does not halt there; 12 events later it starts a new countdown from a number with about 2.1e11 binary digits (`result.txt`).
- So there is no halt in the first 10^(6.3e10) steps (computed, not a formal proof; the numbers themselves are that long, the real number of steps is about the square, 10^(1.3e11)).
- Run: 472 blocks, 28 Dec 16:43 to 29 Dec 09:02, 16 h 19 min on 2 cores with 8 GB; largest number 18.3 GB (`run_log.txt`). Every large product and every file was checked modulo 2^61 - 1, no error.
- The last part (from counter 4,739,779,883 on) was computed a second time with other block and FFT sizes: same last state, same end. The earlier part was computed once.

## What is known elsewhere

busy-beaver-explorer, folder `holdouts/1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC` (state of 27 Dec 2026):

- The tape is two growing blocks and a list of counters. The machine halts if and only if an explicit map on 13 kinds of events stops (Lean, `halts_iff`).
- A counter counts down. When it is used up, the machine either halts or builds a new, much larger counter. The first countdown ended at
  step 2.995e23 without a halt; the present counter started at 131,245,843,096.
- No halt before this counter is used up (Lean, `events_safe`), and no halt in 10^65,293,406 steps (Lean, `no_halt_long`).
- For a random number the countdown ends in a halt with chance exactly 1/9 (Lean, `share`). The end of the present countdown is called out of reach there (`HALTING_ODDS.md`).

DeepMind (cryptids): a reduction to a Collatz-like map, `IsCryptid` certificate.

## Own checks

- `chk.py` with `raw.c`: the event map (translated line by line from the explorer's `EvState.lean` by `evmap.py`) against the plain machine: the first 17
  events of the blank run in order, and 400 random small configurations, all equal, 10 of them halting.
- `finish.py stat 20000`: ends of countdowns from random 700-bit numbers, counter 1, 3, 10, 40: halting share 0.113, 0.114, 0.113, 0.112
  (sampling error 0.002; 1/9 = 0.111).

## The countdown can be computed

While the counter lasts, the explorer's map is a walk on two numbers n, p (table T, `walk.py`). Two observations make it much cheaper:

1. **One number is enough.** After a round k4 -> k4 always n = 2p + c with c = 1 or 3. From one such point to a later one the map is
   p = x + 2^e u -> y + A u: one factor A instead of a 2 x 2 matrix (3 products per level instead of 16).
2. **Only the digits that still matter are kept.** A round uses 1.83 bits on average. Digits that cannot be read before the counter is used up are dropped.

Amount of work for the whole countdown: 2.63e11 rounds, 4.81e11 bits used, largest number about 18 GB.

`drv.c` does it: one block of 2^30 bits after the other (`eng2.h`), each applied to the long number from file to file, every large product
checked modulo 2^61 - 1, a checkpoint after every block. `fin.py`, `finish.py`: the last rounds and the decision.

Checks of the program:

- counter 300,000, 587,959 rounds: equal to the walk made round by round (all kept digits, form, counter);
- counter 30,000,000, 60,009,258 rounds: two different block sizes and FFT sizes give the same last state;
- ten counters from 100,000 to 112,000: the same end as the round-by-round walk; 13 other small counters run through the whole chain: 2 of them halt.

## What a long simulation can bring

- Before the run: chance 1/9 for a halt at the end of the present countdown, 8/9 for a new counter. The second case happened.
- Now: nothing more. The new counter needs about 2^(2.1e11) rounds.
- Only the end counts; nothing can be learned from a part of the countdown.
- If every later countdown again has chance 1/9, the machine halts sooner or later (heuristic).

## Files

`build.sh` (FLINT 3.3.1 with `flint-3.3.1.patch`: AVX-512 vectors, multiplication by a fixed number with a stored transform, two threads), `drv.c`, `eng2.h`, `blk.h`
(engine), `run_log.txt`, `result.txt`, `endev.py` (the run and its last events), `walk.py`, `ren.py` (table, one-number form with checks), `cmpw.py`, `pure.py` (comparisons), `evmap.py`, `raw.c`, `chk.py`, `fin.py`, `finish.py`.
`evmap.py` reads the explorer's `EvState.lean` (path in the variable `EVSTATE`).

    ./build.sh build && cd build && mkdir run
    GLIBC_TUNABLES=glibc.malloc.hugetlb=1 ./drv run 131245843096 1.6777216e7 25 8 2e8 2e5     # can be stopped and started again
    python3 finish.py run
