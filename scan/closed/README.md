# Closed-set search with few residues (30 Dec 2026)

Idea taken from the busycoq proof of nos. 75 and 106 ([`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v)): the tape returns to the form
`A u^n w` with n -> about 4n/3 and a short rest w. The next w depends on n only through n mod 6. The proof remembers only the parity of n, follows all residues that fit, and the set of pairs
(parity, w) is finite and contains no halt.

`close.cpp` does this for any 6-state machine: it finds the family `A u^n w` in the real run, finds the smallest M such that n -> n + M is uniform, tests the rule for much larger n
and follows the closed set. These are tests on numbers, not proofs.

## Results (146 candidates that are not green, and 274 other open machines of the list of 465)

* **Check:** no. 75 closes at 30,049 pairs, found without any hint (M = 6, 6 blocks become 8, parity kept).
* **No other machine closes.** `results.txt` has one line per machine. A rule was found for 34 machines (32 of them candidates); for 163 the program found no uniform rule and for 223 no family (or no result in time); there the method says nothing.
* No. 24 looked closed, but its rule changes with the size of n (false alarm; the test with large n was added because of it).
* Nos. 57, 59, 67, 105: a halt can be reached when the residues are free, after 6 to 34 Bells. This kind of proof is impossible there.
* Nos. 44, 81, 89, 96 and 51, 61, 71, 93 (two tables): the set keeps growing, 10^7 to 10^8 random Bells each without a halt. For the table of no. 51 a halting path is already known.
* **No. 82 has a second Bell inside the rest:** the rest is `0001 (010)^a 1 0^b E`; per outer Bell a grows by 1 and b shrinks by 2, then b starts again with about 3b/2 or 3b. The end word E acts as a stack: one
  variant pushes (depending on b mod 4), the other one pops. With free residues a halt (E = `10111`, b = 3 mod 4) is reached after 7 inner Bells (`s82.py`). So it is not a plain deterministic counter. In a model with random variants there is roughly one halt per 1,000 inner Bells (`mc82.py`, `mc82_long.py`; real run: `ev2.cpp`, `real82.py`): probviously halting. `inner82.py` (Python with gmpy2, needs `srv` = `srv.cpp` compiled) computes one inner Bell per step; 22 inner Bells, no halt.
* `unknown_rest.cpp`: only the first K cells of the rest are remembered, all behind is unknown; closed without reading the unknown part would mean "never halts", however long the rest gets. No machine passed.
* **Nos. 90 and 104:** the rest is a stack that grows. `bar.py` looks for entries that can never be removed. There are none: with chosen residues several stacks (up to 47 entries) are eaten completely. A proof for them needs
  real knowledge about the residues of the big number.
