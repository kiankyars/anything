# Day 4 - Four calling birds: how many telephone lines for thirteen?

**When all the news has to get round as fast as possible, thirteen birds need exactly 17 telephone lines.
That is one line fewer than twelve birds need. Seventeen birds need exactly 20.**

## The question
Every bird knows one piece of news. When two birds phone, they tell each other everything they know.
Calls happen in rounds, and in one round a bird can be in at most one call.
Everybody should know everything after the *smallest possible number of rounds*.
A line, once strung between two birds, may be used again in later rounds. But every line costs money.
How few lines are enough? (Without the hurry it would be easy: 13 birds in one long chain manage with 12 lines.)

Four calling birds need 2 rounds and 4 lines: a square. Thirteen birds need 5 rounds. But how many lines?

## What was known
- [Walter Knödel (1975)](https://doi.org/10.1016/0012-365X(75)90090-4) found the number of rounds. An audience can at
  best double in a round. So even flocks need 2 rounds for 4 birds, 3 for up to 8, 4 for up to 16, and so on.
  An odd flock needs one round more, because somebody always sits out.
- [Roger Labahn (1993)](https://doi.org/10.1002/net.3230230416) and
  [Guillaume Fertin (2000)](https://doi.org/10.1016/S0012-365X(99)00227-7) found the fewest lines for many small flocks.
  [Roger Labahn and Christian Pietsch (1991)](https://core.ac.uk/works/16637591) showed how to build all best networks for 16 birds.
- A [1999 preprint by Fertin and Labahn](https://www.math.uni-rostock.de/math/pub/preprints/preprint/1999/pre99_02.html)
  says the exact number was known for every flock from 1 to 16 birds "(except for n = 13)".
- The same preprint quotes a recipe of Fertin: give k birds of a fitting even club one shy friend each, and pay only k
  more lines. For 13 = 8 + 5 birds this makes 12 + 5 = 17 lines. So that 17 are *enough* is not new. (The preprint also
  proves that some larger odd flocks of n birds need at least 5n/4 lines. For 13 this would give 17 too, but its proof
  leaves 13 out.)
- The list in the On-Line Encyclopedia of Integer Sequences ([A317185](https://oeis.org/A317185)) stops just before
  that gap: 0, 1, 2, 4, 5, 6, 7, 12, 9, 13, 11, 18.

## What is new
**16 lines are never enough, so the answer for 13 birds is 17.** With 16 lines, 5 rounds always fail, whatever the network
and whatever the timetable. The best that 16 lines can do is a near miss. Think of a chart with 13 x 13 = 169 boxes, one
for each bird and each piece of news. In the end 168 boxes are ticked: one bird misses one other bird's news.

The recipe with 17 lines looks like this. Put 8 birds on the corners of a cube (12 lines) and give 5 of them one shy
friend each (5 lines). Round 1: the shy birds tell their friends. Rounds 2, 3, 4: the cube calls along its three
directions. Round 5: the shy birds hear everything. Also new: there are exactly 294 really different networks with 17 lines
for 13 birds.

Why fewer lines than for 12 birds? An odd flock gets an extra round, and the extra time saves lines.

| birds | 11 | 12 | 13 | 14 | 15 | 16 | 17 |
|---|---|---|---|---|---|---|---|
| rounds | 5 | 4 | 5 | 4 | 5 | 4 | 6 |
| fewest lines | 11 | 18 | **17 (new)** | 21 | 19 | 32 | **20 (new)** |

For 17 birds the same recipe gives 20 lines, from a club of 10 and 7 shy friends. New is that 19 are never enough.

## How it was found
With two computer programs that work in quite different ways. Both try *everything*, so "cannot be done" means just that.
1. **Through the networks** (`src/networks.cpp`). There are 2,179,949 different connected ways to string 16 lines between
   13 birds. The program takes them one by one and looks for a timetable of 5 rounds. No network has one.
2. **Through the calls** (`src/schedules.cpp`). This program has no list of networks. It writes down every possible
   beginning (the first two rounds, 64 of them up to renaming birds) and tries every way to go on that uses at most
   16 lines. All 64 fail.

## How it was checked
- Both programs find the published values for 5 to 12 birds, and for 14. (With 12 or 14 birds a simple count shows that
  every bird needs at least 3 lines. So there program 1 only looks at networks with exactly 3 lines per bird.)
- Both count the *different* best networks for 5 to 12 birds and get the same: 2, 1, 1, 2, 6, 4, 1, 12.
  For 14 birds both find exactly one, as Labahn proved. (It is the famous Heawood graph.)
- For 13 birds both listed the networks with 17 lines. The two lists are the same 294 networks. (For this count program 1
  ran in an earlier form, built into `geng`.)
- A counting formula of Pólya says how many connected networks 13 birds and 16 lines can make: 2,179,949. None was skipped.
- A referee wrote a separate program before looking at these two (`src/referee.cpp` is a tidied copy). It takes the birds
  with only one line off first, and it tests a network with a formula instead of playing the calls. That leaves 117,396
  networks with 16 lines. None works. A longer run without this shortcut tested all 2,179,949 networks: again none.
  With 17 lines the program finds the same 294 networks.
- The web page of this present repeats the referee's search on your phone, with its own way of building the networks. It needs 107,308
  of them: the same ones, without the repeats that come from symmetry.
- **17 birds.** Two programs had searched everything with 19 lines and found nothing. They build the networks in different ways
  but test them in the same way, so a third search was made that tests differently: it takes all 81,134,475 connected
  networks with 17 birds and 19 lines (Pólya's formula gives the same number), throws out those where some bird's news cannot
  reach everybody in 6 rounds even at its best (`src/sieve.cpp`), and plays every course of calls on the 3,153,250 that
  are left (`src/networks.cpp`). None works. The sieve lets all 294 best networks for 13 birds through, as it must, and
  of 200 networks for 17 birds that do work (20 or 21 lines) the two programs recognise all 200.
- `verify.py` is one more program, in plain Python. It replays all the networks given here, redoes the small cases and
  shows from scratch that 14 lines are not enough for 13 birds. With `--full` it also compiles program 2 and repeats the
  whole search for 16 lines.

## Reproduce
    python3 verify.py                                    # about 15 seconds
    python3 verify.py --full                             # about 20 seconds more; needs g++
    g++ -O3 -march=native -o schedules src/schedules.cpp
    ./schedules 13 5 17 -all | grep ^G | cut -c3- | shortg -q | wc -l        # counts the 17-line networks: 294
    g++ -O3 -march=native -o networks src/networks.cpp
    geng -c -q 13 16:16 | ./networks 5                   # program 1: "2179949 networks read, ... 0 work"
    g++ -O3 -march=native -o referee src/referee.cpp
    for p in 0 1 2 3 4 5 6; do geng -c -q -d2 $((13-p)) $((16-p)):$((16-p)); done | ./referee 13    # "... 0 work"
    g++ -O3 -march=native -o sieve src/sieve.cpp
    geng -c -q 17 19:19 | ./sieve 6 | ./networks 6       # 17 birds: "... 0 work"; about an hour on one core
(`geng` and `shortg` belong to the free package [nauty](https://pallini.di.uniroma1.it). In Debian and Ubuntu they are called `nauty-geng` and `nauty-shortg`. Each line takes a minute or two.)

## Honest caveats
- "New" means: not in the OEIS on 25 December 2026, and I found no earlier publication. I could read the 1999 preprint and
  the abstracts, but not the full papers of 1993 and 2000.
- That 16 lines fail rests on computer search. There is no short proof here that you could check by hand.
- The values for 14, 15 and 16 birds were known before. I only recomputed them.
- The same holds for 17 birds. The first two searches with 19 lines are not in this folder; the third one is, and it can be repeated.
- For every odd flock from 5 to 15 one of the best networks is "a smaller even club plus shy friends" (13 = 8 + 5).
  Whether that goes on for ever, I do not know.
