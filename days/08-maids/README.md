# Day 8: Eight maids a-milking
### How hard can a milk puzzle get?

You have a jug with 8 pints of milk and two empty jugs, for 5 and 3 pints. None has marks. Split the milk into 4 and 4.
A pour ends only when one jug is empty or the other is full. The shortest way takes 7 pours. The puzzle is almost 800
years old. An 1857 book, *Parlour Pastime*, tells it about a milkmaid with eight quarts.

**The question.** Now let someone nasty choose the jugs. One jug starts with 8 pints. Next to it stand as many empty jugs
as they like, of any whole-pint sizes. They name a final arrangement that can be reached. How many pours can they force?

## The answer (new)
**Exactly 17. And they need at least eight jugs to do it.**
The jugs: one with the 8 pints, five more that hold 8 (or more), one for 3 and one for 2. The goal: the first jug empty,
one pint in each of the five big jugs, 2 pints in the 3-jug, 1 pint in the 2-jug. Sizes above 8 work just like 8, so there
are 3,432 different ways to choose the eight jugs. Fourteen of them reach 16 pours. Only this one reaches 17.

| number of jugs, 8 pints of milk | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 or more |
|---|---|---|---|---|---|---|---|---|
| pours for the hardest puzzle | 1 | 8 | 11 | 16 | 16 | 16 | **17** | 17 |

More that seems to be new:
* **Other amounts of milk, any jugs.** For 1, 2, 3, ... 10 pints the hardest puzzle takes
  1, 3, 5, 7, 9, 11, 14, 17, 20, 24 pours. The fewest jugs that can do this: 2, 4, 5, 6, 5, 6, 6, 8, 8, 9. For 11 pints: 26 pours.
  (A trap: from 2 to 10 pints the pours are exactly (n+3)²/7, rounded down. For 11 pints that rule says 28.)
* **Measuring one amount is much easier.** If you only want *some* jug to hold exactly t pints, then 7 pours are always
  enough with 8 pints of milk, whatever the jugs (if it can be done at all). For 1 to 10 pints: 0, 1, 1, 3, 5, 5, 7, 7, 9, 9.
  From 4 pints on that is the largest odd number up to n, the number of pints. I know only up to 10 pints that it is always
  enough. But it can be forced for every n from 4 on. If n is odd, take only 2-pint jugs and ask for n-1: the first jug must
  run down to 1 pint and fill up again, 2 pints at a time. If n is even, take one big jug and a 1-pint jug and ask for n/2.
* **Four jugs.** In 1556 Tartaglia shared 24 into 8 + 8 + 8 with jugs for 5, 11 and 13. The best way takes 6 pours.
  The hardest 24-pint puzzle with four jugs takes 40 (jugs 24, 13, 13, 11; goal 3, 5, 5, 11). From 41 to 90 pints the
  four-jug record is always 2n-7 pours (n odd) or 2n-9 (n even). That is only an observation. More tables: `data.json`.
* **It grows at least like a square.** With n pints some puzzle needs at least (n-b)(b-1)/2 - 1 pours, for every odd b
  from 3 to n (proof below). The best b gives about n²/8. With 100 pints: at least 1,224 pours.

