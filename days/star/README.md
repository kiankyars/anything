# The Star on the tree: how many magic stars have sixteen points?

## The question

Draw a star with `n` points by joining every point to the next but one. The `n` lines make `n` tips and `n` inner
crossings, so `2n` places in all, and every line carries exactly 4 of them. Now write the numbers 1, 2, ..., 2n into the
places, each once, so that **every line has the same sum**. That sum can only be `4n + 2`, because every number sits on
exactly two lines. Such a filling is called a *normal magic star of type {n/2}*. For the six-pointed star the sum is 26.
Here is one; follow its six lines:

                    1
              8   6   9   3
                12     11
              7   4  10   5
                    2

How many different ones are there? Two fillings count as the same if you can turn or flip one star into the other.

## What was known

There is no magic pentagram. There are 80 magic stars with 6 points, 72 with 7, 112 with 8. The list was known up to 15 points:
`0, 80, 72, 112, 3014, 10882, 53528, 396930, 2434692, 15278390, 120425006`.

It is [A200720](https://oeis.org/A200720) in the On-Line Encyclopedia of Integer Sequences, added by William Rex Marshall
in 2011 with the keyword "more" (more terms wanted). Martin Gardner wrote about the small ones in *Mathematical Carnival*.
Harvey Heinz [collected and counted](http://recmath.org/Magic%20Squares/magicstar.htm) many kinds of magic stars, and
[Andrew Howroyd](http://recmath.org/Magic%20Squares/howroyd.htm) counted up to 13 points in 2005. Single magic stars with 16, 17 and
many more points [exist since 2001](http://recmath.org/Magic%20Squares/bigstars.htm), when Simon Whitechapel found the first ones.

## What is new

* **A 16-pointed star has exactly 956,536,024 different magic fillings** (numbers 1 to 32, every line adds up to 66).
  This is the next number in the list above. Drawing them all, one every second, day and night, would take a little over
  thirty years. (If turned and flipped copies count as well, there are 32 times as many: 30,609,152,768.)
* **A 17-pointed star has exactly 7,862,579,934** (numbers 1 to 34, every line adds up to 70).
* **A twin for free.** Join every tip to the sixth next one instead, {16/6}, and put the numbers on the tips and on the 16
  crossings next to them. Some star types can be turned into each other like this, line by line:
  [Jon Wharf](http://recmath.org/Magic%20Squares/wharf.htm) listed such pairs in 2003, Howroyd gave a rule and all pairs up to
  20 points in 2005. So this much spikier star has exactly 956,536,024 fillings as well, and {17/6} has as many as {17/2}.
* **The calm ones.** 16 is the smallest number of points for which the tips can hold just the middle numbers (here 9 to 24).
  Exactly **608** of the 16-pointed stars do that. Their inner ring then goes small, large, small, large, ...
  For 6, 8, ..., 14 points a complete search (`src/calm.cpp`) finds none. (For 6, 10 and 14 an observation of Jon Wharf from 2003 is
  enough: every other tip must add up to half of the total of the tips, and that total is odd.) For an odd number of points it can never work: an
  odd ring cannot alternate, so two small or two large numbers become neighbours, and their line is too light or too heavy.

## How it was found

Filling the star line by line means walking through trillions of half-finished stars. Instead the star is cut.

* Look at the most extreme number that sits on a tip (1 or 2n if possible, otherwise 2 or 2n-1, ...). Call that tip the
  start, and pick the tip opposite to it (one of the two, if n is odd). Leave out the line that jumps over each of these
  two tips. What remains is two separate halves which share nothing but the two chosen tips.
* List all ways to fill one half, and all ways to fill the other. For each, note only *which* numbers were used.
* Two halves make a magic star exactly when they use complementary sets of numbers and one more sum is right.
  (The very last line is then right for free, because the total of all numbers is known.)
* So the job is: find matching entries in two very long lists. For 16 points the lists have about 25 billion entries together.

Swapping every `x` for `2n+1-x` turns a magic star into another magic star. That saves another factor of nearly two.
It also shows why every number in the list is even, as Harvey Heinz [wrote](http://recmath.org/Magic%20Squares/magicstar_def.htm)
long ago: the stars come in pairs. For that, no star may be its own swap. (If one were,
the swap would be a turn or flip that moves every place and, done twice, changes nothing. Every flip keeps some place fixed,
so only the half turn is left. But then `n/2` neighbouring lines would have an odd sum, not `(n/2)(4n+2)`, which is even.)

## How it was checked

* `src/brute.cpp` (plain search, no tricks) gives the known values up to n = 12, `src/mitm.cpp` all known values from n = 6
  to 15, and `src/quad.cpp` those from n = 10 to 15.
* The count for n = 16 was done twice, with two different programs that match the halves in different ways and look for the
  "most extreme tip" in a different order (1, 2, 3, 4, ... against 2, 1, 4, 3, ...). The single steps give different
  numbers, as they should. After every second step the two counts must agree, and they do, to the last digit.
* As a check from outside, a third program, `src/recount.cpp`, was written separately (same cut, own code) and repeated the
  whole count for n = 16. All 207 partial counts of the first run came out the same, and so did the total.
* The count for n = 17 was done three times: twice with `quad.cpp`, in these two orders, and then once more in full with
  `recount.cpp`. An odd star has two tips opposite the start, and the last count cuts at the other one. So its 225 partial
  counts are other numbers, but each of the nine stages must give the same sum. All nine do, to the last digit. (Cut at the
  same tip, `recount.cpp` also got the same number for all 64 partial counts that we compared one by one.)
* `src/mc.cpp` estimates the counts from random samples: 956 &plusmn; 5 million for n = 16, 7,829 &plusmn; 52 million for n = 17.
* `verify.py` recounts n = 5 to 11, the 608 calm stars and four small pieces of the big runs (the largest holds 19,311 stars)
  in plain Python, adds up all partial counts, and checks twins, examples and puzzles. The full counts need `src/`.

## How to reproduce

    python3 verify.py                                        # about a minute
    g++ -O3 -march=native -std=c++17 -o mitm src/mitm.cpp    # needs a processor with AVX-512; same for quad and recount
    ./mitm 16 7 0 0 -1 0                                     # n = 16, a few minutes on a free core
    ./quad 16 2,1,4,3,6,5,8,7,9 0 -1 0 5 22                  # n = 16 again, other program, other order
    ./recount 16 0                                           # n = 16, third program
    ./quad 17 - 0 -1 1 5 23                                  # n = 17, about fifteen minutes; second order as above
    ./recount 17 0                                           # n = 17, other program, other cut; about an hour on one core

`data.json` holds the counts, six example stars for each n from 6 to 18, some of the 608, some twins, all partial counts, and
26 small puzzles (a few numbers given, exactly one way to finish). `P[i]` are the tips, `Q[i]` the inner points, and line `i`
is `P[i], P[i+2], Q[i], Q[i+1]` (indices go around).

## Honest caveats

* This is a computer count, not a formula. Its certainty rests on the independent recounts above:
  three programs for 16 points, two for 17.
* "New" means: not in the OEIS and not on the usual pages about magic stars as of 25 December 2026, and I found no earlier
  publication. Somebody may have counted them privately.
* Only stars of type {n/2} (and the twins above) are counted here, not {16/3}, {16/4}, {16/5} or {16/7}.
