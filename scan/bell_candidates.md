# Bell candidates among the 663 BB(6) holdouts

The 56 machines that the Bell scan (`bellscan.c`, 10⁷ steps per machine) marked as Bell-like (`bell_candidates.txt`), each with a space-time diagram from the blank tape.

- **Class** (from the scan): **A** = regular geometric growth like TM1/TM2 (sd < 0.12, one phase per level); **B** = Bell-like with another factor or several phases per level; **C** = irregular.
- **Level analysis**: a second detector (single-block Bell configurations, up to 3·10⁸ steps) looks at the tape at the start of each level: the long block, its growth ratio, and how many *different* short tails occur. Many different tails at a regular ratio is the signature of a vampire-like machine (a finite Bell table can then be derived); one or two tails means a "needle" (all information is in one number; halting needs an exact value).
- **Holdout status (24 Oct 2026)**: compared with the current list of 623 BB(6) holdouts (`holdouts_623.txt`). 40 machines of the old list of 663 have been decided since (`decided_663_to_623.txt`); **none of them is among the 56 candidates**. All 56 candidates, including TM1, TM2 and the halting machine `1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC`, are still in the holdout list.
- **Holdout status (30 Oct 2026)**: compared with the new list of 608 holdouts (`holdouts_608.txt`). 15 machines have been decided or proved to be equivalent since the list of 623 (`decided_623_to_608.txt`). Two of them are candidates:
  - **no. 8** (`1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC`): halt found with the vampire method; the formal Coq/Rocq proof (busycoq PR #41) has been accepted;
  - **no. 11** (`1RB1LB_1RC---_1LD1LF_1LE0LD_0LA1RF_1LC0RE`). removed from the list because it is equivalent to **no. 37**

  All other candidates (nos. 1–56 and 57–108) are still holdouts. No. 8 is decided; no. 11 is equivalent to no. 37.
- **Holdout status (29 Nov 2026)**: compared with the new list of 515 holdouts (`holdouts_515.txt`), up to mirroring and renaming of the states (`cmp515.py`). 15 candidates are no longer in the list: nos. 8, 11, 17, 21, 45, 47, 48, 52, 74, 77, 84, 95, 101, 102, 109. All of them except no. 11 were already marked green; no. 11 (removed since the list of 608 because it is equivalent to no. 37, which is still a holdout) is now marked green as well. All other 96 candidates are still in the list (nos. 12 and 49 are removed rows). No candidate has been newly decided between the lists of 608 and 515.
- **Closed-set search (30 Dec 2026), after the busycoq proof of nos. [75](#75) and [106](#106):** follow the form `A uⁿ w` with only a few residues of n remembered and all others allowed. Own program [`closed/`](closed/) finds no. 75 again without a hint (30,049 forms, no halt). Applied to all 146 open candidates and 274 other open machines: **no further machine closes**. A rule was found for 32 candidates; for the others the method says nothing.
- **Holdout status (1 Jan 2027)**: compared with the list in busycoq ([`BB6Holdouts.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/BB6Holdouts.v), 436 entries, 31 Dec), up to mirroring and renaming of the states. Of the list of 465, 27 machines have been decided there: 19 never halt, 8 halt (`holdouts_465_annotated.txt` names machine and proof). **Five of them are candidates: nos. [75](#75) and [106](#106) never halt, nos. [10](#10), [78](#78) and [92](#92) halt.** Three more machines of the 465 (ids 111043, 150065, 164326) are missing there only because an equivalent machine stands for them. Not merged so far: [#174](https://github.com/ccz181078/busycoq/pull/174) (no. [79](#79) halts), [#175](https://github.com/ccz181078/busycoq/pull/175) (id 29825 halts), [#176](https://github.com/ccz181078/busycoq/pull/176) (id 65140 never halts), [#177](https://github.com/ccz181078/busycoq/pull/177) (id 726 never halts), [#178](https://github.com/ccz181078/busycoq/pull/178) (id 13552 never halts), [#179](https://github.com/ccz181078/busycoq/pull/179) (id 103399 halts); [#172](https://github.com/ccz181078/busycoq/pull/172) and [#173](https://github.com/ccz181078/busycoq/pull/173) are second proofs for nos. 78 and 92.
- **BusyBeaverWiki (26 Oct 2026)**: **14 of the 56 candidates have their own article on the [BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/Category:Individual_machines)** (marked **wiki** in the table and linked in the section): nos. 10, 13, 14, 15, 24, 28, 33, 34, 40, 41, 49, 50, 55, 56. Three of them are cryptids: no. 15, no. 33 ("Space Needle") and no. 40 ("Lucy's Moonlight"). No. 24 is listed as chaotic but not a cryptid. Checked against the 119 pages of the wiki category *Individual machines* and the [Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids) page; machines with an article outside that category, or under an equivalent form of the code, would be missed.
- **Related machines among the candidates (29 Oct 2026).** Tools: `scan/groups.py` (transition tables compared up to renaming of the states and mirroring), `scan/meet.c` and `scan/pairs.py` (do two runs reach the same configuration?).
  - *Same table, different start state.* 9 groups have exactly the same transition table up to renaming and mirroring; they differ only in the start state:

    | group | what is known |
    |---|---|
    | 1, 2, 5 | vampire family: TM1-F, TM1, TM2a (core with F0 = `1LA`); three different orbits (O2, O1, O3) |
    | 3, 7 | vampire family: TM2, TM2b' (F0 = `1LC`); orbits O2 and O4 |
    | 4, 6 | vampire family: TM2', TM2b (F0 = `1RB`); orbits O2 and O4 |
    | 26, 31, 32 | 31 and 32: nearly the same Bell sequence (the numbers differ by about 2, the prefixes are sometimes shifted by one Bell), but no common configuration; very probably equivalent: the long Bells coincide with a one-cell difference (see below). No. 26 runs differently (no common configuration) |
    | 19, 20, 39 · 22, 42, 43 · 45, 52 · 46, 54 | no common configuration found; 22/42 drift apart (see below) |

    "No common configuration" means: the configuration of one run after 2·10⁷ steps does not occur in the other run within 2·10⁸ steps, in both directions. A meeting later, or an equivalence with a small difference on the tape (as for 31/32), is not excluded. For 22/42 the tapes after 2·10⁷ steps have the same structure with slightly different numbers.
  - *Tables that differ in one or two transitions.*
    - Nos. 1–7 (the vampire family, one transition: F0). Equivalent orbits are known there: TM2, TM1-F and TM2' share orbit O2, and TM2b and TM2b' share O4 (see the main README).
    - Nos. **13 and 15** (no. 15 is a cryptid on the wiki; no. 13 has its own article) and nos. **34 and 50** differ in one transition.
    - Nos. 27/29, 34/55 and 50/55 differ in two.

    Whether their runs are related has not been checked.
  - *Closer look (29 Oct 2026).*
    - **31 / 32: very probably equivalent.** In the naming of no. 31, no. 32 is the same table started in D (`m31/bellsQ.c`). Compare the starts of the long Bells (new right cell in state A) of both runs.
      - All long Bells occur in both runs with the same tape width: 27 of them, from width 172 to 192,220, up to 1.6·10¹⁰ steps.
      - Each time the state is the same, and the tapes differ in **exactly one cell**, the third from the right end: one run has `1^n` there, the other `1^(n−2) 0 1`.
      - The other run is 7,978 … 8,012 steps behind, a bounded lag.

      So the two runs follow each other with a one-cell difference that never grows. A proof would need a local lemma showing that this difference survives every Bell and never leads to a different HALT decision. Not proven.
    - **22 / 42: not equivalent.** Same table, but the runs drift apart. Tape widths after 10⁹ steps are 39,335 and 39,747, after 2·10⁹ steps 59,649 and 40,160. The record configurations agree only at the ends of the tape, not inside (`recev.c`, `cmpev.py`).
    - **13 / 15: the same Bell skeleton, shifted by one.** In the naming of no. 15, no. 13 differs only in A0 (`1RE` instead of `1RB`), and A0 is used once per Bell.
      - Both machines have Bell configurations `1^n [0] 11` (head on the 0, state A).
      - For n = 4 … 39 (`bmapAB.py`) the Bell map of no. 13 is exactly that of no. 15 plus one: **F₁₃(n) = F₁₅(n) + 1**, with the same halting values (n = 11, 27) and the same exceptional values (n = 7, 19).
      - The orbits differ: no. 15 runs through n = 4, 9, 14, 24, 39, 47, …; no. 13 through 10, 19, 26, 35, 42, 67, ….
      - So the machines are not equivalent. But an analysis of the cryptid no. 15 (its map F₁₅) applies to no. 13 with the shifted map F₁₅ + 1.
  - *Nos. 57–108 (29 Oct 2026).* All 108 candidates were compared with `groups.py`.
    - **Same table, different start state:** 12 new groups.

      | group | note |
      |---|---|
      | 44, 81, 89, 96 | no. 44 is one of the first 56 |
      | 51, 61, 71, 93 | no. 51 (probviously halting cryptid) is one of the first 56; no. 61 is also a probviously halting cryptid |
      | 58, 68 | both Antihydra-like cryptids, probviously nonhalting |
      | 72, 73, 97 · 74, 77 · 75, 106 · 76, 99 · 78, 79, 92 · 80, 91, 108 · 94, 103 | |

      For all 26 pairs within these groups (`equiv_57_108.py candidates_112.txt 20000000 200000000`, with `meet.c`), the configuration of one run after 2·10⁷ steps does **not** occur in the other run within 2·10⁸ steps, in both directions. The record events (`recev.c`, `cmpev.py`, 3·10⁸ steps) also show no "same interior, different ends" pattern as for 31/32. Nos. 72/97 have the same interior only at the beginning (widths 144–155), then they separate. **No equivalence found.**
    - **Tables that differ in one transition:** nos. 63 and 98. **In two transitions:** 53/85, 70/86 and 84/101. The transitions in which they differ are all used, so they are not trivially the same.
      - **70/86** run almost identically: tape widths after 3·10⁸ steps are 27,942 and 27,922, the same record widths occur, and the step lag grows only slowly (0.2 %).
      - The other pairs separate more clearly (widths 14,910/16,491, 26,711/26,455, 14,060/14,673).
      - Not checked further.
- **Diagram**: time runs downward, one pixel column per tape cell (scaled up for narrow tapes), symbol 1 orange, 0 white; at most 700 sampled rows. Each diagram runs up to the start of the 8th Bell found by the detector (so the first 7 Bells are complete) or until the tape is 1000 cells wide, whichever comes first.

## Vampire-like TMs (13 Nov 2026)

Machines whose Bell map is driven by the digits of one large number n (n' ≈ q·n, with q = 3/2 or 4/3) and a short word or tail, so that a HALT needs a certain sequence of residues of n ("lottery"). The expected values come from a Markov estimate (random residues) and are heuristics, not proofs.

**Status:** *simulated to HALT* = the HALT was found by exact simulation of the Bell map; *+ proof* = in addition a formal Rocq proof; *open* = no HALT found yet.

| no. | machine | type | status | expected HALT (Markov) | computing time to HALT | steps of the original TM |
|---|---|---|---|---|---|---|
| 🟩 [8](#8) | `1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC` | vampire, 4/3, closed table (192 words) | **simulated to HALT + proof** (Bell 298,793,335, 21 Oct; Rocq proof busycoq PR #41, accepted) | 1.6·10⁻⁹ per Bell → ≈ 6·10⁸ Bells | ≈ 2 min on one core (`belldc3`) | ≈ 10^(7.5·10⁷) |
| 🟩 [1](#1) | `1RB0RF_1LC---_1RD0LC_0RE0RD_1LF1LC_1LE1RA` (TM1-F, orbit O2) | vampire family, 3/2, closed table (2,880 words) | **simulated to HALT** (Bell 731,899,010,932, Ahmer Raza, 30 Oct; confirmed by Thomas Reus) | 8.9·10⁻¹³ per Bell → ≈ 1.1·10¹² Bells (median 7.8·10¹¹) | 23 h 42 min on 8 cores (AMD EPYC 9655, `belldco`); ≈ 13–14 days on a notebook | ≈ 10^(2.58·10¹¹) |
| 🟩 [2](#2) | `1RB---_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE` (TM1, O1) | as no. 1 | **simulated to HALT** (Bell 747,242,483,684, Ahmer Raza, 30 Oct) | as no. 1 | 24 h 29 min on 8 cores | ≈ 10^(2.63·10¹¹) |
| 🟩 [3](#3) | `1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LC---` (TM2, O2) | as no. 1 | **simulated to HALT** (orbit O2, as no. 1) | as no. 1 | as no. 1 | ≈ 10^(2.58·10¹¹) |
| 🟩 [4](#4) | `1RB0RE_1RC---_0RD0RC_1LE1LF_1LD1RA_1RC0LF` (TM2', O2) | as no. 1 | **simulated to HALT** (orbit O2, as no. 1) | as no. 1 | as no. 1 | ≈ 10^(2.58·10¹¹) |
| 🟩 [5](#5) | `1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LA---` (TM2a, O3) | as no. 1 | **simulated to HALT** (Bell 1,961,935,897,288, Ahmer Raza, 30 Oct) | as no. 1 | 79 h on 8 cores (65 h of new progress) | ≈ 10^(6.91·10¹¹) |
| 🟩 [6](#6) | `1RB---_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD` (TM2b, O4) | as no. 1 | **simulated to HALT** (Bell 1,941,376,761,248, Ahmer Raza, 1 Nov) | as no. 1 | several days on 8 cores | ≈ 10^(6.84·10¹¹) |
| 🟩 [7](#7) | `1RB0RF_1LC---_1LF1LD_1RE0LD_0RC0RE_1LC1RA` (TM2b', O4) | as no. 1 | **simulated to HALT** (orbit O4, as no. 6) | as no. 1 | as no. 6 | ≈ 10^(6.84·10¹¹) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [70](#70) | `1RB1RF_1LC1RD_1LA1LC_1RA0RE_1RD1LA_---0LE` | vampire-like, 3/2 (x' = 3x/2 + c), the parity of x/6 drives a rewriting system on a growing stack (table **not** closed, rules learned on the fly); HALT needs an odd stack block to shrink 9 → 7 → 5 → 3 → 1 | **open** (101,732,856 Bells, about 10^(3.6·10⁷) steps, no HALT; closest approach: block 5 near the front, once, at Bell 48,097,200; block 7 464 times) | 3.5·10⁻¹⁴ per Bell (90 %: 2.7–4.5·10⁻¹⁴, `m70/watch70.py`, still moving) → median ≈ 2·10¹³ Bells | ≈ 750× the TM2 run (N² scaling, x grows by 0.585 bits per Bell as k in TM2): about 2 years on 8 cores, about 30 years on a notebook (a fast program like `belldco` would be needed) | ≈ 10^(7·10¹²) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [86](#86) | `1RB0RE_1RC0RF_1LD1RA_1LB1LD_1RA1LB_---0LD` | in lockstep with no. 70 (same left part, only a frozen right end differs); no. 70 is exactly no. 86 started in B | **open** (as no. 70, as long as the lockstep holds) | as no. 70 | as no. 70 | as no. 70 |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [105](#105) | `1RB1LF_1LC0RD_---1LA_0LA0RE_1LA1RA_1LB0LD` | vampire-like, 4/3, small tail counter; 35-level residue path to HALT | **open** (100,000 levels without HALT) | 1.1·10⁻¹⁴ per level → ≈ 9·10¹³ levels (median 6·10¹³) | ≈ 5,000× the TM2 run: about 200 years on a notebook, a few years on a large cluster (simulator still to be written) | ≈ 10^(2.25·10¹³) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [51](#51) | `1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LE---` | 8/3 map, memory word r as a stack (table **not** closed); 108-step path to HALT from r = empty | **open** (probviously halting cryptid; 400 macro steps, about 10^320 TM steps, no HALT; closest approach 102 macro steps) | about 3^−80 per reset of r (wiki, Racheline) | out of reach | ≈ 10^10^38 (wiki, heuristic) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [61](#61) | `1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA` | same machine as no. 51, start state F (in the naming of no. 51); reaches C(12, [6]) after 111 steps | **open** (probviously halting cryptid; 400 macro steps without HALT, closest approach 103 macro steps) | as no. 51 | out of reach | ≈ 10^10^38.1 (wiki, heuristic) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [71](#71) | `1RB1RD_1LC0LE_1RA0LB_1RA1RF_0RA0RC_1RE---` | same machine as no. 51, start state C; reaches C(16, empty) of no. 51 after 95 steps | **open** (400 macro steps, about 10^320 TM steps, no HALT; closest approach 101 macro steps) | as no. 51 | out of reach | ≈ 10^10^38 (as no. 51) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [93](#93) | `1RB0LC_1RC1RE_1LA0LD_0RB0RA_1RB1RF_1RD---` | same machine as no. 51, start state B; reaches C(6, empty) of no. 51 after 18 steps | **open** (400 macro steps, about 10^320 TM steps, no HALT; closest approach 103 macro steps) | as no. 51 | out of reach | ≈ 10^10^38 (as no. 51) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [31](#31) | `1RB1RF_1RC0LD_1LB1RA_1RE1LE_0RC0LB_0RB---` | vampire-like, 4/3, nested sub-process (prefix table mod 6); table with several blocks, not closed | **open** (202 Bells, 10³⁵·⁵ steps without HALT) | below 2·10⁻⁶ per Bell (measured upper bound) | unknown | – |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [32](#32) | `1RB1LB_0RC0LD_1LD1RE_1RC0LA_1RD1RF_0RD---` | as no. 31 (very probably equivalent) | **open** | as no. 31 | unknown | – |
| 🟩 [113](#113) | `1RB0LC_1LC0RE_1LD1LB_1LA1LD_1RF0RA_---1RE` | odometer (binary counter of fuel tanks (011)ⁿ, same table as #581 = id 172044, which halts); HALT needs the top tank to run empty with a "bad" leftover word at the left end (still to be proved that it is a vampire) | **HALTS: Rocq proof merged in busycoq 19 Dec 2026 ([PR #137](https://github.com/ccz181078/busycoq/pull/137), Dahoas, 6 Dec; simplified by ccz181078)**; before: open (about 10¹²⁵ visits, about 10²⁵¹ steps, no HALT; the two small top tanks ran empty without HALT) | probability 1 in the model (infinitely many tank exhaustions); next exhaustion at about 10⁶⁶⁰⁰ visits | out of reach | ≥ about 10¹³⁰⁰⁰ |

Not included:
- No. 19: it has the scan signature "vampire-like", but a closer look shows a two-number system that is probably non-halting.
- The tetrational cryptids (nos. 60, 62–66) and the needle-like machines (e.g. nos. 42, 45/52): HALT there needs an exact value of a counter, not a residue pattern.

More machines can be added here as they are found.

## Same transition table (the 12 TM rules) among the 607 holdouts (13 Nov 2026)

All 607 machines of the Holdout Guide (status of 3 Nov 2026) were compared, transition table against transition table, up to renaming of the states and mirroring (L ↔ R) (`scan/groups607/groups607.py`, table made with `mk_table.py`). Two machines with the same table are the same machine, started in different states, like nos. 51, 61, 71 and 93. "Table" here means the plain transition table of the Turing machine (its 12 rules, as in the machine code), not a macro table such as the Bell table of the vampire family.

Statistics (machines with no partner count as groups of size 1):

| members per group | groups | machines |
|---|---|---|
| 1 | 272 | 272 |
| 2 | 71 | 142 |
| 3 | 45 | 135 |
| 4 | 12 | 48 |
| 5 | 2 | 10 |
| **total** | **402** | **607** |

- **130 groups, 335 of the 607 machines.** Group sizes: 71 of size 2, 45 of size 3, 12 of size 4, 2 of size 5.
- "start X" means: this machine is the machine in column 2 (the first member of the group) started in state X, possibly mirrored. In bbchallenge normal form each start state gives another code.
- Same table does not mean equivalent. The runs from the different starts are different halting questions, unless they meet; this was checked only for the candidates (see *Related machines among the candidates*).
- A proof for one member (e.g. a closed family of configurations that never halts) often transfers to the others if it covers their starts too. In the guide such proofs always cover the whole group: groups 11 (PR #49, a halting proof), 72 (PR #50), 75 and 96 (both PR #55) and 119 (PR #43), all with the proof in an open busycoq PR, have the same status for all members. Cryptids occur in groups 27 (= nos. 51, 61, 71, 93), 44 (= nos. 46, 54), 74 (= nos. 58, 68) and 78 (no. 24 and two others).
- Column 3: Holdout Guide number, candidate number (if any), start state, guide status. Column 4: the guide's classes of the members.

- **Check (14 Nov 2026, our own):**
  - All groups were recomputed from the machine codes, and every member was checked by simulating it next to the first member started in the given state (`verify_groups.py`, 200,000 steps, all 205 agree). The 608-machine list gives the same 130 groups (its one extra machine has no partner), and no machine of the list is a hidden mirror copy of another.
  - Inside every group, the runs from the different starts were tested for meeting (`meetgroups.py`, configuration after 2·10⁷ steps searched within 2·10⁸ steps, both directions): none of the 298 pairs meets, so no two members are trivially equivalent.
  - Different guide statuses or classes inside a group were checked with the space-time diagrams (`diagrams/groupN.png`); in all such groups the members show the same behaviour, so the differences only reflect how far each member was looked at. In group 85 the guide gives #417 the class "Skelet 1-like Class 1"; its diagram looks like #387, so only "Chaotic Ack-like Bell" is shown.

Guide statuses used in the table (Holdout Guide, 3 Nov 2026):

| | structure ("Some structure seen") | lottery ("Looks like a lottery") | rules known ("Rules known, no proof") |
|---|---|---|---|
| pattern seen | yes | yes | yes |
| exact rules | no | partly, enough to see the lottery | yes, complete, often proved in Rocq |
| what is missing | the rules | usually a way to rule out the lottery | an invariant or an argument that the rules never lead to HALT |

| group | machine (first member) | members | class |
|---|---|---|---|
| 1 | `1RB1LD_1LC0RF_0RD0LB`<br>`1LB0LE_1LA---_0RA0RF` | #5: start A, **halts: open PR [#91](https://github.com/ccz181078/busycoq/pull/91)**<br>#286: start D, mirrored, **halts: open PR [#88](https://github.com/ccz181078/busycoq/pull/88)** | Bouncer + Chaotic Edge |
| 2 | `1RB1LE_0RC1RC_0RD0RB`<br>`1RE0RF_1LA0LE_---1RB` | #7 = [115](#115): start A, structure, **nonhalting: proof merged (18 Dec, PR [#158](https://github.com/ccz181078/busycoq/pull/158))**<br>#535 = [177](#177): start E, mirrored, structure, **nonhalting: proof merged (18 Dec, PR [#158](https://github.com/ccz181078/busycoq/pull/158))** | Chaotic Fractal Type 1 |
| 3 | `1RB0LE_1RC0LB_1RD1RF`<br>`1RE0RB_1LA0RD_0RE---` | #11 = [130](#130): start A, structure<br>#287 = [154](#154): start C, structure<br>#423 = [172](#172): start E, mirrored, structure | Chaotic Bell Class 3 |
| 4 | `1RB1LF_1LC1RD_1RA1LA`<br>`0RA0RE_0RC---_1RF0LC` | #12 = [73](#73): start A, lottery<br>#84 = [72](#72): start B, mirrored, lottery<br>#440 = [97](#97): start C, lottery | Bell-like |
| 5 | `1RB0LB_1RC0LA_1RD---`<br>`0RE1LD_1LF0RF_1LA1RB` | #13 = [116](#116): start A<br>#243 = [148](#148): start E, mirrored | Skelet 1-like Class 1 |
| 6 | `1RB0LE_1RC1RF_1RD0RA`<br>`1LE0RC_1LC0LD_0RD---` | #17 = [117](#117): start A, structure<br>#168 = [138](#138): start D, mirrored, structure<br>#332 = [158](#158): start C, structure<br>#342 = [164](#164): start E, mirrored, structure | Chaotic Bell Class 3 |
| 7 | `1RB1LD_1LC---_1RE0LD`<br>`1LC1LD_1RF0RE_1RA0RC` | #20: start A, rules known<br>#588: start F, rules known | Structural counter + chaotic edge |
| 8 | `1RB0LD_1RC0RF_1LA1RF`<br>`0LA0RE_1LD---_0RA0RD` | #21 = [118](#118): start A, lottery<br>#106 = [129](#129): start C, mirrored, lottery<br>#182 = [140](#140): start E, mirrored, lottery<br>#214 = [144](#144): start B, lottery | Skelet 1-like Class 1 |
| 9 | `1RB1RA_1LC0RF_1LD1LC`<br>`1LE0LB_0LF---_1RA1RB` | #23: start A<br>#215: start B, mirrored, **halts: merged PR [#162](https://github.com/ccz181078/busycoq/pull/162) (28 Dec)**<br>#288: start D, mirrored<br>#502: start F | – |
| 10 | `1RB1RE_0RC---_1RD0RD`<br>`1LE0LF_1RA0LD_1LC1RB` | #25 = [43](#43): start A, lottery, **halting reduction: open PR [#127](https://github.com/ccz181078/busycoq/pull/127)**<br>#37 = [42](#42): start D, mirrored, lottery (not covered by PR #127)<br>#336 = [22](#22): start C, lottery, **halting reduction: open PR [#127](https://github.com/ccz181078/busycoq/pull/127)** | Quadratic Mess |
| 11 | `1RB0RE_1RC0RA_0LD0LB`<br>`0LA1LE_1LC1LF_0LA---` | #28: start A, **merged PR [#49](https://github.com/ccz181078/busycoq/pull/49)**<br>#430: start E, mirrored, **merged PR [#49](https://github.com/ccz181078/busycoq/pull/49)** | Chaotic Bell Class 3 |
| 12 | `1RB1RA_1LC1LE_1RA1LD`<br>`0LB0LC_1LF0RE_1LB---` | #30: start A, rules known<br>#73: start B, mirrored, rules known<br>#169: start E, mirrored, rules known<br>#354: start F, mirrored, rules known | Shift-overflow counter |
| 13 | `1RB1LF_1LC1RB_1LF1LD`<br>`1LE0RD_1LB---_1LA0LA` | #31: start A, rules known<br>#222: start B, mirrored, rules known | Shift-overflow structural counter |
| 14 | `1RB0LC_0RC0RF_1RD0RE`<br>`1LE0RA_0LA0LE_0RC---` | #32 = [119](#119): start A, lottery<br>#170 = [139](#139): start C, lottery<br>#333 = [159](#159): start D, mirrored, lottery | Skelet 1-like Class 1 |
| 15 | `1RB0LF_1LC0RB_0LD1LA`<br>`0RA1LE_0LA0RA_1LA---` | #33: start A, **never halts: proved 28 Dec, [9400a31](https://github.com/ccz181078/busycoq/commit/9400a31)**<br>#39: start B, mirrored, **never halts: proved 28 Dec, [9400a31](https://github.com/ccz181078/busycoq/commit/9400a31)** | Chaotic Fractal Type 1 |
| 16 | `1RB1RD_1LC0LE_1LD0LB`<br>`0RB0RA_1RD1LF_0LC---` | #38 = [48](#48): start A, rules known, **open PR [#61](https://github.com/ccz181078/busycoq/pull/61)**<br>#59: start B, mirrored, structure, **open PR [#62](https://github.com/ccz181078/busycoq/pull/62)**<br>#124: start C, mirrored, structure, **open PR [#62](https://github.com/ccz181078/busycoq/pull/62)** | Unknown |
| 17 | `1RB0LE_1RC1RA_1RD0RF`<br>`1RE0RA_1LA1LD_1RA---` | #40: start A, rules known<br>#250: start E, mirrored, rules known<br>#327: start C, rules known<br>#540: start D, rules known | Unknown |
| 18 | `1RB0RD_1RC0LF_1LA0LB`<br>`---1RE_1LB1RA_0LC0RA` | #42 = [74](#74): start A, structure, **open PR [#70](https://github.com/ccz181078/busycoq/pull/70)**<br>#140 = [77](#77): start B, structure, **open PR [#69](https://github.com/ccz181078/busycoq/pull/69)** | Bell-like |
| 19 | `1RB0LF_1RC0RB_0RD1LE`<br>`0LE0RA_1LC1LA_0LD---` | #44: start A, **never halts: open PR [#87](https://github.com/ccz181078/busycoq/pull/87)**<br>#390: start B, **never halts: open PR [#85](https://github.com/ccz181078/busycoq/pull/85)** | Unknown |
| 20 | `1RB0LF_1RC1RB_1LD0RA`<br>`1LA0LE_0LC1LC_1LE---` | #46: start A, structure<br>#526: start B, structure<br>#576: start F, mirrored, structure | Unknown |
| 21 | `1RB1LD_1RC1RE_1LA0RA`<br>`1RC0LB_0LA1RF_---1RB` | #47 = [120](#120): start A, **nonhalting: proof merged (12 Dec, adapted from PR [#150](https://github.com/ccz181078/busycoq/pull/150))**<br>#91 = [125](#125): start C, mirrored, **nonhalting: proof merged (12 Dec, adapted from PR [#151](https://github.com/ccz181078/busycoq/pull/151))** | Skelet 1-like Class 1 |
| 22 | `1RB0LC_0RC0RB_1LD0RE`<br>`0LE0LF_1LA0LB_1RA---` | #49 = [121](#121): start A, lottery<br>#100 = [127](#127): start C, mirrored, lottery<br>#248 = [149](#149): start E, mirrored, lottery | Skelet 1-like Class 1 |
| 23 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RF_1RC---` | #52 = [131](#131): start A, lottery<br>#263 = [151](#151): start D, lottery<br>#541 = [178](#178): start B, mirrored, lottery | Skelet 1-like Class 1 |
| 24 | `1RB0LC_1RC0RA_1LA0LD`<br>`1LE0RB_1RD1LF_0LA---` | #54 = [132](#132): start A, structure<br>#200 = [141](#141): start B, structure<br>#272 = [152](#152): start D, mirrored, structure<br>#545 = [179](#179): start C, mirrored, structure<br>#570 = [182](#182): start E, structure | Chaotic Bell Class 3 |
| 25 | `1RB0LC_1RC1RF_1LD0RA`<br>`1LE0LD_1RC0LA_0LA---` | #58 = [52](#52): start A, **never halts: open PR [#79](https://github.com/ccz181078/busycoq/pull/79)**<br>#104 = [45](#45): start E, **never halts: open PR [#78](https://github.com/ccz181078/busycoq/pull/78)** | Quadratic Mess |
| 26 | `1RB1RC_1LC1LE_1RD0RA`<br>`1LB0RA_0LD1LF_1LD---` | #60: start A, lottery<br>#146: start D, mirrored, lottery<br>#218: start C, lottery<br>#485: start B, mirrored, lottery | Skelet 1-like Class 1 |
| 27 | `1RB---_0RC0RE_1RD1RF`<br>`1LE0LB_1RC0LD_1RC1RA` | #62 = [61](#61): start A, **cryptid**<br>#212 = [71](#71): start C<br>#369 = [51](#51): start D, mirrored, **cryptid**<br>#377 = [93](#93): start E | Bell-like |
| 28 | `1RB0RE_0RC1RE_1RD1LE`<br>`0LE---_1RA1LF_1RF0LC` | #64: start A, lottery<br>#371: start C, lottery<br>#602: start E, lottery | Skelet 1-like Class 1 |
| 29 | `1RB0LD_1RC0RF_0LD0LE`<br>`1RF1LC_0LB1LE_0RA---` | #65 = [122](#122): start A, lottery<br>#381 = [168](#168): start B, lottery<br>#590 = [187](#187): start D, lottery | Skelet 1-like Class 1 |
| 30 | `1RB0LD_1RC0RB_1RD1RF`<br>`1LE0LD_1RB1LA_---0RE` | #66: start A, structure<br>#438: start B, structure<br>#532: start C, structure | Unknown |
| 31 | `1RB1RD_1RC1LD_0LA1RA`<br>`1LE0RC_---1LF_0LA0LB` | #67 = [75](#75): start A, rules known, **never halts: [`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v) (29 Dec)**<br>#597 = [106](#106): start B, rules known, **never halts: [`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v) (29 Dec)** | Bell-like |
| 32 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RF_0RD---` | #68 = [133](#133): start A, lottery<br>#97 = [126](#126): start B, mirrored, lottery<br>#334 = [160](#160): start D, lottery | Skelet 1-like Class 1 |
| 33 | `1RB1LD_1RC1RE_1LA0RA`<br>`1RC0LB_0LA1RF_---1RD` | #69 = [134](#134): start A, **nonhalting: proof merged (12 Dec, adapted from PR [#146](https://github.com/ccz181078/busycoq/pull/146))**<br>#166 = [137](#137): start B, **nonhalting: proof merged (12 Dec, adapted from PR [#148](https://github.com/ccz181078/busycoq/pull/148))** | Skelet 1-like Class 1 |
| 34 | `1RB---_0RC0LA_1LD0RB`<br>`1LE0RF_1LF1LC_1LB0LD` | #70: start A, rules known<br>#85: start C, mirrored, structure<br>#409: start D, mirrored, structure | Shift-overflow bouncer counter |
| 35 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RF_0LC---` | #71 = [135](#135): start A, lottery<br>#105 = [128](#128): start B, mirrored, lottery<br>#338 = [162](#162): start D, lottery | Skelet 1-like Class 1 |
| 36 | `1RB---_1LC0RB_0LD0LC`<br>`1RE1RB_1RD1LF_1LA0LE` | #75 = [2](#2): start A, HALT found (TM1, O1)<br>#419 = [1](#1): start F, mirrored, HALT found (TM1-F, O2)<br>#552 = [5](#5): start B, mirrored, HALT found (TM2a, O3) | Bell-like, vampire family |
| 37 | `1RB---_0RC0RF_0RD0RA`<br>`1RE0LB_1LF0LE_1RC0LE` | #77: start A, structure<br>#498: start E, mirrored, structure<br>**#77 halts iff #498 halts: equivalence merged in busycoq (9 Dec 2026, from PR [#142](https://github.com/ccz181078/busycoq/pull/142)), no decision** | Unknown |
| 38 | `1RB---_0LC0LB_1RF0LD`<br>`1RE0RB_1LB0RC_0RD1RA` | #78 = [123](#123): start A, lottery<br>#403 = [169](#169): start E, mirrored, lottery<br>#408 = [171](#171): start C, lottery | Skelet 1-like Class 1 |
| 39 | `1RB0LA_0RC1RF_0LD1RE`<br>`1LA0RB_0RD---_1RA1RD` | #79: start A, structure<br>#282: start D, mirrored, structure | Shift-overflow counter |
| 40 | `1RB0RC_1RC1RA_1LD0RA`<br>`0LE1RA_---1LF_1RB0LF` | #80: start A, structure<br>#270: start B, structure | Bouncer + Chaotic Edge |
| 41 | `1RB1RF_1RC0RA_1LD1RB`<br>`1LE0LD_0RA0LB_0RB---` | #83: start A, rules known<br>#402: start B, rules known<br>#462: start D, mirrored, rules known | Shift-overflow counter |
| 42 | `1RB---_0RC0LA_1LD0RB`<br>`1LE1LD_1LF0LC_1LB1RE` | #90: start A, lottery<br>#203: start D, mirrored, lottery<br>#292: start F, mirrored, lottery | Chaotic 1dCA-like in bouncer |
| 43 | `1RB1RA_1LC0RA_1LD0LC`<br>`0LE0LB_1LF1RF_1LA---` | #98: start A, structure<br>#455: start B, mirrored, structure | Structural counter + chaotic edge |
| 44 | `1RB---_1RC1LE_0RD0RF`<br>`0RE0LA_1LF0LB_1LA1LD` | #103 = [46](#46): start A, **cryptid**<br>#464 = [54](#54): start F, mirrored, **cryptid** | Quadratic Mess |
| 45 | `1RB1RF_1LC0RE_1LE1LD`<br>`1RE0LC_1RA1RA_1RD---` | #108: start A, structure<br>#163: start F, structure | Shift-overflow counter |
| 46 | `1RB1RA_1LC0LF_1RA1LD`<br>`1LB1LE_1LC0LC_---0RA` | #109: start A, structure<br>#372: start B, mirrored, structure<br>#572: start D, mirrored, structure | Spaghetti |
| 47 | `1RB0RA_0RC0LE_0LD1RA`<br>`1LB0RF_0LD1LC_1RD---` | #113: start A, structure<br>#453: start D, mirrored, structure | Unknown |
| 48 | `1RB---_0RC0LF_1LD0RE`<br>`1RC0LB_1RD1RA_1LB0LC` | #114: start A, rules known<br>#367: start D, rules known<br>#378: start C, mirrored, rules known | Monotone list |
| 49 | `1RB0RF_1RC0RA_1LD1RB`<br>`1LE0LD_1LB0LB_0RB---` | #115: start A, **never halts: proved 28 Dec, [4414527](https://github.com/ccz181078/busycoq/commit/4414527)**<br>#144: start B, **never halts: proved 28 Dec, [4414527](https://github.com/ccz181078/busycoq/commit/4414527)**<br>#456: start D, mirrored, **never halts: proved 28 Dec, [4414527](https://github.com/ccz181078/busycoq/commit/4414527)**<br>#537: start E, mirrored, **never halts: proved 28 Dec, [4414527](https://github.com/ccz181078/busycoq/commit/4414527)** | Shift-overflow counter |
| 50 | `1RB0RA_1LC0RA_0LD0LC`<br>`1RD1RE_1LF0LE_---0LB` | #116: start A, lottery<br>#513: start B, mirrored, lottery | Unknown |
| 51 | `1RB---_1LC0RF_1LD0LC`<br>`0RE0LF_0RD1LA_1RB0LE` | #117: start A, structure<br>#405: start C, mirrored, structure<br>**equivalence of #117 and #405 proved in open PR [#77](https://github.com/ccz181078/busycoq/pull/77)** | Unknown |
| 52 | `1RB0RA_1LC0RE_0LD0LB`<br>`1LA1LF_1RA0LF_1LC---` | #126: start A, rules known<br>#154: start D, mirrored, rules known<br>#370: start B, mirrored, rules known<br>#463: start E, rules known | Unknown |
| 53 | `1RB0LB_1RC0LD_0LA1RD`<br>`1LC1LE_1LF0RE_1LD---` | #127: start A, structure, **nonhalting: proof merged (11 Dec, from PR [#145](https://github.com/ccz181078/busycoq/pull/145))**<br>#291: start E, mirrored, structure, **nonhalting: proof merged (11 Dec, from PR [#143](https://github.com/ccz181078/busycoq/pull/143))** | Unknown |
| 54 | `1RB1LF_1LC0RD_---1LD`<br>`1RB1RE_1LA0LB_0LA0LE` | #129 = [76](#76): start A, rules known<br>#465 = [99](#99): start E, mirrored, rules known | Bell-like |
| 55 | `1RB1RC_1LC0RC_0RA0LD`<br>`0LE---_0LF1LD_1LC1LE` | #132: start A<br>#143: start B, mirrored | Chaotic Ack-like Bell |
| 56 | `1RB0LC_1LC0RE_1LD1LB`<br>`1LA1LD_1RF0RA_---1RE` | #133 = [113](#113): start A, **halts: proof merged (19 Dec, PR [#137](https://github.com/ccz181078/busycoq/pull/137))**<br>#581: start C, mirrored, **halts: merged PR [#76](https://github.com/ccz181078/busycoq/pull/76) (28 Nov)** | Skelet 1-like Class 1 |
| 57 | `1RB1RE_1RC0RF_0LD---`<br>`1LE1LD_1RA0LB_0RE1RF` | #138: start A, lottery<br>#227: start E, lottery<br>#308: start B, lottery<br>#358: start D, mirrored, lottery | Unknown |
| 58 | `1RB0LE_0RC---_1RD0LA`<br>`1RE0RA_1LC0LF_0RC1LC` | #141: start A, rules known<br>#315: start E, mirrored, rules known | Monotone list |
| 59 | `1RB0LC_1RC0RA_1LA0LD`<br>`1LE0RB_1RB1LF_0LA---` | #145 = [136](#136): start A, structure<br>#310 = [156](#156): start C, mirrored, structure<br>#313 = [157](#157): start B, structure | Chaotic Bell Class 3 |
| 60 | `1RB0LE_0LC0RB_1RD1LD`<br>`1RA1LF_0LB1LE_---1LB` | #147: start A, structure, **nonhalting: proof merged (10 Dec, from PR [#132](https://github.com/ccz181078/busycoq/pull/132))**<br>#394: start C, structure, **nonhalting: proof merged (10 Dec, from PR [#133](https://github.com/ccz181078/busycoq/pull/133))** | Shift-overflow counter |
| 61 | `1RB0RE_1LC0LE_---1LD`<br>`1LE1LB_1RA0LF_0RD1LA` | #149: start A, rules known<br>#328: start D, mirrored, rules known | Quadratic Mess |
| 62 | `1RB1LF_1RC1LD_1LB1LE`<br>`1LE0LD_0LA0RE_1RD---` | #150 = [78](#78): start A, lottery, **halts: merged PR [#171](https://github.com/ccz181078/busycoq/pull/171) (30 Dec)**<br>#160 = [79](#79): start B, lottery, **halts: open PR [#174](https://github.com/ccz181078/busycoq/pull/174)**<br>#349 = [92](#92): start D, mirrored, lottery, **halts: merged PR [#171](https://github.com/ccz181078/busycoq/pull/171) (30 Dec)** | Bell-like |
| 63 | `1RB0RF_1LC1LF_1RD1LC`<br>`---1RE_0RC1RF_1RA0LB` | #151: start A, **never halts: merged PR [#161](https://github.com/ccz181078/busycoq/pull/161) (28 Dec)**<br>#472: start F, **never halts: merged PR [#161](https://github.com/ccz181078/busycoq/pull/161) (28 Dec)** | Shift-overflow counter |
| 64 | `1RB1RE_0LC0LF_0LA0LD`<br>`1LE1LC_1RA0LB_---0RE` | #152: start A, rules known<br>#324: start E, rules known | Quadratic Mess |
| 65 | `1RB0RF_0LC1LB_1RD1LA`<br>`1RE0LC_0RA1RD_---0RC` | #161: start A, structure<br>#553: start D, structure<br>#562: start C, structure | Chaotic Bell Class 1 |
| 66 | `1RB1RF_0RC0LE_1RD0RF`<br>`1LB---_1LB1LE_1RA0LC` | #162: start A, structure<br>#202: start E, mirrored, structure<br>#477: start C, structure | Unknown |
| 67 | `1RB0LC_1LA0RD_1RA0LA`<br>`1RE1RD_1RA1RF_1LC---` | #165: start A<br>#373: start C | Skelet 1-like Class 1 |
| 68 | `1RB0RE_1LC0RA_1LD0LC`<br>`0LE0LB_1RA1RF_0LC---` | #172: start A, structure, **[halts](https://github.com/shok-ing/bb6/tree/main/1RB0RE_1LC0RA_1LD0LC_0LE0LB_1RA1RF_0LC---)** after 5.23·10⁴¹ steps<br>#311: start C, mirrored, structure, **[halts](https://github.com/shok-ing/bb6/tree/main/1RB0RA_0RC0RE_1LD1LF_1LE0LC_1RA0LD_0RA---)** after 1.05·10⁴² steps<br>(shok-ing, 1 Dec 2026, GPU run checked with a Rocq-proved checker) | Shift-overflow bouncer counter |
| 69 | `1RB1RA_1LC0RB_1LE0LD`<br>`0LB1LD_0RA0LF_---0RE` | #174 = [80](#80): start A, structure<br>#326 = [91](#91): start B, mirrored, structure<br>#604 = [108](#108): start C, mirrored, structure | Bell-like |
| 70 | `1RB0LD_0RC1RA_1RD1RE`<br>`1LA0LE_0RA0RF_1RC---` | #175 = [81](#81): start A, rules known<br>#297 = [89](#89): start F, rules known<br>#410 = [96](#96): start C, rules known<br>#507 = [44](#44): start D, mirrored, rules known | Bell-like |
| 71 | `1RB1RE_1LC0RA_1LA0LD`<br>`1LB0LF_0RB0LE_0LA---` | #176: start A, **never halts: open PR [#80](https://github.com/ccz181078/busycoq/pull/80)**<br>#600: start D, mirrored, **never halts: open PR [#80](https://github.com/ccz181078/busycoq/pull/80)** | Quadratic Mess |
| 72 | `1RB0RA_0RC0LD_1LA1RF`<br>`1LE1LD_1LB1RE_---1RA` | #177: start A, **merged PR [#50](https://github.com/ccz181078/busycoq/pull/50)**<br>#574: start D, mirrored, **merged PR [#50](https://github.com/ccz181078/busycoq/pull/50)** | Counter Class 3 |
| 73 | `1RB0LE_1RC0RE_1RD0RA`<br>`1RE1LC_0LA0RF_1LE---` | #178: start A, lottery<br>#205: start F, mirrored, lottery<br>#491: start B, lottery | Chaotic 1dCA-like in bouncer |
| 74 | `1RB0LB_1LC0RE_1LA1LD`<br>`0LC---_0RB0RF_1RE1RB` | #180 = [68](#68): start A, **cryptid**<br>#497 = [58](#58): start B, mirrored, **cryptid** | Bell-like |
| 75 | `1RB0LD_0RC---_0RD0RF`<br>`1LE0LA_1LF1LE_1RA0RD` | #181: start A, **merged PR [#55](https://github.com/ccz181078/busycoq/pull/55)**<br>#343: start F, **merged PR [#55](https://github.com/ccz181078/busycoq/pull/55)**<br>#374: start D, mirrored, **merged PR [#55](https://github.com/ccz181078/busycoq/pull/55)** | Unknown |
| 76 | `1RB0RF_1LC0RC_0LD1LC`<br>`1RE1LB_1RF---_1LE1RA` | #184: start A, **never halts: merged PR [#170](https://github.com/ccz181078/busycoq/pull/170) (29 Dec)**<br>#510: start F, mirrored, **never halts: merged PR [#170](https://github.com/ccz181078/busycoq/pull/170) (29 Dec)** | Chaotic Ack-like Bell |
| 77 | `1RB---_0RC1RD_1LA0LA`<br>`1LE0RB_1LF1LE_1LC0LD` | #185: start A<br>#422: start F, mirrored<br>#441: start C, mirrored<br>#490: start D, mirrored<br>#538: start E, mirrored | – |
| 78 | `1RB0LD_1LC0RA_1RA1LB`<br>`1LA1LE_1RF0LC_---0RE` | #186 = [24](#24): start A, **cryptid**<br>#317: start D, mirrored, **cryptid**<br>#573: start C, **cryptid** | Quadratic Mess |
| 79 | `1RB0RB_1LC1RA_1LF0LD`<br>`0LE1LD_1LA1LC_---1LA` | #187: start A, structure<br>#516: start E, mirrored, structure | Shift-overflow bouncer counter |
| 80 | `1RB1RE_1RC0RF_0LD---`<br>`1LE1LD_1RA0LB_0RE0RF` | #188: start A, structure<br>#415: start B, structure<br>#426: start D, mirrored, structure<br>#429: start E, structure | Chaotic Bell Class 1 |
| 81 | `1RB1LE_1RC1LD_1RD0LF`<br>`0LA0RD_---1LB_0LD1LF` | #190: start A, structure, **nonhalting: proof merged (10 Dec, from PR [#134](https://github.com/ccz181078/busycoq/pull/134))**<br>#277: start B, structure, **nonhalting: proof merged (10 Dec, from PR [#135](https://github.com/ccz181078/busycoq/pull/135))** | Shift-overflow counter |
| 82 | `1RB0LD_0LB1RC_0RD---`<br>`1RE0RF_1LF0RA_0LA0LF` | #201 = [142](#142): start A, lottery<br>#505 = [176](#176): start D, lottery | Skelet 1-like Class 1 |
| 83 | `1RB1RA_1LC0RD_1LD1LB`<br>`1LE0LF_0RA---_0LB1RE` | #210: start A, **never halts: merged in busycoq 31 Dec 2026**<br>#439 = [189](#189): start B, mirrored, structure<br>#546 = [190](#190): start C, mirrored, structure | Unknown |
| 84 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RF_0LA---` | #216 = [145](#145): start A, lottery<br>#219 = [146](#146): start B, mirrored, lottery | Skelet 1-like Class 1 |
| 85 | `1RB0LE_0RC0RA_1LC1RD`<br>`0LB0LE_1LA0LF_1LE---` | #217: start A<br>#387: start F, mirrored<br>#417: start E, mirrored | Chaotic Ack-like Bell |
| 86 | `1RB0RA_1RC1RD_1LD1LB`<br>`0RF1LE_1LE0LC_---1RA` | #224: start A, rules known<br>#534: start C, mirrored, rules known | Quadratic Mess |
| 87 | `1RB0LC_0RC0RB_1LD0RE`<br>`0LE0LF_1LA0LB_1LC---` | #232 = [147](#147): start A, lottery<br>#347 = [166](#166): start C, mirrored, lottery<br>#582 = [185](#185): start E, mirrored, lottery | Skelet 1-like Class 1 |
| 88 | `1RB1RF_1RC0LD_1LB1RA`<br>`1RE1LE_0RC0LB_0RB---` | #234 = [31](#31): start A<br>#290 = [26](#26): start C, mirrored<br>#418 = [32](#32): start D | Bell-like |
| 89 | `1RB1LC_1LA0RD_0LB1LF`<br>`1RE1LC_1LC0RB_0LA---` | #237 = [20](#20): start A, structure<br>#442 = [39](#39): start D, structure<br>#556 = [19](#19): start B, mirrored | Bell-like |
| 90 | `1RB0LF_0RC0LC_1LA1LD`<br>`1RE1LC_---1RA_0LC0RD` | #240: start A<br>#592: start C, mirrored | Skelet 1-like Class 1 |
| 91 | `1RB0LE_1RC1RA_1LD0RE`<br>`1LA1LD_1LD0RF_0RA---` | #244: start A, **halts: merged PR [#82](https://github.com/ccz181078/busycoq/pull/82)**<br>#339: start C, mirrored, **halts: open PR [#84](https://github.com/ccz181078/busycoq/pull/84)**<br>#489: start B, **halts: open PR [#93](https://github.com/ccz181078/busycoq/pull/93)** | Chaotic Bell Class 1 |
| 92 | `1RB0LE_1RC1RB_1LD0RA`<br>`1LA1LC_0LC0LF_0RB---` | #247: start A, **halts: proof merged (20 Dec, PR [#102](https://github.com/ccz181078/busycoq/pull/102))**<br>#448: start D, mirrored, **halts: merged PR [#100](https://github.com/ccz181078/busycoq/pull/100)**<br>#539: start C, mirrored, **halts: merged PR [#108](https://github.com/ccz181078/busycoq/pull/108) (28 Nov)** | Chaotic Bell Class 1 |
| 93 | `1RB0LC_0RC0RB_1LD0RE`<br>`0LE1LF_1LA0LB_1LD---` | #249 = [150](#150): start A, lottery<br>#298 = [155](#155): start C, mirrored, lottery<br>#340 = [163](#163): start E, mirrored, lottery | Skelet 1-like Class 1 |
| 94 | `1RB---_0RC0RD_1LD0RF`<br>`0LE0LC_1RA0LC_1RC0RA` | #251: start A, structure<br>#353 = [38](#38): start F, structure<br>#424: start E, structure | Chaotic Bell Class 2 |
| 95 | `1RB0LC_1LA0RE_0LD0LB`<br>`1RA1LD_0RC1RF_0RA---` | #252: start A<br>#443: start B, mirrored<br>#557: start D | Chaotic Bell Class 3 |
| 96 | `1RB1RF_0RC0LB_1LD1RE`<br>`1LB1RF_---0RF_1RD0RA` | #255: start A, **merged PR [#55](https://github.com/ccz181078/busycoq/pull/55)**<br>#278: start F, **merged PR [#55](https://github.com/ccz181078/busycoq/pull/55)** | Bell eats counter |
| 97 | `1RB1LF_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RC_0RE---` | #257: start A, lottery<br>#267: start B, mirrored, lottery<br>#427: start D, lottery | Skelet 1-like Class 1 |
| 98 | `1RB0RA_1RC0RD_1RD0LC`<br>`1LE1RA_---1LF_1RB0LC` | #259: start A, lottery, **merged PR [#110](https://github.com/ccz181078/busycoq/pull/110)**<br>#578: start C, lottery, **merged PR [#110](https://github.com/ccz181078/busycoq/pull/110)** | Bell eats counter |
| 99 | `1RB0LE_1LC0RA_1RD0RC`<br>`1LA0LD_1LB0LF_1LC---` | #260: start A, structure<br>#397: start E, mirrored, structure | Unknown |
| 100 | `1RB0RE_1LC0RA_0LD1LB`<br>`1LA1LF_0LB0RD_0LB---` | #274: start A, rules known<br>#518: start B, mirrored, rules known<br>same 5-state machine as group 111, see [Families of similar machines](#families-of-similar-machines-22-nov-2026) | Shift-overflow structural counter |
| 101 | `1RB0LC_1RC1RA_1LD0RE`<br>`1LA1LD_0RA1RF_0LC---` | #279: start A, **halts: merged PR [#82](https://github.com/ccz181078/busycoq/pull/82)**<br>#473: start C, mirrored, **halts: open PR [#84](https://github.com/ccz181078/busycoq/pull/84)** | Chaotic Bell Class 1 |
| 102 | `1RB0RB_1LC1RA_1LF0LD`<br>`0LE1LD_1RA1LC_---1LA` | #280: start A, structure<br>#413: start E, structure | Shift-overflow bouncer counter |
| 103 | `1RB0RF_1LC1RD_1LA1LC`<br>`1RA1RE_0RB0LD_---0LC` | #281: start A, structure<br>#454: start C, mirrored, structure | Spaghetti |
| 104 | `1RB0RD_1LC0RA_1LF1LD`<br>`0RE0LC_---1LB_1RB1RC` | #283: start A, structure<br>#467: start C, mirrored, structure | Shift-overflow bouncer counter |
| 105 | `1RB1RF_1RC0RA_1LD1RE`<br>`1LE0LE_0RA0LD_0RB---` | #285: start A, lottery<br>#362: start B, lottery<br>#561: start D, mirrored, lottery | Bell eats counter |
| 106 | `1RB1LC_1RC---_1LD1LC`<br>`1RE0LC_1RF0RE_1RA0RD` | #295: start A, rules known<br>#393: start E, rules known | Structural counter + chaotic edge |
| 107 | `1RB0LF_0RC1RD_0LD0RA`<br>`1RC0RE_1RF---_1LA0LB` | #299: start A, structure<br>#357: start E, structure | Chaotic Bell Class 2 |
| 108 | `1RB1RA_0LC0RF_1LD1LC`<br>`1RE1LB_---0RA_1RF0RD` | #301: start A, **never halts: merged PR [#167](https://github.com/ccz181078/busycoq/pull/167) (28 Dec)**<br>#329: start C, mirrored, **never halts: merged PR [#167](https://github.com/ccz181078/busycoq/pull/167) (28 Dec)** | Bouncer + Chaotic Edge |
| 109 | `1RB---_0RC0RB_1LD1LE`<br>`1LC1RF_1RB0LE_1RA0RD` | #303 = [6](#6): start A, HALT found (TM2b, O4)<br>#331 = [4](#4): start F, HALT found (TM2', O2) | Bell-like, vampire family |
| 110 | `1RB0LC_1RC0RC_1LD0RB`<br>`1LA0LE_1LD1LF_1LD---` | #306: start A<br>#461: start D, mirrored | Skelet 1-like Class 2 |
| 111 | `1RB---_0RC1RA_1RD1RF`<br>`1LE0LF_1RB0LD_0RE0LC` | #318: start A, rules known<br>#322: start C, rules known<br>same 5-state machine as group 100, see [Families of similar machines](#families-of-similar-machines-22-nov-2026) | Shift-overflow structural counter |
| 112 | `1RB1RF_1RC1LC_1LD0LE`<br>`---1LE_1RF0LB_0RA1RE` | #319: start A, structure<br>#447: start B, structure<br>#469: start E, structure | Unknown |
| 113 | `1RB0LC_0RC1RF_1RD0RE`<br>`1LE0RA_0LA0LE_0RB---` | #335 = [161](#161): start A, lottery<br>#468 = [173](#173): start D, mirrored, lottery<br>#474 = [174](#174): start C, lottery | Skelet 1-like Class 1 |
| 114 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA1RF_0RC---` | #346 = [165](#165): start A, lottery<br>#480 = [175](#175): start D, lottery<br>#550 = [180](#180): start B, mirrored, lottery | Skelet 1-like Class 1 |
| 115 | `1RB1RF_1LC1RE_0LD0LC`<br>`1RD0RB_1RA0RB_1RE---` | #352: start A, rules known<br>#493: start F, rules known | Shift-overflow counter |
| 116 | `1RB0RC_1LC0RD_0LD0LC`<br>`1RE0LA_0RA0RF_0LB---` | #359 = [167](#167): start A, lottery<br>#580 = [184](#184): start B, mirrored, lottery<br>#586 = [186](#186): start D, lottery | Skelet 1-like Class 1 |
| 117 | `1RB0LE_1RC---_0RD0RE`<br>`1LE0RB_0LA0LF_0RC0LD` | #363: start A, lottery<br>#560: start D, mirrored, lottery | Quadratic Mess |
| 118 | `1RB0LE_1LC1RD_1LA0RB`<br>`1RC1RB_1LF0LC_---0RC` | #364: start A, structure, **open PR [#119](https://github.com/ccz181078/busycoq/pull/119)**<br>#380: start B, mirrored, structure, **open PR [#116](https://github.com/ccz181078/busycoq/pull/116)**<br>#521: start C, mirrored, structure, **open PR [#117](https://github.com/ccz181078/busycoq/pull/117)** | Bouncer + Chaotic Edge |
| 119 | `1RB1LA_1LA1RC_1RD0RB`<br>`1LE1LD_---1LF_1RA0LF` | #375: start A, **merged PR [#43](https://github.com/ccz181078/busycoq/pull/43)**<br>#433: start B, mirrored, **merged PR [#43](https://github.com/ccz181078/busycoq/pull/43)** | Shift-overflow counter |
| 120 | `1RB0LC_0RC0RF_1RD0LE`<br>`1LA1RA_1LC1RB_0RB---` | #376: start A, rules known<br>#519: start D, mirrored, rules known | Unknown |
| 121 | `1RB1LC_1LA0RE_0LD---`<br>`1LB1LD_1RB1RF_0LA0RB` | #384: start A, structure<br>#431: start B, mirrored, structure | Unknown |
| 122 | `1RB0LF_1RC0LB_1RD1RB`<br>`1RE1RF_1LA---_0RC1LA` | #386: start A, rules known<br>#487: start D, rules known | Counter Class 2 |
| 123 | `1RB1RF_1LC1RD_1RA1LD`<br>`1RE0LA_---0RC_0LC1RB` | #391: start A, **nonhalting: proof merged (12 Dec, adapted from PR [#149](https://github.com/ccz181078/busycoq/pull/149))**<br>#543: start C, **nonhalting: proof merged (12 Dec, adapted from PR [#147](https://github.com/ccz181078/busycoq/pull/147))** | Skelet 1-like Class 1 |
| 124 | `1RB0RA_1LC0LE_1RA1LD`<br>`0LB1LF_1LD0RC_1LB---` | #398 = [94](#94): start A, rules known, **nonhalting: proof merged (9 Dec, from PR [#130](https://github.com/ccz181078/busycoq/pull/130))**<br>#530 = [103](#103): start B, mirrored, rules known, **nonhalting: proof merged (9 Dec, from PR [#138](https://github.com/ccz181078/busycoq/pull/138))** | Bell-like |
| 125 | `1RB0LC_0RC1RF_1RD0RE`<br>`1LE0RA_0LA0LE_0LA---` | #406 = [170](#170): start A, lottery<br>#575 = [183](#183): start C, lottery | Skelet 1-like Class 1 |
| 126 | `1RB0LA_0RC0RB_1LD1LA`<br>`1LC1RE_1RF0RD_1LC---` | #421 = [3](#3): start A, HALT found (TM2, O2)<br>#476 = [7](#7): start E, HALT found (TM2b', O4) | Bell-like, vampire family |
| 127 | `1RB0LD_0LC0RE_1LA0RD`<br>`0RB0LD_1RC1RF_1RA---` | #425: start A, rules known<br>#488: start F, rules known | Shift-overflow counter |
| 128 | `1RB0LF_1LC0LA_---1RD`<br>`1RF1RE_1LF1RD_1LB0RE` | #437: start A, structure, **open PR [#115](https://github.com/ccz181078/busycoq/pull/115)**<br>#501: start D, structure, **open PR [#118](https://github.com/ccz181078/busycoq/pull/118)** | Bouncer + Chaotic Edge |
| 129 | `1RB---_0LC0RB_1RA1LD`<br>`1LE1LF_1LB0LF_0RC0LA` | #450: start A, structure, **nonhalting: proof merged (12 Dec, from PR [#154](https://github.com/ccz181078/busycoq/pull/154), combined in `Long56.v`)**<br>#555: start D, mirrored, structure, **nonhalting: proof merged (12 Dec, from PR [#152](https://github.com/ccz181078/busycoq/pull/152), combined in `Long56.v`)** | Shift-overflow counter |
| 130 | `1RB0RC_1LC0RE_0LD0LB`<br>`1RA1LE_1LB1RF_---0RD` | #506: start A, lottery<br>#547: start D, lottery | Shift-overflow counter |

## F05-Gruppe (family F05, 14 Dec 2026)

**Family F05** (name from fractal-geometry-explorer, busy-beaver-explorer): 40 holdouts that share one five-state
core and differ only in D1, F0 and the start state (state names of no. 186). All 40 are candidates here and are
marked red ("for later analysis"). The core is a **nested block counter in base 5**: in the frame of no. [184](#184)
the tape is a list of blocks `(10)^b` separated by single 1s; a clean visit to [b1, ..., bk] makes five visits to the
rest and gives (b1−5, b2−18, b3−90, ..., bk + 12·5^(k−2)) (proved in Lean for every depth). A halt is only possible
through state F; all F-events seen read 0 (Lean `fevent_reads_zero` for the one kind of entry seen); exact
block-list runs show no halt to 10^200 steps. **Open:** an invariant on the reachable block lists (conserved residues
and drifts per depth are the natural candidate). Siblings with other F0 values that are not holdouts are proved in
busycoq (`Indv7.v`, decider `hlin`). Full analysis: chapter [186](#186), folder [`m186/`](m186/).

| No. | TM | position in the 515 list | bbchallenge id |
|---|---|---|---|
| [119](#119) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RC---` | 29 | 9129 |
| [121](#121) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1RA---` | 43 | 12989 |
| [123](#123) | `1RB---_0LC0LB_1RF0LD_1RE0RB_1LB0RC_0RD1RA` | 66 | 21561 |
| [126](#126) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LC---` | 82 | 25702 |
| [127](#127) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1LD---` | 85 | 25839 |
| [128](#128) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RB---` | 89 | 26817 |
| [131](#131) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RC---` | 46 | 13768 |
| [133](#133) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RD---` | 57 | 18495 |
| [135](#135) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LC---` | 60 | 19849 |
| [139](#139) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RA---` | 145 | 45197 |
| [143](#143) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LA---` | 182 | 58579 |
| [145](#145) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LA---` | 185 | 59221 |
| [146](#146) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RE---` | 188 | 59893 |
| [147](#147) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LC---` | 197 | 65180 |
| [149](#149) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1LB---` | 209 | 67596 |
| [150](#150) | `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LD---` | 210 | 67635 |
| [151](#151) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RE---` | 221 | 69987 |
| [153](#153) | `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0RE---` | 233 | 72107 |
| [155](#155) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RB---` | 252 | 79009 |
| [159](#159) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LE---` | 281 | 93836 |
| [160](#160) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RA---` | 282 | 94115 |
| [161](#161) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RB---` | 283 | 95020 |
| [162](#162) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LE---` | 286 | 95740 |
| [163](#163) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_1RE---` | 287 | 95904 |
| [165](#165) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RC---` | 292 | 97237 |
| [166](#166) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RA---` | 293 | 97302 |
| [167](#167) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LB---` | 305 | 99697 |
| [169](#169) | `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LB---` | 343 | 114051 |
| [170](#170) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0LA---` | 345 | 114464 |
| [171](#171) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RE---` | 347 | 115768 |
| [173](#173) | `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LD---` | 397 | 132708 |
| [174](#174) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RE---` | 401 | 134083 |
| [175](#175) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RE---` | 407 | 136458 |
| [178](#178) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LB---` | 461 | 156951 |
| [180](#180) | `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LB---` | 470 | 159639 |
| [181](#181) | `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1LD---` | 482 | 164766 |
| [183](#183) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0LD---` | 491 | 168729 |
| [184](#184) | `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RA---` | 495 | 170624 |
| [185](#185) | `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RD---` | 496 | 172498 |
| [186](#186) | `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---` | 498 | 173562 |

**Next to the group:** [176](#176) `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0LE1RF_0RA---` (position 429, id 144992): not a member (one table entry
differs from the core) but the same mechanism, a base-5 counter of drifting walls; F is entered in every sweep.
Two mergers close together can halt on random wall tapes; open, the same drift question as the family.

## Families of similar machines (22 Nov 2026)

Machines among the candidates whose tables differ in only one or two transitions (after renaming the states, mirroring allowed, any start state), or whose analyses show the same kind of rules. Machines with exactly the same table (same machine, other start) are in the previous section. Search: `groups607/families_cand.py` (all pairs of candidates).

| family | machines | how close | common behaviour |
|---|---|---|---|
| vampire family | [1](#1)–[7](#7) | 0–1 transitions (same table or F0/A0/B0 changed) | 3/2 Bell, see "Vampire-like TMs" |
| 13 / 15 | [13](#13), [15](#15) | 1 transition (A0) | both cryptids |
| 27 / 29 / 36 | [27](#27), [29](#29), [36](#36) | 27–29: 2 transitions (B0, E0); 36: same states A, B, C as 27, exit part D, E, F different | sweep rule (a, b) → (a − 2, b + 3), level `0 1^N 00 1^t`, t always a multiple of 3, HALT only for t = 0 or t not divisible by 3 |
| 34 / 50 / 55 | [34](#34), [50](#50), [55](#55) | 34–50: 1 transition (D0); 34–55 and 50–55: 2 transitions | 34 and 50: **exactly the same event map** X(a, c) (the changed transition D0 is only used for c = 0, which is never reached), only the start differs: 34 from X(1, 5), 50 from X(1, 3); the two orbits never meet. 55: same kind of map with factor 6. All three: difference of two numbers plus a factor, HALT when the two numbers are nearly equal |
| 53 / 85 | [53](#53), [85](#85) | 2 transitions (A1, B0); rows C–F equal | same kind of events (blocks `(10)^a` with short separators at the left end, state E); one rule is the same (53: P(a) → P((3a + 5)/2), a odd; 85: A(a) → A(3a/2 + 2), a even, with A(a) = P(a − 1)). But 85 stays in a closed two-number family and halts at a = 2ᵏ − 3 (any size), while 53 also builds lists of 3–4 long segments and halts only when a first counter is 1 (small) |
| 63 / 98 | [63](#63), [98](#98) | 1 transition (D0; 63 renamed A→D, D→E, E→A) | same macro configuration C(a, b, c, d) and the same inner loop C(a + 2, b) → C(a, b + 3); only the turnaround at the left end (a ≤ 1) is shifted by one cell. Both: c counts down by 2 per pass, a round ends at c ≤ 1 with a reset c ≈ b/2 (tetrational growth) or HALT, about 1/4 chance per round |
| 70 / 86 | [70](#70), [86](#86) | 2 transitions (B1, F1; 70 renamed A→B, B→C, C→D, D→A) | **70 is exactly equivalent to 86 started in state B** (the two changed transitions are used only in one 3-step detour that gives the same configuration in both). The runs of 70 and 86 (from A) are in lockstep from step about 3.5·10⁵ on: all 44,200 left events up to 3·10⁹ steps are equal (step offset 1,082), only a short frozen part at the right end of the tape differs |
| groups 100 / 111 (not candidates; Holdout Guide #274, #518, #318, #322) | #274 `1RB0RE_1LC0RA_0LD1LB_1LA1LF_0LB0RD_0LB---`<br>#518 `1RB0LD_0RC1RA_1RD1RF_1LA0LE_0RA0LC_0RA---`<br>#318 `1RB---_0RC1RA_1RD1RF_1LE0LF_1RB0LD_0RE0LC`<br>#322 `1RB1RF_1LC0LF_1RD0LB_0RA1RE_1RD---_0RC0LA` | all four are the halt-free 5-state machine M5 = `1RB0LD_0RC1RA_1RD1RE_1LA0LE_0RA0LC` with one state split into two copies that differ only in the halt transition (checked with `groups607/split5.py`, 25 Nov 2026; hint from Discord) | Group 100 = M5 with state E split; the halting copy is entered only by M5's transition C1 and halts on reading 1: #518 runs M5 from A, #274 runs M5 from D (mirrored). Group 111 = M5 with state A split; the halting copy is entered only by B1 and halts on reading 1: #318 runs M5 from A, #322 runs M5 from C. So **#318 and #518 follow the same orbit (M5 from A)** with different halting conditions ("C1, then 1 in E" or "B1, then 1 in A"). None of the four has a proof yet (busycoq PRs up to #112, DeepMind: none; `Eqv_v2.v` only reduces other machines to #274, #318, #322). |
| 84 / 101 | [84](#84), [101](#101) | 2 transitions (D0, E0) | not compared, not needed: both are proved to halt in the open busycoq PR 47 (Dahoas) |

## DeepMind cryptids repository (23 Nov 2026, updated 30 Nov 2026)

The repository [google-deepmind/cryptids](https://github.com/google-deepmind/cryptids/tree/main/BusyBeaver/BB6) (Lean 4, kernel-verified) contains 302 BB(6) machines: closed Collatz-like maps (`HasCollatzReduction`, `IsValidAcceleration`), stack/odometer/transducer reductions (folder `Accelerations`), resolved `Halt` and `NonHalt` machines, `Hardness.lean` and `Equivalences.lean`. Matched with our chapters (also up to renaming and mirroring): **63 candidates** (status of the repository: 28 Nov 2026), all with the same table as in the list. 8 of them are proved nonhalting in Lean (folder `NonHalt`) and 3 halting (folder `Halt`); all 11 were already decided and marked green with us. DeepMind decides none of our open candidates. Most useful are the exact high-level maps: they give fast simulators. Colour = our marking on 30 Nov 2026; the folder links to the Lean file. The folder `Accelerations` was reorganised into the subfolders `FixedArityReduction`, `StackReduction`, `OdometerReduction`, `TransducerReduction` and `SegmentedReduction`.

| no. | colour | folder | what DeepMind has |
|---|---|---|---|
| [1](#1) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RF_1LCHHH_1RD0LC_0RE0RD_1LF1LC_1LE1RA.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [2](#2) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RBHHH_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [3](#3) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LCHHH.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [4](#4) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RE_1RCHHH_0RD0RC_1LE1LF_1LD1RA_1RC0LF.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [5](#5) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LAHHH.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [6](#6) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RBHHH_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [7](#7) | green | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RF_1LCHHH_1LF1LD_1RE0LD_0RC0RE_1LC1RA.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT) |
| [9](#9) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0RB_1LB0LC_1RD1LC_1RE0RA_0RF1RA_HHH1LB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [13](#13) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0RF_1RC1RF_1LD0LE_HHH1LC_1RA1LE_1LC1RB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [14](#14) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LF_1LC1RA_0RE0RD_HHH1LE_1LF1RC_1LC1LA.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [15](#15) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_HHH1LC.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [16](#16) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LF_1RC1RF_0LD1RE_HHH1LC_0RB1RE_1LA0LE.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [17](#17) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0RC_1RCHHH_1LD1RE_1LE0LD_1RA0LF_0RC0RB.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [23](#23) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RAHHH.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [24](#24) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_HHH0RE.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [28](#28) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_HHH1RC.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [30](#30) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB0LE_1LB1RC_0RF0RD_1RE0LA_1LA1RE_HHH0RB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [33](#33) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LA_1LC0RE_1LF1LD_0RB0LA_1RC1RE_HHH0LD.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [34](#34) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RC_1LC1LC_1RE0LD_1LB1RF_HHH1RA_0RD1RD.lean) | closed map with equations; in `Hardness.lean` |
| [35](#35) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RBHHH_0RC0LD_1LB1RC_0LE0LF_1RD1LE_1RF1RA.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [40](#40) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0RD_0RC1RE_1RD0LA_1LE1LC_1RF0LD_HHH0RA.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [41](#41) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_HHH1RD.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [45](#45) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LD_1LC0RD_1LA0LC_1RE0LB_1RB1RF_0LDHHH.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [46](#46) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RBHHH_1RC1LE_0RD0RF_0RE0LA_1LF0LB_1LA1LD.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [47](#47) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LF_1LC0LD_1RD1LB_HHH1RE_0RA1RE_1LA0LE.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [50](#50) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RB_1LC0RE_HHH1LD_0RA1LB_1RA1LF_0LE1LE.lean) | closed map with equations; in `Hardness.lean` |
| [51](#51) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LEHHH.lean) | stack reduction; confirms: same table as no. 61, restarted from state D (mirrored) |
| [54](#54) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RF_1LCHHH_1LE1RD_1RA0RC_0LF0LA_0LD0RB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [55](#55) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LF_0RC1RD_1LA1LD_1LE0RA_HHH1LC_0LA1LA.lean) | closed map with equations; in `Hardness.lean` |
| [56](#56) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LE_1LB1LC_1RD0LE_HHH0RB_1RF1LA_0RA0RD.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [57](#57) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RC_1LC1LE_1RA1RD_0RF0RE_1LA0LB_HHH1RA.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [58](#58) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LD_1RC1RF_1LA0RA_0LA0LE_1LD1LA_0RBHHH.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [59](#59) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RA_0LC1LE_1LD1LC_1LA0LB_1LF1RE_HHH0RA.lean) | Antihydra |
| [60](#60) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RA_0RC1RC_1LD0LF_0LE1LE_1RA0LB_HHH0LC.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [61](#61) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RBHHH_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA.lean) | stack reduction (`HasStackReduction`), the base machine of 51, 71, 93 |
| [62](#62) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_HHH1RE.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [63](#63) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_HHH0LE.lean) | closed map with equations (chapter 63) |
| [64](#64) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0RE_1LC1LD_0RA0LD_1LB0LA_1RF1RA_HHH1LB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [65](#65) | green | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RE_1LC1LD_HHH1LA_1LB1LE_0RF0RA_1LD1RF.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [66](#66) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LC_0LC0RF_1RD1LC_0RA1LE_HHH0LD_1LF1LA.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [67](#67) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LD_1RC1RE_0LA1LB_0LD1LC_1RF0RA_HHH0RC.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [68](#68) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB0LB_1LC0RE_1LA1LD_0LCHHH_0RB0RF_1RE1RB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [69](#69) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_HHH1RE.lean) | formal statement `IsCryptid` (the wiki rules, chapter 69) |
| [71](#71) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB1RD_1LC0LE_1RA0LB_1RA1RF_0RA0RC_1REHHH.lean) | stack reduction; same table as no. 61 restarted from state C |
| [74](#74) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0RD_1RC0LF_1LA0LB_HHH1RE_1LB1RA_0LC0RA.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [77](#77) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LF_1LC0LA_1RA0RD_HHH1RE_1LA1RC_0LB0RC.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [80](#80) | red | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB1RA_1LC0RB_1LE0LD_0LB1LD_0RA0LF_HHH0RE.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid |
| [84](#84) | green | [`Halt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB0LC_1LC0RE_1RF1LD_1LA0LB_1RD1RA_1LBHHH.lean) | **`IsHalt` proved in Lean** (halting) |
| [87](#87) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LC_1RC0RF_1RD0LB_1RE0LD_1LFHHH_0RA1LA.lean) | **complete closed map** (configurations R₁, R₂, Q, S₄, S₆ and a scan transducer Φ); with it the real orbit and its fate are computed in chapter 87 |
| [90](#90) | red | [`Accelerations/OdometerReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1LB_1LC1LA_1RD0LB_1RA1RE_1RF0RD_HHH1RD.lean) | odometer acceleration E(a, L, d, R) with explicit drain/bounce rules and HALT condition (d odd at the boundary); fast simulator built (`scan/m90/`), probably nonhalting |
| [91](#91) | red | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_1RC0RE_0LD0RF_1LA1LD_0RA1RE_HHH0LC.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid |
| [93](#93) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB0LC_1RC1RE_1LA0LD_0RB0RA_1RB1RF_1RDHHH.lean) | stack reduction; same table as no. 61 restarted from state E |
| [95](#95) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LE_1RCHHH_1RD1RE_1LA0RF_0RC0LA_0LC0RB.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [98](#98) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_HHH0LA.lean) | closed map with equations (the wiki rules of Marco Dos Santos, chapter 98) |
| [100](#100) | red | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RD_1LC0RD_1RF1RB_1LE0RA_0LB0LE_HHH0RC.lean) | Collatz reduction (closed pattern set); wiki page User:RobinCodes/Next_Steps |
| [101](#101) | green | [`Halt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB1RC_1LC0LF_1RF0LD_0RE1LB_1RCHHH_1LD0RA.lean) | **`IsHalt` proved in Lean** (halting) |
| [102](#102) | green | [`NonHalt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_HHH0LD.lean) | **`IsNotHalt` proved in Lean** (nonhalting) |
| [104](#104) | red | [`Accelerations/OdometerReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1RE_1LC1LB_1LE0LD_1LE1LC_0RF1RA_HHH1RA.lean) | odometer acceleration E(d, R) with explicit rules Σ, Ω; HALT if R is empty and d odd; fast simulator built (`scan/m104/`), probably nonhalting |
| [108](#108) | red | [`Accelerations/SegmentedReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_HHH0LB.lean) | closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid |
| [109](#109) | green | [`Halt`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB1LE_0LC1RE_HHH1LD_0RD1LA_0RF1RF_1RA0LB.lean) | **`IsHalt` proved in Lean** (halting) |
| [112](#112) | red | [`Accelerations/StackReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB1LD_1RC0LE_1LA1RE_0LF1LA_1RB0RB_HHH0LB.lean) | Collatz reduction / acceleration (closed pattern set, kernel-verified) |
| [114](#114) | – | [`Accelerations/FixedArityReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RF_1LC1LB_1RD1LD_1RE0RA_HHH0LB_0LF0RC.lean) | closed pattern set with Collatz reduction (`IsClosedPatternSet`, `HasCollatzReduction`) and a compact **`IsCryptid`** certificate (6 patterns) |
| [137](#137) | – | [`Accelerations/OdometerReduction`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1RE_1LC0RC_1RA1LD_1RB0LA_0LC1RF_HHH1RD.lean) | odometer acceleration B(L, E, c) (two stacks and a counter) with a drain operator Δ; HALT exactly in the branch E = [e₀], c = 1; contracted high-level map B_HL(E, c) |

The vampires 1–7 are in `Accelerations/SegmentedReduction` (TM1, TM1-F, TM2, TM2', TM2a, TM2b, TM2b'), as potential cryptids; the HALT found by our simulation is not mentioned there. Nos. 70 and 86 are not in the repository. Of the new candidates 114–187, only nos. 114 and 137 are in the repository (check of 30 Nov 2026).

## The vampire method: when does it apply?

A machine is a candidate for the vampire method if its Bell map can be written as a **closed finite table**. This section collects what that means, what it proves and what it does not prove, as a basis for finding further vampire candidates in BB(6), BB(7) and other classes.

### 1. Deriving the table
Example: the BB(6) holdout `1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC`, which [halts](https://github.com/thomasreus-bb/halt-found-1rb0rb_1lc1rf_0rd0lb_0ra1le_1ld---_0rb0rc).

At the start of every Bell the tape is `0 11 0 1 0 1^n W (0 1 0 11)^m`: a long block 1^n, a short word W and a counter m. `derive_table.py` finds the table by breadth-first search over the words W:

- It starts with the empty word.
- For each word, each class of m (0, 1, 2, ≥ 3) and each residue n mod 3 (12 combinations per word), it builds the tape and runs the **real Turing machine** for one Bell.
- From that run it reads off either HALT or the next word W', the change Δm and the constant c in n' = (4n + c)/3.
- New words go into the queue.

<p align="center"><img src="diagrams/method_derive_flow.png" alt="derivation of the Bell table" width="420"></p>

The search **closes**: 192 words, 1,662 table entries, 5 of them HALT. Every entry leads either to one of the 192 words or to HALT; no arrow leads out of the table. The 1,662 entries are exactly the reachable combinations of word and class of m, each with 3 residues.

<p align="center"><img src="diagrams/method_word_graph.png" alt="word graph" width="680"></p>
<p align="center"><em>Word graph of the halting machine: 192 words, an arrow W → W' for every table entry. Size and colour show how often a word occurs in the Markov chain (m ≥ 3, log scale). Only the rare words <code>00</code> and <code>00010</code> lead to HALT, when n ≡ 2 (mod 3). Together they occur with probability about 5·10⁻⁹, and only every third of those Bells halts, which gives the halting rate of about 1.6·10⁻⁹ per Bell.</em></p>

### 2. What a closed table proves, and what it does not
- **Proved:** the Bell map is a **finite automaton** with the states (W, min(m,3)), driven by one number n. In each Bell it reads the lowest base-3 digit of n and sets n' = (4n + c)/3. Whether the machine halts depends only on the sequence of residues n mod 3 along the orbit.
- **Markov estimate:** if the residues were random and independent (probability 1/3 each), HALT would be reached with probability 1. HALT is reachable from every state and absorbing, so **almost all** starting values halt, in the sense of 3-adic numbers.
- **Not proved:** the orbit starts from one specific n (n = 4 at Bell 1), and its sequence of residues is completely determined by n' = (4n + c)/3. "Almost all starting values halt" says nothing about this one; it could belong to the exceptional null set and avoid the halting patterns forever. Showing that the digits of (4/3)^b·n behave "randomly enough" is a Collatz-type problem that nobody can solve today.
- **So the simulation is the proof:** the exact iteration found the HALT at Bell 298,793,335, and Dennis confirmed it independently. The Markov estimate only said that searching was worthwhile.
- **The vampire family is the same:** its table is closed as well (2,880 words), and its orbits halt "with probability 1" in the Markov sense. Still, no orbit has halted up to 10¹¹–2·10¹¹ Bells, which fits a rate of about 9·10⁻¹³ per Bell. Whether a given orbit ever halts can only be decided by finding the HALT.
- **What closure is worth anyway:** the simulation needs only the table, not the Turing machine, which is what makes the fast programs (`belldc`, `belldcf`, `belldco`) possible. A formal proof, e.g. in Rocq, also becomes manageable: the finitely many table entries become lemmas, and the rest is the concrete iteration up to the HALT.

### 3. Closed or not: the criterion for candidates
A common first picture is that a few rare transitions lead *out of* the graph, and that the simulation shows HALT is reached before such an exit. That is not the case for the machines above: there are no exits. The state stays in the finite word set forever, and the only question is whether the concrete residue sequence hits a halting word with the right residue.

Exits do exist for another type of machine, where the short word keeps growing and new words keep appearing. There the table never closes, and the method in its present form does not apply.

| table | meaning | examples |
|---|---|---|
| **closed** | finite automaton driven by the digits of n; Markov estimate meaningful; simulation decides | BB(6) halting machine (192 words), vampire family (2,880 words), [BB(7) halting machine](https://github.com/thomasreus-bb/bb7-vampirs) (word plus counter m) |
| **not closed** | the tail carries information itself: a second number on the tape | BB(7) class G ([BB7-vampirs](https://github.com/thomasreus-bb/bb7-vampirs)), Hydra-like BB(2,5) machines, probably many of the BB(2,6) Bell machines in the scan ([BB2-6-vampirs](https://github.com/thomasreus-bb/bb2-6-vampirs)) |

### 4. Recipe for new candidates
1. **Bell structure.** Find a configuration with one long block that grows geometrically from Bell to Bell, plus short words. For finding these: the scans here (`bellscan.c`, the level analysis below), `b3.c` / `auto.py` in BB7-vampirs, and `b3g.c` / `scan.py` (any number of symbols) in BB2-6-vampirs.
2. **Several different short words at a regular growth factor** suggest a vampire. One or two words suggest a needle: all information is in n, and halting needs an exact value.
3. **Derive the table from the real TM** by breadth-first search over the words: `derive_table.py` (halting machine), or the generic `tools/bellstep.c` + `tools/derive2.py` in BB7-vampirs, which also handles counters in the tail. Check that it **closes**.
4. **Markov estimate** of the halting rate. If the expected number of Bells is within reach (up to about 10¹²), simulate.
5. **Exact iteration** with divide and conquer (`belldc3` in base 3, `belldc` / `belldcf` / `belldco` in base 2) until HALT, then check the last Bells on the real machine.
6. **Not closed?** Then the method needs an extension: a Bell state (n, b) with a second number b for the growing tail. That is the natural next step, and it would cover BB(7) class G and the Hydra-like machines.

### 5. Two-number candidates in BB(6): results of 24 Oct 2026
The candidates with several tails but a varying growth factor (nos. 10, 11, 16, 17, 31, 32, 35, 38) were examined with a new tool:

- **`scan/m19/accsim.c`, an accelerated simulator.** It uses blocks of K cells and a run-length encoded tape.
  - *Chain steps.* A sweep across a uniform block costs one operation.
  - *Jumps over repetitions.* If the run structure repeats with constant changes of the counts, many repetitions are applied at once. The step count is exact, because the steps per repetition grow linearly.
  - *Checks.* It gives the exact step counts of known halters: the BB(5) champion with 47,176,870 steps, and several BB(2,6) halters. With and without jumps it reaches the same state.
  - *Start options.* It can start from any Bell configuration and stop at a given tape length. This allows **halting-rate tests**: many real or slightly varied Bell starts, each run over many Bells, counting the halts.

| no. | type | depth reached without HALT | halting rate per Bell |
|---|---|---|---|
| 🟩 10 | two-register ping-pong, exact Bell map (25 Oct) | 10¹⁰ Bells, about 2·10³⁰ steps | HALT only on an exact hit (chance about 1/(9k) at Bell k); known on the BusyBeaverWiki as "probviously halting" (Shawn Ligocki, 2·10¹² steps); the 2 % estimate of 24 Oct is withdrawn |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> 16 | two-register (like 10) | 10³³ steps (exact macro rules) | about 0.7·N^(−1/3), i.e. 7·10⁻¹² after 10³³ steps |
| 🟩 17 | two-register | 10¹⁴ steps | – |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> 31, 32 | vampire-like, base 3 (4/3), nested sub-process; Bell types A/B/C, prefix table mod 6, HALT entries blocked mod 3 (26 Oct) | 10³⁵·⁵ steps (202 Bells) | below 2·10⁻⁶ |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> 35 | register system | 5·10¹⁶ steps | – |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> 37 | multi-register | 10²² steps | at most about 0.1 % |
| 38 | growing list of blocks | 4·10³³ steps | – |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> 105 | vampire-like, base 3 (4/3), small tail counter; exact level map, 35-level residue path to HALT (9 Nov) | 100,000 levels, n ≈ 10¹²⁴⁹⁵ | 1.1·10⁻¹⁴ per level, constant (Markov); expected HALT after ≈ 9·10¹³ levels |

**Assessment of the yellow machines (7 Nov 2026).** The key question is how fast the chance of a HALT falls as the machine grows. If it falls like 1/T per cycle, the sum diverges and the machine halts with probability 1; this is how no. 10 halted, after about 8.3·10⁴¹ steps. If it falls faster, or is blocked by structure, the machine probably never halts.

*HALT likely, ranked by the prospects of a fast simulator:*

| rank | no. | why HALT is likely | prospects with a fast simulator |
|---|---|---|---|
| 1 | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [37](#37) (≡ no. 11) | multi-register system, guide: "lottery, chaotic digits"; at most 0.1 % per Bell measured | **medium**: the decay is unknown. Reached 10²² steps so far; exact macro rules and a measurement as for no. 35 are missing |
| 2 | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [31](#31) / <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [32](#32) (very probably equivalent) | vampire-like, factor 4/3; HALT entries exist; rate < 2·10⁻⁶ per Bell | **uncertain**: if the rate stays constant, a Bell-map simulator in the style of the vampire method (`belldco` did 7·10¹¹ Bells) could succeed. But the HALT entries found are blocked mod 3, so the rate might also be 0 |
| 3 | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [51](#51) / <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [61](#61) (same table) | almost certainly halting: a 108-step halting path is known, with a Lean proof for a whole family | **hopeless**: expected halting time about 10^10^38 steps |

*HALT unlikely:*

| no. | reason |
|---|---|
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [16](#16) | measured (7 Nov 2026): HALT only if an A0 event gives B = 2^(k+1) − k − 1; such events become rarer as the machine grows. No HALT up to 10³³ steps; chance after N steps about 0.7·N^(−1/3) |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [19](#19) | two-number system; unusual left parts become exponentially rarer with every Bell |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [39](#39) | needle type; HALT only beyond level 400 of the fixed chain, chance about 2⁻⁴⁰⁰ per Bell |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [41](#41) | needle type; HALT needs an exact hit, which becomes less likely as n grows; no HALT in 70 Bells up to 8·10⁵⁹ steps |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [44](#44) | no halting case in 50,000 reachable memory words and 44,135 tested group words |

The ranks for "likely" are estimates, not measurements; for no. 37 the halting chance has not yet been studied as closely as for nos. 10, 16 and 35. No. 16 was rank 1 until the measurement of 7 Nov 2026 moved it to "unlikely". Since 8 Nov 2026 no. 16 is marked red.


**New findings for the method:**
1. Besides the vampires there are **two-number machines**. For no. 10 the Bell map on two numbers has been found exactly (25 Oct, see [10](#10)): three Bell types A, B, C, and HALT only when a C Bell leaves exactly 0 or −1 cells. Iterated over 10¹⁰ Bells there is no HALT. (The halting rate of about 2 % estimated on 24 Oct from varied starts was wrong for the real orbit.)
2. Nos. 31/32 are vampires in base 3 whose table only closes with several blocks. This is the natural next step for the table method.
3. Perturbed real Bell starts together with an accelerated simulator give a quick estimate of the halting rate, even without a table.

## The 56 candidates

The column "BB6 sheet" combines the sheet columns Row; Classification; Notes; Sources; Done by (in this order, separated by semicolons, empty fields left out), copied from the community BB6 sheet (tab "Holdouts (From the 1534 list)", read on 29 Oct 2026; Row = row number in the sheet; a sheet status such as CRYPTID is shown in bold before the classification). The Sources numbers link to the referenced post or wiki page; for nos. 58, 67 and 69 only reference 1 is linked so far. Nos. 57–108 are the remaining Bell-like holdouts of the sheet, added for later analysis (see [the section at the end](#candidates-57108-bell-like-holdouts-from-the-bb6-sheet-for-later-analysis)).

Column **Holdout Guide**: status and note from the [BB(6) Holdout Guide](https://claude.ai/artifact/8B8E5ms18otN4XHbEnxaP2) (status of 3 Nov 2026, 607 machines; text copy in `holdout_guide_2026-11-03.txt`), with the machine's number in the guide (#N).

| # | class | machine | factor | verdict<br><img src="diagrams/spacer.png" width="330" height="1" alt=""> | BB6 sheet (row; classification; notes; sources; done by) | Holdout Guide<br><img src="diagrams/spacer.png" width="250" height="1" alt=""> |
|---|---|---|---|---|---|---|
| 🟩 <a id="t1"></a>[1](#1) | 🟩<br>A | 🟩<br>`1RB0RF_1LC---`<br>`1RD0LC_0RE0RD`<br>`1LF1LC_1LE1RA` | 1.55 | vampire family, TM1-F, orbit O2: **HALT at Bell 731,899,010,932** (Ahmer Raza, 30 Oct 2026; confirmed on a second computer by Thomas Reus, 31 Oct) | 1120; Bell-like | **#419 Looks like a lottery**: A Collatz-like map N' = (3N+c)/2 with a prefix counter. Halting prefixes are reachable in the model. |
| 🟩 <a id="t2"></a>[2](#2) | 🟩<br>A | 🟩<br>`1RB---_1LC0RB`<br>`0LD0LC_1RE1RB`<br>`1RD1LF_1LA0LE` | 1.56 | vampire family, TM1, orbit O1: **HALT at Bell 747,242,483,684** (Ahmer Raza, 30 Oct 2026, not yet independently verified) | 1083; Bell-like | **#75 Looks like a lottery**: A Collatz-like map N' = (3N+c)/2 with a prefix counter. Halting prefixes are reachable in the model. |
| 🟩 <a id="t3"></a>[3](#3) | 🟩<br>A | 🟩<br>`1RB0LA_0RC0RB`<br>`1LD1LA_1LC1RE`<br>`1RF0RD_1LC---` | 1.57 | vampire family, TM2, orbit O2: **HALT at Bell 731,899,010,932** (Ahmer Raza, 30 Oct 2026; confirmed on a second computer by Thomas Reus, 31 Oct); **potential cryptid** ([Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) – listed although it halts (orbit O2) | 1073; Bell-like; Probviously halting machine; [1](https://discord.com/channels/960643023006490684/1390082340008755333/1390082340008755333); Peacemaker, Legion, hipparcos, dyuan | **#421 Reported by others**: Others have worked on it or discussed it. |
| 🟩 <a id="t4"></a>[4](#4) | 🟩<br>A | 🟩<br>`1RB0RE_1RC---`<br>`0RD0RC_1LE1LF`<br>`1LD1RA_1RC0LF` | 1.57 | vampire family, TM2', orbit O2: **HALT at Bell 731,899,010,932** (Ahmer Raza, 30 Oct 2026; confirmed on a second computer by Thomas Reus, 31 Oct) | 1111; Bell-like | **#331 Looks like a lottery**: Member of the vampire family. A rough estimate gives a tiny chance of halting per Bell. |
| 🟩 <a id="t5"></a>[5](#5) | 🟩<br>A | 🟩<br>`1RB0LA_0RC0RB`<br>`1LD1LA_1LC1RE`<br>`1RF0RD_1LA---` | 1.56 | vampire family, TM2a, orbit O3: **HALT at Bell 1,961,935,897,288** (Ahmer Raza, 30 Oct 2026, not yet independently verified) | 1131; Bell-like | **#552 Looks like a lottery**: A Collatz-like map N' = (3N+c)/2 with a prefix counter. Halting prefixes are reachable in the model. |
| 🟩 <a id="t6"></a>[6](#6) | 🟩<br>A | 🟩<br>`1RB---_0RC0RB`<br>`1LD1LE_1LC1RF`<br>`1RB0LE_1RA0RD` | 1.58 | vampire family, TM2b, orbit O4: **HALT at Bell 1,941,376,761,248** (Ahmer Raza, 1 Nov 2026, not yet independently verified) | 1107; Bell-like | **#303 Reported by others**: Others have worked on it or discussed it. Member of the vampire family. A rough estimate gives a tiny chance of halting per Bell. |
| 🟩 <a id="t7"></a>[7](#7) | 🟩<br>A | 🟩<br>`1RB0RF_1LC---`<br>`1LF1LD_1RE0LD`<br>`0RC0RE_1LC1RA` | 1.58 | vampire family, TM2b', orbit O4: **HALT at Bell 1,941,376,761,248** (Ahmer Raza, 1 Nov 2026, not yet independently verified) | 1125; Bell-like | **#476 Reported by others**: Others have worked on it or discussed it. Member of the vampire family. A rough estimate gives a tiny chance of halting per Bell. |
| 🟩 <a id="t8"></a>[8](#8) | 🟩<br>B | 🟩<br>`1RB0RB_1LC1RF`<br>`0RD0LB_0RA1LE`<br>`1LD---_0RB0RC` | 1.33 | **halts**, formal proof accepted, no longer a holdout (vampire method, [halt-found repository](https://github.com/thomasreus-bb/halt-found-1rb0rb_1lc1rf_0rd0lb_0ra1le_1ld---_0rb0rc)) | 1078; Bell-like; [1](https://discord.com/channels/960643023006490684/960643023530762341/1309905887451938927); Racheline | – (not in the guide: no longer a holdout) |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t9"></a>[9](#9) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RB_1LB0LC`<br>`1RD1LC_1RE0RA`<br>`0RF1RA_---1LB` | 1.33 | needle-like: only 2 tails (all information in one number) | 756; Quadratic Mess; Part of Category 1 | **#314 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t10"></a>[10](#10) | 🟩<br>B | 🟩<br>`1RB---_0RC0RD`<br>`1LD1RB_0LE0LC`<br>`1RA0LF_1LD1LE`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE) | 1.24 | **HALT after ≈ 8.3·10⁴¹ steps** (exact number in the [chapter](#10)) (Yeyito, 7 Nov 2026; Rocq proof); two-register system, exact Bell map with types A/B/C; no HALT in 10¹⁰ Bells (about 2·10³⁰ steps); HALT needs an exact hit (see [10](#10)) | 688; Cubic Mess; Part of Category 1 | **#395 Reported by others**: Others have worked on it or discussed it. |
| 🟩 <a id="t11"></a>[11](#11) | 🟩<br>B | 🟩<br>`1RB1LB_1RC---`<br>`1LD1LF_1LE0LD`<br>`0LA1RF_1LC0RE` | 1.21 | **equivalent to [37](#37)** ; all information under no. 37 | 703; Cubic Mess | – (not in the guide: removed, equivalent to no. 37) |
| <a id="t12"></a>12 | entfernt | | | | | |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t13"></a>[13](#13) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RF_1RC1RF`<br>`1LD0LE_---1LC`<br>`1RA1LE_1LC1RB`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB) | 1.33 | needle: exact Bell map (Sheep, Apr 2026; checked 10 Nov 2026), HALT iff n + 2 = 2^k; 2·10⁶ Bells to n ≈ 10²⁴¹⁷⁹⁶ without HALT: convergent, almost certainly never halts (Collatz-like, no proof) | 754; Quadratic Mess; Part of Category 1; [1](https://discord.com/channels/960643023006490684/1448375857046360094/1491403477421785158); sheep | **#503 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t14"></a>[14](#14) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LF_1LC1RA`<br>`0RE0RD_---1LE`<br>`1LF1RC_1LC1LA`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA) | 1.21 | needle: exact Collatz-like map on (m, r), HALT only if a cycle ends with m = 2^k − k − 1; very probably non-halting (see [14](#14)) | 797; Quadratic Mess | **#565 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t15"></a>[15](#15) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RB_1LC1RE`<br>`1LF0LD_1RA1LD`<br>`1RC1RB_---1LC`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC) | 1.36 | needle-like: only 2 tails (all information in one number) | 747; **CRYPTID**, Quadratic Mess; Cryptid, Part of Category 1; [1](https://wiki.bbchallenge.org/wiki/1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC); Andrew Ducharme, DrDisentangle | **#198 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t16"></a>[16](#16) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LF_1RC1RF`<br>`0LD1RE_---1LC`<br>`0RB1RE_1LA0LE` | 1.26 | two-register system like 10; exact macro rules, no HALT up to 10³³ steps | 700; Cubic Mess | **#81 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t17"></a>[17](#17) | 🟩<br>B | 🟩<br>`1RB0RC_1RC---`<br>`1LD1RE_1LE0LD`<br>`1RA0LF_0RC0RB` | 1.29 | two-register system; no HALT up to 10¹⁴ steps | 766; Quadratic Mess | **#61 Proof in PR #55** (status of 5 Nov 2026; before: "Proof ready, PR soon") |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t18"></a>[18](#18) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_1LC0LD`<br>`0RF0LD_0LE0RA`<br>`0LC1RA_1RC1RD` | 1.20 (3/2 and 9/8 levels) | Bell events E 0⁶(10)ⁿT: 3/2 map with a second counter k in the tail (9/8 phases); HALT only from R_2i at n = 24i+21 (15 Nov 2026) | 1101; Bell-like | **#268 Looks like a lottery**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t19"></a>[19](#19) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>B | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB0LC_1LA1RE`<br>`1LD1RE_1RE0LA`<br>`0RA1RF_0RB---` | 1.32 | **two-number system** (examined in detail, see [19](#19)): no HALT found | 1077; Bell-like; [1](https://discord.com/channels/960643023006490684/1337004420138799106/1337004420138799106); nerdyjoe | **#556 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t20"></a>[20](#20) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1LA0RD`<br>`0LB1LF_1RE1LC`<br>`1LC0RB_0LA---` | 1.40 | needle-like: only 2 tails (all information in one number) | 1098; Bell-like | **#237 Some structure seen**: A 3/2 Bell whose phases spawn nested counters. |
| 🟩 <a id="t21"></a>[21](#21) | 🟩<br>B | 🟩<br>`1RB0LE_1RC1RE`<br>`0RD1RC_1LA0LB`<br>`1LF0RB_---1LD` | 1.40 | **solved** (proved in busycoq); needle-like: only 1 tail (all information in one number) | 932; Fractal in Bouncer | – (not in the guide: proved in busycoq after 30 Oct 2026, the one machine the guide removes from the 608 list) |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t22"></a>[22](#22) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RB_1LC0LF`<br>`1RD0LB_1RE1RC`<br>`0RA---_1LA1RE` | 1.40 | busycoq [PR #127](https://github.com/ccz181078/busycoq/pull/127) (open, 1 Dec 2026): exact halting reduction in Rocq, not a nonhalting proof; needle-like: only 2 tails (all information in one number) | 782; Quadratic Mess | **#336 Looks like a lottery**: Close to a known machine with 3 entries changed. Built tapes halt at specific values tied to the machine's own orbit. |
| 🟩 <a id="t23"></a>[23](#23) | 🟩<br>B | 🟩<br>`1RB0LD_0RC1RD`<br>`1LA1RA_1LE0LE`<br>`1RF0LA_0RA---` | 1.39 | **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173)); Lean proof: DeepMind cryptids [PR #37](https://github.com/google-deepmind/cryptids/pull/37) (26 Nov 2026); Rocq proof: busycoq [PR #122](https://github.com/ccz181078/busycoq/pull/122) (merged 1 Dec 2026); no clear single-block Bell configuration found | 1115; Bell-like | **#385 Proof in an open PR**: Open PR 44, by Claude (Heron), proves that it never halts. Not merged yet. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t24"></a>[24](#24) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_1LC0RA`<br>`1RA1LB_1LA1LE`<br>`1RF0LC_---0RE`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE) | 1.25 | needle-like: only 1 tail (all information in one number) | 750; Quadratic Mess; Potential cryptid, Part of Category 1. BMO 5.; [1](https://wiki.bbchallenge.org/wiki/1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE); dyuan, mxdys | **#186 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t25"></a>[25](#25) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1LC0RD`<br>`0RA1LD_0LC1RA`<br>`1LF1LA_---1LA` | 1.55 | 4/3 Bell, the tail is a second Bell counter; HALT iff the tail counter reaches about 4n (exact level map, 100,000 levels to n ≈ 10¹²⁴⁹⁵ without HALT, 9 Nov 2026): Collatz-like lottery, chance far below 10⁻¹⁰⁰⁰; needle-like: only 2 tails (all information in one number) | 1085; Bell-like | **#118 Looks like a lottery**: A 4/3 Bell where a second counter drains the main one. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t26"></a>[26](#26) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1LA0RD`<br>`1LB1LF_1LE1RE`<br>`0LA0RB_0LB---` | 1.37 | needle-like: only 2 tails (all information in one number) | 1103; Bell-like | **#290 Little known** (being worked on): One table, three starts. Being decoded now. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t27"></a>[27](#27) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1LC0RD`<br>`0LE1LA_0RF1RA`<br>`1LA0LA_---0RB` | 1.64 | needle-like: only 1 tail (all information in one number) | 789; Quadratic Mess | **#475 Rules known, no proof**: A 3/2 map (a,b) to (a-2,b+3) with a complete event model, not in Rocq. The open question is whether every state returns. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t28"></a>[28](#28) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LE_1LC0RA`<br>`0RF0LD_1LE1LA`<br>`1RC0LB_---1RC`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC) | 1.24 | no clear single-block Bell configuration found | 752; Quadratic Mess; Very strange machine; [1](https://wiki.bbchallenge.org/wiki/1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC); -d | **#399 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t29"></a>[29](#29) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_1LC0RC`<br>`0RF1RA_0LE1LA`<br>`1RC0LA_---0RB` | 1.49 | needle-like: only 2 tails (all information in one number) | 799; Quadratic Mess | **#579 Rules known, no proof**: A 3/2 map (a,b) to (a-2,b+3) with a complete event model, not in Rocq. The open question is whether every state returns. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t30"></a>[30](#30) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1LB1RC`<br>`0RF0RD_1RE0LA`<br>`1LA1RE_---0RB` | 1.54 | nested recursion G (exact, 8 Nov 2026): HALT only if an argument equals 2^k − 4; arguments now over 6000 digits, so the chance is practically 0; needle-like: only 1 tail (all information in one number) | 791; Quadratic Mess | **#508 Rules known, no proof**: A nested recursion G(b) = b + G(1 + G(b/2 - 2)). It halts if and only if it evaluates G(4). |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t31"></a>[31](#31) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RF_1RC0LD`<br>`1LB1RA_1RE1LE`<br>`0RC0LB_0RB---` | 1.34 | **vampire-like, base 3 (factor 4/3)** with a nested sub-process; Bell types A/B/C; prefix table mod 6 without reachable HALT, not closed (nested levels); no HALT in 202 Bells (10³⁵·⁵ steps) | 1097; Bell-like | **#234 Little known** (being worked on): One table, three starts. Being decoded now. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t32"></a>[32](#32) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LB_0RC0LD`<br>`1LD1RE_1RC0LA`<br>`1RD1RF_0RD---` | 1.33 | same dynamics as 31 | 1119; Bell-like | **#418 Little known** (being worked on): One table, three starts. Being decoded now. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t33"></a>[33](#33) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LA_1LC0RE`<br>`1LF1LD_0RB0LA`<br>`1RC1RE_---0LD`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/Space_Needle) | 1.69 | needle-like: only 1 tail (all information in one number) | 693; Cubic Mess; Space Needle. BMO 6. **CRYPTID**, probviously nonhalting (Space Needle, [wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids)); [1](https://wiki.bbchallenge.org/wiki/1RB1LA_1LC0RE_1LF1LD_0RB0LA_1RC1RE_---0LD); Katelyn Douchette | **#366 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t34"></a>[34](#34) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RC_1LC1LC`<br>`1RE0LD_1LB1RF`<br>`---1RA_0RD1RD`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD) | 1.34 | no clear single-block Bell configuration found | 792; Quadratic Mess | **#524 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t35"></a>[35](#35) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_0RC0LD`<br>`1LB1RC_0LE0LF`<br>`1RD1LE_1RF1RA` | 1.25 | register system; no HALT up to 5·10¹⁶ steps | 697; Cubic Mess | **#57 Looks like a lottery**: Halts if and only if it reaches one of three critical pairs. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t36"></a>[36](#36) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>B | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1LC0RD`<br>`0LE1LA_---1RA`<br>`1RF0LA_0RF0RB` | 1.56 | same type as 27 and 29: sweep rule (a,b) → (a−2,b+3), t always a multiple of 3; HALT only for t = 0 or t not divisible by 3 (17 Nov 2026) | 783; Quadratic Mess | **#344 Rules known, no proof**: A 3/2 map (a,b) to (a-2,b+3) with a complete event model, not in Rocq. The open question is whether every state returns. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t37"></a>[37](#37) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>B | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB1RF_1RC0RB`<br>`0RD1LF_1LE1RE`<br>`1LA---_1RA0LC` | 1.26 | multi-register system; no HALT up to 10²² steps; low halting rate; **equivalent to [11](#11)** | 729; Cubic Mess | **#460 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t38"></a>[38](#38) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_1LC0RA`<br>`0LD0LB_1RE0LB`<br>`1RF---_0RB0RC` | 1.55 | growing list of blocks (nested); no HALT up to 4·10³³ steps | 973; Chaotic Bell Class 2 | **#353 Reported by others**: Someone reported a proof. We have not verified it. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t39"></a>[39](#39) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>C | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB1LC_1LC0RF`<br>`0LF1LD_0LE---`<br>`1RF1LC_1LE0RA` | 1.36 | needle-like: only 2 tails (all information in one number); **analysed** (2 Nov 2026): main block plus a tail counter that follows one fixed chain; no HALT on the chain up to level 400, so very probably non-halting; see below | 1122; Bell-like | **#442 Some structure seen**: A 3/2 Bell whose phases spawn nested counters. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t40"></a>[40](#40) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RD_0RC1RE`<br>`1RD0LA_1LE1LC`<br>`1RF0LD_---0RA`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/Lucy%27s_Moonlight) | 1.48 | no clear single-block Bell configuration found; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1060; **CRYPTID**, Bell-like; Lucy's Moonlight. Part of Category 1; [1](https://wiki.bbchallenge.org/wiki/Lucy%27s_Moonlight); Racheline, Shawn Ligocki | **#569 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t41"></a>[41](#41) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_1RC0RA`<br>`1LA1RE_0LA0LB`<br>`0RB1RF_---1RD`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD) | 1.40 | needle-like: only 1 tail (all information in one number) | 755; Quadratic Mess; Part of Category 1 | **#112 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t42"></a>[42](#42) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>C | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB0RF_1LC0RA`<br>`1LD1LB_0LE---`<br>`1LA0LA_1RE1LD` | 1.42 | needle-like: only 1 tail (all information in one number); **exact event rules; halts iff a merge with even c has e in H = {2, 28, 74, 114, 288, …} (13 Nov 2026), probviously non-halting** | 761; Quadratic Mess | **#37 Looks like a lottery**: Close to a known machine with 3 entries changed. Built tapes halt at specific values tied to the machine's own orbit. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t43"></a>[43](#43) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RE_0RC---`<br>`1RD0RD_1LE0LF`<br>`1RA0LD_1LC1RB` | 1.41 | busycoq [PR #127](https://github.com/ccz181078/busycoq/pull/127) (open, 1 Dec 2026): exact halting reduction in Rocq, not a nonhalting proof; needle-like: only 2 tails (all information in one number) | 760; Quadratic Mess | **#25 Reported by others**: Others have worked on it or discussed it. Close to a known machine with 3 entries changed. Built tapes halt at specific values tied to the machine's own orbit. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t44"></a>[44](#44) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_1LC0RA`<br>`0LD1LB_1LA1LE`<br>`0LB0LF_1LD---` | 1.90 | needle-like: only 1 tail (all information in one number) | 1127; Bell-like | **#507 Rules known, no proof**: One table, four starts. Exact macro law proved in Rocq. Real runs stay small, but the residues behave like Collatz digits, so a proof has to allow every sequence. |
| 🟩 <a id="t45"></a>[45](#45) | 🟩<br>C | 🟩<br>`1RB0LD_1LC0RD`<br>`1LA0LC_1RE0LB`<br>`1RB1RF_0LD---` | 1.53 | **never halts**: open [PR 78](https://github.com/ccz181078/busycoq/pull/78) (Dahoas, 17 Nov 2026); no clear single-block Bell configuration found | 768; Quadratic Mess | **#104 Some structure seen**: Same table as another holdout, from another start. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t46"></a>[46](#46) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_1RC1LE`<br>`0RD0RF_0RE0LA`<br>`1LF0LB_1LA1LD` | 1.74 | needle-like: only 2 tails (all information in one number) | 751; Quadratic Mess; Simulated to 1e2848; [1](https://discord.com/channels/960643023006490684/1239205785913790465/1456268738428145684); Alistaire | **#103 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t47"></a>[47](#47) | 🟩<br>C | 🟩<br>`1RB0LF_1LC0LD`<br>`1RD1LB_---1RE`<br>`0RA1RE_1LA0LE` | 1.47 | needle-like: only 1 tail (all information in one number) | 764; Quadratic Mess | **#56 Proof in an open PR**: Open [PR 67](https://github.com/ccz181078/busycoq/pull/67), by Dahoas (12 Nov 2026), proves that it never halts. Not merged yet. (Before: "Cryptid: Its halting reduces to a Collatz-like question.") |
| 🟩 <a id="t48"></a>[48](#48) | 🟩<br>C | 🟩<br>`1RB1RD_1LC0LE`<br>`1LD0LB_0RB0RA`<br>`1RD1LF_0LC---` | 1.52 | translated cycler with period 4.1·10²⁴ steps (exact Lin check on the accelerated simulation): never halts, if the simulator is exact (8 Nov 2026); | 29; Unknown; Simulated to 1.08e17 steps.; [1](https://discord.com/channels/960643023006490684/1239205785913790465/1456934113943621653); Alistaire | **#38 Rules known, no proof**: Exact sweep laws. A phase map picks (5b+d)/3, (7b+d)/5 or b+13 by residues. Built tapes can halt. |
| <a id="t49"></a>49 | entfernt | | | | | |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t50"></a>[50](#50) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RB_1LC0RE`<br>`---1LD_0RA1LB`<br>`1RA1LF_0LE1LE`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE) | 1.50 | no clear single-block Bell configuration found | 794; Quadratic Mess | **#548 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t51"></a>[51](#51) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_1LC0RA`<br>`1LA1LD_1LC1LF`<br>`0LC0LB_1LE---` | 1.60 | needle-like: only 1 tail (all information in one number); **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) – "equivalent to no. 61 (?)" there | 1063; **CRYPTID**, Bell-like; Probviously halting cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA); -d | **#369 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t52"></a>[52](#52) | 🟩<br>C | 🟩<br>`1RB0LC_1RC1RF`<br>`1LD0RA_1LE0LD`<br>`1RC0LA_0LA---` | 1.61 | **never halts**: open [PR 79](https://github.com/ccz181078/busycoq/pull/79) (Dahoas, 17 Nov 2026); stack of counters; HALT only for one exact z per level with an empty stack (17, 44, 285, 712, …); chance converges, about 10⁻⁵ after 10¹¹ steps (8 Nov 2026); no clear single-block Bell configuration found | 765; Quadratic Mess | **#58 Rules known, no proof**: A stack of counters drained by a level chain. A halt needs an exact hit of a small target set. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t53"></a>[53](#53) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RE_1LC1RE`<br>`---1LD_1LE0LB`<br>`0RF0LD_1RD1RA` | 1.66 | several long segments (sibling of no. 85); HALT only while a segment is small (35 % for start size < 100, 0 % above 1,000), no HALT to 10³⁰⁰ (10 Nov 2026): convergent lottery, remaining chance ≈ 10⁻⁷⁰ | 1080; Bell-like | **#18 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t54"></a>[54](#54) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RF_1LC---`<br>`1LE1RD_1RA0RC`<br>`0LF0LA_0LD0RB` | 1.53 | needle-like: only 1 tail (all information in one number) | 787; Quadratic Mess | **#464 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t55"></a>[55](#55) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LF_0RC1RD`<br>`1LA1LD_1LE0RA`<br>`---1LC_0LA1LA`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA) | 1.48 | no clear single-block Bell configuration found | 770; Quadratic Mess | **#136 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t56"></a>[56](#56) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>C | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LE_1LB1LC`<br>`1RD0LE_---0RB`<br>`1RF1LA_0RA0RD`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD) | 1.43 | needle-like: only 1 tail (all information in one number) | 753; Quadratic Mess; Simulated to 10^190,000; [1](https://wiki.bbchallenge.org/wiki/User:Polygon/Page_for_analyses#1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD_(bbch)); [2](https://discord.com/channels/960643023006490684/1239205785913790465/1453010575901593643); [3](https://discord.com/channels/960643023006490684/1466628778905305292/1466628778905305292); Polygon, hipparcos | **#93 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t57"></a>[57](#57) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RC_1LC1LE`<br>`1RA1RD_0RF0RE`<br>`1LA0LB_---1RA` | – | for later analysis | 1057; **CRYPTID**, Bell-like; A variant of Hydra and Antihydra; [1](https://wiki.bbchallenge.org/wiki/1RB1RC_1LC1LE_1RA1RD_0RF0RE_1LA0LB_---1RA); mxdys, dyuan | **#591 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t58"></a>[58](#58) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_1RC1RF`<br>`1LA0RA_0LA0LE`<br>`1LD1LA_0RB---` | – | for later analysis | 1058; **CRYPTID**, Bell-like; Antihydra-like cryptid, probviously nonhalting; [1](https://discord.com/channels/960643023006490684/1239205785913790465/1280916092683812916); 2; 3; dyuan, mxdys | **#497 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t59"></a>[59](#59) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RA_0LC1LE`<br>`1LD1LC_1LA0LB`<br>`1LF1RE_---0RA` | – | for later analysis | 1059; **CRYPTID**, Bell-like; Antihydra. Part of Category 1; [1](https://wiki.bbchallenge.org/wiki/Antihydra) | **#36 Cryptid**: Antihydra, the best-known cryptid. Its halting is a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t60"></a>[60](#60) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RA_0RC1RC`<br>`1LD0LF_0LE1LE`<br>`1RA0LB_---0LC` | – | for later analysis; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1061; **CRYPTID**, Bell-like; One of (canonical) collection of 16 probviously halting tetrational cryptids; [1](https://wiki.bbchallenge.org/wiki/1RB1RA_0RC1RC_1LD0LF_0LE1LE_1RA0LB_---0LC); mxdys | **#89 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t61"></a>[61](#61) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_0RC0RE`<br>`1RD1RF_1LE0LB`<br>`1RC0LD_1RC1RA` | – | for later analysis; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1062; **CRYPTID**, Bell-like; Probviously halting cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA); Racheline | **#62 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t62"></a>[62](#62) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_1RC1RA`<br>`1LD0RB_1LE1LA`<br>`1RF0RC_---1RE`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE) | – | tetrational phases; HALT only at a phase end, chance ½ each; no HALT up to about 10^80,000 steps, next chance after about 10^(10^40,000) steps (8 Nov 2026); **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1064; **CRYPTID**, Bell-like; Probviously halting cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE); mxdys | **#536 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t63"></a>[63](#63) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1LC0RD`<br>`1LF1LA_1LB1RE`<br>`1RB1LE_---0LE` | – | for later analysis; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1065; **CRYPTID**, Bell-like; Probviously halting tetrational cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE); Racheline | **#72 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t64"></a>[64](#64) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_1LC1LD`<br>`0RA0LD_1LB0LA`<br>`1RF1RA_---1LB` | – | for later analysis; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1066; **CRYPTID**, Bell-like; Probviously halting tetrational cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB0RE_1LC1LD_0RA0LD_1LB0LA_1RF1RA_---1LB); Racheline, N1vi | **#179 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t65"></a>[65](#65) | 🟩<br>– | 🟩<br>`1RB1RE_1LC1LD`<br>`---1LA_1LB1LE`<br>`0RF0RA_1LD1RF`<br>[**wiki**](https://wiki.bbchallenge.org/wiki/1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF) | – | **HALTS** (29 Nov 2026, Yeyito777: H^m(10) odd for m = 114,817,814,715,809, Rocq + certified run); our analysis (10 Nov: exact rules, B = 6, 23, 300, 459,271,258,863,234; the cycle after the current one halts, decided by s_t mod 4 for t ≈ 1.15·10¹⁴) was correct; **potential cryptid** ([Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1067; **CRYPTID**, Bell-like; Probviously halting tetrational cryptid; [1](https://wiki.bbchallenge.org/wiki/1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF); Racheline | **#412 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t66"></a>[66](#66) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0LC0RF`<br>`1RD1LC_0RA1LE`<br>`---0LD_1LF1LA` | – | for later analysis; **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1068; **CRYPTID**, Bell-like; Probviously halting tetrational cryptid, Part of Category 1; [1](https://wiki.bbchallenge.org/wiki/1RB0LC_0LC0RF_1RD1LC_0RA1LE_---0LD_1LF1LA); Racheline | **#284 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t67"></a>[67](#67) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_1RC1RE`<br>`0LA1LB_0LD1LC`<br>`1RF0RA_---0RC` | – | for later analysis | 1069; **CRYPTID**, Bell-like; Probviously nonhalting cryptid, similar to Antihydra; [1](https://discord.com/channels/960643023006490684/1239205785913790465/1275205992405274656), 2; mxdys | **#325 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t68"></a>[68](#68) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LB_1LC0RE`<br>`1LA1LD_0LC---`<br>`0RB0RF_1RE1RB` | – | for later analysis | 1070; **CRYPTID**, Bell-like; Probviously nonhalting cryptid, similar to Antihydra; [1](https://wiki.bbchallenge.org/wiki/1RB0LB_1LC0RE_1LA1LD_0LC---_0RB0RF_1RE1RB); Racheline | **#180 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t69"></a>[69](#69) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LE_0LC0LB`<br>`1RD1LC_1RD1RA`<br>`1RF0LA_---1RE` | – | for later analysis; behaves like the probviously halting cryptids, but estimated 3/5 chance of becoming a translated cycler and 2/5 chance of halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids)); **potential cryptid** ([Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)) | 1071; **CRYPTID**, Bell-like; Tetrational cryptid (3/5 of becoming TC, 2/5 of halting), see source 2 for more exact chances and refinements, Part of Category 1; [1](https://wiki.bbchallenge.org/wiki/1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_---1RE), 2; Racheline | **#320 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t70"></a>[70](#70) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>– | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB1RF_1LC1RD`<br>`1LA1LC_1RA0RE`<br>`1RD1LA_---0LE` | – | for later analysis | 1074; Bell-like; Simulated to 10^4600 steps, code with log reduction; [1](https://discord.com/channels/960643023006490684/1451285809553477763/1451285809553477763); nerdyjoe | **#148 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t71"></a>[71](#71) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RD_1LC0LE`<br>`1RA0LB_1RA1RF`<br>`0RA0RC_1RE---` | – | for later analysis | 1075; Bell-like; Could be solvable | **#212 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t72"></a>[72](#72) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LE_1LC1RC`<br>`1LA1RD_1LD0RB`<br>`0LC0LF_0LB---` | – | **same machine as no. 73** (mirrored, states renamed), started in state B; handled together with [73](#73), the runs never meet; earlier note: same level map as no. 73; 50,000 levels to n ≈ 10⁸⁸⁰⁶, no HALT for any residue sequence up to depth 400 (10 Nov 2026): HALT very unlikely, proof candidate together with no. 73 | 1076; Bell-like; [1](https://discord.com/channels/960643023006490684/1400456788955893840/1404371323265876010); -d | **#84 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t73"></a>[73](#73) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LF_1LC1RD`<br>`1RA1LA_0RA0RE`<br>`0RC---_1RF0LC` | – | 3/2 Bell, exact level map, 50,000 levels to n ≈ 10⁸⁸⁰⁶; HALT only from tails the real run never produces (9 Nov 2026): HALT very unlikely, candidate for a proof | 1079; Bell-like | **#12 Looks like a lottery**: A 3/2 Bell. Every known halt needs a case that real transitions avoid. |
| 🟩 <a id="t74"></a>[74](#74) | 🟩<br>– | 🟩<br>`1RB0RD_1RC0LF`<br>`1LA0LB_---1RE`<br>`1LB1RA_0LC0RA` | – | **never halts**: open [PR 70](https://github.com/ccz181078/busycoq/pull/70) (Zohu, 16 Nov 2026) proves that it never halts | 1081; Bell-like | **#42 Some structure seen**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| 🟩 <a id="t75"></a>[75](#75) | 🟩<br>– | 🟩<br>`1RB1RD_1RC1LD`<br>`0LA1RA_1LE0RC`<br>`---1LF_0LA0LB` | – | **never halts: Rocq proof in busycoq, 29 Dec 2026 ([`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v), ccz181078)** | 1082; Bell-like | **#67 Rules known, no proof**: One table, two starts. Law proved in Rocq: a 4/3 map whose branches depend on n mod 6. Collatz-like, with a large margin so far. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t76"></a>[76](#76) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LF_1LC0RD`<br>`---1LD_1RB1RE`<br>`1LA0LB_0LA0LE` | – | for later analysis | 1086; Bell-like | **#129 Rules known, no proof** (being worked on): Exact macro machine proved in Rocq for all sizes. A halt needs one rare event that real runs avoid. No invariant yet. |
| 🟩 <a id="t77"></a>[77](#77) | 🟩<br>– | 🟩<br>`1RB0LF_1LC0LA`<br>`1RA0RD_---1RE`<br>`1LA1RC_0LB0RC` | – | **never halts**: open [PR 69](https://github.com/ccz181078/busycoq/pull/69) (Zohu, 16 Nov 2026) proves that it never halts | 1087; Bell-like | **#140 Some structure seen**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| 🟩 <a id="t78"></a>[78](#78) | 🟩<br>– | 🟩<br>`1RB1LF_1RC1LD`<br>`1LB1LE_1LE0LD`<br>`0LA0RE_1RD---` | – | **halts: merged PR [#171](https://github.com/ccz181078/busycoq/pull/171) (30 Dec 2026)** | 1088; Bell-like | **#150 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| 🟩 <a id="t79"></a>[79](#79) | 🟩<br>– | 🟩<br>`1RB1LC_1LA1LD`<br>`1LD0LC_0LE0RD`<br>`1RA1LF_1RC---` | – | **halts: open PR [#174](https://github.com/ccz181078/busycoq/pull/174) (30 Dec 2026)** | 1089; Bell-like | **#160 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t80"></a>[80](#80) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RA_1LC0RB`<br>`1LE0LD_0LB1LD`<br>`0RA0LF_---0RE` | – | for later analysis | 1090; Bell-like | **#174 Some structure seen**: A Bell with an escalating refill: a counter that counts down and refills at growing levels. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t81"></a>[81](#81) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_0RC1RA`<br>`1RD1RE_1LA0LE`<br>`0RA0RF_1RC---` | – | for later analysis | 1091; Bell-like | **#175 Rules known, no proof**: One table, four starts. Exact macro law proved in Rocq. Real runs stay small, but the residues behave like Collatz digits, so a proof has to allow every sequence. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t82"></a>[82](#82) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_0LC1LE`<br>`0RD1LD_1RA1LF`<br>`1LC0RA_0LB---` | – | for later analysis | 1092; Bell-like | **#197 Looks like a lottery**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| 🟩 <a id="t83"></a>[83](#83) | 🟩<br>– | 🟩<br>`1RB1RA_1LC0RB`<br>`1LD0LB_1RA0LE`<br>`---1LF_1LB0LA` | – | for later analysis | 1093; Bell-like | **#204 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| 🟩 <a id="t84"></a>[84](#84) | 🟩<br>– | 🟩<br>`1RB0LC_1LC0RE`<br>`1RF1LD_1LA0LB`<br>`1RD1RA_1LB---` | – | for later analysis | 1094; Bell-like | **#207 Proof in an open PR**: Open PR 47, by Dahoas, proves that it halts. Not merged yet. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t85"></a>[85](#85) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RF_0LC1RE`<br>`---1LD_1LE0LB`<br>`0RF0LD_1RD1RA` | – | 3/2 Bell with several long segments; 92 outer events to 10³⁰⁰ and about 900 perturbed outer events without HALT (9 Nov 2026): HALT unlikely | 1095; Bell-like | **#208 Looks like a lottery**: A 3/2 Bell with several long segments. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t86"></a>[86](#86) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>– | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB0RE_1RC0RF`<br>`1LD1RA_1LB1LD`<br>`1RA1LB_---0LD` | – | for later analysis | 1099; Bell-like | **#241 Looks like a lottery**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t87"></a>[87](#87) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1RC0RF`<br>`1RD0LB_1RE0LD`<br>`1LF---_0RA1LA` | – | for later analysis | 1100; Bell-like | **#245 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t88"></a>[88](#88) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1RC0RF`<br>`0RD0RB_1RE0RC`<br>`1LA0LA_1RA---` | – | several counters (gaps ×3/2, main gap ×2 per phase); 11,860 perturbed phases without HALT (9 Nov 2026): HALT unlikely | 1102; Bell-like | **#269 Some structure seen**: A Bell with several counters, growing by about 3/2 or by irregular doubling. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t89"></a>[89](#89) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_1RC1RE`<br>`1LD0LE_1RF0LC`<br>`0RD0RA_0RB1RD` | – | for later analysis | 1104; Bell-like | **#297 Rules known, no proof**: One table, four starts. Exact macro law proved in Rocq. Real runs stay small, but the residues behave like Collatz digits, so a proof has to allow every sequence. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t90"></a>[90](#90) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LB_1LC1LA`<br>`1RD0LB_1RA1RE`<br>`1RF0RD_---1RD` | – | for later analysis | 1108; Bell-like | **#321 Looks like a lottery**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t91"></a>[91](#91) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LA_1RC0RE`<br>`0LD0RF_1LA1LD`<br>`0RA1RE_---0LC` | – | for later analysis | 1110; Bell-like | **#326 Some structure seen**: A Bell with an escalating refill: a counter that counts down and refills at growing levels. |
| 🟩 <a id="t92"></a>[92](#92) | 🟩<br>– | 🟩<br>`1RB0RA_0RC0LB`<br>`1LD1RF_1LE1RA`<br>`1RD1RB_1LA---` | – | **halts: merged PR [#171](https://github.com/ccz181078/busycoq/pull/171) (30 Dec 2026)** | 1113; Bell-like | **#349 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t93"></a>[93](#93) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1RC1RE`<br>`1LA0LD_0RB0RA`<br>`1RB1RF_1RD---` | – | for later analysis | 1114; Bell-like | **#377 Reported by others**: Others have worked on it or discussed it. |
| 🟩 <a id="t94"></a>[94](#94) | 🟩<br>– | 🟩<br>`1RB0RA_1LC0LE`<br>`1RA1LD_0LB1LF`<br>`1LD0RC_1LB---` | – | for later analysis | 1116; Bell-like | **Nonhalting proof in Rocq merged in busycoq (9 Dec 2026, [commit e4a955c](https://github.com/ccz181078/busycoq/commit/e4a955c20b65a1ed478e83a402babcbeb6bd662f), from PR [#130](https://github.com/ccz181078/busycoq/pull/130))**; **#398 Rules known, no proof** (being worked on): One table, two starts. Token rules proved in Rocq. Marks on a periodic background act as a base-3 odometer. Invariant open. |
| 🟩 <a id="t95"></a>[95](#95) | 🟩<br>– | 🟩<br>`1RB0LE_1RC---`<br>`1RD1RE_1LA0RF`<br>`0RC0LA_0LC0RB` | – | **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173)); Bell types A/B/C (list of counters), 102 Bells (≈10⁷⁹ steps) without HALT, see below | 1117; Bell-like | **#401 Proof in an open PR**: Open PR 44, by Claude (Heron), proves that it never halts. Not merged yet. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t96"></a>[96](#96) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RE_1LC0LE`<br>`1RD0LB_0RA1RC`<br>`0RC0RF_1RA---` | – | for later analysis | 1118; Bell-like | **#410 Rules known, no proof**: One table, four starts. Exact macro law proved in Rocq. Real runs stay small, but the residues behave like Collatz digits, so a proof has to allow every sequence. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t97"></a>[97](#97) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LB_1RC1LD`<br>`1LA1RE_1RD0LA`<br>`0RB0RF_0RA---` | – | **same machine as no. 73** (states renamed), started in state C; handled together with [73](#73), the runs never meet; earlier note: same level map as nos. 72 and 73; 50,000 levels to n ≈ 10⁸⁸⁰⁶, no HALT for any residue sequence up to depth 400 (10 Nov 2026): HALT very unlikely, proof candidate together with 72 and 73 | 1121; Bell-like | **#440 Looks like a lottery**: A 3/2 Bell. Every known halt needs a case that real transitions avoid. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t98"></a>[98](#98) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LA_1LC0RE`<br>`1LF1LD_1RE0LC`<br>`1LB1RA_---0LA` | – | for later analysis | 1123; Bell-like | **#459 Cryptid**: Its halting reduces to a Collatz-like question. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t99"></a>[99](#99) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC1RF`<br>`1RE0LD_1LC1LA`<br>`---1RD_0RB0RA` | – | for later analysis | 1124; Bell-like | **#465 Rules known, no proof** (being worked on): Exact macro machine proved in Rocq for all sizes. A halt needs one rare event that real runs avoid. No invariant yet. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t100"></a>[100](#100) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RD_1LC0RD`<br>`1RF1RB_1LE0RA`<br>`0LB0LE_---0RC` | – | for later analysis | 1126; Bell-like | **#478 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t101"></a>[101](#101) | 🟩<br>– | 🟩<br>`1RB1RC_1LC0LF`<br>`1RF0LD_0RE1LB`<br>`1RC---_1LD0RA` | – | for later analysis | 1128; Bell-like | **#512 Proof in an open PR**: Open PR 47, by Dahoas, proves that it halts. Not merged yet. |
| 🟩 <a id="t102"></a>[102](#102) | 🟩<br>– | 🟩<br>`1RB1RA_0LC0RA`<br>`1RC1LD_0LB1LE`<br>`1LF0RC_---0LD` | – | **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173)); for later analysis | 1129; Bell-like | **#528 Proof in an open PR**: Open PR 44, by Claude (Heron), proves that it never halts. Not merged yet. |
| 🟩 <a id="t103"></a>[103](#103) | 🟩<br>– | 🟩<br>`1RB0RE_1LC1RD`<br>`1LA0LC_0RA1RF`<br>`1RD0LB_1RA---` | – | for later analysis | 1130; Bell-like | **Nonhalting proof in Rocq merged in busycoq (9 Dec 2026, [commit e4a955c](https://github.com/ccz181078/busycoq/commit/e4a955c20b65a1ed478e83a402babcbeb6bd662f), from PR [#138](https://github.com/ccz181078/busycoq/pull/138))**; **#530 Rules known, no proof** (being worked on): One table, two starts. Token rules proved in Rocq. Marks on a periodic background act as a base-3 odometer. Invariant open. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t104"></a>[104](#104) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RE_1LC1LB`<br>`1LE0LD_1LE1LC`<br>`0RF1RA_---1RA` | – | for later analysis | 1133; Bell-like | **#595 Looks like a lottery**: Labelled Bell-like, but no clear Bell events up to 3e8 steps. No rule found at 1e9. |
| <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> <a id="t105"></a>[105](#105) | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>– | <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"><br>`1RB1LF_1LC0RD`<br>`---1LA_0LA0RE`<br>`1LA1RA_1LB0LD` | – | 4/3 Bell with a small tail counter; exact level map, 100,000 levels to n ≈ 10¹²⁴⁹⁵ without HALT; a 35-level residue path to HALT exists (checked), chance 1.1·10⁻¹⁴ per level, constant, about 5,000× the effort of the TM2 run (9 Nov 2026): **potential cryptid**, probviously halting | 1134; Bell-like | **#596 Some structure seen**: A 4/3 Bell where a second counter drains the main one. |
| 🟩 <a id="t106"></a>[106](#106) | 🟩<br>– | 🟩<br>`1RB1LD_0LC1RC`<br>`1RA1RD_1LE0RB`<br>`---1LF_0LC0LA` | – | **never halts: Rocq proof in busycoq, 29 Dec 2026 ([`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v), ccz181078)** | 1135; Bell-like | **#597 Rules known, no proof**: One table, two starts. Law proved in Rocq: a 4/3 map whose branches depend on n mod 6. Collatz-like, with a large margin so far. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t107"></a>[107](#107) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_0RC1RC`<br>`1RD0RE_0LA0LF`<br>`0RF---_1RA1LA` | – | for later analysis | 1136; Bell-like | **#599 Looks like a lottery**: A 3/2 Bell. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t108"></a>[108](#108) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RE_0LC0RF`<br>`1LD1LC_1RA0LD`<br>`0RD1RE_---0LB` | – | for later analysis | 1137; Bell-like | **#604 Some structure seen**: A Bell with an escalating refill: a counter that counts down and refills at growing levels. |
| 🟩 <a id="t109"></a>[109](#109) | 🟩<br>– | 🟩<br>`1RB1LE_0LC1RE`<br>`---1LD_0RD1LA`<br>`0RF1RF_1RA0LB` | – | **halts**: open [PR 75](https://github.com/ccz181078/busycoq/pull/75) (Zohu, 16 Nov 2026) proves that it halts; potential cryptid before | 605; Shift-overflow structural counter; Possibly tetrational machine; [1](https://discord.com/channels/960643023006490684/1026577255754903572/1384906806303789178); Racheline | **#87 Some structure seen**: Nested shift-overflow counters on 2-cell units with base-4 levels. The first overflow freezes the old tape. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t110"></a>[110](#110) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RD_1LC1RA`<br>`---1LD_1LE0RA`<br>`1LF0LE_0RB0LB` | – | **potential cryptid** ([Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)); for later analysis | 563; Shift-overflow bouncer counter; Possibly tetrational machine; [1](https://discord.com/channels/960643023006490684/1026577255754903572/1384906806303789178); Racheline | **#167 Some structure seen**: A wide shift-overflow bouncer counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t111"></a>[111](#111) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_0RC0RA`<br>`1LD0LC_1LA0LB`<br>`1RA1LF_---0LC` | – | **potential cryptid** ([Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)); for later analysis | 564; Shift-overflow bouncer counter; Possibly tetrational machine; [1](https://discord.com/channels/960643023006490684/1026577255754903572/1384906806303789178); Racheline | **#479 Some structure seen**: A wide shift-overflow bouncer counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t112"></a>[112](#112) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_1RC0LE`<br>`1LA1RE_0LF1LA`<br>`1RB0RB_---0LB` | – | **CRYPTID**, probviously halting ([wiki: Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids); earlier: potential cryptid, [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge)); for later analysis | 560; **CRYPTID**, Shift-overflow bouncer counter; Probviously halting cryptid; [1](https://discord.com/channels/960643023006490684/1239205785913790465/1337994337790853181), 2; Racheline | **#22 Cryptid**: Its halting reduces to a Collatz-like question. |
| 🟩 <a id="t113"></a>[113](#113) | 🟩<br>– | 🟩<br>`1RB0LC_1LC0RE`<br>`1LD1LB_1LA1LD`<br>`1RF0RA_---1RE` | – | binary odometer with "fuel tanks"; same table as #581 (halts, merged PR [#76](https://github.com/ccz181078/busycoq/pull/76)), other start; no HALT up to about 10²⁵¹ steps; in the model HALT with probability 1, but the next chance only at about 10¹³⁰⁰⁰ steps (24 Nov 2026) | – | **HALTS: Rocq proof merged in busycoq 19 Dec 2026 ([PR #137](https://github.com/ccz181078/busycoq/pull/137) of 6 Dec 2026)**; **#133 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t114"></a>[114](#114) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RF_1LC1LB`<br>`1RD1LD_1RE0RA`<br>`---0LB_0LF0RC` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026) | – | **#1 Reported by others**: Others have worked on it or discussed it. |
| 🟩 <a id="t115"></a>[115](#115) | 🟩<br>– | 🟩<br>`1RB1LE_0RC1RC`<br>`0RD0RB_1RE0RF`<br>`1LA0LE_---1RB` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 1 similar machine (see chapter) | – | **Nonhalting proof in Rocq: merged in busycoq 18 Dec 2026 ([PR #158](https://github.com/ccz181078/busycoq/pull/158), ddwalias, shared proof for nos. 115 and 177: [`verify/FT7Pair.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FT7Pair.v))**; **#7 Some structure seen**: Recursive copy structure. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t116"></a>[116](#116) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LB_1RC0LA`<br>`1RD---_0RE1LD`<br>`1LF0RF_1LA1RB` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 1 similar machine (see chapter) | – | **#13 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t117"></a>[117](#117) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1RC1RF`<br>`1RD0RA_1LE0RC`<br>`1LC0LD_0RD---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 14 similar machines (see chapter) | – | **#17 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t118"></a>[118](#118) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_1RC0RF`<br>`1LA1RF_0LA0RE`<br>`1LD---_0RA0RD` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 3 similar machines (see chapter) | – | **#21 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t119"></a>[119](#119) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0RC---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 41 similar machines (see chapter) | – | **#32 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| 🟩 <a id="t120"></a>[120](#120) | 🟩<br>– | 🟩<br>`1RB1LD_1RC1RE`<br>`1LA0RA_1RC0LB`<br>`0LA1RF_---1RB` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 3 similar machines (see chapter) | – | **Nonhalting proof in Rocq: merged in busycoq 12 Dec 2026 (adapted from [PR #150](https://github.com/ccz181078/busycoq/pull/150) of 10 Dec, shared proof [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v))**; **#47 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t121"></a>[121](#121) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_1RA---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 39 similar machines (see chapter) | – | **#49 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t122"></a>[122](#122) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_1RC0RF`<br>`0LD0LE_1RF1LC`<br>`0LB1LE_0RA---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 2 similar machines (see chapter) | – | **#65 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t123"></a>[123](#123) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_0LC0LB`<br>`1RF0LD_1RE0RB`<br>`1LB0RC_0RD1RA` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 41 similar machines (see chapter) | – | **#78 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t124"></a>[124](#124) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RA_1RC0RE`<br>`0RD1LE_0LE---`<br>`1LF0LC_0RA1LC` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026) | – | **#86 Some structure seen**: A periodic background with defects. |
| 🟩 <a id="t125"></a>[125](#125) | 🟩<br>– | 🟩<br>`1RB0LB_1LC1RE`<br>`1LA1LD_0RB1LF`<br>`1LA0RC_---1LC` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 3 similar machines (see chapter) | – | **Nonhalting proof in Rocq: merged in busycoq 12 Dec 2026 (adapted from [PR #151](https://github.com/ccz181078/busycoq/pull/151) of 10 Dec, shared proof [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v))**; **#91 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t126"></a>[126](#126) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_0LC---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 39 similar machines (see chapter) | – | **#97 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t127"></a>[127](#127) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1LD---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 39 similar machines (see chapter) | – | **#100 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t128"></a>[128](#128) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_0RB---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 39 similar machines (see chapter) | – | **#105 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t129"></a>[129](#129) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LD_1LC0RE`<br>`1LA0LD_0LB0LE`<br>`0RB0LF_1RE---` | – | for later analysis; selected from the overview of holdouts without counters (30 Nov 2026); 3 similar machines (see chapter) | – | **#106 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t130"></a>[130](#130) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1RC0LB`<br>`1RD1RF_1RE0RB`<br>`1LA0RD_0RE---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#11 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t131"></a>[131](#131) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_1RC---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [123](#123), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#52 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t132"></a>[132](#132) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1RC0RA`<br>`1LA0LD_1LE0RB`<br>`1RD1LF_0LA---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#54 Some structure seen**: Two arrays of balanced-ternary codes. Automaton-style proofs have failed on it so far. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t133"></a>[133](#133) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_0RD---` | – | for later analysis; added as a machine similar to no. [126](#126), [119](#119), [121](#121), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#68 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| 🟩 <a id="t134"></a>[134](#134) | 🟩<br>– | 🟩<br>`1RB1LD_1RC1RE`<br>`1LA0RA_1RC0LB`<br>`0LA1RF_---1RD` | – | for later analysis; added as a machine similar to no. [120](#120), [125](#125) (30 Nov 2026) | – | **Nonhalting proof in Rocq: merged in busycoq 12 Dec 2026 (adapted from [PR #146](https://github.com/ccz181078/busycoq/pull/146) of 9 Dec, shared proof [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v))**; **#69 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t135"></a>[135](#135) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_0LC---` | – | for later analysis; added as a machine similar to no. [128](#128), [119](#119), [121](#121), [126](#126), [127](#127), [123](#123) (30 Nov 2026) | – | **#71 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t136"></a>[136](#136) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1RC0RA`<br>`1LA0LD_1LE0RB`<br>`1RB1LF_0LA---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#145 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| 🟩 <a id="t137"></a>[137](#137) | 🟩<br>– | 🟩<br>`1RB1RE_1LC0RC`<br>`1RA1LD_1RB0LA`<br>`0LC1RF_---1RD` | – | for later analysis; added as a machine similar to no. [120](#120), [125](#125) (30 Nov 2026) | – | **Nonhalting proof in Rocq: merged in busycoq 12 Dec 2026 (adapted from [PR #148](https://github.com/ccz181078/busycoq/pull/148) of 9 Dec, shared proof [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v))**; **#166 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t138"></a>[138](#138) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1RC0RA`<br>`1LA0LD_1LE0RB`<br>`1LC1LF_0LA---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#168 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t139"></a>[139](#139) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_0RA---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#170 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t140"></a>[140](#140) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB---_0RC0LA`<br>`1LD0RB_1LE0LF`<br>`1RC1LF_0LC0LB` | – | for later analysis; added as a machine similar to no. [118](#118), [129](#129) (30 Nov 2026) | – | **#182 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t141"></a>[141](#141) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0LD`<br>`1RA0LB_1LE0RA`<br>`1RD1LF_0LC---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#200 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t142"></a>[142](#142) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LD_0LB1RC`<br>`0RD---_1RE0RF`<br>`1LF0RA_0LA0LF` | – | for later analysis; added as a machine similar to no. [119](#119), [123](#123) (30 Nov 2026) | – | **#201 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t143"></a>[143](#143) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_1LA---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#213 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t144"></a>[144](#144) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RF_1LC1RF`<br>`1RA0LD_0LC0RE`<br>`1LD---_0RC0RD` | – | for later analysis; added as a machine similar to no. [118](#118), [129](#129) (30 Nov 2026) | – | **#214 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t145"></a>[145](#145) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_0LA---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#216 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t146"></a>[146](#146) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_0RE---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#219 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t147"></a>[147](#147) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_1LC---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#232 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t148"></a>[148](#148) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LB_1RC1LD`<br>`1LD0RD_1LE0RC`<br>`1LF---_0LA1RF` | – | for later analysis; added as a machine similar to no. [116](#116) (30 Nov 2026) | – | **#243 Little known**: Skelet 1-like Class 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t149"></a>[149](#149) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_1LB---` | – | for later analysis; added as a machine similar to no. [121](#121), [127](#127), [119](#119), [126](#126), [128](#128), [123](#123) (30 Nov 2026) | – | **#248 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t150"></a>[150](#150) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE1LF`<br>`1LA0LB_1LD---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#249 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t151"></a>[151](#151) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1RE---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [123](#123), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#263 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t152"></a>[152](#152) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1LA1RF`<br>`1LD0LE_1RE0RA`<br>`1LC0RD_0RE---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#272 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t153"></a>[153](#153) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE1LF`<br>`1LA0LB_0RE---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#276 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t154"></a>[154](#154) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RF_1RC0RE`<br>`1LD0RB_1RE0LC`<br>`1RA0LE_0RC---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#287 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t155"></a>[155](#155) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1RB---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#298 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t156"></a>[156](#156) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RD_1LC0RA`<br>`1LA0LB_1RE0LC`<br>`1LC1RF_0RB---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#310 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t157"></a>[157](#157) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0LD`<br>`1RA0LB_1LE0RA`<br>`1RA1LF_0LC---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#313 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t158"></a>[158](#158) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RD_1LC0RA`<br>`1LA0LB_1RE0LC`<br>`1RA1RF_0RB---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#332 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t159"></a>[159](#159) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_0LE---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#333 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t160"></a>[160](#160) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0RA---` | – | for later analysis; added as a machine similar to no. [126](#126), [119](#119), [121](#121), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#334 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t161"></a>[161](#161) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0RB---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#335 Looks like a lottery**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t162"></a>[162](#162) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0LE---` | – | for later analysis; added as a machine similar to no. [128](#128), [119](#119), [121](#121), [126](#126), [127](#127), [123](#123) (30 Nov 2026) | – | **#338 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t163"></a>[163](#163) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA1RF_1RE---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#340 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t164"></a>[164](#164) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0LD`<br>`1RA0LB_1LE0RA`<br>`1LB1LF_0LC---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#342 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t165"></a>[165](#165) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA1RF_0RC---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#346 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t166"></a>[166](#166) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1RA---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#347 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t167"></a>[167](#167) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_0LB---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#359 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t168"></a>[168](#168) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RD_0LC0LF`<br>`1RD1LB_0RE---`<br>`1RA0LC_0LA1LF` | – | for later analysis; added as a machine similar to no. [122](#122) (30 Nov 2026) | – | **#381 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t169"></a>[169](#169) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE1LF`<br>`1LA0LB_1LB---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#403 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t170"></a>[170](#170) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0LA---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#406 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t171"></a>[171](#171) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1RE---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#408 Reported by others**: Others have worked on it or discussed it. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t172"></a>[172](#172) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LE_1LC0RA`<br>`1LD0RC_1LE1LF`<br>`1LA0LC_0LA---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#423 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t173"></a>[173](#173) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE1LF`<br>`1LA0LB_0LD---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#468 Looks like a lottery**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t174"></a>[174](#174) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA1RF_0RE---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#474 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t175"></a>[175](#175) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0RE---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#480 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t176"></a>[176](#176) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0LE1RF_0RA---` | – | for later analysis; added as a machine similar to no. [119](#119), [123](#123) (30 Nov 2026) | – | **#505 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| 🟩 <a id="t177"></a>[177](#177) | 🟩<br>– | 🟩<br>`1RB0RA_1LC1RA`<br>`0LD1LD_0LE0LC`<br>`1LA0LF_---1LC` | – | for later analysis; added as a machine similar to no. [115](#115) (30 Nov 2026) | – | **Nonhalting proof in Rocq: merged in busycoq 18 Dec 2026 ([PR #158](https://github.com/ccz181078/busycoq/pull/158), ddwalias, shared proof for nos. 115 and 177: [`verify/FT7Pair.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FT7Pair.v))**; **#535 Little known**: Chaotic Fractal Type 1 |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t178"></a>[178](#178) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_1LB---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [123](#123), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#541 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t179"></a>[179](#179) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RD_1LC0RA`<br>`1LA0LB_1RE0LC`<br>`1LD1RF_0RB---` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#545 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t180"></a>[180](#180) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE1LF`<br>`1LA0LB_0LB---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#550 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t181"></a>[181](#181) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC1RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_1LD---` | – | for later analysis; added as a machine similar to no. [121](#121), [123](#123), [127](#127), [119](#119), [126](#126), [128](#128) (30 Nov 2026) | – | **#563 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t182"></a>[182](#182) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LC_1LA0RE`<br>`0LD---_1RE0LF`<br>`1RF0RD_1LD0LB` | – | for later analysis; added as a machine similar to no. [117](#117) (30 Nov 2026) | – | **#570 Some structure seen**: Two arrays of balanced-ternary codes that must avoid bad values. Relaxed versions of the rules do halt, so a proof has to use the exact rules. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t183"></a>[183](#183) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA1RF_0LD---` | – | for later analysis; added as a machine similar to no. [123](#123), [119](#119), [121](#121), [126](#126), [127](#127), [128](#128) (30 Nov 2026) | – | **#575 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t184"></a>[184](#184) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RB`<br>`1LD0RE_0LE0LF`<br>`1LA0LB_0RA---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#580 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t185"></a>[185](#185) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0RC_1LC0RD`<br>`0LD0LC_1RE0LA`<br>`0RA0RF_1RD---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#582 Looks like a lottery**: Like Skelet #1. busycoq's macro step carries over to it (checked two ways). The front of the tape stays a growing base-5 counter. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t186"></a>[186](#186) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_0RC0RF`<br>`1RD0RE_1LE0RA`<br>`0LA0LE_0LD---` | – | for later analysis; added as a machine similar to no. [119](#119), [121](#121), [126](#126), [127](#127), [128](#128), [123](#123) (30 Nov 2026) | – | **#586 Some structure seen**: Near copy of a proved machine or a Skelet #1 sibling: one table entry differs, and it stops firing after about 1e8 steps. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t187"></a>[187](#187) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1LE_0RC---`<br>`1RD0LA_1RE0RB`<br>`0LA0LF_0LD1LF` | – | for later analysis; added as a machine similar to no. [122](#122) (30 Nov 2026) | – | **#590 Looks like a lottery**: Our experiments suggest the outcome turns on chaotic digits. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t188"></a>[188](#188) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RF_1LC1LF`<br>`---1LD_1LE0RA`<br>`1RE1LB_1RD0LD` | – | for later analysis; added because its diagram is recursive like no. [177](#177) (22 Dec 2026) | – | **#101 Looks like a lottery**: Short lists of counters, with the main rules known. Reduction to a two-stack map proved in Lean (DeepMind); HALT needs an exact coincidence, not seen up to 1e307 cells. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t189"></a>[189](#189) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB0LC_1RC1RA`<br>`1RD0RF_0LE---`<br>`1LA1LE_0RA1LD` | – | for later analysis; added because its table is that of id 56722 (never halts), other start state (1 Jan 2027) | – | **#439 Some structure seen**: The same table from another start is proved in busycoq. That proof fails or runs out of memory from these starts. |
| <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> <a id="t190"></a>[190](#190) | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>– | <img src="diagrams/mark_red.png" width="14" height="14" alt="red"><br>`1RB1RE_1RC0RF`<br>`0LD---_1LE1LD`<br>`1RA0LB_0RE1LC` | – | for later analysis; added because its table is that of id 56722 (never halts), other start state (1 Jan 2027) | – | **#546 Some structure seen**: Another start of this table is proved in busycoq. That proof does not carry over. |
| <a id="t191"></a>[191](#191) | – | `1RB1RD_0RC0RD`<br>`0LD1LE_1LC0RB`<br>`1LF---_1LA0LE` | – | **predicted to halt** after about 6·10^54 steps, not decided; no Bell machine (2 Jan 2027) | – | **#554 Looks like a lottery**: Twin tables in the Cubic Mess class. |

<a id="1"></a>
## 🟩 [1](#t1). `1RB0RF_1LC---_1RD0LC_0RE0RD_1LF1LC_1LE1RA` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0RF_1LCHHH_1RD0LC_0RE0RD_1LF1LC_1LE1RA.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RF_1LCHHH_1RD0LC_0RE0RD_1LF1LC_1LE1RA.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as nos. [2](#2), [5](#5), other start state (13 Nov 2026).** No. 1 is no. 2 (mirrored) started in state F; no. 5 started in state E. Vampire family, three different orbits (see the main README). Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.55 (sd 0.04); level starts: 18 31 51 81 126 193 294 445 672 1012 1521 2286
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 46,900 steps, tape width 389 cells

<img src="diagrams/1RB0RF_1LC---_1RD0LC_0RE0RD_1LF1LC_1LE1RA.png" alt="space-time diagram" height="350">

</details>

<a id="2"></a>
## 🟩 [2](#t2). `1RB---_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RBHHH_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RBHHH_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as nos. [1](#1), [5](#5), other start state (13 Nov 2026).** No. 2 is no. 1 (mirrored) started in state B; no. 5 (mirrored) started in state F. Vampire family, three different orbits (see the main README). Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.56 (sd 0.05); level starts: 15 27 45 72 112 171 261 396 600 906 1365 2052
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 16,253 steps, tape width 227 cells

<img src="diagrams/1RB---_1LC0RB_0LD0LC_1RE1RB_1RD1LF_1LA0LE.png" alt="space-time diagram" height="350">

</details>

<a id="3"></a>
## 🟩 [3](#t3). `1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LC---` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LCHHH.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LCHHH.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as no. [7](#7), other start state (13 Nov 2026).** No. 3 is no. 7 started in state D. Vampire family, orbits O2 and O4. Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.57 (sd 0.06); level starts: 16 29 49 79 124 191 292 443 670 1010 1519 2284
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 19,400 steps, tape width 250 cells

<img src="diagrams/1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LC---.png" alt="space-time diagram" height="350">

</details>

<a id="4"></a>
## 🟩 [4](#t4). `1RB0RE_1RC---_0RD0RC_1LE1LF_1LD1RA_1RC0LF` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0RE_1RCHHH_0RD0RC_1LE1LF_1LD1RA_1RC0LF.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RE_1RCHHH_0RD0RC_1LE1LF_1LD1RA_1RC0LF.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as no. [6](#6), other start state (13 Nov 2026).** No. 4 is no. 6 started in state F. Vampire family, orbits O2 and O4. Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.57 (sd 0.06); level starts: 16 29 49 79 124 191 292 443 670 1010 1519 2284
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 45,377 steps, tape width 385 cells

<img src="diagrams/1RB0RE_1RC---_0RD0RC_1LE1LF_1LD1RA_1RC0LF.png" alt="space-time diagram" height="350">

</details>

<a id="5"></a>
## 🟩 [5](#t5). `1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LA---` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LAHHH.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LAHHH.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as nos. [1](#1), [2](#2), other start state (13 Nov 2026).** No. 5 is no. 1 started in state C; no. 2 (mirrored) started in state B. Vampire family, three different orbits (see the main README). Overview: *Related machines among the candidates* at the top.

- scan: 13 levels, 13 phases, mean factor 1.56 (sd 0.06); level starts: 13 24 40 63 99 153 234 355 537 810 1221 1836 2758
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 67,202 steps, tape width 468 cells

<img src="diagrams/1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LA---.png" alt="space-time diagram" height="350">

</details>

<a id="6"></a>
## 🟩 [6](#t6). `1RB---_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RBHHH_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RBHHH_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as no. [4](#4), other start state (13 Nov 2026).** No. 6 is no. 4 started in state B. Vampire family, orbits O2 and O4. Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.58 (sd 0.07); level starts: 16 31 52 83 130 200 304 461 697 1052 1582 2378
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 49,872 steps, tape width 403 cells

<img src="diagrams/1RB---_0RC0RB_1LD1LE_1LC1RF_1RB0LE_1RA0RD.png" alt="space-time diagram" height="350">

</details>

<a id="7"></a>
## 🟩 [7](#t7). `1RB0RF_1LC---_1LF1LD_1RE0LD_0RC0RE_1LC1RA` (class A)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0RF_1LCHHH_1LF1LD_1RE0LD_0RC0RE_1LC1RA.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RF_1LCHHH_1LF1LD_1RE0LD_0RC0RE_1LC1RA.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid (our simulation: HALT).
- **Same table as no. [3](#3), other start state (13 Nov 2026).** No. 7 is no. 3 started in state E. Vampire family, orbits O2 and O4. Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 12 phases, mean factor 1.58 (sd 0.07); level starts: 16 31 52 83 130 200 304 461 697 1052 1582 2378
- verdict: vampire family (orbits O1–O4 of this repository)
- diagram: 50,667 steps, tape width 405 cells

<img src="diagrams/1RB0RF_1LC---_1LF1LD_1RE0LD_0RC0RE_1LC1RA.png" alt="space-time diagram" height="350">

</details>

<a id="8"></a>
## 🟩 [8](#t8). `1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC` (class B)

<details><summary>show / hide</summary>

- scan: 20 levels, 71 phases, mean factor 1.33 (sd 0.07); level starts: 78 109 152 206 278 374 502 678 909 1218 1629 2178 2909 3882
- level analysis: Bell type `LD` with left part `01 12 01 11 01`, 26 levels; n: 284 380 508 684 915 1224 1635 2184 2915 3888 5187 6918 9227 12304 16411 21886; ratios: 1.338 1.336 1.336 1.335 1.334 1.334 1.334 1.334 1.333 1.334 1.334; 13 different tails
- verdict: **halts** (vampire method, [halt-found repository](https://github.com/thomasreus-bb/halt-found-1rb0rb_1lc1rf_0rd0lb_0ra1le_1ld---_0rb0rc))
- diagram: 4,677 steps, tape width 100 cells

<img src="diagrams/1RB0RB_1LC1RF_0RD0LB_0RA1LE_1LD---_0RB0RC.png" alt="space-time diagram" height="350">

</details>

<a id="9"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [9](#t9). `1RB0RB_1LB0LC_1RD1LC_1RE0RA_0RF1RA_---1LB` (class B)

<details><summary>show / hide</summary>

- scan: 15 levels, 98 phases, mean factor 1.33 (sd 0.09); level starts: 20 29 34 52 76 107 126 173 199 273 370 501 675 905
- level analysis: Bell type `RB`, 30 levels; n: 182 207 280 378 508 682 914 1246 1666 2226 2972 3307 4414 5890 7858 10482; ratios: 1.343 1.340 1.363 1.337 1.336 1.335 1.113 1.335 1.334 1.334 1.334; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 2,981,111 steps, tape width 1001 cells

<img src="diagrams/1RB0RB_1LB0LC_1RD1LC_1RE0RA_0RF1RA_---1LB.png" alt="space-time diagram" height="350">

</details>

<a id="10"></a>
## 🟩 [10](#t10). `1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB--- 0RC0RD 1LD1RB 0LE0LC 1RA0LF 1LD1LE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE)
- **busycoq (merged 31 Dec 2026):** HALT proved in PR [#60](https://github.com/ccz181078/busycoq/pull/60) ("Lopsided Camper", `c273_halts : halts tm c0`, 523 `native_compute` jobs).
- **Status: HALT (Yeyito, Discord, 7 Nov 2026).** `1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE` halts after **831265665802914901834939426973647910800304 steps** (≈ 8.3·10⁴¹, counting the halting step).
  - Proof (halts): [github.com/Yeyito777/bbchallenge-discoveries/tree/main/bb6-holdout-2](https://github.com/Yeyito777/bbchallenge-discoveries/tree/main/bb6-holdout-2), 280 core-hours.
  - With Shawn's A(a, b, c) rules the machine halts from A(0, 1, 0) after 71,755,048,174,256 rule steps, at A(80724428909535, 1, 242173286728609) (c = 3a + 4).
  - The orbit was found by a plain C run of the rules (about 33 h on one core), replayed by a separate Rust implementation, and then proved in Rocq: the rules are derived from the raw machine, and a kernel check of the whole orbit runs in 523 jobs.
  - The exact step count comes from two independent counters (C and Rust) that agree; it is not yet a Rocq theorem.
- **BusyBeaverWiki article:** [1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE)

- scan: 21 levels, 240 phases, mean factor 1.24 (sd 0.09); level starts: 42 51 70 90 113 148 188 249 271 306 412 474 555 628
- level analysis: Bell type `RC`, 31 levels; n: 278 367 418 496 632 706 831 899 980 1076 1181 1299 1458 1758 1942 2205; ratios: 1.117 1.177 1.082 1.090 1.098 1.098 1.100 1.122 1.206 1.105 1.135; 22 different tails
- verdict: 22 different tails, but the growth ratio varies
- diagram: 10,067 steps, tape width 64 cells

- **Known result.** This machine has a page on the BusyBeaverWiki: [1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE), with an analysis by Shawn Ligocki (as of April 2026).
  - **Rules.** There, the machine is reduced to rules on configurations A(a, b, c) with a norm that grows linearly. The ratio of the two registers follows a skew tent map, so it is uniformly distributed, and the chance of a halt per high-level step is about 1/(2S).
  - **Simulation.** These rules were simulated for 2·10¹² high-level steps without a halt.
  - **Verdict there.** "Probviously halting": under the model the probability of never halting is 0, and the median halting time is 512 times the number of steps already simulated.
  - **Relation to the analysis below.** The analysis below was done independently, before we knew the wiki page. It arrives at the same structure: the linear norm N, the skew tent map, uniform p and a halt chance of about 1/(2N) per Bell. Our exponent agrees with the wiki's: about 1/(2N) ≈ 1/(9k) per Bell means the survival probability falls like K^(−1/9). The chance of no halt up to Bell K therefore halves when K grows by the factor 2⁹ = 512, which is the wiki's median.
  - **What is new here.** The three Bell types A/B/C, the diagram with the phases, the exact step formula and `bmap2`. The wiki simulation goes further than ours: 2·10¹² steps against 10¹⁰ Bells.
- **Exact Bell map (25 Oct 2026): no HALT in the first 10¹⁰ Bells (about 10³⁰ steps); HALT needs an exact hit.** Tools: `scan/m10/`.
  - *What a Bell is here.* A Bell is the stretch between two steps at which the head reaches a new cell at the left end of the tape in state C. These are the horizontal bands of the space-time diagram. Bell 1 starts at step 48; before that there is only a short start-up. The tape grows by about 4.5 cells per Bell, i.e. **linearly**, not geometrically. The step count grows like about 2.3·k³ after k Bells.
  - *Tape at the start of a Bell.* Always
    `0 (01)^a [0 01] (11)^b [1]`, head on the new left cell, state C.
    Two registers a and b, a separator `0 01` (present or not) and an optional extra `1` at the right end.
  - *Three phases inside a Bell* (coloured bar in the figure below):
    1. The block `(01)^a` is turned into `11…` in a few steps. This is the left register L, about 2a cells.
    2. **Dome.** In each round L loses one cell, the right block `(11)^b` loses three cells and a chequered block `(01)…` in the middle grows by two cells. This phase draws the curved chequered area.
    3. **Parallelogram.** Starts when the right block is used up. The chequered block keeps its width and moves to the right. L loses one cell per round and a new `11…` block grows at the right end. This phase draws the slanted chequered stripe.
  - *Three types of Bell.* Which register runs out first decides the type:

    | type | condition (approx.) | what happens | next Bell (approx.) |
    |---|---|---|---|
    | **A** | b/3 < a ≤ b | the right block runs out first; a large right block, so a long dome | a' ≈ 4b/3, b' ≈ a − b/3 |
    | **B** | a > b | the right block runs out first; a small right block, so a short dome and a long parallelogram | as A |
    | **C** | a < b/3 | L runs out during the dome: no phase 3. The Bell is short and the next one starts without the separator `0 01` | a' ≈ 4a, b' ≈ b − 3a |

    Two rare details:
    - **b = 0.** A Bell may start with an empty right register; then it has only phase 3. In the first 10¹⁰ Bells this happens twice (Bells 93 and 39,365).
    - **Parity variant.** Depending on b mod 3 and the parity bits, A and B Bells may have one extra switching round between phases 2 and 3. It is not visible in the diagram.
  - *Order of the types.* A is always followed by B: after A, a' ≈ 4b/3 > b' ≈ a − b/3. B and C can be followed by A, B or C. Over 10¹⁰ Bells the shares are B 50 %, A 25 %, C 25 %. The first 16 Bells alternate strictly (ABAB…); the first C is Bell 17 (steps 20,438–20,907). First 100 Bells (Z = b = 0):

        1–10   ABABABABAB      51–60   BABCBCABCB
       11–20   ABABABCABA      61–70   ABCBCBCABC
       21–30   BABCBBABAB      71–80   BABCBBBBBA
       31–40   ABCBCBABCB      81–90   BABCBCCBCA
       41–50   ABCABCABCA      91–100  BAZCCABCCB

  - *Exact map.* `scan/m10/bandmap.py` gives the next Bell (a', separator, b', extra 1) from the current one exactly, with a table over (b mod 3, extra 1, separator). It is checked in two ways:
    - against the real TM for the first 2000 Bells of the orbit (`bands.c`);
    - against the real TM for all 19,844 start tapes with a ≤ 40 and b ≤ 120 (`edge.c`). It agrees on all of them except the cases b = 0 and the halting families below, which the iteration treats separately.

    In short, with L = 2a + 1 + 2·sep (cells of the left register) and m = ⌊2b/3⌋ + δ (rounds of the dome, δ ∈ {0, −1} from the table):
    - **A/B** (L > m): a' = 2m + (1…4), b' from 2b' + e' = 2a + 3·sep − m + (0 or −1); separator present.
    - **C** (L ≤ m): a' = 2L + 2 + sep, 2b' + e' = 2b + e − 3L − 2 − sep; no separator.
  - *HALT condition.*
    - **When it halts.** The machine halts exactly when a C Bell uses up the right register completely, leaving 0 or −1 cells. The four families of Bell starts are (a, sep, b, e) = (a, 0, 3a+2, 0), (a, 0, 3a+2, 1), (a, 1, 3a+5, 1) and (a, 1, 3a+6, 0). After such a C Bell the tape is `0 (01)^x` or `0 (01)^x 0`, and the machine halts in the next Bell. This is checked with the real TM for all a ≤ 40.
    - **No other halt.** No other start tape with a ≤ 40, b ≤ 120 halts within one Bell.
  - *The map as a mathematical question.* Write the Bell start in three numbers:
    - L = 2a + 1 + 2s: the cells of the left register (always odd);
    - Y = 2b + e: the cells of the right register;
    - s ∈ {0, 1}: whether the separator is there.

    Bell 1 starts at step 48 with (L, Y, s) = (5, 3, 1). For each Bell let

    &nbsp;&nbsp;&nbsp;&nbsp;m = ⌊(Y − 1 − s)/3⌋, &nbsp;&nbsp; r = Y − 1 − s − 3L.

    Then the next Bell is:
    - **r < 0** (type A or B, i.e. L > m): (L, Y, s) → (2Y − 2m + 3, L − m − 1, 1)
    - **r ≥ 2** (type C): (L, Y, s) → (4L + 5 + 2s, r − 1, 0)
    - **r ∈ {0, 1}:** the machine halts in the next Bell.

    This form agrees with the table map for 3·10⁶ Bells of the orbit and on all 43,984 test tapes. It needs no special case for b = 0.

    > **Question.** Does the sequence starting at (5, 3, 1) ever reach a Bell with r ∈ {0, 1}?
    > The TM halts if and only if it does.
  - *Why the answer is hard.*
    - **Growth.** N = L + Y grows by 3 + s per C Bell and by 3 + s + ((Y − 1 − s) mod 3) per A/B Bell, so N ≈ 4.5·k after k Bells.
    - **Leading order.** In the share p = L/N the map is, up to errors of order 1/N, the **skew tent map**
      - p' = 4p for p < 1/4 (C),
      - p' = 4(1 − p)/3 for p > 1/4 (A for p ≤ 1/2, B for p > 1/2).
    - **What this explains.** Both branches map onto all of [0, 1], so the invariant density is uniform. This explains the shares C 25 %, A 25 %, B 50 %. It also explains why A is always followed by B: p ∈ (1/4, 1/2] gives p' ≥ 2/3.
    - **Halting as a target.** The map is chaotic, so the sequence of types is as irregular as the binary digits of a typical number. HALT means that p lands in a target interval just below 1/4 whose width is about 1/(2N).
    - **Heuristic.** With uniform p this happens with probability about 1/(2N) ≈ 1/(9k) per Bell. The expected number of hits up to Bell K is therefore about (ln K)/9, or 0.26 per factor of 10 in K, which matches the count of near misses.
    - **Conclusion.** The question is a *shrinking-target problem* for a (slightly perturbed) expanding map. For such orbits no general method decides whether a target is ever hit, much as for Collatz-type questions. A HALT found by iteration settles it; a proof of non-halting would need a new idea.
  - *Exact step count.* Steps per Bell are polynomials in a and b. They were fitted on about 44,000 single-Bell runs of the real TM and are exact in every case:
    - **C Bell:** 16a² + 38a + 21 (no separator) or 16a² + 78a + 91 (with separator).
    - **A/B Bell** (also b = 0): (96ab − 16b² + k₁a + k₂b + k₀)/9, with k from a table over (b mod 3, extra 1, separator).
    - **Halting Bell:** start tape `0 (01)^x` or `0 (01)^x 0` takes 16 + 6x steps, then the halting transition.

    `bmap2.c` iterates the map with this step count in a 192-bit accumulator and prints the exact step count at HALT. Checks:
    - it reproduces the step counts of the orbit at Bells 1, 16, 17, 18, 999 and 1999 (e.g. 18,164,042,511 steps at the end of Bell 1999);
    - it reproduces the halting step counts of the four halting families started directly.

    Usage: `gcc -O2 -o bmap2 bmap2.c` and then `./bmap2 NBELLS [REPORT_EVERY]`. It runs about 5·10⁷ Bells per second; 10¹⁰ Bells take 3 minutes and end at exactly 2,250,041,677,475,296,360,402,353,788,984 steps. 64-bit registers are enough up to about 10¹⁸ Bells.
  - *Iteration.* `bmap.c` iterates the map, about 10⁸ Bells per second. In **10¹⁰ Bells there is no HALT**. The registers are then about 10¹⁰, the tape is about 4.5·10¹⁰ cells and the step count is roughly 2·10³⁰. The nearest misses: after Bells 31,031 and 14,043,703 a C Bell left 2 cells, after Bell 431,602 it left 4.
  - *Assessment.*
    - **What is open.** A HALT needs a C Bell whose right remainder lands exactly on 0 or −1. Over the C Bells this remainder is spread fairly evenly over [0, 2b] and shows no residue class mod 12 that would forbid it.
    - **Heuristic.** The chance of a hit per Bell falls like 1/k. The expected number of hits up to Bell K therefore grows only like log K, so HALT may come very late or never. This is a heuristic, not a proof in either direction.
    - **What would decide it.** The exact map reduces the machine to a two-number system that can be iterated cheaply. A decision needs either a hit, which can be searched for much further with `bmap.c`, or an argument why the remainder never reaches 0 or −1.
  - *Correction of 24 Oct.* The earlier estimate (about 2 % HALT per "Bell", HALT after about 10⁴⁰ steps) is **withdrawn**.
    - **Where it came from.** It used a different "Bell", namely records of the block `1^n` in configurations `1^n (01)^m 00` that are far apart, with many of the Bells above in between.
    - **Why it fails.** It counted halts of *varied* starts, which leave the orbit's set of reachable configurations. The real orbit does not halt in 10¹⁰ Bells.
    - **What stays valid.** The `accsim` run without HALT up to 4.4·10²³ steps agrees with the map: that is about Bell 6·10⁷.

<img src="diagrams/m10_bell_types.png" alt="Bell types A, B, C" width="600">

*Steps 0–26,400, time downward, 20 steps per row. Labels: Bell number and type. The bar on the right shows the phase: grey = 1 (`(01)^a` to `11`), blue = 2 (dome), green = 3 (parallelogram). Bell 17 is the first C Bell: no green phase.*

<img src="diagrams/1RB---_0RC0RD_1LD1RB_0LE0LC_1RA0LF_1LD1LE.png" alt="space-time diagram" height="350">

</details>

<a id="11"></a>
## 🟩 [11](#t11). `1RB1LB_1RC---_1LD1LF_1LE0LD_0LA1RF_1LC0RE` (class B)

<details><summary>show / hide</summary>

- **Same table as no. [37](#37), other start state (13 Nov 2026).** No. 11 is no. 37 (mirrored) started in state D. The two are equivalent. Overview: *Related machines among the candidates* at the top.
- **Equivalent to [no. 37](#37)**  Removed from the BB(6) holdout list on 30 Oct 2026 because of this equivalence. All information is collected under no. 37.

</details>

<a id="12"></a>
## [12](#t12). entfernt

<details><summary>show / hide</summary>


</details>

<a id="13"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [13](#t13). `1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB0RF 1RC1RF 1LD0LE ---1LC 1RA1LE 1LC1RB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB)
- **BusyBeaverWiki article:** [1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB](https://wiki.bbchallenge.org/wiki/1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB)

- scan: 20 levels, 41 phases, mean factor 1.33 (sd 0.10); level starts: 34 43 64 77 91 119 175 231 350 441 665 1001 1505 2261
- level analysis: Bell type `RC`, 25 levels; n: 66 75 117 180 229 348 439 663 999 1503 2259 3393 5094 5735 8607 12915; ratios: 1.520 1.261 1.510 1.507 1.505 1.503 1.502 1.501 1.126 1.501 1.501; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 1,313,195 steps, tape width 1001 cells
- **Exact Bell map (10 Nov 2026).** Tools: `scan/m13/` (`f13.py`, `map13.py`, `run13.py`). In the mirrored machine, at every B-event (state B, head at the end of the tape) the tape is exactly `1^n`. All the information is in one number.
  - *The map* (derived from direct simulation for every n < 1,100, checked for 47 larger values and against the real run):
    - n odd: n′ = (3n + 5)/2.
    - n even, n + 2 = 2^k·m with m odd:
      - m = 1: **HALT**;
      - otherwise n′ = F = ((2^(k+1) + 1)·m + 2k − 1)/2;
      - exception m = 3 with k even: n′ = (3F + 3)/2.
  - *Real orbit:* from n = 1 it reproduces all 26 Bells of the real run up to 2·10⁹ steps (1, 4, 8, 13, 22, 28, …, 29,074, 32,712).
  - *Long run:* 2,000,000 Bells with the exact map: no HALT, n ≈ 10²⁴¹⁷⁹⁶. One Bell takes about 1.1–1.5·n² steps, so this is about 10⁴⁸³⁵⁹² steps.
- **HALT condition.** The machine halts exactly when n = 2^k − 2. Direct simulation of all n < 1,100: exactly 2, 6, 14, 30, 62, 126, 254, 510 and 1,022 halt.
- **Discord (Sheep, 8 Apr 2026).** Sheep had already derived the same rules ("needle rules"). With x = n + 2:
  - HALT iff x is a power of 2;
  - x = (2a+1)·2^b → x + a + b + 2;
  - a = 1 with b even: 3(x + b)/2 + 5.

  This agrees exactly with the map above.

  <img src="diagrams/discord_13_sheep.png" alt="Discord message by Sheep with the rules of 1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB" width="520">

- **Assessment.** A Collatz-like needle. It halts only if the orbit ever hits n + 2 = 2^k exactly. For a pseudo-random n of size N the chance per Bell is about 1/N, and n grows by about ×1.32 per Bell, so the sum converges.
  - Up to n ≈ 10²⁴¹⁷⁹⁶ (exact, 2·10⁶ Bells) no HALT; the remaining chance is far below 10⁻²⁴⁰⁰⁰⁰.
  - A non-halting proof would have to show that the orbit never meets a power of 2. That is a Collatz-type statement, so it is a cryptid in the sense of the Holdout Guide ("halting reduces to a Collatz-like question"), but one whose answer is almost certainly "never halts".

<img src="diagrams/1RB0RF_1RC1RF_1LD0LE_---1LC_1RA1LE_1LC1RB.png" alt="space-time diagram" height="350">

</details>

<a id="14"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [14](#t14). `1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB0LF 1LC1RA 0RE0RD ---1LE 1LF1RC 1LC1LA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA)
- **BusyBeaverWiki article:** [1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA](https://wiki.bbchallenge.org/wiki/1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA)

- scan: 30 levels, 87 phases, mean factor 1.21 (sd 0.10); level starts: 428 466 541 604 783 850 984 1046 1180 1372 1615 1882 2136 2262
- level analysis: Bell type `LC` with left part `01`, 13 levels; n: 8 14 26 74 106 122 440 1088 2366 4862 6538 7376 17540; ratios: 1.857 2.846 1.432 1.151 3.607 2.473 2.175 2.055 1.345 1.128 2.378; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 619,684 steps, tape width 1001 cells

- **Examined in detail (28 Oct 2026): an exact Collatz-like map; HALT needs an exact hit.** Tools: `scan/m14/`.
  - *Configuration.* Each time the head reaches a new cell at the left end in state C, the tape is

        (01)^m 1^r

    with the head on the first 0. All information is in the two numbers (m, r).
  - *Exact map* (`map14.py`): it reproduces all 114 events of the direct simulation (3·10⁹ steps), and `scan14.py` checks it against the TM for all small start tapes.
    - **Phase 1 (doubling):** while r ≥ 2m: (m, r) → (2m+1, r−2m). Starting from m = 1, m runs through 1, 3, 7, 15, …, 2^k − 1.
    - **Phase 2 (factor 3/2):** if r < 2m, let X = 3m + (r+1)/2. If X is even, the next event is (X/2, 0); if X is odd, it is ((X−1)/2, 2), and phase 2 continues with X = 3m + 3.
    - **New cycle:** (m, 0) → (1, 2m+1).
  - *Bells = cycles.* A cycle (from m = 1 to the next m = 1) consists of k doublings and j ≥ 1 steps of phase 2. The Bell types are given by j:
    - **A** (j = 1): 50 %;
    - **B** (j = 2): 26 %;
    - **C** (j = 3): 12 %;
    - … geometric, as for the parity of a random number.

    First 100 cycles:

        1–10   AABAACCBBA      51–60   DBACCBBBAA
       11–20   ACEBGBDBCD      61–70   BAAABBACBA
       21–30   AABACABBAA      71–80   BBAAADBBBB
       31–40   AAAAAAAAEA      81–90   BBDCABCCCA
       41–50   AAAAACABAA      91–100  AACBEABAAB

    The numbers grow by about 0.76 bits per cycle (factor 1.7). The level ratios 1.1 … 3.6 of the scan are the cycles with different j.
  - *HALT condition.* The TM halts exactly at the tape (m, r) = (2^k − 1, 1), i.e. when phase 1 leaves exactly one 1. This happens if and only if a cycle starts with r = 2^(k+1) − 2k − 1, i.e. if the previous cycle ends with **m = 2^k − k − 1** (4, 11, 26, 57, 120, 247, …). Checked with the TM for all m = 2^k − 1 (k ≤ 8) and r ≤ 2m + 3: the only halting tapes are (2^k − 1, 1). Phase 2 never halts.
  - *Iteration.* 3000 cycles with the exact map (numbers of about 2300 bits): no hit.
  - *Comparison with the BusyBeaverWiki.*
    - **The wiki's rules.** The wiki article lists the machine as a potential cryptid, found by Marco Dos Santos ("At the Limits of Computability", arXiv 2610.22603), with status undecided and "probvious behaviour not yet analysed". He uses C(a, b) = `0^∞ E> (10)^a 1^b 0^∞` with the rules:
      - C(a, b) → C(2a+2, b−2a−2) if b > 2a+2;
      - C(a, 1) → C(2, 2a+2);
      - C(a, 2k) → C((6a+2k+2)/4, (6a+2k+2) mod 4 + 1);
      - C(a, 2k+1) → C((6a+2k+6)/4, (6a+2k+6) mod 4 + 1);
      - C(a, 2) halts; start C(0, 3).
    - **Same rules.** With **a = m − 1, b = r + 1** these are exactly the rules above:
      - doubling: m' = 2m + 1, r' = r − 2m;
      - phase 2: m' = (6m + r + 1)/4, and b' = 1 or 3 corresponds to r' = 0 or 2;
      - new cycle: C(a, 1) → C(2, 2a+2) is our (m, 0) → (1, 2m+1) together with the first doubling step;
      - HALT: b = 2 corresponds to r = 1;
      - start: C(0, 3) corresponds to (1, 2).

      The two descriptions were found independently.
    - **New here:**
      - the closed form of the HALT condition (a cycle has to end with m = 2^k − k − 1);
      - the Bell types and their geometric distribution;
      - 3000 cycles without a hit;
      - the probabilistic assessment.
  - *Assessment.* A "needle". At the end of each cycle, m must hit one particular number per power of 2, so the chance per cycle is about 1/m. Since m grows exponentially, these chances add up to a tiny total after the first cycles: **the machine very probably never halts**. A proof would have to show that the Collatz-like orbit never hits the numbers 2^k − k − 1, which is a typical Collatz-type question.

<img src="diagrams/1RB0LF_1LC1RA_0RE0RD_---1LE_1LF1RC_1LC1LA.png" alt="space-time diagram" height="350">

</details>

<a id="15"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [15](#t15). `1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB0RB 1LC1RE 1LF0LD 1RA1LD 1RC1RB ---1LC - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC)
- **BusyBeaverWiki article:** [1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC](https://wiki.bbchallenge.org/wiki/1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC); on the [Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids) page: listed as a cryptid

- scan: 19 levels, 45 phases, mean factor 1.36 (sd 0.11); level starts: 36 55 65 87 101 125 165 249 315 475 715 1075 1615 2425
- level analysis: Bell type `RC`, 23 levels; n: 86 100 128 163 248 313 473 713 1073 1613 2423 3638 4096 5123 7688 9613; ratios: 1.262 1.511 1.507 1.505 1.503 1.502 1.501 1.126 1.251 1.501 1.250; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 1,423,912 steps, tape width 1001 cells

<img src="diagrams/1RB0RB_1LC1RE_1LF0LD_1RA1LD_1RC1RB_---1LC.png" alt="space-time diagram" height="350">

</details>

<a id="16"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [16](#t16). `1RB1LF_1RC1RF_0LD1RE_---1LC_0RB1RE_1LA0LE` (class B)

<details><summary>show / hide</summary>

- scan: 15 levels, 109 phases, mean factor 1.26 (sd 0.11); level starts: 16 18 20 26 34 38 54 60 92 138 178 200 271 370
- level analysis: Bell type `RB` with left part `01`, 26 levels; n: 380 436 488 528 592 648 706 778 848 989 1092 1208 1308 1500 1630 1853; ratios: 1.095 1.090 1.102 1.090 1.166 1.104 1.106 1.083 1.147 1.087 1.137; 10 different tails
- verdict: 10 different tails, but the growth ratio varies
- diagram: 10,525 steps, tape width 77 cells

- **examined (24 Oct 2026):** the same form as no. 10. At Bell starts the tape is `0 1^n (01)^m 0`, head right, state C, with a two-register ping-pong inside. `accsim` is much less effective here: 2·10¹⁰ real operations reach only **4.5·10¹³ steps** (blocks about 3·10⁴): no HALT. Perturbed real starts gave 0 HALT in 60 runs over growth factor 4 (a weak test).

<img src="diagrams/1RB1LF_1RC1RF_0LD1RE_---1LC_0RB1RE_1LA0LE.png" alt="space-time diagram" height="350">

- **Red and green sections (4 Nov 2026).** Seen in the 500,000-step Blaze diagram: *red* = a vertically striped block at the left edge, *green* = a small notch at the right edge.

  <img src="diagrams/m16_red_green.png" alt="no. 16, 500,000 steps, red and green sections marked" height="450">

  - **Green = restart of the right counter (a Bell start).** The right part runs down to a pure block of ones, `… (1)^a [0]`; then the `01` counter restarts and doubles, b = 2, 6, 14, 30, 62, 126, … (b = 2^k − 2), eating the ones: (a, b) → (a − 2b − 2, 2b + 2). These are exactly the level starts of the level analysis above (n = 380, 436, 989, 1308, 1500, 1853, …). Green events up to 10⁷ steps: 27, 213, 10,526, 212,887, 432,060 (both with a = 165; these are the two green boxes in the diagram), 1,966,727 (a = 380), 3,213,509 (a = 436).
  - **Red = the left part is a frozen block `1 (10)^m`.** A red section starts at a left record in state A, `[0] (1)^(2m) (01)^c 0`, where the left block of 2m ones is folded into `1 (10)^m`. The block then stays untouched and acts as a wall for the right process. The section ends at the next left record, in state E, `[0] 0 (1)^x (01)^c 0`, where the block is turned back into ones.

    | red section | steps | m |
    |---|---|---|
    | 1 (small red box) | 412 – 12,807 | 7 (from `(1)^14`) |
    | 2 (large red box) | 225,310 – 444,589 | 53 (from `(1)^106`) |
    | 3 | 43,553,622 – 43,556,893 | 497 (from `(1)^994`) |
    | 4 | 262,103,544 – 262,207,789 | 851 (from `(1)^1702`) |

    So up to 10⁷ steps there are only the two red sections visible in the diagram; up to 3·10⁹ steps there are four. These eight left records are the only left records at all (after the start-up at steps 21–133).
  - **Relation.** Every start and every end of a red section comes shortly after a green event that ends at a right record in state E (`(1)^a [0]`, stE): 213 → 412, 10,526 → 12,807, 212,887 → 225,310, 432,060 → 444,589, 43,052,523 → 43,553,622, 43,555,700 → 43,556,893, 260,493,637 → 262,103,544. Green events without that record (1,966,727, 3,213,509, 92,466,003, 113,297,533, 139,969,291) do not reach the left end, and the left part stays as it is. In sections 2 and 3 the red start and the red end follow the same right-hand sequence: `(1)^165 [0]`, then (163, 2), (157, 6), (143, 14), (113, 30), (51, 62), and the overflow at (51, 62) sends the head to the left end.
  - The open question of the overflow rule is solved in the next section.

- **Exact macro rules and halting chance (7 Nov 2026).** Tools in [`m16/`](m16/): `sim16.c` (fast simulator), `run16.sh` (download, compile, run), `macro16.py` (the rules in Python), `step16.c` (one macro step by direct simulation), `rec16.c` (all right records of the real run), `test16.py`, `fitsteps16.py`.
  - **Configuration.** At every new right record in state C the tape is `P (1)^a (01)^b [0]`, where the left part `P` is either empty (*E mode*) or the frozen block `1 (10)^m` (*L mode*, the red sections). Size S = a + 2b.
  - **One rule for almost everything.** Let E(u, X) take the smallest M = 1, 2, 4, 8, … with a′ = (2M−1)·u − X − 2 ≥ 0, and set b′ = X + 1 − (M−1)·u. If a′ = 0 (an *A0 event*), the machine goes on to (a′, b′) = (2b′ − 1, 1).
    - a even, or a ≥ 2b + 1: (a, b) → E(a + 2, 2b), mode unchanged. M = 1 is the doubling (a − 2b, 2b + 1) from before; M ≥ 2 are the overflow cases. Here S grows by exactly 2.
    - a odd and a < 2b, with d = 2b + 1 − a:
      - E mode: a = 1 → **HALT**; d = 2 → (4b + 3, 1); d = 4 → (2, 2b − 1); otherwise switch to L mode with m = a + 2 and (a′, b′) = E(1, d − 3). The size drops to d − 2; the rest goes into the frozen block.
      - L mode: d = 2 → E mode (2m + 4b + 1, 1); otherwise switch to E mode with (a′, b′) = E(2m + 2a + 6, 2b − 3 − a). The block is used up again.
    - Detail: `1 (10)^m 1 (01)^b` is the same tape as `11 (01)^(m+b)`, so L mode with a = 1 counts as E mode (2, b + m).
  - **Step counts.** E(u, X) takes (M−1)(2M−1)u² − 3(M−1)uX + 3X²/2 − 8(M−1)u + 6X + 6 + 2·log₂M steps, an A0 event adds 3 − 2b′, and the mode switches add 3a²/2 + 9a + 12 (E→L) or 3a²/2 + 4m + 7a + 19/2 (L→E). The special cases take 6b² + 20b + 14 (E, d = 2), 6b² + 5 (E, d = 4) and 6b² + 4m + 8b + 7 (L, d = 2). All formulas are exact on the test data (thousands of random starts, `step16`), and `sim16` reproduces all 1,447 right records of the real run up to 10⁹ steps with the exact step numbers.
  - **When does it halt?** E(u, X) keeps the parity of a in the normal case, and both mode switches give an even a. An odd a only appears after an A0 event, as (2B − 1, 1) with B = b′. From there the doublings give b = 1, 3, 7, 15, … and a_k = 2B + 3 + 2k − 2^(k+2). The machine halts exactly when a_k = 1 for some k, so:

    **No. 16 halts if and only if an A0 event in E mode gives B = 2^(k+1) − k − 1 = 1, 2, 5, 12, 27, 58, 121, …** (In L mode an A0 event cannot halt; the only other route needs an L-mode A0 event with B = 2^(k+2) − k − 3 and then a second exact hit, and it did not occur.) This is the Collatz-like question from the Holdout Guide (#81 Cryptid), now in explicit form.
  - **Run.** `sim16` reaches 10²¹ steps in 0.4 s 10³⁰ steps in 6.7 minutes (1.6·10¹⁰ macro steps, size S = 3.2·10¹⁰) and 10³³ steps in about 70 minutes (1.4·10¹¹ macro steps, size S = 2.9·10¹¹). **No HALT up to 10³³ steps.** There were 16 A0 events in E mode (B = 83, 495, 927, 6,655, 13,167, 22,335, 24,955, 9,927,931, 84,719,059, 141,933,395, 743,840,751, 996,218,719, 1,801,573,711, 5,459,060,607, 23,347,006,751, 25,527,721,551) and 17 in L mode. The nearest miss was B = 495, 8 below the halting value 503 (k = 8).
  - **Halting chance.** A0 events need an exact hit a′ = 0. That happens about once per growth of S by a factor e^1.4: 14 E-mode events while S grew by a factor of 1.9·10⁸ (0.73 per e-fold). For each event B ≈ S/2, and the chance that B is one of the halting values is about 1.44/B. The expected number of future hits after size S₀ is therefore about ∫ 0.73 · 2.9/S² dS ≈ 2/S₀. With S ≈ 3.2·N^(1/3) (N = steps) this gives

    **P(HALT after N steps) ≈ 0.7 · N^(−1/3)**, so about 10⁻¹⁰ after 10³⁰ steps and 7·10⁻¹² after 10³³ steps.

    Unlike no. 10, the chance per cycle does not stay at about 1/T: the cycles that can halt (A0 events) become rarer in the same way as the hit becomes harder, and the sum converges. Even summed from the start, all 16 events together had only about a 2 % chance of a HALT.

- **Comparison with other analyses (2 Dec 2026).**
  - *[Discord, Big_numbersOP (1 Dec 2026)](https://discord.com/channels/960643023006490684/1577370634147729500):* rules for A(a,b) = `0^∞ 1^a A> 1 1^b 0^∞` and a second form B(a,b,c) with the block `1 (10)^a` (our L mode); "probviously nonhalting". Same structure in another coding: his halting values a = 8, 22, 52, 114, … (w_n = 2w_(n−1) + 2n + 4) are exactly 2B − 2 for our halting values B = 5, 12, 27, 58, …. His 12 listed events (1, 5, 142, 957, 1,812, 13,252, …, 283,866,662) run alongside our A0 events in E mode (83, 495, 927, 6,655, …, 141,933,395), each about twice as large minus a small offset (24 … 128), probably a different count; not checked further. Our run goes further: 16 such events up to 10³³ steps, last B ≈ 2.55·10¹⁰.
  - *Similar machine (hint by Peacemaker II on Discord):* [`1RB1RF_1LC1LF_0RE1LD_0LB1LD_---1RC_1RA0RD`](https://wiki.bbchallenge.org/wiki/1RB1RF_1LC1LF_0RE1LD_0LB1LD_---1RC_1RA0RD) (holdout 149707, not a candidate here, different transition table). Same family: a doubling counter C(z, m) → C(2z, m + 2 − 2z) on `(01)^z 1^m` (ours: (a, b) → (a − 2b, 2b + 1) on `1^a (01)^b`), an irregular regime when the rest gets small, and HALT only after a rare exact coincidence. The wiki calls it "probviously" nonhalting with the same heuristic (two exponentially growing sequences would have to meet) and has Lean proofs of its rules but no numerical estimate; for no. 16 the halting condition is explicit and the estimate is P ≈ 0.7·N^(−1/3), but the rules are only tested, not proved.

</details>

<a id="17"></a>
## 🟩 [17](#t17). `1RB0RC_1RC---_1LD1RE_1LE0LD_1RA0LF_0RC0RB` (class B)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0RC_1RCHHH_1LD1RE_1LE0LD_1RA0LF_0RC0RB.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0RC_1RCHHH_1LD1RE_1LE0LD_1RA0LF_0RC0RB.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- scan: 17 levels, 149 phases, mean factor 1.29 (sd 0.12); level starts: 23 33 39 55 59 75 111 137 163 183 215 279 359 459
- level analysis: Bell type `LE` with left part `01`, 17 levels; n: 7 11 21 41 57 77 165 233 297 377 477 1137 1427 2141 4243 6365; ratios: 1.351 2.143 1.412 1.275 1.269 1.265 2.384 1.255 1.500 1.982 1.500; 3 different tails
- verdict: 3 different tails, but the growth ratio varies
- diagram: 15,198 steps, tape width 79 cells

- **examined briefly (24 Oct 2026):** two-register system. `accsim` with 10⁹ real operations reaches **10¹⁴ steps** (blocks `11^2·10⁵`, `10^2.2·10⁶`): no HALT.

<img src="diagrams/1RB0RC_1RC---_1LD1RE_1LE0LD_1RA0LF_0RC0RB.png" alt="space-time diagram" height="350">

</details>

<a id="18"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [18](#t18). `1RB---_1LC0LD_0RF0LD_0LE0RA_0LC1RA_1RC1RD` (class B)

<details><summary>show / hide</summary>

- diagram: 2,207,708 steps, tape width 1001 cells

- **Search for an attractor (18 Nov 2026, after PR 79 for no. 52; `m18/per18.py`).** The exact event map, continued for 300,000 events from the last real event (n then has 24,159 digits, tail index up to 1,237): no HALT and no eventually periodic sequence of tail types (last 8,000 events, periods up to 3,000). So no. 18 does not settle into a regular cycle in this range.

<img src="diagrams/1RB---_1LC0LD_0RF0LD_0LE0RA_0LC1RA_1RC1RD.png" alt="space-time diagram" height="350">

- **Bell events found (15 Nov 2026, `scan/m18/`).** The kinks of the left edge in the diagram (sudden growth of the tape to the left) are level starts. At each of them the configuration is

  `E` on a new leftmost cell, then `0^6 (10)^n T`

  with a short tail T. All 37 such events up to 1.97·10¹¹ steps (`ev18.c`, `events_real.txt`) have this form. A run from such a synthetic tape reaches the next event with exactly the same n, tail and step count as the real run (`syn18.c`). Tails: S = `1`; P_k = `0001(01)^k`; Q_k = `11(01)^k`; R_j = `0001(01)^j00001`.
- **Event map** (fitted for each tail type and residue on n = 300…363 by `fit18.py`, checked against all 36 real transitions and 300 random synthetic starts, no mismatch: `rules18.py`, `check18.py`):
  - S: n even → (3n/2 + 3, S); n odd → ((3n+1)/2, P_0). This is the 3/2 Bell seen in the diagram (e.g. 90 → 138 → 210 → 318 → 480 → 723).
  - P_k and Q_k: n → 9n/8 + c, with c depending on n mod 8 and the type. The tail index k changes by −2 … +1, except at one residue (P: n ≡ 7, Q: n ≡ 2 mod 8): there k jumps by a factor 3/2. k even → P_(3k/2+3); k odd → R_((3k−1)/2). So the tail is a second Bell counter inside the first.
  - R_j: back to the 3/2 map with a negative offset. n even → (3n/2 − c_j, S); n odd → ((3n − 2c_j − 5)/2, P_0), with c_j = 3(j + ⌈j/2⌉).
- **HALT** (`halts.py`, `hr.py`: all tails with k ≤ 24 and n < 90, R_j with j ≤ 8 and n < 1500): only from R_j with j = 2i even and exactly **n = 24i + 21** (45, 69, 93, 117, …). So HALT needs a tail index of the same size as n.
- **Outlook** (`run18.py`, exact map, 10⁵ events from the last real event): n grows to about 10⁸⁰⁶⁶, while the tail index stays at most 1,045. To halt, k would have to catch up with n. It can do so only through jumps by 3/2 (against 9/8 for n), each of which needs a fixed residue mod 8; this is a lottery with a vanishing chance, in agreement with the guide ("Looks like a lottery"). A proof needs a bound of k in terms of n.

</details>

<a id="19"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [19](#t19). `1RB0LC_1LA1RE_1LD1RE_1RE0LA_0RA1RF_0RB---` (class B)

<details><summary>show / hide</summary>

- **Same table as nos. [20](#20), [39](#39), other start state (13 Nov 2026).** No. 19 is no. 20 (mirrored) started in state B; no. 39 (mirrored) started in state F. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 23 levels, 61 phases, mean factor 1.32 (sd 0.12); level starts: 166 212 253 329 382 498 577 759 868 1148 1306 1733 2604 3920
- level analysis: Bell type `RB`, 13 levels; n: 20 22 35 92 143 335 767 1739 3926 5894 8846 13274 19916; ratios: 1.591 2.629 1.554 2.343 2.290 2.267 2.258 1.501 1.501 1.501 1.500; 3 different tails
- verdict (scan): vampire-like signature: regular growth, 3 different tails
- **verdict after a detailed examination (24 Oct 2026): not a simple vampire but a two-number system; no HALT found.** Tools: `scan/m19/`.
  - *Bell structure.* At the start of each Bell the tape is `L 1^n T`, head at the right end, state E. n grows by 3/2: in the real orbit 8846 → 13274 → 19916 → 29881 → 44822 → …, with n' = 3n/2 + c, where c depends on n mod 4, on T and on L.
  - *Right part.* T is only `0` or `010`.
  - *Left part.* L carries the information. After an even n it is empty again. After k odd n in a row it is `110 1^j 0`, with j = 8, 26, 359, 1232, 2780, 6263, 21158 for k = 2 … 8 (`chain.py`).
  - *Why the table does not close.* The sequence of j is itself Collatz-like, and it takes material from n: n' ≈ 1.5n − c(j), with c up to several thousand at j ≈ 2·10⁴. For other values of j the left part even becomes a list of several blocks, e.g. j = 13 gives `11 0 1^26 0 1^17 0`. The "3 tails" of the scan only looked at the right side.
  - *Search for HALT, all without a halt:*
    - all left parts `110 1^j 0` with j < 160, every residue n mod 4, both T (1,280 runs of the real TM from Bell configurations, `hscan.py`);
    - the chain of left parts of the real orbit up to k = 8;
    - the range where j is comparable to n (j = 26 and 359, n = 5 … 1025).
  - *Assessment.* Unusual left parts need long runs of odd n, whose probability halves with every further odd Bell. For j to catch up with n, about 0.4·b odd Bells in a row would be needed, which becomes exponentially unlikely as the Bell number b grows. So this machine is probably non-halting in the same sense as Antihydra, but not provably so with these means.
  - *Lessons for the method:*
    1. Count the different words on **both** sides of the long block.
    2. In a two-number system the second number can itself follow a Collatz-like process, not only take steps of ±1.
- diagram: 65,719 steps, tape width 338 cells

<img src="diagrams/1RB0LC_1LA1RE_1LD1RE_1RE0LA_0RA1RF_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="20"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [20](#t20). `1RB1LC_1LA0RD_0LB1LF_1RE1LC_1LC0RB_0LA---` (class B)

<details><summary>show / hide</summary>

- **Same table as nos. [19](#19), [39](#39), other start state (13 Nov 2026).** No. 20 is no. 19 (mirrored) started in state B; no. 39 started in state E. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

This machine is the [BMO's 5th problem](https://wiki.bbchallenge.org/wiki/Beaver_Math_Olympiad#Unsolved_problems).

- scan: 16 levels, 43 phases, mean factor 1.40 (sd 0.12); level starts: 55 65 85 102 165 255 305 460 694 917 1044 1380 2084 3134
- level analysis: Bell type `LB` with left part `02 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01 12 01`, 8 levels; n: 10 76 139 229 1354 4681 10588 15904; ratios: 7.600 1.829 1.647 5.913 3.457 2.262 1.502; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 18,300 steps, tape width 175 cells

<img src="diagrams/1RB1LC_1LA0RD_0LB1LF_1RE1LC_1LC0RB_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="21"></a>
## 🟩 [21](#t21). `1RB0LE_1RC1RE_0RD1RC_1LA0LB_1LF0RB_---1LD` (class B)

<details><summary>show / hide</summary>

Discord, 22 Dec 2025:

> **Peacemaker II** (12:01): what do you think of this one? `1RB0LE_1RC1RE_0RD1RC_1LA0LB_1LF0RB_---1LD`
>
> **mxdys** (12:12): it's terrible to analyze, and likely to be cryptid
>
> **Peacemaker II** (12:14): it's interesting because it keeps coming back to the config `0^inf <A 1^2n+1 0^inf`
>
> **Peacemaker II**: in fact I have tried `0^inf <A 1^2n+1 0^inf` as input for 1<n<1000 and none of them halt before reaching another config of the same form
>
> **Peacemaker II**: but the behavior is not exactly predictable either
>
> **Peacemaker II**: well, it actually is predictable for certain residue classes and chaotic for others

- scan: 15 levels, 66 phases, mean factor 1.40 (sd 0.13); level starts: 14 17 28 31 43 50 76 135 213 281 396 537 729 985
- level analysis: Bell type `RE`, 24 levels; n: 217 297 409 553 745 1001 1343 1554 2089 2793 3737 4991 6673 8905 11881 15849; ratios: 1.344 1.342 1.157 1.344 1.337 1.338 1.336 1.337 1.334 1.334 1.334; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 696,601 steps, tape width 1001 cells

<img src="diagrams/1RB0LE_1RC1RE_0RD1RC_1LA0LB_1LF0RB_---1LD.png" alt="space-time diagram" height="350">

</details>

<a id="22"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [22](#t22). `1RB0RB_1LC0LF_1RD0LB_1RE1RC_0RA---_1LA1RE` (class B)

<details><summary>show / hide</summary>

- **busycoq PR [#127](https://github.com/ccz181078/busycoq/pull/127) (open, opened 1 Dec 2026, visvirial): halting reduction, not a nonhalting proof.** The Rocq file `verify/M_1RB1RE_0RCHHH_1RD0RD_1LE0LF_1RA0LD_1LC1RB.v` defines an abstract machine on run-length configurations (L, q, R); one abstract step applies the first matching macro rule (FE AW AC II IC IA IB J0e J0z J0o I1J I1o I1e HI I1W CI C0 HC C3 CJ ER BM BB BI B2 B1 BJ B2g1), otherwise one TM step. Proved: `halts tm c0 <-> iter_halts astep INIT` and `halts tm c0 <-> exists n, orbit n = None`; HALT is produced only by the rules HC, HI or a raw halting step. The file is written for no. [43](#43) (`1RB1RE_0RC---_1RD0RD_1LE0LF_1RA0LD_1LC1RB`); no. 22 is the same machine with renamed states and is covered by `reduction95029`, `reduction95029_orbit`. Whether the orbit ever reaches HALT stays open.
- **Same table as nos. [42](#42), [43](#43), other start state (13 Nov 2026).** No. 22 is no. 42 (mirrored) started in state E; no. 43 started in state C. No common configuration found; the runs of 22 and 42 drift apart. Overview: *Related machines among the candidates* at the top.

- scan: 12 levels, 30 phases, mean factor 1.40 (sd 0.13); level starts: 11 13 19 35 52 64 91 141 190 269 393 448
- level analysis: Bell type `RA`, 7 levels; n: 6 15 40 146 398 1192 3390; ratios: 2.500 2.667 3.650 2.726 2.995 2.844; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 110,428 steps, tape width 397 cells

<img src="diagrams/1RB0RB_1LC0LF_1RD0LB_1RE1RC_0RA---_1LA1RE.png" alt="space-time diagram" height="350">

</details>

<a id="23"></a>
## 🟩 [23](#t23). `1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RA---` (class B)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RAHHH.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RAHHH.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **busycoq (1 Dec 2026): Rocq proof merged.** PR [#122](https://github.com/ccz181078/busycoq/pull/122) by visvirial, "Prove 1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RA--- nonhalting with a generated pushdown automaton", was merged on 30 Nov / 1 Dec 2026. So no. 23 now has a Rocq proof in busycoq as well as the Lean proof (the note below about PR #44 is the earlier state).
- **busycoq (26 Nov 2026):** the Rocq proof of this machine was part of PR [#44](https://github.com/ccz181078/busycoq/pull/44), but was removed again before the merge (commit "Remove the proof of …", 5 Nov 2026: "Its file was mostly data (an automaton with 11,253 states)"). PR #44 was merged with the other three proofs only, so there is **no proof of no. 23 in busycoq** at present; the decision rested on the proof announced on Discord.
- **DeepMind (27 Nov 2026):** formal Lean proof of nonhalting in google-deepmind/cryptids, [PR #37](https://github.com/google-deepmind/cryptids/pull/37) (merged 26 Nov 2026), file `BusyBeaver/BB6/NonHalt/M_1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RAHHH.lean` (`IsNotHalt`). This is the first formal proof of no. 23.
- **Status:** **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173))
- **From the Rocq proof:** `1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RA---`. 46 of the lines are the table; it needs only `Individual62`. At left-boundary visits the tape is `(001)^k 0000 (01)^j Y`, with the head in state A on its first cell. One round takes (k, j) to (k-1, j+2) and never reads Y. At k = 0 the run (01)^J is converted rigidly to about 2J/3 blocks of (101) on the left, so 2k + j grows by a factor of about 4/3 per cycle. The left half of the tape is kept exactly, as a stack. The right half is read from the far end by a fixed DFA with 11,253 states. A finite set of 933,744 triples (control, stack symbol, control), control = (state, head symbol, DFA state), is closed under the machine's rules (pre* saturation of a pushdown system, Bouajjani, Esparza and Maler), and a configuration it does not accept cannot reach a halt. `saturate` computes the triples inside the VM and needs no proof; `check_all` tests closure, that the halting controls are accepted, and that the real configuration after 1000 steps is not accepted; `sound` proves `check_all d P rs = true -> ~halts tm c0` for any table and any triples. Before Rocq, with no shared code: a separate C checker on the same table and triples, 1,978,289 closure checks, 0 failures, and a separate Python saturation that gets the same 933,744 triples, with the same order-independent hash as the VM. The file with the start taken after 100 steps, and the file with one machine entry changed, both fail at `Qed`. `coqchk` stopped at a 20 minute cap without a verdict; as far as I can tell it reduces the `vm_cast` without the VM, so it is not expected to finish, and this file relies on the kernel's VM check at `Qed`, like other `vm_cast_no_check` proofs.

- scan: 16 levels, 27 phases, mean factor 1.39 (sd 0.13); level starts: 26 37 40 55 79 111 150 203 276 506 681 910 1633 2187
- level analysis: Bell type `RD` with left part `11 01 11 01`, 1 levels; n: 4; ratios: –; 1 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 455,501 steps, tape width 1001 cells

<img src="diagrams/1RB0LD_0RC1RD_1LA1RA_1LE0LE_1RF0LA_0RA---.png" alt="space-time diagram" height="350">

### No. 23: how the proof works (explanation, 3 Nov 2026)

This is our reading of the summary above; the Rocq file itself is not in this repository.

**Tape structure (checked by simulation).** At the left records in state A, which are 6267 of 6288 records up to 2·10⁷ steps, the tape is `(001)^k 0000 (01)^j Y`, up to alignment:

```
[0](010)^39  0000 (10)^40  1            (step 21176)
[0](010)^129 0000 (10)^26  0010110101   (step 95646)
[0](010)^89  0000 (10)^106 0010110101   (step 122606)
```

One round is (k, j) → (k−1, j+2). Y is an irregular remainder at the right end, which grows from cycle to cycle. Because of Y, a register machine with a few counters (as for nos. 95 and 102) is not possible here.

**1. Core logic: a set closed under predecessors.** Take a set S of configurations such that:
- (a) every halting configuration is in S;
- (b) S is closed backwards: if c → c' in one step and c' ∈ S, then c ∈ S.

Then every configuration from which HALT is reachable is in S (by induction backwards along the run). So if the real configuration is not in S, the machine never halts. The work is to describe such an S finitely.

**2. Two halves of the tape.**
- *Left of the head* the tape is kept exactly, as a stack. A move to the left pops a symbol, a move to the right pushes one. This gives a pushdown system: finite control plus an unbounded stack.
- *Right of the head* only the state of a fixed DFA with 11,253 states is kept. The DFA reads the right half from the far end up to the head.
- The control is (TM state, symbol under the head, DFA state), a finite set.

A move to the left adds a cell to the right half, and the DFA runs on deterministically. A move to the right removes the nearest right cell; this cell is not known from the DFA state alone, so every cell and predecessor state consistent with the DFA is allowed. This is an over-approximation, which is enough for non-halting: if even the abstract system cannot halt, the real machine cannot halt either.

**3. pre* saturation (Bouajjani, Esparza and Maler).** For a pushdown system, the set of configurations from which a target is reachable (pre*) is regular. It is given by a finite automaton on stack contents, and it is computed by saturation: start from the halting controls and add transitions (control, stack symbol, control) until nothing changes. Here this gives 933,744 triples. They are the finite description of S: a configuration is in S if the automaton accepts its stack from its control.

**4. Division of labour in Rocq.**
- `saturate` computes the triples in Rocq's VM. It needs no proof, because the result is checked afterwards.
- `check_all` checks three things: (1) closure, i.e. for every machine rule the needed predecessor transition is present (property b); (2) the halting controls are accepted (property a); (3) the real configuration after 1000 steps is not accepted.
- `sound` is a general theorem, proved once: `check_all = true → ~halts`, for any machine, DFA and triple set.
- At `Qed`, Rocq evaluates `check_all = true` with the VM (`vm_cast_no_check`). `coqchk` would redo this by slow reduction, which is why it did not finish within its 20-minute cap. The trusted base therefore includes Rocq's VM, as is usual for such computational proofs.

**5. Cross-checks, so that the check is not vacuous.**
- With a different start (after 100 steps instead of 1000), or with one machine entry changed, the proof fails at `Qed`.
- An independent C checker passes 1,978,289 closure checks with 0 failures.
- An independent Python saturation gets the same 933,744 triples, with the same hash as the VM.

**Role of the (k, j) dynamics.** The description (k, j) → (k−1, j+2), with growth of about 4/3 per cycle, is only for understanding; the proof does not use it. It explains why a finite DFA can be enough: apart from Y, the tape has a regular shape of `001` and `01` blocks, and Y is never read in a round. Finding the DFA is the creative part (done by the generator scripts); the proof only has to check it.

**Comparison with nos. 95 and 102.** There the whole tape is described by counters, and a linear invariant suffices. Here the tape has an irregular part Y, so instead of a formula the proof uses a large finite certificate (a DFA plus triples) that the computer checks. This is a closed-tape-language / regular-invariant approach, extended by an exact stack for the left half.

</details>

<a id="24"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [24](#t24). `1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB0LD 1LC0RA 1RA1LB 1LA1LE 1RF0LC ---0RE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE)
- **BusyBeaverWiki article:** [1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE](https://wiki.bbchallenge.org/wiki/1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE); on the [Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids) page: listed under "chaotic machines not classified as cryptids"

- scan: 23 levels, 76 phases, mean factor 1.25 (sd 0.14); level starts: 182 264 310 342 380 474 552 590 946 1104 1182 1884 2202 2360
- level analysis: Bell type `LB` with left part `01`, 13 levels; n: 10 20 50 106 200 328 398 608 1238 2494 4988 9916 19586; ratios: 2.500 2.120 1.887 1.640 1.213 1.528 2.036 2.015 2.000 1.988 1.975; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 54,368 steps, tape width 329 cells

<img src="diagrams/1RB0LD_1LC0RA_1RA1LB_1LA1LE_1RF0LC_---0RE.png" alt="space-time diagram" height="350">

</details>

<a id="25"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [25](#t25). `1RB0LE_1LC0RD_0RA1LD_0LC1RA_1LF1LA_---1LA` (class B)

<details><summary>show / hide</summary>

- scan: 8 levels, 32 phases, mean factor 1.55 (sd 0.14); level starts: 33 52 73 107 209 385 523 707
- level analysis: Bell type `LD` with left part `01 11 01`, 16 levels; n: 8 13 23 45 64 85 119 221 397 535 719 5398 7197 9600 12802 17069; ratios: 1.328 1.400 1.857 1.796 1.348 1.344 7.508 1.333 1.334 1.334 1.333; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 464,164 steps, tape width 1001 cells
- **Structure (9 Nov 2026).** Tools: `scan/m25/`, generic tools `scan/mgen/`. The tape grows to the left. At the outer phase starts (head at the left end in state D) the tape is `1 0 1^N T`, where T is a short list `(0 1^k)*`; in the real run T is empty, `011`, `0 1^7 011`, `0 1^17 011` or `0 1^54`. Inside a phase the levels have the form `(110)^a 100 1^b T` in state A: a sweep turns each `110` into four 1s, so the counter grows by a factor of 4/3 per level, and the residue of the counter decides when the phase ends and the tail T (the second counter) changes. From one outer phase to the next N grows by (4/3)^k with k between 1 and about 100 (20 on average).
- **HALT condition.** HALT needs E on a 0 and then F on a 0 (E: 0 → 1LF, F: 0 → HALT), so a leftward E has to meet `00`. On these tapes this is only possible at the left blank or at the `00` of `100`.
- **Run.** Accelerated simulator (12-cell blocks): 84 outer phases up to 10³⁰⁰ steps (N ≈ 10¹⁴³), 305 outer phases up to 10¹⁰⁰⁰ steps (N ≈ 10⁵⁰⁰), no HALT (`ph25D.txt`, `ph25_1e1000.txt`).
- **Halting tests.**
  - Direct simulation (`fam25.py`, `fam25c.py`, `fam25d.py`, `fam25e.py`): 1,100 random tapes of both forms, with N up to 5,000, a up to 1,500 and up to 5 tail entries of up to 300 ones. Every run reaches the next outer phase, and in the 500 runs checked the result is again of the form `1 0 1^N′ (0 1^k)*`. HALT occurs only for tiny N (N ≤ 4).
  - Accelerated simulation (`hit25.py`): 900 outer phases from random N up to 10⁹ with 15 different tails (about 17,800 levels). No HALT, and N always grew (by at least 4/3).
- **Exact level map (9 Nov 2026, correction).** Tools: `scan/m25/pmap.c`, `pm*.py`, `lev.py`, `stats.py`. A cleaner level start is P(n, W) = `0^∞ 1 0 A> 0 1^n W`, where W is the tail `(0 1^k)*`.
  - One level, for n = 3q + r: the `1^n` becomes `(101)^q`, the residue r and the first tail entries are worked off, and a sweep phase turns each `110` into four 1s. The next level is P(4q + e, W′), where e and W′ depend only on (r, W) as long as q is large compared with W. `lev.py` computes this table by direct simulation, at two values of q that must agree.
  - For r = 0 the first tail entry k is absorbed (e = k + 2). For r = 1 or 2 it is either reset to a short tail or grows by about 4/3 (k → about 4k/3, e about −k/3). The tail is a second, smaller Bell counter that is reset on some residues of k.
  - Checked against direct simulation for the first 33 levels: identical. 100,000 levels up to n ≈ 10¹²⁴⁹⁵ (about 10²⁵⁰⁰⁰ steps): no HALT. Only 44 table entries are needed, the largest tail entry is k = 237, and the residues of n are equally distributed.
- **HALT condition (exact, measured for n < 40).** P(n, 0 1^k …) halts in the next level if and only if the first tail entry is about 4n: k ∈ {4n−8, 4n−7, 4n−6} for n ≡ 1 (mod 3), k ∈ {4n+6, 4n+7, 4n+8} for n ≡ 2 (mod 3), and never for n ≡ 0. A longer tail shifts the window by a few cells. The earlier random tests missed this because they never had k close to 4n, so the earlier statement "HALT only for N ≤ 4, probably a non-halter" was wrong.
- **Assessment.** No. 25 is a true lottery of Collatz type. It halts only if the tail counter, which only grows over levels without a reset, ever catches up with 4n. Over 100,000 levels the chance of a tail entry ≥ K falls like about K^−3.5 (K = 17: 9 %, K = 54: 0.46 %, K = 237: 0.001 %). With n ≈ 10⁵⁰⁰ already at 10¹⁰⁰⁰ steps, the remaining chance of a HALT is far below 10⁻¹⁰⁰⁰. Details are in the next bullet.
- **Why no non-halting proof.**
  - *Two counters run against each other.* The main counter n grows by about ×4/3 per level. The tail counter k is either reset (always for r = 0, and for r = 1 or 2 on some residues of k itself) or grows along by about ×4/3. A HALT needs k ≈ 4n.
  - *What a HALT would need.* At 10¹⁰⁰⁰ steps n ≈ 10⁵⁰⁰ and k is at most a few hundred. To catch up, k has to grow without a reset for about log(10⁵⁰⁰)/log(4/3) ≈ 4,000 levels in a row.
  - *What that depends on.* Whether a level resets k depends on r = n mod 3, the last base-3 digit of n. As for Collatz maps, the next j residues are encoded in roughly the last j base-3 digits of n. Whether a run of 4,000 levels without a reset ever comes is therefore written in the digits of n: hundreds of digits now, later millions and billions.
  - *Why this blocks a proof.* As for Collatz maps, every finite sequence of residues is produced by some value of n. So there are values of n that halt after an arbitrarily long run without a reset, and "no configuration of this form ever halts" is false. One would have to show that the one sequence of n produced from the blank tape never meets such a run in the whole future. That is a statement about the base-3 digits of an ever-growing number built by repeated ×4/3, and such statements cannot be proved with the known methods (Antihydra, the known BB(6) cryptid, is open for the same reason). Computing only covers finitely many levels, and there is no regularity to use.
  - *Difference from no. 48.* There everything repeated exactly after a while (finite cycle), so one period could be checked, in Rocq. Here n grows forever and nothing repeats.
  - *What remains.* If the residues keep behaving like random ones, the chance of 4,000 levels in a row is practically 0 and shrinks with every level. That is a strong argument, not a proof.
  - *Possible: "no HALT before step X" in Rocq.* The table entries would be proved by symbolic execution, and the levels then computed, as in `Bellv2.v`, but this time without a HALT at the end. This only shows "not before X", not "never".

<img src="diagrams/1RB0LE_1LC0RD_0RA1LD_0LC1RA_1LF1LA_---1LA.png" alt="space-time diagram" height="350">

</details>

<a id="26"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [26](#t26). `1RB1LC_1LA0RD_1LB1LF_1LE1RE_0LA0RB_0LB---` (class B)

<details><summary>show / hide</summary>

- **Same table as nos. [31](#31), [32](#32), other start state (13 Nov 2026).** No. 26 is no. 31 (mirrored) started in state C; no. 32 (mirrored) started in state C. 31 and 32 very probably equivalent (one-cell difference); 26 runs differently. Overview: *Related machines among the candidates* at the top.

- scan: 20 levels, 32 phases, mean factor 1.37 (sd 0.15); level starts: 63 88 138 186 261 343 411 461 615 1026 1085 1383 1842 3255
- level analysis: Bell type `LA` with left part `01`, 11 levels; n: 4 9 15 30 62 146 270 1387 2475 10358 24548; ratios: 2.250 1.667 2.000 2.067 2.355 1.849 5.137 1.784 4.185 2.370; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 14,056 steps, tape width 141 cells

<img src="diagrams/1RB1LC_1LA0RD_1LB1LF_1LE1RE_0LA0RB_0LB---.png" alt="space-time diagram" height="350">

</details>

<a id="27"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [27](#t27). `1RB1LC_1LC0RD_0LE1LA_0RF1RA_1LA0LA_---0RB` (class B)

<details><summary>show / hide</summary>

- **Note:** nos. [27](#27), [29](#29) and [36](#36) have very similar analyses so far (same sweep rule (a, b) → (a − 2, b + 3), level configuration `0 1^N 00 1^t`, t always a multiple of 3, HALT only for t = 0 or t not divisible by 3).

- scan: 8 levels, 12 phases, mean factor 1.64 (sd 0.15); level starts: 17 32 61 98 121 188 359 545
- level analysis: Bell type `LA` with left part `01 12 02`, 6 levels; n: 33 99 189 546 1110 5589; ratios: 3.000 1.909 2.889 2.033 5.035; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 3,959,736 steps, tape width 1001 cells

<img src="diagrams/1RB1LC_1LC0RD_0LE1LA_0RF1RA_1LA0LA_---0RB.png" alt="space-time diagram" height="350">

- **Analysis (16 Nov 2026, `scan/m27/`).** Level configuration: state C on a new leftmost cell, then `0 1^N 00 1^t`. A run from such a synthetic tape (`syn.c`) reproduces the real run exactly; 45 such levels up to 3·10¹⁰ steps (`real27.txt`, last N = 70,647).
  - Inside a level the machine runs the sweep rule (a, b) → (a − 2, b + 3) of the guide: a block of 1s is drained by 2 per sweep while the next block grows by 3. When a reaches 0 or 1, the blocks are rearranged.
  - N even: exactly (N, t) → (N − 9, t + 12). N odd: the next level depends on more than N mod 6 (an inner chain of sweep phases); N changes by −10 … +300 and t' is one of 6, 9, …, 45.
  - **t is always a multiple of 3** (all 45 real levels: t = 6 … 33). The sweep rule keeps b mod 3.
  - **HALT search** (`hs.py`): from `0 1^N 00 1^t` with N ≤ 159, t ≤ 63, HALT occurs for N > 3 only at (4,0), (7,0), (15,0), (7,1), (7,4), (15,4), (15,19), (21,19), (63,31): always t = 0 or t not a multiple of 3. With N > 3 and t a positive multiple of 3, no HALT (also N = 300…335, t ≤ 33).
  - **Conclusion:** the run probably never halts because t stays a positive multiple of 3. A proof needs this mod-3 invariant for all intermediate configurations of a level, i.e. the complete event model of the guide ("Rules known, no proof").
  - **Attempt at a proof by a closed tape language (16 Nov 2026), not successful.**
    - Data (`blkall.c`, `blkall6.c`, all ≈ 70,000 left-edge events up to 3·10¹⁰ steps): in state A the first block (followed by `00`) is always **even**; all blocks after the second are multiples of 3; the second block is mostly a multiple of 3, sometimes not. From synthetic level starts with N = 301…313 and t = 9, 12 the first block is also always even (`par.c`), so this looks structural, not arithmetic.
    - Intermediate configurations `A 0 1^a 00 1^b 00 1^c` with c a multiple of 3 do halt for some odd a, e.g. (a, b, c) = (3, 3, 6), (5, 4, 6…15), (17, 16, 6) (`syn3.c`). So the needed invariant is "first block even" together with the mod-3 conditions.
    - Abstract simulation (`absim.py`: every block is either exact, if shorter than K, or "at least K, residue mod 3 or mod 6"; sound over-approximation): with K = 3…9 a halting configuration is always reachable, and with K = 12 the state count exceeds 4 million. The abstraction loses the relation between neighbouring blocks (when a long block runs out, the others can have any length of the right residue) and so builds configurations the real run never shows (e.g. a third block of length 5).
    - A working invariant would need these relations (an exact event model with the parity of the first block), which a simple residue abstraction cannot express.

</details>

<a id="28"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [28](#t28). `1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB1LE 1LC0RA 0RF0LD 1LE1LA 1RC0LB ---1RC - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC)
- **BusyBeaverWiki article:** [1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC](https://wiki.bbchallenge.org/wiki/1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC)

- scan: 20 levels, 176 phases, mean factor 1.24 (sd 0.15); level starts: 45 53 59 74 91 157 184 229 253 324 355 401 464 495
- verdict: no clear single-block Bell configuration found
- diagram: 1,865,705 steps, tape width 1001 cells

<img src="diagrams/1RB1LE_1LC0RA_0RF0LD_1LE1LA_1RC0LB_---1RC.png" alt="space-time diagram" height="350">

</details>

<a id="29"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [29](#t29). `1RB1LD_1LC0RC_0RF1RA_0LE1LA_1RC0LA_---0RB` (class B)

<details><summary>show / hide</summary>

- **Note:** nos. [27](#27), [29](#29) and [36](#36) have very similar analyses so far (same sweep rule (a, b) → (a − 2, b + 3), level configuration `0 1^N 00 1^t`, t always a multiple of 3, HALT only for t = 0 or t not divisible by 3).

- scan: 12 levels, 25 phases, mean factor 1.49 (sd 0.16); level starts: 8 10 15 29 43 77 91 146 229 362 413 633
- level analysis: Bell type `LA` with left part `01 12 02`, 10 levels; n: 8 30 78 147 363 636 960 2226 3354 5694; ratios: 3.750 2.600 1.885 2.469 1.752 1.509 2.319 1.507 1.698; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 6,792,964 steps, tape width 1001 cells

<img src="diagrams/1RB1LD_1LC0RC_0RF1RA_0LE1LA_1RC0LA_---0RB.png" alt="space-time diagram" height="350">

- **Analysis (16 Nov 2026, `scan/m27/`).** Same type as [27](#27). Level configuration: state D on a new leftmost cell, then `0 1^N 00 1^t` (`syn2.c` with start state D reproduces the real run; 41 levels found up to 4·10¹⁰ steps, `real29.txt`, last N = 70,959). Inside a level the same sweep rule (a, b) → (a − 2, b + 3).
  - **t is always a multiple of 3** (all real levels: t = 6 … 33).
  - **HALT search** (`hs2.py`, N ≤ 159, t ≤ 63): HALT for N > 3 only at (15,0), (7,1), (7,2), (15,11), (49,14): again t = 0 or t not a multiple of 3.
  - **Conclusion:** as for 27: very probably never halts, because t stays a positive multiple of 3; a proof needs the mod-3 invariant through all intermediate configurations.

</details>

<a id="30"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [30](#t30). `1RB0LE_1LB1RC_0RF0RD_1RE0LA_1LA1RE_---0RB` (class B)

<details><summary>show / hide</summary>

- scan: 10 levels, 34 phases, mean factor 1.54 (sd 0.16); level starts: 13 16 35 58 97 140 211 270 412 625
- level analysis: Bell type `RD`, 11 levels; n: 5 11 20 67 104 277 419 632 2070 5378 11434; ratios: 2.200 1.818 3.350 1.552 2.663 1.513 1.508 3.275 2.598 2.126; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 280,089 steps, tape width 421 cells
- **Exact rule (8 Nov 2026).** Tools: `scan/m30/`. At right records in state D the tape is a single block `1^n 0 0`, and the machine computes n → G(n), starting at n = 1, with the nested recursion
  - G(n) = (3n+7)/2 for odd n,
  - G(n) = n + G(1 + G(n/2 − 2)) for even n,

  where evaluating G(0) is the HALT (G(0) is only called from G(4)), and an even n that calls itself again never returns (the machine then runs forever). This is the recursion of the Holdout Guide (#508). Checked: `f30.c` builds `1^n 0 0` for n = 2 … 400 and simulates directly; `test30.py` finds all 399 values, halts and endless loops in agreement with G. The orbit starts 1, 5, 11, 20, 67, 104, 277, 419, 632, 2070, … as in the run.
- **Halting criterion.** An even argument N descends by N → N/2 − 2, i.e. N + 4 is halved, until the value is odd. It reaches 4, and so the HALT, exactly if **N + 4 is a power of two (≥ 8)**: N = 4, 12, 28, 60, 124, … For an argument of b bits the chance is about 2^(−b).
- **Run.** `g30.py` evaluates G with an explicit stack and exact integers. The orbit reaches n ≈ 10^6,683 after 697 steps without a HALT; at step 697 one evaluation of G grows its arguments past 10^22,000 (`probe30.py`) and had not returned after 40 s. In the 697 completed orbit steps no argument was of the form 2^k − 4.
- **Assessment.** All arguments are now thousands of digits long, so the chance of an argument 2^k − 4 is below 10^(−6000), and it only falls further. **HALT is practically excluded**; a simulator cannot help. The remaining question is a proof (does every G(n) return, or is there an endless recursion).

- **Search for an attractor (18 Nov 2026).** Not applicable in the same way: the orbit of G is not a simple macro step but a nested recursion whose arguments already exceed 10^22,000; no periodic pattern is visible in the 697 completed orbit steps.

<img src="diagrams/1RB0LE_1LB1RC_0RF0RD_1RE0LA_1LA1RE_---0RB.png" alt="space-time diagram" height="350">

</details>

<a id="31"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [31](#t31). `1RB1RF_1RC0LD_1LB1RA_1RE1LE_0RC0LB_0RB---` (class B)

<details><summary>show / hide</summary>

- **Same table as nos. [26](#26), [32](#32), other start state (13 Nov 2026).** No. 31 is no. 26 (mirrored) started in state C; no. 32 started in state E. 31 and 32 very probably equivalent (one-cell difference); 26 runs differently. Overview: *Related machines among the candidates* at the top.

- scan: 22 levels, 40 phases, mean factor 1.34 (sd 0.17); level starts: 114 128 173 235 279 313 381 421 516 705 936 1260 2910 3969
- level analysis: Bell type `RB`, 13 levels; n: 12 16 37 45 56 64 121 389 524 700 944 1260 3965; ratios: 2.312 1.216 1.244 1.143 1.891 3.215 1.347 1.336 1.349 1.335 3.147; 3 different tails
- verdict: 3 different tails, but the growth ratio varies
- diagram: 466,802 steps, tape width 1001 cells

- **examined in detail (24 Oct 2026): vampire-like in base 3, with a nested sub-process.**
  - *Bell structure.* At Bell starts the tape is `L 1^n T`, head at the right end, state A, with L ∈ {empty, `10`} and T ∈ {`0`, `010`}. The factor is exactly **4/3** in the limit: …, 108116, 144159, 192217.
  - *Table.* With L empty the table is clean and affine: n' = 4n/3 + c, with c depending on n mod 6 and T (`deriveLT.py`). From L = `10` the long block splits into several pieces, e.g. `1^39 0 1^54 0 1^30`, which only join up again after a variable number of Bells. So there is no finite table in this representation; a table with several blocks would be needed.
  - *Simulation.* With `accsim` (blocks of 3 cells), each Bell is essentially one jump: about 140 Bells and **10³⁵ steps** in about 77,000 real operations, no HALT. The limit is the 64-bit counts, not the time.
  - *Halting rate.* 20,000 random starts (n = 2,000 … 20,000, all four combinations of L and T), each run over a growth factor of 10¹², i.e. about 96 Bells, gave **no HALT** in about 1.9·10⁶ Bells in total. So the rate is below about 2·10⁻⁶ per Bell (`hz31.py`).
  - *Assessment.* A vampire-type machine with a very low halting rate, like the vampire family. Deciding it needs the vampire method extended to tables with several blocks.

- **Bell types, prefix table and HALT (26 Oct 2026).** Tools and data: `scan/m31/`.
  - *Bell.* A Bell starts when the head enters a new cell at the right end in state A. The tape is then only 1-blocks separated by single 0s:

        P  1^n 0  [1 0]

    It consists of a main block 1^n, a **prefix** P of a few small blocks on the left (e.g. `1 0 1^39 0`) and sometimes a **tail** `1 0` on the right. Below, a tape is written as the list of its block lengths, e.g. `1 39 | n` for P = (1, 39).
  - *Three types.*

    | type | start | what happens | growth of the tape |
    |---|---|---|---|
    | **A** | `1^n 0`, no prefix | one zigzag phase with period 8 turns; it rebuilds 1^n into 1^(4n/3 + c) | ×4/3 |
    | **B** | `P 1^n 0` | first the prefix is processed (its own zigzag phase with period 12, or for `1 39` always the same fixed sequence of turns), then the main phase as in A | ×4/3 |
    | **C** | `P 1^n 0 1 0` | a short Bell: the main block is **not** rebuilt; the tail and a few cells of the main block go into the prefix | about +3 cells |

    C is followed by B in 68 of 69 cases: the C Bells feed the prefix and the B Bells process it. This is the "nested sub-process" of 24 Oct.
  - *First 100 Bells* (from 202 Bells computed):

        1–10   CACBCBAABC      51–60   CBBCBABCBB
       11–20   BBBCBCBCBA      61–70   BCBCBBCBCB
       21–30   CBABBCBACB      71–80   CBCBBCBCBC
       31–40   CBBCBBCBCB      81–90   BCBBAABBCB
       41–50   BBCBCBAABB      91–100  ACBCBBCBCB

    In 202 Bells: B 117, C 69, A 16. Bell 100 is at about 10¹⁸·⁵ steps, Bell 202 at about 10³⁵·⁵, with no HALT.
  - *Simulation.*
    - `bells.c` (direct, 52 Bells, 5·10¹⁰ steps).
    - `accb.c`: `accsim` with blocks of 3 cells, jumps over repetitions and an exact Bell detection at cell level. It reproduces the 52 directly simulated Bell tapes exactly and reaches Bell 202 in 0.01 s; the 64-bit counts stop it there. Its output is in `bells_202.txt`.
    - `tok.c` and `phases.py` extract the zigzag phases.
  - *Prefixes.* The prefixes come from a small set that recurs over and over: –, `1`, `1 39`, `73`, `1 39 6`, `12`, `73 2`, `1 6`, `138`, `578`, `138 10`, `85`, … Rarely a deeper level appears with a larger number: `1 1379`, `1 39 1795`, `73 2355`, `1 39 5683`.
  - *Prefix table.* For a prefix state (P, tail), one Bell of the real TM was run from `P 1^n 0 [1 0]` with large n (`one.c`, `probe.py`). The result depends **only on n mod 6**:
    - the next prefix state;
    - n' = 4n/3 + β for A/B Bells and n' = n + β for C Bells, with β fixed.

    Checked by 160 random tests at n = 4,000 … 9,000 (`verify.py`); the table is in `table6.json`.
  - *Closure.* Following the table from (no prefix, no tail) over all n mod 6 gives the residue-consistent reachable part (`close6.py`). For each A/B Bell all three possible values of the next residue are allowed, so it is an over-approximation. It contains 55 prefix states and **no HALT entry**.

    It does not close, however. In the over-approximation the large number of a deep level keeps growing, by about (4/3)⁴ per step:
    - 1795 → 5683 → 17,971 in the family `1 39 x`;
    - 2355 → 7539 in the family `73 x`.

    So there is a whole hierarchy of nested counters. The real orbit reaches these deeper levels only rarely (5683 once in 202 Bells).
  - *HALT.*
    - **Where it halts.** HALT entries exist. A Bell started from `1 2 | n`, `48 64 | n` or `48 109 | n` (no tail) halts if n mod 3 ∈ {0, 1}. These were found by a scan of the prefixes `1 x`, `48 x` and `x` for x < 130 (`hscan.py`).
    - **How they are entered.** In the table they are entered only from the C Bells `1 19 | n 1` and `138 11 | n 1`, with n ≡ 1 (mod 3). These turn n into n + 28 and n − 2 respectively, i.e. **n' ≡ 2 (mod 3), exactly the residue for which the halting entry does not halt**. The way into HALT is therefore blocked by a residue condition mod 3.
    - **Not reached at all.** The two entry states are not even in the residue-consistent closure of the orbit.
  - *Assessment.*
    - **No path to HALT found.** All explored prefix states, including the halting entries, show HALT excluded by residues mod 3.
    - **What a proof would need.** The vampire method extended by one level: a parametric table for the families with a large prefix number (e.g. `1 39 x`, `73 x`, `1 39 x 6`, `73 x 10`) as linear maps in (n, x) with residues of both, and a closure over these families that contains no HALT entry.
    - **What is still open.** Whether the hierarchy has a finite number of family types (self-similar), and whether HALT entries also exist at deeper levels.

- **The family `1 39 x`: the nesting is self-similar (26 Oct 2026).** Tools: `fam.py`, `orbit.py`, `selfsim3.py` in `scan/m31/`.
  - *n ≡ 2 (mod 3).* Bells from `1 39 x | n` (no tail) with n ≡ 2 (mod 3) are simple: x is absorbed, the result is `1 39 | n'` with n' = 4n/3 + x + const.
  - *n ≡ 0, 1 (mod 3).* Here the result does **not** depend on x mod 6 in any simple way. For x = 300 … 317 the new prefix is in turn `1369`, `73 363`, `1 751`, `1 799`, –, `73 367`, `1 448`, `529`, `73 114`, `1 39 559`, … So there is no linear table in (n, x). It also does not depend on n beyond n mod 3: the prefix is the same for n mod 6 = 0, 1, 3, 4, and only the tail changes.
  - *Comparison with the machine's own Bells.* Compare with the machine's own Bell orbit started from the short tape `1 39 | y`, i.e. with the inner block as main block:
    - **When it matches.** In 43 of 72 cases (x = 300 … 371) the new prefix is *exactly* the tape of that inner orbit after k inner Bells, for some y = x − δ (δ = 0 … 7) and k = 1 … 8. In all 43 cases, k is the first inner Bell that ends with a tail `1 0`, i.e. the first inner C Bell.
    - **What this means.** Inside one Bell of the outer level, the inner block x runs through the same Bell dynamics as the whole machine. That inner run stops at the first C Bell.
    - **What is not explained.** The remaining 29 cases are not explained by this simple rule; they probably arise where the inner block grows into the main block.
  - *Consequence.*
    - **Why the table cannot close.** The nesting is (at least largely) a copy of the top level. This explains the growth by about (4/3)⁴ per step in the deep families (1795 → 5683 → 17,971), and why no finite table in (n, x) exists.
    - **Halting.** The HALT entries of the top level (`1 2`, `48 64`, `48 109`) are blocked by the residue condition mod 3. If the inner level were an exact copy, the same obstruction would hold there, and by induction over the levels HALT would never occur.
    - **What a proof would need.** A recursive description of the machine whose inner levels are copies of the top level, plus an exact account of the deviations in the remaining cases. With that, the mod-3 argument could be carried through all levels.

- **The deviations: the inner run is coupled to the main block (26 Oct 2026).** Tool: `trace.py`, which prints every clean tape (only single 0s between blocks) at which the head is in state A.
  - *Examples.*

    | start | intermediate tapes during one outer Bell | result |
    |---|---|---|
    | `1 39 301 \| 1806` (matches) | `1 39 301 \| 1807 1`, then `73 363 2 \| 1712`, `73 363 6 \| 1709 1`, … | `73 363 \| …` |
    | `1 39 300 \| 1800` (deviates) | `1 39 300 \| 1801 1`, `1 440 \| 1702`, `1 768 \| 1381 1`, `1026 \| 1126`, `1369 2 \| 782 1`, `1369 6 \| 779`, … | `1369 \| 1047 1` |
    | `1 39 302 \| 1812` (deviates) | `1 39 302 \| 1813 1`, `562 \| 1597`, `1 751 2 \| 1406 1`, `1 751 6 \| 1403`, … | `1 751 \| 1879 1` |

    The last phase of each run is a small counter that grows by 4 per step while the main block loses 3 cells (`2, 6, 10, …`).
  - *What the examples show.*
    - **Inner Bells.** The inner block runs through several inner Bells: 300 → 440 → 768 → 1026 → 1369, each about ×4/3 with residue-dependent constants. It takes the cells for this from the main block (1800 → 1702 → 1381 → 1126 → 782).
    - **End of the run.** When the inner run stops (at a state with a tail), the counter phase rebuilds the rest of the main block.
  - *Why the free orbit does not fit.* The inner Bells are **not** those of the free orbit from `1 39 | x`. From 302 the free orbit gives `1 446`, `600`, `1 803`; the coupled run gives `562`, `1 751`. The shapes are similar, but the numbers are smaller, because the inner block grows into the main block instead of into blank tape. In the 43 matching cases the run stops after one inner Bell, before the coupling matters.
  - *Next step.* A table of the **coupled** inner Bells: from a clean tape `Q x | n [1]` to the next one, as a function of the prefix Q, x mod 6 and n mod 6, presumably again with linear maps. The nesting would then be "the same kind of table one level down". The mod-3 obstruction would have to be checked for this table; if it holds there too, that is the induction step for a proof.

- **Towards a non-halting proof (26 Oct 2026).** Tools: `fwin.c`, `snaps2.c`, `irr2.py` in `scan/m31/`.
  - *Local HALT condition.* F is entered only from A on a 1, and A only from C on a 1, both moving right. So the machine halts exactly when **state C reads a 1 that is followed by two more 1s** (C → A → F → `---`).
    - In 3·10⁹ steps F is entered 88,860 times, and every time it reads 0.
    - C reads a 1 about 5·10⁸ times, nearly always at the end of a 1-block (`…11111[1]00100…`).
    - A proof has to show that the pattern "C before `111`" never occurs.
  - *General deciders.* No proof found:
    - MITM-WFAR (Iijil1/MITMWFAR) with up to 13 non-dead transitions (also with memory 1);
    - MITM-DFA with 5 states per side.

    The Rust FAR decider of bbchallenge could not be built here (no access to the crate registry); it could be run with larger automata on another computer.
  - *The machine as a list-of-counters machine.* Record every clean tape at which the head is in state A on a 0. In 5·10¹⁰ steps there are 341,683 such tapes (`snaps2.c`). Between two consecutive ones the machine almost always applies **one rule**: at the gap where the head is, the left block grows by 4 and the right block shrinks by 3, i.e. (x, y) → (x + 4, y − 3); a single trailing `1` comes and goes in between.

    Only **113** transitions do something else (`irregular_transitions_5e10.txt`). They happen when the right block is used up (y < 3) and depend on y, on the tail and on the small neighbouring blocks, e.g.:
    - `N 2` → head one gap to the left, `N+7`;
    - `1 N` → `10 N−6 1`;
    - `10 N 1` → `1 39 2 N−29`;
    - `1 39 N 1` → `54 N−12`;
    - `54 N` → `73 2 N−20 1`.

    The prefix values 39, 54, 73, 138, … are created by these end rules.
  - *Plan for a proof.*
    1. Write down the end rules generally, with the small blocks as parameters. In 113 transitions there are 84 different patterns (not yet saturated), so the rules still have to be written in general form.
    2. Show that the conversion rule and the end rules describe the machine completely.
    3. Show that no end rule, in any reachable context, puts C in front of `111`. The mod-3 obstruction found above should be the core of this argument.

- **End rules (26 Oct 2026).** Tools: `mstep.c`, `endrules.py`; results in `endrules.txt` in `scan/m31/`.
  - *`mstep`.* It performs one macro step (from one clean tape to the next) of the real TM from any block list and head gap. It reproduces the first 3000 macro steps of the orbit exactly.
  - *End rules.* For each irregular transition of the orbit with one large block, the large block was replaced by N = 3000 + r and 3600 + r (r = 0 … 5), and the result written in terms of N. All these end rules are **linear in N and depend only on N mod 3**. In the notation `a | N` the head is at the gap between a small block a and the large block N:

    | N mod 3 | what happens | examples |
    |---|---|---|
    | 0 or 2 | an ordinary conversion step (the left block grows by 4, N shrinks by 3), or the end of the conversion | `a N` → `a+4 N−3`, `N 2` → `N+7` |
    | **1** | the **small left block is rebuilt**, in a jump much larger than 4 | `1 N` → `10 N−6`, `10 N 1` → `1 39 2 N−29`, `54 N` → `73 2 N−20`, `73 N` → `138 2 N−65`, `138 N 2 1` → `185 N−45`, `81 N 1 1` → `109 2 N−26`, `77 N 2 1` → `1 176 2 N−95` |

    The sequence of prefix values 10 → 1 39, 54 → 73 → 138 → 185 → 1 432 … is therefore driven by the residue N ≡ 1 (mod 3) of the main block. For `185 N 1 1` with N ≡ 1 the result is no longer linear: from there on the inner block runs through its own process (the coupled nesting described above).
  - *Coupled transitions.* 42 of the 113 orbit transitions involve two large blocks: the nesting. Their outcome depends on the relative size of the blocks, as in no. 10.
  - *Why a simple finite abstraction fails.* A first abstract search (`absbfs.py`: blocks above a bound S are abstracted to their residue mod 6) fails for the same reason: with independent large values the nested block can grow into the main block, and the result changes.
  - *Assessment.* The machine is a list-of-counters machine with:
    - the conversion rule;
    - end rules that depend only on N mod 3, as long as one block is large;
    - a recursive part, where a small block reaches the size at which it is itself processed like a main block.

    A non-halting proof needs a recursive invariant over these levels, for example "in every reachable configuration of every level, the block a and the residue N mod 3 never meet as in the halting entries `1 2`, `48 64`, `48 109`". This is a substantial piece of work, comparable to the analyses of the known cryptids.

- **Conclusion (16 Nov 2026, Fable 5.2).** Tools: `mb.c`, `absfix.py`, `resize.py` in `scan/m31/`; they use the clean tapes of the real orbit (`snaps2 3000000000 > snaps.txt`, 83,022 tapes) and run exact macro steps of the real TM. Three spot checks, not a systematic study.
  - *For a proof.*
    - **Residues close when the blocks are large.** Each block is reduced to "exact value below 4, otherwise residue mod 3", together with the head position. With all large blocks really large and chosen independently, the set of classes closes at 209 classes without a HALT (6 tapes per class, a light sample).
    - **The macro steps are simple:** nearly always the rule (x + 4, y − 3), otherwise a local end rule. The nested runs arise from many macro steps, so each rule could be proved on its own.
  - *Against a proof.*
    - **With small blocks the set does not close.** If block sizes just above the bound are allowed too, the set keeps growing (more than 3,900 classes after 27 rounds) and contains halting classes. Small and large blocks are coupled in the real orbit, and the abstraction loses this coupling.
    - **Real tapes with new sizes.** Every large block of a real tape was replaced by a random size with the same residue. With the same residue mod 12, 1 of 3,000 tapes halts; with the same residue mod 3, 6 of 3,000.
    - **The halting cases** are for example `1 71 35 1`, `1 44 5 1` and `39 52 1`, head at the right end. In the first two the main block is smaller than the prefix block before it.
    - **A thin set.** Among all tapes `1 x y 1` with x, y from 4 to 109 (head at the right end) 47 of 11,236 halt, 85 % of them with y < x.
  - *Assessment.* The same pattern as in no. [73](#73): the residues give a clean finite structure, but inside it there are halting configurations that are excluded only by the size relations of the blocks. A proof would have to show that these relations never occur in the real orbit, presumably a statement about the residues mod 3 of the 4/3 map, of the Collatz kind. **Not hopeless, but the chances are rather small** (my estimate: about two to one against). What speaks for the machine: no HALT in 1.9·10⁶ Bells from random starts (24 Oct 2026).
  - *Not done.* The decisive test would be an exact model of the macro steps with block sizes as numbers, and with it all reachable configurations over all residue sequences, as for no. 73. This was not pursued.

<img src="diagrams/m31_bell_types.png" alt="Bell types of no. 31" width="700">

*Steps 0–214,000, time downward, 160 steps per row; Bell number, type and prefix P at the left (green C, blue B, red A).*

<img src="diagrams/1RB1RF_1RC0LD_1LB1RA_1RE1LE_0RC0LB_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="32"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [32](#t32). `1RB1LB_0RC0LD_1LD1RE_1RC0LA_1RD1RF_0RD---` (class B)

<details><summary>show / hide</summary>

- **Same table as nos. [26](#26), [31](#31), other start state (13 Nov 2026).** No. 32 is no. 26 (mirrored) started in state D; no. 31 started in state D. 31 and 32 very probably equivalent (one-cell difference); 26 runs differently. Overview: *Related machines among the candidates* at the top.

- scan: 23 levels, 40 phases, mean factor 1.33 (sd 0.17); level starts: 130 174 233 288 315 390 420 525 696 945 1257 1323 2919 3966
- level analysis: Bell type `RD` with left part `11 01`, 10 levels; n: 10 18 34 42 78 86 166 283 1690 5294; ratios: 1.800 1.889 1.235 1.857 1.103 1.930 1.705 5.972 3.133; 3 different tails
- verdict: 3 different tails, but the growth ratio varies
- diagram: 14,294 steps, tape width 141 cells

- **examined (24 Oct 2026):** the same dynamics as no. 31. The Bell values agree to within a few units (108114 / 108109, 144157 / 144152, …), so these are very probably equivalent machines. `accsim` with K = 3 gives the same picture: 10³⁵ steps in about 77,000 real operations, no HALT.

<img src="diagrams/1RB1LB_0RC0LD_1LD1RE_1RC0LA_1RD1RF_0RD---.png" alt="space-time diagram" height="350">

</details>

<a id="33"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [33](#t33). `1RB1LA_1LC0RE_1LF1LD_0RB0LA_1RC1RE_---0LD` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB1LA 1LC0RE 1LF1LD 0RB0LA 1RC1RE ---0LD - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LA_1LC0RE_1LF1LD_0RB0LA_1RC1RE_---0LD)
- **BusyBeaverWiki article:** [Space Needle](https://wiki.bbchallenge.org/wiki/Space_Needle); on the [Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids) page: cryptid "Space Needle"

- scan: 9 levels, 407 phases, mean factor 1.69 (sd 0.17); level starts: 12 20 36 56 96 146 311 371 778
- level analysis: Bell type `LD` with left part `01`, 8 levels; n: 5 9 16 40 100 250 625 1094; ratios: 1.800 1.778 2.500 2.500 2.500 2.500 1.750; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 18,026,802 steps, tape width 1001 cells

<img src="diagrams/1RB1LA_1LC0RE_1LF1LD_0RB0LA_1RC1RE_---0LD.png" alt="space-time diagram" height="350">

</details>

<a id="34"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [34](#t34). `1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD` (class B)

<details><summary>show / hide</summary>

- Wiki: [1RB1RC 1LC1LC 1RE0LD 1LB1RF ---1RA 0RD1RD - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD)
- **Same event map as no. [50](#50) (22 Nov 2026, `m34/`).** Renamed (A→D, B→A, C→B, D→E, E→C, F→F) and mirrored, no. 34 is `1RB1RB_1LC0RE_---1LD_1LA1LB_1RA1LF_0LE1LE`, started in state D (`m34/rel34.py`). It differs from no. 50 (`1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE`) only in D0 (34: `1LA`, 50: `0RA`).
  - With X(a, c) as in no. 50 (state E on a new leftmost cell, then `00 1^a 0 1^c`, renamed and mirrored machine), synthetic starts give **exactly the map of no. 50** (`m50/fast50.py`): all 1,600 starts a, c < 40 agree for a ≥ 3, c ≥ 1, and all 768 starts a < 120, |c − a| ≤ 6, including all HALT cases c − a ∈ {−2, −1, 0, 1} (`m34/syn34.c`, `m34/fit34.py`). The only differences: c = 0 (34: X(a, 0) → X(a − 4, 9), 50: X(a − 2, 6)) and a ∈ {0, 2} (34 halts). c = 0 never occurs, because every rule gives c' ≥ 3, and a stays odd as in no. 50.
  - The real run (`m34/lev34.c`, 3·10⁹ steps) starts at X(1, 5) → X(3, 6) → X(1, 15) → X(13, 6) → X(5, 24) → X(17, 21) → X(3, 54) → X(49, 15) → X(31, 51) → X(19, 96) → …; the map reproduces all 35 transitions. No. 50 starts at X(1, 3) → X(1, 6) → X(3, 9) → …; the first 20,000 events of the two orbits have no common pair.
  - **Run** (`m34/fast34.py`): 2,000,000 events without HALT (the numbers then have about 184,600 digits). Heuristic chance about 4/max(a, c) per event; after max(a, c) > 10⁵ about 1.7·10⁻⁴ in total. **Cryptid** like no. 50: one map, two different orbits; a proof for one would very probably work for the other.
- **BusyBeaverWiki article:** [1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD](https://wiki.bbchallenge.org/wiki/1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD)

- scan: 13 levels, 29 phases, mean factor 1.34 (sd 0.18); level starts: 13 16 18 28 46 60 72 150 182 234 258 316 452
- level analysis: Bell type `RD`, 5 levels; n: 5 6 9 15 54; ratios: 1.200 1.500 1.667 3.600; 3 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 948,717 steps, tape width 1001 cells

<img src="diagrams/1RB1RC_1LC1LC_1RE0LD_1LB1RF_---1RA_0RD1RD.png" alt="space-time diagram" height="350">

</details>

<a id="35"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [35](#t35). `1RB---_0RC0LD_1LB1RC_0LE0LF_1RD1LE_1RF1RA` (class B)

<details><summary>show / hide</summary>

- scan: 16 levels, 128 phases, mean factor 1.25 (sd 0.18); level starts: 43 47 53 61 91 114 125 137 159 187 217 229 277 592
- level analysis: Bell type `RC`, 8 levels; n: 7 9 14 19 24 100 374 644; ratios: 1.286 1.556 1.357 1.263 4.167 3.740 1.722; 4 different tails
- verdict: 4 different tails, but the growth ratio varies
- diagram: 6,352 steps, tape width 55 cells

- **examined briefly (24 Oct 2026):** register system with blocks like `11^4·10⁵ 01 11^2.8·10⁵`. `accsim` with 10⁹ real operations reaches **5·10¹⁶ steps**: no HALT.
- **Detailed analysis and fast simulator (7 Nov 2026).** Holdout Guide: "Halts if and only if it reaches one of three critical pairs", simulated 2.7·10¹⁹ there.
  - **Simulator** `scan/m35/sim35.c`. The tape is a linked list of runs. Two moves are done in one jump: the chain steps over 1-blocks (state C to the right, state E to the left), and the inner loop. The inner loop is: in state A on a single 0 between 1^X and 1^Y 00 1^Z, one round is (X, Y, Z) → (X+2, Y−3, Z+1) in 2Y + 16 steps (checked with `scan/m35/round35.py`; valid for Y ≥ 4). The step counts are exact (128-bit). The left records agree with the direct simulation up to 3·10⁷ steps. Speed: 10¹⁸ steps in 2 s, 10¹⁹ in 7 s, **10²² steps in a few minutes: no HALT** (26,270,859 left records in state E). Thomas Reus ran it to **10²⁴ steps (about 160 s): no HALT** (121,904,631 left records; at the end T = 3.6·10⁸ ones). After 10²² the small first counters show only the known even patterns (12 → 8 → 6 → 4 with b = 1), with no odd small a and no inner counter 1. Options: a start configuration (`"a|b c d"`), the tape at HALT, and `NEARMISS=1` (print every record with a small first or inner counter).
  - **Structure.** At its left records (state E) the tape is a list of counters `a | b c d …`: blocks of ones separated by single 0s, with `00` after the first.
    - *Left phase:* a ≡ 0 (mod 3): a → 2a/3, a new counter 1 is put in front, and the old first counter grows by a/3 − 1. a ≡ 2: a → (2a+2)/3, b → b + (a+1)/3. a ≡ 1: the right phase starts, which processes the whole list (with the inner loop above) and returns with a new first counter a₀.
    - *HALT* (state A reading 1) at the start of a right phase only for small values: a ∈ {1, 10} with b = 1, or a + 3b = 13 ((1,4), (4,3), (7,2), (10,1)); and also when a counter 1 stands inside the list. With b = 1 and an arbitrary list behind it, exactly a = 1 and a = 10 halt (tested with random large counters).
  - **Why these values are (almost) never reached.** Both left-phase maps give **even** results: 2a/3 = 2·(a/3) and (2a+2)/3 = 2·(a+1)/3. After the first step of a left phase, a is therefore always even. In the run, every first counter a ≤ 60 seen after 10⁹ steps is even, and with b = 1 always a ≡ 4 (mod 12). Hence:
    - a = 1 is impossible;
    - a = 10 with b = 1 would need the previous a = 15, which is odd;
    - (4,3) and (7,2) need b = 2 or 3, which needs an odd previous a;
    - an inner counter 1 needs a = 3.
    All halting routes therefore need a small *odd* value, and only the right phase can deliver one directly, as its output a₀.
  - **Halting probability.** Measured over the 876,000 right phases up to 10¹⁹ steps (T = total number of ones, T ≈ 9·K after K right phases): P(a₀/T < x) ≈ 0.86·x³ for 0.01 ≤ x ≤ 0.5 (power law with exponent 3). Extrapolated to a₀ ≲ 15, the chance per right phase is about 0.86·(15/T)³. Summed over all later right phases (T ≈ 9K) this gives **P(HALT after step S) ≈ 2/K(S)² ∝ S^(−2/3)**: about 3·10⁻¹² after 10¹⁹ steps, about 3·10⁻¹⁴ after 10²² steps and about 10⁻¹⁵ after 10²⁴ steps. This is a heuristic: the cubic tail has to be extrapolated over five orders of magnitude, and the rarer halting routes (small b, inner 1) are bounded by the same small-a₀ condition. Unlike nos. 10 and 51 (halting chance ∝ 1/T per cycle, so it halts with probability 1), the chance here falls like 1/T³ and the sum converges: **the machine is very likely never to halt**. The guide's "lottery" label refers to the same critical pairs.

<img src="diagrams/1RB---_0RC0LD_1LB1RC_0LE0LF_1RD1LE_1RF1RA.png" alt="space-time diagram" height="350">

</details>

<a id="36"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [36](#t36). `1RB1LC_1LC0RD_0LE1LA_---1RA_1RF0LA_0RF0RB` (class B)

<details><summary>show / hide</summary>

- **Note:** nos. [27](#27), [29](#29) and [36](#36) have very similar analyses so far (same sweep rule (a, b) → (a − 2, b + 3), level configuration `0 1^N 00 1^t`, t always a multiple of 3, HALT only for t = 0 or t not divisible by 3).

- scan: 7 levels, 12 phases, mean factor 1.56 (sd 0.19); level starts: 51 83 134 149 230 485 734
- level analysis: Bell type `RA` with left part `11 01`, 10 levels; n: 87 138 234 738 1122 1698 2568 4626 6951 10434; ratios: 1.586 1.696 3.154 1.520 1.513 1.512 1.801 1.503 1.501; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 3,193,486 steps, tape width 1001 cells

<img src="diagrams/1RB1LC_1LC0RD_0LE1LA_---1RA_1RF0LA_0RF0RB.png" alt="space-time diagram" height="350">

- **Analysis (17 Nov 2026, `scan/m27/`). Same type as [27](#27) and [29](#29).** The first three states agree with no. 27 (`1RB1LC_1LC0RD_0LE1LA`); only the exit part (states D, E, F) differs. The guide gives the same description for all three ("A 3/2 map (a,b) to (a-2,b+3) with a complete event model").
  - **Level configuration:** state C on a new leftmost cell, then `0 1^N 00 1^t`. A run from this synthetic tape (`syn.c`) reproduces the real run exactly (e.g. (45495, 9) → (68235, 18) after 10,119,614,059 steps, as in the real run). 27 such levels up to 2·10¹⁰ steps (`real36.txt`, N up to 76,773). In between, the tape sometimes is a single block (`A 000 1^n`, n = 20208, 30327, 45498: factor about 3/2).
  - Inside a level the sweep rule (a, b) → (a − 2, b + 3) runs, as in no. 27.
  - **Level map** (`fit.py`, N = 300…335): N even: exactly (N, t) → (N − 7, t + 9). N odd: depends on more than N mod 6 (inner chain of sweep phases).
  - **t is always a multiple of 3** (real levels: t = 6, 9, 15, 18, 24, 27). At all left-edge events in state A (`blkall.c`, 2·10¹⁰ steps) the last block is a multiple of 3; the first block followed by `00` is always even (`par.c`, synthetic starts N = 301…306).
  - **HALT search** (`hs.py`, N ≤ 159, t ≤ 63): HALT for N > 3 only at (15,0), (4,1), (7,1), (6,2), (7,2), (15,11): always t = 0 or t not a multiple of 3. With N > 3 and t a positive multiple of 3 no HALT.
  - **Conclusion:** as for 27 and 29: very probably never halts, because t stays a positive multiple of 3. A proof needs an exact event model; the simple residue abstraction tried for no. 27 is not enough.

</details>

<a id="37"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [37](#t37). `1RB1RF_1RC0RB_0RD1LF_1LE1RE_1LA---_1RA0LC` (class B)

<details><summary>show / hide</summary>

- **Same table as no. [11](#11), other start state (13 Nov 2026).** No. 37 is no. 11 (mirrored) started in state C. The two are equivalent. Overview: *Related machines among the candidates* at the top.
- **Equivalent to no. 11** (checked 29 Oct 2026, observation by post-apocalyptic sphere on Discord; `scan/iso_11_37.py`).
  - **Same transition table.** This machine is no. 11 **mirrored**, with the states renamed (no. 11 → here: A→D, B→E, C→A, D→B, E→C, F→F). All 12 transitions agree under this map, with left and right swapped. Only the start state differs: this machine starts in A, which corresponds to C of no. 11.
  - **Same configuration.** After 8,277,490 steps of no. 11 and 7,454,917 steps of no. 37 the tapes are identical up to mirroring: 1674 cells, the head at the same position, state D in no. 11 and B here (B = image of D).
  - **Conclusion.** From these steps on, the two runs correspond step by step, and neither machine halted before. So **this machine halts if and only if no. 11 halts**.

- **Holdout status:** no. 37 is in the BB(6) holdout list (608 machines, 30 Oct 2026) as the representative of both; no. 11 was removed because of the equivalence.

- scan: 20 levels, 66 phases, mean factor 1.26 (sd 0.19); level starts: 98 127 160 216 251 276 323 344 375 565 620 675 799 853
- level analysis: Bell type `RF` with left part `11 01 11 03`, 3 levels; n: 21 51 403; ratios: 2.429 7.902; 1 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 175,420 steps, tape width 403 cells

<img src="diagrams/1RB1RF_1RC0RB_0RD1LF_1LE1RE_1LA---_1RA0LC.png" alt="space-time diagram" height="350">

**Results obtained on the equivalent run of no. 11** (formerly listed under no. 11; the tape is mirrored there, so left and right are swapped compared with this machine):
- scan of no. 11: 20 levels, 95 phases, mean factor 1.21 (sd 0.10); level starts: 83 107 129 157 171 196 242 274 345 420 620 684 745 799
- level analysis of no. 11: Bell type `LC` with left part `01`, 16 levels; n: 5 12 18 48 96 110 200 232 376 478 702 794 968 1512 1832 3912; ratios: 1.146 1.818 1.160 1.621 1.271 1.469 1.131 1.219 1.562 1.212 2.135; 13 different tails. In that orientation a clear Bell type appears, which this run does not show.
- **examined (24 Oct 2026): multi-register system.**
  - **Bell starts:** in the orientation of no. 11 the tape is `(10)^m (01)^n 0`, head on the right, state F. In between there are 3–4 large blocks, e.g. `11^a 01^b 00 10^c`.
  - **Simulation:** `accsim` (2·10¹⁰ real operations) reaches **10²² steps**, with blocks of about 3·10⁸: no HALT.
  - **Halting rate:** perturbed real starts gave 1 HALT in 120 runs over a growth factor of 10, right at the start, so the rate is at most about 0.1 % per Bell.
  - Because the runs coincide, all of this holds for this machine as well.

</details>

<a id="38"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [38](#t38). `1RB0RE_1LC0RA_0LD0LB_1RE0LB_1RF---_0RB0RC` (class C)

<details><summary>show / hide</summary>

- scan: 10 levels, 18 phases, mean factor 1.55 (sd 0.20); level starts: 8 14 20 28 54 60 78 154 203 404
- level analysis: Bell type `RA`, 7 levels; n: 4 14 20 54 60 154 404; ratios: 3.500 1.429 2.700 1.111 2.567 2.623; 4 different tails
- verdict: 4 different tails, but the growth ratio varies
- diagram: 279,320 steps, tape width 1001 cells

- **examined briefly (24 Oct 2026):** the tape becomes a growing **list of blocks**, `11^192 10^15 01 11^2 01^3 00 11^233 10^17 …`, i.e. a nested counter structure of type G (not closed). `accsim` reaches **4·10³³ steps** with only 892 jumps: no HALT.

<img src="diagrams/1RB0RE_1LC0RA_0LD0LB_1RE0LB_1RF---_0RB0RC.png" alt="space-time diagram" height="350">

- **Analysis (17 Nov 2026, `scan/m38/`), started from the observation that the thin vertical lines in the diagram are never crossed.**
  - **Events** (`ev38.c`, real run up to 1.45·10¹¹ steps, `ev38.txt`): state E on a 0 with a 1 to its left, followed by `(10)^j X (10)^⌊j/2⌋ 1` and blank, with X = `1100` or `0100`. (The filling sweep afterwards produces such a configuration every 4 steps; only its first one is counted.) Sequence of (position, j, X): (406, 99, 1100), (410, 248, 0100), (920, 121, 1100), (924, 303, 1100), (924, 760, 0100), (2458, 377, 1100), (2462, 943, 1100), (2462, 2360, 0100), (7196, 1177, 1100), (7200, 2943, 1100), (7200, 7360, 0100), (21934, 3677, 1100), (21938, 9193, 1100), (21938, 22985, 1100), (21940, 57464, 0100), (136882, 28729, 1100), (136886, 71823, 1100), (136886, 179560, 0100).
  - **X = `0100` ends a level:** (p, j) → (p + 2j + 14, j/2 − 3, `1100`) in all cases except the first (206 → 99). **X = `1100`:** j → about 5j/2 (exactly (5j + 1)/2, (5j + 3)/2 or (5j + 5)/2), position +0 … +4, and either `1100` again or `0100`. So this is a Bell with factor 5/2 inside a level and 1/2 at the level end.
  - **The lines** are frozen islands of the form `1^B (10)^e 0 1^c 0 1 0 1 0 0 1` just left of the event position (`snap.c`), e.g. `0(10)^16 0(1)^7 010100` in the final tape. Inside a level every `1100` event lets the head go exactly 4 cells further left into the large block 1^B (minimum positions 21893, 21889, 21885 in the level at 21934; `appr.c`); this turns two more `11` into `1010` (e grows by 2, c by 2). After the `0100` event the head never comes back left of the old event position (minimum position of the next level = 21940, 136841, …).
  - **Why the lines are not crossed (so far only an argument, no proof):** to get left of a line, the head would have to erode the whole block 1^B, 4 cells per `1100` event. B is about twice the previous j (e.g. 1491, 4694, …), but a level has only 1–3 `1100` events in the real run. A proof needs a bound on the number of consecutive `1100` events in a level.
  - **Event map with the island (assuming, as observed, that old lines are never crossed; `syn38c.c`, `fit38.py`, `chain.py`).** The left context of an event is `1^B` followed by an island I_k; a synthetic tape `1^B I_k [E0] (10)^j X (10)^⌊j/2⌋ 1` reproduces the real run exactly (e.g. 121 → 303 after 326,228 steps, 3677 → 9193 after 292,657,876 steps, as in the real run). With I_0 = `(01)^10 00 111 (01)^2 001 1`:
    - **X = `0100` (end of a level):** j → j/2 − 3 (j even) or (j − 7)/2 (j odd); the event moves 2j + 14 to the right; the new island is again I_0 (with a new, larger block 1^B in front).
    - **X = `1100`:** j → (5j + δ_k + [j even])/2, island I_k → I_(k+1), position + 4, 0, 2, 2, … The next X depends only on j mod 4: for I_0, I_1 `1100` iff j ≡ 0, 1 (mod 4), for I_2, I_3 iff j ≡ 2, 3 (mod 4). δ_0 = 1, δ_1 = 5, δ_2 = δ_3 = 3.
    - **Islands** for consecutive `1100` events: I_1 = `(01)^14 00 1^5 (01)^3 001`, I_2 = `(01)^16 00 1^7 (01)^2 001`, I_3 = `(01)^18 00 1^7 (01)^3 001`, I_4 = `(01)^20 00 1^9 (01)^3 001`, … up to I_39 = `(01)^48 00 1^19 (01)^7 001`. The island is itself a slowly growing counter; each `1100` event takes about 2 more cells from 1^B.
  - **Levels and bells (diagram `m38/levels38.png`, steps 0 … 500,000):** each event starts a new bell. Blue lines: X = `1100`, the next bell starts at the same place with j × 5/2. Red lines: X = `0100`, end of the level; the next level starts 2j + 14 cells further right. A level has a variable number of bells (real run: 5, 2, 3, 3, 3, 4, 3). The bell number k inside the level decides δ_k and the continuation rule (`delta.py`, bells 1 … 30): δ = 1, 5, 3, 3, 5, 7, 3, 5, 3, 5, 7, 5, 3, 5, 3, 5, …; continue iff j mod 4 ∈ {0,1} for bells 1, 2, 6, 9, 11, 13, 15, 17, 20, 25, otherwise iff j mod 4 ∈ {2,3}. So every bell continues the level with chance 1/2, and the number of bells depends on the last binary digits of the start value of the level.
  - **HALT condition** (`hx.c`, `hal1100.py`): at a level end (X = `0100`) the machine halts shortly after the jump exactly if j = 20·2ⁿ − 6 or 20·2ⁿ − 5 (14, 15, 34, 35, 74, 75, …, 1274, 1275, 2554 checked; only 3, 5, 6 besides, for j < 700). Equivalently: the next level would start with j = 10·2ⁿ − 6. The HALT values found inside a level (X = `1100`, e.g. j = 2ᵏ − 3 = 5, 13, 29, …, 509 at bells 3, 4, 5, 7, 8, and 11, 49, 80, 100, 203) all reach such a level end after one or more further bells (e.g. bell 4, j = 509 → level end 1274 = 20·64 − 6). So there is only one HALT condition, at the level end. The real level ends (206, 248, 760, 2360, 7360, 57464, 179560) are not of this form.
  - **Fast simulator** (`fast38.py`): j, the bell number and the rules above reproduce the real run exactly (121, 303, 760 | 377, 943, 2360 | 1177, 2943, 7360 | 3677, 9193, 22985, 57464 | 28729, 71823, 179560) and run 20,000 levels in a second (j then has 1924 digits): no HALT; bells per level 1: 9905, 2: 5110, 3: 2498, 4: 1289, … , 15: 1 (each further bell with chance 1/2). Caveat: δ and the rule for bells beyond 4 were measured on one path of islands; that the island depends only on the bell number was checked for bells 1 … 4.
  - **Estimate of the halting chance (heuristic, 17 Nov 2026):** between J and 2J there are only two halting values (20·2ⁿ − 6 and 20·2ⁿ − 5). If a level end of size J lands "at random", it hits one of them with chance about 2/J, while j grows by about a factor 1.25 per level (20,000 levels: 1924 digits). With the fast simulator: level end 760: 2.6·10⁻³, 2360: 8.5·10⁻⁴, 7360: 2.7·10⁻⁴, 57464: 3.5·10⁻⁵, 179560 (last real one): 1.1·10⁻⁵, 561110: 3.6·10⁻⁶, … The sum over all levels from the start is about 0.4 %; after the last real level end (179560) only about 2·10⁻⁵ for the whole infinite future. So there is no number of levels after which HALT is reached with chance 1/2; as for no. 73, the run very probably never halts. This is a heuristic, not a proof (j does not behave randomly).

</details>

<a id="39"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [39](#t39). `1RB1LC_1LC0RF_0LF1LD_0LE---_1RF1LC_1LE0RA` (class C)

<details><summary>show / hide</summary>

- **Same table as nos. [19](#19), [20](#20), other start state (13 Nov 2026).** No. 39 is no. 19 (mirrored) started in state C; no. 20 started in state D. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 21 levels, 54 phases, mean factor 1.36 (sd 0.21); level starts: 156 198 237 306 358 468 541 713 814 1074 1225 1623 2444 3677
- level analysis: Bell type `LC` with left part `01`, 11 levels; n: 4 10 88 136 208 316 478 1084 1633 5530 12457; ratios: 2.500 8.800 1.545 1.529 1.519 1.513 2.268 1.506 3.386 2.253; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 10,129 steps, tape width 136 cells

<img src="diagrams/1RB1LC_1LC0RF_0LF1LD_0LE---_1RF1LC_1LE0RA.png" alt="space-time diagram" height="350">

### No. 39: detailed analysis (2 Nov 2026)

**Bell start** (from Bell 3,923 on): head on the blank cell at the left end, state C:

    [0]  P  1^N  T            P = "" (type A) or "10" (type B),  T = tail

- **T = tail:** empty, or `011`, or a list of further blocks `0 1^m1 0 1^m2 … 011`.
- **What a Bell does:** each pair of passes turns the left end of the block 1^N into `(011)^k`. The block loses 4 ones per pair of passes, k grows by 2. At the right end the whole `(011)^k` is turned into ones again, and the next Bell begins with a block of about 1.5·N ones.
- **Tape width:** w' = (3w + c)/2 with a small c.

**Exact Bell map without tail counters** (checked with `m39/step.c`, `m39/table.py`; N' = (3N + d)/2):

| P, T | N ≡ 0 (mod 4) | N ≡ 1 | N ≡ 2 | N ≡ 3 |
|---|---|---|---|---|
| "", – | P' = "", T' = –, d = 8 | "10", `011`, 1 | "10", –, 4 | "", `011`, 5 |
| "10", – | "", –, 14 | "10", `011`, 7 | "10", –, 10 | "", `011`, 11 |
| "", `011` | "", –, 14 | "", `0 1^8 011`, −1 | "10", –, 10 | "10", `0 1^8 011`, −5 |
| "10", `011` | "", –, 20 | "", `0 1^8 011`, 5 | "10", –, 16 | "10", `0 1^8 011`, 1 |

Example: N = 88 → 136 → 208 → 316 → 478 (d = 8, N ≡ 0 or 2); 478 ≡ 2 → P' = "10", N' = (1434 + 4)/2 = 719; 719 ≡ 3 → (2157 + 11)/2 = 1084 with T' = `011`, and so on.

**Tail counters.** A tail `0 1^m 011` is a second counter.
- **N ≡ 0, 2 (mod 4):** it is absorbed into the main block.
- **N ≡ 1, 3:** it survives and is transformed, m → m'. The transformation is irregular: m = 8 → 26 → 359 → … (tested with N large: m = 2 → 35, 11 → 89, 14 → 62, 20 → 53, 26 → 359, 35 → 1088). Sometimes it splits into two blocks.
- **Structure:** the machine is a list of counters (similar to nos. 31 and 95). The main block grows by about 1.5 per Bell; a surviving tail counter grows by about 3.4.

**Order of the Bell types** (letter = prefix; digit = tail: 0 none, 1 only `011`, 2 or 3 = number of blocks including `011`), first 128 Bells from N = 88:

    A0 A0 A0 A0 A0 B0 A1 A0 B1 B0 A1 B0 A0 B1 B0 B1 B2 A2 B2 B2
    A0 B1 B0 A1 B0 B0 B0 B0 A0 A1 B2 A0 B1 A0 B0 A1 A0 B1 B0 A1
    A0 B1 A0 B0 B1 A2 A0 A0 B0 B1 B2 A2 A2 A2 A0 B0 B1 A2 A0 B0
    A1 B0 B0 B0 B0 A0 A1 A2 B2 B2 A2 A2 B0 A1 A0 A1 A2 B2 B2 B2
    A0 A1 B2 A0 A1 A2 B2 A2 B2 B2 A0 A1 A2 A2 B0 B1 A2 A0 A0 B0
    B1 A2 A0 B0 B1 A2 B0 A1 B0 B0 B0 B0 A0 B1 B0 A1 A0 A1 A2 B2
    B2 A2 B2 B2 A2 A2 A2 B3

- **Frequencies:** A0 28, A1 16, A2 22, B0 29, B1 14, B2 18, B3 1 (the last one: three blocks at Bell 128).
- **No fixed period**, because the types depend on N mod 4 and on the tail.
- **Counters live longer later on:** at Bells 121–127 a tail counter survives seven Bells in a row (m = 359, 1232, 2780, 6263, 21158, 71423, 241073). With N ≈ 1.5·10²⁴ it is still tiny compared with N.

<p align="center"><img src="diagrams/m39_bells.png" alt="no. 39: main block and tail counters" width="740"></p>

**When does the tail go up, vanish or restart?** All 127 transitions of the first 128 Bells follow one rule. What matters is the parity of N and, when the tail is absorbed, the parity of m:
- **N odd (N ≡ 1, 3 mod 4): one level up.** Empty tail → `011` → `0 1^8 011` → m = 26 → 359 → 1232 → 2780 → 6263 → 21158 → 71423 → 241073 → (1220465 + a new 8) → 4119110 → 13902011 …
  - This chain is fixed: the next level does not depend on N or P (checked with very large N).
  - Each step multiplies m by 1.5^j (j = 2, 3 or 4): the tail runs j small Bells of its own during one large Bell.
- **N even (N ≡ 0, 2 mod 4): the tail is absorbed into the main block.**
  - If m is even (or the tail is only `011`), the tail becomes empty.
  - If m is odd, a new counter starts at m = 8; this was observed after m = 359, and with large N it holds for every odd m tested (1 … 39).
- **The tail never goes down part of the way.** It either climbs one level or starts again from the bottom.
- **Consequence:** for the tail to reach level k, about k odd values of N in a row are needed, roughly probability 2^−k. A HALT can come only from the chain itself.

**The chain computed to level 400** (2 Nov 2026; `m39/chainrun.py`, result in `m39/chain_400.txt`). Each level is one large Bell with a huge N (N ≈ 10^(digits of m + 25), odd) and only the tail.
- **Simulator:** a variant of the fast simulator also canonicalizes and extrapolates at every turn of the head, not only at the tape ends. With it, the small inner Bells of the tail are skipped as well, and all 400 levels take a few seconds. Up to level 9 the result is identical, step count included, to the earlier simulator.
- **Result:** **no HALT up to level 400.** The tail grows to m ≈ 1.6·10²⁷⁶.
  - Per level m is multiplied by exactly 1.5^j: j = 2 (90 times), 3 (118), 4 (95), 5 (34), 6 (21), 7 (9), 8 (15), 9 (8), 10 (2), 11 (3), 12 (1) and 22 (1).
  - 28 times an extra small counter 8 is split off; it is absorbed again at the next level.
- **Check** (`m39/check.py`, levels 0–149, each with P = "" and "10" and all four N mod 4):
  - N odd always gives the same next level;
  - N even gives an empty tail, 8 or 26, i.e. a restart near the bottom;
  - no HALT in any of these 1200 Bells.
- **Consequence:** a HALT of no. 39 needs a level beyond 400. That needs more than 400 odd N in a row, probability about 2^−400 per Bell. So the machine **very probably does not halt** (probviously non-halting). This is not a proof: deeper levels and the regime m ≈ N have not been covered.

**Towards a proof (2 Nov 2026, not successful).**
- **Local HALT condition:** C reads a 1 (writes 1, moves left, goes to D), and the cell to the left is also 1. In all observed configurations C reads a 1 only when there is a 0 to its left.
- **Inner process of the tail** (end phase of a large Bell, observed with N = 4001 and 8001): the converted main block, `(100)^K`, `(010)^K` or `(001)^K`, serves as a reservoir. The tail block 1^m is converted and rebuilt several times in small Bells of its own. Each small Bell uses about m/6 units of the reservoir.
  - Example m = 26: the small Bells go 26 → 45 → 69 → 105 → 159 → 240, then the tail is rebuilt to 359.
  - Inside the run m → (3m + 3)/2 holds (45 → 69 → 105 → 159 → 240). With y = m + 3 this is y → 3y/2, and the run continues while y is even. So the number j of small Bells is essentially the number of factors 2 in y: a Collatz-type map, as for Antihydra.
- **When m is large compared with N** (m + 3 = 2^k·3 with small N), the tail is absorbed into the main block instead; no HALT occurred in these tests either.
- **What a proof would need:** that along the chain the configuration "C reads 1 with a 1 to its left" never occurs, for every level, i.e. a statement about the iteration y → 3y/2 together with the entry and exit rules of the small runs. Statements of this kind (compare Antihydra) are at present out of reach, so the computations above (level 400, 2^−400) are evidence, not a proof.

The first 100 Bell starts `[0] P 1^N T` are listed in [`m39/bells_100.md`](m39/bells_100.md).

**Fast simulation:** `m39/run39.py`, with the chain, backsymbol and extrapolation simulator of no. 95. It reaches **Bell 128 at about 3·10⁴⁸ steps** (N ≈ 2.2·10²⁴) in 100 seconds, with no HALT. The Bell starts agree exactly with direct simulation up to 2.4·10⁹ steps (21 Bells). The data are in `m39/bells39.txt`.

**HALT:** only through D1 (`---`). No condition for it has been derived yet. Presumably it needs a tail counter that grows to the size of the main block, or a special configuration at the boundary between them.

</details>

<a id="40"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [40](#t40). `1RB0RD_0RC1RE_1RD0LA_1LE1LC_1RF0LD_---0RA` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB0RD 0RC1RE 1RD0LA 1LE1LC 1RF0LD ---0RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RD_0RC1RE_1RD0LA_1LE1LC_1RF0LD_---0RA)
- **BusyBeaverWiki article:** [Lucy's Moonlight](https://wiki.bbchallenge.org/wiki/Lucy%27s_Moonlight); on the [Cryptids](https://wiki.bbchallenge.org/wiki/Cryptids) page: cryptid "Lucy's Moonlight"

- scan: 13 levels, 26 phases, mean factor 1.48 (sd 0.22); level starts: 8 10 17 22 34 46 50 57 114 155 324 435 884
- level analysis: Bell type `RC`, 2 levels; n: 9 22; ratios: 2.444; 1 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 180,752 steps, tape width 1001 cells

<img src="diagrams/1RB0RD_0RC1RE_1RD0LA_1LE1LC_1RF0LD_---0RA.png" alt="space-time diagram" height="350">

</details>

<a id="41"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [41](#t41). `1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB1LD 1RC0RA 1LA1RE 0LA0LB 0RB1RF ---1RD - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD)
- **BusyBeaverWiki article:** [1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD](https://wiki.bbchallenge.org/wiki/1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD)

- scan: 17 levels, 63 phases, mean factor 1.40 (sd 0.23); level starts: 39 90 118 131 156 298 456 534 1006 1130 1209 1644 1962 2120
- level analysis: Bell type `LD` with left part `01 11 01 11 01 11 01 11 01 11 01 11 01`, 7 levels; n: 9 49 177 593 2257 5905 16113; ratios: 5.444 3.612 3.350 3.806 2.616 2.729; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 157,672 steps, tape width 605 cells

<img src="diagrams/1RB1LD_1RC0RA_1LA1RE_0LA0LB_0RB1RF_---1RD.png" alt="space-time diagram" height="350">

### No. 41: AB analysis (2 Nov 2026)

The space-time diagram shows two alternating phases: a large curved phase **A** and a short dark block phase **B**. Both have exact rules. One cycle runs from one Bell to the next; a Bell is the right-record event `1 (10)^n [0]` in state A.

**Phase B (turnover + doubling cascade + bounces).**
1. Turnover: the head sweeps once to the left and turns the whole tape into a solid block of ones: `1 (10)^n [0]` → `[0] 010 1^(2n+1)` (the dark block).
2. Doubling cascade: at the left end, in state A, the tape is `[0] (01)^x 1^y`. Each sweep doubles the `01` region and eats ones:
   (x, y) → (2x + 3, y − 2x − 4), starting from x₀ = 7, y₀ = 2n − 8.
   So x_k = 10·2^k − 3 (7, 17, 37, 77, 157, 317, 637, …) and y_k = 2n + 12 + 2k − 20·2^k. There are about log₂(n/10) doublings.
3. Bounces: when the ones run out (y_k < 2x_k + 4), the sweep reaches the right end (`(1)^a 0 (01)^b 0 [0]`) and the process runs back from the right. This repeats 0 to 14 times (a ping-pong between the two ends) until the configuration `[0] (01)^x 1^y` in state **B** is reached.

**Phase A (linear phase, the curved part).** Each sweep turns one `1` into `01 01`:
(x, y) → (x + 2, y − 1), in state B, for exactly y sweeps, until `[0] (01)^(x+2y)`. The next sweep to the right gives the next Bell with
**n' = x + 2y + 1**.
Phase A has y sweeps over a tape of width ≈ 2n, so it takes ≈ n² steps. This makes it the large curved part of the diagram.

**Bell sequence** (checked against direct simulation up to 6·10⁹ steps, 9 Bells; then run with the fast simulator `scan/m95/fast.py run2` up to 8·10⁵⁹ steps, 70 Bells, no HALT; script `scan/m41/run41.py`, parser `scan/m41/cycles41.py`, all 70 cycles in `scan/m41/cycles_70.txt`):

| Bell | n | doublings | bounces | phase A start (x, y) | next n = x+2y+1 | ratio |
|---:|---:|---:|---:|---|---:|---:|
| 1 | 8 | 0 | 0 | (15, 6) | 28 | 3.5000 |
| 2 | 28 | 1 | 0 | (15, 38) | 92 | 3.2857 |
| 3 | 92 | 3 | 2 | (39, 130) | 300 | 3.2609 |
| 4 | 300 | 4 | 0 | (35, 548) | 1132 | 3.7733 |
| 5 | 1132 | 6 | 0 | (539, 1208) | 2956 | 2.6113 |
| 6 | 2956 | 8 | 1 | (1275, 3392) | 8060 | 2.7267 |
| 7 | 8060 | 9 | 1 | (4911, 6338) | 17588 | 2.1821 |
| 8 | 17588 | 10 | 0 | (11499, 12208) | 35916 | 2.0421 |
| 9 | 35916 | 11 | 0 | (20103, 31658) | 83420 | 2.3226 |
| 10 | 83420 | 13 | 4 | (55467, 55952) | 167372 | 2.0064 |
| 11 | 167372 | 14 | 4 | (87955, 158888) | 405732 | 2.4241 |
| 12 | 405732 | 15 | 6 | (215623, 380286) | 976196 | 2.4060 |
| 13 | 976196 | 16 | 2 | (496723, 959008) | 2414740 | 2.4736 |
| 14 | 2414740 | 17 | 0 | (826703, 3176118) | 7178940 | 2.9730 |
| 15 | 7178940 | 19 | 4 | (3080987, 8195992) | 19472972 | 2.7125 |
| 16 | 19472972 | 20 | 0 | (5994083, 26957828) | 59909740 | 3.0766 |

Over the 70 cycles the ratio n'/n is irregular, between 1.15 and 3.95, with geometric mean 2.59. The number of bounces is 0 in 28 cycles and at most 14. The cascade and phase A are exact and regular; all the irregularity sits in the bounce phase, which acts like a pseudo-random map from (n, remainder) to the start (x, y) of phase A. The Bell sequence starts 8, 28, 92, 300, 1132, 2956, 8060, 17588, 35916, 83420, … (the old level list 9 49 177 593 2257 … is 2n − 7).

**HALT condition.** The only undefined transition is F0. F is reached only through E1 (`1RF`), and E only through C1 (`1RE`). So the machine halts exactly when state E reads a 1 whose right neighbour is 0. In the first 2.5·10⁶ steps, E reads a 1 with a 0 to its right only at steps 12 and 340 (start-up); after that E-on-1 always has another 1 to its right. A HALT would therefore need a bounce configuration that does not occur in these 70 cycles.

**End of phase A.** After j sweeps the tape is `[0] (01)^(x+2j) 1^(y−j)`. At the end (j = y) it is `[0] (01)^m`, with m = x + 2y, in state B; the tape width is 2m + 1. The next sweep gives the Bell `1 (10)^(m+1) [0]`, so n' = m + 1.

### No. 41: phase B in detail (2 Nov 2026)

Phase B is made of four zigzag regimes on a three-block tape: left ones `1^a`, a middle block, and right ones `1^c`. Each line below is the configuration at a turn of the head; one round is one zigzag over the middle block.

| regime | configuration | state | one round |
|---|---|---|---|
| P1 (middle collapses) | `(1)^a [0] (10)^b (1)^c` | B | (a+3, b−1, c−1) |
| P2 (middle expands) | `(1)^a 0 [0] (10)^b (1)^c` | A | (a−3, b+2, c−1) |
| P3 (right wall) | `(1)^a 0 (01)^b 1 [0] (1)^c` | C | (a, b−1, c+2) |
| Q (right wall, no separator) | `(1)^a (01)^b 1 [0] (1)^c` | C | (a, b−1, c+2) |
| A (phase A) | `[0] (01)^x (1)^y` | B | (x+2, y−1) |

Exits:

- **P1:** b = 0 → P2(a+3, 0, c−4) [`d`]; c = 1 first → P3(a+2, b−1, 2) [`X`].
- **P2:** the left wall is reached when a ≤ 2. Then:
  - a = 0 → P1(1, b+1, c−1) [`L0`];
  - a = 1 → P1(1, b+2, c−1) [`L1`];
  - a = 2 → A(b+3, c−2) (phase A starts).
  If instead c = 1 comes first → Q(a, b+1, 2) [`Y`].
- **P3:** b = 0 → P2(a−3, 1, c+2).
- **Q:** b = 0 → P2(a−2, 0, c+2).
- **A:** y = 0 → Bell n = x+1 → Q(2, n−1, 2) → P2(0, 0, 2n+2) → L0 → P1(1, 1, 2n+1).

This macro model (`scan/m41/macro41.py`) reproduces all 70 simulated Bells exactly from Bell 28 on. The step 8 → 28 is a start-up case with small counters.

**The residue rule.** P1 always starts with a = 1, so P2 starts with a ≡ 1 (mod 3) after `d` and with a ≡ 0 after `X`. Each bounce `Y` (Q) changes a by −2, i.e. raises the residue r = a mod 3 by 1. When P2 reaches the left wall, r alone decides what follows:

- r = 0 → `L0` (new cascade);
- r = 1 → `L1` (new cascade);
- r = 2 → **phase A**.

**Segments.** Phase B is a sequence of segments. A segment starts at P1(1, b, c) and ends at the next P1 start or at phase A. Only 13 segment types occur in 1500 cycles, all of the form `d Y^j` or `X Y^j`. Each type is an exact affine map on (b, c). The type is chosen by t = c/b:

| segment | t = c/b (observed) | result |
|---|---|---|
| `d L1` (= one doubling D) | t ≥ 2 | (b', c') = (2b+4, c−2b−6) |
| `d Y` | 1.2 ≤ t < 2 | **A**: x = 4b−2c+13, y = −6b+5c−21, so n' = 8(c−b)−28 |
| `d Y Y L0` | 1.048 ≤ t < 1.2 | (b', c') = (12b−10c+41, −22b+21c−75) |
| `d Y³ L1` | 1.012 ≤ t < 1.048 | (44b−42c+150, −86b+85c−289) |
| `d Y⁴` | 1.003 ≤ t < 1.012 | **A**: x = 172b−170c+579, y = −342b+341c−1144 |
| `d Y⁵ L0`, `d Y⁶ L1`, … | t → 1⁺ | (rare) |
| `X L0` | t < 2/3 | (b', c') = (2c, 2b−3c+4) |
| `X Y L1` | 2/3 < t < 0.909 | (−4b+6c−8, 10b−11c+24) |
| `X Y Y` | 0.909 < t < 0.976 | **A**: x = −20b+22c−47, y = 42b−43c+105 |
| `X Y³ L0` | 0.977 < t < 0.994 | (−84b+86c−211, 170b−171c+435) |
| `X Y⁴ L1` | 0.994 < t < 0.998 | (−340b+342c−870, 682b−683c+1757) |

The coefficients grow by a factor of about 4 per bounce. For `d Y^j` they are (2·4^j+4)/3 and (4^(j+1)+2)/3 (4, 12, 44, 172 and 6, 22, 86, 342). The thresholds approach t = 1 from both sides, at distances ≈ 1/(c·4^j). So the number of bounces is j ≈ log₄(1/|t−1|), and t = 1 is the only accumulation point.

**First segment after a Bell.** From P1(1, 1, 2n+1), the cascade gives b_k = 5·2^k − 4 and c_k = 2n + 11 + 2k − 10·2^k. It stops at the first k with c_k < 2b_k + 6. So t ∈ [0, 2), and t ≈ 0.4·n/2^k − 2 is set by the mantissa of n in base 2.

- In 36% of cycles, t ≥ 1.2 (path `L0 D^k d Y`). Then exactly n' = 8(c_k − b_k) − 28 = 16n + 92 + 16k − 120·2^k, and n'/n ∈ (1, 4).
- Otherwise the segment returns to P1 with new (b', c'). A new cascade follows, then the next segment, until a segment with final residue 2 starts phase A.

Scripts: `scan/m41/macro41.py` (macro model), `scan/m41/words41.py` (regime word per cycle), `scan/m41/segments41.py` (segment types, t ranges, affine maps; output in `scan/m41/segments_1500.txt`).

**Verdict:** a Bell machine with an exact two-phase cycle. Phase A is linear. Phase B is an iterated piecewise affine map on (b, c), whose pieces are cut out by t = c/b with thresholds accumulating at t = 1. So the Bell map n → n' is piecewise affine with infinitely many pieces, not a finite table; the vampire method does not apply directly. A non-halting proof would have to show that every transition of the macro model is valid for all counter values reached (no small-counter edge case that leads to "E on 1, then 0").

### No. 41: attempt at a non-halting proof (12 Nov 2026)

Tools in `scan/m41/exact/`. Result: **there are Bell values n that halt, also in the residue class of the real run, so a proof with a closed set of macro configurations is not possible.**

- **Exact macro step for all counter values.** One macro step is the first later configuration of the form P1, P2, P3, Q, A or Bell. It was tabulated by direct simulation for all counters ≤ 14 (10,822 of these entries have a counter above 7 and agree with the affine continuation of the smaller ones). With jumps over the loops, the model gives the 70 Bells of `cycles_70.txt` exactly, up to n = 606,883,091,006,796,836,107,927,983,740.
- **The only HALT of the macro model** is P1(a, 0, 2), for every a. It is reached from P1(a, b, b + 2): the round (a+3, b−1, c−1) keeps c − b.
- **Halting Bell values.** Up to n = 400,000 the cycle from `1 (10)^n [0]` ends in HALT for n = 1, 4, 9, 19, 24, 80, 7896, 32179, 62156 and 248567. Direct simulation confirms n = 24 (26,491 steps), n = 80 (111,382 steps) and n = 62156 (63,992,305,558 steps).
- **Residue of the Bells.** For all n from 5 to 19,999 whose cycle does not halt, the next Bell is ≡ 4 (mod 8); the real Bells are ≡ 4 (mod 8) from 28 on. But n = 62156 ≡ 4 (mod 8) halts, so this residue does not protect the run. Among the 7,499 values n ≡ 4 (mod 8) from 12 to 60,000 none halts.
- **Residue classes.** The closure of the classes (regime, a, b, c modulo 24), started from the Bell class n ≡ 4 (mod 8), has 956 classes and contains P1 with c − b ≡ 2, which halts when c − b = 2 exactly. In the first cascade after a Bell this cannot happen (c − b is odd there), but later in the cycle c − b is even and above 2 in about 5 % of the entries into P1 (2,763 of 57,874 entries from P2, for n ≡ 4 (mod 8) below 30,000).
- **Assessment.** The Bell map is exact but acts like a pseudo-random map, and the halting values are a sparse set (10 values up to 400,000, one of them ≡ 4 mod 8 and above 4). The real run halts only if a Bell hits this set. With Bells growing by a factor of about 2.6 this is very unlikely (the run is already at n ≈ 6·10²⁹), but excluding it would need control over the whole Bell sequence. **Probviously non-halting; no proof in sight.**

### No. 41: probviously non-halting, rough estimate (12 Nov 2026)

A heuristic estimate, not a proof. It treats the Bell map as a random map and uses the halting Bell values found above.

- **Chance per Bell.** The 10 halting values up to 400,000 (1, 4, 9, 19, 24, 80, 7896, 32179, 62156, 248567) are spread roughly evenly over the orders of magnitude, about 1.5 per factor of 10. This corresponds to a chance of about 0.65/n that a Bell of size n halts. The constant comes from 10 values only and is uncertain by a factor of 2 to 3; for the class n ≡ 4 (mod 8) of the real run it is rather smaller (only 4 and 62156 up to 400,000).
- **Sum over the Bells.** Each Bell is about 2.6 times the one before, so the chances form a geometric series with a finite sum. The total chance of a HALT is therefore below 1, and nearly all of it lies in the first Bells. This is the difference to a probviously halting machine, where the chance per cycle falls so slowly that the sum diverges.
- **Numbers.**
  - From the start: 0.65 · (1/8 + 1/28 + 1/92 + …) ≈ 0.1.
  - From Bell 71 on (n ≈ 6·10²⁹): about 0.65/n · 1.6 ≈ 10⁻³⁰.
  - From the 10¹¹ cycles already simulated without HALT: n has roughly 4·10¹⁰ decimal digits there, and the remaining chance is of the order 10^(−4·10¹⁰).
- **No expected halting time.** The machine halts with a chance far below 1, so an expected number of steps until HALT does not exist (it is infinite). Only the chance of ever halting can be given.
- **A sharper estimate** would count, per cycle, the entries into P1 with even c − b (about 5 % of the entries) and the chance that the cascade then hits c − b = 2 exactly. The expected form is a chance of constant · log n / n per Bell, which gives the same conclusion with a better constant. Not done yet.

</details>

<a id="42"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [42](#t42). `1RB0RF_1LC0RA_1LD1LB_0LE---_1LA0LA_1RE1LD` (class C)

<details><summary>show / hide</summary>

- **busycoq PR [#127](https://github.com/ccz181078/busycoq/pull/127) (open, 1 Dec 2026)** gives an exact halting reduction (not a nonhalting proof) for nos. [43](#43) and [22](#22), which have the same transition table. No. 42 (mirrored, start D) is **not** covered: the reduction is proved only for the runs of 43 and 22 from the blank tape.
- **Same table as nos. [22](#22), [43](#43), other start state (13 Nov 2026).** No. 42 is no. 22 (mirrored) started in state B; no. 43 (mirrored) started in state D. No common configuration found; the runs of 22 and 42 drift apart. Overview: *Related machines among the candidates* at the top.

- scan: 14 levels, 45 phases, mean factor 1.42 (sd 0.23); level starts: 13 15 37 44 53 72 155 198 257 407 458 593 975 1200
- level analysis: Bell type `LD` with left part `01`, 6 levels; n: 4 44 162 414 1204 3402; ratios: 11.000 3.682 2.556 2.908 2.826; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 1,076,279 steps, tape width 1001 cells

<img src="diagrams/1RB0RF_1LC0RA_1LD1LB_0LE---_1LA0LA_1RE1LD_Z.png" alt="space-time diagram with the Z events marked" height="350">

Z events in the diagram (red circles; tape `00 (10)^c 1^e`, head in state A on the new left cell; made with `m42/markZ.py`):

| | step | c | e | next: merge M(c, e) |
|---|---|---|---|---|
| Z1 | 112 | 5 | 1 | c odd (R4) → X(7, 13) |
| Z2 | 6,086 | 32 | 31 | c even → X(55, 6) |
| Z3 | 15,743 | 56 | 15 | c even → X(68, 11) |
| Z4 | 519,572 | 266 | 307 | c even → X(422, 44) |

The diagram ends at step 1,076,279. The later Z events of the run are listed under "The real run" below.

### No. 42: detailed analysis (13 Nov 2026)

Tools and data in `m42/` (`ev42.c`, `rules42.py`, `orbit42.py`, `hset.sh`, `NOTES.md`). The tape grows to the left; HALT is D reading 1.

**Events.** An event is the moment when the head reaches a new leftmost cell in state A. Almost all events of the run are one of two kinds:
- X(a, b): the tape is `(10)^a 1^b`;
- Z(c, e): the tape is `00 (10)^c 1^e`.

The first event, at step 6, is X(1, 4).

**Exact event rules.** Checked against direct simulation in 10,120 cases (`rules42.py`), up to a = 20,000:
- **R1.** X(a, b) → X(a+2, b−2) for b ≥ 3. The block 1^b is turned into (10) pairs.
- **R2.** X(a, 1) → X(1, 2a+6).
- **R3.** X(a, 2): this is a sweep with a hidden counter. The machine works through *blocks* of length D_k = 6·3^k − 1 (5, 17, 53, 161, 485, …), which start at a = A_k = 3^(k+1) − 3 − k (0, 5, 22, 75, 236, …). Write j = a − A_k for the position inside the block. Then:
  - j = 0 gives X(1, D_k);
  - j = 2i+1 gives Z(2+3i, D_k−2−2i);
  - j = 2i+2 gives X(4+3i, D_k−2−2i).
- **Z → merge.** From Z(c, e) a new segment appears on the left: X(1, 4) 0 X(c, e). One step of R1 gives X(3, 2) 0 X(c, e). Call this the merge M(c, e).
- **R4.** If c is odd: M(c, e) → X(c+6, e−1) for e ≥ 2, and M(c, 1) gives the R3 result of X(c+4, 2).
- **Merge with c even: no closed rule.** The block 1^e is erased, and a new process grows from the right end into the gap until it meets the left part. What comes out depends on where this inner process stands at that moment.

**Where HALT can happen.**
- R1–R4 never halt. They also never produce a Z(·, 2), because every D_k is odd.
- So a HALT is only possible in a merge with c even. That merge halts **exactly when e is in a set H**, and H does not depend on c (checked for c from 2 to 20,000).
- H below 5,000 (`m42/hset_M2_e1-4999.txt`): 2, 28, 74, 114, 288, 622, 715, 772, 1044, 1209, 3391.
- H is produced by the machine's own rules, one level deeper (the inner process). This is what the Holdout Guide means by "built tapes halt at specific values tied to the machine's own orbit".
- Example: M(12, 5) → Z(22, 2) → M(22, 2) → HALT.

**Result.** No. 42 halts **if and only if** some merge M(c, e) with c even has e in H.

**The real run** (`orbit42.py`: R1–R4 as formulas, merges with c even simulated directly). The merges with c even, as (c, e):

  (32, 31), (56, 15), (266, 307), (4214, 1563), (5888, 447), (6008, 367), (314, 39155), (337616, 129215), …

None of them halts. The run was followed through 91 macro events, up to tape width ≈ 10⁷ (X(4191793, 2) and further). The first macro events agree with the direct simulation, up to step 2.7·10⁸ (X(2548, 7391)).

**Estimate.**
- H has 11 values below 5,000, roughly 1.3·ln N values below N. So a merge with e near N halts with a chance of roughly 1.3/N.
- In R3, the e of a Z is spread over the whole block, so a merge in a block of length D halts with a chance of about 1.3·ln D / D. For D ≈ 10⁶ that is about 2·10⁻⁵.
- The blocks grow by a factor of 3, so the sum over all further merges stays of the same order.
- **Probviously non-halting**, with a remaining chance of HALT of about 10⁻⁴ (a rough estimate from only 11 values of H).

**Not a proof.** A proof would have to show that the run never meets a merge with c even and e in H. H is defined recursively by the same machine, so this is a lottery like the Collatz-type cryptids.

</details>

<a id="43"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [43](#t43). `1RB1RE_0RC---_1RD0RD_1LE0LF_1RA0LD_1LC1RB` (class C)

<details><summary>show / hide</summary>

- **busycoq PR [#127](https://github.com/ccz181078/busycoq/pull/127) (open, opened 1 Dec 2026, visvirial): halting reduction, not a nonhalting proof.** The Rocq file `verify/M_1RB1RE_0RCHHH_1RD0RD_1LE0LF_1RA0LD_1LC1RB.v` defines an abstract machine on run-length configurations (L, q, R); one abstract step applies the first matching macro rule (FE AW AC II IC IA IB J0e J0z J0o I1J I1o I1e HI I1W CI C0 HC C3 CJ ER BM BB BI B2 B1 BJ B2g1), otherwise one TM step. Proved: `halts tm c0 <-> iter_halts astep INIT` and `halts tm c0 <-> exists n, orbit n = None`; HALT is produced only by the rules HC, HI or a raw halting step. The same file covers no. [22](#22) (`1RB0RB_1LC0LF_1RD0LB_1RE1RC_0RA---_1LA1RE`, no. 43 with renamed states, theorems `reduction95029`, `reduction95029_orbit`). Whether the orbit ever reaches HALT stays open.
- **Same table as nos. [22](#22), [42](#42), other start state (13 Nov 2026).** No. 43 is no. 22 started in state D; no. 42 (mirrored) started in state C. No common configuration found; the runs of 22 and 42 drift apart. Overview: *Related machines among the candidates* at the top.

- scan: 15 levels, 32 phases, mean factor 1.41 (sd 0.25); level starts: 14 32 37 50 61 73 86 156 264 325 397 451 593 1412
- level analysis: Bell type `RC`, 7 levels; n: 8 13 42 157 330 1416 3614; ratios: 1.625 3.231 3.738 2.102 4.291 2.552; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 1,270,033 steps, tape width 1001 cells

<img src="diagrams/1RB1RE_0RC---_1RD0RD_1LE0LF_1RA0LD_1LC1RB.png" alt="space-time diagram" height="350">

</details>

<a id="44"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [44](#t44). `1RB0RE_1LC0RA_0LD1LB_1LA1LE_0LB0LF_1LD---` (class C)

<details><summary>show / hide</summary>

- **Same table as nos. [81](#81), [89](#89), [96](#96), other start state (13 Nov 2026).** No. 44 is no. 81 (mirrored) started in state D; no. 89 (mirrored) started in state C; no. 96 (mirrored) started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 7 levels, 13 phases, mean factor 1.90 (sd 0.25); level starts: 13 17 48 79 180 299 620
- level analysis: Bell type `LB` with left part `01`, 7 levels; n: 14 54 186 626 2094 6986 23294; ratios: 3.857 3.444 3.366 3.345 3.336 3.334; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 108,486 steps, tape width 1001 cells

- **Model with the memory word r (4 Nov 2026), as for [no. 51](#51).** The macro state is C(m, r) = `[0] 10 1^m r` in state A (head on the blank left of the tape). r is a word at the right end of the tape, a sequence of blocks `0 1^k`, written as the list of k. The Bells are the C(m, empty) with m = 2n + 3. The blank tape reaches C(15, empty) at step 63 (after Bell 6).
  - **Inside one macro step** the head runs a zigzag loop over the ones: with A(x, y) = `[0] (10)^x 1^y`, each round is A(x, y) → A(x+5, y−3). The remainder y mod 3, i.e. m mod 3, decides how the loop ends. Checked with `scan/m44/nxt.c` / `checkrules.sh` for x < 200 and y < 13.
  - **Rules.** For every word r there are exactly three rules, one for each m mod 3: m' = (10m + b)/3 (factor 10/3 instead of 8/3 for no. 51), with b and r' fixed by (r, m mod 3). They were sampled with `cstep.c` / `rmodel51.py` (TMCODE = no. 44), four values per class, no exception. The reachable words have the shape (1^a k)(1^a' k')…: groups of a ones-blocks followed by one longer block. For one group, r = [1^a, k]:

    | m mod 3 | condition | r' | b |
    |---|---|---|---|
    | 0 | a ≥ 1 | [1^(a−1), k] (one 1-block removed) | +18 |
    | 0 | a = 0 | empty | 3k + 15 |
    | 1 | k ≡ 2 (mod 3) | [1^6, 4] | 10k + 6a − 51 |
    | 1 | k ≡ 0, 1 (mod 3) | empty | 10k + 6a + 11 (k ≡ 0) or 10k + 6a + 7 (k ≡ 1) |
    | 2 | k ≥ 3 | [1^(a+7), k−3] (a block k−3 = 1 joins the ones, k−3 = 0 disappears) | −35 |
    | 2 | k = 2 | depends on a: e.g. a = 0 → [1, 7], a = 1 → [1^10], a = 2 → empty, a = 5 → a second group | |
    | 2 | r = [1^a] (no k) | [1^6, 2a+4] | |
    | any | r = empty | m ≡ 0, 1: empty (b = +15, +11); m ≡ 2: [1^6, 4] (b = −47) | |

  - **The case k = 2 (m ≡ 2): a carry (5 Nov 2026).** When the first group ends with a block 2, the m ≡ 2 rule does not stop at this group; it passes on to the rest T of the word, like a carry. Write rule₂(T) for the result of the m ≡ 2 rule on T alone.
    - a ≥ 3 and T not empty: [1^a, 2] + T → [1^6, 2a − 6] + rule₂(T). Example: [1^4, 2, 1^2, 5] → [1^6, 2, 1^9, 2].
    - a ≥ 5 and T empty: [1^a, 2] → [1^6, 2a − 10, 1^6, 4] (rule₂(empty) = [1^6, 4]).
    - a = 2: [1, 1, 2, 1^b, k] → [1^6, 2b + 2k + 12] for k ≢ 2 (mod 3); for k ≡ 2 a second group follows.
    - a = 1: [1, 2, 1^b, k] → [2, 1^(b+3), k − 3], i.e. rule₂ of the next group with the first four 1-blocks merged into a block 2.
    - a = 0: [2] + T behaves roughly like the m ≡ 1 rule on T: T = [1^b, k] → empty if k ≢ 2, [1^6, 4] if k ≡ 2 (mod 3). Nested 2-blocks give extra groups.

    Because the carry can run through several groups in a row, the words become longer stacks of groups (r = G₁ G₂ G₃ …). This is the source of the shapes 1^a k 1^b l … found by the search.
  - **Brute force over group words** (`scan/m44/groups44.py`): every word with up to 3 groups [1^a, k], a ≤ 6, 2 ≤ k ≤ 6, which is 44,135 words with 3 residue classes each. None of them gives HALT, and none needs a finer modulus than 3.
  - **No way to HALT found.** A breadth-first search over r from r = empty (`graph51.py` with TMTAG = 44) visited 50,000 reachable words, up to 524 cells long: shapes 1^a k, 1^a k 1^b l and a few with single blocks in between. In **none** of them does any residue class lead to HALT, and every class was decided by m mod 3 (no finer modulus was needed). This is the opposite of no. 51, where every explored word has a path to HALT, the shortest of length 108.
  - **Real trajectory.** `orbit51.py` (TMTAG = 44, M0 = 15) follows the real run for 300 macro steps, up to m with 146 digits. r is cleared again and again, and words up to about 40 cells occur. There is no HALT.
  - **Complete case tree for short reads (5 Nov 2026).** `scan/m44/lazy44.c` runs one macro step C(m, r) → C(m', r') with r **unknown**. Every time the head reads a cell of r for the first time, the run is split into the two cases 0 and 1, so the leaves of this tree cover *all* words r at once, grouped by the prefix of r that the step actually reads. Results with up to 24 read cells:

    | m mod 3 | leaves (complete cases) | deeper than 24 cells | HALT |
    |---|---|---|---|
    | 0 | 1 (only the first cell, the leading 0, is used: the first block joins the 1-block) | 0 | 0 |
    | 1 | 6,973 | 5,955 | 0 |
    | 2 | 4,607 | 3,801 | 0 |

    The trees for m = 40, 43, 70 (and likewise 41/44/71 and 42/45/72) are identical: same read prefixes, same new words. So a step depends on m only through m mod 3. All small cases a = 0, 1, 2 inside a carry, and all nested exceptions such as [2, 1^5, 2] → [1, 3, 1^6, 4], are leaves of these trees. None of them halts.
  - **Where the reading stops.** In all 9,756 branches that read more than 24 cells, the prefix consists only of blocks of length 0, 1 or 2. The first block of length ≥ 3 always ends the reading. A step therefore reads deep into r only when r starts with a long string of "digits" 0, 1, 2 (block lengths, like a ternary number). This fits the Holdout Guide's remark "residues behave like Collatz digits". Spot checks with long digit prefixes (400 random words with 15–40 such blocks, 3 classes each) and with 3,000 random binary words r: no HALT.
  - **What remains for a proof:** steps that read more than 24 cells, i.e. r beginning with a long digit string over {0, 1, 2}. The tree grows exponentially with the depth (by about ×20 per 8 cells), so it cannot be closed by plain enumeration. The natural next tool is the method of the no. 23 proof: keep the word r exactly, as a pushdown stack read from the head side, and represent the left part (`10 1^m` with the zigzag, which only matters mod 3) by a finite automaton; then compute by pre* saturation the regular set of stacks from which HALT is reachable, and check that it does not contain the start configuration.
  - **pre* attempt (5 Nov 2026).** `scan/m44/prestar.py` implements the pushdown method of the no. 23 proof (pre* saturation after Bouajjani, Esparza and Maler). One half of the tape is an exact stack, and of the other half only the state of a DFA is kept. The program computes the set of configurations from which HALT is reachable and tests the start. If the start is not in this set, the machine never halts. So far no DFA has worked; every one still admits an abstract ("spurious") halting run:
    - Simple families (`dfas.py`: `make`, `make2`, `make3`; test scripts `tryd2.py`, `tryd4.py`), in both orientations: windows of the last K ≤ 8 cells; the trailing 1-run mod 3 or 6; the alternating run with a memory of the 1-run before it; run-length windows of up to 4 runs (3,893 states).
    - Shape DFAs for the left half 0^∞ (10)^x W (`make4`, `tryd5.py`): capped counter for x, exact W up to 14 cells, 106,753 states.
    - Exhaustive search over all DFAs with ≤ 6 states (`dfasearch.py`; 632,700 DFAs with 6 states), both orientations: none works.
    - Sub-problem "can an excursion into r halt, for any content of r?" (`excursion.py`, `excursion2.py`, the unread part of r arbitrary): also not provable with these DFAs. The real excursion trees do not halt (exhaustive up to depth 22), so these runs are spurious too.
  - **Why it is hard** (`shadow.py`, `excwit.py` print the spurious runs next to concrete tapes). The DFA loses the count x of the `(10)^x` block, and x becomes the next m. So the abstract system reaches every residue sequence of m, and with it every memory word r of the r-graph, including long digit strings. During an excursion the head writes such a digit string W (a sequence of alternating runs and short words of unbounded length) and later walks back over it, turning several times. A DFA that keeps only a bounded part of W then hands back contents that never occur, and some of these lead to HALT. A working invariant therefore has to describe the language of the written digit strings W, which is presumably the image of the "ternary arithmetic" that the macro step performs on r.
  - **Conclusion:** no. 44 is a three-register machine: m, plus the counts a and k in the memory word, which can stack into several groups. Unlike no. 51, no halting word is known. A non-halting proof could try to show that the language of reachable words (groups 1^a k) is closed under the rules and contains no halting case: a closed-language / invariant proof on r.

- **Search for an attractor (18 Nov 2026, after PR 79 for no. 52; `m44/orb44_long.py`).** The exact macro rules C(m, r), continued for 4,000 macro steps from C(15, empty) (m then has 2,093 digits): no HALT; only 122 different words r occur, of length up to 113 cells, and r is cleared again and again; the sequence (m mod 3, r) is not eventually periodic (last 1,500 steps, periods up to 700).

<img src="diagrams/1RB0RE_1LC0RA_0LD1LB_1LA1LE_0LB0LF_1LD---.png" alt="space-time diagram" height="350">

</details>

<a id="45"></a>
## 🟩 [45](#t45). `1RB0LD_1LC0RD_1LA0LC_1RE0LB_1RB1RF_0LD---` (class C)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LD_1LC0RD_1LA0LC_1RE0LB_1RB1RF_0LDHHH.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LD_1LC0RD_1LA0LC_1RE0LB_1RB1RF_0LDHHH.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Never halts**: open [PR 78](https://github.com/ccz181078/busycoq/pull/78) by Dahoas (17 Nov 2026), proof of nonhalting; holdout #104. Together with [52](#52) (same table, other start), both machines are covered by open PRs.

- **Same table as no. [52](#52), other start state (13 Nov 2026).** No. 45 is no. 52 started in state E. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 10 levels, 21 phases, mean factor 1.53 (sd 0.25); level starts: 11 15 19 25 44 62 152 170 233 515
- verdict: no clear single-block Bell configuration found
- diagram: 444,830 steps, tape width 1001 cells

<img src="diagrams/1RB0LD_1LC0RD_1LA0LC_1RE0LB_1RB1RF_0LD---.png" alt="space-time diagram" height="350">

</details>

<a id="46"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [46](#t46). `1RB---_1RC1LE_0RD0RF_0RE0LA_1LF0LB_1LA1LD` (class C)

<details><summary>show / hide</summary>

- **Same table as no. [54](#54), other start state (13 Nov 2026).** No. 46 is no. 54 (mirrored) started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 7 levels, 14 phases, mean factor 1.74 (sd 0.26); level starts: 16 24 56 108 220 416 440
- level analysis: Bell type `RD`, 11 levels; n: 4 12 39 119 839 1079 1847 2567 3271 4639 8423; ratios: 3.000 3.250 3.051 7.050 1.286 1.712 1.390 1.274 1.418 1.816; 2 different tails
- verdict: needle-like: only 2 tails (all information in one number)
- diagram: 1,701,691 steps, tape width 1001 cells

- **Analysis (22 Nov 2026, `m46/`).** Events: state E on a new leftmost cell, tape exactly `(01)^N` (all information in one number). A synthetic start (`syn46.c`) reproduces the real run exactly (e.g. 4 → 9 after 139 steps). Real events (`ev46.c`, 1.26·10¹⁰ steps): N = 4, 9, 113, 225, 1185, 6665, 10329, 24217, 31393, 60097; from 9 on always N ≡ 1 (mod 8).
  - Inside an event two phases: (1) `(1)^4 (01)^n (1)^M` with M = 8(2ʲ − 1): the 1-block doubles while n shrinks by 2ʲ − 1, until the next chunk does not fit; (2) a linear phase, each `01` becomes four 1s. So the next N depends on the binary size of N: the map N → N' is piecewise linear with slopes 4, 16, … between thresholds near powers of 2 (table for N < 200 and for N = 8x + 1, x < 160). A closed formula was not derived yet.
  - **HALT condition:** HALT exactly for N = 2ᵏ − k (2, 5, 12, 27, 58, 121, 248, 503, 1014, 2037 checked, k = 2 … 11), and besides only for the small N = 6, 16, 67 (all N < 200 tested). Since the real N are ≡ 1 (mod 8), only k ≡ 7 (mod 8) can be hit (k = 7: 121, k = 15: 32753 — already passed —, k = 23: 8,388,585, …).
  - One halting value per doubling of N, so the chance per event is about 1/N: Collatz-like, very probably nonhalting (**cryptid**, as in the guide). Proof would need the exact map and a number-theoretic argument.

<img src="diagrams/1RB---_1RC1LE_0RD0RF_0RE0LA_1LF0LB_1LA1LD.png" alt="space-time diagram" height="350">

</details>

<a id="47"></a>
## 🟩 [47](#t47). `1RB0LF_1LC0LD_1RD1LB_---1RE_0RA1RE_1LA0LE` (class C)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LF_1LC0LD_1RD1LB_HHH1RE_0RA1RE_1LA0LE.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LF_1LC0LD_1RD1LB_HHH1RE_0RA1RE_1LA0LE.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Proof in an open PR (13 Nov 2026):** [Nonhalt of 1RB0LF_1LC0LD_1RD1LB_---1RE_0RA1RE_1LA0LE and 1RB0RE_1LC0RA_1RF0RD_---1LE_0LB1LE_1LE1RC by Dahoas · Pull Request #67 · ccz181078/busycoq](https://github.com/ccz181078/busycoq/pull/67). Opened 12 Nov 2026, not merged yet. File `verify/M_1RB0LF_1LC0LD_1RD1LB_HHH1RE_0RA1RE_1LA0LE.v` with `Lemma nonhalt : ~ halts tm c0`: a symbolic macro machine with binary parameters, exponential accelerators and a power-tower invariant (`SubTowerInv`), translated from Lean 4 with AI help. Checked by the author with Coq 8.20.1 and `coqchk` (closed under the global context).

- scan: 10 levels, 38 phases, mean factor 1.47 (sd 0.26); level starts: 16 18 21 51 108 119 176 249 330 499
- level analysis: Bell type `RE`, 10 levels; n: 4 12 29 62 120 256 516 1016 2108 17222; ratios: 3.000 2.417 2.138 1.935 2.133 2.016 1.969 2.075 8.170; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 180,642 steps, tape width 515 cells

<img src="diagrams/1RB0LF_1LC0LD_1RD1LB_---1RE_0RA1RE_1LA0LE.png" alt="space-time diagram" height="350">

</details>

<a id="48"></a>
## 🟩 [48](#t48). `1RB1RD_1LC0LE_1LD0LB_0RB0RA_1RD1LF_0LC---` (class C)

<details><summary>show / hide</summary>

- **busycoq (26 Nov 2026):** nonhalting proved in the open PR [#61](https://github.com/ccz181078/busycoq/pull/61) (this machine, translated cycler); the other two starts of the same table (#59, #124) in the open PR [#62](https://github.com/ccz181078/busycoq/pull/62).
- scan: 7 levels, 1751 phases, mean factor 1.52 (sd 0.27); level starts: 12 15 20 54 85 116 146
- verdict: no clear single-block Bell configuration found
- diagram: 886,334 steps, tape width 1001 cells
- **Own repository:** [BB6_TC_1RB1RD_1LC0LE_1LD0LB_0RB0RA_1RD1LF_0LC---](https://github.com/thomasreus-bb/BB6_TC_1RB1RD_1LC0LE_1LD0LB_0RB0RA_1RD1LF_0LC---) (full description, tools and data).
- **Translated cycler (exact check, 8 Nov 2026).** `phase48m.py` (with TCDUMP set) stores the exact tape at every restart record (left record in state C, B = 807) and the deepest excursion of the head to the right in between; `tccheck.py` compares cell by cell (`tc_check.txt`). Restart 0 is at step 26,735,911,821,080,026,413,068,533,212. In each cycle the head goes at most 3,336 cells to the right of the left edge it had at the restart, the tape grows by 2,428,193,875,694 cells to the left, and the cycle lasts 4,126,262,385,607,271,490,126,714 steps. At restarts 0, 1 and 2 the state is C and the first 3,436 cells from the left edge (excursion + 100 cells margin) are identical. This is the condition of a translated cycler (Lin recurrence) with a left record: the cycle repeats forever.
- **Rocq proof (9 Nov 2026).** `rocq/PR_LongTranslatedCycler.v` in the own repository proves `nonhalt : ~ halts tm c0` without axioms (Coq 8.20.1, busycoq branch BB6), with a variant of busycoq's verified accelerated simulator RWLAcc whose right end of the tape is arbitrary and never read. **No. 48 does not halt.**

<img src="diagrams/1RB1RD_1LC0LE_1LD0LB_0RB0RA_1RD1LF_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="49"></a>
## [49](#t49). entfernt

<details><summary>show / hide</summary>


</details>

<a id="50"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [50](#t50). `1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB1RB 1LC0RE ---1LD 0RA1LB 1RA1LF 0LE1LE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE)
- **Related to no. [55](#55) (22 Nov 2026).** After renaming the states of no. 55 (A→E, B→A, C→D, D→B, E→C), its table is `0RD1RB_1LC0RE_---1LD_1LE1LB_1RA1LF_0LE1LE`, started in state E. It differs from no. 50 (`1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE`) in only two transitions: A0 (50: `1RB`, 55: `0RD`) and D0 (50: `0RA`, 55: `1LE`). Both follow the same kind of map: two numbers, the difference of the two plus a factor 3 (no. 50) or 6 (no. 55, in b), HALT when the two numbers come within 1 or 2 of each other.
- **Same event map as no. [34](#34) (22 Nov 2026).** No. 34, renamed and mirrored, differs from no. 50 only in D0, and it follows exactly the same map X(a, c); only the start differs (34: X(1, 5), 50: X(1, 3)). Details in chapter 34.
- **BusyBeaverWiki article:** [1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE](https://wiki.bbchallenge.org/wiki/1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE)

- scan: 10 levels, 28 phases, mean factor 1.50 (sd 0.28); level starts: 12 14 38 58 122 148 190 224 376 456
- level analysis: Bell type `RB`, 3 levels; n: 4 6 52; ratios: 1.500 8.667; 2 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 932,951 steps, tape width 1001 cells

- **Analysis (22 Nov 2026, `m50/`). Exact event map.** X(a, c) = state E on a new leftmost cell, then `00 1^a 0 1^c`. In between, three blocks `0 1^x 0 1^y 0 1^z` are swept: (x, y, z) → (x − 2, y − 2, z + 6), until x or y is used up. Fitted on all a, c < 70 and checked on a < 120 with |c − a| ≤ 6 (`syn50.c`), no mismatch:
  - a even: X(a, c) → X(a − 3, c + 6).
  - a odd, c even: a < c: X(c − a − 2, 3a + 6); a > c: X(a − c − 2, 3c + 6).
  - a odd, c odd: a < c: X(c − a − 1, 3a + 3); a > c: X(a − c − 3, 3c + 6).
  - **HALT exactly when c − a ∈ {−2, −1, 0, 1}** (a odd); in the real run a is always odd.
  - Real run (`lev50.c`): X(15, 78) → X(61, 51) → X(7, 159) → X(151, 24) → X(125, 78) → X(45, 240) → X(193, 141) → X(49, 429) → … (the map `m50/fast50.py` reproduces it).
  - A subtractive (Euclid-like) map with a factor 3: HALT needs a and c to come within 2 of each other. Fast map: 2,000,000 events without HALT (numbers then have about 184,000 digits; corrected 22 Nov 2026, the earlier text said 4,000); heuristic chance about 4/max(a, c) per event, summed about 0.3 over all events, but only 1.8·10⁻⁴ after max(a, c) > 10⁵ (already passed). **Cryptid**, very probably nonhalting; a proof would need to show that |a − c| never becomes ≤ 2.

<img src="diagrams/1RB1RB_1LC0RE_---1LD_0RA1LB_1RA1LF_0LE1LE.png" alt="space-time diagram" height="350">

</details>

<a id="51"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [51](#t51). `1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LE---` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB0RE 1LC0RA 1LA1LD 1LC1LF 0LC0LB 1LE--- - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LE---)
- **Same table as nos. [61](#61), [71](#71), [93](#93), other start state (13 Nov 2026).** No. 51 is no. 61 (mirrored) started in state D; no. 71 (mirrored) started in state B; no. 93 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

Wiki: [1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA)

- scan: 10 levels, 19 phases, mean factor 1.60 (sd 0.29); level starts: 21 25 28 69 89 197 260 539 716 1451
- level analysis: Bell type `LA` with left part `01 11 01`, 8 levels; n: 10 28 76 204 546 1458 3890 27660; ratios: 2.800 2.714 2.684 2.676 2.670 2.668 7.111; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 166,941 steps, tape width 1001 cells

- **Same table as no. 61 (4 Nov 2026).** No. 51 is no. 61 (`1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA`) started in state D, written in normal form; the [wiki article of no. 61](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA) lists it as "start state D". So it is the same transition table but a different start, a different trajectory, and a separate holdout. Comparison with the wiki:
  - The wiki (Racheline; @-d for start D) models the machine as A(n, r): a main number n, multiplied by about 8/3 per step, with n mod 3 choosing one of three rules, and a left-side string r that stores information between steps. This matches our Bell map. Our regular rules are the steps in which the left side stays a single `1`; our "irregular" cases A(x, 2) are the steps in which r changes. So our macro model is the special case r = empty, and it stops where r becomes non-trivial.
  - @-d found a halting path of 108 rule applications by breadth-first search over r, and gave a Lean proof that the family n = 3^108·k + c with empty r halts for every k ≥ 0. Racheline estimates the halting probability per reset at about 3^−80, i.e. a halting time around 10^10^38. Status: "probviously halting" cryptid.
- **Model with the memory word r (4 Nov 2026).** The macro state is C(m, r) = `[0] 10 1^m r` in state A (head on the blank left of the tape). r is a short word at the right end of the tape: empty, or a sequence of blocks `0 1^k`, written below as the list of k (e.g. `01011011` = [1, 2, 2]). This r is the wiki's "left-side string" (the wiki uses the mirrored orientation). The Bell configurations above are exactly the C(m, empty) with m = 2n + 4. The blank tape reaches C(10, empty) at step 39, then C(28), C(76), … These m are the n values of the level analysis.
  - **Rules.** For every word r there are exactly three rules, one for each m mod 3. Each one has the form m' = (8m + b)/3, with b and the new word r' fixed by (r, m mod 3); it was sampled with `scan/m44/cstep.c` / `rmodel51.py`, four values per class and no exception. Examples:

    | r | m ≡ 0 | m ≡ 1 | m ≡ 2 |
    |---|---|---|---|
    | [] | [], b = +6 | [], b = +4 | [6], b = −22 |
    | [1] | [], +9 | [], +10 | [8], −22 |
    | [k], k ≥ 3 | [], 3k+6 | … | [1, 1, k−3], −10 |
    | [1, x, …] | [x, …] (the top block 1 is removed) | … | … |
    | **[2, 2, …], [1, 2, 2, …]** | … | … | **HALT** |

    Inside one macro step the head runs a zigzag loop over the ones: with A(x, y) = `[0] 1 (10)^x 1^y` in state A, each round is A(x, y) → A(x+4, y−3). The loop ends when fewer than 4 ones are left, and the remainder y mod 3 (that is, m mod 3) decides how it ends. This is where the division by 3 and the dependence on m mod 3 come from (loop checked with `scan/m44/nxt.c` / `checkrules.sh` for x < 200, y < 13).

    So r works like a stack of numbers. With m ≡ 2 a block k ≥ 3 is split into 1, 1, k−3; with m ≡ 0 a top block 1 is removed; with m ≡ 1 r is often cleared. Our earlier regular rules are the cases with r empty, and our "irregular" A(x, 2) cases are the steps where r becomes non-empty.
  - **HALT condition:** m ≡ 2 (mod 3) while r starts with the blocks 2, 2 (or 1, 2, 2), i.e. `011011…` or `01011011…`.
  - **The way to HALT.** A breadth-first search over r from r = empty (`scan/m44/graph51.py`, 300,000 words) finds that every explored word has a path to HALT. The shortest path from r = empty has **108 macro steps**, the same length that @-d found. It starts with residues 2, 2, 0, 0, 2, 0, … and words [] → [6] → [1, 1, 3] → [1, 3] → [3] → …. It ends with … → [1, 1, 5, 2] → [1, 5, 2] → [5, 2] → [1, 1, 2, 2] → [1, 2, 2], m ≡ 2 → HALT. The full list is in `scan/m44/halt51_path.txt`. Since every rule has slope 8/3, the residue sequence of the path fixes m modulo 3^108. The machine therefore halts from C(m, empty) exactly when m ≡ 1975700577069254261393123959451562008800234946348087 (mod 3^108) (computed by `halt51.py`; residues checked along the whole path). This matches @-d's Lean result "n = 3^108·k + constant halts", with our m in place of his n. The smallest such m has 52 digits, and m has 97 digits before the halting step.
  - **Real trajectory.** `orbit51.py` follows the real run for 400 macro steps (m up to 161 digits) with the exact rules. r is reset to empty again and again, so the run keeps returning to the start of the halting path. Its closest approach is at macro step 266, with r = [1], 102 macro steps from HALT. Each reset is a new "lottery ticket": the next 108 residues of m would have to match. With many possible halting paths, the wiki estimates the chance per reset at about 3^−80 and the halting time at about 10^10^38. So the machine is a probviously halting cryptid, but neither halting nor non-halting from the blank tape is proved.

- **Search for an attractor (18 Nov 2026, after PR 79 for no. 52; `m44/orb51_long.py`).** The exact macro rules, continued for 4,000 macro steps from C(10, empty) (m then has 1,705 digits): no HALT; 41 different words r, length up to 21; the sequence (m mod 3, r) is not eventually periodic. This fits the wiki picture of a lottery with a reset of r again and again.

<img src="diagrams/1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LE---.png" alt="space-time diagram" height="350">

</details>

<a id="52"></a>
## 🟩 [52](#t52). `1RB0LC_1RC1RF_1LD0RA_1LE0LD_1RC0LA_0LA---` (class C)

<details><summary>show / hide</summary>

- **Never halts**: open [PR 79](https://github.com/ccz181078/busycoq/pull/79) by Dahoas (17 Nov 2026), proof of nonhalting; holdout #58. Together with [45](#45) (same table, other start), both machines are covered by open PRs.

- **Same table as no. [45](#45), other start state (13 Nov 2026).** No. 52 is no. 45 started in state D. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 11 levels, 28 phases, mean factor 1.61 (sd 0.30); level starts: 8 26 32 42 83 160 244 322 539 860 941
- verdict: no clear single-block Bell configuration found
- diagram: 495,177 steps, tape width 1001 cells
- **Structure (8 Nov 2026).** Tools: `scan/m52/`. At left records in state E the tape is a stack of 3-cell blocks, e.g. `010^x 011 001^y 000 100^z …`. In a sweep x grows by 2 and y falls by 1. When a level chain starts from `010 100^z`, it uses up z in steps of 2, 6, 21, 81, 321, 1281, 5121, … (about 5·4^k) for counters 2, 10, 40, 160, 640, 2560, …; when z runs out, the rest is passed on and the stack is rebuilt. This is the "stack of counters drained by a level chain" of the Holdout Guide (#58).
- **Halting values.** `z52.c` builds `010 (100)^z 1` (nothing behind) for z = 1 … 1712 and simulates up to 400·z² steps: HALT exactly for **z = 17, 44, 285, 712**, one value in each level range [8, 29), [29, 110), [110, 431), [431, 1712) (602 cases were not decided within the step limit; `z52_1_1712.txt`). With other blocks behind (`zb52.py`) these z did not halt within 3·10⁷ steps, so a HALT needs an exact z with an (almost) empty stack.
- **Run.** `ev52.c` simulates directly to 1.1·10¹¹ steps (`ev52.txt`): 15 level-chain starts, z = 24, 70, 38, 4, 350, 966, 744, 520, 1190, 4658, 11,790, 15,522, 11,792, 35,958, 181,130; six of them with an empty stack. None is a halting value.
- **Assessment (estimate).** One halting value per level of width about 0.75·z gives a chance of about 1.3/z per empty-stack event, and these events come about once per growth of z by a factor 2.5 to 5. As for no. 16 the sum converges: summed from the start about 8 %, after 10¹¹ steps (z ≈ 2·10⁵) about 10⁻⁵, and after the 2.9·10⁷⁹ steps of the guide (z ≈ 10³⁹) about 10⁻³⁹. **HALT unlikely**; exact macro rules for the stack would be needed to make this a measurement.
- **How PR 79 proves it (18 Nov 2026), and what we missed.** The proof does not estimate a chance. (1) A Rocq-verified macro executor on the stack of 3-cell blocks (`110`, `001` repeated, counters as binary numbers) runs 595,860 macro steps from the blank tape to a configuration `p60Cfg(a, b)` with numbers of about 100 digits. (2) From there a symbolic rule `p60Cfg(a, b) → p60Cfg(4(a − b), 4b)` is applied about 1.2·10¹⁷ times, and a 2,083-step symbolic collapse leads into an **attractor**: a one-parameter family `attractorCfg(n)` with `attractorCfg(n) → attractorCfg(256n + 54 − 180m)` (a symbolic 642-step cycle) and an invariant. The attractor is closed, so the machine never halts. PR 78 (no. 45) uses the same method; PRs 80, 85, 87 and 96 also use attractors.
  - **What we missed:** our analysis stopped at 1.1·10¹¹ direct steps and treated the run as a lottery. In fact the chaotic phase ends: after astronomically many steps the machine falls into a regular exponential cycle. To see this one needs an exact macro simulator with big integers that runs far beyond direct simulation, and a check whether the macro trace becomes periodic (same sequence of rules, parameters changing by a fixed linear map).
  - **Lesson for other candidates:** with an exact macro simulator, run it far and test for an eventually periodic trace; if one is found, the attractor gives a proof (closed family + finite prefix). Tested for no. 38 (`fast38.py`, 150,000 levels): no periodic pattern in the number of bells per level, so 38 looks truly chaotic. Candidates whose analysis also shows a stack of counters (possible candidates for the same method): 30, 44, 51 (and 73, where the stack has not settled so far).

<img src="diagrams/1RB0LC_1RC1RF_1LD0RA_1LE0LD_1RC0LA_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="53"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [53](#t53). `1RB1RE_1LC1RE_---1LD_1LE0LB_0RF0LD_1RD1RA` (class C)

<details><summary>show / hide</summary>

- **Comparison with no. [85](#85) (22 Nov 2026, `m53/vs85/`).** Nos. 53 and 85 have the same rows C–F and differ in A1 (53: `1RE`, 85: `0RF`) and B0 (53: `1LC`, 85: `0LC`).
  - Events as for no. 85: state E on a 0, blank to the left. Short configurations: P(a) = `(10)^a 1`, Q(a, b) = `(10)^a 11100 (10)^b 1`, R(a, b) = `(10)^a 11101100 (10)^b 1`. Exact rules (`rules53.py`, checked on 3,539 synthetic starts a < 60, b < 30, no mismatch):
    - P(a): a odd → P((3a + 5)/2); a even → R(a/2 − 1, a − 1).
    - Q(a, b): a even → P(3a/2 + b + 3); a = 1 → **HALT**; a odd ≥ 3, b odd → Q((a − 3)/2, a + (3b + 5)/2); a odd, b even → a list with more long segments.
    - R(a, b): a even → Q(a/2 + 2, a + b); a = 1 → **HALT**; a odd ≥ 3 → a list with more long segments.
  - **Same as 85:** the rule for P(a), a odd, is the rule of no. 85 for A(a), a even (A(a) = P(a − 1)): A(a) → A(3a/2 + 2).
  - **Different from 85:** no. 85 stays in a closed family of two numbers A(a), B(a, b), and it halts when a = 2ᵏ − 3, for numbers of any size (a Collatz-like question). No. 53 is not closed: Q(a odd, b even) and R(a odd) build lists with 3 or 4 long segments, which later collapse again to P (e.g. P(4263) at step 39,921,319). In the real run up to 1.9·10¹⁰ steps, 31 of 44 events are P, Q or R, 13 are longer lists (`real53.txt`). No. 53 halts only when a first counter is 1 (Q(1, b), R(1, b)), i.e. only while numbers are small, in line with the halting tests below.
  - So the two machines are related in their tables and share one rule, but the halting mechanisms differ: 85 is a number lottery at every size, 53 is a convergent lottery of small counters.
- scan: 9 levels, 146 phases, mean factor 1.66 (sd 0.30); level starts: 8 12 15 17 46 57 136 247 471
- verdict: no clear single-block Bell configuration found
- diagram: 488,651 steps, tape width 1001 cells
- **Structure (9 Nov 2026).** Tools: `scan/m53/`, `scan/mgen/`. No. 53 has the same C–F rows as no. 85. The tape grows to the right (the scripts use the mirrored machine). At the level starts (state A at the end of the tape) the tape is `(1011)^a` followed by a few short pieces and up to three further long segments `(0111)^b`, `(1110)^c`, `(1011)^d`. Their lengths are roughly proportional, a ratio of about 20 between neighbouring segments. Several counters, no single-number level map.
- **Run.** Accelerated simulator (40-cell blocks): up to 10³⁰⁰ steps, no HALT (`ph53A.txt`; direct level starts up to 1.9·10¹⁰ steps in `ev53A.txt`).
- **Halting tests.** No. 53 does halt from simple configurations of its own form: `(1011)^a 1` (state A) halts for a = 2, 6, 7, 8, 10, 13, 14, 16, 17, 19, 21, 23, 25, 26, 27, 30, 34, 40, 41, 47, 50, 55, 60, 62, 70, 74, 80, 89, 100 (29 of the a ≤ 100), always within about 3·10⁷ steps. For 100 ≤ a < 400 it was 4 of 40 (within about 10⁹ steps). For 1,000 ≤ a < 4,000 it was 0 of 40, with runs up to 10³⁰ steps or the time limit (`hit53b.py`, `h53_*.txt`). The real run passes `(1011)^11 1`, `(1011)^31 1`, `(1011)^157 1`, `(1011)^296 1`, `(1011)^4799 1`, all non-halting values. A direct test with changed repeat counts (`famgen.py`, 150 runs × 3·10⁸ steps) gave 14 HALTs, all from the small templates.
- **Assessment (estimate).** A true lottery, but the chance falls quickly with size: about 30 % per start for a ≤ 100, about 10 % for a in the hundreds, below a few percent for a in the thousands. A HALT, if it comes, comes early in a start. After 10³⁰⁰ steps the segments have about 10¹⁰⁰ cells, so the remaining chance is very small, probably convergent. **HALT unlikely, but not excluded; no proof route known.**
- **Events and the halting mechanism (10 Nov 2026, `scan/m53/ev53.py`, `nextev.c`).** Mirrored machine. At the E-events (state E, head at the end of the tape) the tape is a short list of long segments `(1011)^a`, `(1110)^b`, … with short separators (`(10)^3 1 1 0`, `(10)^4 1 (10)^3 1 (10)^3`, …).
  - The main segment grows by 3/2 per event, and new segments are born with a size proportional to it (about a/2 … a/30).
  - From the simple start `11011 0 (1011)^a 1`, every HALT seen came right after an event whose last segment was **small** (count about 3 to 5). Examples: a = 39 ends with `(1011)^5 1`, a = 29 with `(1110)^3 1^3`.
- **Halting chance by size (`hit53d.py`).** Starts `11011 0 (1011)^a 1` with random a, run until the size has grown by a factor of about 10⁶ (about 34 events):

  | start size a | HALT |
  |---|---|
  | 10 … 99 | 21 of 60 (35 %) |
  | 100 … 999 | 4 of 60 (7 %) |
  | 1,000 … 9,999 | 0 of 60 |
  | 10,000 … 99,999 | 0 of 40 |

  Almost all HALTs come within the first few events (a = 720 is the latest: after about 10¹⁶ steps). Together with the 120 perturbed late starts without HALT, the chance falls at least like a^−0.7.
- **Assessment (10 Nov 2026, estimate).** No. 53 halts only while a segment is still small. The real run passed through the small sizes without halting, and at 10³⁰⁰ steps its segments have about 10¹⁰⁰ units. With a^−0.7, the remaining chance is of the order 10⁻⁷⁰: practically 0, a convergent lottery like no. 16. A proof would have to show that the family "all segments ≥ N₀ with these separators" is closed and never halts: plausible, but not done.

<img src="diagrams/1RB1RE_1LC1RE_---1LD_1LE0LB_0RF0LD_1RD1RA.png" alt="space-time diagram" height="350">

</details>

<a id="54"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [54](#t54). `1RB1RF_1LC---_1LE1RD_1RA0RC_0LF0LA_0LD0RB` (class C)

<details><summary>show / hide</summary>

- **Same table as no. [46](#46), other start state (13 Nov 2026).** No. 54 is no. 46 (mirrored) started in state F. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- scan: 10 levels, 49 phases, mean factor 1.53 (sd 0.30); level starts: 12 20 46 52 58 124 135 262 288 564
- level analysis: Bell type `LA` with left part `02`, 9 levels; n: 31 47 111 127 255 1135 3551 6111 12303; ratios: 1.516 2.362 1.144 2.008 4.451 3.129 1.721 2.013; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 754,212 steps, tape width 1001 cells

<img src="diagrams/1RB1RF_1LC---_1LE1RD_1RA0RC_0LF0LA_0LD0RB.png" alt="space-time diagram" height="350">

</details>

<a id="55"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [55](#t55). `1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB1LF 0RC1RD 1LA1LD 1LE0RA ---1LC 0LA1LA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA)
- **Related to no. [50](#50) (22 Nov 2026).** Renamed (A→E, B→A, C→D, D→B, E→C), no. 55 is `0RD1RB_1LC0RE_---1LD_1LE1LB_1RA1LF_0LE1LE` started in state E; it differs from no. 50 only in A0 (`1RB` → `0RD`) and D0 (`0RA` → `1LE`). Same kind of map (difference plus factor, HALT when the two numbers are nearly equal).
- **BusyBeaverWiki article:** [1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA](https://wiki.bbchallenge.org/wiki/1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA)

- scan: 10 levels, 26 phases, mean factor 1.48 (sd 0.32); level starts: 12 14 16 52 70 134 176 226 366 420
- level analysis: Bell type `LA` with left part `01 12 01`, 2 levels; n: 4 9; ratios: 2.250; 1 different tails
- verdict: no clear single-block Bell configuration found
- diagram: 905,251 steps, tape width 1001 cells

- **Analysis (22 Nov 2026, `m55/`), based on the wiki rules of Marco Dos Santos (found with Gemini, paper "At the Limits of Computability"; Lean-verified there).** C(a, b) = `0^inf 110 A> 11^a 0 1^b 0^inf`, b ≥ 6; start C(0, 9) after 74 steps. Simplified rules (wiki):
  - b = 2k + 6 even: a = 0 → C(k + 1, 9); a = a₁ + 1: k ≤ a₁ + 3 → C(a₁ − k + 4, 6k + 12); k = a₁ + 4 or a₁ + 5 → **HALT**; k ≥ a₁ + 6 → C(k − a₁ − 5, 6a₁ + 39).
  - b = 2k + 1 odd: k > a → C(k − a, 6a + 6); a = k or k + 1 → **HALT**; a ≥ k + 2 → C(a − k − 1, 6k + 9).
  - **Check:** the simplified rules agree with the machine on all 2,160 synthetic starts a < 40, 6 ≤ b < 60 (`syn55.c`), including all HALT cases.
  - Orbit: C(0,9), C(4,6), C(7,12), C(7,30), C(1,75), C(36,12), C(36,30), C(27,84), C(8,195), C(89,54), C(68,156), C(3,441), C(217,24), … — a subtractive (Euclid-like) map with factor 6, like no. [50](#50): HALT needs a and b/2 to come within 1 or 2 of each other.
  - **Run** (`fast55.py`): 2,000,000 events without HALT (b then has about 184,000 digits). Heuristic chance about 2/max(a, b/2) per event; after max > 10⁵ about 10⁻⁴ in total. **Cryptid**, very probably nonhalting (the wiki: "probvious behavior not yet analyzed").

<img src="diagrams/1RB1LF_0RC1RD_1LA1LD_1LE0RA_---1LC_0LA1LA.png" alt="space-time diagram" height="350">

</details>

<a id="56"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [56](#t56). `1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD` (class C)

<details><summary>show / hide</summary>

- Wiki: [1RB1LE 1LB1LC 1RD0LE ---0RB 1RF1LA 0RA0RD - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD)
- **BusyBeaverWiki article:** [1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD](https://wiki.bbchallenge.org/wiki/1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD)

- scan: 14 levels, 28 phases, mean factor 1.43 (sd 0.32); level starts: 10 24 27 31 35 51 57 61 73 102 204 224 349 1056
- level analysis: Bell type `RB`, 11 levels; n: 5 8 14 39 110 232 357 1064 1614 4539 13610; ratios: 1.600 1.750 2.786 2.821 2.109 1.539 2.980 1.517 2.812 2.998; 1 different tails
- verdict: needle-like: only 1 tail (all information in one number)
- diagram: 391,938 steps, tape width 1001 cells

- **Analysis (22 Nov 2026, `m56/rules56.py`), based on the wiki rules of Polygon (accelerated rules A1–A12 with step counts).** A(a, b, c, d, …) = `0^inf 1^a 0 1^b D> 1 0 1^c 0 1^d … 0^inf`; start A(0, 2, 0) after 7 steps.
  - **Check:** the rules with their step counts reproduce the real machine exactly for the first 26 events (up to step 14,585, A(49, 2, 60)): tape, head and state agree at every predicted step.
  - **HALT** only by rule A6: A(3, 0, c, …). The other halting rules (R11, R13) are unreachable. After the rules A3, A5, A8, A11, A9, A10, A12 the first entry is 0, 1 or 2; a = 3 with b = 0 needs rule A1 with b = 4k, v = 0 and a + k = 3, i.e. a very small b at the right moment.
  - **Run:** 1,068,193 events in 7 minutes without HALT; the tuple never has more than 5 entries (now 3), the entries have about 31,000 digits (needle-like, as found by our scan). b = 0 with a odd occurred 111,687 times, always with a = 1 (rule A3 from a = 4) or a = 7, 9 early, never a = 3.
  - Since b is a large "random" number, the chance of a small b with a = 3 is about 1/b per event: **cryptid**, very probably nonhalting.

<img src="diagrams/1RB1LE_1LB1LC_1RD0LE_---0RB_1RF1LA_0RA0RD.png" alt="space-time diagram" height="350">

</details>

## Candidates 57–108: Bell-like holdouts from the BB6 sheet (for later analysis)

Nos. 57–108 are all machines classified "Bell-like" in the community BB6 sheet that are still in the holdout list (`holdouts_623.txt`) and were not among nos. 1–56. They are taken over from the sheet without own analysis; they are not in `bell_candidates.txt`. The space-time diagrams start from the blank tape (time downwards) and stop after 10 Bell levels, 2e7 steps or a tape width of 1000 cells.

<a id="57"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [57](#t57). `1RB1RC_1LC1LE_1RA1RD_0RF0RE_1LA0LB_---1RA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1RC 1LC1LE 1RA1RD 0RF0RE 1LA0LB ---1RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RC_1LC1LE_1RA1RD_0RF0RE_1LA0LB_---1RA)
- BB6 sheet: row 1057, **CRYPTID**, Bell-like, notes: A variant of Hydra and Antihydra
- diagram: 248,932 steps, tape width 1001 cells

<img src="diagrams/1RB1RC_1LC1LE_1RA1RD_0RF0RE_1LA0LB_---1RA.png" alt="space-time diagram" height="350">

</details>

<a id="58"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [58](#t58). `1RB0LD_1RC1RF_1LA0RA_0LA0LE_1LD1LA_0RB---` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LD 1RC1RF 1LA0RA 0LA0LE 1LD1LA 0RB--- - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LD_1RC1RF_1LA0RA_0LA0LE_1LD1LA_0RB---)
- **Same table as no. [68](#68), other start state (13 Nov 2026).** No. 58 is no. 68 (mirrored) started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1058, **CRYPTID**, Bell-like, notes: Antihydra-like cryptid, probviously nonhalting
- diagram: 450,585 steps, tape width 1001 cells

<img src="diagrams/1RB0LD_1RC1RF_1LA0RA_0LA0LE_1LD1LA_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="59"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [59](#t59). `1RB1RA_0LC1LE_1LD1LC_1LA0LB_1LF1RE_---0RA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1RA 0LC1LE 1LD1LC 1LA0LB 1LF1RE ---0RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RA_0LC1LE_1LD1LC_1LA0LB_1LF1RE_---0RA)
- BB6 sheet: row 1059, **CRYPTID**, Bell-like, notes: Antihydra. Part of Category 1
- diagram: 564,453 steps, tape width 1001 cells

<img src="diagrams/1RB1RA_0LC1LE_1LD1LC_1LA0LB_1LF1RE_---0RA.png" alt="space-time diagram" height="350">

</details>

<a id="60"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [60](#t60). `1RB1RA_0RC1RC_1LD0LF_0LE1LE_1RA0LB_---0LC` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1RA 0RC1RC 1LD0LF 0LE1LE 1RA0LB ---0LC - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RA_0RC1RC_1LD0LF_0LE1LE_1RA0LB_---0LC)
- BB6 sheet: row 1061, **CRYPTID**, Bell-like, notes: One of (canonical) collection of 16 probviously halting tetrational cryptids
- diagram: 703,225 steps, tape width 1001 cells

<img src="diagrams/1RB1RA_0RC1RC_1LD0LF_0LE1LE_1RA0LB_---0LC.png" alt="space-time diagram" height="350">

</details>

<a id="61"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [61](#t61). `1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB--- 0RC0RE 1RD1RF 1LE0LB 1RC0LD 1RC1RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA)
- **Same table as nos. [51](#51), [71](#71), [93](#93), other start state (13 Nov 2026).** No. 61 is no. 51 (mirrored) started in state F; no. 71 started in state F; no. 93 started in state F. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

Wiki: [1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA)

- **Same table as [no. 51](#51):** no. 51 is this machine started in state D (normal form `1RB0RE_1LC0RA_1LA1LD_1LC1LF_0LC0LB_1LE---`), a different trajectory and a separate holdout. Our macro rules and the comparison with the wiki analysis are in the section of no. 51.

- BB6 sheet: row 1062, **CRYPTID**, Bell-like, notes: Probviously halting cryptid
- diagram: 158,016 steps, tape width 1001 cells

- **Macro analysis (13 Nov 2026, `m44/first51.py`, `m44/orbit_start.py`).** This is the table of no. 51 started in state F. From the blank tape it reaches the macro configuration C(12, [6]) after 111 steps of no. 51 (the model C(m, r) with the memory word r, see [no. 51](#51)). From there the exact macro rules of no. 51 apply unchanged. The run was followed for 400 macro steps (m up to 161 digits, about 10^320 TM steps): no HALT. r is reset to empty again and again, and every reset is a new "lottery ticket" with the same 108-step halting path as for no. 51. Closest approach: 103 macro steps from HALT (macro step 192, r = [1, 1]). So the estimate of no. 51 applies: about 3^−80 per reset (wiki), halting time around 10^10^38; probviously halting, out of reach for simulation.

<img src="diagrams/1RB---_0RC0RE_1RD1RF_1LE0LB_1RC0LD_1RC1RA.png" alt="space-time diagram" height="350">

</details>

<a id="62"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [62](#t62). `1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE` (analysed 8 Nov 2026)

<details><summary>show / hide</summary>

- Wiki: [1RB0LD 1RC1RA 1LD0RB 1LE1LA 1RF0RC ---1RE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE)
- BB6 sheet: row 1064, **CRYPTID**, Bell-like, notes: Probviously halting cryptid
- BusyBeaverWiki: [1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE](https://wiki.bbchallenge.org/wiki/1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE) (analysis by mxdys, 30 Jul 2025; rules proved in Rocq and Lean)
- **Exact macro rules (8 Nov 2026).** Tools: `scan/m62/`. At every right record in state C the tape is `1^c 0 (01)^b [11] 0` (state (c, b, t), t = 1 if the tail `11` is present). One cycle lowers c by 1:
  - t = 0, b odd: (c, b, 0) → (c−1, (3b+1)/2, 0); t = 0, b even: → (c−1, 3b/2+1, 1);
  - t = 1, b odd: → (c−1, (3b+3)/2, 0); t = 1, b even: → (c−1, 3b/2+2, 1);
  - at c = 0: **HALT if b is odd**; if b is even a new phase starts with (3b+2+2t, 0, 0).

  Checked: `test62.py` compares the rules with direct simulation on 600 built tapes (c ≤ 4, b < 60, all t), and `cchk.c` follows the real run by direct simulation to 6·10¹⁰ steps (`cchk62_1e11.txt`), through the reset to c = 227,098. This is the same system as on the BusyBeaverWiki in other coordinates.
- **Phases.** The run passes (2, 3, 0) → reset c = 26 → reset c = 227,098 at about 2·10¹⁰ steps. `phase62.py` iterates phase 3 with exact big integers in 7 seconds: it ends after about 10^80,000 steps with an even b of 39,991 digits, so **no HALT**, and phase 4 starts with c ≈ 10^39,991. Each phase multiplies the step count by about 2.25 per cycle, so phase 4 ends after about 10^(10^39,991) steps.
- **Assessment.** HALT can only happen at a phase end, and there the parity of b behaves like a coin toss: chance ½ per phase, so the machine is "probviously halting". But the next chance comes only after about 10^(10^39,991) steps, far beyond any simulator. A decision needs a proof, not a simulation. Marked red (8 Nov 2026).
- diagram: 493,812 steps, tape width 1001 cells

<img src="diagrams/1RB0LD_1RC1RA_1LD0RB_1LE1LA_1RF0RC_---1RE.png" alt="space-time diagram" height="350">

</details>

<a id="63"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [63](#t63). `1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LC 1LC0RD 1LF1LA 1LB1RE 1RB1LE ---0LE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE)
- BB6 sheet: row 1065, **CRYPTID**, Bell-like, notes: Probviously halting tetrational cryptid
- diagram: 1,197,908 steps, tape width 1001 cells
- **BusyBeaverWiki article:** [1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE](https://wiki.bbchallenge.org/wiki/1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE). Racheline: probviously halting tetrational cryptid, it "uses the hydra map", lower bound for the halting time about 10^10^120395, chance about 1/4 per exponentiation. mxdys (21 Sep 2025): equivalence class of 3 machines, `1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE`, `1RB1LA_1LC0RE_1LF1LD_1RB0LC_1LB1RA_---0LA`, `1RB1LA_1LC0RE_1LF1LD_0RA0LC_1LB1RA_---0LA`. Our no. [98](#98) is not in this class. Lean-verified local rules by Opus 4.7 / DrDisentangle ("5-step bump family").
- **Related to no. [98](#98) (22 Nov 2026, `m63/`).** Renamed (A→D, B→B, C→C, D→E, E→A, F→F), no. 63 is `1RB1LA_1LC0RE_1LF1LD_1RB0LC_1LB1RA_---0LA` started in state D (this is the second member of mxdys' class). It differs from no. 98 (`1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA`) only in D0 (63: `1RB`, 98: `1RE`).
  - In the configurations C(a, b, c, d) of the wiki rules for no. 98 (see chapter 98), the renamed no. 63 has the **same inner loop** C(a + 2, b, c, d) → C(a, b + 3, c, d) (all 3,072 synthetic starts a < 12, b < 16, c < 8, d ∈ {3, 6}, `m63/checkC.py 63r`; no mismatch for a ≥ 2) and the same pass C(a, b, c + 2, d) → C(a + b + 3, 3, c, d) for a ≤ 1 (98: a + b + 4).
  - The turnaround at the left end is **shifted by one cell**: no. 63 with a = 1 acts exactly like no. 98 with a = 0 (same results, same HALT cases), and no. 63 with a = 0 is a further case (left block empty) that no. 98 does not have. So the parities that decide each round, and with them the halting lottery, are different.
  - Real run (left events, `m63/evL.c`): at the start of each round the tape is `1^f 0 1^n (0 1)^k …` with f = 3 or 4; per event n → (3n + c₀)/2 with a small constant c₀ (8 … 20, depending on f and the parity of n) and k → k − 2. Round lengths (start values of k): no. 63: 1, 3, 11, 60 (the round with k = 60 is still running at 3·10¹⁰ steps); no. 98: 2, 5, 23, 1137.
  - **Same mechanism as no. 98:** a counter c counted down by 2 per pass of a hydra-like map n → about 3n/2, a reset c ≈ b/2 at the end of each round (so the rounds grow tetrationally), and a HALT chance of about 1/4 at each round end. Both machines are tetrational, probviously halting lotteries; the real runs differ.

<img src="diagrams/1RB0LC_1LC0RD_1LF1LA_1LB1RE_1RB1LE_---0LE.png" alt="space-time diagram" height="350">

</details>

<a id="64"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [64](#t64). `1RB0RE_1LC1LD_0RA0LD_1LB0LA_1RF1RA_---1LB` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0RE 1LC1LD 0RA0LD 1LB0LA 1RF1RA ---1LB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RE_1LC1LD_0RA0LD_1LB0LA_1RF1RA_---1LB)
- BB6 sheet: row 1066, **CRYPTID**, Bell-like, notes: Probviously halting tetrational cryptid
- diagram: 282,270 steps, tape width 1001 cells

<img src="diagrams/1RB0RE_1LC1LD_0RA0LD_1LB0LA_1RF1RA_---1LB.png" alt="space-time diagram" height="350">

</details>

<a id="65"></a>
## 🟩 [65](#t65). `1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF` (HALTS, decided 29 Nov 2026)

<details><summary>show / hide</summary>

- Wiki: [1RB1RE 1LC1LD ---1LA 1LB1LE 0RF0RA 1LD1RF - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF)
- BB6 sheet: row 1067, **CRYPTID**, Bell-like, notes: Probviously halting tetrational cryptid
- BusyBeaverWiki: [1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF](https://wiki.bbchallenge.org/wiki/1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF)
- diagram: 181,696 steps, tape width 1001 cells
- **Exact rules (10 Nov 2026).** Tools: `scan/m65/` (`f65.py`, `map65.py`). In the mirrored machine, at every A-event the tape is `(01)^a 1^b`. Rules, checked by direct simulation for all a < 140, b < 12 (1,656 cases):
  - b ≥ 4: (a, b) → (⌊(3a+8)/2⌋, b − 4)
  - b = 3: (a, 3) → (⌊(3a+6)/2⌋, 0)
  - b = 2: (a, 2) → (2, 3a + 3 − (a mod 2))
  - b = 1: **HALT**
  - b = 0: a even → (2, 3a); a odd → **HALT**
- **Cycles.** Every cycle starts with a = 2 and some B. It runs ⌊B/4⌋ steps of the fixed Hydra-like sequence s₀ = 2, s_{i+1} = ⌊(3s_i + 8)/2⌋ (2, 7, 14, 25, 41, 65, 101, …), and B mod 4 together with the parity of the end value decides HALT or the next B ≈ 3·s_⌊B/4⌋.
  - Since a run of ⌊B/4⌋ steps multiplies by about 1.5^(B/4), the growth is tetrational.
  - Real run: B = 6, 23, 300, then B = 459,271,258,863,234 (≡ 2 mod 4, from s₇₅ = 153,090,419,621,078, even).
  - This agrees with the analysis on the BusyBeaverWiki: B(1) → B(7) → B(24) → B(301) → B(459271258863235), same values with an offset of 1.
- **The next cycles.**
  - *Current cycle* (B ≡ 2 mod 4): it ends without HALT, after t = 114,817,814,715,808 steps of s. The next B is 3·s_t + 3 − (s_t mod 2), which is ≡ 1 or 3 (mod 4), never 0 or 2.
  - *Cycle after that:* with B ≡ 1 the machine halts at its end, with B ≡ 3 it halts if the end value is odd. If the residues of s behave like fair coins, the chance of a HALT at the end of that cycle is **3/4**. This is consistent with the B-rules on the wiki.
  - *To decide it:* one would need s_t mod 4 for t ≈ 1.15·10¹⁴, the same kind of computation as the TM2 run (parity of a ×3/2 sequence), but about 115× as many steps. With pruning, the largest number would be about 4·10¹³ bits (≈ 5 TB), and the time roughly 10⁴ × the TM2 run.
  - Even then, the HALT would come only after the following, tetrationally long cycle (about 10^(10^13) TM steps and more).
- **Cycle table and Markov chain (10 Nov 2026, `scan/m65/markov65.py`).** The end of a cycle depends only on r = B mod 4 and on a = s_t mod 8 (t = ⌊B/4⌋). Table (next B mod 4, or H = HALT), checked with 50 values of the higher bits each:

  | r = B mod 4 | a≡0 | a≡1 | a≡2 | a≡3 | a≡4 | a≡5 | a≡6 | a≡7 |
  |---|---|---|---|---|---|---|---|---|
  | 0 | 0 | H | 2 | H | 0 | H | 2 | H |
  | 1 | H | H | H | H | H | H | H | H |
  | 2 | 3 | 1 | 1 | 3 | 3 | 1 | 1 | 3 |
  | 3 | H | 0 | 2 | H | H | 2 | 0 | H |

  - *Uniform bits:* the low bits of s are equally distributed; s_t mod 8 for 1,000 < t ≤ 200,000 gives each value 12.4–12.6 %.
  - *Markov chain on r:* from r = 0 → 0 (¼), 2 (¼), H (½); r = 1 → H; r = 2 → 1 (½), 3 (½); r = 3 → 0 (¼), 2 (¼), H (½). HALT is the only absorbing state, so the machine halts with probability 1 under this model.
  - *Real run:* r = 2, 3, 0, then 2 for the current cycle B = 459,271,258,863,234.
  - *From the current cycle (r = 2)*, the cycle ends are numbered with the current one as end 1:

    | cycle end | HALT there | cumulative |
    |---|---|---|
    | 1 (current) | 0 | 0 |
    | 2 | 75 % | 75 % |
    | 3 | 6 % | 81 % |
    | 4 | 11 % | 92 % |
    | 5 | 3.5 % | 96 % |
    | 10 | | 99.9 % |

    Expected: 2.6 cycle ends including the current one. Every cycle is tetrationally longer than the one before, so even end 2 lies at about 10^(10^13) TM steps and more.
- **Assessment (10 Nov 2026).** A tetrational cryptid, "probviously halting": each cycle with B ≢ 2 (mod 4) halts with chance ½ to 1. Not decidable by simulation and not provable either way with current methods.
- **Update 29 Nov 2026: the machine halts.** Decided by Yeyito777 ([bbchallenge-discoveries, `bb6-hydra-point`](https://github.com/Yeyito777/bbchallenge-discoveries/tree/main/bb6-hydra-point), release [v4](https://github.com/Yeyito777/bbchallenge-discoveries/releases/tag/v4) "the hydra point"; announced on Discord: "(114e12 TM) halts").
  - *Result:* with H(n) = ⌊3n/2⌋ and m = 114,817,814,715,809, H^m(10) is **odd** (H^m(10) mod 2⁶⁴ = `0x09fe79b53711fae7`), and odd means HALT.
  - *Proofs:* Rocq 8.20.1, closed, without axioms. `hydra_point_halts` shows that this bit decides halting: Racheline's rules are proved from the transition table, and the rounds B(1) → B(7) → B(24) → B(301) → B(459271258863235) → B(2·H^m(10) − 20) are chained. `hydra_point_from_run` shows that the identities checked in the run give this bit.
  - *Computation:* 94 hours on one AWS i8ge.48xlarge (192 cores, 1.5 TB RAM), 25–29 Nov 2026, about $295. Only the low 64 bits of the final value were kept. An end-to-end certificate over all steps in 16 segments, checked modulo 4 random 61-bit primes, gives an error probability below 2.7·10⁻¹⁷. The work was done by AI agents (Claude) and, by the authors' own statement, has not yet been reviewed by a human.
- **Comparison with our analysis (10 Nov).** Our analysis was correct:
  - *Same numbers:* our s_i are exactly H^i(10) − 8 (s₀ = 2 ↔ 10, 7 ↔ 15, 14 ↔ 22, …), and our B values are the wiki's minus 1. Our next-B formula 3·s_t + 3 − (s_t mod 2) with t = 114,817,814,715,808 equals their 2·H^(t+1)(10) − 20 (minus 1) in both parity cases.
  - *Same decision:* we said the current cycle (B = 459,271,258,863,234) ends without HALT, and that the cycle after it is decided by s_t mod 4 for t ≈ 1.15·10¹⁴. That is exactly the bit computed: H^(t+1)(10) odd ⇔ next B ≡ 1 (mod 4) in our numbering, and our table gives HALT for r = 1 at the end of that cycle, for every value of a.
  - *Probability:* in our coin model the halting branch had probability ½ (r = 1); with the sub-branch r = 3 and an odd end value, the total was ¾. The real run took the certain branch r = 1, so the machine halts at **cycle end 2**, the end of the fifth round.
  - *Cost estimate:* we expected about 5 TB for the largest number; the real run needed 1.5 TB of RAM plus NVMe storage, because it kept only the low bits (locality of H^k mod 2^w).
  - *Halting time:* as we said, the HALT comes only at the end of this tetrationally long cycle. That cycle runs about B/4 ≈ ½·H^m(10) inner steps, and H^m(10) has about 2·10¹³ decimal digits. So the step count is roughly 10^(10^(2·10¹³)).

<img src="diagrams/1RB1RE_1LC1LD_---1LA_1LB1LE_0RF0RA_1LD1RF.png" alt="space-time diagram" height="350">

</details>

<a id="66"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [66](#t66). `1RB0LC_0LC0RF_1RD1LC_0RA1LE_---0LD_1LF1LA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LC 0LC0RF 1RD1LC 0RA1LE ---0LD 1LF1LA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LC_0LC0RF_1RD1LC_0RA1LE_---0LD_1LF1LA)
- BB6 sheet: row 1068, **CRYPTID**, Bell-like, notes: Probviously halting tetrational cryptid, Part of Category 1
- diagram: 945,825 steps, tape width 1001 cells

<img src="diagrams/1RB0LC_0LC0RF_1RD1LC_0RA1LE_---0LD_1LF1LA.png" alt="space-time diagram" height="350">

</details>

<a id="67"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [67](#t67). `1RB1LD_1RC1RE_0LA1LB_0LD1LC_1RF0RA_---0RC` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1LD 1RC1RE 0LA1LB 0LD1LC 1RF0RA ---0RC - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LD_1RC1RE_0LA1LB_0LD1LC_1RF0RA_---0RC)
- BB6 sheet: row 1069, **CRYPTID**, Bell-like, notes: Probviously nonhalting cryptid, similar to Antihydra
- diagram: 511,588 steps, tape width 1001 cells

<img src="diagrams/1RB1LD_1RC1RE_0LA1LB_0LD1LC_1RF0RA_---0RC.png" alt="space-time diagram" height="350">

</details>

<a id="68"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [68](#t68). `1RB0LB_1LC0RE_1LA1LD_0LC---_0RB0RF_1RE1RB` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LB 1LC0RE 1LA1LD 0LC--- 0RB0RF 1RE1RB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LB_1LC0RE_1LA1LD_0LC---_0RB0RF_1RE1RB)
- **Same table as no. [58](#58), other start state (13 Nov 2026).** No. 68 is no. 58 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1070, **CRYPTID**, Bell-like, notes: Probviously nonhalting cryptid, similar to Antihydra
- diagram: 501,256 steps, tape width 1001 cells

<img src="diagrams/1RB0LB_1LC0RE_1LA1LD_0LC---_0RB0RF_1RE1RB.png" alt="space-time diagram" height="350">

</details>

<a id="69"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [69](#t69). `1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_---1RE` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1LE 0LC0LB 1RD1LC 1RD1RA 1RF0LA ---1RE - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_---1RE)
- BB6 sheet: row 1071, **CRYPTID**, Bell-like, notes: Tetrational cryptid (3/5 of becoming TC, 2/5 of halting), see source 2 for more exact chances and refinements, Part of Category 1
- diagram: 268,228 steps, tape width 1001 cells
- **BusyBeaverWiki article:** [1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_---1RE](https://wiki.bbchallenge.org/wiki/1RB1LE_0LC0LB_1RD1LC_1RD1RA_1RF0LA_---1RE): tetrational cryptid found by Racheline (30 Jul 2024), "the first discovered Cryptid which is neither probviously halting nor probviously non-halting"; estimate 3/5 translated cycler, 2/5 HALT. Rules (Racheline) with A(n + 6, m) = `0^inf <C (10)^n 1^m 0^inf`: A(2n, m) → A(3n, m − 3), A(2n + 1, m) → A(3n + 1, m − 2) (m ≥ 3); A(n, 1) = A(n + 1, 0); A(2n, 0) → translated cycler; A(2n + 1, 0) → A(6, 6n − 15); A(2n, 2) → HALT; A(2n + 1, 2) → A(6, 6n − 10); start A(6, 3). Formalized in Lean (rwst).
- **Check and analysis (22 Nov 2026, `m69/`).**
  - **Rules checked:** all 2,120 synthetic starts A(N, m), 7 ≤ N < 60, m < 40, agree with the wiki rules, including HALT and the cycler case (`check69.py`, `syn69.c`). A(2n, 0) goes to A(6, 0) = blank tape in state C, and C0 = D0 = `1RD`: the machine writes 1s to the right forever (translated cycler). The real run passes A(6, 3) → A(9, 0) → A(6, 9) → A(9, 6) → A(13, 4) → A(19, 2) → A(6, 44) … as in the wiki (`ev69.c`).
  - **Structure:** within a round, n grows by 3/2 per Bell and m falls by 3 (n even) or 2 (n odd); a round ends when m < 3. Then it halts, becomes a translated cycler, or starts a new round A(6, m') with m' ≈ 3n. Since n has grown by (3/2)^(m/2.5) in the round, the rounds grow tetrationally.
  - **Where the run is** (`orbit69.py`): round starts A(6, 9) at Bell 2, A(6, 44) at Bell 6, A(6, 16172) at Bell 24, A(6, m) with m of **1,139 digits** at Bell 6,481. The next round needs about m/2.5 ≈ 10¹¹³⁸ Bells; its outcome cannot be computed (Hydra-like parities, no acceleration known).
  - **Probabilities (fair-coin model):** with steps −3 / −2 equally likely, the round ends at m = 0, 1, 2 with probability 0.2, 0.4, 0.4 (exact for large m). With the parity of n as a coin: HALT 0.2 (m = 2, n even), translated cycler 0.3 (m ∈ {0, 1}, m + n even), new round 0.5. Over all rounds: **HALT 2/5, translated cycler 3/5**, as Racheline says. Each further round is decided with chance 1/2; four rounds have continued so far (chance 1/16).
  - **Not vampire-like in the practical sense:** a single round is already out of reach, so no estimate of the computing time to HALT can be given; it is a tetrational lottery (like nos. 63 and 98).

</details>

<a id="70"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [70](#t70). `1RB1RF_1LC1RD_1LA1LC_1RA0RE_1RD1LA_---0LE` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1074, Bell-like, notes: Simulated to 10^4600 steps, code with log reduction
- diagram: 361,348 steps, tape width 1001 cells
- No BusyBeaverWiki article (checked 22 Nov 2026).
- **Equivalent to no. [86](#86) started in state B (22 Nov 2026, `m70/`).** Renamed (A→B, B→C, C→D, D→A, E→E, F→F), no. 70 is `1RB0RE_1RC1RF_1LD1RA_1LB1LD_1RA1LB_---0LE`, started in state B (`m70/rel70.py`). It differs from no. 86 (`1RB0RE_1RC0RF_1LD1RA_1LB1LD_1RA1LB_---0LD`) in B1 (70: `1RF`, 86: `0RF`) and F1 (70: `0LE`, 86: `0LD`).
  - **Proof of the equivalence.** State F is entered only from B1. Let B read 1 at cell x. Both machines go right to x + 1 in state F. If F reads 0, both halt in the same step. If F reads 1, both write 0 and go back to x: no. 70 in state E, where cell x holds the 1 it has just written, and E1 = `1LB`; no. 86 in state D, where cell x holds the 0 it has just written, and D0 = `1LB`. So after 3 steps both have 1 at x, 0 at x + 1, and state B at x − 1. All other transitions are the same. Hence no. 70 (from A) and no. 86 started in B have the same configurations at every step and halt in the same step, if at all. Checked: the left events of both runs up to 3·10⁹ steps are identical, step numbers included (44,670 events), and `detour.c` finds the 3-step meeting at every tested use of B1.
  - **Relation to no. 86 itself (started in A).** The runs of no. 70 and no. 86 differ at first, but from step 352,753 (70) / 351,671 (86) on they are in lockstep: all 44,200 left events up to 3·10⁹ steps agree, with a constant step offset of 1,082, except for a short frozen part at the right end of the tape (70: `… |18| 8 |28| 4 |2| 4`, 86: `… |18| 8 |10| 8`; blocks of ones, |k| = k zeros). As long as the head does not use this right part, the two machines do exactly the same; when it reaches it, they can diverge.
  - **Structure (both).** At the left events (state A of no. 70 on a new leftmost cell) the tape is `1^x 000 1111 0^g 1^m …` with m = 11 or 23 and a stack of short blocks behind. In one Bell, x grows by 4,800 and the gap g shrinks by 3,200 per event; at the end of the Bell the new gap is about the final x, i.e. about 1.5 g: a 3/2 Bell, with a stack of small blocks that grows by one entry per Bell.
- **Bell macros and HALT analysis (22 Nov 2026, `m70/`).**
  - **Bell start** (state A on a new leftmost cell): S = `1 0^x 1^m 0^g₁ 1^b₁ 0^g₂ 1^b₂ …`, written 1 |x| m |g₁| b₁ |g₂| b₂ …; in the real run x = 6y. Inside a Bell the left block grows by 6 and the gap x shrinks by 4 per left event (the 3/2 Bell); `m70/syn70.c` runs from a Bell start to the next one (checked against the real run, e.g. 1 |840| 11 |20| 4 … → 1 |1254| 11 |8| 4 |16| 4 … in 406,814 steps, as in the run).
  - **Main rules** (checked on 1,500 random Bell starts, no mismatch, `m70/rule70.py`):
    - x ≡ 2 (mod 4), g₁ ≥ 7: S → 1 |3x/2 − 3| m + 12 |g₁ − 6| b₁ …
    - x ≡ 0 (mod 4), g₁ ≥ 5: S → 1 |3x/2 − 6| 11 |m − 3| 4 |g₁ − 4| b₁ … (a new entry is pushed onto the stack)
    - So m = 11 + 12j counts the Bells with x ≡ 2 since the last push, and g₁ is used up by 6 or 4 per Bell. A gap that becomes 0 merges two blocks (e.g. 23 + 4 = 27, 4 + 4 = 8). In y = x/6: y odd → (3y − 1)/2, y even → 3y/2 − 1.
  - **Borrow rules.** When g₁ is too small, the Bell end reaches into the stack: the next gap g₂ is decreased, b₁ changes by −2 or +4, and x' can jump (e.g. 1 |30| 11 |4| 4 … → 1 |114| 21 …). These cases were sampled (`grid*.py`) but not all fitted. They make the stack a long, irregular list: in the accelerated run (`stack70.py`, `mgen/msim.py`, heuristic loop skipping, 240 s) the stack has several hundred entries at about 10⁷⁶⁰ steps, with block sizes 2, 4, 6, 8, 9, 11, 12, 15, 21, … and gaps between 1 and about 100.
  - **HALT mechanism.** HALT needs A on a 1 with a 0 to its right (A1 = `1RF`, F0 undefined). In all observed cases this happens at the end of a rightward pass that meets a **block of length 1**.
    - 4,000 random Bell starts with all blocks ≥ 2 (`noone70.py`): no HALT. With blocks of length 1 allowed: 9 HALTs in 1,500 starts, every one with a block of length 1.
    - A block of length 1 can be created from a block of length 3 or 5 (8 of 5,000 random starts, `inv70.py`), and odd blocks shrink by 2 in some borrow cases (9 → 7, 11 → 9, with g₁ = 1 or 4 and x ≡ 2 mod 4).
    - **Real run:** no block of length 1, 3, 5 or 7 ever appeared in the stack (accelerated run to about 10⁷⁶⁰ steps; also 120 random realistic starts chained for up to 12 Bells, `chain70.py`: no HALT, no block of length 1). The BB6 sheet reports a simulation to 10⁴⁶⁰⁰ steps (nerdyjoe).
  - **Assessment (estimate).** A HALT would need an odd block of the stack (9, 11, 15, 21, … exist) to be shrunk step by step to 1, each step needing a small gap at the right moment. A lottery of this kind; not seen so far. **HALT unlikely.** A possible proof route: show that the set of stacks without blocks of length 1, 3, 5, 7 is closed under all Bell rules. This fails as stated (9 → 7 is possible), so a finer invariant would be needed. The same holds for no. [86](#86), whose run is in lockstep with this one.
- **On-the-fly macro simulator and halting chance (22 Nov 2026, `m70/macro70.py`).**
  - **Simulator.** State: Bell start (x, S) with S = [m, g₁, b₁, g₂, b₂, …] (every left event in state A whose first block is 1, except the inner events `1 |6| 4 …`). A rule is learned when it is needed for the first time: the Bell is simulated directly (`lev70.c`) for 5 small x of the same residue class mod M, with only a prefix of S on the tape; if the head reaches the next block, a longer prefix is used, if the fit fails, M is doubled. Every number of the result is fitted as an affine function of x and the step count as a quadratic one, from 2 (3) values, and checked on the others.
  - **Result: all learned rules have the same simple form.** x' = 3x/2 + c, and the new stack prefix and c depend only on x mod 12 and on a prefix of at most 4 pairs (gap, block) of S, never on x itself. Since x ≡ 0 (mod 6) in the run, only one bit enters per Bell: whether y = x/6 is even or odd. So the machine is a Hydra-like number y (y → about 3y/2) whose parity bits drive a rewriting system on the stack. There is no small complete rule list: the real run needed 2,260 different rules up to Bell 55,000 (their number still grows slowly); the simulator therefore creates them as needed (cache `rules70.pkl`).
  - **Checks.** The first 20 Bell starts agree with the direct simulation up to 3·10⁹ steps (tape and step numbers, `check_macro70.py`); the first 200 Bell starts agree exactly with the independent accelerated simulator `mgen/msim.py` up to 10⁷² steps (`check_msim70.py`).
  - **Run** (`run70.py`): 55,421 Bells in 100 s, about **10¹⁹⁵²⁰ steps**, no HALT (x then has 9,761 digits, the stack 30,815 entries). Per Bell the step count grows by a factor of about 10^0.35. The stack contains blocks 2, 4, 6, 8 and odd blocks ≥ 9 only; no block of length 1, 3, 5 or 7 ever appeared.
  - **Halting chance (estimate, as for the vampires).**
    - *Coin model* (`coin70.py`): the parity bit is replaced by a fair coin (the rules are used unchanged). 6.1 million Bells in 110 runs, from the start and from the state at Bell 55,421: **no HALT**. 95 % bound: below 5·10⁻⁷ per Bell.
    - *Chain to HALT* (`inject70.py`, `odd70.py`): HALT needs a block of length 1 that is then hit (injected 1 near the front: HALT in 61 of 1,005 runs of up to 400 Bells, about 6 %). A block 1 only arises from 3, 3 from 5, and so on; each shrink by 2 within 300 Bells after injection: 9 → 7: 1 of 226, 7 → 5: 3 of 201, 5 → 3: 3 of 206, 3 → 1: 4 of 221. New odd blocks 9 appear about 2·10⁻⁴ times per Bell (14 times 11 → 9 in 68,000 Bells). Product: about 2·10⁻⁴ · 4·10⁻³ · 1.5·10⁻² · 1.5·10⁻² · 1.8·10⁻² · 6·10⁻² ≈ **2·10⁻¹³ per Bell**.
    - **Result:** HALT with 50 % probability only after about **10¹² Bells (Bells)**, i.e. after about **10^(4·10¹¹) steps** (rough, the factors are small counts). From the coin model alone (safe lower bound for the median): at least 1.4·10⁶ Bells, about 10^490,000 steps. No proof either way (a parity-driven lottery like Hydra).
    - **Correction (22 Nov 2026): the rate looks stationary, so the model expects a HALT, as for the vampire TM2.** The number of Bells that touch odd stack blocks 9 or 11 stays at about 80–105 per 10,000 Bells over the first 73,722 Bells (`rate70.py`). With a constant rate of about 2·10⁻¹³ per Bell, the model gives HALT with probability 1, median about 3·10¹² Bells (Bells). The earlier wording "very probably nonhalting in practice" referred only to the astronomical step count and is withdrawn. Compared with TM2 (8.87·10⁻¹³ per Bell, median 7.8·10¹¹, HALT found at Bell 731,899,010,932): the same order of magnitude, but for no. 70 the rate is far less certain (the state is an unbounded stack, not a short word with a finite table; the factors of the chain rest on 1 to 4 observed events each), and a run to 10¹² Bells would need a fast program like `belldco` (x has about 0.18·N digits after N Bells, like k in TM2).
    - **Long-run estimator `m70/watch70.py` (22 Nov 2026).** In rounds (default 15 minutes) it continues the real macro run (about 80 % of the time; exact x, rules learned on the fly; a reversed stack makes a Bell cost independent of the stack length), then makes injection tests from the current real stack (an odd block 1, 3, 5, 7 or 9 at one of the first three stack positions, 300 coin Bells). It estimates rate = c₉ · q₉ · q₇ · q₅ · q₃ · h₁ (c₉: blocks 9 appearing among the first three stack blocks; q_v: P(a smaller odd block appears); h₁: P(HALT | block 1)), with 5/50/95 % quantiles, and tests stationarity (slope of log(dangerous Bells per 10,000 Bells) against log(Bell)). Report `m70/watch70_report.txt`, checkpoint `m70/watch70_state.pkl`; a restart continues (see `m70/README.md`).
    - **State after 1.1 h (9 rounds, 4,663,800 Bells, about 10^(1.6·10⁶) steps, x with 821,256 digits):** no HALT. Near the front: blocks 9 appeared 878 times, blocks 7 22 times, never 5, 3 or 1 (closest approach: 7). Injections: 9 → smaller 217/26,314, 7 → smaller 188/26,150, 5 → smaller 212/26,429, 3 → smaller 171/26,852, 1 → HALT 1,618/26,559. **Rate 3.5·10⁻¹⁴ per Bell (90 %: 2.7–4.5·10⁻¹⁴); 50 % HALT after about 2·10¹³ Bells, 99 % after about 1.3·10¹⁴ Bells (about 10^(7·10¹²) steps).** Stationarity slope −0.005 ± 0.007: constant. The estimate has moved between 1·10⁻¹⁴ and 1·10⁻¹³ during the first hour, so it is good to about a factor 3, not better.
    - **Fast C simulator `m70/sim70.c` (22 Nov 2026).** Same rules (learned on the fly by direct simulation, as in `macro70.py`), x updated in batches of 2,048 Bells (x_L = (3^L x + D)/2^L, only the low bits are needed inside a batch), no external library. Identical to the Python run at Bell 4,663,800 (x mod 2⁶⁴, bit length, stack and its hash). Speed: 4.66 million Bells in 4 s, 10⁸ Bells in about 19 minutes.
    - **Run to 101,732,856 Bells (about 10^(3.6·10⁷) steps, x with 59.5 million bits, stack 57 million entries):** no HALT. Near the front: blocks 9 19,943 times, blocks 7 464 times, **block 5 once (Bell 48,097,200)** — so the step 7 → 5 also happens in the real run (`m70/events70.txt`). Not yet 3 or 1. Rates in the real run: 9: 2.0·10⁻⁴ per Bell, 7: 4.6·10⁻⁶, 5: about 1·10⁻⁸ (one event); ratios 7/9 ≈ 2.3 %, 5/7 ≈ 0.2 % (one event). With the injection values for 5 → 3 (0.8 %), 3 → 1 (0.6 %) and 1 → HALT (6 %), this gives about 3·10⁻¹⁴ per Bell, the same as the estimate of `watch70.py`.
    - **Divide-and-conquer version `m70/sim70dc.c` (23 Nov 2026).** x as a GMP number, advanced as in `belldc` (m Bells = m/2 Bells on the low m/2 + 12 bits, one product with 3^(m/2), the other half; at the bottom 24 Bells on a 64-bit word); the deep part of the stack in an append-only file. Same check values at Bell 4,663,800 (also with spilling to disk and restart). Speed about 2.5 million Bells/s, almost constant (the stack work dominates, not x).
    - **Run to 1,461,896,091 Bells in 9 minutes (about 10^(5.1·10⁸) steps, x with 855 million bits, stack 821 million entries):** no HALT. Near the front: blocks 9 289,617 times, blocks 7 6,633 times, **blocks 5 18 times** (first at Bell 48,097,200; `m70/events70dc.txt`), no 3 or 1 yet. Rates: 9: 2.0·10⁻⁴, 7: 4.5·10⁻⁶, 5: 1.2·10⁻⁸ per Bell; ratios 7/9 = 2.3 %, 5/7 = 0.27 %. With 5 → 3 about 0.8 % (injections), a first block 3 is expected after about 10¹⁰ Bells. Continued to **2,334,311,323 Bells** (about 10^(8.2·10⁸) steps; 19 minutes in total, speed then 1.4 million Bells/s; stack 1.31·10⁹ entries, 5.1 GB of them on disk): 9: 462,215, 7: 10,370, 5: 26, still no 3.
    - **Compressed stack, `m70/sim70dz.c` (23 Nov 2026).** The deep stack is stored with 1 byte per entry and zlib: 0.28 bytes per entry instead of 4 (to 3·10⁸ Bells: 48 MB instead of 537 MB), same speed (87 s instead of 90 s to 3·10⁸ Bells, identical check values). **The deep stack is never read back:** even with only 4,096 entries kept in RAM, the run to 3·10⁸ Bells never needed a part of the stack that had left RAM, so the front of the stack never goes back more than a few thousand entries. Option `-d` therefore keeps no deep stack at all (it stops with a message if it should ever be needed). With it the limit for long runs is x (0.073 bytes per Bell) and time, not the stack.
    - **What a server run could do (estimate, 23 Nov 2026).** Reference: the TM2 run of Ahmer Raza (7.3·10¹¹ Bells in 24 h, 8 cores, 256 GB RAM, `belldco`).
      - *Program needed:* (1) x as in `belldco`: divide and conquer with FLINT on several cores, x on disk if needed, horizon pruning towards a fixed target (x grows by 0.585 bits per Bell, exactly as k in TM2); (2) a fast rule engine instead of the hash search: today one Bell costs about 0.3–1 µs (several hash lookups on the stack front plus statistics); the learned rules (about 80,000 so far) compiled into a fixed automaton on the stack front with direct table access, new rules only as exceptions; target about 30–100 ns per Bell on one core of its own, while the products use the other cores; (3) no deep stack (`-d`, it is never read back); (4) checkpoints and check values as in `belldco`, compared with `sim70dz`.
      - *Feasibility (rough):*

        | target | Bells | size of x | computing time (8 cores) | P(HALT up to there) |
        |---|---|---|---|---|
        | first block 3 | about 10¹⁰ | 0.7 GB | hours (already on a notebook) | – |
        | 10¹² | 10¹² | 73 GB | about 1.5 days | about 3 % |
        | median | 2·10¹³ | 1.5 TB | about 1–2 months | 50 % |
        | 99 % | 1.3·10¹⁴ | about 10 TB | about 8–12 months | 99 % |

        Basis: the cost for x grows about like N·log²N; the median is about 27 times the TM2 run, i.e. about 34 times its 24 hours. This holds only if the rule engine stays below about 150 ns per Bell.
      - *Limits:* at the median x (1.5 TB) does not fit into RAM; a few TB of fast NVMe disk are needed (with horizon pruning the maximum is at about 0.63 of the target, about 1 TB). The halting rate is only good to about a factor 3, so the median may also lie at 7·10¹² or 6·10¹³ Bells.
      - *Conclusion:* a run to 10¹² Bells is possible on such a server with moderate effort (a few days of programming, 1–2 days of computing), but gives a HALT only with about 3 %. The median needs some weeks of programming, 1–2 months of computing and a few TB of disk: similar to the TM2 project, about 30 times larger.
    - **Why so few 5 → 3 (24 Nov 2026).** The user's run reached 5.0·10¹⁰ Bells with 460 blocks 5, but no block 3. The injection value 5 → 3 ≈ 0.8 % would have predicted 3–4 of them. Tools: `m70/sim70ev.c` (dumps the stack front at every new 7 and 5), `m70/fate70.py`, `m70/gap70.py`; run to 1.3·10⁹ Bells.
      - *A new small odd block always appears directly behind a large gap.* The new front looks like `4 |G| v 3 4 6 …`. New 7s have G ≈ 53–67 (median 67); new 5s have G = 91–147 (all ≡ 3 mod 4). A typical gap in the stack is about 6 (quartiles 4–20). The injection tests put v behind such a typical small gap, so they measured a far too easy situation.
      - *Shrinking depends almost only on this gap.* Real fronts with a new 7 or 5 were taken, the gap was replaced by test values, and each was continued with coin parities for 300 Bells. The probability of a smaller odd block is the same for v = 7 and v = 5: gap 1: 50 %, 4–10: 0, 20: 3.4 %, 40: 1.2 %, 67: 0.3 %, 100: 0.05 %, 130: 0.
      - *Real contexts:* continuing the real states (same coin method) gives 7 → 5: 0.15 % (32/21,900; the real run gives 5/7 ≈ 0.2 %, so the method fits), but 5 → 3: **0 of 6,800** (below about 0.05 %). The injection control on the same stacks gives 0.7 % and 1.0 %. The injections therefore overestimated 7 → 5 about 4 times and 5 → 3 at least 20 times.
      - *Counts:* about a quarter of the counted 5s are re-entries of the same block into the first three positions (4 of 17).
      - *Steps 3 → 1 and 1 → HALT (`m70/gapv70.py`):* the same gap curve holds for them (block 3 → 1, and HALT for a block 1). Gap 1: 47 %; 4: 0; 20: 3.3 %; 40: 1.3 %; 67: 0.3 %; 91: 0.035 % (7/20,000); 115: 0.005 % (1/20,000); 130 and 160: 0 of 20,000.
      - *Where the new gap comes from:* at a shrink the block has gap 4 (rarely 1) in front, and the new gap is G = m + 4 (m + 8), where m is the front block (11 + 12j, growing while no entry is pushed). The longer a small block survives near the front, the larger m is when it shrinks: new 7s mostly had m = 63 (G = 67), new 5s had m = 83–143 (G = 91–147). New 3s and 1s should therefore sit behind gaps of about 100–150 or more, where each step has a probability of at most about 10⁻⁴.
      - *New rough rate:* 2·10⁻⁴ (new 9) · 2.2 % (9 → 7, real) · 0.2 % (7 → 5, real) · about 2·10⁻⁴ (5 → 3) · ≤ 10⁻⁴ (3 → 1) · ≤ 10⁻⁴ (1 → HALT) ≈ **10⁻¹⁹ to 10⁻²⁰ per Bell**, median about 10¹⁹ Bells or more: in the model still a HALT some day, but far out of reach.
      - *Consequence:* no block 3 after 460 fives is normal (expected well below 1). Each shrink step leaves the block behind a larger gap, so every further step is harder. The halting rate is therefore much lower than 3·10⁻¹⁴ per Bell. With the measured values, at least 100 times lower; 3 → 1 is probably even harder. The median until HALT then lies at more than about 10¹⁵–10¹⁶ Bells, out of reach. The earlier median (2·10¹³ Bells) and the server estimate assumed the injection values and are too optimistic.
    - **Progress indicator (like D for the vampires):** the report also gives the smallest odd block seen near the front and when (now 7; the next steps towards HALT would be 5, 3, 1), and the counts of 9 and 7. These counts alone already show the progress; the injection tests are needed only for the probabilities of the steps that have not been seen yet (5 → 3 → 1 → HALT).
    - **State after 0.5 h (5 rounds, 3,130,000 Bells, about 10^(1.1·10⁶) steps, x with 551,167 digits):** no HALT. In the real run blocks 9 appeared 556 times near the front, blocks 7 eleven times (so 9 → 7 does happen in the real run), never 5, 3 or 1. Injections: 9 → smaller 102/15,447, 7 → smaller 79/15,308, 5 → smaller 94/15,529, 3 → smaller 76/15,764, 1 → HALT 920/15,626. **Rate about 1·10⁻¹⁴ per Bell (90 % interval 0.7–1.5·10⁻¹⁴); median about 7·10¹³ Bells until HALT, 99 % after about 4·10¹⁴ Bells.** Stationarity slope −0.013 ± 0.008: the rate looks constant, so **in the model a HALT is expected** (like TM2, but about 100 times later). The estimate dropped from 10⁻¹³ to 10⁻¹⁴ while the injection counts grew; the injection probabilities depend on the current stack (h₁ varied between about 1 % and 8 % from round to round), so the interval is too narrow rather than too wide.

**Is a HALT proof possible without simulating to the halt? (24 Nov 2026)** For no. 70 there is unfortunately no realistic path to a HALT proof without simulating to the halt. What is missing is not computing power but mathematics that does not yet exist for this kind of problem. What can be proved, however, is exactly what the question comes down to, and that would already be real progress.

*Why a HALT proof is so hard here.* A HALT proof must show that the concrete orbit from the blank tape reaches the halting configuration some day. So far there are only two ways to do this:

1. **Compute the halt.** One finds the halt by simulation and then proves, in the proof system, that an accelerated simulator is correct and that the orbit really gets there. All HALT proofs for such machines work this way: no. 8 (PR #41), #581 (PR #76) and the vampires.
   - For no. 70 this fails because of the median of about 10¹⁹ Bells. x alone would then have about 7·10¹⁷ bytes.
   - There is no shortcut. The parity of x after n Bells depends on all earlier parities, because the constants c in x' = 3x/2 + c depend on the stack and the stack depends on the parities. Essentially every Bell has to be computed. The divide-and-conquer method in `sim70dc` is already the fast way.
2. **Show by number theory that the required parity pattern occurs in the orbit.** This is a Collatz-type statement about the orbit of one particular number under x' = 3x/2 + c, roughly: "some day enough suitable parities come in the right context". There is no method for statements of this kind. Even the simplest cases are open; Antihydra, for example, asks whether the orbit of x' = 3x/2 ever has twice as many odd values as even ones. The probability estimates ("HALT with probability 1") hold only for random parities, not for the one deterministic orbit.

*What could realistically be proved.* Even without deciding the HALT question there are worthwhile goals:

1. **An exact, finite description of the Bell map.** At present the simulator learns more than 150,000 single rules. Probably they can be combined into a few parametric rules: the gaps and blocks would enter as variables, with affine formulas such as G' = m + 4 and case distinctions by x mod 12. The deep stack is never read back and the front behaves regularly, so this looks feasible. It is the most important first step.
2. **A proved reduction**, e.g. in Rocq/busycoq or Lean like the DeepMind accelerations: "no. 70 halts if and only if this Bell map, from this start value, reaches the pattern 9 → 7 → 5 → 3 → 1 → hit". Then no. 70 would officially be a cryptid, and the question would be cleanly reduced to a number problem.
3. **A formal proof of the equivalence of nos. 70 and 86.** This is small.
4. **A theorem about the random model:** with random parities the machine halts with probability 1. This makes the heuristic precise, but remains a statement about the model, not about the machine.

A real HALT proof then remains possible in only two ways: someone finds the halt anyway, e.g. because it comes surprisingly early, or there is a breakthrough on Collatz-like problems.

<img src="diagrams/1RB1RF_1LC1RD_1LA1LC_1RA0RE_1RD1LA_---0LE.png" alt="space-time diagram" height="350">

</details>

<a id="71"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [71](#t71). `1RB1RD_1LC0LE_1RA0LB_1RA1RF_0RA0RC_1RE---` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1RD 1LC0LE 1RA0LB 1RA1RF 0RA0RC 1RE--- - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1RD_1LC0LE_1RA0LB_1RA1RF_0RA0RC_1RE---)
- **Same table as nos. [51](#51), [61](#61), [93](#93), other start state (13 Nov 2026).** No. 71 is no. 51 (mirrored) started in state C; no. 61 started in state C; no. 93 started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1075, Bell-like, notes: Could be solvable
- diagram: 157,428 steps, tape width 1001 cells

- **Macro analysis (13 Nov 2026, `m44/first51.py`, `m44/orbit_start.py`).** This is the table of no. 51 started in state C. From the blank tape it reaches the macro configuration C(16, empty) after 95 steps of no. 51 (the model C(m, r) with the memory word r, see [no. 51](#51)). From there the exact macro rules of no. 51 apply unchanged. The run was followed for 400 macro steps (m up to 161 digits, about 10^320 TM steps): no HALT. r is reset to empty again and again, and every reset is a new "lottery ticket" with the same 108-step halting path as for no. 51. Closest approach: 101 macro steps from HALT (macro step 181, r = [8]). So the estimate of no. 51 applies: about 3^−80 per reset (wiki), halting time around 10^10^38; probviously halting, out of reach for simulation.

<img src="diagrams/1RB1RD_1LC0LE_1RA0LB_1RA1RF_0RA0RC_1RE---.png" alt="space-time diagram" height="350">

</details>

<a id="72"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [72](#t72). `1RB1LE_1LC1RC_1LA1RD_1LD0RB_0LC0LF_0LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [73](#73), [97](#97), other start state (13 Nov 2026).** No. 72 is no. 73 (mirrored) started in state B; no. 97 (mirrored) started in state C. The runs never meet (see no. 73). Overview: *Related machines among the candidates* at the top.
- Repo: https://github.com/thomasreus-bb/1RB1LF_1LC1RD_1RA1LA_0RA0RE_0RC---_1RF0LC-plus-2-equivalent-TM

- BB6 sheet: row 1076, Bell-like
- diagram: 491,380 steps, tape width 1001 cells
- **Exact level map (10 Nov 2026).** Tools: `scan/m72/` together with `scan/m105/` (`gmap2.c`, `glev2.py`). The tape grows to the left.
  - The level start is `(110)^n W` in state E, head at the end of the tape, with a short tail W = `1^a (0 1^k)*`. For n = 2q + r the next level starts with n′ = 3q + e (a 3/2 Bell).
  - The first levels agree with direct simulation (n = 14, 28, 51, 81, 126, …). 50,000 levels up to n ≈ 10⁸⁸⁰⁶: no HALT, residues equally distributed. The tail entries are small: ≥ 12 in 9.9 % of the levels, ≥ 24 in 0.7 %, at most 54.
- **Same level map as no. 73.** Every table entry (r, W) → (e, W′) that both machines use is identical: all 3,436 entries of no. 73 occur for no. 72 with the same result. The two machines run the same Bell system from different starts (no. 72: n = 14, W = `111 0 1^6`; no. 73: n = 48).
- **All residue sequences (`clos72.py`).** The exact closure of the tails over every sequence of residues up to depth 400, for all tails up to 3,000 cells, contains no HALT (1,853 tails; 256 branches over the cap, long `(011)` chains). The test of long chains for no. 73 (8,110 runs without HALT) applies here too, since the level map is the same.
- **Assessment (10 Nov 2026).** As for no. 73: no residue sequence leading to a HALT is known, so no. 72 is probably a real non-halter. A non-halting proof for the common Bell system would decide both machines at once. **HALT very unlikely; candidate for a proof, together with no. 73.**

<img src="diagrams/1RB1LE_1LC1RC_1LA1RD_1LD0RB_0LC0LF_0LB---.png" alt="space-time diagram" height="350">

</details>

<a id="73"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [73](#t73). `1RB1LF_1LC1RD_1RA1LA_0RA0RE_0RC---_1RF0LC` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [72](#72), [97](#97), other start state (13 Nov 2026).** No. 73 is no. 72 (mirrored) started in state C; no. 97 started in state B. The runs never meet (see no. 73). Overview: *Related machines among the candidates* at the top.
- Repo: https://github.com/thomasreus-bb/1RB1LF_1LC1RD_1RA1LA_0RA0RE_0RC---_1RF0LC-plus-2-equivalent-TM

- BB6 sheet: row 1079, Bell-like
- diagram: 492,524 steps, tape width 1001 cells
- **Exact level map (9 Nov 2026).** Tools: `scan/m105/` (`gmap2.c`, `glev2.py`, `run73b.py`) and `scan/m73/tab73.pkl`. The scripts use the mirrored machine; the tape grows to the right.
  - The level start is `(110)^n W` in state D, head at the end of the tape, with n ≥ 2 and a short tail W = `1^a (0 1^k)*`.
  - For n = 2q + r the next level starts with n′ = 3q + e, where e and W′ depend only on (r, W). This is the 3/2 Bell of the Holdout Guide.
  - The levels agree with direct simulation (n = 48, 79, 129, 198, 304, 468, 709, 1,068, 1,609, 2,418, 3,634, 5,462, 8,200, 12,307, 18,465). 50,000 levels up to n ≈ 10⁸⁸⁰⁶: no HALT, 170 table entries, residues equally distributed.
  - The tail entries are small and fall off quickly: entry ≥ 12 in 9 % of the levels, ≥ 24 in 0.5 %, ≥ 39 in 0.002 %. All reachable tail entries are at least 2.
- **Halting tests.**
  - 600 levels from random tails `111 (0 1^k)*` with k < 120: no HALT.
  - 600 levels from random tails whose runs of 1s are all at least 2: no HALT. One level produced a `00`, which disappeared again after 4 levels.
  - `scan2.py`: n < 41 with tails `1^b 0 1^k` (b = 3, 5, 8; k < 200): no HALT, always back in the family.
  - HALT was found only from tails with isolated single 1s (`0101…`) or with `00`, which the real run never produces.
- **Assessment.** As the Holdout Guide says, every known HALT needs a case that the real transitions avoid. No halting configuration with tail runs of at least 2 is known. **HALT very unlikely; candidate for a non-halting proof** (closed family with runs of 1s ≥ 2, still to be made exact).
- **Markov chain over the tails (9 Nov 2026, `scan/m105/markov.py`).** Each residue is taken with probability 1/2. Over 300 levels and all tails up to 3,000 cells: no HALT. But about 1.1·10⁻⁵ of the probability per level goes to long chains `(011)^j`, and in the early real run such chains reached the size of n (`(011)^194` at n ≈ 200). So, as in no. 25, a HALT is not excluded once a chain catches up with n. That was not tested, so this case is open.
- **Long chains and all residue sequences (10 Nov 2026, `scan/m73/chain73.py`, `clos73.py`).**
  - *Long chains:* levels from small n (4 … 59) with tails of the 25 shortest kinds followed by a chain `(011)^j`, with j from 0.3·n up to 60·n, were simulated directly for up to 80 levels. In all 8,110 runs the chain was used up without a HALT.
  - *All residue sequences:* the closure of the tails over **every** sequence of residues (not only probable ones) was computed exactly up to depth 400, for all tails up to 3,000 cells. It contains no HALT. The tails grow only slowly (1,848 tails); 254 branches went over the cap, all of them long chains of the kind tested above.
  - *Shape of the tails:* `3.5.2^j.3`, `8.2^j.3`, `3.K`, `K` and nested variants such as `3.5.2^j.3.5.2^j.3`. The tail behaves like a stack of chains.
- **Same level map as nos. 72 and 97 (10 Nov 2026).** No. 72 (`1RB1LE_1LC1RC_1LA1RD_1LD0RB_0LC0LF_0LB---`) and no. 97 (`1RB1LB_1RC1LD_1LA1RE_1RD0LA_0RB0RF_0RA---`) run the same Bell system from other starts; all table entries agree. See [no. 72](#72) and [no. 97](#97).
- **Towards a closed family (11 Nov 2026, `scan/m73/`: `gram73.py`, `symtab.py`, `reach73.py`, `shapes73.py`, `shapescheck.py`).** Level-start notation; W is the list of runs of ones.
  - *Grammar of the reachable tails:* all 1,848 reachable tails (all residue sequences, depth 400) are of the form X* Y, with
    - blocks X = `3.5.2^j` (P) or `8.2^j` (Q), j ≥ 1;
    - end Y = `[3t]` or `[3, 3t]`.

    With two or more blocks, Y is only `3` or `3.6`, and the later chains are short (≤ 13) while the first one is long (up to 1,491).
  - *Exact rules with parameters* (for large n, both residues; `symtab.py`):
    - `[3t]`: r = 0 → e = 6+t, W′ = `[3]`; r = 1 → e = 6, W′ = `[3, 3t+3]`.
    - `[3, 3t]`: r = 0 → e = 7, W′ = `[3t+3]`; r = 1 → e = 6, W′ = `3.5.2^(t−1).3`.
    - P block with r = 0: becomes a Q block (`3.5` → `8`), and everything behind it stays unchanged.
    - P block with r = 1: the chain grows by 3/2 (2i → 3i, 2i+1 → 3i+4 when only `3` follows), and the next block is processed with residue 1 resp. 0. *(Corrected 12 Nov 2026; the earlier "by 1 for even j, by 3 for odd j" fits only j = 1 and 2.)*
    - Q block: swallowed into n. Its parity flips the residue (even j flips), e grows by about 3j/2, and processing continues with the next block.

    So a level is a left-to-right pass over the blocks with a carried residue.
  - *The simple grammar is not closed for arbitrary parameters:* for example a long second chain gives `3.0.K.2^j` (a `00`), or a P block with chain length 0. Letting the family grow automatically (every form filled in with random parameters, all successor forms added until nothing new appears) gave 345 forms with up to 4 blocks. A fresh check with 4,140 more levels found 16 further forms. The family is infinite (nesting) and needs a regular description with more separators: `3.5`, `8`, `K₂` (a value ≡ 2 mod 3), `3.K₂`, `3.0.K₂`, `9.5`, `3.6.5`, `11`, …
  - *No HALT in these runs (but see 12 Nov 2026 below: some tails of the grammar do halt):* no HALT in any of these runs (about 12,000 levels from arbitrary members of the grown family, plus 150 levels over all residues from tails with long second chains).
- **Assessment (10 Nov 2026).** Unlike no. 25 and no. 105, no residue sequence leading to a HALT was found: none within 400 levels, and no HALT from long chains. No. 73 is probably a real non-halter. A proof would need exact rules for the tail shapes, including the nested chains: possible in principle, but considerably more work than one level table. **HALT very unlikely; candidate for a non-halting proof.** State of the proof (11 Nov 2026): the reachable tails have a simple grammar, but a family that is closed for all parameter values is larger and only partly described (see above); the proof is not finished.
- **Exact event rules, step towards a proof (10 Nov 2026, `scan/m73/xmap.c`, `xm.py`, `rules73.py`).** Mirrored machine. The finest useful event is X(m, S): state C, head left of all nonzero cells, tape `0 0 1^m S`, S = `0 1^a₁ 0 1^a₂ …`, written as the run list [a₁, a₂, …].
  - *Real run:* in the first 2·10¹⁰ steps (61,387 events) every event has this form, and all runs are at least 2.
  - *Main loop:* for m ≡ 2 (mod 3), X(m, [2, k] + R) → X(m + k + 7, R). Tested for all m ≤ 119 with m ≡ 2, k ≤ 19 and four different R (2,888 cases): exact. A chain 2^j = `(011)^j` is eaten two units at a time, +9 each.
  - *Level end:* for m ≡ 0 (mod 3), X(m, [k] + R) → X(4, [2]^(m/3) + [k+3] + R). Tested for all m ≤ 117 with m ≡ 0, k ≤ 19 and three R (2,166 cases): exact. The 1^m becomes the new chain (011)^(m/3) of the next level.
  - *Other cases:* m ≡ 1 or 2 with a first run k ≥ 3. They are periodic in k mod 3 (3-blocks of ones become `011` units). They either end the level, or add 4 to 7 to m and rewrite the next runs: a run 1^k further back can become a chain `2^((k−c)/3)` plus a short rest, so one event may reach deep into the tail.
- **Why the proof is not finished.**
  - *The simple family is not closed:* "all runs ≥ 2, no `00`" is not closed under one event. From random S with all runs ≥ 2, 18 of 3,000 events produce a `00` deep in the tail (`invc.py`). It disappears again after 2 to 20 events (`follow.py`), and the real run never produces it.
  - *What a proof would need:* an invariant set of tails between this family and the exact reachable set. The reachable set over all residue sequences (1,848 tails up to depth 400) has nested chains (`3.5.2^j.3.5.2^j.3`). It looks regular, but describing it exactly and proving it closed (by symbolic execution of the event rules for all chain lengths, e.g. with busycoq's `es`) is a larger project.
  - The standard CTL deciders (CPS, RWL_mod, NG) failed in 43 parameter sets; they were not run further.

- **Nested counters, halting tails, and what is left to prove (12 Nov 2026, `scan/m73/`: `tail_family.py`, `halting_tails.py`, `reachable_exact.py`, `level.c`, `dstep.c`; outputs in the `.txt` files of the same names).** Mirrored machine, level-start notation, W is the list of runs of ones, P_j = `3.5.2^j`. All of this is computed, not proved.
  - *The tail is a stack of 3/2 counters.* A block `3.5.2^j` is a frozen copy of the whole machine: `3` is a wall, `5` the run that the head extends, and the chain `2^j` plays the role of n. More generally `3.K.2^j` with K ≡ 2 (mod 3) behaves like `3.5.2^(j + (K−5)/3)`.
    - With residue 1 the chain 2i becomes 3i + (e_R − 6) and the rest R gets residue 1; the chain 2i+1 becomes 3i + (e_R − 3) and R gets residue 0. Here e_R is the value e of the level map for R alone.
    - The counter to the left of the block (n, or the chain of the block before) loses one `110` per oscillation of the inner counter, about half of the inner chain. For the main counter this is e = 6 − ⌈j/2⌉.
    - Checked for j = 0 … 59 and for two blocks; an exact model built from these rules agrees with direct simulation in 14,970 level computations.
  - *Why the grammar X\*Y is not closed.* A block needs about half of its chain from its left neighbour. If the neighbour is too short, the special forms appear. With a first chain of 4 and a second chain of 12, 14, 16, 18, 20 the result is a chain of length 0, `3.6.5…`, `3.0.14…`, both blocks swallowed into n, and `3.101…`. They return to blocks `3.K.2^j` / `K.2^j` after one or two levels.
  - *Shape of the tails.* T = tails whose runs are all ≡ 0 or 2 (mod 3), with a last run ≡ 0 (mod 3); runs of length 0 (`00`) are allowed inside. T contains X\*Y and the special forms. In 84,884 level computations with n large compared with the tail (all 12,442 small tails, 30,000 random ones, both residues) the result was always in T, without HALT. T describes the shape only; it is not free of HALT (next point).
  - *Tails of the grammar that halt.*
    - `(110)^n` followed by `3.5.2^2.3.5.2^12.3.5.2^41.3` halts for every odd n tested (5 … 39, 61, 151; `gmap2.c`), and for no even n.
    - Among all tails P_a P_b P_c `3` with a < 7, b < 25, c < 90 (n = 41) exactly 8 of 15,750 halt, and all of them have b = 3a + 6 and c = 9a + 23 or 9a + 24.
    - One level higher, with n as the outer counter: among all `(110)^n` P_a P_b `3` with n < 25, a < 25, b < 100 exactly 4 of 62,500 halt (n = 2, a = 4, b = 17 … 20).
    - One counter running out is harmless in everything tested: all 37,820 configurations `(110)^n` P_a X_b Y with n = 5 … 9, a ≤ 30, b ≤ 60 ran 4 levels without HALT. Every HALT found inside the grammar fits the case where two neighbouring counters run out in the same level.
    - So the earlier statements "no tail leads to a HALT" and "a HALT needs `00` or isolated single 1s" hold for reachable and for random tails, but not for all tails of the grammar.
  - *The reachable tails without a size limit* (`reachable_exact.py`; chains are stored as numbers). All residue sequences up to depth 400:

    | start tail | tails | blocks `3.5` | a counter inside the tail runs out | largest share taken from a lending chain |
    |---|---|---|---|---|
    | no. 73, `3.9` | 92,816 | at most 3 | never | 7.05 % (depth 13), below 1.9 % after depth 50 |
    | no. 72, `3.3` | 92,374 | at most 3 | once, depth 4 | the same |
    | no. 97, `3.6` | 51,692 | at most 3 | never | 1.85 % |

    - The 1,848 tails given above are too few: the cap of 3,000 cells drops the branches with a long first chain (with residue 1 at every level the first chain grows by 3/2 per level).
    - The one exception is real: from `3.3` the residues 1,1,1,1 lead to `3.5.3.5.2.3`, and the next residue 1 gives `3.6.5.2^4.3`, which is not in X\*Y. The real run of no. 72 does not take this path.
    - A HALT needs an inner chain about three times as long as its left neighbour; the reachable tails have inner chains of a few percent. The reason: a second block grows only in levels where the first chain is even. As soon as the first chain is odd, the second block becomes an `8` block and is swallowed. With residue 1 at every level the first chain reaches 300,000 after 28 levels while the second never exceeds 13.
  - *What is left to prove.*
    - The regular part (shape of the tails, blocks as nested counters) should be provable, by induction on the nesting depth.
    - No inequality between neighbouring chain lengths is preserved by the level map on its own: while the first chain a stays even, both blocks grow by 3/2 and a loses half of the second chain b, so a/b drops by about 1/3 per level. After about 3a/b such levels in a row the first chain would be used up.
    - So the proof hangs on one statement: *a chain that grows by a ↦ 3a/2 − (small amount) does not stay even for about a/b levels in a row.* For a ↦ 3a/2 alone this is trivial (at most log₂ a levels). With the small amount, "even for L levels" fixes a modulo 2^L, and for L > log₂ a this leaves exactly one value of a; one has to show that the real a is never this value. This is a weak statement of the Collatz kind, and no method for it is known to us.
- **Assessment (12 Nov 2026, Fable 5.2).** HALT practically excluded: the reachable tails stay far from the thin halting set. A complete non-halting proof is unlikely with the present methods, because of the one parity statement above. The machine is reduced to that statement, with an exact model of the level map and an explicit family of halting tails. The same holds for nos. 72 and 97.

<img src="diagrams/1RB1LF_1LC1RD_1RA1LA_0RA0RE_0RC---_1RF0LC.png" alt="space-time diagram" height="350">

</details>

<a id="74"></a>
## 🟩 [74](#t74). `1RB0RD_1RC0LF_1LA0LB_---1RE_1LB1RA_0LC0RA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0RD 1RC0LF 1LA0LB ---1RE 1LB1RA 0LC0RA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0RD_1RC0LF_1LA0LB_---1RE_1LB1RA_0LC0RA)
- DeepMind (repository status 28 Nov 2026): [`M_1RB0RD_1RC0LF_1LA0LB_HHH1RE_1LB1RA_0LC0RA.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0RD_1RC0LF_1LA0LB_HHH1RE_1LB1RA_0LC0RA.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Never halts**: open [PR 70](https://github.com/ccz181078/busycoq/pull/70) by Zohu (16 Nov 2026), proof of nonhalting with an opaque-block certificate; holdout #42. Together with [77](#77) (same table, other start), both machines are covered by open PRs.

- **Same table as no. [77](#77), other start state (13 Nov 2026).** No. 74 is no. 77 started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1081, Bell-like
- diagram: 715,875 steps, tape width 1001 cells

<img src="diagrams/1RB0RD_1RC0LF_1LA0LB_---1RE_1LB1RA_0LC0RA.png" alt="space-time diagram" height="350">

</details>

<a id="75"></a>
## 🟩 [75](#t75). `1RB1RD_1RC1LD_0LA1RA_1LE0RC_---1LF_0LA0LB` (for later analysis)

<details><summary>show / hide</summary>

- **NEVER HALTS: Rocq proof in busycoq, 29 Dec 2026 ([`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v), ccz181078, one proof for nos. 75 and 106).** At each return the long block grows from n = 19 + 6q + r to 18 + 8q + j + z (factor 4/3); only the parity of n and a finite tail decide what comes next, and the finite graph of these cases is closed and contains no halt.
- **Same table as no. [106](#106), other start state (13 Nov 2026).** No. 75 is no. 106 started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1082, Bell-like
- diagram: 557,574 steps, tape width 1001 cells

<img src="diagrams/1RB1RD_1RC1LD_0LA1RA_1LE0RC_---1LF_0LA0LB.png" alt="space-time diagram" height="350">

</details>

<a id="76"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [76](#t76). `1RB1LF_1LC0RD_---1LD_1RB1RE_1LA0LB_0LA0LE` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as no. [99](#99), other start state (13 Nov 2026).** No. 76 is no. 99 (mirrored) started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1086, Bell-like
- diagram: 775,501 steps, tape width 1001 cells

<img src="diagrams/1RB1LF_1LC0RD_---1LD_1RB1RE_1LA0LB_0LA0LE.png" alt="space-time diagram" height="350">

</details>

<a id="77"></a>
## 🟩 [77](#t77). `1RB0LF_1LC0LA_1RA0RD_---1RE_1LA1RC_0LB0RC` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LF 1LC0LA 1RA0RD ---1RE 1LA1RC 0LB0RC - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LF_1LC0LA_1RA0RD_---1RE_1LA1RC_0LB0RC)
- DeepMind (repository status 28 Nov 2026): [`M_1RB0LF_1LC0LA_1RA0RD_HHH1RE_1LA1RC_0LB0RC.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LF_1LC0LA_1RA0RD_HHH1RE_1LA1RC_0LB0RC.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Never halts**: open [PR 69](https://github.com/ccz181078/busycoq/pull/69) by Zohu (16 Nov 2026), proof of nonhalting with an opaque-block certificate; holdout #140. Together with [74](#74) (same table, other start), both machines are covered by open PRs.

- **Same table as no. [74](#74), other start state (13 Nov 2026).** No. 77 is no. 74 started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1087, Bell-like
- diagram: 675,039 steps, tape width 1001 cells

<img src="diagrams/1RB0LF_1LC0LA_1RA0RD_---1RE_1LA1RC_0LB0RC.png" alt="space-time diagram" height="350">

</details>

<a id="78"></a>
## 🟩 [78](#t78). `1RB1LF_1RC1LD_1LB1LE_1LE0LD_0LA0RE_1RD---`

<details><summary>show / hide</summary>

- **Same table as nos. [79](#79), [92](#92), other start state (13 Nov 2026).** No. 78 is no. 79 started in state E; no. 92 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **HALTS: Rocq proof merged in busycoq 30 Dec 2026 (PR [#171](https://github.com/ccz181078/busycoq/pull/171), [`FibStackHalt.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FibStackHalt.v), simplified by ccz181078);** second proof in PR [#172](https://github.com/ccz181078/busycoq/pull/172) (Alex Gu, not merged). The assessment "probably nonhalting" of 27 Nov 2026 below was wrong: its tests were far too short to see a halt.
- BB6 sheet: row 1088, Bell-like
- **Structure and perturbation tests (27 Nov 2026), tools in `scan/m78/` (shared with nos. [79](#79), [92](#92)):**
  - Mirrored TM, rare records on the left. The tape is a sea of `10 100` blocks with sparse defects. Every left record leaves a marker (`1000`) at the old right end, so the marker positions are the earlier tape lengths. The first ~25 tokens alternate between two fixed forms.
  - **Two-sided Bell:** the head bounces between the right end (+5 cells per bounce) and a turning point (−5 cells, −9 at a marker). When the turning point reaches the left end, the pass ends with a left record or a reset to the right end; each pass doubles the tape (lengths 1,020 → 3,860 → 7,668 → 30,408 → 60,756). The outcome depends on the arrival phase (tape length mod 5, number of markers): "chaotic digits".
  - **Perturbation tests:** 60 variants with extra markers and 40 chains (116 left-record cycles, about 430 pass ends) with random marker changes before every cycle: **0 HALT**.
  - **Assessment:** a lottery structure without an observed halting outcome, so no Markov rate can be given. **No basis for HALT > 90 %; probably nonhalting.**
- diagram: 623,823 steps, tape width 1001 cells

<img src="diagrams/1RB1LF_1RC1LD_1LB1LE_1LE0LD_0LA0RE_1RD---.png" alt="space-time diagram" height="350">

</details>

<a id="79"></a>
## 🟩 [79](#t79). `1RB1LC_1LA1LD_1LD0LC_0LE0RD_1RA1LF_1RC---`

<details><summary>show / hide</summary>

- **Same table as nos. [78](#78), [92](#92), other start state (13 Nov 2026).** No. 79 is no. 78 started in state B; no. 92 (mirrored) started in state D. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **HALTS according to open proofs (29 Dec 2026): busycoq PR [#174](https://github.com/ccz181078/busycoq/pull/174); two long computations of the proof (about 16 hours) are not in the repository.** Not merged yet. The assessment "probably nonhalting" of 27 Nov 2026 below was wrong: its tests were far too short to see a halt.
- BB6 sheet: row 1089, Bell-like
- **27 Nov 2026:** same macro dynamics as no. [78](#78) (same prefix forms and marker sea, other marker positions; the rare records are on the right). See chapter [78](#78) and `scan/m78/`. **Probably nonhalting**, no basis for HALT > 90 %.
- diagram: 571,776 steps, tape width 1001 cells

<img src="diagrams/1RB1LC_1LA1LD_1LD0LC_0LE0RD_1RA1LF_1RC---.png" alt="space-time diagram" height="350">

</details>

<a id="80"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [80](#t80). `1RB1RA_1LC0RB_1LE0LD_0LB1LD_0RA0LF_---0RE` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB1RA_1LC0RB_1LE0LD_0LB1LD_0RA0LF_HHH0RE.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB1RA_1LC0RB_1LE0LD_0LB1LD_0RA0LF_HHH0RE.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid.
- **Same table as nos. [91](#91), [108](#108), other start state (13 Nov 2026).** No. 80 is no. 91 (mirrored) started in state D; no. 108 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **Search for a halting level (29 Dec 2026):** the runs of nos. 80, 91 and 108 are sequences of levels, and one rare kind of level halts (Lean, [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/blob/main/holdouts/1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB/LEVELS.md)); about 40 million levels of each machine were followed there without a halt, the chance is about 6·10^-9 per level (model). Own program with little memory that can be stopped and continued: [`m80/`](m80/).
- BB6 sheet: row 1090, Bell-like
- diagram: 313,854 steps, tape width 1001 cells

<img src="diagrams/1RB1RA_1LC0RB_1LE0LD_0LB1LD_0RA0LF_---0RE.png" alt="space-time diagram" height="350">

</details>

<a id="81"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [81](#t81). `1RB0LD_0RC1RA_1RD1RE_1LA0LE_0RA0RF_1RC---` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [44](#44), [89](#89), [96](#96), other start state (13 Nov 2026).** No. 81 is no. 44 (mirrored) started in state B; no. 89 started in state D; no. 96 started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1091, Bell-like
- diagram: 162,354 steps, tape width 1001 cells

<img src="diagrams/1RB0LD_0RC1RA_1RD1RE_1LA0LE_0RA0RF_1RC---.png" alt="space-time diagram" height="350">

</details>

<a id="82"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [82](#t82). `1RB0RE_0LC1LE_0RD1LD_1RA1LF_1LC0RA_0LB---` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1092, Bell-like
- **Exact event orbit (27 Nov 2026), tools in `scan/m82/` and `scan/orbit_tools/`:**
  - Mirrored TM `1LB0LE_0RC1RE_0LD1RD_1LA1RF_1RC0LA_0RB---`, events = left records in state E. At an event the tape is `W 0^n S` with S = (100)^k 1101 11 0^z 1101.
  - **Two-counter cycle:** k counts up while z counts down; at z = 0 the blocks merge, k is reset and a new zero run z' = 3·z + 4 is written (34 → 106 → 322). The cycles grow geometrically.
  - Exact orbit with learned affine rules n' = a·n + b per residue class and big integers: 1,500 events, n ≈ 10^137 (the Holdout Guide: 2.7·10^79 steps). No HALT. The 710 learned rules contain no HALT entry in any residue class.
  - The coin model (random residues of n) is not valid here: the residues are structurally fixed along the orbit; random residues give unreachable states and spurious halts.
  - **Assessment:** a deterministic counter, not a lottery. **Probably nonhalting.** (Superseded on 30 Dec 2026, see "Second Bell inside the rest".) Proof path: the cycle rule (k, z) → (0, 3z + 4) as an inductive statement plus the residue invariant of n.
- **Second Bell inside the rest (30 Dec 2026, [`closed/`](closed/)):** the short rest is `0001 (010)^a 1 0^b E`; per outer Bell a grows by 1 and b shrinks by 2, then b starts again with about 3b/2 or 3b. The end word E is a stack: one variant pushes (depending on b mod 4), the other pops. If the residues are free, a halt is reached after 7 inner Bells (E = `10111`, b ≡ 3 mod 4). So this is not a plain deterministic counter, as assumed on 27 Nov; whether the real run gets there is open.
  - *Real run, exact numbers (`closed/real82.py`):* inner Bells start with b = 35, 107, 323, 971, 1458 at outer Bells 22, 85, 325, 994, 1503. For the first four E stays `1`; at outer Bell 1503 E changes for the first time (to `10001`). The analysis of 27 Nov stopped after 1,500 events and therefore saw only the regular part b → 3b + 2.
  - *Simulator with one step per inner Bell (idea of Thomas Reus, `closed/inner82.py`):* with n = 2m − 1 an outer Bell is m → ⌈3m/2⌉, and the inner Bell moves on only when m is even; it ends with the K-th even m, K linear in b. So a whole inner Bell is a few big jumps with exact numbers. Same n, b, E as the real run for inner Bells 1 to 5. **Result: 22 inner Bells = 1,472,975,306 outer Bells (n with 861 million binary digits), no halt** (about 11 minutes, Python).
  - *What comes next (`closed/prob82.py`):* with all possible variants from the state at inner Bell 22, **no halt is possible before inner Bell 34**; for the two Bells after that the chance is about 0.2 % in all. Every inner Bell needs numbers 1.5 or 3 times as long, so inner Bell 34 is far beyond any memory.
  - *Write-up in German (30 Dec 2026):* [`m82/paper/nr82.pdf`](m82/paper/nr82.pdf): tape on four levels, outer Bells = Mahler's map m → ⌈3m/2⌉, macro simulator, chance of a halt, and why no memory trick is known.
  - *Halting case:* E begins with `10111`, pushing variant, b ≡ 3 (mod 4). Tested with another word behind it: still a halt, so probably only the top of the stack matters.
  - *Estimate (`closed/mc82.py`, `mc82_long.py`; variant chosen at random, b exact):* very roughly one halt per 1,000 inner Bells (good to about a factor 3). **New assessment: probviously halting**, not "probably nonhalting" as on 27 Nov. An inner Bell is on average about 2.1 times as long as the one before, so the halt would come after something like 10^(10^300) steps. A model, not a proof; it cannot be simulated.
- diagram: 744,077 steps, tape width 1001 cells

<img src="diagrams/1RB0RE_0LC1LE_0RD1LD_1RA1LF_1LC0RA_0LB---.png" alt="space-time diagram" height="350">

</details>

<a id="83"></a>
## 🟩 [83](#t83). `1RB1RA_1LC0RB_1LD0LB_1RA0LE_---1LF_1LB0LA`

<details><summary>show / hide</summary>

- **HALTS (busy-beaver-explorer, 27 Dec 2026, [folder](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB1RA_1LC0RB_1LD0LB_1RA0LE_---1LF_1LB0LA)):** in phase (Bell) 15,932,931,654, after about 10^5,611,300,000 steps. Proved in Lean (`halts`, `lean/HaltRun.lean`, with `native_decide`, which trusts the compiler); no busycoq pull request yet (29 Dec 2026). Method: many Bells at once, because a Bell needs only z mod 4 and the front of the list. Estimated halting chance there: about 10^-11 per Bell. Not recomputed here. The assessment "probably nonhalting" of 27 Nov 2026 below was wrong: 144,000 test Bells were far too few.
- BB6 sheet: row 1093, Bell-like
- **Bell map, exact orbit and coin model (27 Nov 2026), tools in `scan/m83/`:**
  - Mirrored TM `1LB1LA_1RC0LB_1RD0RB_1LA0RE_---1RF_1RB0RA`. A Bell starts at a left record in state B with the tape `0 1^N 0^r S` (r ∈ {1, 3}). The sweep turns 1^N into 0^(N−1) and rewrites the front of S; the slow phase (about N² steps) builds the next 1-run: N' = 6·⌊(N−1)/4⌋ + 3, r' given by N mod 4. N grows by 3/2 per Bell (Collatz-like), r is a pseudo-random bit. S is a list of 1-blocks and zero gaps; only its first 10–100 cells change per Bell. Checked against the direct run: the first 22 Bells (4·10⁹ steps) agree exactly.
  - **Exact orbit:** 1,079 Bells, N ≈ 10^190 (steps of the order N² per Bell). No HALT. All blocks of S have even length ≥ 6.
  - **HALT condition:** the next Bell halts exactly when the front block of S has length h(r), h(1) = 2, h(2) = 3, h(3) = 1. Every non-halting Bell writes a front block of length ≥ 5 (grid test).
  - **Coin model** (r random, N random small representative): 144,000 Bells, **0 HALT**; the halting front length never appears.
  - **Assessment:** HALT needs a front block of length ≤ 3 that the Bell map never writes. Not a lottery. **Probably nonhalting.** Proof path: the reachable S language (blocks ≥ 6) is kept by the Bell map.
  - **Proof attempt (afternoon):** with N abstracted and r ∈ {1, 3} arbitrary, the language L2 (blocks even ≥ 6, gaps even ≥ 2) is kept by the Bell map in 5,943 of 6,000 random tests; all escapes start with a gap of 2. Of 600 such escapes, 588 return to L2 within 13 Bells and 12 leave a buried odd pair deeper in S; none halts. A proof needs L2 extended by these excursion states and a finite list of parametric front rules. Details in `scan/m83/README.md`.
  - **Rule catalogue (evening):** the Bell map on the front of S is given by a few linear rules (independent of N except for r'). With gaps ≥ 4: r = 1 gives 1^(a+8) 0^(g−4) (g ≥ 6) or 1^(a+b+8) (g = 4); r = 3 gives 1^6 0^(a−2) 1^6 0^(g−4) (g ≥ 6) or 1^6 0^(a−2) 1^(b+6) (g = 4). Gap 2 is the only exit from the even world; its rules and those of the odd excursion (r = 2, gaps 1, 3, 5) are tabulated in `scan/m83/README.md`. Still open: closing the odd excursion; then each table row is one inductive lemma.
  - **Symbolic proofs (night):** a symbolic simulator with shift rules (`scan/m83/sym.py`) proves the slow-phase lemma 0^∞ A> 1^m 0^(z+4) R → 0^∞ A> 1^(m+6) 0^z R (even m ≥ 14) and all rows of the rule catalogue for all large parameters and all N (exact Bell step `symbell.py`, cross-checked against direct simulation). Still open: the closure. With r free, the Bell map pushes unbounded gap-2 chains and odd clusters into the tail, so the invariant tail language must be a finite automaton (CTL-like); a first exploration found no HALT but did not close. Details in `scan/m83/README.md`.
- diagram: 562,740 steps, tape width 1001 cells

<img src="diagrams/1RB1RA_1LC0RB_1LD0LB_1RA0LE_---1LF_1LB0LA.png" alt="space-time diagram" height="350">

</details>

<a id="84"></a>
## 🟩 [84](#t84). `1RB0LC_1LC0RE_1RF1LD_1LA0LB_1RD1RA_1LB---` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LC_1LC0RE_1RF1LD_1LA0LB_1RD1RA_1LBHHH.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB0LC_1LC0RE_1RF1LD_1LA0LB_1RD1RA_1LBHHH.lean) — **`IsHalt` proved in Lean** (halting).
- **busycoq (26 Nov 2026):** HALT proved in the open PR [#47](https://github.com/ccz181078/busycoq/pull/47) (Dahoas, "symbolic-token sibling holdouts #230 and #563", together with no. 101).
- BB6 sheet: row 1094, Bell-like
- diagram: 1,555,978 steps, tape width 1001 cells

<img src="diagrams/1RB0LC_1LC0RE_1RF1LD_1LA0LB_1RD1RA_1LB---.png" alt="space-time diagram" height="350">

</details>

<a id="85"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [85](#t85). `1RB0RF_0LC1RE_---1LD_1LE0LB_0RF0LD_1RD1RA` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1095, Bell-like
- diagram: 467,874 steps, tape width 1001 cells
- **Structure (9 Nov 2026).** Tools: `scan/m85/`, generic tools `scan/mgen/`. The tape grows to the right.
  - At the right end, the inner levels work on several long segments of `01`, `1101`, `0111` and `1110`, often of related lengths (a, a, 2a, 4a).
  - At the left end, outer events alternate between E and D. In E the tape starts with `(10)^X`. In the following D it starts with `(01)^Y`, where Y ≈ 3X/2 or the run is split into two halves of about X/2.
  - Between two outer events lie about 80 right-end events, and the steps grow by a factor of 10⁶ to 10⁸.

  This is the "3/2 Bell with several long segments" of the Holdout Guide.
- **HALT condition.** HALT needs C on a 0, and C comes only from B on a 0 (`0LC`). So a leftward B has to meet `00`.
- **Run.** Accelerated simulator (40-cell blocks): 92 outer events up to 10³⁰⁰ steps, no HALT (`ph85raw.txt`). The right-end events up to 10³⁰ are in `ph85m.txt` (706 events).
- **Halting tests.**
  - `scan/mgen/hitgen.py`: started from real outer events (checked: the unchanged restart reproduces the real run), with every long segment changed by a random 0 … 39 units. 156 runs × 6 outer events, about 900 outer events (roughly 70,000 right-end events): no HALT.
  - `scan/mgen/famgen.py`: direct simulation of the small inner events with all repeat counts changed by −3 … +10: 150 runs × 3·10⁸ steps, no HALT (`fam85.txt`).
- **Assessment (estimate).** No halting mechanism was found. The chance per outer event is below about 3·10⁻³ (95 % bound). No restart and no repeating structure (TC) was seen. **HALT unlikely.**

- **Comparison with no. [53](#53) (22 Nov 2026).** Same rows C–F, A1 and B0 changed. One rule is shared (A(a) → A(3a/2 + 2) for a even); otherwise no. 53 builds longer segment lists and halts only at a small first counter, while no. 85 stays in A/B and halts at a = 2ᵏ − 3. Details in chapter 53.
- **Exact event rules (22 Nov 2026; rules proposed on Discord by Big_numbersOP, checked and corrected here; `m85/ab2.c`, `m85/rules85.py`, `m85/fitB.py`).** Configurations (as in the real run, which has a final 1):
  - A(a) = state E on a 0, then `(10)^(a−1) 1`; B(a, b) = state E on a 0, then `(10)^a 1100 (10)^(b−1) 1`; blank elsewhere.
  - A(a): a even → A(3a/2 + 2); a odd → B((a − 3)/2, (a + 1)/2).
  - B(a, b), a even: b even → A(3(a + b)/2 + 3); b odd → B((a + b + 3)/2, (a + b − 1)/2).
  - B(a, b), a ≡ 3 (mod 4): → B((a + 1)/2, b + (a + 1)/2).
  - B(a, b), a ≡ 1 (mod 4): write a + 3 = 2ᵏ·m with m odd (k ≥ 2).
    - m = 1 (a = 2ᵏ − 3 = 1, 5, 13, 29, 61, …): **HALT** (for every b).
    - k even: → A((4a + 9 + 2m)/3 + b).
    - k odd, b even: → A((7a + 21 + 9b + 4m)/6).
    - k odd, b odd: → B((5a + 3b − 4m)/6 + k + 2, (a + 3b + 4m)/6 − (k + 1)/2).
  - The Discord version has the a ≡ 1 (mod 4) rule only as A(3(a + 1)/2 + b + 2); this is the case k = 2 and is wrong for k ≥ 3 (a ≡ 5 mod 8, e.g. a = 21, 37, 45). The real run hits this at its 7th event (step 15,257): B(37, 39) → B(52, 27), not A(98).
  - **Checks:** 1,153 synthetic starts (A(a) for a < 60, B(a, b) for a < 70, b < 12, and a = 2ᵏm − 3 for k = 2 … 9, m = 1 … 13), no mismatch. From A(7) (step 98 of the real run) the rules give exactly the real sequence A(7), B(2,4), A(12), A(20), A(32), A(50), A(77), B(37,39), B(52,27), B(41,39), A(104), A(158), A(239), B(118,120), A(360), A(542), …
  - **Run of the rules:** 200,000 events from A(7) (a then has about 21,600 digits): no HALT. The power k of 2 in a + 3 at the B events with a ≡ 1 (mod 4) is distributed like 2⁻ᵏ (k = 2: 8171, 3: 2842, 4: 1349, …, 11: 6), so HALT (m = 1) has a chance of about 1/a per such event; summed over all events about 3 %, almost all of it from the first few small events. **Probviously nonhalting**, as on Discord, but with the corrected rules.
- **Conclusion (22 Nov 2026): simulation alone cannot prove NONHALT here.**
  - What simulation can do:
    - Prove HALT, if it happens; the run itself is then the proof.
    - Show that the machine does not halt up to some point, here up to the 200,000th event, with a ≈ 10^21,600. It could still halt later.
    - Prove NONHALT only in a special case: when the run falls into a structure that repeats exactly, such as a cycle or an attractor as for no. [52](#52). Then a finite computation plus an induction shows that it goes on forever. For no. 85 there is no sign of this: the power k of 2 in a + 3 jumps at random (distributed like 2⁻ᵏ), and nothing repeats.
  - Why NONHALT is so hard here: with the correct rules the question has become a pure question about numbers: does the sequence of values a at the B events with a ≡ 1 (mod 4) ever hit a number of the form 2ᵏ − 3 exactly? This is a Collatz-type problem. The map mixes the divisions by 2 and the factors 3/2 so that one cannot predict which power of 2 divides the next a + 3. This is why such a machine is called a cryptid: a proof would be equivalent to an open mathematical problem, as for Antihydra.
  - What can realistically be shown:
    - The rules themselves can be proved exactly, also in Rocq. This would reduce the machine cleanly to the number problem, which would be progress.
    - The probability estimate: a chance of about 1/a per event, about 3 % in total, almost all of it in the first steps, which are already past. This is not a proof.
  - For the holdout this means: no. 85 is very probably a "probviously nonhalting cryptid", but by today's knowledge not decidable.

<img src="diagrams/1RB0RF_0LC1RE_---1LD_1LE0LB_0RF0LD_1RD1RA.png" alt="space-time diagram" height="350">

</details>

<a id="86"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [86](#t86). `1RB0RE_1RC0RF_1LD1RA_1LB1LD_1RA1LB_---0LD` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1099, Bell-like
- diagram: 366,736 steps, tape width 1001 cells
- No BusyBeaverWiki article (checked 22 Nov 2026).
- **Related to no. [70](#70) (22 Nov 2026).** No. 70 is exactly equivalent to no. 86 **started in state B** (two transitions differ, B1 and F1, but they are used only in a 3-step detour that gives the same configuration; proof in chapter 70). The run of no. 86 from A is in lockstep with the run of no. 70 from about step 3.5·10⁵ on (all 44,200 left events up to 3·10⁹ steps equal, step offset 1,082); only a short frozen part at the right end of the tape differs. Structure: a 3/2 Bell, see chapter 70. Bell macros and HALT analysis: chapter 70 (they apply to the common left part; the frozen right ends, 70: blocks 8, 4, 4 and 86: blocks 8, 8, contain no block of length 1).

- **Check: no. 86 behaves exactly like no. 70 (24 Nov 2026, tools in `scan/m86/`).**
  - *Direct simulation* (`rec86.c`, both machines from the blank tape in state A). At every new leftmost cell (state A for no. 70, state B for no. 86) the tapes were compared as run-length lists. From record 120 of no. 70 (step 21,803) = record 110 of no. 86 on, **all 44,471 records up to step 3·10⁹ are equal** except the right ends: no. 70 ends with `0^28 1^4 0^2 1^4`, no. 86 with `0^10 1^8`. The step offset is constant: no. 86 reaches each common configuration exactly 1,082 steps earlier than no. 70.
  - *Why the right ends never matter.* In the Bell picture the right end of the tape is the bottom of the stack. With `sim70bottom.c` (`sim70dz.c` plus a monitor) the smallest number of stack entries left below the deepest entry read in a Bell was recorded for 3·10⁸ Bells: from Bell 25 on at least 15 entries (from Bell 19 on at least 14), after Bell 204 at least 119, and then growing like the stack itself (about 0.56 entries per Bell; at Bell 2.7·10⁸: 150,684,127 entries left untouched below). The run with `-d` (deep stack discarded) never needed the deep stack. So the head never comes near the frozen right ends again; the early part (up to about Bell 25) is covered by the direct comparison.
  - *Consequence.* No. 86 has the same Bell sequence, the same x, the same stack (apart from its bottom) and the same events as no. 70: all results of chapter 70 hold for no. 86 too (blocks 9/7/5, the gap analysis, the rate of about 10⁻¹⁹ to 10⁻²⁰ per Bell, median about 10¹⁹ Bells). HALT happens in the common left part, so **no. 86 halts if and only if no. 70 halts**, 1,082 steps earlier, as long as the reading never reaches the stack bottom; that would need the whole stack to be eaten, which the data rule out in practice (the distance grows linearly). This is a check by computation, not yet a formal proof; a formal proof would combine the detour equivalence (chapter 70) with an invariant that the bottom of the stack is never read.

- **The right ends are not equivalent (end test, 24 Nov 2026, `m86/cut86.c`).** In aligned real configurations of both machines the stack was cut down to a few entries, so that the head soon reaches the different right ends. With 6 or more runs kept (about 3 stack entries), both machines stay equal for 300 records. With only 2–4 runs kept they **diverge**: the ends `0^28 1^4 0^2 1^4` (no. 70) and `0^10 1^8` (no. 86) get eaten (the last gap shrinks by 4 in both), and no. 86, with the much shorter gap, runs out first. So the equality of nos. 70 and 86 really depends on the stack bottom never being reached.
- **Possible proof path for the invariant "the stack bottom is never read".** An adversary check: let an adversary choose the parity in every Bell so that the stack shrinks as much as possible. If even then the stack grows in the long run (bounded read depth, positive minimum drift), the bottom can never be reached; this is a finite check and could be proved formally. If the adversary can keep the stack small (a repeatable sequence of Bells that removes more than it adds), there is no structural proof, and the invariant depends on the actual parity sequence, a Collatz-type question. Needed first: the finite parametric rule set of the Bell map (see chapter 70, "What could realistically be proved", point 1); with the more than 150,000 learned single rules the state space is infinite, because the gaps grow without bound. Hint from the data: in the real orbit the distance to the bottom never shrank after Bell 200, but the stack length can drop from one Bell to the next (e.g. 27 → 25).

<img src="diagrams/1RB0RE_1RC0RF_1LD1RA_1LB1LD_1RA1LB_---0LD.png" alt="space-time diagram" height="350">

</details>

<a id="87"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [87](#t87). `1RB1LC_1RC0RF_1RD0LB_1RE0LD_1LF---_0RA1LA` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1100, Bell-like
- diagram: 439,921 steps, tape width 1001 cells
- **Compared with no. [69](#69) (22 Nov 2026, `m69/`).** The tables are far apart: under every renaming and mirroring at least 9 of 12 transitions differ (`rel69_87.py`). The dynamics are different too:
  - Right-edge events in state E: `(1100)^n 100100 1111 E>` with n = 23, 73, 228, 708, 2,196 (steps 5,212 … 38,979,322), then `(1100)^6808 11 1100 1111` at step 374,132,455 (`rle87.c`); n grows by a factor of about 3.1 per round, i.e. exponentially, not tetrationally as in no. 69.
  - Inside a round, the left part `(1100)^k` grows by one unit about every second left event, while the right part is a word over the pieces `10` and `110` that is read and rewritten piece by piece (left events in state A). No. 69 instead has two plain counters (10)^n 1^m.
  - So nos. 69 and 87 are not similar in any precise sense. The word over `10` / `110` in no. 87 looks more like a tag-system-like process, which fits the suspicion of HALT or TC; it needs its own analysis.
- **Own analysis (23 Nov 2026, `m87/`).**
  - **Rounds.** A round starts and ends with state E on a new rightmost cell; the tape is then `(1100)^n T E>` with a short tail word T. Real run: (23, T₂) → (73, T₂) → (228, T₂) → (708, T₂) → (2196, T₂) → (6808, U) with T₂ = `1001001111` = (100)² 1111 and U = `1111001111` (steps 5,212 … 374,132,455). `round87.c` runs one round from any (n, T) and reproduces all real rounds exactly (e.g. 23 → 73 in 39,102 steps).
  - **Inside a round** (`raw87.c`, left events in state A): the block (1100)^n is first turned into a word over a = `110`, b = `10` of the form aaa (aab)^N; then the word is consumed from the left while (1100)^k grows (k grows by 3 per aab); in between there are short phases in which the word is shifted by one cell (`0110110101…`) and rewritten. The new n is the final k.
  - **Round map depends on the tail** (synthetic starts, n < 60): it is affine in n with a short period, but the slope depends on T:
    - T = (100)² 1111: n' = 3.1 n + c(n mod 10) (pairs 2m − 1, 2m give the same result; n + 10 → n' + 31), and the new tail is (100)^j 1111 with j = 1, 2, 3 or U, depending on n mod 10. This is the factor 3.1 of the real run.
    - T = (100)¹ 1111: n' = (n + 11)/2 (halving); T = (100)⁰ 1111 = `1111`: n' = n − 2; T = (100)³ 1111: n' = (n + 11)/2 with a new kind of tail.
    - T = U: no simple affine form; n' jumps by factors of about 3 at thresholds of n (e.g. 11 → 90, 12 → 287, 14 → 894, 22 → 2,847, 30 → 8,905): such a round contains several sub-rounds; an event definition for them is still missing.
  - **HALT** (E1 is the undefined transition) is decided at the right end of the tail, within 50–200 steps of a round start: e.g. every tail ending in `100 1^r 001111` with r ≥ 3 halts, while r = 1 and r = 2 continue (`tails87.py`: 160 HALTs among 1,500 random tails built from the pieces `100`, `1111`, `11`, `1100`). The tails of the real run so far are all of the non-halting kinds.
  - **Picture:** a vampire-like system: one large number n (factor 3.1, or 1/2, or −2 per round, depending on the tail) and a tail word that changes with n mod 10 (and more); a HALT needs a certain tail. With the tail as a growing word this is also close to a tag system, which fits the suspicion "HALT or TC".
  - **Next step:** an event definition for the sub-rounds of a U-round; then the round map can be learned on the fly as for no. 70 (affine in n for fixed tail and residue), and the run can be continued far beyond direct simulation.
- **DeepMind's closed map and the fate of no. 87 (23 Nov 2026, `m87/dm87.py`, `m87/fate87.py`).** The [cryptids repository](https://github.com/google-deepmind/cryptids/tree/main/BusyBeaver/BB6) gives a complete, kernel-verified map for no. 87 with the configurations R₁(n) = (1100)^n 100 A>, R₂(n) = (1100)^n 100100 A>, Q(n) = (1100)^n 111100 A>, S₄(n), S₆(n) (the tape read from the left; our "round with tail T₂" is R₂, "tail U" is Q) and a scan transducer Φ for Q, S₄, S₆. In Python (`dm87.py`) it reproduces our real rounds exactly: S₆(1) → R₂(23) → R₂(73) → R₂(228) → R₂(708) → R₂(2196) → Q(6808), and then
  - **Q(6808) → S₆(n) with n of 772 digits** (computed exactly; the real machine needs about 10^1500 steps for it). The next scan has about n/2 ≈ 10⁷⁷¹ steps of Φ: out of reach. So no. 87 is **tetrational**, like nos. 63, 69 and 98.
  - **R₁ is a trap:** R₁(n) → R₁(n + 5) for n ≥ 2 forever, so reaching R₁ means nonhalting. R₂ goes to R₁ (2/5), R₂ (2/5) or Q (1/5). A scan ends in HALT only for S₆ (end index 3, or τ₃ with r = 3).
  - **Fate (heuristic):** outcomes of 300 exact scans per type (n between 1,500 and 3,000) give an absorbing chain: P(HALT eventually) ≈ **6 %** from S₆ (the current state), 3 % from Q, 1 % from R₂; otherwise the machine ends in the R₁ loop. **No. 87 is therefore probably nonhalting (about 94 %)**; deciding it needs the outcome of a scan of length about 10⁷⁷¹, which no known acceleration provides.

</details>

<a id="88"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [88](#t88). `1RB0LE_1RC0RF_0RD0RB_1RE0RC_1LA0LA_1RA---` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1102, Bell-like
- diagram: 124,792 steps, tape width 1001 cells
- **Structure (9 Nov 2026).** Tools: `scan/m88/`, generic tools `scan/mgen/`. The tape grows to the right (the scripts use the mirrored machine). At a phase start, read from the head, the tape has:
  - a short piece;
  - one long zero gap Z;
  - a list of zero gaps separated by `111` markers;
  - a fixed piece at the far end.

  In each phase:
  - the head fills Z with `01` and then rebuilds it;
  - Z doubles (ratio 2.000 ± 0.001, so the steps grow ×4 and log10(steps) by 0.602 per phase);
  - every long gap of the list grows by a factor of about 3/2.

  All gaps are odd. Changing one gap by an odd number removes it, so the parity is part of the structure. Short gaps appear, merge and vanish; up to 11 long gaps were present at the same time. This is the "several counters, 3/2 or doubling" of the Holdout Guide.
- **HALT condition.** HALT needs F on a 1, and F comes only from B on a 1 (`0RF`). So B has to step onto a run of at least two 1s in its direction of motion: a `111` marker or the `11` at the far end.
- **Run.** Accelerated simulator (40-cell blocks, `ph88.py`): 493 phases up to 10³⁰⁰ steps in 5 minutes, 1,655 phases up to 10¹⁰⁰⁰ steps in about half an hour (`ph88_1e1000.txt`), no HALT (`ph88.txt`).
- **Halting tests.**
  - `hit88.py`: started from real phase starts (the unchanged restart reproduces the real phases exactly), with every long gap changed by a random even number 0 … 38. 60 runs × 25 phases and 259 runs × 40 phases, together 11,860 phases: no HALT.
  - `fam88.py`: direct simulation of the first 9 real phase starts with all gaps changed by even random amounts, 120 runs × 3·10⁸ steps: no HALT. Without the parity rule (`fam88b.py`, 40 runs × 3·10⁷ steps): no HALT.
  - `rnd88.py`: completely random tapes of 1-runs and 0-runs: 2 of 600 halt within 10⁷ steps.
- **Assessment (estimate).** No halting mechanism was found. With no HALT in 11,860 phases, the chance per phase is below about 2.5·10⁻⁴ (95 % bound), and probably much smaller. If there were a constant chance per phase, the total would grow without limit, but the tests give no sign of such a chance. No restart and no repeating structure (TC) was seen. **HALT unlikely.**

<img src="diagrams/1RB0LE_1RC0RF_0RD0RB_1RE0RC_1LA0LA_1RA---.png" alt="space-time diagram" height="350">

</details>

<a id="89"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [89](#t89). `1RB---_1RC1RE_1LD0LE_1RF0LC_0RD0RA_0RB1RD` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [44](#44), [81](#81), [96](#96), other start state (13 Nov 2026).** No. 89 is no. 44 (mirrored) started in state F; no. 81 started in state F; no. 96 started in state F. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1104, Bell-like
- diagram: 146,380 steps, tape width 1001 cells

<img src="diagrams/1RB---_1RC1RE_1LD0LE_1RF0LC_0RD0RA_0RB1RD.png" alt="space-time diagram" height="350">

</details>

<a id="90"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [90](#t90). `1RB1LB_1LC1LA_1RD0LB_1RA1RE_1RF0RD_---1RD` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1108, Bell-like
- **DeepMind cryptids (23 Nov 2026):** odometer acceleration E(a, L, d, R) with explicit rules (drain Λ, boundary bounce η; HALT when d is odd at the boundary with empty R), kernel-verified in Lean; see the section [DeepMind cryptids repository](#deepmind-cryptids-repository-23-nov-2026).
- **Own analysis with the DeepMind map (23 Nov 2026), tools in `scan/m90/`:**
  - `dm90.py` implements the map (section 2.2). `check90.py` compares it with a direct TM simulation (state E reading 0 between two well-formed stacks): all 17,924 such events in 2·10⁸ TM steps are exactly the map states, in order.
  - **Bell rule** (4 macro steps, checked against the plain map): (0, [0ⁿ, 3, 1], 5, [0ᶜ]·R) → (0, [0ⁿ⁺⁵, 3, 1], 5, [0ᶜ⁻²]·R). One Bell eats a zero run of R two entries at a time while the zero run of L grows by 5.
  - `fast90.py`: run-length encoded stacks, big integers, Bell jumps (checked against the plain map up to 3·10⁶ macro steps). 100,000 Bells take 30 s; 400 Bells take well under a second. `stats90.py` prints the statistics below.
  - **Growth:** per Bell, the zero count of L grows by a factor of about 5/2 and the macro step count by a factor of about 2.5. After 100,000 Bells, |L| ≈ 2^132196, while R has only 213,611 entries (about 2.1 new entries per Bell, mostly 0 and multiples of 5).
  - **HALT condition:** HALT needs R to be used up completely (η or T with R = ε and d odd). R is read only from the top. Between two Bells, R never shrinks by more than **7 entries** below its length at the previous Bell (100,000 Bells: depth 4: 58,002, 5: 31,278, 6: 10,538, 7: 181, never 8 or more). R was empty only 3 times, all at the very start.
  - **Assessment:** R is a write-once record that grows linearly, and only its top few entries are ever read again. HALT would need the whole stack to be eaten, which never comes close to happening. **Probably nonhalting.** Not a proof: the top of R depends on the parity of the huge counter (Collatz-like, n → about 5n/2). A proof would need a finite abstraction of the top of R that shows the read depth stays bounded.
- **Random-walk estimate (27 Nov 2026):** R grows by about 2.1 entries per Bell, and the largest drop below the previous Bell in 100,000 Bells is 7 entries. HALT needs a drop of the whole stack (≥ 213,611 entries). A walk with this drift and these short excursions gives no measurable HALT rate: P(HALT) from the current state is effectively 0. **Probably nonhalting**; no basis for HALT > 90 %.
- **No barrier in the stack (30 Dec 2026, [`closed/bar.py`](closed/bar.py)):** with chosen residues of the big number whole stacks (no. 90: up to 47 entries, no. 104: up to 30) are eaten completely. So a nonhalting proof needs knowledge about these residues; a proof with free residues, as for nos. [75](#75) and [106](#106), is impossible here.
- diagram: 318,582 steps, tape width 1001 cells

<img src="diagrams/1RB1LB_1LC1LA_1RD0LB_1RA1RE_1RF0RD_---1RD.png" alt="space-time diagram" height="350">

</details>

<a id="91"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [91](#t91). `1RB0LA_1RC0RE_0LD0RF_1LA1LD_0RA1RE_---0LC` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0LA_1RC0RE_0LD0RF_1LA1LD_0RA1RE_HHH0LC.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0LA_1RC0RE_0LD0RF_1LA1LD_0RA1RE_HHH0LC.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid.
- **Same table as nos. [80](#80), [108](#108), other start state (13 Nov 2026).** No. 91 is no. 80 (mirrored) started in state B; no. 108 started in state D. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **Search for a halting level (29 Dec 2026):** the runs of nos. 80, 91 and 108 are sequences of levels, and one rare kind of level halts (Lean, [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/blob/main/holdouts/1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB/LEVELS.md)); about 40 million levels of each machine were followed there without a halt, the chance is about 6·10^-9 per level (model). Own program with little memory that can be stopped and continued: [`m80/`](m80/).
- BB6 sheet: row 1110, Bell-like
- diagram: 389,932 steps, tape width 1001 cells

<img src="diagrams/1RB0LA_1RC0RE_0LD0RF_1LA1LD_0RA1RE_---0LC.png" alt="space-time diagram" height="350">

</details>

<a id="92"></a>
## 🟩 [92](#t92). `1RB0RA_0RC0LB_1LD1RF_1LE1RA_1RD1RB_1LA---`

<details><summary>show / hide</summary>

- **Same table as nos. [78](#78), [79](#79), other start state (13 Nov 2026).** No. 92 is no. 78 (mirrored) started in state D; no. 79 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **HALTS: Rocq proof merged in busycoq 30 Dec 2026 (PR [#171](https://github.com/ccz181078/busycoq/pull/171), [`FibStackHalt.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FibStackHalt.v), simplified by ccz181078);** second proof in PR [#173](https://github.com/ccz181078/busycoq/pull/173) (Alex Gu, not merged). The assessment "probably nonhalting" of 27 Nov 2026 below was wrong: its tests were far too short to see a halt.
- BB6 sheet: row 1113, Bell-like
- **27 Nov 2026:** same macro dynamics as no. [78](#78) (same prefix forms and marker sea, other marker positions, one extra `1010` defect). See chapter [78](#78) and `scan/m78/`. **Probably nonhalting**, no basis for HALT > 90 %.
- diagram: 615,561 steps, tape width 1001 cells

<img src="diagrams/1RB0RA_0RC0LB_1LD1RF_1LE1RA_1RD1RB_1LA---.png" alt="space-time diagram" height="350">

</details>

<a id="93"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [93](#t93). `1RB0LC_1RC1RE_1LA0LD_0RB0RA_1RB1RF_1RD---` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LC 1RC1RE 1LA0LD 0RB0RA 1RB1RF 1RD--- - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LC_1RC1RE_1LA0LD_0RB0RA_1RB1RF_1RD---)
- **Same table as nos. [51](#51), [61](#61), [71](#71), other start state (13 Nov 2026).** No. 93 is no. 51 (mirrored) started in state B; no. 61 started in state E; no. 71 started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1114, Bell-like
- diagram: 188,839 steps, tape width 1001 cells

- **Macro analysis (13 Nov 2026, `m44/first51.py`, `m44/orbit_start.py`).** This is the table of no. 51 started in state B. From the blank tape it reaches the macro configuration C(6, empty) after 18 steps of no. 51 (the model C(m, r) with the memory word r, see [no. 51](#51)). From there the exact macro rules of no. 51 apply unchanged. The run was followed for 400 macro steps (m up to 161 digits, about 10^320 TM steps): no HALT. r is reset to empty again and again, and every reset is a new "lottery ticket" with the same 108-step halting path as for no. 51. Closest approach: 103 macro steps from HALT (macro step 250, r = [1, 1]). So the estimate of no. 51 applies: about 3^−80 per reset (wiki), halting time around 10^10^38; probviously halting, out of reach for simulation.

<img src="diagrams/1RB0LC_1RC1RE_1LA0LD_0RB0RA_1RB1RF_1RD---.png" alt="space-time diagram" height="350">

</details>

<a id="94"></a>
## 🟩 [94](#t94). `1RB0RA_1LC0LE_1RA1LD_0LB1LF_1LD0RC_1LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Merged (9 Dec 2026):** busycoq [commit e4a955c](https://github.com/ccz181078/busycoq/commit/e4a955c20b65a1ed478e83a402babcbeb6bd662f) "BB6: prove two nested-bouncer holdouts nonhalting" integrates a simplified shared proof for nos. 94 and 103 (holdouts 112769 and 152969, from PRs #130 and #138; arithmetic invariant by fractal-geometry-explorer). Both nonhalt theorems are closed under the global context.
- **busycoq PR [#130](https://github.com/ccz181078/busycoq/pull/130) (open, 5 Dec 2026): nonhalting proof.** "Add H112769: 1RB0RA_1LC0LE_1RA1LD_0LB1LF_1LD0RC_1LB--- never halts": a port of the Lean proof `never_halts` from busy-beaver-explorer (`holdouts/1RB0RA_1LC0LE_1RA1LD_0LB1LF_1LD0RC_1LB---/lean`) to busycoq; theorem `H112769_OneRun.nonhalt : ~ halts tm c0`, no assumptions (coqchk passes). Not merged yet. No. [103](#103) has the same transition table (mirrored, start B) and is not covered.
- **Same table as no. [103](#103), other start state (13 Nov 2026).** No. 94 is no. 103 (mirrored) started in state C. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1116, Bell-like
- diagram: 437,402 steps, tape width 1001 cells

<img src="diagrams/1RB0RA_1LC0LE_1RA1LD_0LB1LF_1LD0RC_1LB---.png" alt="space-time diagram" height="350">

</details>

<a id="95"></a>
## 🟩 [95](#t95). `1RB0LE_1RC---_1RD1RE_1LA0RF_0RC0LA_0LC0RB` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB0LE 1RC--- 1RD1RE 1LA0RF 0RC0LA 0LC0RB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB0LE_1RC---_1RD1RE_1LA0RF_0RC0LA_0LC0RB)
- DeepMind (repository status 28 Nov 2026): [`M_1RB0LE_1RCHHH_1RD1RE_1LA0RF_0RC0LA_0LC0RB.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB0LE_1RCHHH_1RD1RE_1LA0RF_0RC0LA_0LC0RB.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Status:** **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173))
- **From the Rocq proof:** `1RB0LE_1RC---_1RD1RE_1LA0RF_0RC0LA_0LC0RB`. No custom checker: only `ES_v3` and `Individual62`. The machine has no chaotic tail. At its left records the tape is a few periodic blocks with counts plus a short fixed end word, so it runs as a register machine on eight tape forms. Every rule is linear in the counts, for example N1(a, b, d) -> N1(a+3, b+12, d-2); the only case splits are small d, parity of the counts, and z = 1..5 at the end of a conversion. An inductive invariant of linear inequalities keeps every rule applicable, and no rule halts. The main theorem is `progress_nonhalt` on that invariant, with 34 one-line rules (`es'`, or a local `esr` for more than three counts). Before Rocq: the register machine equals the plain machine's tapes cell by cell on all 4,534 records from step 50,497 to 5.1e9.

- BB6 sheet: row 1117, Bell-like
- diagram: 599,812 steps, tape width 1001 cells

<img src="diagrams/1RB0LE_1RC---_1RD1RE_1LA0RF_0RC0LA_0LC0RB.png" alt="space-time diagram" height="350">

### No. 95: Bell types (29 Oct 2026)

**Tape at a Bell start** (head at the blank left end, state A; written left to right):

    (1000)^a   [middle counters]   001 0^7   U^k   1 0^5 1 0^3 101          U = 1 0^5 1 0^7  (14 cells)

- **Left block** (1000)^a. It grows by 3 for every two units of U that are used up.
- **Reservoir** U^k. Each pass of the head over the tape uses up one unit.
- **Middle counters.** These are long alternating stretches (10)^x between the left block and the reservoir. Each one is one counter.
  - With one counter: x grows by 12 per two units.
  - With two counters x, y: x grows by 7 and y by 5 per two units (the two swap places within each cycle).
- **End of a Bell.** When U is used up, the rightmost counter, of length c, is rebuilt into the new reservoir with about c/2 units. The other counters stay in the middle.
- **Start of type A.** A Bell without counters first converts the old left block: it becomes (0010)^z, which is used up step by step while new counters arise at the same time. In the end there are one, two or three counters, depending on the phase at which z reaches 0.

So the machine is a list of counters (similar to no. 31):
- the reservoir is used up;
- the counters grow linearly;
- at the end of each Bell the rightmost counter becomes the next reservoir.

**Types.** The type is the number of middle counters at the Bell start: **A** = none, **B** = one, **C** = two. No Bell with three counters occurred.

**Order of the first 102 Bells** (Bell 1 at step 1,613, Bell 102 at about 1.06·10⁷⁹ steps):

    AABABABACB ABACBACBBA ABBAABBAAB CBBCBBBBAB ABBBBCBABB BCBAABBBBB BBABABBAAB BAACBBAABA BBBABBBCBB BAABBAACBA BA

- **Frequencies:** A 35, B 57, C 10.
- **Transitions:** BB 28, BA 24, AB 19, AA 10, CB 10, AC 5, BC 5.
- **Fixed rule:** C is **always** followed by B. A and B can be followed by A, B or C.
- **First 16 Bells:** they alternate almost strictly (A B A B A B A C B A B A C B A C). After that, runs like BB, AA and BBBB… appear.
- **No period** can be seen. The next type is **not** determined by the parity (or the residue mod 4) of a, k or the counters. Apparently it depends on finer phase relations, e.g. where in its cycle the conversion of the left block ends.
- **Growth:** the number of steps grows by a factor of about 6 per Bell.
- **No HALT** within the 102 Bells. HALT needs B1 (`---`); a condition for it has not been derived.

<p align="center"><img src="diagrams/m95_bell_types.png" alt="Bell types of no. 95" width="760"></p>

**Fast simulation** (`m95/`). Usage: `python3 fastbe.py TM MAXEVENTS > out.txt; python3 classify.py out.txt`. The simulation has three levels:
- **Chain steps** (`chain.py`). A run w^c of identical words is crossed in one step if the head leaves one copy on the far side in the same state. A variant with a "backsymbol" also handles zigzag passes, where the head bounces back over cells it has just written.
- **Canonical form** (`fast.py`). Whenever the head stands at a blank end of the tape, the tape is brought into a canonical run-length form.
- **Extrapolation.** If the same run structure recurs with the same count differences over two periods, as many periods as safe are skipped in one go. The step count is extrapolated quadratically.

Checks:
- `val.py`: the chain simulator agrees configuration by configuration with direct simulation.
- The Bell starts agree with direct simulation (`ex4.c`, up to 2.2·10¹⁰ steps, 11 Bells), up to a constant offset of the event point.
- Two runs with different thresholds for the extrapolation give the same step numbers and types for all 102 Bells.
- The result `m95/bells_102.txt` took 100 seconds.

</details>

<a id="96"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [96](#t96). `1RB1RE_1LC0LE_1RD0LB_0RA1RC_0RC0RF_1RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [44](#44), [81](#81), [89](#89), other start state (13 Nov 2026).** No. 96 is no. 44 (mirrored) started in state D; no. 81 started in state C; no. 89 started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1118, Bell-like
- diagram: 149,689 steps, tape width 1001 cells

<img src="diagrams/1RB1RE_1LC0LE_1RD0LB_0RA1RC_0RC0RF_1RA---.png" alt="space-time diagram" height="350">

</details>

<a id="97"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [97](#t97). `1RB1LB_1RC1LD_1LA1RE_1RD0LA_0RB0RF_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as nos. [72](#72), [73](#73), other start state (13 Nov 2026).** No. 97 is no. 72 (mirrored) started in state B; no. 73 started in state C. The runs never meet (see no. 73). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1121, Bell-like
- diagram: 515,725 steps, tape width 1001 cells
- **Exact level map (10 Nov 2026).** Tools: `scan/m97/` together with `scan/m105/` (`gmap2.c`, `glev2.py`). The tape grows to the right (the scripts use the mirrored machine).
  - The level start is `(110)^n W` in state E, head at the end of the tape. For n = 2q + r the next level starts with n′ = 3q + e (a 3/2 Bell).
  - The first levels agree with direct simulation (n = 19, 52, 85, 132, …). 50,000 levels up to n ≈ 10⁸⁸⁰⁶: no HALT, residues equally distributed. The tail entries are small: ≥ 12 in 9.3 % of the levels, ≥ 24 in 0.6 %, at most 45.
- **Same level map as nos. 72 and 73.** All 174 table entries that no. 97 uses are identical to those of no. 73 (and no. 72). The three machines run the same Bell system from different starts.
- **All residue sequences (`clos97.py`).** The exact closure over every sequence of residues up to depth 400, for all tails up to 3,000 cells, contains no HALT (1,850 tails, 256 branches over the cap).
- **Assessment (10 Nov 2026).** As for nos. 72 and 73: no residue sequence leading to a HALT is known, so no. 97 is probably a real non-halter. A proof for the common Bell system would decide all three. **HALT very unlikely; proof candidate together with nos. 72 and 73.**

<img src="diagrams/1RB1LB_1RC1LD_1LA1RE_1RD0LA_0RB0RF_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="98"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [98](#t98). `1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA` (for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1LA 1LC0RE 1LF1LD 1RE0LC 1LB1RA ---0LA - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA)
- BB6 sheet: row 1123, Bell-like
- diagram: 1,197,278 steps, tape width 1001 cells
- **BusyBeaverWiki article:** [1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA](https://wiki.bbchallenge.org/wiki/1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA): potential cryptid found by Marco Dos Santos (with Gemini), "probvious behavior not yet analyzed". His rules use C(a, b, c, d) = `0^inf 1^(a+1) C> 00 1^(b+4) (01)^c 1^d 011 0^inf`, d ∈ {3, 6}; start C(4, 0, 0, 3) after 162 steps.
- **Analysis (22 Nov 2026, `m63/`).**
  - **Wiki rules checked:** all 3,072 synthetic starts a < 12, b < 16, c < 8, d ∈ {3, 6} agree with the wiki rules, including all HALT cases (`m63/checkC.py 98`, `m63/synC.c`). The start C(4, 0, 0, 3) at step 162 was confirmed.
  - **Structure:** the inner loop C(a + 2, b, c, d) → C(a, b + 3, c, d) turns a into b with a factor 3/2; at a ≤ 1 the next pass starts with C(a + b + 4, 3, c − 2, d). So c is a counter that goes down by 2 per pass of a hydra-like map n → about 3n/2. When c reaches 0 or 1, the round ends: HALT for C(0, odd, 0, 3), C(0, even, 1, 3) (and via d = 6), otherwise a reset with a new c ≈ b/2. Since b has grown by (3/2)^(c/2) in the round, the rounds grow tetrationally.
  - **Macro run** (`m63/macro98.py`, the a-loop in one jump): 4 round ends without HALT; the start values of c are 3, 5, 23 (k = 2, 5, 23 in the real run), then about 1137 (the round in which the real run is at 6·10⁶ steps, `evL.c`), and after it c has 101 digits. That round needs about 10¹⁰¹ passes of the hydra-like map, which cannot be accelerated; its end, and with it the next HALT test, comes after about 10^10^100 steps.
  - **Assessment (estimate):** the chance at each round end is about 1/4 (one parity of a and one parity of b), so no. 98 is, like no. 63, a **tetrational, probviously halting cryptid**; whether the next round end halts cannot be computed.
- **Related to no. [63](#63) (22 Nov 2026).** Renamed no. 63 differs from no. 98 only in D0 and has the same configurations and the same inner loop; only the left-end turnaround is shifted by one cell (details in chapter 63). No. 98 is not in mxdys' equivalence class of no. 63.

<img src="diagrams/1RB1LA_1LC0RE_1LF1LD_1RE0LC_1LB1RA_---0LA.png" alt="space-time diagram" height="350">

</details>

<a id="99"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [99](#t99). `1RB0RC_1LC1RF_1RE0LD_1LC1LA_---1RD_0RB0RA` (for later analysis)

<details><summary>show / hide</summary>

- **Same table as no. [76](#76), other start state (13 Nov 2026).** No. 99 is no. 76 (mirrored) started in state E. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1124, Bell-like
- diagram: 593,858 steps, tape width 920 cells

<img src="diagrams/1RB0RC_1LC1RF_1RE0LD_1LC1LA_---1RD_0RB0RA.png" alt="space-time diagram" height="350">

</details>

<a id="100"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [100](#t100). `1RB1RD_1LC0RD_1RF1RB_1LE0RA_0LB0LE_---0RC` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1126, Bell-like
- **DeepMind cryptids (23 Nov 2026):** closed Collatz reduction (`HasCollatzReduction`, `IsValidAcceleration`), kernel-verified in Lean; see the section [DeepMind cryptids repository](#deepmind-cryptids-repository-23-nov-2026). A fast simulator could be built from it.
- **Collatz map and HALT estimate (27 Nov 2026), tools in `scan/m100/`:** the map C(k, a, b) of the DeepMind reduction, transcribed and checked against the direct run (first 40 configurations identical). Accelerated run: 768,927 macro steps, numbers with about 73,700 digits, no HALT. Every HALT channel needs a small exact value (a = 0; a = 1 with b ∈ {0, 1, 7}; a = 7 with b = 0) or a drainB chain ending exactly at 5 (probability about 1/b). After 2,000 macro steps all values entering these channels have ≥ 195 digits. Estimated P(HALT) < 10^-190: **probably nonhalting**.
- diagram: 417,003 steps, tape width 1001 cells

<img src="diagrams/1RB1RD_1LC0RD_1RF1RB_1LE0RA_0LB0LE_---0RC.png" alt="space-time diagram" height="350">

</details>

<a id="101"></a>
## 🟩 [101](#t101). `1RB1RC_1LC0LF_1RF0LD_0RE1LB_1RC---_1LD0RA` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB1RC_1LC0LF_1RF0LD_0RE1LB_1RCHHH_1LD0RA.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB1RC_1LC0LF_1RF0LD_0RE1LB_1RCHHH_1LD0RA.lean) — **`IsHalt` proved in Lean** (halting).
- **busycoq (26 Nov 2026):** HALT proved in the open PR [#47](https://github.com/ccz181078/busycoq/pull/47) (Dahoas, "symbolic-token sibling holdouts #230 and #563", together with no. 84).
- BB6 sheet: row 1128, Bell-like
- diagram: 1,355,799 steps, tape width 1001 cells

<img src="diagrams/1RB1RC_1LC0LF_1RF0LD_0RE1LB_1RC---_1LD0RA.png" alt="space-time diagram" height="350">

</details>

<a id="102"></a>
## 🟩 [102](#t102). `1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_---0LD` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_HHH0LD.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/NonHalt/M_1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_HHH0LD.lean) — **`IsNotHalt` proved in Lean** (nonhalting).
- **Status:** **decided (never halts), 3 Nov 2026** ([Discord](https://discord.com/channels/960643023006490684/1239205785913790465/1567184717650862173))
- **From the Rocq proof:** `1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_---0LD`. No custom checker: only `ES_v3` and `Individual62`. At its left records in state D the tape is one of three forms, each a few periodic blocks with counts plus a short fixed word:
  * A(a, c) = `100 (101)^a 110 (011)^c`
  * B(j, b, c) = `10010111 (010)^j (110)^b 1110 (011)^c`
  * C(j, x, c) = `10010111 (010)^j 0 (011)^x 10 (011)^c`

  Every rule is linear in the counts. The loops are A(a, c) -> A(a-5, c+8), B(j, b, c) -> B(j+3, b-27, c+27) and C(j, x, c) -> C(j-24, x-27, c+54). The only case splits are the exits a = 1..5, b = 0..26 and j = 0..23, one rule each, and none of them halts. The main theorem is `progress_nonhalt` on an inductive invariant of linear inequalities, with 59 one-line `es'` rules. Before Rocq: the register machine equals the plain machine's tapes cell by cell on all 14,430 D records from step 672,894 to 7.55e9, with the invariant true at each. `Eqv_v3.v` (TM502) makes `1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0LB_---0LD` equivalent to this one.

- BB6 sheet: row 1129, Bell-like
- diagram: 1,113,602 steps, tape width 1001 cells

<img src="diagrams/1RB1RA_0LC0RA_1RC1LD_0LB1LE_1LF0RC_---0LD.png" alt="space-time diagram" height="350">

</details>

<a id="103"></a>
## 🟩 [103](#t103). `1RB0RE_1LC1RD_1LA0LC_0RA1RF_1RD0LB_1RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Merged (9 Dec 2026):** busycoq [commit e4a955c](https://github.com/ccz181078/busycoq/commit/e4a955c20b65a1ed478e83a402babcbeb6bd662f) "BB6: prove two nested-bouncer holdouts nonhalting" integrates a simplified shared proof for nos. 94 and 103 (holdouts 112769 and 152969, from PRs #130 and #138; arithmetic invariant by fractal-geometry-explorer). Both nonhalt theorems are closed under the global context.
- **busycoq PR [#138](https://github.com/ccz181078/busycoq/pull/138) (open, 8 Dec 2026, fractal-geometry-explorer): nonhalting proof.** "BB6 NONHALT 1RB0RE_1LC1RD_1LA0LC_0RA1RF_1RD0LB_1RAHHH" proves in Rocq that no. 103 never halts. Not merged yet. (No. [94](#94), same transition table, is covered by PR [#130](https://github.com/ccz181078/busycoq/pull/130).)
- **Same table as no. [94](#94), other start state (13 Nov 2026).** No. 103 is no. 94 (mirrored) started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1130, Bell-like
- diagram: 415,453 steps, tape width 1001 cells

<img src="diagrams/1RB0RE_1LC1RD_1LA0LC_0RA1RF_1RD0LB_1RA---.png" alt="space-time diagram" height="350">

</details>

<a id="104"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [104](#t104). `1RB1RE_1LC1LB_1LE0LD_1LE1LC_0RF1RA_---1RA` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1133, Bell-like
- **DeepMind cryptids (23 Nov 2026):** odometer acceleration E(d, R) with explicit rules (Σ, Ω; HALT when R is empty and d is odd), kernel-verified in Lean; see the section [DeepMind cryptids repository](#deepmind-cryptids-repository-23-nov-2026).
- **Own analysis with the DeepMind map (23 Nov 2026), tools in `scan/m104/`:**
  - `dm104.py` implements the map (section 2.5). `check104.py` compares it with a direct TM simulation: all 6,960 events in 5·10⁷ TM steps match the map states, in order.
  - **Bell rule** (1 macro step, exact for every odd d and c ≥ 2): (d, [3, 0ᶜ]·R) → (d+6, [3, 0ᶜ⁻²]·R). A Bell eats a long zero run two entries at a time; then 3–5 ordinary macro steps rewrite the top of the stack and push the next zero run, of length about d/2.
  - Simulators:
    - `sim104.c`: 64-bit, run-length encoded, with Bell jumps; runs about 100 Bells, up to d ≈ 10¹⁸. The plain map version gives the same state after 10⁸ macro steps.
    - `fast104.py` and `stats104.py`: big integers; 100,000 Bells in 7 s.
  - **Growth:** per Bell, d grows exactly as d → (3d + k)/2 with a small odd k, so by a factor of 3/2. After 100,000 Bells, d ≈ 10^17,600, while R has only 113,486 entries (about 1.13 new entries per Bell; values ≤ 39, mostly 0 and 3).
  - **HALT condition:** HALT needs the scan to run through the whole stack (all entries odd) with R empty and d odd. Between two Bells, the stack never shrinks by more than **13 entries** below its length at the previous Bell (100,000 Bells: depth 6: 65,218, 7: 24,561, 8: 6,313, 9: 3,522, 10: 299, 11: 82, 12: 2, 13: 2). The scan reached the bottom only 4 times, all within the first 13 macro steps. Even entries (about one per Bell) are never removed again.
  - **Assessment:** same picture as no. [90](#90). The stack is written once and grows linearly. The read depth has a fast-decaying tail, so the chance of eating the whole stack goes to zero. **Probably nonhalting**, Collatz-like in d (factor 3/2). Not a proof.
- **Random-walk estimate (27 Nov 2026):** the stack grows by about 1.13 entries per Bell, the largest drop in 100,000 Bells is 13 entries, and HALT needs the whole stack (≥ 113,486 entries) to be eaten. P(HALT) from the current state is effectively 0. **Probably nonhalting**; no basis for HALT > 90 %.
- **No barrier in the stack (30 Dec 2026, [`closed/bar.py`](closed/bar.py)):** with chosen residues of the big number whole stacks (no. 90: up to 47 entries, no. 104: up to 30) are eaten completely. So a nonhalting proof needs knowledge about these residues; a proof with free residues, as for nos. [75](#75) and [106](#106), is impossible here.
- diagram: 241,570 steps, tape width 1001 cells

<img src="diagrams/1RB1RE_1LC1LB_1LE0LD_1LE1LC_0RF1RA_---1RA.png" alt="space-time diagram" height="350">

</details>

<a id="105"></a>
## <img src="diagrams/mark_yellow.png" width="14" height="14" alt="yellow"> [105](#t105). `1RB1LF_1LC0RD_---1LA_0LA0RE_1LA1RA_1LB0LD` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1134, Bell-like
- diagram: 70,802 steps, tape width 319 cells
- **Exact level map (9 Nov 2026).** Tools: `scan/m105/` (see its README). The tape grows to the left.
  - The level start is `0 0 111 0 1^n W` in state A, head at the left end, with a tail W = `(0 1^k)*`. Inside a level the `1^n` is turned into `(1101)` units and back, so n grows by 4/3.
  - For n = 3q + r the next level starts with n′ = 4q + e, where e (+7, +11, …) and W′ depend only on (r, W). The table comes from direct simulation at two values of q, which must agree.
  - The first 11 levels agree with direct simulation. 100,000 levels up to n ≈ 10¹²⁴⁹⁵: no HALT, only 32 table entries, the largest tail entry is 7, and the residues of n are equally distributed.
  - The tail is a small counter. A run of levels with r = 2 builds a chain `2.3.3.3…`, which a level with r = 0 or 1 consumes.
- **Halting tests.**
  - `rhalt.py`: 2,100 levels from random (n, W) with n ≤ 2,000 and up to 6 tail entries of up to 3,000 ones. No HALT, and every level ends again in the form `0 0 111 0 1^n′ (0 1^k)*`.
  - `hmap.py`: n ≤ 45 with tails `0 1^k` and `0 1^k 011`, k ≤ 200: no HALT.
  - Unlike no. 25, no halting window was found anywhere in this family.
  - busycoq's verified CTL deciders (CTL62, 84 parameter sets of CPS_LRU, RWL_mod with modulus 3, 6, 9, 12, NG; `try.sh`): all fail.
- **Halting path found (9 Nov 2026, correction of the assessment above).** The closure of the tails under **all** residues (`clos2.py`) reaches a halting entry. From tail W = `0 1 1 0 1 0 1 0 1 0 1 1` (entries 2.1.1.1.2) a level with r = 0 halts, checked by direct simulation (n = 156: HALT after 15,411 steps).
  - `path105.py`: the shortest residue sequence from the real start tail `011` to it has 35 levels: r = 22222222222222022220222222022020200.
  - `constr105.py`: with the exact level map, n₀ = 9,766,370,237,762,426 follows exactly this sequence, so P(n₀, `011`) halts in level 35.
  - `ver105.py`: checked independently with the accelerated simulator, P(n₀, `011`) halts after 37,935,856,547,639,058,576,139,391,116,028,229,062,882 ≈ 3.8·10⁴⁰ steps.
- **Halting chance (Markov chain over the tails, `markov.py`).** With each residue taken with probability 1/3, the chance of a HALT is **1.1·10⁻¹⁴ per level**, constant from level 50 on. It does not depend on n, because the tail is reset again and again.
- **Assessment.** No. 105 is a Collatz-like lottery with a **constant** chance per level: "probviously halting", expected after about 9·10¹³ levels (50 % by 6·10¹³). A non-halting proof is impossible: it would contradict the construction above for suitable residues. **Potential cryptid (probviously halting), like no. 62.**
- **Discord (Peacemaker II, 22 Feb 2026).** The machine was already called an "energy vampire" similar to TM2, with an expected number of Bell iterations to the HALT "in the tens of trillions", ">100 trillion" in the worst case, and a size factor of about 4/3 per iteration. This agrees with the Markov estimate above (about 9·10¹³ levels).

  <img src="diagrams/discord_105_peacemaker.png" alt="Discord comment by Peacemaker II on 1RB1LF_1LC0RD_---1LA_0LA0RE_1LA1RA_1LB0LD" width="600">

- **Comparison with TM2 (vampire family, orbit O2).** Both machines are of the same type and could be simulated the same way: level table, divide and conquer, and pruning, since the next L residues depend only on the last L digits of n.

  | | TM2 (O2, `1RB0LA_0RC0RB_1LD1LA_1LC1RE_1RF0RD_1LC---`) | no. 105 (`1RB1LF_1LC0RD_---1LA_0LA0RE_1LA1RA_1LB0LD`) |
  |---|---|---|
  | level map | n → 3n/2 (residue mod 2) | n → 4n/3 (residue mod 3) |
  | halting chance per level (Markov) | 8.9·10⁻¹³ | 1.1·10⁻¹⁴ (about 80× smaller) |
  | expected HALT | after ≈ 1.1·10¹² Bells | after ≈ 9·10¹³ levels |
  | step count at the expected HALT | ≈ 10^(3.9·10¹¹) (the HALT found at Bell 7.3·10¹¹: ≈ 10^(2.6·10¹¹)) | ≈ 10^(2.25·10¹³) (at 50 %, 6.3·10¹³ levels: ≈ 10^(1.6·10¹³)) |
  | levels H for ≈ 59 % | 10¹² | ≈ 8·10¹³ |
  | largest number with pruning | ≈ 0.37·H bits ≈ 4·10¹¹ bits ≈ 46 GB | ≈ 0.33·H bits ≈ 2.7·10¹³ bits ≈ 3.3 TB |
  | run time | ≈ 13–14 days (`belldco`, 8 threads) to 10¹² | roughly 5,000× more: about 200 years on such a notebook, a few years on a large cluster |
  | result | HALT at Bell 7.3·10¹¹ | – |

  - *Pruning:* the needed precision falls by 1 bit per level for TM2 (binary digits) and by 1.585 bits for no. 105 (base-3 digits). At the same time n grows by 0.585 resp. 0.415 bits per level. This gives the largest sizes above; for TM2 they match the observed k lengths of about 2.9·10¹¹ bits.
  - *Step count:* one level of no. 105 takes about 0.56·n² steps (measured: 0.5598 at n = 3,000, 0.5577 at n = 6,000), and n grows by log10(4/3) = 0.1249 decimal digits per level. Up to level L the run takes about (16/7)·0.56·n_L² ≈ 1.3·n_L² steps, i.e. about 10^(0.25·L) steps. For TM2 a Bell takes about (3/2)·n² steps and n grows by log10(3/2) = 0.176 digits per Bell.
  - *Run time:* `belldco` needs about 1.1·10⁻⁷ s per bit of k per 2·10¹⁰ Bells, so the total time grows like H². This gives the 13 days for TM2; for no. 105 the figure is an extrapolation, a simulator would still have to be written.
  - So a HALT of no. 105 can in principle be found the same way as for TM2, but the effort is orders of magnitude beyond the TM2 run, which was already at the limit. A Rocq proof of a HALT as in `Bellv2.v` would be correspondingly larger.

- **Computing time: ideas from the Hydra run of no. 65 (30 Nov 2026, ideas only, no software yet).**

  Source: the description of the run that decided no. 65 ([bbchallenge-discoveries, `bb6-hydra-point`](https://github.com/Yeyito777/bbchallenge-discoveries/tree/main/bb6-hydra-point), `METHOD.md` and `research/`).

  **Comparison.** The Hydra map H(n) = ⌊3n/2⌋ is computed with the same halving recursion as our vampire maps (k = q·2^B + r → q·3^B + result for r). Per step, the number grows by 0.585 bits in both cases.

  | | our O2 run (`belldco`) | Hydra run |
  |---|---|---|
  | steps | 7.3·10¹¹ Bells | 1.15·10¹⁴ steps |
  | machine | 8 cores, 23.7 h | 192 cores, 94 h |
  | wall time per step | ≈ 117 ns | ≈ 3 ns |
  | core time per step | ≈ 930 core-ns | ≈ 260 core-ns |

  So per step the Hydra engine is about 40 times faster in wall time and about 3.5 times more efficient per core.

  **What can be taken over:**
  1. **Only the low bits.** The low w bits after k steps depend only on the low k + w bits of the start value. For a HALT search this is enough, because every Bell is computed at the bottom of the recursion anyway and can be checked there for the HALT word. This roughly halves the peak memory.
  2. **Doubling strategy for an unknown end.** Hydra knew m in advance; for us the end is open. Run to a horizon N, then 2N, 4N, …, each time with the low bits only. The total costs at most about twice a run with a known end, and the full number never has to be stored.
  3. **Reuse the transforms of the fixed powers.** Every product is by a fixed power; its FFT transform is computed once per depth and reused. Use the small-prime FFT of FLINT instead of GMP, and deferred additions (partial sums are added only when the value is read again).
  4. **Bottom of the recursion as a pipeline.** One core runs 1,024 steps at a time with a 13-bit lookup table, while 26 stages multiply the higher parts, so the leaf never waits for a product. For us: a table over (word, low bits) → (new word, constants) for several Bells at once.
  5. **Large numbers on NVMe instead of RAM.** The top depths live on 16 NVMe drives, with an out-of-core multiply and a checksum modulo a random prime for every stored number. Everything runs on one large machine; according to the notes this was better than a cluster.
  6. **Machine and operation.** One AWS spot instance i8ge.48xlarge (192 Graviton4 cores, 1.5 TB RAM, 16 NVMe drives), about $2.40/h, with checkpoints in S3 so that a replacement machine can resume. The Hydra notes list several pitfalls: open-file limit, full disks, a forgotten safety stop.
  7. **Certificate during the run.** It costs only about 6 % more time and gives evidence at the level of the no. 65 proof.

  **New for no. 105:**
  - **Digit base matching the map.** No. 105 is a 4/3 map, so the recursion splits by 3^k, not 2^k. Instead of costly base conversion, store the number in digits of base 3^40 (≈ 2^63.4). FFT multiplication works in any base, and the split becomes as cheap as in binary.
  - **Tail counter in the bottom blocks.** The bottom blocks must also pass on the tail state. The recursion stays the same; only the bottom level becomes a little more complex.

  **GPU.** According to the Hydra notes the steps themselves cannot be parallelised: each block of K steps passes 0.585·K fresh bits to everything after it, and guessing L steps ahead costs 1.5^L candidates. A GPU therefore helps only with the mid-size products whose numbers fit into the 80 GB of an H100. The step chain stays on the CPU, and the large products are limited by PCIe bandwidth. A realistic CPU + GPU combination might be about twice as fast; no breakthrough. (The Hydra group considered a GPU plan but could not carry it out.)

  **Cluster.** For a single orbit, many nodes help little, because a distributed FFT is limited by the network. One large machine with a lot of RAM and NVMe is better. Distributing pays only for independent runs, one orbit per machine.

  **Estimate for no. 105.** We expect about 9·10¹³ levels (median 6·10¹³), almost exactly the size of the Hydra run, and the 4/3 map grows more slowly (0.415 instead of 0.585 bits per step). The earlier estimate was about 200 years on a notebook. With a Hydra-like engine it would be roughly a few days on one large machine, for a few hundred dollars. Because the HALT is only probable, the run might have to go further; the cost grows about linearly, roughly $3–5 per 10¹² levels.

  For comparison: no. 70/86 (about 10¹⁹ Bells) would still take about 1,000 years even at 3 ns per step, and the memory is far out of reach. Nos. 51, 61, 71, 93 and 113 are tetrational and out of reach.

<img src="diagrams/1RB1LF_1LC0RD_---1LA_0LA0RE_1LA1RA_1LB0LD.png" alt="space-time diagram" height="350">

</details>

<a id="106"></a>
## 🟩 [106](#t106). `1RB1LD_0LC1RC_1RA1RD_1LE0RB_---1LF_0LC0LA` (for later analysis)

<details><summary>show / hide</summary>

- **NEVER HALTS: Rocq proof in busycoq, 29 Dec 2026 ([`Bell22.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Bell22.v), ccz181078, one proof for nos. 75 and 106).** At each return the long block grows from n = 19 + 6q + r to 18 + 8q + j + z (factor 4/3); only the parity of n and a finite tail decide what comes next, and the finite graph of these cases is closed and contains no halt.
- **Same table as no. [75](#75), other start state (13 Nov 2026).** No. 106 is no. 75 started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- BB6 sheet: row 1135, Bell-like
- diagram: 548,093 steps, tape width 1001 cells

<img src="diagrams/1RB1LD_0LC1RC_1RA1RD_1LE0RB_---1LF_0LC0LA.png" alt="space-time diagram" height="350">

</details>

<a id="107"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [107](#t107). `1RB1LD_0RC1RC_1RD0RE_0LA0LF_0RF---_1RA1LA` (for later analysis)

<details><summary>show / hide</summary>

- BB6 sheet: row 1136, Bell-like
- **Exact event orbit and halting horizon (27 Nov 2026), tools in `scan/m107/` and `scan/orbit_tools/`:**
  - Events = left records in states A, D, F; tape `W u^n S` with u ∈ {`101`, `011`} ("3/2 Bell": n' = (3n + c)/2 in some residue classes).
  - Exact orbit: 3,000 events, n ≈ 10^268. No HALT. 2,897 learned rules, none with a HALT entry.
  - **Markov chain over the learned rules** (uniform residues): over 300 sampled orbit configurations, P(HALT within 2 events) = 0 and P(HALT within 4 events) = 0. Coin model: 0 halts in 20,000 macro steps.
  - HALT needs W to end in `...0100` directly before the 011-run; this tail never occurs along the orbit.
  - **Assessment:** no halting branch near the orbit. **Probably nonhalting**; no basis for a HALT probability above 90 %.
- diagram: 941,116 steps, tape width 1001 cells

<img src="diagrams/1RB1LD_0RC1RC_1RD0RE_0LA0LF_0RF---_1RA1LA.png" alt="space-time diagram" height="350">

</details>

<a id="108"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [108](#t108). `1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB` (for later analysis)

<details><summary>show / hide</summary>

- DeepMind (repository status 28 Nov 2026): [`M_1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_HHH0LB.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/SegmentedReduction/M_1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_HHH0LB.lean) — closed tape description with at most 3 segments (`IsClosedSegmentedSystem`, `IsSegmentedCryptid`); listed as potential cryptid.
- **Same table as nos. [80](#80), [91](#91), other start state (13 Nov 2026).** No. 108 is no. 80 (mirrored) started in state C; no. 91 started in state B. No common configuration found (2·10⁸ steps, in both directions). Overview: *Related machines among the candidates* at the top.

- **Search for a halting level (29 Dec 2026):** the runs of nos. 80, 91 and 108 are sequences of levels, and one rare kind of level halts (Lean, [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/blob/main/holdouts/1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB/LEVELS.md)); about 40 million levels of each machine were followed there without a halt, the chance is about 6·10^-9 per level (model). Own program with little memory that can be stopped and continued: [`m80/`](m80/).
  - *30 Dec 2026:* no. 108 recomputed with the own program up to level 40,020,093 (Thomas Reus, 28.34 hours on a notebook): **no halt**, 11,407,388 counters and 95,614,118 digits of b, exactly the numbers of the explorer. The run continues into new territory.
- BB6 sheet: row 1137, Bell-like
- diagram: 311,138 steps, tape width 1001 cells

<img src="diagrams/1RB0RE_0LC0RF_1LD1LC_1RA0LD_0RD1RE_---0LB.png" alt="space-time diagram" height="350">

</details>

## Candidates 109–112: potential cryptids from "Machines at the Edge" (for later analysis)

The BB(6) machines of the wiki page [User:RobinCodes/Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge) (1 Nov 2026), 18 in all, are compared here with our list and with the holdout list of 608 machines.
- **Already candidates:** 11 of them are marked **potential cryptid** in the table: nos. 3 (TM2, which halts, see orbit O2), 40 (Lucy's Moonlight), 51, 60, 61, 62, 63, 64, 65, 66, 69.
  - The page says that no. 51 is "equivalent to" no. 61 "(?)". Here both have the same table up to renaming and mirroring, but no common configuration was found (see "Related machines").
- **Not holdouts:** three machines of Racheline's tetrational list are not in the holdout list of 608, and were not in the earlier list of 623 either (also not up to renaming or mirroring), so they are not taken over:
  - `1RB0RC_0RC0RA_1RD1LA_1LE0LB_0LB1LF_0LD---`
  - `1RB0LF_0RC1RB_1LD0RB_1LE---_1RF1LA_0LC0LE`
  - `1RB1RF_1LC0RA_---0LD_0LE0LB_1RF1RB_1RE1LF`
- **Equivalences of the new machines:** nos. 109–112 share no table with any of the 112 candidates (up to renaming and mirroring), and none differs from another candidate in only one or two transitions (`groups.py` on `candidates_112.txt`).
- **New:** the remaining four are still holdouts and become **nos. 109–112**. In the BB6 sheet they are not classified as Bell-like, so they were not among nos. 57–108.

<a id="109"></a>
## 🟩 [109](#t109). `1RB1LE_0LC1RE_---1LD_0RD1LA_0RF1RF_1RA0LB` (potential cryptid, for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1LE 0LC1RE ---1LD 0RD1LA 0RF1RF 1RA0LB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LE_0LC1RE_---1LD_0RD1LA_0RF1RF_1RA0LB)
- DeepMind (repository status 28 Nov 2026): [`M_1RB1LE_0LC1RE_HHH1LD_0RD1LA_0RF1RF_1RA0LB.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Halt/M_1RB1LE_0LC1RE_HHH1LD_0RD1LA_0RF1RF_1RA0LB.lean) — **`IsHalt` proved in Lean** (halting).
- **Halts**: open [PR 75](https://github.com/ccz181078/busycoq/pull/75) by Zohu (16 Nov 2026), proof that it halts; holdout #87.

- source: [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge) (RobinCodes), Racheline's list of possibly tetrational machines
- BB6 sheet: row 605, Shift-overflow structural counter, notes: Possibly tetrational machine
- diagram: 685,839 steps, tape width 1001 cells

<img src="diagrams/1RB1LE_0LC1RE_---1LD_0RD1LA_0RF1RF_1RA0LB.png" alt="space-time diagram" height="350">

</details>

<a id="110"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [110](#t110). `1RB1RD_1LC1RA_---1LD_1LE0RA_1LF0LE_0RB0LB` (potential cryptid, for later analysis)

<details><summary>show / hide</summary>

- source: [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge) (RobinCodes), Racheline's list of possibly tetrational machines
- BB6 sheet: row 563, Shift-overflow bouncer counter, notes: Possibly tetrational machine
- diagram: 431,586 steps, tape width 1001 cells

<img src="diagrams/1RB1RD_1LC1RA_---1LD_1LE0RA_1LF0LE_0RB0LB.png" alt="space-time diagram" height="350">

</details>

<a id="111"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [111](#t111). `1RB0LE_0RC0RA_1LD0LC_1LA0LB_1RA1LF_---0LC` (potential cryptid, for later analysis)

<details><summary>show / hide</summary>

- source: [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge) (RobinCodes), Racheline's list of possibly tetrational machines
- BB6 sheet: row 564, Shift-overflow bouncer counter, notes: Possibly tetrational machine
- diagram: 362,577 steps, tape width 1001 cells

<img src="diagrams/1RB0LE_0RC0RA_1LD0LC_1LA0LB_1RA1LF_---0LC.png" alt="space-time diagram" height="350">

</details>

<a id="112"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [112](#t112). `1RB1LD_1RC0LE_1LA1RE_0LF1LA_1RB0RB_---0LB` (potential cryptid, for later analysis)

<details><summary>show / hide</summary>

- Wiki: [1RB1LD 1RC0LE 1LA1RE 0LF1LA 1RB0RB ---0LB - BusyBeaverWiki](https://wiki.bbchallenge.org/wiki/1RB1LD_1RC0LE_1LA1RE_0LF1LA_1RB0RB_---0LB)
- source: [Machines at the Edge](https://wiki.bbchallenge.org/wiki/User:RobinCodes/Machines_at_the_Edge) (RobinCodes), probviously halting cryptids
- BB6 sheet: row 560, CRYPTID, Shift-overflow bouncer counter, notes: Probviously halting cryptid
- diagram: 388,426 steps, tape width 1001 cells

<img src="diagrams/1RB1LD_1RC0LE_1LA1RE_0LF1LA_1RB0RB_---0LB.png" alt="space-time diagram" height="350">

</details>

<a id="113"></a>
## 🟩 [113](#t113). `1RB0LC_1LC0RE_1LD1LB_1LA1LD_1RF0RA_---1RE` (odometer, same table as #581)

<details><summary>show / hide</summary>

- **HALTS (busycoq PR [#137](https://github.com/ccz181078/busycoq/pull/137), 6 Dec 2026, Dahoas/Alex Havrilla, merged 19 Dec 2026).** "Prove 1RB0LC_1LC0RE_1LD1LB_1LA1LD_1RF0RA_---1RE halts": a Rocq file of about 10,600 lines (`verify/M_1RB0LC_1LC0RE_1LD1LB_1LA1LD_1RF0RA_HHH1RE.v`) with binary-N tape tokens, macro transitions and "super-accelerator" lemmas (carry ripple, tower, odometer); it ends with `Theorem halt : halts tm c0`, no `Admitted` or axioms in the file. The step count is not stated. So both machines of this transition table halt (no. 113 here and #581 via PR #76). This fits our model above (HALT with probability 1, next chance only after about 10¹³⁰⁰⁰ steps): with the accelerator lemmas the proof does not have to run the steps one by one, so a very late halt is possible. Whether the halt is at that predicted exhaustion has not been checked. **Merged 19 Dec 2026**: ccz181078 simplified the proof before merging (commit 0c347d5, file shortened from about 11,500 to about 1,100 lines).
- **Origin (24 Nov 2026).** Holdout Guide #133 ("Reported by others", class "Skelet 1-like Class 1"; bbchallenge id 35069). Taken over from the group table *Same transition table* (group 56), because its partner #581 = `1RB1RD_1RC1RB_1LD0RA_1RA0LE_1LF0LC_---1LE` (bbchallenge id 172044) halts: open busycoq PR [#76](https://github.com/ccz181078/busycoq/pull/76), after about 8.53·10¹³¹ steps.
- **Same machine, other start.** No. 113 is #581 mirrored, with the states renamed (A B C D E F here = C D A B E F of #581), started in state C of #581 (checked: both runs side by side for 2·10⁶ steps, identical up to the mirror). So every rule of the #581 proof holds here too; only the orbit is different.
- **Why the proof of #581 does not carry over.** The proof in PR #76 has two parts.
  - A part for the table: the tape is a binary odometer (counters (011)ⁿ separated by 11 = bit 0 or 01 = bit 1). A visit of the right end (state A on a new cell) is a binary increment, and many visits are done at once in closed form ("jumps"); between them a run-length simulator follows the machine. All of this is proved for every configuration.
  - A part for the start: `run_halts` evaluates the orbit from the blank tape in state A for 2²⁵ rounds and meets the halting transition F0. For no. 113 the same evaluation has to be done from the other start, and it only works if that orbit also reaches a HALT.
- **Mechanism (from the description of #581 in busy-beaver-explorer).** The counter at the left end (the "top tank") loses one unit at about every overflow of the whole odometer. When it runs empty, a short leftover word remains at the left end. Either the next overflows turn it back into a regular left end (the next counter becomes the top tank, the run goes on), or they eat it completely and the carry falls off the tape: HALT. In #581 this happened four times (at about 10⁵, 10¹⁴, 10³⁹, 10⁶⁶ visits); the fourth time led to the HALT.
- **Run of no. 113** (`m113/run113.py`, the exact accelerator of #581 from busy-beaver-explorer, started in state C; 20 minutes; `m113/run113_log.txt`):
  - no HALT up to about 1.2·10¹²⁵ visits, about 10²⁵¹ steps (#581 halts at 9.6·10⁶⁵ visits, 8.5·10¹³¹ steps);
  - the left end was `111 4112 11101111 86 11101111 323084 …` at about 10¹²¹ visits; both small counters lost about 40–45 units per factor 10 of visits;
  - at about 10¹²² visits the counter 86 ran empty; the leftover words were eaten and merged with the next counter, **without HALT**; at 10¹²³ visits the tape starts with `326875 01 446117 01 6295933 …`.
- **Next chances.** The new top tank 326,875 loses about 50 units per factor 10 of visits, so it runs empty only at about 10⁶⁶⁰⁰ visits (about 10¹³⁰⁰⁰ steps); after it come counters 446,117, 6.3 million and larger.
- **Assessment.** There is no known way out to non-halting: every tank runs empty some day (overflows never stop), each exhaustion is a new chance for a bad leftover word, and #581 shows that such words exist. In the model the HALT probability is therefore 1, as for the vampires, but the next chance lies at about 10¹³⁰⁰⁰ steps, far out of reach. A nonhalting proof would have to show that all leftover words of this orbit turn back into a regular left end; a proof that it is a vampire (HALT with probability 1 in a precise model) is left for later.
- BB6 sheet: not checked
- diagram: 121,406 steps, tape width 1001 cells

<img src="diagrams/1RB0LC_1LC0RE_1LD1LB_1LA1LD_1RF0RA_---1RE.png" alt="space-time diagram" height="350">

</details>

<a id="114"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [114](#t114). `1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC`

<details><summary>show / hide</summary>

- neuer discord channel Dez.2026: https://discord.com/channels/960643023006490684/1572606075109253130
- DeepMind (repository status 28 Nov 2026): [`M_1RB1RF_1LC1LB_1RD1LD_1RE0RA_HHH0LB_0LF0RC.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/FixedArityReduction/M_1RB1RF_1LC1LB_1RD1LD_1RE0RA_HHH0LB_0LF0RC.lean) — closed pattern set with Collatz reduction (`IsClosedPatternSet`, `HasCollatzReduction`) and a compact **`IsCryptid`** certificate (6 patterns).
- Holdout list of 515: position 1, bbchallenge id 279; Holdout Guide #1 ("Reported by others", class "Chaotic Bell Class 2").
- **Analysis (27 Dec 2026), scripts and details in [`m114/`](m114/).**
  - *External work:* busy-beaver-explorer, [folder](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC): halts if and only if an explicit map on 13 kinds of events stops (Lean `halts_iff`). A counter counts down; when it is used up, the machine halts or builds a much larger counter. The present counter started at 131,245,843,096. No halt before it is used up and none in 10^65,293,406 steps (Lean). For random numbers a countdown ends in a halt with chance exactly 1/9 (Lean).
  - *Own checks:* the event map agrees with the plain machine (blank run and 400 random configurations, 10 halting); halting share of 80,000 random countdowns 0.112 to 0.114.
  - *New:* **the countdown from 131,245,843,096 has been computed to its end (28/29 Dec 2026): no halt.** Between certain rounds the two numbers of the map reduce to one, and only the digits that still matter are kept. Own program, 262,492,070,047 rounds in 16 hours on 2 cores with 8 GB; checked against the round-by-round walk on small counters, the last part of the real run computed twice.
  - *What this means:* no halt in the first 10^(6·10^10) steps (computed, not a formal proof). The chance of 1/9 for a halt at this point did not come true; the new counter has about 2·10^11 binary digits, and its end can never be computed. The machine probably halts sooner or later (heuristic). A longer simulation makes no sense any more.
- diagram: 277,399 steps, tape width 1002 cells

<img src="diagrams/1RB1RF_1LC1LB_1RD1LD_1RE0RA_---0LB_0LF0RC.png" alt="space-time diagram" height="350">

</details>

<a id="115"></a>
## 🟩 [115](#t115). `1RB1LE_0RC1RC_0RD0RB_1RE0RF_1LA0LE_---1RB` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#158](https://github.com/ccz181078/busycoq/pull/158) (17 Dec 2026, ddwalias): nonhalting proof for nos. 115 and 177, merged 18 Dec 2026.** ddwalias proved both machines ("fractal type 7"); ccz181078 merged the two proofs into one file, [`verify/FT7Pair.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FT7Pair.v) (commit 8263e43: both blank starts reach the same call system; a common finite scanner with paired excursions, pending calls interpreted on configurations, one reset invariant; the cache of returns is computed, not stored).
- **Analysis of the sister machine [no. 177](#177) (12 Dec 2026):** same transition table (no. 115 = no. 177 mirrored, started in state B), but a different run (no common configuration in the first 10^7 steps, fractal-geometry-explorer, busy-beaver-explorer), so its own halting question. The mechanism of no. 177 (nested units `(10)^x 00 (10)^y 110 0 1^w 0` with phases, turns and returns, 134 meeting rules proved in Lean, no halt to 5.1·10^36 steps; a halt would need a left sweep meeting `0 1 0` at a joint, a parity question) is described in chapter [177](#177) and [`m177/`](m177/); whether no. 115 follows the same pattern from its own start was not checked.
- Holdout list of 515: position 5, bbchallenge id 2090; Holdout Guide #7 ("Some structure seen", class "Chaotic Fractal Type 1").
- Same transition table: group 2 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 177](#177): same table, other start: this machine is no. 177 mirrored, started in state B.
- diagram: 154,086 steps, tape width 1002 cells

<img src="diagrams/1RB1LE_0RC1RC_0RD0RB_1RE0RF_1LA0LE_---1RB.png" alt="space-time diagram" height="350">

</details>

<a id="116"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [116](#t116). `1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 11, bbchallenge id 3389; Holdout Guide #13 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 5 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 148](#148): same table, other start: this machine is no. 148 mirrored, started in state C.
- **Analysis (30 Nov 2026), details in [`m116/README.md`](m116/README.md).** The tape is a sequence of blocks `1^8 0^2` with a few defects. Each defect is a digit with a cycle of 7 states; the head passes it in 2 of the 7 states and turns back otherwise, so the tape is a counter. A Bell starts when a carry runs through all defects to the right end (the head then extends the tape on the right and arrives at the left end in state B). The defects move right by about 2, 7, 28, 98, 345, 1,212 blocks per Bell (rank 1, 2, 3, … from the right). Macro simulator up to Bell 68 (3.4·10¹¹ steps), no HALT. Not a vampire (no single growing block).
- **Exact rules and fast simulator (1 Dec 2026), details in [`m116/README.md`](m116/README.md#exact-rules-1-dec-2026).** The end word E is itself a digit (one turn, then the carry reaches the right end); in the Bell sweep the passing digits become X (from `1^12`) or Y (from `1^20`), and after each Bell start a new digit `1^4 0^2 1^12` appears at the left end. Without collisions the Bell-to-Bell change of every defect follows a closed formula (arrivals 7p/2 or 7(p−1)/2+2, shift 13p−3 / 13p−10, …). Collisions and merging into E are computed exactly on small windows. The new simulator `m116/dsim116.c` reaches Bell 112 (1.85·10¹⁵ steps, tape width 5·10⁷) in under a minute and agrees with the exact simulators Bell by Bell (Bells 23–85). No HALT.
- **Bell-level simulator (1 Dec 2026), [`m116/README_bell116.md`](m116/README_bell116.md).** `m116/bell116.c` sums the counter in closed form (each defect is a finite automaton; arrivals of a defect = passes of its left neighbour; exact step counts) and computes only collisions, the new defect after each Bell and the Bell sweep on TM windows. Every window is certified with three verified shift rules (state D 30 steps, B 76, A 38 per block), so cut block runs behave like the real ones. Bells 1–1200 in 13 minutes: Bell 1200 at 4.28·10¹¹⁴ steps, tape width ≈ 10⁵⁸, 104 defects. No HALT up to there.
- **Closure analysis (1 Dec 2026), [`m116/closure116.md`](m116/closure116.md).** In the real run only 904 different local situations (defect clusters closer than 12 blocks) occur, none new since Bell ≈ 400, none halts. A naive closure (all collisions in all phases) does contain halting clusters, but every such derivation needs 4–7 Bells in quick succession (8–30 sweeps apart) at the left end. Real run: quick Bells only as pairs, never two in a row. Indicator: longest run of quick Bells = 1 (HALT in the abstraction needs ≥ 4).
- **Run to Bell 2170 (1 Dec 2026, computed by Thomas Reus on his own computer with `m116/bell116.c`, about 1¾ hours).** Bell 2170 at 2.42·10¹⁹⁷ steps, tape width 6.70·10⁹⁸ cells, 2.15·10⁹⁷ sweeps in the last Bell interval. No HALT, no uncertified window. HALT indicator: 71 quick Bells among Bells 1201–2170 (about 7 %, as before), longest run still 1.
- **Run to Bell 3000 (finished 2 Dec 2026, same run by Thomas Reus with `m116/bell116.c`).** Bell 3000 at 5.19·10²⁶⁷ steps, tape width 8.28·10¹³³ cells, 2.87·10¹³² sweeps in the last Bell interval. No HALT. HALT indicator: 133 quick Bells among Bells 1201–3000 (about 7 %), longest run still 1.
- diagram: 920,657 steps, tape width 1002 cells

<img src="diagrams/1RB0LB_1RC0LA_1RD---_0RE1LD_1LF0RF_1LA1RB.png" alt="space-time diagram" height="350">

</details>

<a id="117"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [117](#t117). `1RB0LE_1RC1RF_1RD0RA_1LE0RC_1LC0LD_0RD---`

<details><summary>show / hide</summary>

- Holdout list of 515: position 15, bbchallenge id 4608; Holdout Guide #17 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 6 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 138](#138): same table, other start: this machine is no. 138 mirrored, started in state D.
  - [no. 158](#158): same table, other start: this machine is no. 158, started in state D.
  - [no. 164](#164): same table, other start: this machine is no. 164 mirrored, started in state D.
  - [no. 132](#132): 1 transition different (state names of no. 132): E0 `1LC` here, `1RD` there; apart from that, this machine is no. 132 mirrored, started in state D.
  - [no. 136](#136): 1 transition different (state names of no. 136): E0 `1LC` here, `1RB` there; apart from that, this machine is no. 136 mirrored, started in state D.
  - [no. 141](#141): 1 transition different (state names of no. 141): E0 `1LB` here, `1RD` there; apart from that, this machine is no. 141 mirrored, started in state D.
  - [no. 152](#152): 1 transition different (state names of no. 152): B0 `1RD` here, `1LA` there; apart from that, this machine is no. 152, started in state A.
  - [no. 156](#156): 1 transition different (state names of no. 156): E0 `1RA` here, `1LC` there; apart from that, this machine is no. 156, started in state D.
  - [no. 157](#157): 1 transition different (state names of no. 157): E0 `1LB` here, `1RA` there; apart from that, this machine is no. 157 mirrored, started in state D.
  - [no. 179](#179): 1 transition different (state names of no. 179): E0 `1RA` here, `1LD` there; apart from that, this machine is no. 179, started in state D.
  - [no. 182](#182): 1 transition different (state names of no. 182): A0 `1LF` here, `1RB` there; apart from that, this machine is no. 182 mirrored, started in state B.
  - [no. 130](#130): 2 transitions different (state names of no. 130): A0 `1LD` here, `1RB` there, B1 `0LA` here, `0LB` there; apart from that, this machine is no. 130, started in state B.
  - [no. 154](#154): 2 transitions different (state names of no. 154): D0 `1LB` here, `1RE` there, E1 `0LD` here, `0LE` there; apart from that, this machine is no. 154, started in state E.
  - [no. 172](#172): 2 transitions different (state names of no. 172): B0 `1RE` here, `1LC` there, C1 `0RB` here, `0RC` there; apart from that, this machine is no. 172 mirrored, started in state C.
- **Analysis (27 Dec 2026), details in [`m117/README.md`](m117/README.md).** Status: open, very probably non-halting.
  - The 15 machines of the group around no. 117 are only four tables; same table as this one: nos. 117, 138, 158, 164.
  - Structure: a list of runs in which cursors walk and multiply the runs by 3. A halt needs several cursors at the same place at exactly the right round.
  - No HALT: own run with a new simulator to 4.28e151 rounds (about 1e303 steps); external run ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), computed, not proved) to more than 10^3888 rounds.
  - Artificial lists with small numbers and three cursor words halt in 1 to 2 of 1,000 cases; the chance falls when the numbers grow.
  - **Halting chance** about 1e-8 or less (heuristic, falling). **A simulator running for weeks makes no sense.**
- diagram: 177,168 steps, tape width 1002 cells

<img src="diagrams/1RB0LE_1RC1RF_1RD0RA_1LE0RC_1LC0LD_0RD---.png" alt="space-time diagram" height="350">

</details>

<a id="118"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [118](#t118). `1RB0LD_1RC0RF_1LA1RF_0LA0RE_1LD---_0RA0RD`

<details><summary>show / hide</summary>

- Holdout list of 515: position 19, bbchallenge id 5788; Holdout Guide #21 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 8 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 129](#129): same table, other start: this machine is no. 129 mirrored, started in state B.
  - [no. 140](#140): same table, other start: this machine is no. 140 mirrored, started in state C.
  - [no. 144](#144): same table, other start: this machine is no. 144, started in state C.
- **Analysis (27 Dec 2026), details in [`m140/README.md`](m140/README.md).** Status: open, very probably non-halting.
  - Nos. 118, 129, 140 (and [144](#144)) are one table with different start states: a base-3 counter with many digits whose sizes shrink. When a digit is empty, its neighbours merge; new and much larger digits are born all the time.
  - External work: [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), `holdouts/` folder of this TM: exact counter model, **no halt in the first 10^2500 steps, proved in Lean (compiled code, 27 Dec 2026)**. DeepMind cryptids: reduction proved, halting open.
  - A halt needs several neighbouring digits (about four in own tests) that are nearly empty at the same time. In the collapses computed ahead the smallest neighbour is 105,040, the critical size is below 10.
  - **Halting chance** below about 1e-9 for all time (heuristic, falling). **A simulator running for weeks makes no sense**, unlike for the vampires, where the chance per Bell is constant ([comparison](m148/README.md#comparison-with-the-vampires)).
- diagram: 172,282 steps, tape width 1002 cells

<img src="diagrams/1RB0LD_1RC0RF_1LA1RF_0LA0RE_1LD---_0RA0RD.png" alt="space-time diagram" height="350">

</details>

<a id="119"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [119](#t119). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 29, bbchallenge id 9129; Holdout Guide #32 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 14 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 139](#139): same table, other start: this machine is no. 139, started in state D.
  - [no. 159](#159): same table, other start: this machine is no. 159 mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of no. 121): F0 `0LE` here, `1RA` there; apart from that, this machine is no. 121 mirrored, started in state C.
  - [no. 126](#126): 1 transition different (state names of no. 126): F0 `0LE` here, `0LC` there; apart from that, this machine is no. 126 mirrored, started in state C.
  - [no. 127](#127): 1 transition different (state names of no. 127): F0 `0RC` here, `1LD` there; apart from that, this machine is no. 127, started in state A.
  - [no. 128](#128): 1 transition different (state names of no. 128): F0 `0LE` here, `0RB` there; apart from that, this machine is no. 128 mirrored, started in state C.
  - [no. 131](#131): 1 transition different (state names of no. 131): F0 `0RA` here, `1RC` there; apart from that, this machine is no. 131, started in state D.
  - [no. 133](#133): 1 transition different (state names of no. 133): F0 `0RA` here, `0RD` there; apart from that, this machine is no. 133, started in state D.
  - [no. 135](#135): 1 transition different (state names of no. 135): F0 `0RA` here, `0LC` there; apart from that, this machine is no. 135, started in state D.
  - [no. 143](#143): 1 transition different (state names of no. 143): F0 `0LE` here, `1LA` there; apart from that, this machine is no. 143 mirrored, started in state C.
  - [no. 145](#145): 1 transition different (state names of no. 145): F0 `0RA` here, `0LA` there; apart from that, this machine is no. 145, started in state D.
  - [no. 146](#146): 1 transition different (state names of no. 146): F0 `0LE` here, `0RE` there; apart from that, this machine is no. 146 mirrored, started in state C.
  - [no. 147](#147): 1 transition different (state names of no. 147): F0 `0LE` here, `1LC` there; apart from that, this machine is no. 147 mirrored, started in state C.
  - [no. 149](#149): 1 transition different (state names of no. 149): F0 `0RA` here, `1LB` there; apart from that, this machine is no. 149, started in state D.
  - [no. 151](#151): 1 transition different (state names of no. 151): F0 `0RC` here, `1RE` there; apart from that, this machine is no. 151, started in state A.
  - [no. 160](#160): 1 transition different (state names of no. 160): F0 `0RC` here, `0RA` there; apart from that, this machine is no. 160, started in state A.
  - [no. 162](#162): 1 transition different (state names of no. 162): F0 `0RC` here, `0LE` there; apart from that, this machine is no. 162, started in state A.
  - [no. 166](#166): 1 transition different (state names of no. 166): F0 `0RC` here, `1RA` there; apart from that, this machine is no. 166, started in state A.
  - [no. 167](#167): 1 transition different (state names of no. 167): F0 `0RA` here, `0LB` there; apart from that, this machine is no. 167, started in state D.
  - [no. 178](#178): 1 transition different (state names of no. 178): F0 `0LE` here, `1LB` there; apart from that, this machine is no. 178 mirrored, started in state C.
  - [no. 184](#184): 1 transition different (state names of no. 184): F0 `0LE` here, `0RA` there; apart from that, this machine is no. 184 mirrored, started in state C.
  - [no. 185](#185): 1 transition different (state names of no. 185): F0 `0RA` here, `1RD` there; apart from that, this machine is no. 185, started in state D.
  - [no. 186](#186): 1 transition different (state names of no. 186): F0 `0RC` here, `0LD` there; apart from that, this machine is no. 186, started in state A.
  - [no. 123](#123): 2 transitions different (state names of no. 123): A0 `0RD` here, `1RB` there, F1 `0RA` here, `1RA` there; apart from that, this machine is no. 123, started in state C.
  - [no. 142](#142): 2 transitions different (state names of no. 142): B0 `0RD` here, `0LB` there, B1 `0RC` here, `1RC` there; apart from that, this machine is no. 142, started in state A.
  - [no. 150](#150): 2 transitions different (state names of no. 150): D1 `0LF` here, `1LF` there, F0 `0LE` here, `1LD` there; apart from that, this machine is no. 150 mirrored, started in state C.
  - [no. 153](#153): 2 transitions different (state names of no. 153): D1 `0LF` here, `1LF` there, F0 `0LE` here, `0RE` there; apart from that, this machine is no. 153 mirrored, started in state C.
  - [no. 155](#155): 2 transitions different (state names of no. 155): B1 `0RF` here, `1RF` there, F0 `0RC` here, `1RB` there; apart from that, this machine is no. 155, started in state A.
  - [no. 161](#161): 2 transitions different (state names of no. 161): B1 `0RF` here, `1RF` there, F0 `0RC` here, `0RB` there; apart from that, this machine is no. 161, started in state A.
  - [no. 163](#163): 2 transitions different (state names of no. 163): E1 `0RF` here, `1RF` there, F0 `0RA` here, `1RE` there; apart from that, this machine is no. 163, started in state D.
  - [no. 165](#165): 2 transitions different (state names of no. 165): E1 `0RF` here, `1RF` there, F0 `0RA` here, `0RC` there; apart from that, this machine is no. 165, started in state D.
  - [no. 169](#169): 2 transitions different (state names of no. 169): D1 `0LF` here, `1LF` there, F0 `0LE` here, `1LB` there; apart from that, this machine is no. 169 mirrored, started in state C.
  - [no. 170](#170): 2 transitions different (state names of no. 170): B1 `0RF` here, `1RF` there, F0 `0RC` here, `0LA` there; apart from that, this machine is no. 170, started in state A.
  - [no. 171](#171): 2 transitions different (state names of no. 171): B1 `0RF` here, `1RF` there, F0 `0RC` here, `1RE` there; apart from that, this machine is no. 171, started in state A.
  - [no. 173](#173): 2 transitions different (state names of no. 173): D1 `0LF` here, `1LF` there, F0 `0LE` here, `0LD` there; apart from that, this machine is no. 173 mirrored, started in state C.
  - [no. 174](#174): 2 transitions different (state names of no. 174): E1 `0RF` here, `1RF` there, F0 `0RA` here, `0RE` there; apart from that, this machine is no. 174, started in state D.
  - [no. 175](#175): 2 transitions different (state names of no. 175): B1 `0RF` here, `1RF` there, F0 `0RC` here, `0RE` there; apart from that, this machine is no. 175, started in state A.
  - [no. 176](#176): 2 transitions different (state names of no. 176): E0 `0RA` here, `0LE` there, E1 `0RF` here, `1RF` there; apart from that, this machine is no. 176, started in state D.
  - [no. 180](#180): 2 transitions different (state names of no. 180): D1 `0LF` here, `1LF` there, F0 `0LE` here, `0LB` there; apart from that, this machine is no. 180 mirrored, started in state C.
  - [no. 181](#181): 2 transitions different (state names of no. 181): B1 `0RF` here, `1RF` there, F0 `0RC` here, `1LD` there; apart from that, this machine is no. 181, started in state A.
  - [no. 183](#183): 2 transitions different (state names of no. 183): E1 `0RF` here, `1RF` there, F0 `0RA` here, `0LD` there; apart from that, this machine is no. 183, started in state D.
- diagram: 181,391 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RC---.png" alt="space-time diagram" height="350">

</details>

<a id="120"></a>
## 🟩 [120](#t120). `1RB1LD_1RC1RE_1LA0RA_1RC0LB_0LA1RF_---1RB` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#150](https://github.com/ccz181078/busycoq/pull/150) (10 Dec 2026, Dahoas/Alex Havrilla): nonhalting proof, merged 12 Dec 2026.** ccz181078 closed PRs #146–#151 and merged them as one shared proof for six machines, [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v) (commit 2c891f3: common carry rules and five-gap invariant, a binary clock for the separate entry checks, one `tm` and one `nonhalt` theorem per machine). No. [125](#125) (PR [#151](https://github.com/ccz181078/busycoq/pull/151)) is proved in the same file.
- Holdout list of 515: position 41, bbchallenge id 12692; Holdout Guide #47 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 21 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 125](#125): same table, other start: this machine is no. 125 mirrored, started in state B.
  - [no. 134](#134): 1 transition different (state names of no. 134): F1 `1RB` here, `1RD` there; apart from that, this machine is no. 134, started in state A.
  - [no. 137](#137): 1 transition different (state names of no. 137): F1 `1RA` here, `1RD` there; apart from that, this machine is no. 137, started in state C.
- diagram: 287,473 steps, tape width 1002 cells

<img src="diagrams/1RB1LD_1RC1RE_1LA0RA_1RC0LB_0LA1RF_---1RB.png" alt="space-time diagram" height="350">

</details>

<a id="121"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [121](#t121). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 43, bbchallenge id 12989; Holdout Guide #49 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 22 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 127](#127): same table, other start: this machine is no. 127 mirrored, started in state D.
  - [no. 149](#149): same table, other start: this machine is no. 149 mirrored, started in state B.
  - [no. 119](#119): 1 transition different (state names of no. 119): F0 `1LD` here, `0RC` there; apart from that, this machine is no. 119 mirrored, started in state D.
  - [no. 126](#126): 1 transition different (state names of no. 126): F0 `1RA` here, `0LC` there; apart from that, this machine is no. 126, started in state A.
  - [no. 128](#128): 1 transition different (state names of no. 128): F0 `1RA` here, `0RB` there; apart from that, this machine is no. 128, started in state A.
  - [no. 131](#131): 1 transition different (state names of no. 131): F0 `1LB` here, `1RC` there; apart from that, this machine is no. 131 mirrored, started in state B.
  - [no. 133](#133): 1 transition different (state names of no. 133): F0 `1LB` here, `0RD` there; apart from that, this machine is no. 133 mirrored, started in state B.
  - [no. 135](#135): 1 transition different (state names of no. 135): F0 `1LB` here, `0LC` there; apart from that, this machine is no. 135 mirrored, started in state B.
  - [no. 139](#139): 1 transition different (state names of no. 139): F0 `1LB` here, `0RA` there; apart from that, this machine is no. 139 mirrored, started in state B.
  - [no. 143](#143): 1 transition different (state names of no. 143): F0 `1RA` here, `1LA` there; apart from that, this machine is no. 143, started in state A.
  - [no. 145](#145): 1 transition different (state names of no. 145): F0 `1LB` here, `0LA` there; apart from that, this machine is no. 145 mirrored, started in state B.
  - [no. 146](#146): 1 transition different (state names of no. 146): F0 `1RA` here, `0RE` there; apart from that, this machine is no. 146, started in state A.
  - [no. 147](#147): 1 transition different (state names of no. 147): F0 `1RA` here, `1LC` there; apart from that, this machine is no. 147, started in state A.
  - [no. 151](#151): 1 transition different (state names of no. 151): F0 `1LD` here, `1RE` there; apart from that, this machine is no. 151 mirrored, started in state D.
  - [no. 159](#159): 1 transition different (state names of no. 159): F0 `1RA` here, `0LE` there; apart from that, this machine is no. 159, started in state A.
  - [no. 160](#160): 1 transition different (state names of no. 160): F0 `1LD` here, `0RA` there; apart from that, this machine is no. 160 mirrored, started in state D.
  - [no. 162](#162): 1 transition different (state names of no. 162): F0 `1LD` here, `0LE` there; apart from that, this machine is no. 162 mirrored, started in state D.
  - [no. 166](#166): 1 transition different (state names of no. 166): F0 `1LD` here, `1RA` there; apart from that, this machine is no. 166 mirrored, started in state D.
  - [no. 167](#167): 1 transition different (state names of no. 167): F0 `1LB` here, `0LB` there; apart from that, this machine is no. 167 mirrored, started in state B.
  - [no. 178](#178): 1 transition different (state names of no. 178): F0 `1RA` here, `1LB` there; apart from that, this machine is no. 178, started in state A.
  - [no. 181](#181): 1 transition different (state names of no. 181): B1 `0RF` here, `1RF` there; apart from that, this machine is no. 181 mirrored, started in state D.
  - [no. 184](#184): 1 transition different (state names of no. 184): F0 `1RA` here, `0RA` there; apart from that, this machine is no. 184, started in state A.
  - [no. 185](#185): 1 transition different (state names of no. 185): F0 `1LB` here, `1RD` there; apart from that, this machine is no. 185 mirrored, started in state B.
  - [no. 186](#186): 1 transition different (state names of no. 186): F0 `1LD` here, `0LD` there; apart from that, this machine is no. 186 mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of no. 123): A0 `1LE` here, `1RB` there, F1 `0RA` here, `1RA` there; apart from that, this machine is no. 123 mirrored, started in state E.
  - [no. 150](#150): 2 transitions different (state names of no. 150): D1 `0LF` here, `1LF` there, F0 `1RA` here, `1LD` there; apart from that, this machine is no. 150, started in state A.
  - [no. 153](#153): 2 transitions different (state names of no. 153): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0RE` there; apart from that, this machine is no. 153, started in state A.
  - [no. 155](#155): 2 transitions different (state names of no. 155): B1 `0RF` here, `1RF` there, F0 `1LD` here, `1RB` there; apart from that, this machine is no. 155 mirrored, started in state D.
  - [no. 161](#161): 2 transitions different (state names of no. 161): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0RB` there; apart from that, this machine is no. 161 mirrored, started in state D.
  - [no. 163](#163): 2 transitions different (state names of no. 163): E1 `0RF` here, `1RF` there, F0 `1LB` here, `1RE` there; apart from that, this machine is no. 163 mirrored, started in state B.
  - [no. 165](#165): 2 transitions different (state names of no. 165): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0RC` there; apart from that, this machine is no. 165 mirrored, started in state B.
  - [no. 169](#169): 2 transitions different (state names of no. 169): D1 `0LF` here, `1LF` there, F0 `1RA` here, `1LB` there; apart from that, this machine is no. 169, started in state A.
  - [no. 170](#170): 2 transitions different (state names of no. 170): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0LA` there; apart from that, this machine is no. 170 mirrored, started in state D.
  - [no. 171](#171): 2 transitions different (state names of no. 171): B1 `0RF` here, `1RF` there, F0 `1LD` here, `1RE` there; apart from that, this machine is no. 171 mirrored, started in state D.
  - [no. 173](#173): 2 transitions different (state names of no. 173): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0LD` there; apart from that, this machine is no. 173, started in state A.
  - [no. 174](#174): 2 transitions different (state names of no. 174): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0RE` there; apart from that, this machine is no. 174 mirrored, started in state B.
  - [no. 175](#175): 2 transitions different (state names of no. 175): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0RE` there; apart from that, this machine is no. 175 mirrored, started in state D.
  - [no. 180](#180): 2 transitions different (state names of no. 180): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0LB` there; apart from that, this machine is no. 180, started in state A.
  - [no. 183](#183): 2 transitions different (state names of no. 183): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0LD` there; apart from that, this machine is no. 183 mirrored, started in state B.
- diagram: 161,419 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1RA---.png" alt="space-time diagram" height="350">

</details>

<a id="122"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [122](#t122). `1RB0LD_1RC0RF_0LD0LE_1RF1LC_0LB1LE_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis of the sister machine [no. 187](#187) (12 Dec 2026)** applies here too (same transition table, no. 122 = no. 187 started in state C): nested base-4 odometer of walls between blocks `100` (fractal-geometry-explorer, busy-beaver-explorer [PR #567](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/567), [PR #589](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/589)); the proof method of nos. 120/125/134/137 transfers only at the macro layer, not at the invariant layer (unbounded number of blocks); artificial start tapes of the correct form show that HALT is locally possible after block run-outs (wall merge `11110` → `11`), so a nonhalt proof must exclude these coincidences for the real run. Details and scripts: chapter [187](#187), [`m187/`](m187/).
- Holdout list of 515: position 54, bbchallenge id 18251; Holdout Guide #65 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 29 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 168](#168): same table, other start: this machine is no. 168, started in state E.
  - [no. 187](#187): same table, other start: this machine is no. 187, started in state C.
- **Past the first even width (29 Dec 2026, own computation):** the regular pattern of this machine breaks when a first block ends at a digit of even width (26), after about 2^31,179 visits of the left end (busy-beaver-explorer; confirmed here with own programs). What comes after it:
  - The dangerous moment follows near visit 2^31,190. All possible forms of the newest blocks were run through it (16,833 cases): **no halt**, always the same result, one irregular block near the right end and everything else regular.
  - The old blocks known exactly from the direct run go on without a second moment of this kind up to about 2^160,025 visits (80,000 blocks, about two binary digits per block).
  - An irregular block halts the machine in tests only when it is next to the front (place 1: 106 of 3,000; place 2: 7 of 4,000; places 3 to 5: 0 of 9,000). Here it stands behind something like 2^31,000 blocks, so that it gets to the front only after about 2^(2^31,000) visits (estimate).
  - Computed, not proved; the machine stays open, but the next possible halt is out of reach of any run. Programs and assumptions: [`m122/`](m122/).
- diagram: 177,118 steps, tape width 1002 cells

<img src="diagrams/1RB0LD_1RC0RF_0LD0LE_1RF1LC_0LB1LE_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="123"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [123](#t123). `1RB---_0LC0LB_1RF0LD_1RE0RB_1LB0RC_0RD1RA` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 66, bbchallenge id 21561; Holdout Guide #78 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 38 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 169](#169): same table, other start: this machine is no. 169 mirrored, started in state F.
  - [no. 171](#171): same table, other start: this machine is no. 171, started in state F.
  - [no. 131](#131): 1 transition different (state names of no. 131): E1 `1RF` here, `0RF` there; apart from that, this machine is no. 131, started in state F.
  - [no. 150](#150): 1 transition different (state names of no. 150): F0 `1LB` here, `1LD` there; apart from that, this machine is no. 150 mirrored, started in state F.
  - [no. 151](#151): 1 transition different (state names of no. 151): B1 `1RF` here, `0RF` there; apart from that, this machine is no. 151, started in state F.
  - [no. 153](#153): 1 transition different (state names of no. 153): F0 `1LB` here, `0RE` there; apart from that, this machine is no. 153 mirrored, started in state F.
  - [no. 155](#155): 1 transition different (state names of no. 155): F0 `1RE` here, `1RB` there; apart from that, this machine is no. 155, started in state F.
  - [no. 161](#161): 1 transition different (state names of no. 161): F0 `1RE` here, `0RB` there; apart from that, this machine is no. 161, started in state F.
  - [no. 163](#163): 1 transition different (state names of no. 163): F0 `1RC` here, `1RE` there; apart from that, this machine is no. 163, started in state F.
  - [no. 165](#165): 1 transition different (state names of no. 165): F0 `1RC` here, `0RC` there; apart from that, this machine is no. 165, started in state F.
  - [no. 170](#170): 1 transition different (state names of no. 170): F0 `1RE` here, `0LA` there; apart from that, this machine is no. 170, started in state F.
  - [no. 173](#173): 1 transition different (state names of no. 173): F0 `1LB` here, `0LD` there; apart from that, this machine is no. 173 mirrored, started in state F.
  - [no. 174](#174): 1 transition different (state names of no. 174): F0 `1RC` here, `0RE` there; apart from that, this machine is no. 174, started in state F.
  - [no. 175](#175): 1 transition different (state names of no. 175): F0 `1RE` here, `0RE` there; apart from that, this machine is no. 175, started in state F.
  - [no. 178](#178): 1 transition different (state names of no. 178): D1 `1LF` here, `0LF` there; apart from that, this machine is no. 178 mirrored, started in state F.
  - [no. 180](#180): 1 transition different (state names of no. 180): F0 `1LB` here, `0LB` there; apart from that, this machine is no. 180 mirrored, started in state F.
  - [no. 181](#181): 1 transition different (state names of no. 181): F0 `1RE` here, `1LD` there; apart from that, this machine is no. 181, started in state F.
  - [no. 183](#183): 1 transition different (state names of no. 183): F0 `1RC` here, `0LD` there; apart from that, this machine is no. 183, started in state F.
  - [no. 119](#119): 2 transitions different (state names of no. 119): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0RC` there; apart from that, this machine is no. 119, started in state F.
  - [no. 121](#121): 2 transitions different (state names of no. 121): D1 `1LF` here, `0LF` there, F0 `1LB` here, `1RA` there; apart from that, this machine is no. 121 mirrored, started in state F.
  - [no. 126](#126): 2 transitions different (state names of no. 126): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0LC` there; apart from that, this machine is no. 126 mirrored, started in state F.
  - [no. 127](#127): 2 transitions different (state names of no. 127): B1 `1RF` here, `0RF` there, F0 `1RE` here, `1LD` there; apart from that, this machine is no. 127, started in state F.
  - [no. 128](#128): 2 transitions different (state names of no. 128): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0RB` there; apart from that, this machine is no. 128 mirrored, started in state F.
  - [no. 133](#133): 2 transitions different (state names of no. 133): E1 `1RF` here, `0RF` there, F0 `1RC` here, `0RD` there; apart from that, this machine is no. 133, started in state F.
  - [no. 135](#135): 2 transitions different (state names of no. 135): E1 `1RF` here, `0RF` there, F0 `1RC` here, `0LC` there; apart from that, this machine is no. 135, started in state F.
  - [no. 139](#139): 2 transitions different (state names of no. 139): E1 `1RF` here, `0RF` there, F0 `1RC` here, `0RA` there; apart from that, this machine is no. 139, started in state F.
  - [no. 142](#142): 2 transitions different (state names of no. 142): B0 `0RD` here, `0LB` there, C0 `1RF` here, `0RD` there; apart from that, this machine is no. 142, started in state C.
  - [no. 143](#143): 2 transitions different (state names of no. 143): D1 `1LF` here, `0LF` there, F0 `1LB` here, `1LA` there; apart from that, this machine is no. 143 mirrored, started in state F.
  - [no. 145](#145): 2 transitions different (state names of no. 145): E1 `1RF` here, `0RF` there, F0 `1RC` here, `0LA` there; apart from that, this machine is no. 145, started in state F.
  - [no. 146](#146): 2 transitions different (state names of no. 146): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0RE` there; apart from that, this machine is no. 146 mirrored, started in state F.
  - [no. 147](#147): 2 transitions different (state names of no. 147): D1 `1LF` here, `0LF` there, F0 `1LB` here, `1LC` there; apart from that, this machine is no. 147 mirrored, started in state F.
  - [no. 149](#149): 2 transitions different (state names of no. 149): E1 `1RF` here, `0RF` there, F0 `1RC` here, `1LB` there; apart from that, this machine is no. 149, started in state F.
  - [no. 159](#159): 2 transitions different (state names of no. 159): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0LE` there; apart from that, this machine is no. 159 mirrored, started in state F.
  - [no. 160](#160): 2 transitions different (state names of no. 160): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0RA` there; apart from that, this machine is no. 160, started in state F.
  - [no. 162](#162): 2 transitions different (state names of no. 162): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0LE` there; apart from that, this machine is no. 162, started in state F.
  - [no. 166](#166): 2 transitions different (state names of no. 166): B1 `1RF` here, `0RF` there, F0 `1RE` here, `1RA` there; apart from that, this machine is no. 166, started in state F.
  - [no. 167](#167): 2 transitions different (state names of no. 167): E1 `1RF` here, `0RF` there, F0 `1RC` here, `0LB` there; apart from that, this machine is no. 167, started in state F.
  - [no. 176](#176): 2 transitions different (state names of no. 176): E0 `0RA` here, `0LE` there, F0 `1RC` here, `0RA` there; apart from that, this machine is no. 176, started in state F.
  - [no. 184](#184): 2 transitions different (state names of no. 184): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0RA` there; apart from that, this machine is no. 184 mirrored, started in state F.
  - [no. 185](#185): 2 transitions different (state names of no. 185): E1 `1RF` here, `0RF` there, F0 `1RC` here, `1RD` there; apart from that, this machine is no. 185, started in state F.
  - [no. 186](#186): 2 transitions different (state names of no. 186): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0LD` there; apart from that, this machine is no. 186, started in state F.
- diagram: 199,066 steps, tape width 1002 cells

<img src="diagrams/1RB---_0LC0LB_1RF0LD_1RE0RB_1LB0RC_0RD1RA.png" alt="space-time diagram" height="350">

</details>

<a id="124"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [124](#t124). `1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC`

<details><summary>show / hide</summary>

- Holdout list of 515: position 74, bbchallenge id 23160; Holdout Guide #86 ("Some structure seen", class "Unknown").
- diagram: 621,500 steps, tape width 1002 cells

<img src="diagrams/1RB1RA_1RC0RE_0RD1LE_0LE---_1LF0LC_0RA1LC.png" alt="space-time diagram" height="350">

**Analysis, 27 Dec 2026** (scripts and details: [`m124/README.md`](m124/README.md)). Status: open; probably non-halting, no proof.

- External work: [DeepMind stack reduction](https://github.com/google-deepmind/cryptids/blob/b4d84c3/BusyBeaver/BB6/Accelerations/StackReduction/M_1RB1RA_1RC0RE_0RD1LE_0LEHHH_1LF0LC_0RA1LC.lean) (Lean); busy-beaver-explorer, `holdouts/` folder of this TM (parked on 25 Dec 2026 as "Collatz-like").
- Structure: the tape is a list of runs, and a few "fronts" move through it and double the runs. A front lets one arrival in four pass. HALT iff a trip reads `0 0 x` (x >= 1) in the number word; before that the word must contain `2 2` (external Lean proof).
- Own accelerated run: **no HALT up to 4.2e37 trips, about 1e75 steps** (estimated); `2 2` never occurs.
- In tests with random words, `2 2` needs at least four fronts close together. In the blank run the smallest distance between three or four neighbouring fronts grows almost like the number of trips.
- Limit: from changed start words three fronts do come close in about 2 % of the decades (four never, in 912 decades). So a very small constant chance of HALT per decade is not excluded.
- Missing for a proof: a law for the distances between the fronts.

<img src="m124/fronts124.png" alt="smallest distances between fronts" height="330">

</details>

<a id="125"></a>
## 🟩 [125](#t125). `1RB0LB_1LC1RE_1LA1LD_0RB1LF_1LA0RC_---1LC` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#151](https://github.com/ccz181078/busycoq/pull/151) (10 Dec 2026, Dahoas/Alex Havrilla): nonhalting proof, merged 12 Dec 2026.** ccz181078 closed PRs #146–#151 and merged them as one shared proof for six machines, [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v) (commit 2c891f3: common carry rules and five-gap invariant, a binary clock for the separate entry checks, one `tm` and one `nonhalt` theorem per machine). No. [120](#120) (PR [#150](https://github.com/ccz181078/busycoq/pull/150)) is proved in the same file.
- Holdout list of 515: position 77, bbchallenge id 24566; Holdout Guide #91 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 21 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 120](#120): same table, other start: this machine is no. 120 mirrored, started in state C.
  - [no. 134](#134): 1 transition different (state names of no. 134): F1 `1RB` here, `1RD` there; apart from that, this machine is no. 134 mirrored, started in state C.
  - [no. 137](#137): 1 transition different (state names of no. 137): F1 `1RA` here, `1RD` there; apart from that, this machine is no. 137 mirrored, started in state B.
- diagram: 381,006 steps, tape width 1002 cells

<img src="diagrams/1RB0LB_1LC1RE_1LA1LD_0RB1LF_1LA0RC_---1LC.png" alt="space-time diagram" height="350">

</details>

<a id="126"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [126](#t126). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 82, bbchallenge id 25702; Holdout Guide #97 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 32 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 133](#133): same table, other start: this machine is no. 133 mirrored, started in state B.
  - [no. 160](#160): same table, other start: this machine is no. 160 mirrored, started in state D.
  - [no. 119](#119): 1 transition different (state names of no. 119): F0 `0RA` here, `0RC` there; apart from that, this machine is no. 119 mirrored, started in state D.
  - [no. 121](#121): 1 transition different (state names of no. 121): F0 `0LC` here, `1RA` there; apart from that, this machine is no. 121, started in state A.
  - [no. 127](#127): 1 transition different (state names of no. 127): F0 `0RA` here, `1LD` there; apart from that, this machine is no. 127 mirrored, started in state D.
  - [no. 128](#128): 1 transition different (state names of no. 128): F0 `0LC` here, `0RB` there; apart from that, this machine is no. 128, started in state A.
  - [no. 131](#131): 1 transition different (state names of no. 131): F0 `0RD` here, `1RC` there; apart from that, this machine is no. 131 mirrored, started in state B.
  - [no. 135](#135): 1 transition different (state names of no. 135): F0 `0RD` here, `0LC` there; apart from that, this machine is no. 135 mirrored, started in state B.
  - [no. 139](#139): 1 transition different (state names of no. 139): F0 `0RD` here, `0RA` there; apart from that, this machine is no. 139 mirrored, started in state B.
  - [no. 143](#143): 1 transition different (state names of no. 143): F0 `0LC` here, `1LA` there; apart from that, this machine is no. 143, started in state A.
  - [no. 145](#145): 1 transition different (state names of no. 145): F0 `0RD` here, `0LA` there; apart from that, this machine is no. 145 mirrored, started in state B.
  - [no. 146](#146): 1 transition different (state names of no. 146): F0 `0LC` here, `0RE` there; apart from that, this machine is no. 146, started in state A.
  - [no. 147](#147): 1 transition different (state names of no. 147): F0 `0LC` here, `1LC` there; apart from that, this machine is no. 147, started in state A.
  - [no. 149](#149): 1 transition different (state names of no. 149): F0 `0RD` here, `1LB` there; apart from that, this machine is no. 149 mirrored, started in state B.
  - [no. 151](#151): 1 transition different (state names of no. 151): F0 `0RA` here, `1RE` there; apart from that, this machine is no. 151 mirrored, started in state D.
  - [no. 159](#159): 1 transition different (state names of no. 159): F0 `0LC` here, `0LE` there; apart from that, this machine is no. 159, started in state A.
  - [no. 162](#162): 1 transition different (state names of no. 162): F0 `0RA` here, `0LE` there; apart from that, this machine is no. 162 mirrored, started in state D.
  - [no. 166](#166): 1 transition different (state names of no. 166): F0 `0RA` here, `1RA` there; apart from that, this machine is no. 166 mirrored, started in state D.
  - [no. 167](#167): 1 transition different (state names of no. 167): F0 `0RD` here, `0LB` there; apart from that, this machine is no. 167 mirrored, started in state B.
  - [no. 178](#178): 1 transition different (state names of no. 178): F0 `0LC` here, `1LB` there; apart from that, this machine is no. 178, started in state A.
  - [no. 184](#184): 1 transition different (state names of no. 184): F0 `0LC` here, `0RA` there; apart from that, this machine is no. 184, started in state A.
  - [no. 185](#185): 1 transition different (state names of no. 185): F0 `0RD` here, `1RD` there; apart from that, this machine is no. 185 mirrored, started in state B.
  - [no. 186](#186): 1 transition different (state names of no. 186): F0 `0RA` here, `0LD` there; apart from that, this machine is no. 186 mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of no. 123): A0 `0RC` here, `1RB` there, F1 `0RA` here, `1RA` there; apart from that, this machine is no. 123 mirrored, started in state E.
  - [no. 150](#150): 2 transitions different (state names of no. 150): D1 `0LF` here, `1LF` there, F0 `0LC` here, `1LD` there; apart from that, this machine is no. 150, started in state A.
  - [no. 153](#153): 2 transitions different (state names of no. 153): D1 `0LF` here, `1LF` there, F0 `0LC` here, `0RE` there; apart from that, this machine is no. 153, started in state A.
  - [no. 155](#155): 2 transitions different (state names of no. 155): B1 `0RF` here, `1RF` there, F0 `0RA` here, `1RB` there; apart from that, this machine is no. 155 mirrored, started in state D.
  - [no. 161](#161): 2 transitions different (state names of no. 161): B1 `0RF` here, `1RF` there, F0 `0RA` here, `0RB` there; apart from that, this machine is no. 161 mirrored, started in state D.
  - [no. 163](#163): 2 transitions different (state names of no. 163): E1 `0RF` here, `1RF` there, F0 `0RD` here, `1RE` there; apart from that, this machine is no. 163 mirrored, started in state B.
  - [no. 165](#165): 2 transitions different (state names of no. 165): E1 `0RF` here, `1RF` there, F0 `0RD` here, `0RC` there; apart from that, this machine is no. 165 mirrored, started in state B.
  - [no. 169](#169): 2 transitions different (state names of no. 169): D1 `0LF` here, `1LF` there, F0 `0LC` here, `1LB` there; apart from that, this machine is no. 169, started in state A.
  - [no. 170](#170): 2 transitions different (state names of no. 170): B1 `0RF` here, `1RF` there, F0 `0RA` here, `0LA` there; apart from that, this machine is no. 170 mirrored, started in state D.
  - [no. 171](#171): 2 transitions different (state names of no. 171): B1 `0RF` here, `1RF` there, F0 `0RA` here, `1RE` there; apart from that, this machine is no. 171 mirrored, started in state D.
  - [no. 173](#173): 2 transitions different (state names of no. 173): D1 `0LF` here, `1LF` there, F0 `0LC` here, `0LD` there; apart from that, this machine is no. 173, started in state A.
  - [no. 174](#174): 2 transitions different (state names of no. 174): E1 `0RF` here, `1RF` there, F0 `0RD` here, `0RE` there; apart from that, this machine is no. 174 mirrored, started in state B.
  - [no. 175](#175): 2 transitions different (state names of no. 175): B1 `0RF` here, `1RF` there, F0 `0RA` here, `0RE` there; apart from that, this machine is no. 175 mirrored, started in state D.
  - [no. 180](#180): 2 transitions different (state names of no. 180): D1 `0LF` here, `1LF` there, F0 `0LC` here, `0LB` there; apart from that, this machine is no. 180, started in state A.
  - [no. 181](#181): 2 transitions different (state names of no. 181): B1 `0RF` here, `1RF` there, F0 `0RA` here, `1LD` there; apart from that, this machine is no. 181 mirrored, started in state D.
  - [no. 183](#183): 2 transitions different (state names of no. 183): E1 `0RF` here, `1RF` there, F0 `0RD` here, `0LD` there; apart from that, this machine is no. 183 mirrored, started in state B.
- diagram: 184,881 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="127"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [127](#t127). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 85, bbchallenge id 25839; Holdout Guide #100 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 22 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 121](#121): same table, other start: this machine is no. 121 mirrored, started in state C.
  - [no. 149](#149): same table, other start: this machine is no. 149, started in state D.
  - [no. 119](#119): 1 transition different (state names of no. 119): F0 `1LD` here, `0RC` there; apart from that, this machine is no. 119, started in state A.
  - [no. 126](#126): 1 transition different (state names of no. 126): F0 `1RA` here, `0LC` there; apart from that, this machine is no. 126 mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of no. 128): F0 `1RA` here, `0RB` there; apart from that, this machine is no. 128 mirrored, started in state C.
  - [no. 131](#131): 1 transition different (state names of no. 131): F0 `1LB` here, `1RC` there; apart from that, this machine is no. 131, started in state D.
  - [no. 133](#133): 1 transition different (state names of no. 133): F0 `1LB` here, `0RD` there; apart from that, this machine is no. 133, started in state D.
  - [no. 135](#135): 1 transition different (state names of no. 135): F0 `1LB` here, `0LC` there; apart from that, this machine is no. 135, started in state D.
  - [no. 139](#139): 1 transition different (state names of no. 139): F0 `1LB` here, `0RA` there; apart from that, this machine is no. 139, started in state D.
  - [no. 143](#143): 1 transition different (state names of no. 143): F0 `1RA` here, `1LA` there; apart from that, this machine is no. 143 mirrored, started in state C.
  - [no. 145](#145): 1 transition different (state names of no. 145): F0 `1LB` here, `0LA` there; apart from that, this machine is no. 145, started in state D.
  - [no. 146](#146): 1 transition different (state names of no. 146): F0 `1RA` here, `0RE` there; apart from that, this machine is no. 146 mirrored, started in state C.
  - [no. 147](#147): 1 transition different (state names of no. 147): F0 `1RA` here, `1LC` there; apart from that, this machine is no. 147 mirrored, started in state C.
  - [no. 151](#151): 1 transition different (state names of no. 151): F0 `1LD` here, `1RE` there; apart from that, this machine is no. 151, started in state A.
  - [no. 159](#159): 1 transition different (state names of no. 159): F0 `1RA` here, `0LE` there; apart from that, this machine is no. 159 mirrored, started in state C.
  - [no. 160](#160): 1 transition different (state names of no. 160): F0 `1LD` here, `0RA` there; apart from that, this machine is no. 160, started in state A.
  - [no. 162](#162): 1 transition different (state names of no. 162): F0 `1LD` here, `0LE` there; apart from that, this machine is no. 162, started in state A.
  - [no. 166](#166): 1 transition different (state names of no. 166): F0 `1LD` here, `1RA` there; apart from that, this machine is no. 166, started in state A.
  - [no. 167](#167): 1 transition different (state names of no. 167): F0 `1LB` here, `0LB` there; apart from that, this machine is no. 167, started in state D.
  - [no. 178](#178): 1 transition different (state names of no. 178): F0 `1RA` here, `1LB` there; apart from that, this machine is no. 178 mirrored, started in state C.
  - [no. 181](#181): 1 transition different (state names of no. 181): B1 `0RF` here, `1RF` there; apart from that, this machine is no. 181, started in state A.
  - [no. 184](#184): 1 transition different (state names of no. 184): F0 `1RA` here, `0RA` there; apart from that, this machine is no. 184 mirrored, started in state C.
  - [no. 185](#185): 1 transition different (state names of no. 185): F0 `1LB` here, `1RD` there; apart from that, this machine is no. 185, started in state D.
  - [no. 186](#186): 1 transition different (state names of no. 186): F0 `1LD` here, `0LD` there; apart from that, this machine is no. 186, started in state A.
  - [no. 123](#123): 2 transitions different (state names of no. 123): A0 `1LE` here, `1RB` there, F1 `0RA` here, `1RA` there; apart from that, this machine is no. 123, started in state C.
  - [no. 150](#150): 2 transitions different (state names of no. 150): D1 `0LF` here, `1LF` there, F0 `1RA` here, `1LD` there; apart from that, this machine is no. 150 mirrored, started in state C.
  - [no. 153](#153): 2 transitions different (state names of no. 153): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0RE` there; apart from that, this machine is no. 153 mirrored, started in state C.
  - [no. 155](#155): 2 transitions different (state names of no. 155): B1 `0RF` here, `1RF` there, F0 `1LD` here, `1RB` there; apart from that, this machine is no. 155, started in state A.
  - [no. 161](#161): 2 transitions different (state names of no. 161): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0RB` there; apart from that, this machine is no. 161, started in state A.
  - [no. 163](#163): 2 transitions different (state names of no. 163): E1 `0RF` here, `1RF` there, F0 `1LB` here, `1RE` there; apart from that, this machine is no. 163, started in state D.
  - [no. 165](#165): 2 transitions different (state names of no. 165): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0RC` there; apart from that, this machine is no. 165, started in state D.
  - [no. 169](#169): 2 transitions different (state names of no. 169): D1 `0LF` here, `1LF` there, F0 `1RA` here, `1LB` there; apart from that, this machine is no. 169 mirrored, started in state C.
  - [no. 170](#170): 2 transitions different (state names of no. 170): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0LA` there; apart from that, this machine is no. 170, started in state A.
  - [no. 171](#171): 2 transitions different (state names of no. 171): B1 `0RF` here, `1RF` there, F0 `1LD` here, `1RE` there; apart from that, this machine is no. 171, started in state A.
  - [no. 173](#173): 2 transitions different (state names of no. 173): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0LD` there; apart from that, this machine is no. 173 mirrored, started in state C.
  - [no. 174](#174): 2 transitions different (state names of no. 174): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0RE` there; apart from that, this machine is no. 174, started in state D.
  - [no. 175](#175): 2 transitions different (state names of no. 175): B1 `0RF` here, `1RF` there, F0 `1LD` here, `0RE` there; apart from that, this machine is no. 175, started in state A.
  - [no. 180](#180): 2 transitions different (state names of no. 180): D1 `0LF` here, `1LF` there, F0 `1RA` here, `0LB` there; apart from that, this machine is no. 180 mirrored, started in state C.
  - [no. 183](#183): 2 transitions different (state names of no. 183): E1 `0RF` here, `1RF` there, F0 `1LB` here, `0LD` there; apart from that, this machine is no. 183, started in state D.
- diagram: 158,564 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1LD---.png" alt="space-time diagram" height="350">

</details>

<a id="128"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [128](#t128). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 89, bbchallenge id 26817; Holdout Guide #105 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 35 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 135](#135): same table, other start: this machine is no. 135 mirrored, started in state B.
  - [no. 162](#162): same table, other start: this machine is no. 162 mirrored, started in state D.
  - [no. 119](#119): 1 transition different (state names of no. 119): F0 `0LE` here, `0RC` there; apart from that, this machine is no. 119 mirrored, started in state D.
  - [no. 121](#121): 1 transition different (state names of no. 121): F0 `0RB` here, `1RA` there; apart from that, this machine is no. 121, started in state A.
  - [no. 126](#126): 1 transition different (state names of no. 126): F0 `0RB` here, `0LC` there; apart from that, this machine is no. 126, started in state A.
  - [no. 127](#127): 1 transition different (state names of no. 127): F0 `0LE` here, `1LD` there; apart from that, this machine is no. 127 mirrored, started in state D.
  - [no. 131](#131): 1 transition different (state names of no. 131): F0 `0LC` here, `1RC` there; apart from that, this machine is no. 131 mirrored, started in state B.
  - [no. 133](#133): 1 transition different (state names of no. 133): F0 `0LC` here, `0RD` there; apart from that, this machine is no. 133 mirrored, started in state B.
  - [no. 139](#139): 1 transition different (state names of no. 139): F0 `0LC` here, `0RA` there; apart from that, this machine is no. 139 mirrored, started in state B.
  - [no. 143](#143): 1 transition different (state names of no. 143): F0 `0RB` here, `1LA` there; apart from that, this machine is no. 143, started in state A.
  - [no. 145](#145): 1 transition different (state names of no. 145): F0 `0LC` here, `0LA` there; apart from that, this machine is no. 145 mirrored, started in state B.
  - [no. 146](#146): 1 transition different (state names of no. 146): F0 `0RB` here, `0RE` there; apart from that, this machine is no. 146, started in state A.
  - [no. 147](#147): 1 transition different (state names of no. 147): F0 `0RB` here, `1LC` there; apart from that, this machine is no. 147, started in state A.
  - [no. 149](#149): 1 transition different (state names of no. 149): F0 `0LC` here, `1LB` there; apart from that, this machine is no. 149 mirrored, started in state B.
  - [no. 151](#151): 1 transition different (state names of no. 151): F0 `0LE` here, `1RE` there; apart from that, this machine is no. 151 mirrored, started in state D.
  - [no. 159](#159): 1 transition different (state names of no. 159): F0 `0RB` here, `0LE` there; apart from that, this machine is no. 159, started in state A.
  - [no. 160](#160): 1 transition different (state names of no. 160): F0 `0LE` here, `0RA` there; apart from that, this machine is no. 160 mirrored, started in state D.
  - [no. 166](#166): 1 transition different (state names of no. 166): F0 `0LE` here, `1RA` there; apart from that, this machine is no. 166 mirrored, started in state D.
  - [no. 167](#167): 1 transition different (state names of no. 167): F0 `0LC` here, `0LB` there; apart from that, this machine is no. 167 mirrored, started in state B.
  - [no. 178](#178): 1 transition different (state names of no. 178): F0 `0RB` here, `1LB` there; apart from that, this machine is no. 178, started in state A.
  - [no. 184](#184): 1 transition different (state names of no. 184): F0 `0RB` here, `0RA` there; apart from that, this machine is no. 184, started in state A.
  - [no. 185](#185): 1 transition different (state names of no. 185): F0 `0LC` here, `1RD` there; apart from that, this machine is no. 185 mirrored, started in state B.
  - [no. 186](#186): 1 transition different (state names of no. 186): F0 `0LE` here, `0LD` there; apart from that, this machine is no. 186 mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of no. 123): A0 `0LB` here, `1RB` there, F1 `0RA` here, `1RA` there; apart from that, this machine is no. 123 mirrored, started in state E.
  - [no. 150](#150): 2 transitions different (state names of no. 150): D1 `0LF` here, `1LF` there, F0 `0RB` here, `1LD` there; apart from that, this machine is no. 150, started in state A.
  - [no. 153](#153): 2 transitions different (state names of no. 153): D1 `0LF` here, `1LF` there, F0 `0RB` here, `0RE` there; apart from that, this machine is no. 153, started in state A.
  - [no. 155](#155): 2 transitions different (state names of no. 155): B1 `0RF` here, `1RF` there, F0 `0LE` here, `1RB` there; apart from that, this machine is no. 155 mirrored, started in state D.
  - [no. 161](#161): 2 transitions different (state names of no. 161): B1 `0RF` here, `1RF` there, F0 `0LE` here, `0RB` there; apart from that, this machine is no. 161 mirrored, started in state D.
  - [no. 163](#163): 2 transitions different (state names of no. 163): E1 `0RF` here, `1RF` there, F0 `0LC` here, `1RE` there; apart from that, this machine is no. 163 mirrored, started in state B.
  - [no. 165](#165): 2 transitions different (state names of no. 165): E1 `0RF` here, `1RF` there, F0 `0LC` here, `0RC` there; apart from that, this machine is no. 165 mirrored, started in state B.
  - [no. 169](#169): 2 transitions different (state names of no. 169): D1 `0LF` here, `1LF` there, F0 `0RB` here, `1LB` there; apart from that, this machine is no. 169, started in state A.
  - [no. 170](#170): 2 transitions different (state names of no. 170): B1 `0RF` here, `1RF` there, F0 `0LE` here, `0LA` there; apart from that, this machine is no. 170 mirrored, started in state D.
  - [no. 171](#171): 2 transitions different (state names of no. 171): B1 `0RF` here, `1RF` there, F0 `0LE` here, `1RE` there; apart from that, this machine is no. 171 mirrored, started in state D.
  - [no. 173](#173): 2 transitions different (state names of no. 173): D1 `0LF` here, `1LF` there, F0 `0RB` here, `0LD` there; apart from that, this machine is no. 173, started in state A.
  - [no. 174](#174): 2 transitions different (state names of no. 174): E1 `0RF` here, `1RF` there, F0 `0LC` here, `0RE` there; apart from that, this machine is no. 174 mirrored, started in state B.
  - [no. 175](#175): 2 transitions different (state names of no. 175): B1 `0RF` here, `1RF` there, F0 `0LE` here, `0RE` there; apart from that, this machine is no. 175 mirrored, started in state D.
  - [no. 180](#180): 2 transitions different (state names of no. 180): D1 `0LF` here, `1LF` there, F0 `0RB` here, `0LB` there; apart from that, this machine is no. 180, started in state A.
  - [no. 181](#181): 2 transitions different (state names of no. 181): B1 `0RF` here, `1RF` there, F0 `0LE` here, `1LD` there; apart from that, this machine is no. 181 mirrored, started in state D.
  - [no. 183](#183): 2 transitions different (state names of no. 183): E1 `0RF` here, `1RF` there, F0 `0LC` here, `0LD` there; apart from that, this machine is no. 183 mirrored, started in state B.
- diagram: 187,142 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="129"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [129](#t129). `1RB1LD_1LC0RE_1LA0LD_0LB0LE_0RB0LF_1RE---`

<details><summary>show / hide</summary>

- Holdout list of 515: position 90, bbchallenge id 26895; Holdout Guide #106 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 8 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 118](#118): same table, other start: this machine is no. 118 mirrored, started in state C.
  - [no. 140](#140): same table, other start: this machine is no. 140, started in state E.
  - [no. 144](#144): same table, other start: this machine is no. 144 mirrored, started in state B.
- **Analysis (27 Dec 2026), details in [`m140/README.md`](m140/README.md).** Status: open, very probably non-halting.
  - Nos. 118, 129, 140 (and [144](#144)) are one table with different start states: a base-3 counter with many digits whose sizes shrink. When a digit is empty, its neighbours merge; new and much larger digits are born all the time.
  - External work: [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), `holdouts/` folder of this TM: exact counter model, **no halt in the first 10^2500 steps, proved in Lean (compiled code, 27 Dec 2026)**. DeepMind cryptids: reduction proved, halting open.
  - A halt needs several neighbouring digits (about four in own tests) that are nearly empty at the same time. In the collapses computed ahead the smallest neighbour is 2,620,972, the critical size is below 10.
  - **Halting chance** below about 1e-9 for all time (heuristic, falling). **A simulator running for weeks makes no sense**, unlike for the vampires, where the chance per Bell is constant ([comparison](m148/README.md#comparison-with-the-vampires)).
- diagram: 186,759 steps, tape width 1002 cells

<img src="diagrams/1RB1LD_1LC0RE_1LA0LD_0LB0LE_0RB0LF_1RE---.png" alt="space-time diagram" height="350">

</details>

<a id="130"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [130](#t130). `1RB0LE_1RC0LB_1RD1RF_1RE0RB_1LA0RD_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 9, bbchallenge id 3006; Holdout Guide #11 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 3 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 2 transitions different (state names of this machine): A0 `1RB` here, `1LD` there, B1 `0LB` here, `0LA` there; apart from that, no. 117 is this machine, started in state B.
- **Note (27 Dec 2026).** Same table as no. [154](#154), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 301,616 steps, tape width 1002 cells

<img src="diagrams/1RB0LE_1RC0LB_1RD1RF_1RE0RB_1LA0RD_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="131"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [131](#t131). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 46, bbchallenge id 13768; Holdout Guide #52 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 23 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1RC` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1RC` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 123](#123): 1 transition different (state names of this machine): E1 `0RF` here, `1RF` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1RC` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1RC` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1RC` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
- diagram: 186,328 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RC---.png" alt="space-time diagram" height="350">

</details>

<a id="132"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [132](#t132). `1RB0LC_1RC0RA_1LA0LD_1LE0RB_1RD1LF_0LA---`

<details><summary>show / hide</summary>

- Holdout list of 515: position 48, bbchallenge id 14847; Holdout Guide #54 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 24 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1RD` here, `1LC` there; apart from that, no. 117 is this machine mirrored, started in state D.
- **Analysis (27 Dec 2026), details in [`m117/README.md`](m117/README.md).** Status: open, very probably non-halting.
  - The 15 machines of the group around no. 117 are only four tables; same table as this one: nos. 132, 141, 152, 179, 182.
  - Structure: a list of runs in which cursors walk and multiply the runs by 3. A halt needs several cursors at the same place at exactly the right round.
  - No HALT: own run with a new simulator to 1.61e151 rounds (about 1e302 steps); external run ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), computed, not proved) to more than 10^3935 rounds.
  - Artificial lists with small numbers and three cursor words halt in 1 to 2 of 1,000 cases; the chance falls when the numbers grow.
  - **Halting chance** about 1e-8 or less (heuristic, falling). **A simulator running for weeks makes no sense.**
- diagram: 272,489 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_1RC0RA_1LA0LD_1LE0RB_1RD1LF_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="133"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [133](#t133). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 57, bbchallenge id 18495; Holdout Guide #68 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 32 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 126](#126): same table, other start: no. 126 is this machine mirrored, started in state B.
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0RD` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0RD` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0RD` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0RD` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `0RD` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 193,188 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RD---.png" alt="space-time diagram" height="350">

</details>

<a id="134"></a>
## 🟩 [134](#t134). `1RB1LD_1RC1RE_1LA0RA_1RC0LB_0LA1RF_---1RD` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#146](https://github.com/ccz181078/busycoq/pull/146) (9 Dec 2026, Dahoas/Alex Havrilla): nonhalting proof, merged 12 Dec 2026.** ccz181078 closed PRs #146–#151 and merged them as one shared proof for six machines, [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v) (commit 2c891f3: common carry rules and five-gap invariant, a binary clock for the separate entry checks, one `tm` and one `nonhalt` theorem per machine). No. [137](#137) (PR [#148](https://github.com/ccz181078/busycoq/pull/148)) is proved in the same file.
- Holdout list of 515: position 58, bbchallenge id 19219; Holdout Guide #69 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 33 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 120](#120): 1 transition different (state names of this machine): F1 `1RD` here, `1RB` there; apart from that, no. 120 is this machine, started in state A.
  - [no. 125](#125): 1 transition different (state names of this machine): F1 `1RD` here, `1RB` there; apart from that, no. 125 is this machine mirrored, started in state C.
- diagram: 353,162 steps, tape width 1002 cells

<img src="diagrams/1RB1LD_1RC1RE_1LA0RA_1RC0LB_0LA1RF_---1RD.png" alt="space-time diagram" height="350">

</details>

<a id="135"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [135](#t135). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 60, bbchallenge id 19849; Holdout Guide #71 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 35 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 128](#128): same table, other start: no. 128 is this machine mirrored, started in state B.
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0LC` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LC` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LC` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LC` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `0LC` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 201,771 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="136"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [136](#t136). `1RB0LC_1RC0RA_1LA0LD_1LE0RB_1RB1LF_0LA---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 120, bbchallenge id 37843; Holdout Guide #145 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 59 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1RB` here, `1LC` there; apart from that, no. 117 is this machine mirrored, started in state D.
- **Note (27 Dec 2026).** Same table as no. [156](#156), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 191,001 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_1RC0RA_1LA0LD_1LE0RB_1RB1LF_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="137"></a>
## 🟩 [137](#t137). `1RB1RE_1LC0RC_1RA1LD_1RB0LA_0LC1RF_---1RD` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#148](https://github.com/ccz181078/busycoq/pull/148) (9 Dec 2026, Dahoas/Alex Havrilla): nonhalting proof, merged 12 Dec 2026.** ccz181078 closed PRs #146–#151 and merged them as one shared proof for six machines, [`verify/Sk1Class1_M5_Binary.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/Sk1Class1_M5_Binary.v) (commit 2c891f3: common carry rules and five-gap invariant, a binary clock for the separate entry checks, one `tm` and one `nonhalt` theorem per machine). No. [134](#134) (PR [#146](https://github.com/ccz181078/busycoq/pull/146)) is proved in the same file.
- DeepMind (repository status 28 Nov 2026): [`M_1RB1RE_1LC0RC_1RA1LD_1RB0LA_0LC1RF_HHH1RD.lean`](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1RE_1LC0RC_1RA1LD_1RB0LA_0LC1RF_HHH1RD.lean) — odometer acceleration B(L, E, c) (two stacks and a counter) with a drain operator Δ; HALT exactly in the branch E = [e₀], c = 1; contracted high-level map B_HL(E, c).
- Holdout list of 515: position 141, bbchallenge id 44531; Holdout Guide #166 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 33 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 120](#120): 1 transition different (state names of this machine): F1 `1RD` here, `1RA` there; apart from that, no. 120 is this machine, started in state C.
  - [no. 125](#125): 1 transition different (state names of this machine): F1 `1RD` here, `1RA` there; apart from that, no. 125 is this machine mirrored, started in state B.
- diagram: 273,118 steps, tape width 1002 cells

<img src="diagrams/1RB1RE_1LC0RC_1RA1LD_1RB0LA_0LC1RF_---1RD.png" alt="space-time diagram" height="350">

</details>

<a id="138"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [138](#t138). `1RB0LC_1RC0RA_1LA0LD_1LE0RB_1LC1LF_0LA---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 143, bbchallenge id 44840; Holdout Guide #168 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 6 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): same table, other start: no. 117 is this machine mirrored, started in state D.
- **Note (27 Dec 2026).** Same table as no. [117](#117), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 180,960 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_1RC0RA_1LA0LD_1LE0RB_1LC1LF_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="139"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [139](#t139). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 145, bbchallenge id 45197; Holdout Guide #170 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 14 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): same table, other start: no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0RA` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0RA` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0RA` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0RA` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `0RA` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 202,592 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="140"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [140](#t140). `1RB---_0RC0LA_1LD0RB_1LE0LF_1RC1LF_0LC0LB`

<details><summary>show / hide</summary>

- Holdout list of 515: position 153, bbchallenge id 49413; Holdout Guide #182 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 8 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 118](#118): same table, other start: no. 118 is this machine mirrored, started in state C.
  - [no. 129](#129): same table, other start: no. 129 is this machine, started in state E.
- **Analysis (27 Dec 2026), details in [`m140/README.md`](m140/README.md).** Status: open, very probably non-halting.
  - Nos. 118, 129, 140 (and [144](#144)) are one table with different start states: a base-3 counter with many digits whose sizes shrink. When a digit is empty, its neighbours merge; new and much larger digits are born all the time.
  - External work: [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), `holdouts/` folder of this TM: exact counter model, **no halt in the first 10^2500 steps, proved in Lean (compiled code, 27 Dec 2026)**. DeepMind cryptids: reduction proved, halting open.
  - A halt needs several neighbouring digits (about four in own tests) that are nearly empty at the same time. In the collapses computed ahead the smallest neighbour is 31,140,816, the critical size is below 10.
  - **Halting chance** below about 1e-9 for all time (heuristic, falling). **A simulator running for weeks makes no sense**, unlike for the vampires, where the chance per Bell is constant ([comparison](m148/README.md#comparison-with-the-vampires)).
- diagram: 162,970 steps, tape width 1002 cells

<img src="diagrams/1RB---_0RC0LA_1LD0RB_1LE0LF_1RC1LF_0LC0LB.png" alt="space-time diagram" height="350">

</details>

<a id="141"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [141](#t141). `1RB0RC_1LC0LD_1RA0LB_1LE0RA_1RD1LF_0LC---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 171, bbchallenge id 54407; Holdout Guide #200 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 24 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1RD` here, `1LB` there; apart from that, no. 117 is this machine mirrored, started in state D.
- **Note (27 Dec 2026).** Same table as no. [132](#132), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 233,226 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0LD_1RA0LB_1LE0RA_1RD1LF_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="142"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [142](#t142). `1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF`

<details><summary>show / hide</summary>

- Holdout list of 515: position 172, bbchallenge id 54516; Holdout Guide #201 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 82 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 2 transitions different (state names of this machine): B0 `0LB` here, `0RD` there, B1 `1RC` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): B0 `0LB` here, `0RD` there, C0 `0RD` here, `1RF` there; apart from that, no. 123 is this machine, started in state C.
- **Analysis (27 Dec 2026), scripts and details in [`m142/`](m142/).**
  - In substance the same question as no. [153](#153) (family F05, chapter [186](#186)): the table of no. 153, started in state C, follows this run in the mirror (Lean, busy-beaver-explorer, [folder](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF)). It halts exactly when state A reads `0 1 1`.
  - *External runs:* no halt in 10^2000 steps (Lean); estimated chance of a halt below 2·10^-8 (heuristic).
  - *Own checks:* 3·10^10 steps: A reads `0 1` three times, always followed by 0; no. 153 from state C has the same three events, mirrored. Random tapes halt the more rarely, the larger the gaps (198 of 2,000 with gaps up to 3, 1 of 2,000 with gaps up to 300).
  - A simulation of weeks makes no sense.
- diagram: 182,005 steps, tape width 1002 cells

<img src="diagrams/1RB0LD_0LB1RC_0RD---_1RE0RF_1LF0RA_0LA0LF.png" alt="space-time diagram" height="350">

</details>

<a id="143"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [143](#t143). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 182, bbchallenge id 58579; Holdout Guide #213 ("Some structure seen", class "Skelet 1-like Class 1").
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1LA` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1LA` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1LA` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1LA` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1LA` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): D1 `0LF` here, `1LF` there, F0 `1LA` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
- diagram: 187,228 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LA---.png" alt="space-time diagram" height="350">

</details>

<a id="144"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [144](#t144). `1RB0RF_1LC1RF_1RA0LD_0LC0RE_1LD---_0RC0RD` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 183, bbchallenge id 58767; Holdout Guide #214 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 8 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 118](#118): same table, other start: no. 118 is this machine, started in state C.
  - [no. 129](#129): same table, other start: no. 129 is this machine mirrored, started in state B.
- **Note (27 Dec 2026).** Same table as nos. [118](#118), [129](#129), [140](#140), other start state; analysed in [`m140/README.md`](m140/README.md): open, very probably non-halting, a long simulation makes no sense. The external Lean bound (no halt in the first 10^2500 steps) also holds for this machine.
- diagram: 164,974 steps, tape width 1002 cells

<img src="diagrams/1RB0RF_1LC1RF_1RA0LD_0LC0RE_1LD---_0RC0RD.png" alt="space-time diagram" height="350">

</details>

<a id="145"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [145](#t145). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 185, bbchallenge id 59221; Holdout Guide #216 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 84 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0LA` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LA` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LA` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LA` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0LA` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `0LA` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 186,326 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="146"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [146](#t146). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 188, bbchallenge id 59893; Holdout Guide #219 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 84 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0RE` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0RE` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0RE` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0RE` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0RE` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): D1 `0LF` here, `1LF` there, F0 `0RE` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
- diagram: 156,418 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="147"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [147](#t147). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 197, bbchallenge id 65180; Holdout Guide #232 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 87 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1LC` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1LC` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1LC` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1LC` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1LC` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): D1 `0LF` here, `1LF` there, F0 `1LC` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
- diagram: 197,372 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LC---.png" alt="space-time diagram" height="350">

</details>

<a id="148"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [148](#t148). `1RB0LB_1RC1LD_1LD0RD_1LE0RC_1LF---_0LA1RF`

<details><summary>show / hide</summary>

- Holdout list of 515: position 205, bbchallenge id 66567; Holdout Guide #243 ("Little known", class "Skelet 1-like Class 1").
- Same transition table: group 5 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 116](#116): same table, other start: no. 116 is this machine mirrored, started in state C.
- **Analysis (27 Dec 2026), details in [`m148/README.md`](m148/README.md).** Status: open, probably non-halting.
  - Same table as no. [116](#116), other start. Own run with the simulator of no. 116: **Bell 2295, 9.87e196 steps, tape width 3.44e98, no HALT**.
  - A halt needs three defects close together. In this run that last happened at Bell 46 (checked up to Bell 950). Artificial start tapes with small distances do halt (1 to 2 %, confirmed on the plain machine); the chance falls roughly like (distance)^-0.75.
  - The distances at the right end shrink at constant rates per Bell, so the next collisions can be computed: the smallest neighbouring distance is then about 25,500 blocks; about 6 or less would be needed.
  - **Halting chance** for all later time of the order of 1e-5 or less (rough heuristic, falling). **A simulator running for weeks makes no sense** ([comparison with the vampires](m148/README.md#comparison-with-the-vampires)).
- diagram: 1,201,652 steps, tape width 1002 cells

<img src="diagrams/1RB0LB_1RC1LD_1LD0RD_1LE0RC_1LF---_0LA1RF.png" alt="space-time diagram" height="350">

</details>

<a id="149"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [149](#t149). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 209, bbchallenge id 67596; Holdout Guide #248 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 22 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 121](#121): same table, other start: no. 121 is this machine mirrored, started in state B.
  - [no. 127](#127): same table, other start: no. 127 is this machine, started in state D.
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1LB` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1LB` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1LB` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `1LB` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 180,626 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1LB---.png" alt="space-time diagram" height="350">

</details>

<a id="150"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [150](#t150). `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 210, bbchallenge id 67635; Holdout Guide #249 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 93 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `1LD` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LD` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LD` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LD` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LD` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LD` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 156,906 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LD---.png" alt="space-time diagram" height="350">

</details>

<a id="151"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [151](#t151). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 221, bbchallenge id 69987; Holdout Guide #263 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 23 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1RE` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1RE` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 123](#123): 1 transition different (state names of this machine): B1 `0RF` here, `1RF` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1RE` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1RE` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1RE` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 139,411 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RE---.png" alt="space-time diagram" height="350">

</details>

<a id="152"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [152](#t152). `1RB0LC_1LA1RF_1LD0LE_1RE0RA_1LC0RD_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 230, bbchallenge id 71372; Holdout Guide #272 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 24 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): B0 `1LA` here, `1RD` there; apart from that, no. 117 is this machine, started in state A.
- **Note (27 Dec 2026).** Same table as no. [132](#132), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 274,980 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_1LA1RF_1LD0LE_1RE0RA_1LC0RD_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="153"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [153](#t153). `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 233, bbchallenge id 72107; Holdout Guide #276 ("Looks like a lottery", class "Skelet 1-like Class 1").
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0RE` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0RE` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0RE` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0RE` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0RE` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0RE` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 158,128 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="154"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [154](#t154). `1RB1RF_1RC0RE_1LD0RB_1RE0LC_1RA0LE_0RC---`

<details><summary>show / hide</summary>

- Holdout list of 515: position 241, bbchallenge id 75404; Holdout Guide #287 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 3 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 2 transitions different (state names of this machine): D0 `1RE` here, `1LB` there, E1 `0LE` here, `0LD` there; apart from that, no. 117 is this machine, started in state E.
- **Analysis (27 Dec 2026), details in [`m117/README.md`](m117/README.md).** Status: open, very probably non-halting.
  - The 15 machines of the group around no. 117 are only four tables; same table as this one: nos. 130, 154, 172.
  - Structure: a list of runs in which cursors walk and multiply the runs by 4. A halt needs several cursors at the same place at exactly the right round.
  - No HALT: own run with a new simulator to 4.79e287 rounds (about 1e575 steps); external run ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), computed, not proved) to 10^7500 steps.
  - Artificial lists with small numbers and three cursor words halt in 1 to 2 of 1,000 cases; the chance falls when the numbers grow.
  - **Halting chance** practically 0 (external estimate below 1e-2490) (heuristic, falling). **A simulator running for weeks makes no sense.**
- diagram: 228,807 steps, tape width 1002 cells

<img src="diagrams/1RB1RF_1RC0RE_1LD0RB_1RE0LC_1RA0LE_0RC---.png" alt="space-time diagram" height="350">

</details>

<a id="155"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [155](#t155). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 252, bbchallenge id 79009; Holdout Guide #298 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 93 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `1RB` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RB` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RB` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RB` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RB` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RB` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 152,861 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RB---.png" alt="space-time diagram" height="350">

</details>

<a id="156"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [156](#t156). `1RB0RD_1LC0RA_1LA0LB_1RE0LC_1LC1RF_0RB---`

<details><summary>show / hide</summary>

- Holdout list of 515: position 260, bbchallenge id 84927; Holdout Guide #310 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 59 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1LC` here, `1RA` there; apart from that, no. 117 is this machine, started in state D.
- **Analysis (27 Dec 2026), details in [`m117/README.md`](m117/README.md).** Status: open, very probably non-halting.
  - The 15 machines of the group around no. 117 are only four tables; same table as this one: nos. 136, 156, 157.
  - Structure: a list of runs in which cursors walk and multiply the runs by 3. A halt needs several cursors at the same place at exactly the right round.
  - No HALT: own run with a new simulator to 9.46e166 rounds (about 1e334 steps); external run ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), computed, not proved) to more than 10^3830 rounds.
  - Artificial lists with small numbers and three cursor words halt in 1 to 2 of 1,000 cases; the chance falls when the numbers grow.
  - **Halting chance** about 1e-8 or less (heuristic, falling). **A simulator running for weeks makes no sense.**
- diagram: 159,579 steps, tape width 1002 cells

<img src="diagrams/1RB0RD_1LC0RA_1LA0LB_1RE0LC_1LC1RF_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="157"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [157](#t157). `1RB0RC_1LC0LD_1RA0LB_1LE0RA_1RA1LF_0LC---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 262, bbchallenge id 86275; Holdout Guide #313 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 59 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1RA` here, `1LB` there; apart from that, no. 117 is this machine mirrored, started in state D.
- **Note (27 Dec 2026).** Same table as no. [156](#156), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 146,939 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0LD_1RA0LB_1LE0RA_1RA1LF_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="158"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [158](#t158). `1RB0RD_1LC0RA_1LA0LB_1RE0LC_1RA1RF_0RB---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 280, bbchallenge id 93459; Holdout Guide #332 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 6 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): same table, other start: no. 117 is this machine, started in state D.
- **Note (27 Dec 2026).** Same table as no. [117](#117), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 165,504 steps, tape width 1002 cells

<img src="diagrams/1RB0RD_1LC0RA_1LA0LB_1RE0LC_1RA1RF_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="159"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [159](#t159). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 281, bbchallenge id 93836; Holdout Guide #333 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 14 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): same table, other start: no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LE` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LE` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LE` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0LE` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): D1 `0LF` here, `1LF` there, F0 `0LE` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
- diagram: 187,248 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0LE---.png" alt="space-time diagram" height="350">

</details>

<a id="160"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [160](#t160). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 282, bbchallenge id 94115; Holdout Guide #334 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 32 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 126](#126): same table, other start: no. 126 is this machine mirrored, started in state D.
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0RA` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0RA` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0RA` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0RA` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of this machine): B1 `0RF` here, `1RF` there, F0 `0RA` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 163,130 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="161"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [161](#t161). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 283, bbchallenge id 95020; Holdout Guide #335 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 113 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0RB` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RB` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RB` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RB` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RB` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RB` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 179,226 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="162"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [162](#t162). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 286, bbchallenge id 95740; Holdout Guide #338 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 35 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 128](#128): same table, other start: no. 128 is this machine mirrored, started in state D.
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0LE` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LE` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LE` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LE` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): B1 `0RF` here, `1RF` there, F0 `0LE` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 181,285 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LE---.png" alt="space-time diagram" height="350">

</details>

<a id="163"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [163](#t163). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_1RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 287, bbchallenge id 95904; Holdout Guide #340 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 93 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `1RE` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `1RE` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `1RE` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `1RE` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `1RE` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `1RE` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
- diagram: 198,205 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_1RE---.png" alt="space-time diagram" height="350">

</details>

<a id="164"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [164](#t164). `1RB0RC_1LC0LD_1RA0LB_1LE0RA_1LB1LF_0LC---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 289, bbchallenge id 95984; Holdout Guide #342 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 6 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): same table, other start: no. 117 is this machine mirrored, started in state D.
- **Note (27 Dec 2026).** Same table as no. [117](#117), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 151,003 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0LD_1RA0LB_1LE0RA_1LB1LF_0LC---.png" alt="space-time diagram" height="350">

</details>

<a id="165"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [165](#t165). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RC---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 292, bbchallenge id 97237; Holdout Guide #346 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 114 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0RC` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RC` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RC` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RC` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RC` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RC` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
- diagram: 198,207 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RC---.png" alt="space-time diagram" height="350">

</details>

<a id="166"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [166](#t166). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 293, bbchallenge id 97302; Holdout Guide #347 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 87 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1RA` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1RA` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1RA` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1RA` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1RA` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of this machine): B1 `0RF` here, `1RF` there, F0 `1RA` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 193,775 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_1RA---.png" alt="space-time diagram" height="350">

</details>

<a id="167"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [167](#t167). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 305, bbchallenge id 99697; Holdout Guide #359 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 116 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0LB` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LB` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LB` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LB` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0LB` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `0LB` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 186,054 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_0LB---.png" alt="space-time diagram" height="350">

</details>

<a id="168"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [168](#t168). `1RB0RD_0LC0LF_1RD1LB_0RE---_1RA0LC_0LA1LF` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis of the sister machine [no. 187](#187) (12 Dec 2026)** applies here too (same transition table, other start state): nested base-4 odometer of walls between blocks `100` (fractal-geometry-explorer, busy-beaver-explorer [PR #567](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/567), [PR #589](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/589)); the proof method of nos. 120/125/134/137 transfers only at the macro layer, not at the invariant layer (unbounded number of blocks); artificial start tapes of the correct form show that HALT is locally possible after block run-outs (wall merge `11110` → `11`), so a nonhalt proof must exclude these coincidences for the real run. Details and scripts: chapter [187](#187), [`m187/`](m187/).
- Holdout list of 515: position 323, bbchallenge id 106698; Holdout Guide #381 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 29 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 122](#122): same table, other start: no. 122 is this machine, started in state E.
- Sister machine [no. 122](#122) (same table, other start; 29 Dec 2026): its run was followed past the first break of the regular pattern, no halt there; programs in [`m122/`](m122/). The method applies here, the numbers do not.
- diagram: 189,771 steps, tape width 1002 cells

<img src="diagrams/1RB0RD_0LC0LF_1RD1LB_0RE---_1RA0LC_0LA1LF.png" alt="space-time diagram" height="350">

</details>

<a id="169"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [169](#t169). `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 343, bbchallenge id 114051; Holdout Guide #403 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 38 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): same table, other start: no. 123 is this machine mirrored, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LB` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LB` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `1LB` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 158,130 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_1LB---.png" alt="space-time diagram" height="350">

</details>

<a id="170"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [170](#t170). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0LA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 345, bbchallenge id 114464; Holdout Guide #406 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 125 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0LA` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0LA` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0LA` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0LA` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0LA` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0LA` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 181,377 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="171"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [171](#t171). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 347, bbchallenge id 115768; Holdout Guide #408 ("Reported by others", class "Skelet 1-like Class 1").
- Same transition table: group 38 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): same table, other start: no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RE` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RE` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1RE` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 151,357 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1RE---.png" alt="space-time diagram" height="350">

</details>

<a id="172"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [172](#t172). `1RB0LE_1LC0RA_1LD0RC_1LE1LF_1LA0LC_0LA---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 361, bbchallenge id 122192; Holdout Guide #423 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 3 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 2 transitions different (state names of this machine): B0 `1LC` here, `1RE` there, C1 `0RC` here, `0RB` there; apart from that, no. 117 is this machine mirrored, started in state C.
- **Note (27 Dec 2026).** Same table as no. [154](#154), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 266,262 steps, tape width 1002 cells

<img src="diagrams/1RB0LE_1LC0RA_1LD0RC_1LE1LF_1LA0LC_0LA---.png" alt="space-time diagram" height="350">

</details>

<a id="173"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [173](#t173). `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 397, bbchallenge id 132708; Holdout Guide #468 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 113 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0LD` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LD` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LD` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LD` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LD` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LD` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 185,443 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LD---.png" alt="space-time diagram" height="350">

</details>

<a id="174"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [174](#t174). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 401, bbchallenge id 134083; Holdout Guide #474 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 113 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0RE` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RE` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RE` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RE` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RE` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0RE` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
- diagram: 199,077 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="175"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [175](#t175). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RE---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 407, bbchallenge id 136458; Holdout Guide #480 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 114 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0RE` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RE` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RE` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RE` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RE` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `0RE` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 152,863 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_0RE---.png" alt="space-time diagram" height="350">

</details>

<a id="176"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [176](#t176). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0LE1RF_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Next to family F05 (12 Dec 2026):** not a member of the 40-machine family of chapter [186](#186) (one table entry differs from the core), but the same mechanism. Compared with no. [167](#167) (F05, same state names): E0 is `0LE` here, `0RA` there; E walks left over the 0s, enters F by `1RF` and F0 = `0RA` does what E0 does in the family, so F is entered in every sweep (833,395,133 times in 10^10 steps, never reading a 1) instead of rarely. fractal-geometry-explorer, busy-beaver-explorer, [folder `holdouts/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0LE1RF_0RA---`](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0LE1RF_0RA---): a **base-5 counter of drifting walls**: runs of `1000` separated by walls cycling `1001 → 1001100 → 100110 → 10011 → 10010`, carry from `10011` into the next wall; walls drift right and merge when a gap is used up; Lean theorems for sweep and carry; no halt in 10^10 steps (19 overflows, 13 mergers). For 8,330,405 of its first 10^7 steps it has the tape and head of a configuration of no. [123](#123) (F05), in the same order at another pace. A single merger is harmless when the neighbouring gaps are not small (symbolic merger table), but two mergers close together can halt (2 of 400 random wall tapes); open, the same drift question as the family.
- Holdout list of 515: position 429, bbchallenge id 144992; Holdout Guide #505 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 82 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 2 transitions different (state names of this machine): E0 `0LE` here, `0RA` there, E1 `1RF` here, `0RF` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 123](#123): 2 transitions different (state names of this machine): E0 `0LE` here, `0RA` there, F0 `0RA` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 239,257 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0LE1RF_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="177"></a>
## 🟩 [177](#t177). `1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC` (for later analysis)

<details><summary>show / hide</summary>

- **busycoq PR [#158](https://github.com/ccz181078/busycoq/pull/158) (17 Dec 2026, ddwalias): nonhalting proof for nos. 115 and 177, merged 18 Dec 2026.** ddwalias proved both machines ("fractal type 7"); ccz181078 merged the two proofs into one file, [`verify/FT7Pair.v`](https://github.com/ccz181078/busycoq/blob/BB6/verify/FT7Pair.v) (commit 8263e43: both blank starts reach the same call system; a common finite scanner with paired excursions, pending calls interpreted on configurations, one reset invariant; the cache of returns is computed, not stored).
- **Analysis (12 Dec 2026), scripts and summary in [`m177/`](m177/).**
  - *External work:* fractal-geometry-explorer, busy-beaver-explorer, [folder `holdouts/1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC`](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC) (last change PR #903, 11 Dec 2026); nothing in busycoq. The tape is a row of **units** `(10)^x 00 (10)^y 110 0 1^w 0`. A unit with blank cells to its left runs a phase: each cycle moves one pair out of y, three pairs into x and two 1s into w and uses six blank cells; when y = 0 it **turns**: x becomes a wall of 1s and the w-block becomes the gap of the next unit, which runs its own phase (nested levels); when the gap is used up, the wall comes back as a new unit with y = old x. Main phases at the left end: y = 4, 14, 46, 142, 430, ..., y → 3y+4, **except from main phase 17 to 18** (the unit of level 1 went on 200,334,327 times against the wall of level 0 with a slower cycle), so the recursion is not a law. Lean (kernel): cycle, phase at any depth, turn, return, and a table of **134 meeting rules** (one per kind of left turn), each for all sizes and any tape around; every left turn up to 5.1·10^36 steps is an instance of a rule, but the table is not known to be complete (new rules appeared at 1.3·10^14, 1.2·10^18 and 8.1·10^32 steps). Exact run-length simulator: **no halt to 5.1·10^36 steps** (37 main phases). n-gram closure attempts reach spurious halting frames or do not close.
  - *Halting:* F0 is the only missing transition; F is entered only from E1, E only from D0. A halt needs a left sweep (C keeps a cell, D turns a 1 into 0, alternately) that finds `0 1 0` just left of a cell C passed, e.g. arriving in C on the right end of `(10)^2 1^m` with m odd (m even passes): a question of parities at the joints of the units.
  - *Own check* (`m177/phases.c`, plain simulation to 2·10^10 steps): no halt; main phases at steps 173, 1,225, 5,625, 42,717, 372,173, 3,254,457, 29,227,657, 261,912,685, 2,345,451,753 with y = 4, 14, 46, ..., 34,990, as in the explorer; each main phase takes about 9 times as long as the one before.
  - *Method of nos. 120/125/134/137:* macro layer present (134 proved rules); invariant layer does not fit directly: the number of levels is unbounded, the rule table is not known to be closed, and the main-phase recursion has exceptions.
    - *Turn rule T (12 Dec 2026):* `0^4 E> 00 (10)^n 100100 1^w 0 -> 1^(2n+7) 00 11 0^(w+1) A> 0` in 6n+w+34 steps, for all n, w and any surroundings: the turn of a unit whose y has run out ((10)^n becomes a wall, the block 1^w is erased and becomes the gap of the next unit; a composition of shift rules). All 87 occurrences up to 2·10^10 steps follow it. Zooms of the first 9 turns of the main unit: [`m177/sections/`](m177/sections/).
    - *Recursive view (13 Dec 2026):* the run alternates between f1 (main unit at the left end: `S(y,w,R) → E(3y+1, w+2y, R)` in exactly 14y²+24y steps, proved) and f2 (turn, deeper levels, return). Theorem: if f2 always ends again in the form S without halting, the machine never halts. Details: [`m177/README.md`](m177/README.md).
- *Sister no. [115](#115)* (same table mirrored, started in B) is a different run (no common configuration in 10^7 steps) and its own halting question.
- Holdout list of 515: position 456, bbchallenge id 154944; Holdout Guide #535 ("Little known", class "Chaotic Fractal Type 1").
- Same transition table: group 2 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 115](#115): same table, other start: no. 115 is this machine mirrored, started in state B.
- diagram: 172,251 steps, tape width 1002 cells

<img src="diagrams/1RB0RA_1LC1RA_0LD1LD_0LE0LC_1LA0LF_---1LC.png" alt="space-time diagram" height="350">

</details>

<a id="178"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [178](#t178). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 461, bbchallenge id 156951; Holdout Guide #541 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 23 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1LB` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1LB` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 123](#123): 1 transition different (state names of this machine): D1 `0LF` here, `1LF` there; apart from that, no. 123 is this machine mirrored, started in state F.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1LB` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1LB` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1LB` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 156,422 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_1LB---.png" alt="space-time diagram" height="350">

</details>

<a id="179"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [179](#t179). `1RB0RD_1LC0RA_1LA0LB_1RE0LC_1LD1RF_0RB---` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 465, bbchallenge id 157647; Holdout Guide #545 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 24 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): E0 `1LD` here, `1RA` there; apart from that, no. 117 is this machine, started in state D.
- **Note (27 Dec 2026).** Same table as no. [132](#132), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 224,526 steps, tape width 1002 cells

<img src="diagrams/1RB0RD_1LC0RA_1LA0LB_1RE0LC_1LD1RF_0RB---.png" alt="space-time diagram" height="350">

</details>

<a id="180"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [180](#t180). `1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LB---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 470, bbchallenge id 159639; Holdout Guide #550 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 114 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0LB` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LB` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LB` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LB` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LB` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 2 transitions different (state names of this machine): D1 `1LF` here, `0LF` there, F0 `0LB` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
- diagram: 156,908 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE1LF_1LA0LB_0LB---.png" alt="space-time diagram" height="350">

</details>

<a id="181"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [181](#t181). `1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 482, bbchallenge id 164766; Holdout Guide #563 ("Some structure seen", class "Skelet 1-like Class 1").
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 121](#121): 1 transition different (state names of this machine): B1 `1RF` here, `0RF` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `1LD` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 127](#127): 1 transition different (state names of this machine): B1 `1RF` here, `0RF` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 119](#119): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1LD` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 126](#126): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1LD` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 128](#128): 2 transitions different (state names of this machine): B1 `1RF` here, `0RF` there, F0 `1LD` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
- diagram: 139,411 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC1RF_1RD0RE_1LE0RA_0LA0LE_1LD---.png" alt="space-time diagram" height="350">

</details>

<a id="182"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [182](#t182). `1RB1LC_1LA0RE_0LD---_1RE0LF_1RF0RD_1LD0LB` (for later analysis)

<details><summary>show / hide</summary>

- Holdout list of 515: position 487, bbchallenge id 166700; Holdout Guide #570 ("Some structure seen", class "Chaotic Bell Class 3").
- Same transition table: group 24 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 117](#117): 1 transition different (state names of this machine): A0 `1RB` here, `1LF` there; apart from that, no. 117 is this machine mirrored, started in state B.
- **Note (27 Dec 2026).** Same table as no. [132](#132), other start state. That table was analysed there and in [`m117/README.md`](m117/README.md): open, very probably non-halting, a long simulation makes no sense. This machine was not analysed separately.
- diagram: 284,958 steps, tape width 1002 cells

<img src="diagrams/1RB1LC_1LA0RE_0LD---_1RE0LF_1RF0RD_1LD0LB.png" alt="space-time diagram" height="350">

</details>

<a id="183"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [183](#t183). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 491, bbchallenge id 168729; Holdout Guide #575 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 125 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 123](#123): 1 transition different (state names of this machine): F0 `0LD` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
  - [no. 119](#119): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0LD` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0LD` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0LD` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0LD` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 2 transitions different (state names of this machine): E1 `1RF` here, `0RF` there, F0 `0LD` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
- diagram: 202,578 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA1RF_0LD---.png" alt="space-time diagram" height="350">

</details>

<a id="184"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [184](#t184). `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RA---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 495, bbchallenge id 170624; Holdout Guide #580 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 116 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0RA` here, `0LE` there; apart from that, no. 119 is this machine mirrored, started in state C.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0RA` here, `1RA` there; apart from that, no. 121 is this machine, started in state A.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0RA` here, `0LC` there; apart from that, no. 126 is this machine, started in state A.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0RA` here, `1RA` there; apart from that, no. 127 is this machine mirrored, started in state C.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0RA` here, `0RB` there; apart from that, no. 128 is this machine, started in state A.
  - [no. 123](#123): 2 transitions different (state names of this machine): D1 `0LF` here, `1LF` there, F0 `0RA` here, `1LB` there; apart from that, no. 123 is this machine mirrored, started in state F.
- diagram: 156,094 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RA---.png" alt="space-time diagram" height="350">

</details>

<a id="185"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [185](#t185). `1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RD---` (for later analysis)

<details><summary>show / hide</summary>

- **Family F05 (12 Dec 2026):** one of 40 holdouts with the same five-state core (a nested block counter in base 5, see fractal-geometry-explorer, busy-beaver-explorer); they differ only in D1, F0 and the start state, and all 40 are candidates here. Analysis, external results (Lean visit rule for every depth, proved harmless F-event, exact block-list runs to 10^200 steps without a halt) and the list of all 40: chapter [186](#186), [`m186/`](m186/).
- Holdout list of 515: position 496, bbchallenge id 172498; Holdout Guide #582 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 87 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `1RD` here, `0RA` there; apart from that, no. 119 is this machine, started in state D.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `1RD` here, `1LB` there; apart from that, no. 121 is this machine mirrored, started in state B.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `1RD` here, `0RD` there; apart from that, no. 126 is this machine mirrored, started in state B.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `1RD` here, `1LB` there; apart from that, no. 127 is this machine, started in state D.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `1RD` here, `0LC` there; apart from that, no. 128 is this machine mirrored, started in state B.
  - [no. 123](#123): 2 transitions different (state names of this machine): E1 `0RF` here, `1RF` there, F0 `1RD` here, `1RC` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 183,716 steps, tape width 1002 cells

<img src="diagrams/1RB0RC_1LC0RD_0LD0LC_1RE0LA_0RA0RF_1RD---.png" alt="space-time diagram" height="350">

</details>

<a id="186"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [186](#t186). `1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis (12 Dec 2026), scripts and summary in [`m186/`](m186/).**
  - *External work:* fractal-geometry-explorer, busy-beaver-explorer, [folder `holdouts/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---`](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---) (last change PR #903, 11 Dec 2026): no. 186 is the mirror image of `1RB0LC_0RC0RB_1LD0RE_0LE0LF_1LA0LB_0RA---` (= no. [184](#184)), renamed, started in its state C. In that frame the tape is a list of blocks `(10)^b` separated by single 1s, a **nested block counter in base 5**: a clean visit to [b1, ..., bk] makes five visits to the rest and gives (b1−5, b2−18, b3−90, ..., bk + 12·5^(k−2)). Proved in Lean for every depth (`go_spec`, `go_closed`), also births `[2k+4] → [2k+2, 8]`, and `visit_conserves` (the residue of block i mod 18·5^(i−2) and the drift b(i+1) − 5·b(i) are kept by clean visits).
  - *Halting:* F is entered only by B1 = 0RF. All F-events seen are of one kind (an unclean visit exits in C onto a phase-1 tail), and Lean `fevent_reads_zero` proves that this kind always reads 0. A halt needs another kind of entry; from random block lists the machine does halt (about 1 in 150 F-entries). Exact block-list map: **no halt to 1.0·10^200 steps**, 505 left-end events, 278 F-events, all reading 0, 143 blocks; smallest drift after 10^100 steps 521,954 (halting would need a drift near 0 when its block runs out). Open: an invariant on the reachable block lists.
  - *Start twin of no. [184](#184):* same table started in A and in C; from the 4th left-end event on the start-C run has its first block 16 longer and is 80 steps slower per round (Lean `halt_together`, conditional; block lists agree to 10^600 steps).
  - *Family F05:* 40 holdouts share the five-state core and differ only in D1, F0 and the start state; **all 40 are candidates here**: [119](#119), [121](#121), [123](#123), [126](#126), [127](#127), [128](#128), [131](#131), [133](#133), [135](#135), [139](#139), [143](#143), [145](#145), [146](#146), [147](#147), [149](#149), [150](#150), [151](#151), [153](#153), [155](#155), [159](#159), [160](#160), [161](#161), [162](#162), [163](#163), [165](#165), [166](#166), [167](#167), [169](#169), [170](#170), [171](#171), [173](#173), [174](#174), [175](#175), [178](#178), [180](#180), [181](#181), [183](#183), [184](#184), [185](#185), 186. Siblings with other F0 values that are not holdouts are proved in busycoq (`Indv7.v`, decider `hlin`).
  - *Own checks:* plain simulation to 3·10^10 steps (`m186/fevents.c`): no halt, 11 F-events, all reading 0, at exactly the explorer's steps; no. 184 from A and from C confirms the conjugacy and the +80 steps per round. The Holdout Guide remark "stops firing after about 1e8 steps" is about rarity: F is still entered at 2·10^10 steps.
  - *Method of nos. 120/125/134/137:* macro layer present and proved; the invariant layer does not fit directly (unbounded number of blocks); the conserved residues and drifts per depth are the natural candidate for an invariant.
- Holdout list of 515: position 498, bbchallenge id 173562; Holdout Guide #586 ("Some structure seen", class "Skelet 1-like Class 1").
- Same transition table: group 116 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 119](#119): 1 transition different (state names of this machine): F0 `0LD` here, `0RC` there; apart from that, no. 119 is this machine, started in state A.
  - [no. 121](#121): 1 transition different (state names of this machine): F0 `0LD` here, `1LD` there; apart from that, no. 121 is this machine mirrored, started in state D.
  - [no. 126](#126): 1 transition different (state names of this machine): F0 `0LD` here, `0RA` there; apart from that, no. 126 is this machine mirrored, started in state D.
  - [no. 127](#127): 1 transition different (state names of this machine): F0 `0LD` here, `1LD` there; apart from that, no. 127 is this machine, started in state A.
  - [no. 128](#128): 1 transition different (state names of this machine): F0 `0LD` here, `0LE` there; apart from that, no. 128 is this machine mirrored, started in state D.
  - [no. 123](#123): 2 transitions different (state names of this machine): B1 `0RF` here, `1RF` there, F0 `0LD` here, `1RE` there; apart from that, no. 123 is this machine, started in state F.
- diagram: 139,173 steps, tape width 1002 cells

<img src="diagrams/1RB0LC_0RC0RF_1RD0RE_1LE0RA_0LA0LE_0LD---.png" alt="space-time diagram" height="350">

</details>

<a id="187"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [187](#t187). `1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis (12 Dec 2026), scripts in [`m187/`](m187/).**
  - *External work:* fractal-geometry-explorer, busy-beaver-explorer [PR #567](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/567) and [PR #589](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/pull/589) (folder `holdouts/1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF`): a **nested counter**. At each return of the head to the right end the tape is `L a^n1 w1 a^n2 ... wk a^n(k+1) 1 D>1 0` with `a = 100`; the walls are the digits of a **base-4 odometer** (`1010` = 0, `0` = 1, `1110` = 2, `1` = 3, carry), counted up by one per trip; the left end `10` is one more binary digit. Between two visits of the left end the blocks change by −4, −12, −48, …, +12·4^(k−1) (the last block grows, a new wall appears every second visit). When a block empties, its two walls merge into `(1010)^r` (a digit again); when the first block empties, it folds into the left end. Lean: 24 theorems for the digit changes, carries, merged walls, the left end and the new wall (every block length, exact step counts); not in Lean: the left-end sweep and the induction over carry chains. An exact macro reached **6.4·10¹⁵²⁰ steps without HALT** (8,776 left-end visits, 1,261 walls; first-block run-outs at visits 22, 35, 37, 437, 445 and 8,516). HALT needs B reading 1, i.e. `A>0 1` or `D>1 1`; open. Same table as nos. [122](#122) and [168](#168) (the explorer decoded 168 as the same odometer).
  - *Method of nos. 120, 125, 134, 137 (busycoq PRs #146, #148, #150, #151, Rocq, about 13,700 lines each):* compressed tape tokens, macro lemmas for every length (odometer cycle, drains, fast rolls), symbolic values with lower bounds and residues ({2,3,5}-adic, Carmichael λ), and an invariant on a **fixed number of tiers** (InvM5: five huge values with t(i+1) ≥ 3^(101+i)·t(i)); a finite list of symbolic super-cycle runs shows that the invariant comes back forever, an entry run reaches it from blank tape. **Transfer to 187:** the macro layer fits (the explorer's Lean odometer lemmas are the counterpart; missing: left-end sweep, carry-chain induction). The invariant layer does not fit directly: the number of blocks and walls grows without bound, interior blocks and the first block run out, and walls merge. A proof would need an invariant on the whole block list plus a complete description of all run-outs.
  - *Own checks:* (1) in the real run (3·10⁸ steps) the length n of a block between two given walls is restricted mod 12: for every pair of wall shapes only 2–6 of the 12 residues occur ([`residues_mod12.txt`](m187/residues_mod12.txt)); (2) in artificial start tapes of the correct form (left end `10`, blocks `100`, walls as above, head as at a right-end return) some interior run-outs end in **HALT**, e.g. a block of 42 words between walls `1` and `1` drains to 1–2 words, the walls merge via `11110` → `11` and the machine halts after 142,170 steps; 17 of 146 starts that respect the mod-12 residues halted ([`drain.py`](m187/drain.py)). The same transient shapes `11110`, `11` also occur in the blank-tape run and in other surroundings **without** HALT, so a halt needs a coincidence with the surroundings, not just a local shape; whether the artificial halting tapes are reachable is not known. So halting is locally possible, which fits the label "looks like a lottery", and a non-halting proof would have to exclude these constellations for the blank-tape run.
- Holdout list of 515: position 502, bbchallenge id 174393; Holdout Guide #590 ("Looks like a lottery", class "Skelet 1-like Class 1").
- Same transition table: group 29 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (transition tables compared after renaming the states, mirroring allowed, any start state; at most 2 transitions different):
  - [no. 122](#122): same table, other start: no. 122 is this machine, started in state C.
- Sister machine [no. 122](#122) (same table, other start; 29 Dec 2026): its run was followed past the first break of the regular pattern, no halt there; programs in [`m122/`](m122/). The method applies here, the numbers do not.
- diagram: 193,464 steps, tape width 1002 cells

<img src="diagrams/1RB1LE_0RC---_1RD0LA_1RE0RB_0LA0LF_0LD1LF.png" alt="space-time diagram" height="350">

</details>

<a id="188"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [188](#t188). `1RB1RF_1LC1LF_---1LD_1LE0RA_1RE1LB_1RD0LD` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis (22 Dec 2026), scripts and summary in [`m188/`](m188/).**
  - *External work:* [google-deepmind/cryptids](https://github.com/google-deepmind/cryptids/blob/main/BusyBeaver/BB6/Accelerations/OdometerReduction/M_1RB1RF_1LC1LF_HHH1LD_1LE0RA_1RE1LB_1RD0LD.lean): reduction to a map on two stacks of numbers (number s = block `1^(s+1) 0`), proved in Lean. The only halting case is `EL(4k, [], d, R)`: the left stack is a single number divisible by 4. In busycoq (`Eqv_v3.v`, TM213) it is equivalent to `1RB1RF_1LC1LF_---1LD_1LE0RA_1LF1LB_1RD0LD`. DeepMind's frontier file puts id 41716 into the same class.
  - *Shape:* almost all numbers are 1 (tape `(110)^n`); long runs are separated by single numbers, mostly 2 and 5. The right part is frozen for long times, as in no. [177](#177).
  - *Accelerated run:* no halt up to a tape length of 1.7·10^307 cells; the left stack was used up 1,418 times.
  - *HALT condition (statistics on 37,970 random visits, not a proof):* a halt needs an exact coincidence. When the left run `1^n 0` has come down to n = 1 or 2, the right run that is being consumed must end at the same moment. Then about half of the visits halt (388 of 796); without the coincidence none did (0 of 35,920). In the real run it did not occur at 435 critical moments.
  - *Verdict (heuristic):* probviously non-halting; the hazard per visit is about 1/n or less and n grows geometrically.
  - *Compared with no. 177:* the proof there needs only inequalities, because every remainder is harmless. Here the remainder 0 is dangerous, so that proof does not carry over directly.
- Holdout list of 515: position 86, bbchallenge id 25899; Holdout Guide #101 ("Looks like a lottery", class "Quadratic Mess").
- Same transition table: no other machine of the list of 515.
- diagram: 458,381 steps, tape width 1001 cells

<img src="diagrams/1RB1RF_1LC1LF_---1LD_1LE0RA_1RE1LB_1RD0LD.png" alt="space-time diagram" height="350">

- longer run and zoom into the pause between two large bells:

<img src="m188/overview188.png" alt="overview and zoom" height="350">

</details>

<a id="189"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [189](#t189). `1RB0LC_1RC1RA_1RD0RF_0LE---_1LA1LE_0RA1LD` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis (1 Jan 2027), programs and details in [`g3/odd/`](g3/odd/).**
  - *Same table as id 56722 and no. [190](#190), other start state.* Id 56722 `1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE` never halts (busycoq, `verify/OddReturns.v`, merged 31 Dec 2026). This machine is the same table, mirrored, started in B.
  - *The proof does not carry over directly.* Its rules hold for every start state, but it also needs that the run reaches a certain growing repeating pattern. Id 56722 reaches it between rounds 111,000 and 138,000; this machine has not reached it in 1,212,193 rounds (a round: from left end to left end).
  - *A second state.* The front of the tape repeats with period 240 rounds, but only over about 70 to 160 numbers, and this part does not grow; behind it the tape is irregular. Of 63 random small start words of this table 38 reached the pattern of the proof, 15 were in the second state at the end, 10 in neither; no run was seen to change from the second state to the pattern.
  - *Possible way to a proof:* no start halted or met a case without a rule. A pass seems to fail only if the helper form `110` stands at a bad place; a proof that this never happens would settle this machine and no. [190](#190) without any period. A first automatic try did not close.
- Holdout list of 515: position 372, bbchallenge id 126068; Holdout Guide #439 ("Some structure seen", class "Unknown").
- Same transition table: group 83 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (one transition different after renaming, mirroring allowed, any start state; none is a candidate): ids 36364, 50436, 63327, 83242, 99431, 117546, 123029, 123915.
- diagram: 414,210 steps, tape width 1001 cells

<img src="diagrams/1RB0LC_1RC1RA_1RD0RF_0LE---_1LA1LE_0RA1LD.png" alt="space-time diagram" height="350">

</details>

<a id="190"></a>
## <img src="diagrams/mark_red.png" width="14" height="14" alt="red"> [190](#t190). `1RB1RE_1RC0RF_0LD---_1LE1LD_1RA0LB_0RE1LC` (for later analysis)

<details><summary>show / hide</summary>

- **Analysis (1 Jan 2027), programs and details in [`g3/odd/`](g3/odd/).**
  - *Same table as id 56722 and no. [189](#189), other start state.* Id 56722 `1RB1RA_1LC0RD_1LD1LB_1LE0LF_0RA---_0LB1RE` never halts (busycoq, `verify/OddReturns.v`, merged 31 Dec 2026). This machine is the same table, mirrored, started in C.
  - *The proof does not carry over directly.* Its rules hold for every start state, but it also needs that the run reaches a certain growing repeating pattern. Id 56722 reaches it between rounds 111,000 and 138,000; this machine has not reached it in 101,822 rounds (a round: from left end to left end).
  - *A second state.* The front of the tape repeats with period 240 rounds, but only over about 70 to 160 numbers, and this part does not grow; behind it the tape is irregular. Of 63 random small start words of this table 38 reached the pattern of the proof, 15 were in the second state at the end, 10 in neither; no run was seen to change from the second state to the pattern.
  - *Possible way to a proof:* no start halted or met a case without a rule. A pass seems to fail only if the helper form `110` stands at a bad place; a proof that this never happens would settle this machine and no. [189](#189) without any period. A first automatic try did not close.
- Holdout list of 515: position 466, bbchallenge id 157718; Holdout Guide #546 ("Some structure seen", class "Unknown").
- Same transition table: group 83 in the [table of groups](#same-transition-table-the-12-tm-rules-among-the-607-holdouts-13-nov-2026).
- **Similar machines** (one transition different after renaming, mirroring allowed, any start state; none is a candidate): ids 36364, 50436, 63327, 83242, 99431, 117546, 123029, 123915.
- diagram: 446,581 steps, tape width 1001 cells

<img src="diagrams/1RB1RE_1RC0RF_0LD---_1LE1LD_1RA0LB_0RE1LC.png" alt="space-time diagram" height="350">

</details>

<a id="191"></a>
## [191](#t191). `1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE` (predicted to halt)

<details><summary>show / hide</summary>

- **Analysis (31 Dec 2026), programs and details in [`m161169/`](m161169/). Status: predicted to halt after about 6·10^54 steps, not decided.**
  - *Shape:* not a Bell machine. The head sweeps back and forth over two growing blocks; the tape width grows like the cube root of the number of steps.
  - *External work:* busy-beaver-explorer, [folder](https://github.com/fractal-geometry-explorer/busy-beaver-explorer/tree/main/holdouts/1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE) (26 to 28 Dec 2026): the closed form of a pass (Lean), the restarts, the prediction of the halt, and a Lean theorem that the machine halts if the run reaches the predicted restart.
  - *The map.* After each pass the tape is `(10)^x 0^y`. With N = x + y/2 − 2, q = y/2 and p = N − q − 2 = 2^j·u (u odd):
    - j ≤ q + 1: T = u + q + 2 − j = 2^r·w (w odd), and the next pair is (N + 2 + r, (w + 5)/2);
    - j > q + 1: a **restart**. The run leaves a wall and starts again behind it as if from blank tape, with a buffer of zeros that shrinks by 3 per pass.
  - *Only the buffer of a restart decides:* 0 mod 3: the run goes on; 2 mod 3: **HALT**; 1 mod 3: a new wall with a new buffer, decided again in the same way.
  - *Restarts on the run:*

    | N | q | buffer | mod 3 | what happens |
    |---|---|---|---|---|
    | 2,497,093 | 3 | 156,069 | 0 | goes on |
    | 164,917,633,293,320 | 6 | 1,288,419,010,105 | 1 | new buffer 164,273,423,788,269 ≡ 0, goes on |
    | 2,270,368,501,379,637,189 | 3 | 141,898,031,336,227,325 | 2 | **halt predicted** |

  - *Why the run can be predicted that far:* if p is odd, the next pair depends on N alone, so runs from different starts fall together. It is enough to start a little before a restart.
  - *Own checks:*
    - the map agrees with the plain machine in 157 passes;
    - small restarts on the plain machine: buffer 2 mod 3 halted in 82 of 82 cases, buffer 0 mod 3 went on as described in 63 of 63 (25 cases without a result); buffer 1 mod 3: 14 halt, 16 go on;
    - complete list of the restarts up to N0 = 1.66·10^14: 14 restarts ([list](m161169/restarts_to_1.66e14.txt)), and only the two known ones lie on the run;
    - every run that enters the window before the predicted restart (3,000, 100,000 and 1,000,000 before it) meets it.
  - *What is missing:* the complete list of the restarts between 1.66·10^14 and 2.27·10^18. An unknown restart on the run could halt earlier or lead past the predicted one. Two points are taken over from the explorer: the rule for the second restart and the Lean theorem for the last one.
  - *Next step:* `restarts161.cpp` searches this range: about 1.8·10^14 nodes, 10 days on 2 threads; it can be stopped and shared. Planned to start after the run of no. [108](#108). The result will be a computation, not a formal proof.
- Holdout list of 515: position 473, bbchallenge id 161169; Holdout Guide #554 ("Looks like a lottery", class "Cubic Mess").
- Similar machines: none in the list of 608 with the same table or with at most 2 transitions different (after renaming, mirroring allowed, any start state).
- diagram: 53,489,290 steps, tape width 1001 cells

<img src="diagrams/1RB1RD_0RC0RD_0LD1LE_1LC0RB_1LF---_1LA0LE.png" alt="space-time diagram" height="350">

</details>
