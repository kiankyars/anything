# DRAFT for A152138 (not submitted)

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Data (32 terms; the first 11 were known):

%S A152138 10,16,22,46,56,92,106,138,172,212,254,302,352,408,466,530,596,668,742,822,904,992,1082,1178,1276,1380,1486,1598,1712,1832,1954,2082

%C A152138 a(n) > n*(2*n+1) = A014105(n) for all n. Proof: call two columns d-neighbors if they are d = n or d = n+1 apart; they are joined by exactly 2d edges. If H and G are sets of columns with (2n+1)(|H|-|G|) > Sum d, over the d-neighbor pairs (h,g) with h in H and g not in G, then the graph has no 2-factor, hence no Hamiltonian cycle; such H and G exist for each N <= n*(2*n+1). As N must be even, a(n) >= 2*floor(n*(2*n+1)/2) + 2. - _Your Name_, Dec 25 2026
%C A152138 Equality holds for n = 3, 5 and 7 <= n <= 32 (explicit cycles found by computer). Conjecture: a(n) = 2*floor(n*(2*n+1)/2) + 2 for all n >= 7. For n = 2, 4, 6 the value is the smallest even number exceeding (n+1)*(2*n+1). - _Your Name_, Dec 25 2026
%C A152138 Existence of a Hamiltonian cycle is not monotonic in N. There is none for N = 2*(n+1)^2, for any n; nor for N = 2*(k*n+m) with 1 <= k <= m <= n, by a theorem of Ong (2001; see Chia and Ong, 2005). For n = 2..8 the values of N with a Hamiltonian cycle are: 16 and even N >= 20; 22, 30 and even N >= 36; 46, 48 and even N >= 54; 56, 68, 70 and even N >= 76; 92, 94, 96 and even N >= 102; 106, 122, 124, 126 and even N >= 134; 138, 154, 156, 158, 160 and even N >= 168. (For n = 2 this is due to Chia and Ong, except that they left N = 18 undecided.) - _Your Name_, Dec 25 2026
%H A152138 G. L. Chia and Siew-Hui Ong, <a href="https://doi.org/10.1016/j.dam.2004.11.008">Generalized knight's tours on rectangular chessboards</a>, Discrete Applied Mathematics 150 (2005), 80-98.
%F A152138 Conjecture: a(n) = 2*floor(n*(2*n+1)/2) + 2 for n >= 7; true for n <= 32. - _Your Name_, Dec 25 2026
%e A152138 a(12) = 302: there is a closed {12,13}-leaper tour on the 25 X 302 board, and 12*25 = 300.
%Y A152138 Cf. A014105.
%E A152138 a(12)-a(32) from _Your Name_, Dec 25 2026

Notes for the submitter: this is a draft and has not been submitted. The proofs are in `README.md`, the tours in `tours.json` and `halls.json`; `verify.py` checks them. The theorems of Chia and Ong are quoted here from later papers (N. Beluhov, arXiv:2104.13017, and N. N. Mohd Yusof, S. H. Ong and K. B. Wong, Mathematics 14 (2026), 2601); please look at the original before submitting.
