# DRAFT for A152138 (not submitted)

Data (extends the 11 known terms):

%S A152138 10,16,22,46,56,92,106,138,172,212,254,302,352,408,466,530,596,668,742,822

%C A152138 a(n) > n*(2*n+1) = A014105(n) for all n. Proof: call two columns d-neighbors if they are d = n or d = n+1 apart; they are joined by exactly 2d edges. If H and G are sets of columns with (2n+1)(|H|-|G|) > Sum d, over the d-neighbor pairs (h,g) with h in H and g not in G, then the graph has no 2-factor, hence no Hamiltonian cycle; such H and G exist for each N <= n*(2*n+1). As N must be even, a(n) >= 2*floor(n*(2*n+1)/2) + 2. - _Your Name_, Dec 25 2026
%C A152138 Equality holds for n = 3, 5 and 7 <= n <= @TOP@ (explicit cycles found by computer). Conjecture: a(n) = 2*floor(n*(2*n+1)/2) + 2 for all n >= 7. For n = 2, 4, 6 the value is the smallest even number exceeding (n+1)*(2*n+1). - _Your Name_, Dec 25 2026
%F A152138 Conjecture: a(n) = 2*floor(n*(2*n+1)/2) + 2 for n >= 7; true for n <= @TOP@. - _Your Name_, Dec 25 2026
%e A152138 a(12) = 302: there is a closed {12,13}-leaper tour on the 25 X 302 board, and 12*25 = 300.
%Y A152138 Cf. A014105.
%E A152138 a(12)-a(@TOP@) from _Your Name_, Dec 25 2026

Notes for the submitter: this is a draft and has not been submitted. All tours are in `tours.json`; `verify.py` checks them.
