# Day 5: five gold rings, or: five bells and one ring of 24

**The question.** Five bells hang in a tower. Ring each of them once and you have rung a *row*, starting with `12345`.
There are 5 x 4 x 3 x 2 x 1 = 120 possible rows. Bells are heavy, so from one row to the next a bell can move by at
most one place. That leaves 7 possible *changes* at every step. The old dream of the ringers is the *extent*: all 120
rows, none of them twice, and back to `12345` at the end.

The fairest extents have five equal parts. Take a ring of 24 changes. Play it once, and the bells have swapped roles.
Play it five times, and with luck you have heard all 120 rows and you are home. Every bell has then done exactly the
same job, one after the other. (Only five equal parts can do that for five bells.) **How many such rings are there?**

**The answer.** There are exactly **35,926,889,424** ways to ring all 120 rows on five bells by playing the same 24
changes five times in a row. If it does not matter where in the ring you start, that is **1,496,953,726** different rings
(played backwards counts as another one). Ringers give names to the ones they ring. The
[library](https://methods.cccbr.org.uk/) of the Central Council of Church Bell Ringers holds 112 of them (22 December
2026), from *Orpheus* to *To the Pub*. The other 1,496,953,614 have no name there.

**Who was here before.** Ringers love these rings. One, called *Crambo*, is in a book from Fabian Stedman's time, the 17th
century. Around 1984 John David listed several thousand by hand. In August 2006 Richard Smith let a computer
[list them all](https://lists.ringingworld.co.uk/pipermail/ringing-theory/2006-August/020869.html). He put mirror images,
backward versions and near-twins ("Kent/Oxford variants") into one bag and counted 52,227,975 bags. If no bell may stay in
one place for more than two rows, he found [101](http://ex-parrot.com/~richard/doubles/extents/principles-2-blows.txt).
**What is new here** is the full count, with every ring counted for itself. We found that number nowhere.

**A second new thing.** You do not have to ring all 120 rows. How many ways are there to ring *n* different rows, and how
many of them can go straight home to `12345`? Jonas K. Sønsteby put these counts into the On-Line Encyclopedia of Integer
Sequences in 2019, and Bert Dobbelaere extended them to n = 18:
[A324945](https://oeis.org/A324945) and [A324944](https://oeis.org/A324944). We add eleven numbers:

| rows rung | ways to ring them | ways that also come home |
|---:|---:|---:|
| 18 (known) | 2,486,705,768,206 | 79,715,421,726 |
| **19** | **12,500,104,398,912** | **406,436,091,978** |
| **20** | **62,535,460,933,312** | **2,059,526,455,302** |
| **21** | **311,327,372,361,512** | **10,379,809,487,334** |
| **22** | **1,542,169,742,777,184** | **52,056,880,962,592** |
| **23** | **7,599,857,886,741,762** | **259,733,552,674,802** |
| **24** | | **1,288,300,051,888,736** |

**Still open, as far as we could find out.** The number of *all* extents on five bells, with equal parts or without. Even for
the simpler game with only one swap at a time there is just an
[estimate](https://artwaste.land/strata/a-sextillion-ways-home/) (about 10^21).

**How it was found.**
- *Five parts.* After one part the bells have only changed names. So treat rows that differ by such a renaming as one.
  The map of 120 rows shrinks to 24, and the ring must visit each of the 24 once. That is small enough for a table over
  all half tours.
- *The table of n.* Walk half way, twice. A ringing of 23 rows is two walks of 11 changes that leave the middle row and never
  meet again. We count the pairs that do not meet by peeling off the 119 other rows one at a time.

**How it was checked.**
- The five-part number was computed in three ways: two half tours from the table; a list of all first halves, each
  completed by the table; and a sum with alternating signs over all 8,388,608 sets of places on the small map (Karp's
  method). All agree.
- The same way of gluing finds Richard Smith's 101 rings, one by one, and his count of 3,799 rings with only one swap at a time.
- On four bells the same idea gives 216, 88 and 24 extents with 2, 3 and 4 equal parts. Listing all 10,792 one by one agrees.
- The table programs give all 18 + 18 published numbers, and every new number was computed twice. The ways for 19 to 22 rows
  were computed again with the cut at the middle change instead of the middle row. The ways home for 19 to 21 rows were
  computed again by a plain program that compares all pairs of half walks, and for 22 rows with an uneven cut. The largest
  numbers (23 rows; 23 and 24 rows with the way home) were computed again only by the same program, with the rows peeled off
  in another order.

**Reproduce.** `python3 verify.py` needs about 20 seconds of computing. All its checks pass. With `--deep` it also recounts the
five-part number for one of the six groups, and the ways home for 19 rows, in full. That takes several minutes, and this long
run had not ended yet when these lines were written.
The C++ programs in `src/` (`g++ -O3 -march=native`, some need AVX-512) say at the top how to run them.

**Honest caveats.** These are exact computer counts, not formulas. "New" means: not in the OEIS on 25 December 2026, and
no earlier publication found by searching the web. Richard Smith's list of 2006 must contain what is needed for the five-part
number. But he published another count, and it cannot be compared with ours directly, because it depends on which of two
near-twins is thrown away. "Ways" counts every starting point and both directions separately.
