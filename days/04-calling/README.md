# Day 4 - Four calling birds: how many telephone lines for thirteen?

**Thirteen birds need exactly 17 telephone lines. That is one line fewer than twelve birds need.**

## The question
Every bird knows one piece of news. When two birds phone, they tell each other everything they know.
Calls happen in rounds, and in one round a bird can be in at most one call.
Everybody should know everything after the *smallest possible number of rounds*.
A line, once strung between two birds, may be used again in later rounds. But every line costs money.
How few lines are enough?

Four calling birds need 2 rounds and 4 lines: a square. Thirteen birds need 5 rounds. But how many lines?

## What was known
- Walter Knödel (1975) found the number of rounds: an even flock of n birds needs log2(n), rounded up. An odd flock
  needs one round more, because somebody always sits out.
- [Roger Labahn (1993)](https://doi.org/10.1002/net.3230230416) and
  [Guillaume Fertin (2000)](https://doi.org/10.1016/S0012-365X(99)00227-7) found the fewest lines for many small flocks.
- A [1999 preprint by Fertin and Labahn](https://www.math.uni-rostock.de/math/pub/preprints/preprint/1999/pre99_02.html)
  says the exact number was known for every flock from 1 to 16 birds "(except for n = 13)".
- The list in the On-Line Encyclopedia of Integer Sequences ([A317185](https://oeis.org/A317185)) stops just before
  that gap: 0, 1, 2, 4, 5, 6, 7, 12, 9, 13, 11, 18.

## What is new
**The answer for 13 birds is 17.** With 17 lines, 5 rounds are enough. With 16 lines, 5 rounds are never enough, whatever
the network and whatever the timetable. The best that 16 lines can do is a near miss. There are 13 x 13 = 169 facts to
deliver (every bird should know every piece of news), and 168 of them arrive: one bird misses one other bird's news.

A pretty way to do it with 17: put 8 birds on the corners of a cube (12 lines) and give 5 of them one shy friend each
(5 lines). Round 1: the shy birds tell their friends. Rounds 2, 3, 4: the cube calls along its three directions.
Round 5: the shy birds hear everything. In all there are exactly 294 really different networks with 17 lines.

Why fewer lines than for 12 birds? An odd flock gets an extra round, and the extra time saves lines.

| birds | 11 | 12 | 13 | 14 | 15 | 16 |
|---|---|---|---|---|---|---|
| rounds | 5 | 4 | 5 | 4 | 5 | 4 |
| fewest lines | 11 | 18 | **17 (new)** | 21 | 19 | 32 |

## How it was found
With two computer programs that work in quite different ways. Both try *everything*, so "cannot be done" means just that.
1. **Through the networks** (`src/networks.cpp`). There are 2,179,949 different connected ways to string 16 lines between
   13 birds. The program takes them one by one and looks for a timetable of 5 rounds. No network has one.
2. **Through the calls** (`src/schedules.cpp`). This program has no list of networks. It writes down every possible
   beginning (the first two rounds, 64 of them up to renaming birds) and tries every way to go on that uses at most
   16 lines. All 64 fail.

## How it was checked
- Both programs find the published values for 5 to 12 birds, and for 14. (For 12 and 14 birds program 1 skips the networks
  that simple counting rules out.)
- Both count the *different* best networks for 5 to 11 birds and get the same: 2, 1, 1, 2, 6, 4, 1.
  For 14 birds both find exactly one, as Labahn proved. (It is the famous Heawood graph.)
- For 13 birds both listed the networks with 17 lines. The two lists are the same 294 networks. (For this count program 1
  ran in an earlier form, built into `geng`.)
- A counting formula of Pólya says how many networks there are with 13 birds and 16 lines: 2,179,949. So none was skipped.
- `verify.py` is a third program, in plain Python. It replays all the networks given here, redoes the small cases and
  shows from scratch that 14 lines are not enough for 13 birds. With `--full` it also compiles program 2 and repeats the
  whole search for 16 lines.

## Reproduce
    python3 verify.py                                    # about 15 seconds
    python3 verify.py --full                             # about 20 seconds more; needs g++
    g++ -O3 -march=native -o schedules src/schedules.cpp
    ./schedules 13 5 17 -all | grep ^G | cut -c3- | shortg -q | wc -l        # counts the 17-line networks: 294
    g++ -O3 -march=native -o networks src/networks.cpp
    geng -c -q 13 16:16 | ./networks 5                   # program 1: "2179949 networks read, ... 0 work"
(`geng` and `shortg` belong to the free package [nauty](https://pallini.di.uniroma1.it). Each line takes a minute or two.)

## Honest caveats
- "New" means: not in the OEIS on 25 December 2026, and I found no earlier publication. I could read the 1999 preprint and
  the abstracts, but not the full papers of 1993 and 2000.
- That 16 lines fail rests on computer search. There is no short proof here that you could check by hand.
- The values for 14, 15 and 16 birds were known before. I only recomputed them.
- For 17 birds, 20 lines are enough (`verify.py` checks the network). One program says that 19 are too few; a second,
  independent check is not finished. So: very probably 20, but not a result yet.
- For every odd flock from 5 to 15 one of the best networks is "a smaller even club plus shy friends" (13 = 8 + 5).
  Whether that goes on for ever, I do not know.
