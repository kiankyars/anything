# Day 4 - Four calling birds: the missing number was 13

**Thirteen birds need exactly 17 telephone lines.**

## The question
Every bird knows one piece of news. When two birds phone, they tell each other everything they know.
Calls happen in rounds, and in one round a bird can be in at most one call.
Everybody should know everything after the *smallest possible number of rounds*.
A line, once installed between two birds, can be used in several rounds. Lines cost money.
How few lines are enough?

Four calling birds need 2 rounds and 4 lines (a square). Thirteen birds need 5 rounds. But how many lines?

## What was known
- Walter Knoedel (1975) found the number of rounds: log2(n) rounded up for an even flock, one more for an odd flock.
- [Roger Labahn (1993)](https://doi.org/10.1002/net.3230230416) and
  [Guillaume Fertin (2000)](https://doi.org/10.1016/S0012-365X(99)00227-7) worked out the fewest lines for many small flocks.
- A [1999 preprint by Fertin and Labahn](https://www.math.uni-rostock.de/math/pub/preprints/preprint/1999/pre99_02.html)
  says the exact number was known for every flock from 1 to 16 birds, "except for n = 13".
- The On-Line Encyclopedia of Integer Sequences ([A317185](https://oeis.org/A317185)) stops just before the gap:
  0, 1, 2, 4, 5, 6, 7, 12, 9, 13, 11, 18.

## What is new
**The answer for 13 birds is 17.** With 16 lines it cannot be done; with 17 it can, in exactly 294 essentially different ways.

The prettiest way: put 8 birds on the corners of a cube (12 lines) and give 5 of them one shy friend each (5 lines).
Round 1: the shy birds tell their friends. Rounds 2, 3, 4: the cube calls along its three directions.
Round 5: the shy birds hear everything.

| birds | 13 | 14 | 15 | 16 | 17 |
|---|---|---|---|---|---|
| rounds | 5 | 4 | 5 | 4 | 6 |
| fewest lines | **17** (new) | 21 | 19 | 32 | 20 (see caveats) |

## How it was found
Two different programs, both exhaustive.
1. **Through the networks** (`src/networks.cpp`). There are 2,179,949 different connected ways to string 16 lines between
   13 birds. The program takes every one of them and tries every possible schedule of 5 rounds. None works.
2. **Through the calls** (`src/schedules.cpp`). This one never looks at a list of networks. It writes down every possible
   beginning (two rounds, up to renaming birds) and tries every continuation that uses at most 16 lines. None works.

## How it was checked
- Both programs give all the published values for 5 to 12 birds and 14 birds, and they agree with Labahn's theorem that the
  14-bird network is unique.
- Both programs also count the *different* best networks: 2, 1, 1, 2, 6, 4, 1, 12 for 5 to 12 birds. The counts agree.
- `verify.py` (plain Python, a third implementation) checks the networks, redoes the small cases, and shows from scratch that
  14 lines are not enough for 13 birds. The last steps, 15 and 16 lines, need the two C++ programs.

## Reproduce
    python3 verify.py                                   # about 10 seconds: networks, small cases, 13 birds up to 14 lines
    g++ -O3 -march=native -o schedules src/schedules.cpp
    ./schedules 13 5 16                                 # method 2, under a minute: every opening "impossible"
    ./schedules 13 5 17 -all                            # finds all the 17-line networks
    g++ -O3 -march=native -o networks src/networks.cpp
    geng -c -q 13 16:16 | ./networks 5                  # method 1, a few minutes; geng comes with nauty

## Honest caveats
- "13 is new" means: not in the OEIS on 25 December 2026, and I found no later publication. I could read the 1999 preprint
  and the abstracts, but not the full text of the 1993 and 2000 papers.
- The lower bound rests on computer search, not on a proof you can read. `verify.py` alone does not repeat all of it.
- 14, 15 and 16 were already known. I recomputed them.
- 17 birds: 20 lines are certainly enough (`verify.py` checks it). That 19 are too few was found by one program only, so far
  without a finished second check. Treat it as "very probably 20", not as a result.
- In every odd flock up to 17 the best network can be "a best even club plus shy friends" (13 = 8 + 5, 17 = 10 + 7).
  Whether that goes on for ever, I do not know.