## What was known
The 8-5-3 puzzle is in Abbot Albert's *Annales* (about 1240), Tartaglia (1556) and Bachet (1612). The long list is in
[David Singmaster's *Sources*](https://www.puzzlemuseum.com/singma/singma6/SOURCES/singma-sources-edn8-2004-03-19.htm), section 5.D.1.
For three jugs there is a drawing method by M. C. K. Tweedie (1939), see
[Wikipedia](https://en.wikipedia.org/wiki/Water_pouring_puzzle) and [MathWorld](https://mathworld.wolfram.com/ThreeJugProblem.html).
How hard three jugs can get is known, too: with n pints never more than n + 1 pours, and jugs for n, n and 2 are the hardest when n is odd
(Piotr Zieliński and Stan Wagon, [Problem of the Week 1204](http://stanwagon.com/potw/current_solutions/s1204.html), 2015). The 8 in the table
above agrees. R. J. Mathar published a program for any set of jugs in 2015 (viXra 1509.0140), with tables for three.
[Boldi, Santini and Vigna, *Measuring with jugs* (2002)](https://vigna.di.unimi.it/papers.php) prove bounds for many jugs and a tap.
So do [Shieh and Tsai (2008)](https://ir.lib.nycu.edu.tw/handle/11536/9338), by adding up coefficients, much as in the proof below.
[OEIS A210466](https://oeis.org/A210466) lists the hardest amounts for two jugs and a tap. [A387318](https://oeis.org/A387318)
(2025) lists the most pours you can need, from any start, to put n pints singly into n jugs of sizes 1, 2, ..., n.
I found no table of hardest puzzles for four or more jugs of any sizes. The lists of hardest puzzles above are not in the OEIS
as of 25 Dec 2026, and I found no earlier publication. (I could not look inside T. H. O'Beirne's 1965 book, which treats four jugs.)

## How it was found
There are endlessly many jug collections, so the search handles all of them at once. It walks through pairs: an
arrangement, and a shopping list. The list says, for each size, the most jugs of that size that ever held milk at the same
moment. You can follow a run of pours with your own jugs exactly when they cover its list. A pair is dropped if the same
arrangement was reached earlier with a list that asks for nothing more. So the pairs that survive at step d are the puzzles
that need d pours. A jug bigger than n works like a jug of size n, and at most n jugs can hold milk at once, so the search
ends. For 8 pints there are 74,583 arrangements. The last survivors appear at step 17. After that: nothing. Counting only the puzzles
in which every jug helps, there are 240,581. The number of them that need 1, 2, ... 17 pours: 8, 93, 666, 3,493, 11,281, 24,446, 37,767, 43,983, 41,314, 32,788, 22,167, 12,582, 6,372, 2,659, 777, 173, 12.

## Why it grows at least like a square
Take one jug of odd size b, one of size 2, and many big ones (n pints or more). Fill b, remove 2 at a time until 1 pint is
left, park that pint in a big jug. Repeat while b pints remain. This parks n-b+1 single pints. Here is why it must be slow:
* Write each jug's content as n·s + b·p + 2·q with whole numbers, which may be negative. At the start the full jug has s=1,
  everything else is 0.
* If a pour empties a jug, add its three numbers to the other jug. If a pour fills the b-jug or the 2-jug and leaves some
  milk behind, the filled jug restarts as 1·b or 1·2, and the difference is charged to the jug you poured from.
* So the sum of all |q| grows only when the 2-jug is filled, and then by at most 2. Between two such fillings the 2-jug must
  be poured out. After P pours the sum is at most P+1.
* Only one jug at a time has s=1. Any other jug with exactly 1 pint has 1 = b·p + 2·q. That forces |q| ≥ (b-1)/2.
  There are at least n-b such jugs, so P+1 ≥ (n-b)(b-1)/2.

## How it was checked
* **Up to 8 pints** three separate programs agree: `all_jugs.cpp` (the search above), `needed_jugs.cpp` (first every smallest
  jug collection for every arrangement, then one plain search in each) and `verify.py` (written afresh in plain Python).
  `every_set.cpp` also tried every choice of 2 to 8 jugs one by one (3,432 choices for eight jugs) and gets the same table.
* **9 and 10 pints:** the first two agree. (The second one left out 1-pint jugs here. That is safe: with a 1-pint jug you can
  carry the milk pint by pint, which never takes more than 2n-1 pours.)
* **A second checker** wrote two more programs. The method of `second_look.cpp` was worked out from the rules alone, before
  reading anything in this folder. It tries every choice of 2, 3, 4, ... jugs until one more jug makes nothing new possible. For
  8 pints it also gets 17 pours and eight jugs. `smallest_sets.cpp` confirms the 10 numbers for any jugs and the 10 for one amount.
  For 11 pints it says: never more than 26, and a longer run of `all_jugs.cpp` agrees (5,944,209 arrangements in both). `data.json` has a
  puzzle that needs 26.
* **Tables:** `every_set.cpp`. The second checker got the same numbers. Four jugs with more than 64 pints were computed once.

## Reproduce
```
python3 verify.py         # about 40 s of computing, prints PASS lines
for p in all_jugs needed_jugs every_set second_look smallest_sets; do g++ -O3 -march=native -std=c++17 -o /tmp/$p src/$p.cpp; done
/tmp/all_jugs 8 1 20 20; /tmp/needed_jugs 8; /tmp/every_set 8 8 8; /tmp/smallest_sets 8 1; /tmp/second_look 8 2      # half a minute
```
`src/build_data.py` rebuilds `data.json` from `src/tables.txt`. `src/jugs.js` is a small solver for a web page.

## Honest caveats
* These are computer proofs for small amounts of milk. I know no formula for 1, 3, 5, 7, 9, 11, 14, 17, 20, 24.
* Whole-pint sizes matter. With half-pint sizes allowed, 8 pints can already need at least 50 pours (`verify.py` checks one
  such puzzle), and by the growth rule there is no limit as the sizes get finer.
* The jug that starts with the milk counts as special; other jugs of equal size are interchangeable. For the 17 it makes no
  difference: with 1 pint left in the first jug and one big jug empty instead, the goal also takes 17.
* "New" means that I looked and did not find it. It may still be in somebody's drawer.
