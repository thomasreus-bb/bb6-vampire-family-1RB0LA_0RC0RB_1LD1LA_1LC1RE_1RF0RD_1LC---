# No. 116 `1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB`: Bells as overflows of a counter (30 Nov 2026)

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
- A new X (`1^4 0^2 1^2 0^2 1^2 0^2`) goes through `10.2` (turn) and `6` (pass) to `4` and joins the cycle at S6
  (27 cases each).
- When defects meet, words with several defects appear (for example `4.4.4.4`, `12.4.4`, `4.12.4.12`); these are
  collisions and are not yet described by rules.

Open:
- the bookkeeping of the shifts (the defect start moves 26 cells per cycle; how this matches the speeds in blocks per
  Bell, which are measured from the right end, still has to be worked out);
- exact rules for collisions and for the end word (merging of a defect into E);
- with these, a simulator that works on the digits directly (much faster than sweep by sweep).

## Tools
- `macro116.c`: macro simulator (blocks of 20 cells, runs, chain steps, outer blocks simulated cell by cell so that
  records are exact). Bell starts agree with the direct simulation (checked up to Bell 48, 6.2·10⁹ steps).
  Reached Bell 68 at 3.4·10¹¹ steps; from there about a minute or more per Bell.
  `gcc -O2 -o macro116 macro116.c; ./macro116 1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB 68 20 > bells_raw.txt`
- `decode116.py`: writes the tapes with B, X, Y, E (`python3 decode116.py bells_raw.txt 20`).
- `ledge.c`, `sweep.c`: direct simulation, left records with the tape, and the reach of every sweep.
- `digits116.py`: the transition table of the defects.
