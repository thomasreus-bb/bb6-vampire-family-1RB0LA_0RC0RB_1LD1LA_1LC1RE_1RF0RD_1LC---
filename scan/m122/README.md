# No. 122 past the first even width (29 Dec 2026)

`1RB0LD_1RC0RF_0LD0LE_1RF1LC_0LB1LE_0RA---` (bbchallenge id 18251). Question: what happens after the first block that ends at a digit of even width
(about 2^31,179 visits of the left end), where the regular pattern of remainders breaks?

Rules used: the list rule and the small list of the
[busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0LD_1RC0RF_0LD0LE_1RF1LC_0LB1LE_0RA---) (trips proved in
Lean there; the small list measured there). All programs here are own ones. Nothing here is a proof in Lean.

A *visit* is a visit of the left end. u of a block: visits until it runs out. A block that runs out multiplies u of everything on its right by 4; blocks on its left are
not affected.

| file | what it does | result |
|---|---|---|
| `own_list.cpp` | the small list with its first blocks | 430,745 blocks at visit 3,178,918 |
| `chain.py` | chain of first blocks, exact integers | even width 26 after 6,931 first blocks, about 2^31,179 visits; the block after it has 2 mod 4 copies and is used up near visit 2^31,190; 1,612 of 17,194 old blocks left, all with u = 6,234,536 mod 4^12 when 14 copies are left (the same residue even mod 4^380) |
| `beyond.py`, `beyond2.py` | another method (tree of run-out times), and on past the break | same break; no second such moment until all old blocks are used up: 2^34,460 visits (17,194 blocks), 2^80,045 (40,000), 2^160,025 (80,000): about two binary digits per block |
| `trip.c`, `sim.py` | exact simulator for lists: single trips on the plain machine, many trips by base-4 counting | 378,583 trips equal to the plain machine on 600 random lists, 15 of them halt on both |
| `closure.py` | all possible newest blocks at the dangerous moment: any number of older blocks may run out at any visit where their clock is 0 mod 4 | 264 forms for the blocks of the last 12 visits, 4,689 for the last 28 |
| `moment.py`, `moment2.py`, `irr.py` | every form through the dangerous moment (24 to 30 visits), also with one or two older blocks running out during it | 16,833 cases, **no halt**, always the same result: one irregular block (remainder 1 mod 6), all else regular |
| `after.py` | such lists 70 visits further | 2,000 lists, no halt |
| `inner.py`, `inner2.py` | an irregular block runs out at place P behind the first block | halts: P = 1: 106 of 3,000; P = 2: 7 of 4,000; P = 3, 4, 5: 0 of 3,000 each |

`run.sh` repeats everything.

## Reading

* The dangerous moment near visit 2^31,190 does not halt the machine. `closure.py` does not need to know which form the real run has: all of them pass.
  Assumed: the clock of the older blocks is 0 mod 4 when they run out (true in the direct run away from the ends of first blocks), z <= 4 at once (more only makes
  the newer blocks longer), long blocks count only through their remainder.
* After it the first blocks are regular again and no new moment of this kind can come from regular blocks. The next danger is the irregular block itself, and in the
  tests it halts only next to the front (place 1 or 2).
* It stands near the right end behind something like 2^31,000 other blocks (figure of the explorer). If each of them costs two binary digits, as measured for the first 80,000, it gets to the front only after
  about 2^(2^31,000) visits. This last number is an estimate, not a computation.
* So the machine stays open. The question is moved from 2^31,190 visits to a time that cannot be written with ordinary exponents, and what the list looks like there is not known.
