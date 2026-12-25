# Day 5: five gold rings, or: five bells and one ring of 24

**The question.** Five bells hang in a tower. Ring each of them once and you have rung a *row*. The first row is `12345`.
There are 5 x 4 x 3 x 2 x 1 = 120 possible rows. Bells are heavy, so from one row to the next a bell can move by at
most one place. That leaves 7 possible *changes* at every step. The old dream of the ringers is the *extent*: all 120
rows, none of them twice, and back to `12345` at the end.

The fairest extents have five equal parts. Take a ring of 24 changes. Play it once, and the bells have swapped roles.
Play it five times, and with luck you have heard all 120 rows and you are home. Every bell has then done exactly the
same job, one after the other. (Only five equal parts can do that for five bells.) **How many such rings are there?**

**The answer.** There are exactly **35,926,889,424** ways to ring all 120 rows on five bells by playing the same 24
changes five times in a row. If it does not matter where in the ring you start, that is **1,496,953,726** different rings.
(Played backwards, or seen in a mirror, a ring counts as another one.) Ringers give names to the ones they ring. The
[library](https://methods.cccbr.org.uk/) of the Central Council of Church Bell Ringers holds 112 of them (22 December
2026), from *Orpheus* to *To the Pub*. The other 1,496,953,614 have no name there.

**Who was here before.** Ringers love these rings. Two of them, *Orpheus* and *Crambo*, stand row by row in Fabian
Stedman's [*Campanalogia*](https://www.gutenberg.org/ebooks/73423) of 1677. (In the online text of *Crambo* two neighbouring
rows have changed places.) Around 1984 John David
[listed](https://lists.ringingworld.co.uk/pipermail/ringing-theory/2006-August/014090.html) several thousand symmetrical ones
by hand, and guessed that there must be over a million in all. In August 2006 Richard Smith let a computer
[list them all](https://lists.ringingworld.co.uk/pipermail/ringing-theory/2006-August/020869.html). Smith put mirror images,
backward versions and near-twins ("Kent/Oxford variants") into one bag and counted 52,227,975 bags. If no bell may stay in
one place for more than two rows, Smith found [101](http://ex-parrot.com/~richard/doubles/extents/principles-2-blows.txt).
**What is new here** is the full count, with every ring counted for itself. We found that number nowhere.

**A second new thing.** You do not have to ring all 120 rows. How many ways are there to ring *n* different rows, and how
many of them can go straight home to `12345`? Jonas K. Sønsteby put these counts into the On-Line Encyclopedia of Integer
Sequences in 2019, and Bert Dobbelaere extended them to n = 18:
[A324945](https://oeis.org/A324945) and [A324944](https://oeis.org/A324944). On 15 August 2026 the Artificial Wasteland
[published](https://doi.org/10.5281/zenodo.21943901) the numbers up to n = 21. We counted them again without knowing that, and all
six agree. New, as far as we could find out, are the five in bold:

| rows rung | ways to ring them | ways that also come home |
|---:|---:|---:|
| 18 (known) | 2,486,705,768,206 | 79,715,421,726 |
| 19 (August 2026) | 12,500,104,398,912 | 406,436,091,978 |
| 20 (August 2026) | 62,535,460,933,312 | 2,059,526,455,302 |
| 21 (August 2026) | 311,327,372,361,512 | 10,379,809,487,334 |
| **22** | **1,542,169,742,777,184** | **52,056,880,962,592** |
| **23** | **7,599,857,886,741,762** | **259,733,552,674,802** |
| **24** | | **1,288,300,051,888,736** |

**Still open, as far as we could find out.** The number of *all* extents on five bells, with equal parts or without. Even for
the simpler game with only one swap at a time there is just an
[estimate](https://artwaste.land/strata/a-sextillion-ways-home/) (about 10^21). For the full game Philip Saddleton
[guessed](https://lists.ringingworld.co.uk/pipermail/ringing-theory/2004-August/019401.html) something like 10^49 or 10^51 in 2004.

**How it was found.**
- *Five parts.* After one part the bells have only changed names. So treat rows that differ by such a renaming as one.
  The map of 120 rows shrinks to 24 places. The ring must visit each of them once, and must not be home after the first
  part. That is small enough for a table over all half tours. There are six families of renamings. Each ring has 24
  starting points, and 4 of them fall into each family. So every family gives the same number, 5,987,814,904.
- *The table of n.* Walk half way, twice. A ringing of 23 rows is two walks of 11 changes that leave the middle row and never
  meet again. We count the pairs that do not meet by peeling off the 119 other rows one at a time.

**How it was checked.**
- The five-part number was computed in three ways: two half tours from the table; a list of all first halves, each completed by
  the table (both for four families, the other two are their mirror images); and a sum with alternating signs over all
  8,388,608 sets of places on the small map (Karp's method, one family). All agree.
- Then a second program was written without looking at the first ones (`src/second_opinion.cpp`). It works on the 120 real
  rows. It was run for all six families, and each gives the same number.
- The same way of gluing finds Richard Smith's 101 rings, one by one, and Smith's count of 3,799 rings with only one swap at a time.
- On four bells the same idea gives 216, 88 and 24 extents with 2, 3 and 4 equal parts. Listing all 10,792 one by one agrees.
  (Alexander Holroyd's [table](https://www.math.ubc.ca/~holroyd/minimus.html) of about 2004 gives the same numbers.)
- The table programs give all 18 + 18 numbers of the OEIS, and every number for 19 rows or more was computed twice. The ways for 19 to 22 rows
  were computed again with the cut at the middle change instead of the middle row. The ways home were computed again for 19
  rows by `verify.py --deep`, for 20 and 21 rows by a plain program that compares all pairs of half walks, and for 22 rows with
  an uneven cut. The largest numbers (23 rows; 23 and 24 rows with the way home) were computed again by the same program, with
  the rows peeled off in another order.
- A second program for the table was also written separately (`src/second_opinion_walks.cpp`). It agrees with the published
  numbers for 4 to 18 rows. It gives the same numbers for 19, 20, 21 and 23 rows, and for 19 to 22 rows with the way home. For
  23 and 24 rows with the way home it recounted 3 of the 44 kinds of half-way row each, drawn by lot. All agree.

**Reproduce.** `python3 verify.py` needs about 20 seconds of computing. With `--deep` it also recounts the five-part number for
one family, and the ways home for 19 rows, in full. That needs about four minutes. All checks pass in both modes.
The web page of this present also counts the five-part number again, in full, on your phone.
The C++ programs in `src/` (`g++ -O3 -march=native`, some need AVX-512) say at the top how to run them.

**Honest caveats.** These are exact computer counts, not formulas. "New" means: not in the OEIS on 25 December 2026, and
no earlier publication found by searching the web. Richard Smith's list of 2006 must contain what is needed for the five-part
number. But the count published there is another one, and it cannot be compared with ours directly, because it depends on which of two
near-twins is thrown away. "Ways" counts every starting point and both directions separately.
