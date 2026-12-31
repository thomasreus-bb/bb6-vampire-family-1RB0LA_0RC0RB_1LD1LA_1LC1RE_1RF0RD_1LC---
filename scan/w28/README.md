# Does the proof of id 65140 (busycoq PR #176, `W28.v`) carry over to its neighbours? (31 Dec 2026)

Neighbours: 98225, 140108, 152797 (only F0 different), 67116, 70169, 132322 (F0 and one more transition). First case looked at: 152797.
**Result: not in its present form, for none of the six.** This is no statement that they halt or that no proof exists.

**What the proof uses.** 65140 is read as a sequence of *readings* of a binary number of M digits. Every reading reads the run of 0s at the
low end and a few digits more, and M grows by a constant factor per reading (`weight_step`, `len_21`: at least a factor 2 per reading up to a constant).
So the few digits read at reading n were written 100 or more readings earlier, when the number was at least 2^100 / 10 times shorter; the proof
follows them back to that place, finds them near a simple head part and bounds every reading by M / 10^12 (`head_step`).

Own run of the published map (`read.py`):

| reading | 2 | 4 | 6 | 8 | 10 | 12 |
|---|---|---|---|---|---|---|
| M | 48 | 310 | 3,038 | 18,998 | 118,748 | 742,185 |
| digits read | 18 | 116 | 732 | 6,214 | 42,484 | 273,716 |
| of these beyond the run of 0s | 1 | 1 | 1 | 8 | 2 | 1 |

**What the neighbours do.** Their numbers grow by a bounded amount per round on average, not by a factor
(busy-beaver-explorer, 28 Dec 2026, rounds and digits: 98225: 131,000,000 and 664,400,000; 67116: 99,000,000 and 997,000,000;
152797: 5,710,170 and 398,700,000; 70169: 600,000 and 274,000,000; 140108: 200,000,000 and 1,019,000,000; 132322 uses the same queue program as 140108).
The number is a queue: a round eats a few digits at the low end and puts one digit on top. A digit read now was written when the number was
shorter only by a fixed factor, so the gain of 2^100 is missing and the central step of the proof has nothing to stand on.
For 152797 single rounds also read about a sixth of the whole number at once (explorer), so a bound like M / 10^12 is false there.

**What could be used again.** The layer that ties the machine to the numbers (`W28Machine.v`, about 1,500 of 14,600 lines) is close to that of the
neighbours; for them the explorer already has such a layer in Lean. What is missing is a new reason why no round ever eats the whole queue.

`fam.cpp` is an own accelerated run of the family (two counters around the head, runs of counts jumped, the rest cell by cell);
`fam2.cpp` also measures how far to the right single rounds reach. Its small rounds are not those of the explorer.
