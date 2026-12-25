# Day 8: Eight maids a-milking
### How hard can a milk puzzle get?

You have a jug with 8 pints of milk and two empty jugs, for 5 and 3 pints. None has marks. Split the milk into 4 and 4.
A pour ends only when one jug is empty or the other is full. It takes 7 pours.
People have been set this puzzle for almost 800 years; an 1857 parlour book tells it about a milkmaid with eight quarts.

**The question.** Now let someone nasty choose the jugs. One jug starts with 8 pints. Next to it stand as many empty jugs as
they like, of any whole-pint sizes. They name a final arrangement that can be reached. How many pours can they force on you?

## The answer (new)
**Exactly 17, and the nasty person needs exactly eight jugs to do it.**
The jugs: 8 pints (full), five more of 8 (or bigger), one of 3 and one of 2. The goal: one pint in each of the five
big jugs, 2 pints in the 3-jug, 1 pint in the 2-jug, and the first jug empty. No other choice of eight jug sizes needs 17.

| number of jugs, 8 pints of milk | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 or more |
|---|---|---|---|---|---|---|---|---|
| pours for the hardest puzzle | 1 | 8 | 11 | 16 | 16 | 16 | **17** | 17 |

More that seems to be new:
* **Other amounts of milk, any number of jugs.** For 1, 2, 3, ... 10 pints the hardest puzzle takes
  1, 3, 5, 7, 9, 11, 14, 17, 20, 24 pours. It needs 2, 4, 5, 6, 5, 6, 6, 8, 8, 9 jugs.
* **Measuring one amount is much easier.** If you only want *some* jug to hold exactly t pints, then with 8 pints of milk
  7 pours are always enough, whatever the jugs (if it can be done at all). For 1 to 10 pints: 0, 1, 1, 3, 5, 5, 7, 7, 9, 9.
* **Four jugs.** Tartaglia (1556) shared 24 pints into 8 + 8 + 8 with jugs of 5, 11 and 13. That takes 6 pours. The hardest
  24-pint puzzle with four jugs takes 40 (jugs 24, 13, 13, 11; goal 3, 5, 5, 11). For 41 to 90 pints the four-jug record is
  always 2n-7 pours for odd n and 2n-9 for even n; I have no proof that this goes on. More tables are in `data.json`.
* **It grows like a square.** With n pints some puzzle needs at least (n-b)(b-1)/2 - 1 pours, for every odd b from 3 to n
  (proof below). That is about n²/8. With 100 pints: at least 1,224 pours.

## What was known
The 8-5-3 puzzle is in Abbot Albert's *Annales* (about 1240), Tartaglia (1556) and Bachet (1612); see the long list in
[David Singmaster's *Sources*](https://www.puzzlemuseum.com/singma/singma6/SOURCES/singma-sources-edn8-2004-03-19.htm), section 5.D.1.
For three jugs the shortest solutions are well understood
([Tweedie 1939](https://en.wikipedia.org/wiki/Water_pouring_puzzle), [MathWorld](https://mathworld.wolfram.com/ThreeJugProblem.html)).
[Boldi, Santini and Vigna (2002)](https://vigna.di.unimi.it/papers.php) proved general bounds for many jugs with a tap.
[OEIS A210466](https://oeis.org/A210466) lists the hardest amounts for two jugs and a tap;
[A387318](https://oeis.org/A387318) asks a related question about bottles of sizes 1 to n.
I found no table of hardest puzzles for four or more jugs. The number lists above are not in the OEIS as of 25 Dec 2026.

## How it was found
There are endlessly many jug collections, so the search handles all of them at once. It walks through pairs:
an arrangement, and a shopping list. The list says, for each size, how many jugs of that size held milk at the same moment
so far. A run of pours can be done with your jugs exactly when your jugs cover its list. A pair is dropped if the same
arrangement was reached earlier with a list that asks for nothing more. So what survives at step d are exactly the
puzzles that need d pours. Jugs bigger than n act like jugs of size n, and at most n jugs can hold milk at once, so the
search ends. For 8 pints there are 74,583 arrangements. The last survivors appear at step 17. After that: nothing.

## Why it grows like a square
Take jugs of size b (odd) and 2, and many big ones. Pour b, remove 2 at a time until 1 is left, park that pint in a big
jug, and repeat while b pints remain. This parks n-b+1 single pints. That it must be slow:
* Write each jug's content as n·s + b·p + 2·q with whole numbers. At the start the full jug has s=1, everything else is 0.
* If a pour empties a jug, add its three numbers to the other jug. If a pour fills the b-jug or the 2-jug and leaves some
  milk behind, the filled jug restarts as b·1 or 2·1 and the difference is charged to the jug you poured from.
* The sum of all |q| then grows only when the 2-jug is filled, by at most 2. Between two fillings it must be poured out.
  So after P pours the sum is at most P+1.
* Only one jug ever has s=1. Any other jug with exactly 1 pint has 1 = b·p + 2·q, which forces |q| ≥ (b-1)/2.
  There are at least n-b such jugs, so P+1 ≥ (n-b)(b-1)/2.

## How it was checked
* `all_jugs.cpp` (the search above) and `needed_jugs.cpp` (first find every minimal jug collection for every arrangement,
  then one plain search per collection) agree for 1 to 8 pints. `verify.py` repeats 1 to 8 pints in pure Python.
* 9 and 10 pints: `all_jugs.cpp`, run twice with different settings (with and without 1-pint jugs) and an older version
  of the same idea for 9. This is one method, not two.
* `every_set.cpp` tries every choice of sizes for a fixed number of jugs with no shortcuts (3,432 choices for 8 jugs and
  8 pints). It agrees wherever both apply. The four-jug table beyond 40 pints was computed once.

## Reproduce
```
python3 verify.py                                  # about 30 s, prints PASS lines
g++ -O3 -march=native -std=c++17 -o all_jugs src/all_jugs.cpp    && ./all_jugs 8 1 20 20
g++ -O3 -march=native -std=c++17 -o needed_jugs src/needed_jugs.cpp && ./needed_jugs 8
g++ -O3 -march=native -std=c++17 -o every_set src/every_set.cpp  && ./every_set 8 8 8
python3 src/build_data.py                          # rebuilds data.json from src/tables.txt
```

## Honest caveats
* These are computer proofs for small amounts of milk. I know no formula for 1, 3, 5, 7, 9, 11, 14, 17, 20, 24.
* Sizes are whole pints. With half-pint jugs, 8 pints behave like 16 half-pints, and harder puzzles exist.
* Jugs of equal size are interchangeable, except the one that starts with the milk.
* "New" means: I looked and did not find it. Someone may have it in a drawer.
