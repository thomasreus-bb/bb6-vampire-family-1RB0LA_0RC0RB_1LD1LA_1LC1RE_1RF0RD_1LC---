# No. 116 `1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB`: Bells as overflows of a counter (30 Nov / 1 Dec 2026)

## Tape structure
At the start of a Bell the tape is a long sequence of base blocks with a few defects:

- B = `1^8 0^2` (base block), X = `1^4 0^2 1^2 0^2 1^2 0^2`, Y = `1^4 0^2 1^4 0^2`, right end word E = `1^4 0^2 1^4`.
- Example (Bell 48, 6.18·10⁹ steps, width 77,110): `B^1351 Y B^3786 X B^1806 Y B^675 X B^55 Y B^29 E`.
- The list of the first 68 Bell starts is in `bells_decoded.txt` (raw runs in `bells_raw.txt`).

## Sweeps
In every sweep the head runs from the left end to the right and back; the left end grows by 2 cells per sweep
(arrival in state A, 7 steps later D). The head does not cross the whole tape: it turns at one of the defects.

**Bell start** = the head reaches a new leftmost cell in **state B** (instead of A). The left end then grows by 4 or
8 cells at once and a new defect is created there. Exactly one sweep earlier the head has reached the right end of
the tape and extended it (+3 cells, sometimes +7); this holds for all 24 cases from step 3,300 to 3·10⁷.

## Digit rule (from the direct run up to 3·10⁷ steps, `digits116.py`, table in `digits_table.txt`)
Every defect is a digit with a cycle of 7 states. When the head arrives at a defect, the defect moves to its next
state; in two of the seven states the head passes on to the next defect (carry), otherwise it turns back:

| state (word) | head | next state | shift of the defect start (cells) | count |
|---|---|---|---|---|
| S1 = `1^4 0^2 1^4` (Y) | turns | S2 | −2 | 597 |
| S2 = `1^12` | **passes** | S3 | +8 | 530 |
| S3 = `1^4 0^4 1^4` | turns | S4 | +8 | 534 |
| S4 = `1^4` | turns | S5 | −2 | 529 |
| S5 = `1^16` | turns | S6 | +8 | 518 |
| S6 = `1^4 0^2 1^12` | turns | S7 | −2 | 568 |
| S7 = `1^20` | **passes** | S1 | +8 | 529 |

No exception was seen for a single defect in this cycle. So the tape is a counter in which each digit passes the
carry 2 times in 7 arrivals: on average a carry reaches the next defect every 3.5 arrivals. This explains the
factor ≈ 3.5 between the Bell-to-Bell speeds of neighbouring defects (2, 7, 28, 98, 345, ≈ 1,212 blocks per Bell
for the defects of rank 1, 2, 3, … from the right end, measured in `bells_decoded.txt`). A Bell is a carry that runs
through all defects to the right end.

Other transitions (rare in this run):
- A new X (`1^4 0^2 1^2 0^2 1^2 0^2`) goes `4.2.2` (turn) → `10.2` (turn) → `6` (**pass**) → `4'` (turn) → S6.
  `4'` is a `1^4` with two extra zeros in front; unlike S4 it goes directly to S6 (shift −4).
- When defects meet, words with several defects appear (for example `4.4.4.4`, `12.4.4`, `4.12.4.12`).

## Exact rules (1 Dec 2026)
All rules below were derived by running the TM on small windows (`local116.py`) and are confirmed by the fast
simulator `dsim116.c`, which agrees with the exact simulators Bell by Bell (see the check below).

**Shift bookkeeping.** A turn keeps the end of the word fixed modulo 10; a pass moves the end by ≡ 8 (mod 10), and
the next defect, which then gets an arrival, moves its start by the same amount. That is why the blocks between
defects stay clean. Over one full cycle a defect start moves +26 cells (to the right).

**The end word E is a digit, too.** E = `4.4` at the right end: the first arrival turns (`4.4` → `12`, −2), the
second one passes and reaches the end of the tape. So in every Bell interval the rightmost defect has to pass on
exactly 2 carries, and the head reaches the right end exactly once.

**Bell sweep.** In the sweep that reaches the right end, every defect passes and the head comes back in a different
mode (it ends in state B at the left end = Bell start). The passing words then become
`12` → X (`4.2.2`), `20` → Y (`4.4`), E `12` → `4.4`, each shifted +5, and the right end grows by 3 cells.
So at a Bell start every defect is X or Y: X = it passed from S2, Y = it passed from S7.
(On the way back a block costs 68 steps instead of 106.)

**New defect.** The sweep after a Bell start writes a new defect S6 = `4.12` directly at the left end (no blocks in
between). Then the sweeps continue; the left end moves 2 cells per sweep and 3 cells in the Bell sweep:
`lo(n+1) = lo(n) − 2·S − 3`, S = number of sweeps = arrivals at the new defect.

**Bell-to-Bell map (no collision).** Let p_k be the number of carries that defect k (counted from the right) must
pass on in this Bell interval: p_E = 2 for the rightmost defect, and p for the next one to the left is the number
of arrivals of its right neighbour. Then (`bell_rules116.py`, checked against the automaton for p < 2000):

