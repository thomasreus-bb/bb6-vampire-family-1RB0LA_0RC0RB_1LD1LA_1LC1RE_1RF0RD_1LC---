# Search for new Bell machines among the open holdouts that are no candidates (31 Dec 2026)

All 277 machines checked were run and looked at as space-time diagrams (`st.cpp r`, 800 rows, until the tape is 1001 cells wide); growth of both tape ends was
measured over 10^9 steps (`st.cpp m`, results in `measure.txt`). The choice below was made by eye; the measure alone is too generous and misses
Bells without a pause at the end (104920, 180047). **Proposal only: none of these is entered in `bell_candidates.md` yet.**
"Halt chance" is the estimate of busy-beaver-explorer (29 Dec 2026), a model and no proof.

## Group A: regular Bells

| id | machine | related | halt chance (explorer) |
|---|---|---|---|
| [180047](diagrams/180047.png) | `1RB1LD_0RC1LE_1RD0LA_1RE0RF_1LF0LC_---1LB` |  | no model |
| [104920](diagrams/104920.png) | `1RB0LC_0RC0RF_1RD0LE_1LA1RA_1LC1RB_0RB---` | same table as 149506 | no model |
| [149506](diagrams/149506.png) | `1RB1LB_1LC0RE_0LE0LD_0LC---_1LA0RF_1RE1LC` | same table as 104920 | no model |
| [39050](diagrams/39050.png) | `1RB0RE_1LC0LE_---1LD_1LE1LB_1RA0LF_0RD1LA` | same table as 92170 | about 1 % |
| [92170](diagrams/92170.png) | `1RB1RD_1LC0RF_1LD0LB_1RE0RB_---1RA_0LA1RC` | same table as 39050 | small |
| [79385](diagrams/79385.png) | `1RB0LF_0RC1RD_0LD0RA_1RC0RE_1RF---_1LA0LB` | same table as 99408 | below 10^-1000 |
| [99408](diagrams/99408.png) | `1RB---_1LC0LD_1RD0LB_0RF1RE_1RF0RA_0LE0RC` | same table as 79385 | below 10^-1000 |
| [140963](diagrams/140963.png) | `1RB0LF_1LC1RF_---1LD_0LE0LB_0RA0LA_0RA1RB` |  | about 10^-1,800 |
| [69875](diagrams/69875.png) | `1RB0LF_1LC1RA_0RD1LB_0LA0RE_1RC1RB_---0LD` |  | below 10^-1200 |
| [133227](diagrams/133227.png) | `1RB0LE_0RC1RC_0RD1LA_1LD0LA_1LF1LC_---0LA` |  | about 10^-7,000 |

## Group B: regular Bells, table of a candidate

| id | machine | related | halt chance (explorer) |
|---|---|---|---|
| [67879](diagrams/67879.png) | `1RB---_0RC0RD_1LD0RF_0LE0LC_1RA0LC_1RC0RA` | table of no. 38, start E | about 10^-1,700,000 |
| [122390](diagrams/122390.png) | `1RB0LD_1RC---_0RD0RE_1LE0RF_0LA0LD_1RD0RB` | table of no. 38, start D | about 10^-1,700,000 |
| [87254](diagrams/87254.png) | `1RB1RE_1LC0RA_1RD0LB_1LB1RC_1LF0RD_---0LE` | table of no. 24, start D | about 10^-1,600,000 |
| [167198](diagrams/167198.png) | `1RB1LC_1RC0LD_1LA0RB_1LB1LE_1RF0LA_---0RE` | table of no. 24, start C | below 10^-200,000 |

## Group C: Bells of a counter with levels

| id | machine | related | halt chance (explorer) |
|---|---|---|---|
| [42170](diagrams/42170.png) | `1RB0RF_0LC1LB_1RD1LA_1RE0LC_0RA1RD_---0RC` | same table as 160345, 164391 | no model |
| [160345](diagrams/160345.png) | `1RB0LE_0RC1RA_1RD0RF_0LE1LD_1RA1LC_---0RE` | same table as 42170, 164391 | no model |
| [164391](diagrams/164391.png) | `1RB1LD_1RC0LA_0RD1RB_1RE0RF_0LA1LE_---0RA` | same table as 42170, 160345 | no model |
| [50436](diagrams/50436.png) | `1RB1RE_1RC0RF_0LD---_1LE1LD_1RA0LB_0RE0RF` | same table as 117546, 123029, 123915 | unknown |
| [117546](diagrams/117546.png) | `1RB0RF_0LC---_1LD1LC_1RE0LA_1RA1RD_0RD0RF` | as 50436 | no model |
| [123029](diagrams/123029.png) | `1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB0LF` | as 50436 | small |
| [123915](diagrams/123915.png) | `1RB0LC_1RC1RA_1RD0RF_0LE---_1LA1LE_0RA0RF` | as 50436 | not quantified |
| [29687](diagrams/29687.png) | `1RB---_0RC0LF_1LD0RE_1RC0LB_1RD1RA_1LB0LC` | same table as 102105, 105641 | about 1, out of reach |
| [102105](diagrams/102105.png) | `1RB0LC_1LA0RD_0RB0LF_1RA1RE_1RC---_1LC0LB` | as 29687 | about 1, out of reach |
| [105641](diagrams/105641.png) | `1RB0LC_1LA0RD_1LB1LF_0LA0RE_1RD0RA_1LD---` | as 29687 | about 1, out of reach |

## Group D: Bells, irregular

| id | machine | related | halt chance (explorer) |
|---|---|---|---|
| [40254](diagrams/40254.png) | `1RB1RE_0LC0LF_0LA0LD_1LE1LC_1RA0LB_---0RE` | same table as 91338 | below 10^-800 |
| [91338](diagrams/91338.png) | `1RB0LC_1RC1RA_0LD0LF_0LB0LE_1LA1LD_---0RA` | same table as 40254 | below 10^-800 |
| [60575](diagrams/60575.png) | `1RB0RA_1RC1RD_1LD1LB_0RF1LE_1LE0LC_---1RA` | same table as 154700 | no model |
| [154700](diagrams/154700.png) | `1RB1RE_0LC1RF_---1LD_1LE0LD_1LA1LB_1RF0RA` | same table as 60575 | no model |
| [126068](diagrams/126068.png) (candidate no. 189) | `1RB0LC_1RC1RA_1RD0RF_0LE---_1LA1LE_0RA1LD` | same table as 56722, 157718 | no model; the proof of 56722 does not carry over directly, see [`odd/`](odd/) |
| [157718](diagrams/157718.png) (candidate no. 190) | `1RB1RE_1RC0RF_0LD---_1LE1LD_1RA0LB_0RE1LC` | as 126068 | no model; as 126068, see [`odd/`](odd/) |
| [56722](diagrams/56722.png) | `1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE` | as 126068 | **never halts**, merged at busycoq 31 Dec 2026 (`OddReturns.v`) |

