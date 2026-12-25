# Day 6: six geese a-laying, or how many snowflakes there are

"Look! look at the old woman picking her geese!" On Christmas Eve 1842 a London paper called this "the nursery
exclamation in winter" ([source](https://wordhistories.net/2026/05/14/old-woman-plucking-geese/)). The snow is the feathers.

## The question

Put one hexagon tile on the table. Add more tiles around it, always six at a time, so that the pattern looks the same
after a sixth of a turn. No loose pieces, no holes. Turning a snowflake or flipping it over does not make a new one.
**How many different snowflakes can you make with a given number of tiles?**

The centre plus n sixes is 6n+1 tiles, so the possible sizes are 1, 7, 13, 19, 25, ...

## What was known

These shapes are skeletons of flat carbon molecules. The chemists S. J. Cyvin, B. N. Cyvin and J. Brunvoll really did
call them "snowflakes" ([1989](https://doi.org/10.1016/0898-1221(89)90168-5), [1992](https://doi.org/10.1007/BFb0018563)).
The published counts stop at 55 tiles: 1, 1, 2, 4, 11, 37, 136, 540, 2229, 9505. That is all of
[OEIS A253927](https://oeis.org/A253927), which carries the keywords "hard" and "more".

## What is new

The confirmed count now runs up to **193 tiles**. For that size there are exactly
**31,155,460,401,652,963,717** snowflakes. We also count the perfect ones, which have mirror symmetry as well.

| n | tiles | different snowflakes | of these, perfect |
|--:|--:|--:|--:|
| 8 | 49 | 2,229 | 20 |
| 9 | 55 | 9,505 | 35 |
| 10 | 61 | 41,407 | 60 |
| 11 | 67 | 183,463 | 104 |
| 20 | 121 | 183,994,625,711 | 25,123 |
| 30 | 181 | 1,295,778,573,140,065,071 | 20,823,152 |
| 32 | 193 | 31,155,460,401,652,963,717 | 83,601,615 |
| 39 | 235 | 2,220,526,929,750,558,359,586,361\* | 11,814,578,224 |
| 40 | 241 | 11,009,462,519,090,087,731,434,260\* | 24,150,739,899 |

\* Computed by one program so far, see the caveats.
All sizes are in `data.json`. Rows from 61 tiles on are new. Some things we like:

* With 235 tiles there are more than 10^24 different snowflakes. By one physicist's rough guess, about 10^24 snow
  crystals fall on Earth in a year. Every one of them could have its own design.
* From 19 tiles on, the perfect ones go 2, 3, 5, 8, 13. Fibonacci numbers! The next one is 20, not 21. Patterns can fool you.
* With 25 tiles, 3 of the 11 snowflakes are perfect. With 193 tiles it is about one in 373 billion.

## How it was found

1. **Paper cone.** One sixth of a snowflake decides the rest. Cut out that slice and glue its two straight edges
   together. You get a cone, and a snowflake becomes a patch of n cells around the tip: in one piece, without holes.
2. **Remember only the rim.** Grow the patch ring by ring. To go on, you only need to know which rim cells are filled
   and how they hang together further in. Huge numbers of patches share a rim, so they are counted in one go.
3. **Give up early.** Joining the separate pieces of a rim costs a minimum number of tiles. If that is more than we
   have left, the rim is dropped. No finished snowflake is lost.
4. Perfect snowflakes are counted the same way on half a slice. If F counts mirror images separately and P counts the
   perfect ones, then (F + P)/2 is the number of different snowflakes.

## How it was checked

* All ten published values come out right, and a direct listing, one snowflake at a time, agrees up to 85 tiles.
* Two quite different fast programs agree digit for digit up to 193 tiles. One remembers how the outline hangs together, the
  other gives every connected piece a name. The first one was also run in another order, up to 199 tiles.
* On known ground the method works too. With holes allowed it gives [John Mason's numbers](https://oeis.org/A000228/a000228_2.pdf)
  up to 31 tiles. On the flat plane instead of the cone it gives the known counts of hexagon shapes ([A001207](https://oeis.org/A001207)).
* The cross-checks did catch a bug: the first program's "minimum number of tiles" was once too large by one. It is fixed.
* For perfect snowflakes two programs agree up to 325 tiles. The values from there to 433 tiles come from one program.

`verify.py` repeats the listing up to 61 tiles, recounts all snowflakes up to 109 tiles and the perfect ones up to 193
tiles with its own code, and checks every example picture. It needs only Python and about 10 seconds.

## Reproduce

```
python3 verify.py
cd src
g++ -O3 -march=native -o strand_fast  strand_fast.cpp  && ./strand_fast 28 0 1   # up to 169 tiles, seconds
g++ -O3 -march=native -o label_stream label_stream.cpp && ./label_stream 28 0    # the same, second program
g++ -O3 -march=native -o cone_tm      cone_tm.cpp      && ./cone_tm wedge 40     # perfect snowflakes
g++ -O3 -march=native -o brute        brute.cpp        && ./brute 12             # direct listing
```

For 241 tiles use `strand_fast 40 0 1` (5 minutes, 1 GB). The random snowflakes in `data.json` are fair draws: every
pattern of that size, mirror images counted separately, had the same chance.

## Honest caveats

* These are tile patterns, not ice physics. The large numbers are exact counts, but nobody can list that many patterns:
  the evidence is agreement between programs.
* Not in the OEIS as of 25 Dec 2026, and we found no earlier publication of counts beyond 55 tiles. We could not open the
  old chemistry papers in full. A search summary says the 1989 paper already draws the perfect ones up to 55 tiles.
* The 10^24 is a very rough guess by the cloud physicist Jon Nelson: "If another scientist says that I'm off by one or
  two zeros, then I won't quibble" ([source](https://www.nbcnews.com/id/wbna16759121)).
* The counts with a star come from one program so far. It is right at every smaller size, and the starred numbers fit the
  trend of the earlier ones to about nine digits. That is good evidence, not a second computation.
