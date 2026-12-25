# perm_moves: what is proved outside the plain transfer matrix run

## A229718 (hand proof, no automaton)
Name: number of arrays (s1,s2) of length 2 that are sums of n consecutive elements of a permutation p_0..p_n of 0..n, where p has no two consecutive rises and no two consecutive falls.
Claim: a(n) = 2a(n-1) - 2a(n-3) + a(n-4) for n > 5.

1. With T = 0+1+...+n we have s1 = T - p_n and s2 = T - p_0. So a(n) is the number of ordered pairs (p_0,p_n) = (a,b), a != b, that are the ends of an alternating
   permutation of 0..m-1, m = n+1.
2. m = 2: both pairs occur, a(1) = 2.
3. m even, m >= 4. Type VP: p_0 < p_1 > p_2 < ... < p_{m-1} (first entry valley, last entry peak). Its reversal is the other type, so (a,b) occurs iff VP holds for (a,b) or for (b,a).
   VP is impossible if a = m-1, or b = 0, or (a,b) = (m-2,m-1) (the only larger value is b, but the neighbour p_1 of a is not p_{m-1}), or (a,b) = (0,1) (the only smaller value is a).
   Otherwise it is possible: let O be the other m-2 values, let the larger half of O be inner peaks and the smaller half inner valleys; put max O next to a and min O next to b and fill in
   the rest in any way. max O > a because a <= m-3 has two larger values, not both b, and a = m-2 has the larger value m-1 != b. min O < b by the same argument (x -> m-1-x). Every inner peak is larger than
   every inner valley. (m = 4: O has two elements, one peak next to a and one valley next to b.)
   (a,b) fails for both types exactly for (0,1),(1,0),(m-2,m-1),(m-1,m-2). These are 4 different pairs, so a(n) = n(n+1) - 4 for odd n >= 3.
4. m odd, m >= 3. Both ends are valleys, or both are peaks. (0,m-1) and (m-1,0) are impossible: 0 is never a peak and m-1 never a valley. All others occur:
   m = 3: 0 2 1, 1 2 0, 1 0 2, 2 0 1. Let m >= 5; by reversal a < b.
   If b <= m-2 and (a,b) != (m-3,m-2): ends valleys; O = other m-2 values; the largest (m-1)/2 >= 2 of O are peaks, the smallest (m-3)/2 are inner valleys; put m-1 next to b and the second largest
   element of O next to a. It is larger than a: if b < m-2 it is m-2 > a; if b = m-2 then a <= m-4, and m-3 is free.
   (a,b) = (m-3,m-2): x -> m-1-x and reversal turn it into (1,2), which is covered (m-2 >= 2 and (1,2) != (m-3,m-2) as m != 4); the complement of an alternating permutation is alternating.
   b = m-1, a >= 1: in the same way it becomes (0,m-1-a) with m-1-a <= m-2, covered because (0,m-1-a) = (m-3,m-2) would need m = 3.
   So a(n) = n(n+1) - 2 for even n >= 2.
5. Hence for n >= 2 a(n) = n(n+1) - 3 + (-1)^n, a combination of 1, n, n^2, (-1)^n. The polynomial of the claim is x^4-2x^3+2x-1 = (x-1)^3 (x+1), so the recurrence holds whenever n-4 >= 2, i.e. n > 5.
   (For n = 5 it is false, because a(1) = 2 and not -2; the published range is right.)
check_a229718.py confirms the formula by brute force for n = 1..8 and compares with all 14 published terms.

## A179580, A179581, A179582
"Permutations of 1..n+c with deficiencies exceeding the exceedances by n or more" (c = 5,6,7). For n = 0 this is "deficiencies >= exceedances" in S_5, S_6, S_7. Brute force and the automaton both
give 83, 501, 3217. The OEIS has 82, 500, 3216 (terms a(0) added in July 2026 from the closed formula, which is valid only for n >= 1). With the true a(0) the published recurrences
(orders 6, 9, 12) fail at n = 6, 9, 12 and hold for all n >= 7, 10, 13; the second half is proved by the automaton (template 9). The recurrences are correct for all n >= 6, 9, 12 only for the sequence with the published a(0).
The defect at n = c' (order c') is the last coefficient times 1: -4, 24, -144.

## A181196, A263693 (tables)
The OEIS text claims one recurrence per column (and one for the diagonal of A263693). Every column is a sequence with its own automaton; its terms are read from the antidiagonals of the entry. For A263693
column 8 was not claimed and is not treated.

## A264075 (slanted scan)
See template 1c in perm_moves.cpp: a(n) = start*M^(n-5)*fin for n >= 5. The claim is for n > 19 with order 10, so it only uses n >= 10. The terms a(1..4) are checked separately by scanning the 7 rows (template 1).
