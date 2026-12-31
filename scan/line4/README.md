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
