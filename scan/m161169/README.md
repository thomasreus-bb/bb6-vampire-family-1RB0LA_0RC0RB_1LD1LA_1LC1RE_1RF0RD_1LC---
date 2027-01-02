# Holdout 161169 `1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE`: does it halt after about 6*10^54 steps? (31 Dec 2026)

Candidate no. 191 in [`bell_candidates.md`](../bell_candidates.md#191). busy-beaver-explorer (26 Dec 2026) read the run as passes on two numbers, found that a halt can only come from a rare
*restart*, and predicted a halt at the restart N = 2,270,368,501,379,637,189, q = 3. **Status: predicted, not decided.** Missing there: the proof that the run
gets to this point, because an unknown restart could lead it away. Its search covered part of the cases (chains of up to 38 bits).

**The map.** At an event the tape is `(10)^x 0^y`; N = x + y/2 - 2, q = y/2, p = N - q - 2 = 2^j u (u odd). j > q+1: restart. Else T = u+q+2-j = 2^r w (w odd) and
the next event is (N+2+r, (w+5)/2). For odd p this depends on N alone, so runs merge.

**Own checks**
* map against the plain machine: 157 passes agree (`pass.py`);
* restart rules on small restarts of the plain machine (`rest.cpp`): buffer 2 mod 3 halted in 82 of 82 cases, buffer 0 mod 3 merged as described in 63 of 63;
  25 cases without a result (step limit or a run-away tape); buffer 1 mod 3 goes on or halts (14 / 16);
* complete list of restarts behind all N0 <= 1.66*10^14 (forward search, 1.2*10^11 nodes, 13 minutes on 2 threads): 14 restarts (`restarts_to_1.66e14.txt`).
  Up to 2^36 a backward search from the restarts (`back.cpp`) gives the same list, up to 2^28 also a one-by-one search;
* which of the 14 lie on the run (`hit.py`): all states in which a run can enter a window before the restart are followed, they all fall together.
  Only N = 2,497,093 and N = 164,917,633,293,320 are met, the two the explorer knew;
* the predicted last restart: **every run that enters the window before it meets it** (windows 3,000, 100,000 and 1,000,000 before), its buffer
  141,898,031,336,227,325 is 2 mod 3 (`win.py`).

**What is missing.** The complete list of restarts between 1.66*10^14 and 2.27*10^18. If none of them lies on the run, or the run halts at one, the machine halts.
A restart on the run that leads past the last one would destroy the prediction.
Also taken over from the explorer: the rule for the second restart (buffer 1 mod 3), and its Lean theorem that the last restart halts.
The result would be a computation, not a formal proof.

**The search.** `restarts161.cpp` (AVX-512) does it: about 1.8*10^14 nodes (extrapolated), 10 days on the 2 threads used here. The work is cut into 16,777,216
independent parts, so it can be shared between any number of computers.

```sh
g++ -O3 -std=c++17 -march=native -pthread -o restarts161 restarts161.cpp
./restarts161 test            # must end with ALL OK
./restarts161 bench           # 30 s: expected total time on this computer
./restarts161 run             # Ctrl-C stops, the same command continues
./restarts161 run 0 4194304    # only a quarter of the parts, for sharing
```

Send or keep the file `restarts161_*.ckpt`; it holds all restarts found and which parts are done.
