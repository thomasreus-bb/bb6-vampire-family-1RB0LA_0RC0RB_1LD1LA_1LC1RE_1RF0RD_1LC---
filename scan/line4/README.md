# Four holdouts that halt on one line: 9516, 12891, 97525, 151878 (31 Dec 2026)

None of them is a candidate in `bell_candidates.md`. busy-beaver-explorer reduced each to a map on a few block
lengths (N = total length, nearly constant, one block ratio moved by an expanding map). A machine halts
if and only if the ratio lands exactly on one line, so the chance per round is about const/N.

Question here: does something hidden keep the orbit away from the line? That would be a nonhalting proof.

| test | program | result |
|---|---|---|
| maps against direct simulation (3-6 million steps) | `maps.py`, `check.py` | agree: 250 rounds (151878), 152 (12891), 8,635 map states (9516), 321 passes (97525, 10 near the line not modelled) |
| joint residues mod M, size conditions dropped | `closure.cpp` | for every M from 2 to 400 and for 512, 625, 729, 864, 1024, 1296, 2048, 2187, 2401, 3125, 3888, 4096 a halting residue is reachable |
| hits of the halting line against the 32 neighbouring lines, random starts, N about 10^5, 10^6, 3*10^7 | `haz.cpp` | no visible bias |

For 97525 the residue search leaves out the passes near the line, so it is not exhaustive there.

Hits per unit of sum 1/N at N about 10^6 (halting line; statistical error about 0.007): 12891: 0.318 and 0.344 (two lines),
151878: 0.330, 9516: 0.247, 97525: 0.156 and 0.083 (two lines).
Expected halts per tenfold run length, with the growth of N per round: 12891 0.35, 151878 0.33, 9516 0.28, 97525 0.27.

**Assessment.** No obstruction found; this does not prove that there is none. As random models all four halt with probability 1,
but very late. Growth rates for 9516 and 97525 are taken from the explorer's runs; the growth column of `haz.cpp` is not
meaningful for these two.

`g2.py` compares six more holdouts with id 65140 (busycoq PR #176, `W28.v`): 98225, 140108 and 152797 differ from it in F0 only,
67116, 70169 and 132322 in F0 and one more transition. None of the six is covered by PR #176.

## The search program `hunt4.cpp` (31 Dec 2026)

Own program for all four machines, one thread per machine (each run is one chain, more threads for one machine do not help).
It needs a few MB of memory. The leading digits of P/N give the next 6 to 8 rounds as one step, a remainder gives all roundings.
Close to the halting line it makes single exact rounds. It starts from the states published by busy-beaver-explorer in Dec 2026
(these states are taken over, not recomputed).

```sh
g++ -O3 -std=c++17 -march=native -pthread -o hunt4 hunt4.cpp
./hunt4 test      # about 5 minutes, must end with ALL OK
./hunt4 bench     # speed and expected halts per week on this computer (about 30 s)
./hunt4 all       # the run; Ctrl-C stops, the same command continues.  Also single ids: ./hunt4 9516 151878
```

Files: `hunt4_<id>.ckpt` (state, saved every 10 minutes), `hunt4_<id>.near` (distance to the halting line at most 3), `hunt4_<id>.HALT`.
In every 2*10^9 rounds the last 5 million are repeated one by one; the program stops if the two results differ.

Tests: states found on the plain Turing machine; tables against single rounds (random starts and the real start states);
100 halts planted 200 rounds ahead for each machine, all found; published states and near misses of the explorer met.
Speed on a Xeon 2.1 GHz, one thread alone: 9516 3.9*10^8, 12891 7*10^8, 97525 3.7*10^8, 151878 1.0*10^9 rounds per second.
The unit "round" is the one of `maps.py`; for 9516 and 97525 it is not the wall or pass of the explorer.

### Distance to HALT

The second status line counts how often the run passed the halting line at a distance of at most 1000, 100 and 10 (0 is the halt),
next to the number the random model expects, and prints the smallest distance (`hunt4_<id>.dist`). Check on 150 random starts per machine:
counted / expected at distance <= 1000: 9516 45/48, 12891 78/65, 97525 44/51, 151878 102/98.
This tests the model. It is not a countdown: the distance is new at every pass, a small one does not bring the halt nearer.
