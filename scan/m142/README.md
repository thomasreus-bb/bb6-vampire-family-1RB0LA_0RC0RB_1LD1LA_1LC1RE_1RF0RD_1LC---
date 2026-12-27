# No. 142: `1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF` (bbchallenge id 54516)

Analysis of 27 Dec 2026. Open, very probably non-halting. **In substance the same question as no. 153** (family F05, 40 machines, see [`../m186/`](../m186/)).

## What is known elsewhere (busy-beaver-explorer, 27 Dec 2026)

- A base-5 counter whose digits are defects in a background `0001`; one visit of the head adds 1 (Lean, `visit`).
- It halts exactly when state A reads `0 1 1`.
- The table of no. 153, started in state C, follows this run in the mirror (Lean, `WallsA`), so that this machine halts if and only if that run does.
  No. 153 itself (start in A) differs from it by one block that is 16 longer; both halt together as long as the first block is not used up (Lean, `halt_together`,
  with this condition; it held at all 2,500 returns to the left end that were computed).
- No halt in 10^2000 steps (Lean, `wall_far`). The first 150 blocks, followed to about 10^49 returns: a halt needs a difference between neighbouring blocks near 0 when a block runs out;
  the smallest one met on the way is 557,182,948. Estimated chance of a halt below 2e-8 (heuristic).
- busycoq (`Eqv_v3.v`): halts together with `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0LC---`.

## Own checks

- `m142.c`, 3e10 steps (`near142_3e10.txt`): no halt; A reads `0 1` three times, at steps 49,361, 7,013,086 and 200,235,416, each time followed by 0.
- No. 153 from state C (`../m186/fevents.c`): three such events in 3e9 steps, at 40,899, 5,841,208 and 166,848,676, with the mirrored surroundings.
  The ratios of the step numbers are 1.207, 1.2006 and 1.2001 (this machine takes 12 steps per word where the other takes 10).
- `rnd142.c`: random tapes of the same digits, 2,000 each, 1e7 steps: with gaps up to 3, 10, 30, 100, 300 words 198, 98, 43, 10 and 1 of them halt. The larger the gaps, the rarer a halt, and in the real
  run the gaps grow without end.

A simulation of weeks makes no sense here: the runs above already go to 10^2000 steps, and the chance falls with every new block.
