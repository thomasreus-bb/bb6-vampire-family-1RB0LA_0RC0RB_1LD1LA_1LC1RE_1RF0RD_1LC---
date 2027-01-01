# 126068 and 157718: does the proof of 56722 carry over? (1 Jan 2027)

**Not as it stands.** All three machines have the same table (after renaming and mirroring): 56722 starts in A, 126068 in B, 157718 in C of
`1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE`. The rules in busycoq `verify/OddReturns.v` (ccz181078) do not use the start state and hold for all three.
Specific to 56722 is that its run reaches a repeating pattern after 150,000 rounds (a round: from left end to left end). Both others are open.

| start | rounds computed | pattern of the proof |
|---|---|---|
| A (56722) | 330,570 | reached between rounds 111,000 and 138,000 (the proof uses round 150,000); then the fixed part grows steadily |
| B (126068) | 1,212,193 | not reached |
| C (157718) | 101,822 | not reached |

B and C stopped inside one very long round (more than 200 million numbers on the tape; memory limit of 8 GB).

## A second state

In the runs of B and C the front of the tape repeats with period 240 rounds, but only over about 70 to 160 numbers, and this part does not grow. Behind it the
tape is irregular. 63 random small start words of the same table, 30 to 40 s each:
38 reach the growing pattern, 15 were in the second state at the end, 10 in neither. None of the 38 was seen in the second state before.
So B and C probably stay in the second state (observation, no proof), and the periodic argument of `OddReturns.v` would not apply.

## Another way: a rule for the allowed words

- None of the 63 starts halted or met a case without a rule.
- `pass_all.cpp`: one pass over a word made of odd numbers, even numbers and the single 0 (numbers up to 5) never fails, all words up to length 7.
- It can fail only with the helper form t2 (1 1 0, written during a round), e.g. right behind `s1 1`. Such cases do exist:
  `rounds_all.cpp` finds them for a few artificial start words with several single 0 close together (6 of 699,840 words of length 7).
- A proof that t2 never gets to a bad place would settle all three machines without any period. A first automatic try (`abs.cpp`: the first k numbers and all
  neighbourhoods of k+1 numbers, k up to 6) does not close: it stops at words that were never seen in a real run, or gets too large.

## Checks

`odd.cpp` is an own C++ version of the rules. Its states occur in the same order in a direct simulation (`dir.cpp`, first 700 left-end visits;
236, 234 and 273 rounds for A, B, C).

    g++ -O3 -march=native -pthread -w -o odd odd.cpp && ./odd B 1000000 1      # start state, rounds
