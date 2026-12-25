# DRAFT for the OEIS. NOT submitted. Please check before use.

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Two existing entries, both by Jonas K. Sønsteby, extended to n = 18 by Bert Dobbelaere (2019).
The terms n = 19..21 of both were published on 15 August 2026 by the Artificial Wasteland (https://doi.org/10.5281/zenodo.21943901);
they were found again here, and all six agree. New are n = 22..24 for A324944 and n = 22, 23 for A324945.

## A324944, Number of cyclic change-ringing sequences of length n for 5 bells

```
%S A324944 1,7,18,50,120,418,2114,10140,41544,164022,730136,3770982,20541820,110476618,
%T A324944 580834748,3013771544,15539996378,79715421726,406436091978,2059526455302,
%U A324944 10379809487334,52056880962592,259733552674802,1288300051888736
%F A324944 For n >= 3, a(n) = 2*n*c(n)/120, where c(n) is the number of n-cycles in the Cayley graph of S_5 with respect to the 7 non-identity products of disjoint adjacent transpositions. - _Your Name_, Dec 25 2026
%H A324944 Artificial Wasteland, <a href="https://doi.org/10.5281/zenodo.21943901">Fourteen new terms for six OEIS change-ringing sequences</a>, Zenodo, August 2026.
%E A324944 a(19)-a(21) from Artificial Wasteland (see link), Aug 15 2026, confirmed by _Your Name_
%E A324944 a(22)-a(24) from _Your Name_, Dec 25 2026
```

## A324945, Number of path change-ringing sequences of length n for 5 bells

```
%S A324945 1,7,42,234,1264,6776,36094,190560,997774,5199588,27025854,140092710,723510594,
%T A324945 3720320512,19044051770,97051434120,492383872912,2486705768206,12500104398912,
%U A324945 62535460933312,311327372361512,1542169742777184,7599857886741762
%C A324945 a(n) is the number of self-avoiding walks with n-1 steps from a fixed vertex of the Cayley graph of S_5 with respect to the 7 non-identity products of disjoint adjacent transpositions (120 vertices, regular of degree 7). - _Your Name_, Dec 25 2026
%H A324945 Artificial Wasteland, <a href="https://doi.org/10.5281/zenodo.21943901">Fourteen new terms for six OEIS change-ringing sequences</a>, Zenodo, August 2026.
%E A324945 a(19)-a(21) from Artificial Wasteland (see link), Aug 15 2026, confirmed by _Your Name_
%E A324945 a(22)-a(23) from _Your Name_, Dec 25 2026
```

All terms after a(18), one per line (n, a(n)):

```
A324944
19 406436091978
20 2059526455302
21 10379809487334
22 52056880962592
23 259733552674802
24 1288300051888736
A324945
19 12500104398912
20 62535460933312
21 311327372361512
22 1542169742777184
23 7599857886741762
```

Method note for the editors: every walk is cut in the middle; the two halves are self-avoiding walks from the same row, and
pairs of halves with no other row in common are counted by inclusion-exclusion over the rows, one row at a time, merging halves
that have become equal. (The cut in the middle is in the spirit of the length-doubling method of Schram, Barkema and Bisseling,
arXiv:1104.2184.) The program reproduces a(1)-a(18) of both entries.
Second computations that agree: A324945 a(19)-a(22) with a cut at the middle change instead of the middle row; A324944 a(19) by
the separate Python program verify.py --deep, a(20)-a(21) by a plain program that compares all pairs of halves, a(20) and a(22)
with an uneven cut. A324945 a(23) and A324944 a(23)-a(24) were
computed twice with the same program, the second time with the rows in another order (for A324945 a(23), 56 of the 64 partial sums
changed and the total did not).
A separately written program (src/second_opinion_walks.cpp: same principle, other code, sorted lists instead of hash tables)
gives the same A324945 a(19)-a(21), a(23) and A324944 a(19)-a(22), and the same shares of A324944 a(23)-a(24) for 3 of the 44 classes
of half-way rows, drawn at random.
