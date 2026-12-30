# Nos. 80, 91, 108: search for a halting level (29 Dec 2026)

One table, three start states. The runs are sequences of *levels* (b, tail). In the
[busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/blob/main/holdouts/1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB/LEVELS.md) the levels were
decoded, a level that halts was found (Lean), and about 40 million levels of each machine were followed without a halt; no saved state is published. Chance of a halt there: about
6·10^-9 per level (model with random digits, not a proof).

`hunt80.cpp` is an own program after the published rules. It needs 3 to 5 GB instead of 10 to 12 GB: the states of the digit reader are kept in tables of fixed size,
states that do not fit are simulated on the spot, and words with the same future are merged. It saves its state every 10 minutes and on Ctrl-C.

```sh
sudo apt install g++                     # once
g++ -O3 -std=c++17 -march=native -pthread -o hunt80 hunt80.cpp
./hunt80 test                            # about 2 minutes, must end with ALL OK
./hunt80 bench -s 300 -n 60              # speed on this computer
./hunt80 108 -n 60                       # the run; Ctrl-C stops, the same command continues.  Also 80 and 91
```

`-t 6` uses 6 threads, `-n 60` keeps up to 60 million states (3.5 GB, used only as they come up), `-r 1500` is the table (1.5 GB). In the file `hunt80_108.ckpt` is everything that is
needed to continue, also on another computer (up to about 30 MB). If the program prints `*** HALT`, keep the output and the files.

## Checks

* first level of each machine found on the plain machine (steps 4,433,865, 8,052,191 and 54,698,596);
* 16 levels equal to the plain machine, further levels equal to a simulation visit by visit, the known halting level is found;
* fast reader against slow reader on 300 random numbers (7·10^8 digits);
* no. 108 up to level 60,000 with different table sizes and numbers of threads, and stopped and continued in between: same result; the program without AVX-512 agrees at level 50,000;
* b is followed a second time modulo 2^61 - 1.
* **To compare with the explorer** (first 40 million levels): no. 108 has 95,614,118 digits and 11,407,388 counters at level 40,020,093; no. 80 has 95,010,208 and 11,335,102 at level 39,767,879;
  no. 91 has 95,665,826 and 11,414,034 at level 40,043,760. Use `-l 40020093` to stop there (or one level later, some rules take two levels at once).

| no. | level | counters | digits of b | check number |
|---|---|---|---|---|
| 108 | 50,000 | 14,393 | 119,709 | 700652667293461145 |
| 108 | 60,000 | 17,257 | 143,672 | 1110767156191953050 |
| 108 | 40,020,093 | 11,407,388 | 95,614,118 | 1601552426033584140 |
| 80 | 20,000 | 5,708 | 47,745 | 2205270394466662210 |
| 91 | 20,000 | 5,612 | 47,595 | 1612524573933104882 |

## Runs

* **No. 108, 30 Dec 2026 (Thomas Reus, notebook with i5-1135G7, 4 threads):** level 40,020,093 after 28.34 hours, 5.454·10^14 digits read, **no halt**. Counters and digits of b are
  exactly those of the busy-beaver-explorer, so its first 40 million levels are confirmed by an independent program. The run goes on from there.

## Distance to HALT (30 Dec 2026, question of Thomas Reus)

* *Smallest number of levels to a halt if the digits are free* (as D for the vampires): useless here. From the counter tail S the way is always counter -> tail B(17) -> halt, so this number is about
  the same at every time and never says anything about the run.
* *Near misses:* a counter can leave the tail B(u) = `1001111011110 (111100)^u 1111000111`. All odd u >= 17 that were tried halt, u <= 15 does not. The program now counts these tails and prints the
  largest u so far (second line of each status, file `.near`). It counts from the level where this version was started.
* No. 108, levels 0 to 977,600 (278,946 counters):

| u | 1 | 3 | 5 | 7 | 9 | 11 | 17 (halt) |
|---|---|---|---|---|---|---|---|
| count | 32,005 | 185 | 36 | 11 | 1 | 2 | 0 |

A step of 2 in u costs a factor of about 4 to 5. This tests the model, but it is not a countdown: every counter starts anew, a large u does not bring the halt nearer.

## Time

The digits to read grow like the square of the level: about 0.34 L^2, that is 5.5·10^14 for 40 million levels and four times as much for 80 million. Measured here on 2 cores (Xeon):
2.6·10^9 digits per second after 9 minutes and still rising. So at 4 billion digits per second 40 million levels take about 1.6 days and the next 40 million about 4.7 days, for each machine.
The numbers of `bench` on the own computer replace this estimate.