| type at the Bell start | arrivals for p carries | new type | shift of the start (cells) |
|---|---|---|---|
| Y, p even | 7p/2 | Y | 13p − 3 |
| Y, p odd ≥ 3 | 7(p−1)/2 + 2 | X | 13p − 10 |
| Y, p = 1 | 2 | X | 3 |
| X, p even | 7p/2 − 1 | Y | 13p − 11 |
| X, p odd ≥ 3 | 7(p−1)/2 + 1 | X | 13p − 18 |
| new S6, p even | 7p/2 − 3 | X | 13p − 17 |
| new S6, p odd | 7(p−1)/2 + 2 | Y | 13p − 10 |

Example: the rightmost Y has p = 2 → 7 arrivals, shift 23, stays Y; relative to the right end (+3) it moves 20 cells =
2 blocks per Bell. The next one (X) gets p = 7 → 22 arrivals, shift 73 (7 blocks per Bell relative to the end), and so
on: the arrivals grow by a factor 3.5 per defect, which gives the speeds 2, 7, 28, 98, 345, ≈ 1,212 blocks per Bell.
These formulas predict the next Bell tape exactly whenever no two defects meet.

**Collisions and merging into E.** Because the speeds grow to the left, a defect catches up with its right
neighbour; the new defect at the left end does so most often. When two defects are less than a few blocks apart they
form one word, which evolves by the TM itself (in `dsim116.c` this is done exactly on a window); usually they end as a
single X or Y, so the number of defects stays small (2–11 up to Bell 112). The rightmost defect merges with E
in the same way (`Y E` → E with a longer gap behind it).

**Extra Bells.** Some collisions (word `11110011110111100` = `4.4.4.1…` near the left end) send the head back in the
Bell mode without reaching the right end. Then a Bell start occurs in the middle of an interval and a second one
follows after a few sweeps (Bells 37/38/39, 74/75, 77/78, 86/87, 93/94, 99/100, 107/108). The tape at such a Bell
start contains intermediate words.

## Fast simulator `dsim116.c`
Sweep by sweep, but every sweep is computed on a short window: the left end, the defects the head reaches, one
guard defect, and every block run shortened to 12–14 blocks (same length mod 3). The result is mapped back, removed
blocks are added again, and the step count gets the measured cost per removed block. Windows are memoised.

- Check: identical tapes at every Bell start and identical step counts compared with the backsymbol simulator
  `bs116.c` for Bells 23–85 (`cmp116.py`; the only differences, ±2 steps at Bells 84/85, come from the 13-digit
  output of `bs116.c`), and identical step count and left end for every one of the 1,733 sweeps from Bell 22 to
  Bell 29 compared with the direct simulation.
- Speed: Bell 84 (1.4·10¹³ steps) in 8 s, Bell 112 (1.8·10¹⁵ steps, width 5·10⁷) in 55 s (`bs116.c` needs hours
  for Bell 85).
- `gcc -O2 -o dsim116 dsim116.c; ./dsim116 init_after_bell22.txt 90 > out.txt; python3 dec_dsim116.py out.txt`
- Results: `bells_dsim116.txt` (Bells 23–112), `bells_bs116.txt` (Bells 8–85 from `bs116.c`).

Last Bell computed: Bell 112 at 1,846,566,433,083,106 steps, width 49,596,512:
`B^1263958 X B^392083 Y B^894629 X B^1934482 X B^61668 Y B^354814 X B^15938 X B^22625 X B^6253 Y B^12089 X B^752 Y B^344 E`.

## Tools
- `closure116.c`, `real116.c` (+ `bell116_lib.c`): closure analysis and real cluster list, see [`closure116.md`](closure116.md).
- `bell116.c` (+ `big.h`): Bell-level simulator with the closed counter formulas and certified TM windows for everything else; Bells 1–1200 in 13 minutes, see [`README_bell116.md`](README_bell116.md).
- `dsim116.c`, `dec_dsim116.py`, `cmp116.py`: fast simulator, decoder, comparison with `bs116.c` (see above).
- `bs116.c`: exact backsymbol macro simulator (`./bs116 <TM> <bells> 240`), `decbs116.py` decodes its output.
- `local116.py`: derives the digit table by running the TM on small windows; `bell_rules116.py`: closed-form rule.
- `macro116.c`: macro simulator (blocks of 20 cells, runs, chain steps, outer blocks simulated cell by cell so that
  records are exact). Bell starts agree with the direct simulation (checked up to Bell 48, 6.2·10⁹ steps).
  Reached Bell 68 at 3.4·10¹¹ steps; from there about a minute or more per Bell.
  `gcc -O2 -o macro116 macro116.c; ./macro116 1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB 68 20 > bells_raw.txt`
- `decode116.py`: writes the tapes with B, X, Y, E (`python3 decode116.py bells_raw.txt 20`).
- `ledge.c`, `sweep.c`: direct simulation, left records with the tape, and the reach of every sweep.
- `digits116.py`: the transition table of the defects.
