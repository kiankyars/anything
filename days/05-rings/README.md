# Day 5: five gold rings, or: ringing FIVE bells

**The question.** Five bells hang in a tower. Ring each of them once and you have rung a *row*. The ringers start with
`12345` and then keep changing the order, but bells are heavy, so from one row to the next a bell can move by at most one
place. And no row may ever be rung twice. How many different ways are there to ring *n* rows? And how many of those
ways can go straight back to `12345` afterwards, so that the ringing "comes round"?

There are 5 x 4 x 3 x 2 x 1 = 120 rows, and from every row there are exactly 7 allowed changes. So this is a walk on
a map with 120 towns and 7 roads out of each town, and we count the walks that never visit a town twice.

**What was known.** Jonas K. Sønsteby put both counts into the On-Line Encyclopedia of Integer Sequences in 2019, and
Bert Dobbelaere extended them to n = 18 the same year:
[A324944](https://oeis.org/A324944) (comes round) and [A324945](https://oeis.org/A324945) (does not have to).
On 25 December 2026 both entries still stopped at 18 rows.

**What is new.**

| rows rung | ways to ring them | ways that come round |
|---:|---:|---:|
| 18 (known) | 2,486,705,768,206 | 79,715,421,726 |
| **19** | **12,500,104,398,912** | **406,436,091,978** |
| **20** | **62,535,460,933,312** | **2,059,526,455,302** |
| **21** | **311,327,372,361,512** | **10,379,809,487,334** |
| **22** | **1,542,169,742,777,184** | **52,056,880,962,592** |
| **23** | **7,599,857,886,741,762** | |

**How it was found.** Do not walk all the way: walk half way, twice. Every ringing of 23 rows is two short walks of 11
changes that leave the middle row in two directions and never meet again. There are "only" 140 million walks of 11
changes. The hard part is to count the pairs that never meet without looking at every pair. For that we take the 119
other rows one at a time: pairs that share this row are subtracted, then the row is forgotten, and walks that have
become the same set are merged. The lists melt away quickly. For ringing that comes round, both halves run
from `12345` to the same half-way row.

**How it was checked.**
- The same program gives all 18 + 18 published numbers.
- The counts were computed with different cuts (for example 9 + 11 and 10 + 10 changes, or two halves joined by a
  middle change instead of a middle row) and the answers agree.
- `src/direct.cpp` is a second, plainer program that compares every half with every half and subtracts nothing.
- `verify.py` is a third one, in plain Python. It recomputes the smaller counts and exact pieces of the new ones.
- A loop of 19 rows can be started at any of its 19 rows, so 120 x a(19) / 38 must be a whole number. It is.

**Reproduce.** `python3 verify.py` takes about 20 seconds (`--deep` recomputes a whole new term, a few minutes).
For the big counts: `g++ -O3 -march=native -o engine src/engine.cpp`, then `./engine path 10,11 0 63` and
`./engine loops 9,10,11 0 44` (needs a processor with AVX-512; about a minute).

**Honest caveats.** These numbers are exact computer counts, not a formula. We looked in the OEIS and searched the web
and found no earlier publication, but somebody may have them in a drawer. Real ringers also ask that no bell stays in
one place for too long; like the OEIS entries, we do not ask for that. All 120 lengths up to the full "extent" of 120
rows have a definite answer. The last hundred are still unknown.
