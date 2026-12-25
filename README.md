# Settled

The [On-Line Encyclopedia of Integer Sequences](https://oeis.org) (OEIS) prints many formulas that somebody guessed from the first few terms and nobody proved. This repository proves 24,082 of them for every n, and confirms the order of 5,240 further recurrences whose coefficients sit in linked files. Together this covers 17,551 entries. It also settles 74 single conjectures one by one, and lists 546 printed lines that need a correction.

| What | How many | How it was checked | Where |
|---|---|---|---|
| Guessed formulas proved in bulk | 24,082 formulas and 5,240 recurrence orders, in 17,551 entries | exact computer proof for every n, see below | [`bulk/proved.csv`](bulk/proved.csv), [`bulk/`](bulk) |
| Single conjectures proved | 46 | proof accepted by the Lean kernel | [`RESULTS.md`](RESULTS.md), [`Settled/`](Settled) |
| Single conjectures shown false | 28 | explicit counterexample, in Lean or a short program | [`RESULTS.md`](RESULTS.md), [`refuted/`](refuted) |
| Statements settled on paper only | 24 | read and tested by a second agent, not in Lean | [end of `RESULTS.md`](RESULTS.md#settled-on-paper-only) |
| Printed lines that need a correction | 546 in 524 entries | exact computation | [`ERRATA.md`](ERRATA.md), [`bulk/errata.csv`](bulk/errata.csv) |

## A few of the results

- **Squares and Mersenne primes ([A225577](https://oeis.org/A225577)), false.** Take the least m > 1 for which 1², 2², …, n² all leave different remainders modulo 2^m − 1. Zhi-Wei Sun conjectured in 2013 that 2^m − 1 is then always the next Mersenne prime above 2n − 1, which would have proved that there are infinitely many of them. It fails for the first time at n = 2³⁰, and Lean has accepted the proof. The composite number 2⁴⁹ − 1 = 127 · 4432676798593 already works there: two squares x² and y² with the same remainder would make y − x or y + x a multiple of the large prime factor, and both are smaller than it. The next Mersenne prime is only 2⁶¹ − 1. His companion conjecture for Fibonacci numbers fails in the same way.
- **Bessel function J₀ ([A046960](https://oeis.org/A046960)), false.** The sequence lists whole numbers where J₀ is positive and smaller than at every term before. From some point on it moves in steps of 710, because 710 is almost exactly 113 full turns of a circle. The entry guesses that this goes on for ever. It stops at 25732, and the next term is 129725.
- **Sums of non-divisors ([A231548](https://oeis.org/A231548)), false.** Add up the numbers below n that do not divide n. The entry guesses that this sum is never smaller for n than for n − 3. The first exception is n = 332640.
- **Primes by XOR ([A295520](https://oeis.org/A295520)), true.** For each n take the least number whose bitwise XOR with n is prime. For every even n from 4 on, the value for n + 1 is exactly one less than the value for n. The proof uses Bertrand's postulate.

## What to keep in mind

- **No mathematician has reviewed this.** All of it was written and checked by AI agents (Claude) within about an hour on 25 December 2026. Nothing has been submitted to the OEIS.
- **The method is not new.** It joins two textbook facts, credited below. What is new, as far as a short search could tell, is the scale. Most single conjectures are easy once somebody looks at them, and `RESULTS.md` gives the level of each one.
- **Some formulas had a proof before.** In 744 of the 17,551 entries the entry itself, or a table it belongs to, already mentions a proof or a confirmation; `proved.csv` marks them. Proofs that the entry does not mention will have been missed. A separate project with 509 entries (Manji-Jung, 2026) was not compared.
- **"Proved" is about single formulas, not whole entries.** An entry can hold further guesses that are still open. Some facts are counted twice, because a table repeats the formula that stands in the entry of its column.
- For 5,240 recurrences the entry gives only the order and puts the coefficients in a linked file. There the proof says that the shortest recurrence has exactly that order. The coefficients were compared with the linked file for 26 of them; all agreed.
- In 71 entries the recurrence is printed without a range and fails at the first few n; it is proved from the n given in the notes.

## How the bulk proofs work

Most of these sequences count grids or words with a local rule, for example "no two equal neighbours". Such objects can be built one row at a time while remembering only a bounded amount, so the count is a walk through a finite machine: a(n) = u·Mⁿ·v for a fixed matrix M.

For a sequence of this kind a guessed recurrence is either true for every n or fails early. If it holds long enough (as many steps as the machine has states), it holds for ever. The program builds the machine from the sequence's name, checks it against every published term, and then does that finite check exactly. [`Settled/Method.lean`](Settled/Method.lean) contains a Lean proof that this kind of check is enough. The other families (hypergeometric sums, values of theta functions, cellular automata) use their own exact methods, described in [`bulk/README.md`](bulk/README.md).

## How far it was checked

- Every machine had to reproduce all published terms of its sequence before anything was proved with it.
- The counting programs were run again from scratch after the review, on all 23,565 sequences they had proved something about (11,944 entries with a guessed formula of their own, 9,375 columns or rows of tables, 2,246 generating functions and formulas for residue classes). Every one was proved again. Agents also recomputed 1,049 sequences from all families with programs of their own.
- A sample of 116 sequences was also proved again by a separate Python program that shares no code with the engine: 114 came out proved, 2 undecided, none wrong.
- One agent per family tried to break the results, and three more attacked the engine, its arithmetic and the reading of the formulas. Two proofs were withdrawn because they rested on a formula that is itself unproved (A124352, A176126). About fifty lines had been marked as proved too generously: a generating function that is right only after shifting the index, a range that starts too early, or a side remark that was only compared with the data. These now carry a `correction` in the result files. The loopholes found in the tools affected no recorded result and are closed.
- Every Lean file in `Settled/` compiles, uses only the three standard axioms, and contains no `sorry` or `native_decide`.

## Check it yourself

```
lake exe cache get && lake build      # all Lean proofs (downloads Mathlib)
bulk/verify.sh avoid_hv_1             # proves one family again, then re-proves a sample with a second program
bulk/verify_extras.sh                 # proves again the sequences that need an extra step (also needs numpy)
python3 refuted/A231548.py            # one counterexample
```

`bulk/verify.sh` without a name lists the families. It needs g++ 13 and Python 3.

## Credit

The conjectures belong to the people named in the entries; most of the bulk formulas are by R. H. Hardin, R. J. Mathar, Simon Plouffe and Colin Barker. The method combines the transfer-matrix method (R. P. Stanley, *Enumerative Combinatorics* 1, section 4.7) with the fact that identities between linear recurrent sequences follow from finitely many cases (D. Zeilberger, [arXiv:1107.3473](https://arxiv.org/abs/1107.3473); M. Kauers and P. Paule, *The Concrete Tetrahedron*, chapter 4). Others have settled conjectures of this kind before, among them Robert Israel, Andrew Howroyd, Sela Fried ([arXiv:2410.07237](https://arxiv.org/abs/2410.07237)) and S. B. Ekhad, M. Yang and D. Zeilberger ([arXiv:1707.04654](https://arxiv.org/abs/1707.04654)).

Names, terms and quoted formulas come from the OEIS, © OEIS Foundation Inc., under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). The files that quote them (`bulk/claims/`, `bulk/results/`, `RESULTS.md`, `ERRATA.md`, the CSV files) stay under that licence.
