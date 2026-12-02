# `bell116.c`: Bell-level simulator for no. 116 (1 Dec 2026)

`1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB`

```
gcc -O2 -o bell116 bell116.c          # needs big.h in the same folder, no other library
./bell116 -n 1000 > bells.txt         # Bell starts 1..1000 with exact step counts and tapes
./bell116 -n 1000 -q                  # only steps, sweeps and width per Bell
./bell116 -n 100 -w                   # check mode: every sweep on a TM window, no formulas
```

Output line per Bell start: `BELL n steps=… sweeps=… width=… quick=… run=… maxrun=… : B^g1 u1 B^g2 u2 …` with u = X, Y, E or a raw word.

**HALT indicator** ([`closure116.md`](closure116.md)): `quick=1` if the leftmost defect is closer than 12 blocks to the left end
(a "quick Bell"), `run` = quick Bells in a row, `maxrun` = longest run so far. Up to Bell 1200 the longest run is 1;
the halting derivations of the closure analysis need ≥ 4. A run ≥ 3 is reported on stderr, and the summary at the end
gives the number of quick Bells and the longest run.
`steps` is the exact step at which the head reaches the new leftmost cell in state B.
If the machine halted inside any computed window, the program would print `HALT reached inside a window`
and stop; if any check below fails, it stops with a message (it never continues on an unchecked rule).

## Results
- Bells 1–1200 in 12.7 minutes (`bells_bell116.txt`). No HALT, every window certified.
- Bell 1000: 9.06·10⁹⁵ steps, tape width 1.29·10⁴⁸ cells, 84 defects.
- Bell 1200: 4.28·10¹¹⁴ steps, width ≈ 10⁵⁸, 104 defects.
- Bell 2170 (run by Thomas Reus on his own computer, 1 Dec 2026, about 1¾ hours): 2.42·10¹⁹⁷ steps, width 6.70·10⁹⁸; no HALT, empty error log; 71 quick Bells in Bells 1201–2170, longest run 1.
- Bell 3000 (same run, finished 2 Dec 2026): 5.19·10²⁶⁷ steps, width 8.28·10¹³³; no HALT; 133 quick Bells in Bells 1201–3000, longest run 1.
- Check: identical tapes, step counts and sweep counts with the window-only mode (`-w`) for Bells 23–100, and
  identical with `dsim116.c` / `bs116.c` (Bells 23–112 / 23–85).
- The number of defects grows about linearly (≈ Bell number / 11), so the time per Bell grows slowly; numbers
  are exact big integers (2,560 bits, enough up to about Bell 8,000; increase `NL` in `big.h` for more).

## Why the formulas are correct (computer-assisted argument)

**1. Shift rules (checked at every start).** Over a run of blocks `B = 1^8 0^2` the head moves block by block:

| rule | situation | state at each block boundary | steps per block |
|---|---|---|---|
| F | head goes right into untouched blocks | D | 30 |
| RN | head comes back over converted blocks (normal sweep) | B | 76 |
| RR | head comes back over converted blocks (Bell sweep) | A | 38 |

The program runs the TM over 30 blocks and checks, for two consecutive boundaries, that the state and the 20
cells around the boundary are the same up to a shift of 10 cells and that the head stays inside these 20 cells in
between. By determinism this is a translated cycle: the rule holds for any number of blocks.

**2. Window lemma.** A sweep is computed on a window in which every block run longer than GT = 12 blocks is cut
to 12 blocks. For every cut run the program checks during the run: the head reaches the boundary 3 blocks into the
run for the first time in the canonical F context; after it has reached the far end, it reaches the boundary 3
blocks before the end for the first time in the canonical RN or RR context; it comes back to the first boundary
and never touches the middle of the run again. Then the real run (any length ≥ 12) does exactly the same: the
part before the first canonical point and after the second one is identical, and in between the shift rules
apply. The real result has the run longer by the same number of blocks, and the step count is larger by
(30 + 76) or (30 + 38) steps per extra block. Windows that fail the check stop the program.

**3. Isolated defects are automata.** For a defect word u the program runs one certified window
`left end · B^12 · u · B^12 · S3`. Because the head always enters and leaves the runs around u through the canonical
contexts, the result does not depend on the neighbours as long as the gaps are ≥ 12 blocks: u goes to a word u',
moves by a fixed number of cells, the head passes or turns, and the steps of a sweep are
`106 · (blocks crossed) + Σ constants of the defects reached`. Following u → u' → … gives a finite tail and a
cycle (for X/Y the 7-cycle of the README, 2 passes per cycle). The end word E turns once and then passes
(this pass is the Bell sweep).

**4. Counter arithmetic.** In a normal sweep the head crosses the left gap, and every defect it passes sends it
to the next one. So: sweeps = arrivals at defect 1, arrivals at defect i+1 = passes of defect i, and the Bell
sweep is the first pass of E. For n sweeps the program computes, with exact integers and the periodicity of the
automata: the arrivals and passes of every defect, the new positions, and the step count (sum over all gap
crossings of the current gap length, computed in closed form over full periods). The closed formulas in
`bell_rules116.py` (7p/2 arrivals etc.) are the special case for X and Y.

**5. Safety.** Formula steps are only used while all gaps stay ≥ 12 blocks during the whole step (conservative
bound: largest backward move of the right defect and largest forward overshoot of the left one), while the left end
is in its normal form, and only for defects whose automaton has been computed. Everything else — the new defect at
the left end after each Bell, collisions, the merge into E, the Bell sweep itself, unknown words — is done sweep
by sweep on certified windows, i.e. by the TM itself.

Limits: this is an argument checked by the program, not a formal proof; it is as good as the code (about 530
lines) and has not been checked in Rocq. It does not decide HALT for all time: it only shows that up to the
computed Bell no halting configuration occurs.
