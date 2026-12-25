# Conjectures settled one by one

74 conjectures printed in the OEIS: 46 proved, 28 disproved. Each has a proof checked by the Lean kernel (`Settled/`) or, for a counterexample too heavy for Lean, a short program (`refuted/`). Most of them are easy once looked at; the level is given for each one. "Nothing found" means that a short search found no earlier proof, not that none exists. No mathematician has reviewed this file.

| Sequence | Result | In one sentence |
|---|---|---|
| [A225577](#a225577) | false | Sun conjectured that the least number of the form 2^m-1 that separates the squares 1^2,...,n^2 is always the next Mersenne prime, which would imply that there are infinitely many Mersenne primes. At n = 2^30 the composite number 2^49-1 = 127 * 4432676798593 already works, long before the next Mersenne prime 2^61-1. |
| [A142591](#a142591) | proved | The question was whether a composite n, for which the sum of the two middle divisors divides k + n/k for every divisor k of n, must be a product of two primes p and q with p + q dividing p*q + 1. Yes, exactly these numbers occur, so no number with three or more prime factors (counted with multiplicity) ever does; before this, A143578 only recorded a check up to 5*10^7. |
| [A225577 (second conjecture in the same e](#a225577-second-conjecture-in-the-same-entry) | false | Sun conjectured the same for Fibonacci numbers: the least one that separates the squares 1^2,...,n^2 should be the next Fibonacci prime. At n = 1485607537 the composite Fibonacci number F(65) already works, while the next Fibonacci prime is F(83). |
| [A046960](#a046960) | false | The record values of the Bessel function J_0 seem to come every 710 steps, because 710 is almost a multiple of 2*Pi. The tiny mismatch adds up: after 25732 the next record is not 26442 but only 129725. |
| [A046961](#a046961) | false | The regular steps of 710 are interrupted after 25743: the next record is 26431 instead of 26453. The steps of 710 then resume and last until 77551, so the simple formula is false, but the pattern does not vanish at once. |
| [A058764](#a058764) | proved | Asked: is 3*2^(n-1) the smallest x with x - phi(x) = 2^n for every n > 1? Yes; for n = 0 and n = 1 the smallest values are 2 and 4. |
| [A103225](#a103225) | false | For primes that stay prime in the Gaussian integers, a(n) is the number of lattice points inside a circle of radius n, minus one. That count usually stays below the area Pi*n^2, but at n = 6203 it exceeds it by about 11. |
| [A182336](#a182336) | proved | a(n) is the smallest number m >= n whose binary form differs from that of n in exactly 4 places. Greathouse conjectured in 2012 that n+1 <= a(n) <= 9n/8 + 1 for every n > 96, and this is now proved for all such n. |
| [A188570](#a188570) | false | Clark Kimberling conjectured in 2024 that every prime divides infinitely many of the numbers a(n), where a(n) is the rational part of (1+sqrt(2)+sqrt(3))^n. This is false: the prime 23 divides none of them, because the numbers repeat modulo 23 with period 22 and no value in that cycle is 0. |
| [A219431](#a219431) | proved | The question was whether the coefficients of the logarithmic derivative of the generating function for overpartitions of n^2 leave remainder 2 modulo 4 at odd positions and 0 at even positions. Yes; more precisely, a(n) and 2n leave the same remainder modulo 4 for every n >= 1. |
| [A221130](#a221130) | proved | The entry asked whether 2^(2n-1)+n is the smallest w for which w, w+1, ..., w+n-1 can all be written as h*2^m + m with 1 <= h < 2^m. It is, for every n >= 1. |
| [A231548](#a231548) | false | The conjecture says the sum of the non-divisors of n never drops when you go from n-3 to n. It does drop at n = 332640, by about ten thousand, because that number has unusually many divisors. This is the first time it happens. |
| [A237930](#a237930) | proved | Klaus Purath asked in 2020 whether a number of the form 3^(n+1) + (3^n - 1)/2 = (7*3^n - 1)/2 can have a prime factor that leaves remainder 11, 13, 23, 61, 71 or 73 on division by 84. It never can; the proof uses quadratic reciprocity and excludes every divisor in these classes, not only primes. |
| [A295520](#a295520) | proved | Let a(n) be the smallest k >= 0 for which n XOR k is prime. The entry reported, from numerical evidence only, that a(2k+1) = a(2k) - 1 for every k > 1; this is now proved. |
| [A317587](#a317587) | false | For a prime p, the conjecture says that whenever a(p) is odd it must be the next prime after p. For p = 198139 the value is 198151, which is odd but equals 19 times 10429. This is the smallest prime where the rule fails. |
| [A340991](#a340991) | proved | Mikhail Kurkov asked whether a simple recursion gives the row polynomials of the triangle whose k-th column is the k-fold self-convolution of the primes, and whether it works for other sequences. It does, for every starting sequence with values in a commutative ring. |
| [A364919](#a364919) | proved | The sequence starts with a(0) = 1, and a(n) is then the smallest unused positive integer whose prime factors all lie in the set of primes selected by the binary digits of n. The entry conjectured that it is a permutation of the natural numbers; it is now proved that every positive integer appears exactly once. |
| [A389000](#a389000) | proved | Asked: for n = 9m+5, is 199...9 (a 1 followed by 2m+1 nines) the smallest positive k such that n divides the digit sums of both k and k^2? Yes, for every m >= 0. |
| [A129455](#a129455) | proved | Build a triangle like Pascal's, but with factorials replaced by the products of gcd(i,j,k) over all i, j, k up to n. It is now proved that every entry is divisible by the ordinary binomial coefficient C(n,k) and that the quotient is always a perfect sixth power; that the entries are whole numbers was already known from a 2025 paper. |
| [A178375](#a178375) | false | The records were expected to run through all primes in order. At n = 411 the prime 1231 divides both Lucas(411)-1 and Perrin(411), so the record jumps from 409 straight to 1231 and skips 419 and many others. |
| [A226838](#a226838) | proved | Paul D. Hanna asked in 2013 whether the numbers a(n) defined by exp(x + x^4/2^2 + x^9/3^3 + ...) = sum of a(n)*x^n/n! always leave remainder 1 when divided by 6, and why; he had checked n up to 1024. They do for every n >= 0, because a(0) = 1 and a(n+1) always differs from a(n) by a multiple of 6. |
| [A354062](#a354062) | false | Jianing Song conjectured in 2022 that a(n), the sum of j^(2^n)/3^j over j >= 1, is divisible by the Fermat number 2^(2^k)+1 for every k >= 0 and every n >= 2^max(k,1). This is false: for k = 5 and n = 32, a(32) is not divisible by 641, which is a prime factor of 2^32+1. |
| [A370461](#a370461) | false | Put n points on a circle and allow two step sizes. With the best choice of steps, a(n) is the number of steps needed to reach the hardest point. The comment says this number is always one of two values given by a simple formula. I tried every pair of step sizes for every n up to 470. The formula works each time except for n = 3, which the comment already excludes, and n = 463, where the best possible is 38 but the formula allows only 36 or 37. So the comment is wrong. Network researchers had already published larger numbers that break it, for example 2176 and 3316, so this is a correction and not a new discovery. |
| [A376360](#a376360) | false | Among numbers whose base-of-squares representation ends in 3, a gap of 12 was believed never to occur. It first occurs between 336391 and 336403, and the gaps grow without bound. |
| [A384350](#a384350) | proved | Count the subsets of {1..n} in which some element is a sum of distinct numbers missing from the subset. The conjecture was that this equals the number of subsets whose elements can be written, in more than one way, as sums of distinct positive integers with no number used twice overall. This is now proved for every n, and the two conditions in fact pick out exactly the same subsets. |
| [A398259](#a398259) | false | The author checked the first million terms, found 26 zeros and guessed there are no more. There are more: the 27th zero comes at position 700000442, because the term before it, 699999999, has digit sum 78 and 78 had never appeared in the sequence. More zeros follow, at least 127 by position 1000000631. So the list in A398307 is incomplete too. |
| [A026002](#a026002) | proved | J. M. Bergot conjectured that an array with n(n-1)+1 in its first row and column, filled by the rule west + north-west + north, has this sequence (the Delannoy numbers two steps off the diagonal) on its main diagonal. This is now proved for all n >= 1: the array is the average of two shifted Delannoy arrays. |
| [A103528](#a103528) | proved | Mikhail Kurkov conjectured that the sum of 2^(k-1) over all k < n with n == k (mod 2^k) equals (b(n) - b(n-1) - 1)/2 for n > 1, where b(n) adds up the numbers n-k rounded down to multiples of 2^k for k = 0 to floor(log2 n). This is now proved as an exact identity, with no truncated subtraction or division. |
| [A133907](#a133907) | proved | Asked: is the least prime p with binomial(n+p,p) = 1 mod p also the least prime p with 1^(p-1) + ... + n^(p-1) = n mod p? Yes, because each condition holds exactly when p divides floor(n/p). |
| [A164012](#a164012) | proved | R. J. Mathar conjectured that for every n > 36 the 12th smallest number whose largest divisor not exceeding its square root is n equals n*(n+11). This is now proved for all n > 36. |
| [A182614](#a182614) | proved | a(n) is the smallest whole number k for which k divided by the n-th power of the golden ratio, rounded down, equals n. Wu's 2023 recurrence (for all n > 6) and generating function are now proved, because a(n) equals n times the n-th Lucas number, plus 1 when n is odd. |
| [A203165](#a203165) | proved | Take the first n terms of 3,4,1,2,3,4,1,2,... and add up all products of n-1 of them. Mathar's 2013 conjectures that these sums satisfy a(n) = 48a(n-4) - 576a(n-8), here proved for all n >= 9, and have the stated generating function are now proved. |
| [A210196](#a210196) | proved | The entry asked whether the triangle defined by two coupled recurrences has the closed form T(n,0) = 1 and T(n,k) = 2^(k+1)*binomial(n-1,k) for k > 0. It does, because the n-th row polynomial equals 2*(1+2x)^(n-1) - 1. |
| [A242396](#a242396) | false | Someone guessed a formula from the first 61 values. It uses a growth rate of 30/13, but the true rate is 4/sqrt(3), which is very slightly larger. The gap first shows at n = 97, where the formula gives 224 and the correct count is 226. |
| [A266982](#a266982) | proved | The entry asks whether the cells of cellular automaton Rule 81, started from one black cell and read row by row, satisfy a(0) = 1 and, for n > 0, a(n) = (sum of floor((n-2)/i) for i = 1..n-2) mod 2. This is now proved for all n, with the empty sum at n = 1 counted as 0; for n >= 2 the common value is floor(sqrt(n-2)) mod 2. |
| [A284005](#a284005) | proved | Mikhail Kurkov asked in 2023 whether a(2^m*(2n+1)) = Sum_{k=0..m+1} binomial(m+1,k)*a(2^k*n) holds for this sequence built from binary digit sums. It holds for all m, n >= 0 and is the binomial theorem in disguise; a rescaled form of the same identity is listed without proof in A341392, and two other conjectures by Kurkov in the entry remain untouched. |
| [A284364](#a284364) | proved | Asked: in the 0-1 word fixed by 0->1, 1->101010, does the proportion of ones tend to (sqrt(21)+1)/10, about 0.558? Yes; the number of ones among the first m letters always stays within 40 of that proportion of m. |
| [A302706](#a302706) | proved | The entry asked whether the largest remainder of x^2+y^2 on division by x+y, over 0 < x <= y <= n, grows like 2n with the best x and y both close to n. Both are true: the maximum lies between 2n - 8*sqrt(n) and 2n, and for every choice of best pairs x/n and y/n tend to 1. |
| [A306562](#a306562) | proved | Start with 1, add the next number, subtract the next two, add the next three, and so on. The running totals turn around exactly j(j+1)/2 steps after the initial 1 (j = 1, 2, 3, ...), and the j-th turning value is ((-1)^(j+1)(2j+1)(2j^2+2j+5)+21)/16, as Alcover conjectured in 2019. |
| [A329278](#a329278) | proved | Peter Kagey conjectured that the list of triangular numbers k(k+1)/2 mod 2^n, for k = 0 to 2^n - 1, steps down at exactly 2^(n-1) - 1 places for every n > 0. This is now proved: each descent is one subtraction of 2^n, so counting them is a single division. |
| [A343311](#a343311) | proved | Robert Israel conjectured that the numbers x+y+z, with x, y, z distinct positive integers and x*y*z divisible by x+y+z, are exactly the composite numbers except 4, 8, 9 and 25. This is now proved in both directions. |
| [A372420](#a372420) | proved | The entry asks whether, for the coefficients a(n) of (1+x)/((1-2x)*sqrt(1-4x)), the number a(p) - 5 is divisible by p for every prime p = 4k+1 and a(p) + 1 is divisible by p for every prime p = 4k+3. Both statements are now proved for all such primes. |
| [A382074](#a382074) | false | The refutation stands. If a prime p equals q + 2^k with q an odd prime, then x = 2q and 2p - x = 2^(k+1) always solve phi(x) + phi(2p - x) = phi(2p). The conjecture amounts to saying that primes p > 2 not of that form have no solution at all. That holds for the first 49 such primes after 2 but fails at p = 3697, where 959 + 6435 = 7394 and 816 + 2880 = 3696. It is not a one-off: 115 of the 1245 such primes between 2 and 10^5 fail. The author would very likely accept this, because his own published table already lists a(7394) = 1. It is a real but modest result: a numerical pattern that breaks once the numbers get larger, not a deep statement. |
| [A403966](#a403966) | false | The conjecture says that from n = 7 on, no a(n) is divisible by the square of a prime. That is false: a(1589), a number with 4469 digits, is divisible by 1709 squared, and a(1590) has the same value. I confirmed this with a separate program built only from the definition. The failure is real but not very surprising. The conjecture was five days old, and the published table stops at n = 450. A rough probability estimate, not a proof, also suggests that such square factors should turn up occasionally as n grows. The related entry A403965 has a similar conjecture, which this example does not settle. |
| [A084199](#a084199) | false | The conjecture says every prime appears as a value. The prime 5 never can, because whenever 5 would qualify, the smaller prime 2 qualifies as well. This is certain and machine-checked, but very easy. |
| [A163617](#a163617) | proved | The sequence with a(2n) = 2a(n) and a(2n+1) = 2a(n) + 2 + (-1)^n is the bitwise OR of n and 2n. It is now proved that for every n >= 0 it equals the binary Gray code of n plus 3n/2 rounded up, as conjectured in 2016. |
| [A211516](#a211516) | proved | Velin Yanev conjectured a closed formula, using only the integer parts of sqrt(n) and sqrt(2n), for the number of triples (w,x,y) with entries from 1 to n and w^2 = x + y. It is now proved for every n >= 0. |
| [A221018](#a221018) | proved | The question was whether k must end in 0, 2 or 8 whenever the k-th Fibonacci number is divisible by k-1, k and k+1. This is now proved for every such k, and all three endings really occur (for example 6480, 14930352 and 108). |
| [A339147](#a339147) | false | The observed inequality for primes p >= 19 fails first at p = 1367. The term just before is 5, itself a prime, so the next term drops to 2, which equals the number of divisors of 1367. |
| [A339979](#a339979) | false | A coreful divisor of a number is a divisor that contains all of the number's primes. The conjecture says that two properties always go together: all coreful divisors can be split into two groups with equal sums, and the same works when the number itself is left out. For 3375 the second holds, because the smaller coreful divisors split into 1335 and 1335. The first fails, because with 3375 included the total is 6045, an odd number that cannot be halved. The conjecture is therefore false. The reason is a simple odd-even argument, and even numbers such as 6750 break it too. |
| [A345993](#a345993) | false | The refutation holds. The rule for a(n) = 3 allows 3 times a prime of the form 6k-1 but forgets odd powers of such primes. The first missed case is 375 = 3*5*5*5. The same wrong rule also stands in the sister entry A345992. With 'odd powers of primes' instead of 'primes', the rule is correct for every n above 3 and has a short proof. |
| [A376358](#a376358) | false | For numbers whose base-of-squares representation ends in 1, the gaps were believed to stop at 7. A gap of 8 exists near 7.8*10^15, far beyond any direct search; it was found by construction. |
| [A376359](#a376359) | false | For numbers whose base-of-squares representation ends in 2, the gaps were believed to stop at 10. The first gap of 11 appears near 274 million, and larger ones must follow. |
| [A391620](#a391620) | proved | Gus Wiseman conjectured that the partitions of n that are not the neighbour sums (a+b, b+c, ...) of any composition with all parts at least 2 are exactly those whose smallest part is 1, 2 or 3. This is now proved for every n >= 1. |
| [A044279](#a044279) | proved | Take the numbers k whose base-9 expansion contains the string 31 while that of k-1 does not; Harvey P. Dale conjectured in 2025 that the decimal digit sum of such a k is always a multiple of 9 or one more than a multiple of 9. This is true, because the last base-9 digit of such a k must be 0 or 1. |
| [A104863](#a104863) | false | Start with 10 and 30. Each new number is the hypotenuse of a right triangle whose legs are the two previous numbers, rounded down: 10, 30, 31, 43, 53, 68, ... In 2010 Ralf Stephan conjectured that from the 13th term on, the numbers follow a simple Fibonacci formula. The OEIS listed only 32 terms at the time, and the formula fits every one from the 13th to the 32nd. It fails at the very next term: the 33rd number is 43873, but the formula gives 43874, and the gap grows from there. The add-on rule he printed also has a sign typo (+1 should be -1), but the corrected rule fails at the same place. |
| [A187916](#a187916) | proved | Asked: does the sequence C(n) for odd n, C(n) - C(n/2) for even n (C = Catalan numbers) satisfy Mathar's recurrence linking five successive terms? Yes, for every n >= 5, the first index at which all five terms exist. |
| [A266753](#a266753) | proved | The entry lists several conjectured formulas for the rows of cellular automaton Rule 163, started from one black cell and read as binary numbers, among them a(n) = (7*4^n - 4)/6 for n > 1. All of them are now proved; from row 2 on, each row is the previous row with the digits 1 0 appended. |
| [A276646](#a276646) | proved | Write 0.k for the decimal obtained by putting k after the decimal point (0.12 for k = 12). The entry conjectured that the average of 0.1, 0.2, ..., 0.n never exceeds 0.55; this is now proved, with strict inequality for every n >= 1, and an exact formula at n = 10^d - 1 shows that no smaller bound works. |
| [A285129](#a285129) | false | Take the endless 0/1 word built by repeatedly replacing 0 with 10 and 1 with 0000, and list where the zeros stand: 2, 4, 6, 8, 9, ... The conjecture says the n-th zero always stands less than 1 away from n times 1.3903. The second zero already breaks this: it stands at 4, but 2 times 1.3903 is only 2.78. This is not just a slip at the start. Among the first 833,049 zeros, only the 1st and the 8th obey the rule, and the gap keeps growing without limit (about 651 at n = 448,894 and about 1,589 at n = 2,948,041). Neither a different constant nor a wider fixed margin can rescue the statement. It is an easy refutation, because the failure is visible in the first few listed terms. |
| [A390088](#a390088) | proved | The question was which numbers cannot be written with only prime digits in any base. They are exactly 0, 1, 4, 6 and 9: every even number from 8 on is "22" and every odd number from 11 on is "23" in a suitable base, while 2, 3, 5 and 7 are single digits. |
| [A173644](#a173644) | proved | Let a(n) be the smallest positive integer m such that n^2 + 7m is a perfect square (n = 1, 2, 3, ...); the OEIS entry states as a conjecture that a(n) = 2a(n-7) - a(n-14). This is now proved for every n >= 15, the full range in which the formula makes sense for this entry, by a short elementary argument modulo 7: n^2 + 7a(n) = (n+d)^2, where the step d depends only on n mod 7, so 7a(n) = d(2n+d). |
| [A203299](#a203299) | proved | Take the first n terms of 2,2,3,3,4,4,5,5,..., multiply every pair of terms at different positions and add up the products. R. J. Mathar had guessed an explicit fourth-degree formula for this sum from the data, and it is now proved for every n. |
| [A254074](#a254074) | proved | Chai Wah Wu conjectured in 2017 that if k and k^2 both have smallest digit 5 and largest digit 9, then k is never a multiple of 5. This is true by a one-line argument: such a k would have to end in 5, so its square would end in 25 and contain the digit 2. |
| [A285127](#a285127) | false | The statement is false and cannot be repaired: the positions of the ones drift further and further from any straight line. But it already fails at the second number printed in the entry, so it was probably never checked. It is a correct but very minor find. |
| [A285140](#a285140) | false | The entry claims that a(n) stays within 1 of n*r. This already fails at n = 2, where the difference is about 1.15, and it keeps failing for about one n in twelve. |
| [A288999](#a288999) | false | The suggested rounding formula is right for the first ten terms and wrong at the eleventh, then wrong again for roughly one term in twelve. A slightly different floor formula fits the tested terms. |
| [A292273](#a292273) | proved | Mats Granvik conjectured in 2024 that the sequence equal to 0 at odd n and -mu(n) at even n is the real part of mu(n)*i^n. This is true for every n >= 1 and follows almost directly from the definition: the real part is 0 for odd n, i^n = -1 when n is twice an odd number, and mu(n) = 0 when 4 divides n. |
| [A324017](#a324017) | false | The entry (Davis Smith, 2019) conjectured that for m > 1 the power tower of height m with base 2n-1, reduced modulo (2n)^(m+1), already equals the table value A(m+1,n), which is defined by the tower one storey higher. This is false: 3^3 = 27 leaves 27 modulo 64 while A(3,2) = 59, and 5^5 = 3125 leaves 101 modulo 216 while A(3,3) = 29. |
| [A394343](#a394343) | proved | Consider the integers k >= 2 that cannot be written as (x*y + gcd(x-1,y-1) + 1)/2 with x, y >= 3. It was observed up to 10000, and is now proved, that every such k greater than 5 leaves remainder 2 on division by 6. |
| [A025060](#a025060) | proved | Jon Perry asked whether every integer has the form i*j + j*k + k*i once i, j, k may be negative but must stay nonzero and distinct. The answer is yes: take i = &#124;N&#124;+3, j = -(&#124;N&#124;+2), k = N + (&#124;N&#124;+3)(&#124;N&#124;+2). Since i + j = 1, this is a one-line identity. |
| [A114213](#a114213) | proved | The question was whether the inverse of this 0-1 triangle, a modulo 2 variant of Pascal's triangle, has first row sum 1 and all other row sums 0. Yes, simply because the first column of the triangle consists of ones. |
| [A131418](#a131418) | proved | The entry asked whether every number n whose digit sum equals the digit sum of n + (digit sum of n) is a multiple of 9. It is: the condition forces n and 2n to leave the same remainder modulo 9. |
| [A337949](#a337949) | proved | For n >= 1 let a(n) = 2^(n(n-1)/2) + 2^(n(n+1)/2). The entry conjectures that the remainders of a(1), a(2), a(3), ... modulo 3 repeat in the pattern 0, 1, 0, 2, and this is now proved by an easy parity argument. |

### A225577

[A225577](https://oeis.org/A225577): Least integer m>1 such that 1^2,2^2,...,n^2 are pairwise incongruent modulo 2^m-1.

> Conjecture: a(n) is the least prime p such that 2^p-1 is a Mersenne prime greater than 2n-1.
>
> Zhi-Wei Sun, May 10 2013

**False.** Sun conjectured that the least number of the form 2^m-1 that separates the squares 1^2,...,n^2 is always the next Mersenne prime, which would imply that there are infinitely many Mersenne primes. At n = 2^30 the composite number 2^49-1 = 127 * 4432676798593 already works, long before the next Mersenne prime 2^61-1.

*Counterexample.* n = 2^30 = 1073741824. Here a(n) = 49, but the least Mersenne prime greater than 2n-1 = 2^31-1 is 2^61-1, so the conjecture predicts 61. The composite modulus 2^49-1 = 127 * 4432676798593 keeps 1^2,...,n^2 pairwise incongruent for all n <= 2216338399359, because its large prime factor exceeds 2n.

- Check: [`Settled/A225577_refuted.lean`](Settled/A225577_refuted.lean)
- Earlier proof: nothing found in a short search. The published version of the paper that the entry cites (arXiv:1304.5988) does not mention the conjecture


### A142591

[A142591](https://oeis.org/A142591): Composite terms in A143578.

> Conjecture: This consists exactly of the semiprimes p*q for which p + q divides p*q + 1.
>
> Mohamed Bouhamida, Aug 17 2009 (comment edited by N. J. A. Sloane, Sep 01 2019)

**Proved.** The question was whether a composite n, for which the sum of the two middle divisors divides k + n/k for every divisor k of n, must be a product of two primes p and q with p + q dividing p*q + 1. Yes, exactly these numbers occur, so no number with three or more prime factors (counted with multiplicity) ever does; before this, A143578 only recorded a check up to 5*10^7.

*Why.* Let n be a composite term, j its largest divisor with j^2 <= n, m = n/j >= j, s = j+m. The least prime factor of n has square <= n, so j >= 2.

Divisor k=1: s divides n+1. A prime r dividing n: s divides r+n/r, hence r^2+n, hence (r^2+n)-(n+1) = r^2-1 > 0. So s < r^2 for every prime r dividing n.

If j or m were composite, its least prime factor r would satisfy r^2 <= m < s, a contradiction. So j and m are primes p, q, with n = pq, and p+q divides n+1 = pq+1.

Conversely let n = pq, p <= q primes, p+q dividing pq+1. The divisors are 1, p, q, pq, and the largest with square <= n is p, so j+n/j = p+q. The sums k+n/k are only pq+1 and p+q, both divisible by p+q. So n is a term. (p = q never happens: 2p does not divide p^2+1.)

- Check: [`Settled/A142591.lean`](Settled/A142591.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The definition is copied from A143578 (j the largest divisor with j*j <= n; j+n/j divides k+n/k for every divisor k), composite means > 1 and not prime, and the statement is an if-and-only-if for every n. p = q is not excluded in the Lean statement, as in the entry, but it never satisfies the condition.


### A225577 (second conjecture in the same entry)

[A225577](https://oeis.org/A225577): Least integer m>1 such that 1^2,2^2,...,n^2 are pairwise incongruent modulo 2^m-1.

> Zhi-Wei Sun also conjectured that for each n>17 the least Fibonacci number modulo which 1^2,2^2,...,n^2 are pairwise incongruent is just the first Fibonacci prime greater than 2n-1.
>
> Zhi-Wei Sun, 2013

**False.** Sun conjectured the same for Fibonacci numbers: the least one that separates the squares 1^2,...,n^2 should be the next Fibonacci prime. At n = 1485607537 the composite Fibonacci number F(65) already works, while the next Fibonacci prime is F(83).

*Counterexample.* n = 1485607537. The least such Fibonacci number is F(65) = 17167680177565 = 5*233*14736206161, which is composite. The first Fibonacci prime greater than 2n-1 = F(47) is F(83) = 99194853094755497.

- Check: [`refuted/A225577.py`](refuted/A225577.py)
- Earlier proof: nothing found in a short search. The published version of the paper that the entry cites (arXiv:1304.5988) does not mention the conjecture


### A046960

[A046960](https://oeis.org/A046960): Bessel function J_0(n) is a monotonically decreasing positive sequence.

> a(n) = 2*a(n-1) - a(n-2) for n > 10.
>
> Chai Wah Wu, Mar 05 2021 (the generating function given with it falls too)

**False.** The record values of the Bessel function J_0 seem to come every 710 steps, because 710 is almost a multiple of 2*Pi. The tiny mismatch adds up: after 25732 the next record is not 26442 but only 129725.

*Why.* With a(9) = 172, a(10) = 882 the recurrence says a(9+k) = 172 + 710k for all k >= 0. By Hankel's formula J_0(x) = sqrt(2/(pi x)) * (cos(x - pi/4) + O(1/x)). As pi is irrational, the numbers 172 + 710k are dense modulo 2pi, so for infinitely many k the cosine is below -1/2 and J_0 is negative. But all terms must have J_0 > 0. So the recurrence is false, and so is the g.f. (denominator (x-1)^2 means the same).

First failure, by the program: a(45) = 25732, predicted a(46) = 26442, but J_0(26442) = -0.000000138; really a(46) = 129725. By hand: the s-th zero of J_0 is z + 1/(8z) - ... with z = (s-1/4)pi. For s = 8417, z = 33667pi/4 = 26441.9999671, so the zero is 26441.9999718 < 26442, and the next is about pi later. After an odd number of zeros J_0 is negative.

The pattern lasts so long because 710 = 226pi + 0.00006.

- Check: [`refuted/A046960_A046961.py`](refuted/A046960_A046961.py)
- Level: easy
- Follows from a known theorem: Three lines from two standard facts: Hankel's asymptotic formula for J_0 and the density of multiples of 710 modulo 2pi (pi irrational, Kronecker). Nothing in the entry contradicts the conjecture. One web search (record small positive values of J_0 at integers, 710, 355/113) found only the OEIS entries and no correction. The short argument without computation is mine; the program gives the exact p
- Does the check match the printed statement? The entry never states the selection rule. The program reads it as greedy (start at n = 1, take the next n with 0 < J_0(n) < all earlier values) and reproduces all 40 printed terms; I reran it and it passed. The program's header quotes only the recurrence, not the equivalent g.f., which falls with it. The disproof itself needs only that every term has J_0 > 0.


### A046961

[A046961](https://oeis.org/A046961): Bessel function Y_0(n) is a monotonically decreasing positive sequence.

> a(n) = 2*a(n-1) - a(n-2) for n > 9.
>
> Chai Wah Wu, Mar 05 2021 (the generating function given with it falls too)

**False.** The regular steps of 710 are interrupted after 25743: the next record is 26431 instead of 26453. The steps of 710 then resume and last until 77551, so the simple formula is false, but the pattern does not vanish at once.

*Why.* With a(8) = 183, a(9) = 893 the recurrence says a(8+k) = 183 + 710k for all k >= 0. By Hankel's formula Y_0(x) = sqrt(2/(pi x)) * (sin(x - pi/4) + O(1/x)). As pi is irrational, the numbers 183 + 710k are dense modulo 2pi, so Y_0 is negative at infinitely many of them. But all terms must have Y_0 > 0. So the recurrence and the equivalent g.f. are false.

First failure, by the program: a(44) = 25743, predicted a(45) = 26453. But Y_0(25743) = 0.0000218482, Y_0(26431) = 0.0000215820, Y_0(26453) = 0.0000218494. So 26453 is not even smaller, and 26431 comes first: a(45) = 26431.

By hand: Y_0(x) = sqrt(2/(pi x)) * sin(t) with t = x - pi/4 - 1/(8x) (errors far below what matters). Modulo 2pi, t = 0.00439347, pi - 0.00439754, 0.00445389 for x = 25743, 26431, 26453.

- Check: [`refuted/A046960_A046961.py`](refuted/A046960_A046961.py)
- Level: easy
- Follows from a known theorem: Same two standard facts as for A046960 (Hankel's asymptotic formula, pi irrational). Nothing in the entry contradicts the conjecture; the search made for A046960 also covered this one and found no correction.
- Does the check match the printed statement? Same remarks as for A046960: the greedy rule is the program's reading (0 < Y_0(n) < all earlier values, from n = 1) and reproduces all 39 printed terms; the g.f. is not mentioned in the program but is equivalent to the recurrence.


### A058764

[A058764](https://oeis.org/A058764): Smallest number x such that cototient(x) = 2^n.

> a(n) = (if n>1 then 3 else 4)*2^(n-1) = A007283(n-1) for n>1. (Conjectured.)
>
> M. F. Hasler, Nov 10 2016

**Proved.** Asked: is 3*2^(n-1) the smallest x with x - phi(x) = 2^n for every n > 1? Yes; for n = 0 and n = 1 the smallest values are 2 and 4.

*Why.* Let c(x) = x - phi(x). Claim: c(x) = 2^n implies 2x >= 3*2^n. Induction on n.

n = 0: c(1) = 0, so x >= 2. Let n >= 1. Then x >= 3 (c(2) = 1), so phi(x) is even, x is even, x = 2y.

- y even: phi(x) = 2*phi(y), so c(y) = 2^(n-1), and by induction 2y >= 3*2^(n-1).
- y odd: phi(x) = phi(y), so 2^n = 2y - phi(y). As n >= 1, y >= 3 and 2^n >= y+1 >= 4. So 4 | 2^n and phi(y) = 2y = 2 mod 4. Two odd primes dividing y would give 4 | phi(y), so y = p^k with p >= 3 and phi(y) >= 2y/3. Hence 2^n <= 4y/3 = 2x/3.

So a(n) >= 3*2^(n-1). For n >= 2, x = 3*2^(n-1) has phi(x) = 2^(n-1), c(x) = 2^n: equality. For n = 1: c(3) = 1, c(4) = 2, so a(1) = 4. Also a(0) = 2, as c(2) = 1.

- Check: [`Settled/A058764.lean`](Settled/A058764.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The Lean theorem covers all n >= 0 and both branches (at n = 0 the factor 2^(n-1) = 1/2 is read in the rationals), and separately a(n) = 3*2^(n-1) for n > 1. The minimum is taken over all natural numbers including 0, which changes nothing because 0 has cototient 0.


### A103225

[A103225](https://oeis.org/A103225): Number of Gaussian integers z with abs(z) < n and gcd(n,z)=1.

> Conjecture: a(n) < Pi*n^2.
>
> Bill McEachen, Aug 14 2025

**False.** For primes that stay prime in the Gaussian integers, a(n) is the number of lattice points inside a circle of radius n, minus one. That count usually stays below the area Pi*n^2, but at n = 6203 it exceeds it by about 11.

*Why.* Counterexample: n = 6203, a(n) = 120879728 > Pi*n^2 = 120879717.125...
6203 is prime and 6203 = 3 mod 4, so it stays prime in the Gaussian integers. If 0 < |z| < 6203, the norm of z is below 6203^2, the norm of 6203, so 6203 does not divide z and gcd(6203, z) = 1. Only z = 0 is excluded. (The entry itself notes that a(n) = A051132(n) - 1 for such n.) Hence a(6203) is the number of integer points strictly inside the circle of radius 6203, minus 1:
Sum_{x=-6202..6202} (2*floor(sqrt(6203^2 - 1 - x^2)) + 1) - 1 = 120879729 - 1.
Check in Python: from math import isqrt; n=6203; sum(2*isqrt(n*n-1-x*x)+1 for x in range(1-n,n))-1
6203 is the smallest counterexample: a(1) = 1 < Pi; for smaller primes n = 3 mod 4 the same count is below Pi*n^2; every other n > 1 has a Gaussian prime factor of norm at most n, and removing only its multiples from the points inside the circle already leaves fewer than Pi*n^2 (computed for every n).

- Check: [`refuted/A103225.py`](refuted/A103225.py)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program reproduces the first 31 printed terms from the definition and gets a(6203) by the argument above, not by testing every gcd. Its statement that 6203 is the smallest counterexample is checked only when it is run with the argument 'all'. I confirmed it with a separate program covering every n from 2 to 6203. The rest of the comment (dominant lines in the plot) is not part of the conjecture.


### A182336

[A182336](https://oeis.org/A182336): a(n) is the least m>=n, such that the Hamming distance D(n,m)=4.

> Conjecture: for n > 96, n + 1 <= a(n) <= 9n/8 + 1.
>
> Charles R Greathouse IV, Apr 25 2012

**Proved.** a(n) is the smallest number m >= n whose binary form differs from that of n in exactly 4 places. Greathouse conjectured in 2012 that n+1 <= a(n) <= 9n/8 + 1 for every n > 96, and this is now proved for all such n.

*Why.* Count binary places from 0. D(n,n)=0 gives a(n)>=n+1. For the upper bound find m with D(n,m)=4 and 0 < m-n <= n/8+1.

**Case 1: places 3, 4, 5 of n all hold 1.** Let p be the lowest place above them holding 0. Put 1 at p and 0 at p-1, p-2, p-3; then m-n = 2^(p-3). Places 3..p-1 hold 1, so n >= 2^p-8 and 2^(p-3) <= n/8+1.

**Case 2: otherwise.** Let c be the lowest of places 3, 4, 5 holding 0. Put 1 at c and 0 at places 3..c-1 (this adds 8), and flip the lowest 6-c digits: four changes in all.
- c > 3: at most two low digits flip, so 5 <= m-n <= 11 < n/8+1.
- c = 3: m-n = 15-2s > 0, s = n mod 8. If n >= 112, then 15 <= n/8+1. If 97 <= n <= 111, then n <= 103 (place 3 is 0), so s >= 1 and m-n <= 13 < n/8+1.

- Check: [`Settled/A182336.lean`](Settled/A182336.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. a(n) is defined as the least m >= n whose binary digits differ from those of n in exactly 4 places, and the bound is stated with the exact fraction 9n/8, for all n > 96. The Lean proof splits the cases differently (a machine check of the last six digits and of n = 97..111). The proof given here needs no machine check; I also tested its construction for every n up to 20000.


### A188570

[A188570](https://oeis.org/A188570): a(n) = coefficient of the term that is independent of sqrt(2) and sqrt(3) in the expansion of (1 + sqrt(2) + sqrt(3))^n.

> Conjecture: every prime divides a(n) for infinitely many n, and if K(p) = (k(1), k(2),...) is the maximal subsequence of indices n such that p divides a(n), then the difference sequence of K(p) is eventually periodic; indeed, K(p) is purely periodic for the first 6 primes, with respective period lengths 1,5,5,3,3,5 and these periods: p = 2: (4) | p = 3: (8, 1, 4, 3, 8) | p = 5: (9, 10, 1, 20, 20) | p = 7: (9, 9, 18) | p = 11: (10, 11, 43) | p = 13: (7, 21, 21, 7, 28)
>
> Clark Kimberling, Oct 23 2024

**False.** Clark Kimberling conjectured in 2024 that every prime divides infinitely many of the numbers a(n), where a(n) is the rational part of (1+sqrt(2)+sqrt(3))^n. This is false: the prime 23 divides none of them, because the numbers repeat modulo 23 with period 22 and no value in that cycle is 0.

*Why.* Counterexample: p = 23 divides no a(n).
Averaging over the four sign choices removes the terms with sqrt 2, sqrt 3, sqrt 6, so 4a(n) is the sum of (1 ± sqrt 2 ± sqrt 3)^n over all signs.
Mod 23, 5^2 = 2 and 7^2 = 3, so sqrt 2 -> 5, sqrt 3 -> 7 is a ring map from Z[sqrt 2, sqrt 3] to the field with 23 elements. The bases 1+5+7, 1-5+7, 1-5-7, 1+5-7 become 13, 3, 12, -1. Hence 4a(n) = T(n) + (-1)^n mod 23 with T(n) = 3^n + 12^n + 13^n.
3 = 7^2, 12 = 9^2, 13 = 6^2 mod 23, so their 11th powers are 1 (Fermat) and T has period 11. For n = 0..10, T(n) mod 23 is
3, 5, 0, 19, 20, 12, 8, 4, 16, 2, 3.
Neither 1 nor 22 occurs, so 4a(n) is never 0 mod 23.

- Check: [`Settled/A188570.lean`](Settled/A188570.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? The file refutes only the first clause, 'every prime divides a(n) for infinitely many n', by proving more: 23 divides no term at all. It does not address the second clause (eventually periodic differences). That clause is true for any prime dividing infinitely many terms, since a linear recurrence modulo p is eventually periodic. It also does not address the printed table of periods, which is mislabelled (see notes). a(n) is defined by a coordinate recursion, and the file proves that this is the


### A219431

[A219431](https://oeis.org/A219431): Logarithmic derivative of the g.f. of the overpartitions of n^2 (A219430).

> Conjecture: a(2*n+1) == 2 (mod 4), a(2*n) == 0 (mod 4).
>
> unsigned comment in the entry by Paul D. Hanna, Nov 19 2012

**Proved.** The question was whether the coefficients of the logarithmic derivative of the generating function for overpartitions of n^2 leave remainder 2 modulo 4 at odd positions and 0 at even positions. Yes; more precisely, a(n) and 2n leave the same remainder modulo 4 for every n >= 1.

*Why.* Let p(n) be the number of overpartitions of n: each partition of n counts 2^c times, c being its number of distinct part sizes. For n >= 1 only partitions with c = 1 matter mod 4. These are d+d+...+d with d dividing n, so p(n) = 2 tau(n) mod 4, where tau(n) counts the divisors of n. A square has an odd number of divisors, so g(n) = p(n^2) is 2 mod 4 for every n >= 1; g(0) = 1.

Hence F(x) = Sum g(n) x^n is congruent mod 4, coefficient by coefficient, to H(x) = 1 + 2x + 2x^2 + ... = (1+x)/(1-x). Both have integer coefficients and constant term 1, so 1/F = 1/H and F' = H' mod 4 too. Therefore, mod 4,

Sum_{n>=1} a(n) x^(n-1) = F'/F = H'/H = 1/(1+x) + 1/(1-x) = 2/(1-x^2) = 2 + 2x^2 + 2x^4 + ...

So a(n) is 2 mod 4 for odd n and 0 mod 4 for even n >= 2.

- Check: [`Settled/A219431.lean`](Settled/A219431.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. a(n) is the coefficient of x^(n-1) in G'/G, where G is the generating function of A219430 built from genuine overpartitions. One harmless addition: the even case is stated for n >= 1, because the entry starts at offset 1 and has no a(0).


### A221130

[A221130](https://oeis.org/A221130): a(n) = 2^(2*n - 1) + n.

> Conjecture: a(n) = the smallest numbers w such that numbers w, w+1, ..., w+k-1 for k=1..n are numbers of form h*2^m + m, where 1 <= h < 2^m, m = natural number (see A221129).
>
> Jaroslav Krizek, Jan 02 2013 (author of the entry; the comment itself is unsigned)

**Proved.** The entry asked whether 2^(2n-1)+n is the smallest w for which w, w+1, ..., w+n-1 can all be written as h*2^m + m with 1 <= h < 2^m. It is, for every n >= 1.

*Why.* Call m an exponent of N if N = h*2^m + m with m >= 1 and 1 <= h < 2^m.

**The run exists.** For i = 0..n-1: 2^(2n-1)+n+i = 2^(n-1-i)*2^(n+i) + (n+i), and 1 <= 2^(n-1-i) < 2^(n+i).

**Step.** If N has exponent m and N+1 has exponent m', then m < m'. Suppose m' <= m. Subtracting the representations, m+1-m' = h'*2^m' - h*2^m. This is positive and divisible by 2^m', so m >= 2^m' + m' - 1 >= 2m'. But also 2^m <= h*2^m < h'*2^m' < 2^(2m'), so m < 2m', a contradiction.

**No earlier run.** Let w, ..., w+n-1 all have exponents, and let e be an exponent of w. By the step, w+n-1 has an exponent M >= e+n-1. So w+n-1 >= 2^M + M, which gives w >= 2^(e+n-1) + e. But w < 2^(2e) + e. Hence n-1 < e, so e >= n and w >= 2^(2n-1) + n.

- Check: [`Settled/A221130.lean`](Settled/A221130.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, for every n >= 1. The loose wording 'w, w+1, ..., w+k-1 for k=1..n' is read as: all of w, ..., w+n-1 have the form. This is the only sensible reading and matches the entry's example. 'Natural number' is taken as m >= 1; allowing m = 0 changes nothing, since 1 <= h < 2^0 is impossible.


### A231548

[A231548](https://oeis.org/A231548): Numbers n such that 2*n - 1 < sigma(n) - sigma(n-2).

> Conjecture: there are no numbers n such that antisigma(n) < antisigma(n-3).
>
> Jaroslav Krizek (entry author, Nov 12 2013)

**False.** The conjecture says the sum of the non-divisors of n never drops when you go from n-3 to n. It does drop at n = 332640, by about ten thousand, because that number has unusually many divisors. This is the first time it happens.

*Why.* **Counterexample:** n = 332640.

As antisigma(n) = n(n+1)/2 - sigma(n), the inequality antisigma(n) < antisigma(n-3) means sigma(n) - sigma(n-3) > n+(n-1)+(n-2) = 3n-3 = 997917.

- 332640 = 2^5·3^3·5·7·11, sigma = 63·40·6·8·12 = 1451520.
- 332637 = 3·110879; 110879 is prime (no prime up to 331 divides it, and 333^2 = 110889 is larger), sigma = 4·110880 = 443520.

The difference is 1008000 > 997917. So antisigma(332640) = 55323399600 < 55323409683 = antisigma(332637).

**Why it had to fail.** For any shift s choose a multiple Q of s with sigma(Q)/Q > s + sigma(s)/s (sigma(Q)/Q is unbounded, and it never decreases when Q is replaced by a multiple of Q). By Dirichlet there are infinitely many primes p > s with Q/s dividing p+1. Then n = s(p+1) is a multiple of Q, so sigma(n) >= n·sigma(Q)/Q, while sigma(n-s) = sigma(sp) = sigma(s)(p+1) = n·sigma(s)/s. The difference exceeds sn, so antisigma(n) < antisigma(n-s). Here s = 3, Q = n, p = 110879.

That there are infinitely many counterexamples also follows at once from a theorem of A. Schinzel (On functions phi(n) and sigma(n), Bull. Acad. Polon. Sci. Cl. III 3 (1955), 415-419): for every d, the d-tuples of ratios of consecutive values of sigma are dense in [0,infinity)^d. Three consecutive ratios above 3 give sigma(n) > 27·sigma(n-3) >= 27(n-3), hence sigma(n) - sigma(n-3) > 26(n-3) > 3n-3 for n >= 4.

- Check: [`refuted/A231548.py`](refuted/A231548.py)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program computes antisigma as n(n+1)/2 - sigma(n), tests every n from 4 to 332640 (n-3 must be at least 1), finds 332640 as the only and therefore smallest counterexample in that range, and recomputes both values directly from the definition. I reran it (about one second of computing time) with the same result.


### A237930

[A237930](https://oeis.org/A237930): a(n) = 3^(n+1) + (3^n-1)/2.

> Conjecture: This sequence contains no prime factors p == {11, 13, 23, 61 71, 73} (mod 84).
>
> Klaus Purath, Apr 13 2020

**Proved.** Klaus Purath asked in 2020 whether a number of the form 3^(n+1) + (3^n - 1)/2 = (7*3^n - 1)/2 can have a prime factor that leaves remainder 11, 13, 23, 61, 71 or 73 on division by 84. It never can; the proof uses quadratic reciprocity and excludes every divisor in these classes, not only primes.

*Why.* a(n) = (7*3^n - 1)/2, so 7*3^n = 2a(n) + 1. Let a prime p in one of the six classes divide a(n). Then 7*3^n = 1 mod p, so 7*3^n is a nonzero square mod p.
Quadratic reciprocity: 3 is a square mod p iff p = ±1 mod 12; 7 is a square mod p iff p = ±1, ±3, ±9 mod 28.
The classes 11, 13, 23, 61, 71, 73 mod 84 are 11, 1, 11, 1, 11, 1 mod 12, so 3 is a square. Mod 28 they are 11, 13, 23, 5, 15, 17, that is ±5, ±11, ±13, so 7 is not a square.
Then 7*3^n is (non-square)*(square)^n, a non-square: contradiction.

- Check: [`Settled/A237930.lean`](Settled/A237930.lean)
- Level: easy
- Follows from a known theorem: It is quadratic reciprocity for 3 and 7 applied to 7*3^n = 2a(n) + 1. The formula a(n) = (7*3^n - 1)/2 is already in the entry (Eric W. Weisstein, Mar 13 2018), but nobody there draws the consequence. The six listed classes are exactly those where 3 is a square and 7 is not. No web search was made for this easy result.
- Does the check match the printed statement? Yes, for all n >= 0 and all primes p. The missing comma in '61 71' is read as 61, 71. The file proves slightly more: no divisor of a term, prime or not, lies in these six classes.


### A295520

[A295520](https://oeis.org/A295520): a(n) is the least k >= 0 such that n XOR k is prime (where XOR denotes the bitwise XOR operator).

> Empirically, for any k > 1, a(2*k+1) = a(2*k)-1.
>
> Rémy Sigrist, Nov 23 2017 (entry author and date; the line itself is unsigned)

**Proved.** Let a(n) be the smallest k >= 0 for which n XOR k is prime. The entry reported, from numerical evidence only, that a(2k+1) = a(2k) - 1 for every k > 1; this is now proved.

*Why.* Let N = 2k with k > 1 and 2^t <= N < 2^(t+1), so t >= 2. Let j = a(N), the least j with N XOR j prime.

**j is odd.** By Bertrand's postulate there is a prime p with 2^t < p < 2^(t+1). N and p have the same leading bit, so q = N XOR p is below 2^t, and N XOR q = p is prime. Hence j <= q < 2^t. So N XOR j still contains the bit 2^t; it is a prime >= 4, hence odd. As N is even, j is odd.

**From N to N+1.** Since N+1 = N XOR 1, a number i works for N+1 exactly when i XOR 1 works for N. As j is odd, j-1 = j XOR 1 works for N+1. If some i < j-1 worked for N+1, then i XOR 1 <= i+1 < j would work for N, impossible. Hence a(N+1) = j-1 = a(N)-1.

- Check: [`Settled/A295520.lean`](Settled/A295520.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The range k > 1 is the entry's (the formula is false for k = 0 and k = 1, where the pairs are 2,2 and 0,0). Lean states it in the integers, so that the minus sign is an ordinary subtraction, and compares 85 terms with the data.


### A317587

[A317587](https://oeis.org/A317587): a(n) is the smallest number m > n such that Sum_{k=1..n-1} k^(m-1) == n-1 (mod m).

> Conjecture: If p is a prime, then odd a(p) is the next prime after p.
>
> Thomas Ordowski, Aug 06 2018

**False.** For a prime p, the conjecture says that whenever a(p) is odd it must be the next prime after p. For p = 198139 the value is 198151, which is odd but equals 19 times 10429. This is the smallest prime where the rule fails.

*Why.* p = 198139 is prime, a(p) = 198151 = 19*10429 is odd and composite; the next prime is 198173. Let T(m) = sum of k^(m-1) for k = 1..198138; wanted: T(m) = 198138 mod m.

Every smaller m fails:
- m even: T is odd (99069 odd k), 198138 is even.
- 198141, 198147, mod 3: T = 132092 = 2, not 0.
- 198143, mod 11: T = 1^2+...+6^2 = 3, not 6.
- 198145, mod 5: T = 158511 = 1, not 3.
- 198149, mod 7: T = 1^4+2^4+3^4 = 0, not 3.

m = 198151 works:
- mod 19: exponent 198150 = 6 mod 18, full periods give 0, 198138 = 6 mod 19, so T = 1+7+7+11+7+11 = 44 = 6.
- mod 10429 (prime): exponent = 18 mod 10428, full periods give 0. The k missing up to m-1 are m-12, ..., m-1, so T = -(1^18+...+12^18) = -13, as 1^18+...+12^18 = 33353093485542960350 = 13. And 198138 = m-13.

- Check: [`refuted/A317587.py`](refuted/A317587.py)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes: same rule as the entry's PARI program, and the program reproduces the 69 printed terms. The program does not claim that p = 198139 is the smallest counterexample, and it should not be called that: my quick scan found none among primes below 76333, the range from there to 198139 was not scanned.


### A340991

[A340991](https://oeis.org/A340991): Triangle T(n,k) whose k-th column is the k-fold self-convolution of the primes; triangle T(n,k), n>=0, 0<=k<=n, read by rows.

> Conjecture: row polynomials are x*R(n,1) for n > 0 where R(n,k) = R(n-1,k+1) + x*R(n-1,1)*R(1,k) for n > 1, k > 0 with R(1,k) = prime(k) for k > 0. The same recursion seems to work for self-convolution of any other sequence.
>
> Mikhail Kurkov, Apr 05 2025

**Proved.** Mikhail Kurkov asked whether a simple recursion gives the row polynomials of the triangle whose k-th column is the k-fold self-convolution of the primes, and whether it works for other sequences. It does, for every starting sequence with values in a commutative ring.

*Why.* Write p(j) for prime(j) (any sequence works), P = Sum_{j≥1} p(j)z^j, and W_n = Sum_k T(n,k)x^k = [z^n] Sum_{k≥0} (xP)^k (T(n,k) = 0 for k > n).

(1) Sum (xP)^k = 1 + xP · Sum (xP)^k gives W_0 = 1 and W_n = x · Sum_{i=0..n-1} p(n-i)W_i for n ≥ 1.

(2) R(n,k) = p(n+k-1) + x · Sum_{i=1..n-1} R(i,1)p(n+k-1-i). Induction: n = 1 is the definition. Step: in R(n+1,k) = R(n,k+1) + x R(n,1)p(k) insert (2) for R(n,k+1); the last summand is the missing term i = n, as p(n+k-n) = p(k).

Put k = 1 in (2) and V_n = x R(n,1): V_n = x(p(n) + Sum_{i=1..n-1} p(n-i)V_i). Since W_0 = 1, (1) is the same recursion for W_n. By induction W_n = V_n = x R(n,1) for all n ≥ 1. Primes were never used.

- Check: [`Settled/A340991.lean`](Settled/A340991.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, both sentences: the statement for the primes, and the statement for an arbitrary sequence, with values in any commutative ring. T(n,k) is the coefficient formula printed in the entry, and the file proves that its R satisfies exactly the stated recursion. Values at k = 0 exist in Lean but are never used.


### A364919

[A364919](https://oeis.org/A364919): a(0) = 1; a(n) is the smallest number m not already in the sequence such that rad(m) divides A019565(n).

> Conjecture: permutation of natural numbers.
>
> Michael De Vlieger, Aug 30 2023 (entry author and date; the line itself is unsigned)

**Proved.** The sequence starts with a(0) = 1, and a(n) is then the smallest unused positive integer whose prime factors all lie in the set of primes selected by the binary digits of n. The entry conjectured that it is a permutation of the natural numbers; it is now proved that every positive integer appears exactly once.

*Why.* Write P(n) = A019565(n), the product of the primes selected by the 1s in the binary form of n.

For n >= 1 some prime p divides P(n), and all powers of p are candidates, so a(n) is always defined. By the rule no value repeats. It remains to show that every m >= 1 occurs.

Suppose m never occurs. Choose K >= 1 so that all primes dividing m are among the first K primes. For j >= K take n = 2^j - 1. Its binary form is j ones, so P(n) is the product of the first j primes and rad(m) divides P(n). As m is never used, it is a candidate at this step. The rule takes the smallest candidate, and that is not m, so a(n) < m.

This happens for infinitely many n, and the values a(n) are all different. But only m-1 positive integers are smaller than m. Contradiction.

So every positive integer occurs exactly once.

- Check: [`Settled/A364919.lean`](Settled/A364919.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. "Permutation of natural numbers" is read as: every value is positive, none repeats, and every positive integer occurs. (The entry has offset 0 and a(0) = 1, so the map goes from 0, 1, 2, ... onto 1, 2, 3, ....) The candidate m is required to be positive, and the file proves that a candidate always exists.


### A389000

[A389000](https://oeis.org/A389000): Smallest k such that the sums of digits of k and k^2 in base 10 are both divisible by n or a(n) = -1 if no such k exists.

> Conjecture: a(9*m+5) = 2*10^(2*m+1)-1 for m >= 0.
>
> Chai Wah Wu, Oct 01 2025

**Proved.** Asked: for n = 9m+5, is 199...9 (a 1 followed by 2m+1 nines) the smallest positive k such that n divides the digit sums of both k and k^2? Yes, for every m >= 0.

*Why.* Let n = 9m+5, d = 2m+1, K = 2*10^d - 1 = 19...9, s = digit sum.

K works: s(K) = 9d+1 = 18m+10 = 2n, and K^2 = 4*10^(2d) - 4*10^d + 1 = 39...960...01 (d-1 nines, d-1 zeros) has s(K^2) = 9d+1 = 2n too.

Nothing smaller works: let 0 < k < K have both digit sums divisible by n. Then s(k) <= 9d (if k has d+1 digits, it starts with 1 and some later digit is below 9). As 9d < 2n, s(k) = n. Modulo 9 every number equals its digit sum, so k = 5 and k^2 = 25 = 7. Write s(k^2) = j*n; then 5j = 7 mod 9, so j = 5 mod 9, j >= 5, and s(k^2) >= 5n = 45m+25. But k^2 < 4*10^(4m+2), so s(k^2) <= 3 + 9(4m+2) = 36m+21. Contradiction.

(m = 0: 19 and 19^2 = 361.)

- Check: [`Settled/A389000.lean`](Settled/A389000.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, for all m >= 0, including the convention a(n) = -1 when no k exists. One thing is made explicit: k must be positive. The entry does not say so, but its data show it is meant (k = 0 would satisfy the condition trivially). The entry's other open question (does digsum(a(n))/n depend only on n mod 9) is not treated.


### A129455

[A129455](https://oeis.org/A129455): An analog of Pascal's triangle based on A129454. T(n, k) = A129454(n+1)/(A129454(n-k+1)*A129454(k+1)).

> It appears that the T(n,k) are always integers. This would follow from the conjectured prime factorization given in A129454. Calculation suggests that the binomial coefficients C(n,k) divide T(n,k) and that T(n,k)/C(n,k) are perfect sixth powers.
>
> Peter Bala, Apr 16 2007 (author of the entry; the comment itself is unsigned)

**Proved.** Build a triangle like Pascal's, but with factorials replaced by the products of gcd(i,j,k) over all i, j, k up to n. It is now proved that every entry is divisible by the ordinary binomial coefficient C(n,k) and that the quotient is always a perfect sixth power; that the entries are whole numbers was already known from a 2025 paper.

- Check: [`Settled/A129455.lean`](Settled/A129455.lean)
- Earlier proof: nothing found in a short search
- Partly known before, or close to known work: PART ONLY (the first sentence, 'T(n,k) are always integers'): Wanli Ma, 'Generalized factorials characterized by Dirichlet convolution', arXiv:2509.13354 (Sep 2025), https://arxiv.org/abs/2509.13354, linked from A092287. Page 7 extends the gcd-product formula to every q >= 1: the product of gcd(j1,...,jq) over 1 <= j1,...,jq <= n equals the product over primes p of p^(sum_i floor(n/p^i)^q). Theorem 2.5 shows that such generalized factorials have integer binomial coefficients. The case q = 3 is the integrality of T(n,k), and also the factorisation conjectured in A129454.


### A178375

[A178375](https://oeis.org/A178375): The greatest common prime divisor of A000032(n)-1 and A001608(n), or 1 if no such divisor exists.

> Conjecture: Records of the sequence are consecutive primes.
>
> Vladimir Shevelev, May 26 2010

**False.** The records were expected to run through all primes in order. At n = 411 the prime 1231 divides both Lucas(411)-1 and Perrin(411), so the record jumps from 409 straight to 1231 and skips 419 and many others.

*Counterexample.* n = 411: the prime 1231 divides both Lucas(411)-1 and Perrin(411), so a(411) = 1231, while all earlier terms are at most 409. The record after 409 is therefore 1231 and not 419.

- Check: [`refuted/A178375.py`](refuted/A178375.py)
- Earlier disproof: nothing found in a short search


### A226838

[A226838](https://oeis.org/A226838): E.g.f.: exp( Sum_{n>=1} x^(n^2) / n^n ).

> a(n) == 1 (mod 6) (conjecture - valid up to n=1024; if true for n>=0, why?).
>
> Paul D. Hanna, Jun 19 2013 (the line is unsigned; he is the author of the entry)

**Proved.** Paul D. Hanna asked in 2013 whether the numbers a(n) defined by exp(x + x^4/2^2 + x^9/3^3 + ...) = sum of a(n)*x^n/n! always leave remainder 1 when divided by 6, and why; he had checked n up to 1024. They do for every n >= 0, because a(0) = 1 and a(n+1) always differs from a(n) by a multiple of 6.

- Check: [`Settled/A226838.lean`](Settled/A226838.lean)
- Earlier proof: nothing found in a short search


### A354062

[A354062](https://oeis.org/A354062): a(n) = Li(-2^n, 1/3), where Li(n, z) is the polylogarithm function.

> Conjecture: for k >= 0, a(n) is divisible by 2^2^k+1 = A000215(k) for all n >= 2^max{k,1}.
>
> Jianing Song, May 17 2022

**False.** Jianing Song conjectured in 2022 that a(n), the sum of j^(2^n)/3^j over j >= 1, is divisible by the Fermat number 2^(2^k)+1 for every k >= 0 and every n >= 2^max(k,1). This is false: for k = 5 and n = 32, a(32) is not divisible by 641, which is a prime factor of 2^32+1.

- Check: [`Settled/A354062.lean`](Settled/A354062.lean)
- Earlier proof: nothing found in a short search


### A370461

[A370461](https://oeis.org/A370461): Minimum diameter of a Cayley digraph on the cyclic group Z_n with two generators.

> Empirical: For n<>3, the value of a(n) is either floor(sqrt(3n))-1 or floor(sqrt(3n)) (A202304).
>
> Miquel A. Fiol, Mar 18 2024

**False.** Put n points on a circle and allow two step sizes. With the best choice of steps, a(n) is the number of steps needed to reach the hardest point. The comment says this number is always one of two values given by a simple formula. I tried every pair of step sizes for every n up to 470. The formula works each time except for n = 3, which the comment already excludes, and n = 463, where the best possible is 38 but the formula allows only 36 or 37. So the comment is wrong. Network researchers had already published larger numbers that break it, for example 2176 and 3316, so this is a correction and not a new discovery.

*Counterexample.* n = 463: a(463) = 38, but floor(sqrt(3*463)) = floor(sqrt(1389)) = 37. Later exceptions: 502, 677, 853, 856, 873, 963, 1073, ...; at n = 3316 the value is 101 = floor(sqrt(3n)) + 2.

- Check: [`Settled/A370461_refuted.lean`](Settled/A370461_refuted.lean)
- Earlier proof: not searched


### A376360

[A376360](https://oeis.org/A376360): Positions of numbers in A007961 that end in 3.

> Conjecture: {a(n+1) - a(n) : n >= 1} = {4,5,6,7,8,9,10,11,13}. It has been checked that a(n+1) - a(n) is not 12 for 1<=n<=300000.
>
> Clark Kimberling, Sep 25 2024

**False.** Among numbers whose base-of-squares representation ends in 3, a gap of 12 was believed never to occur. It first occurs between 336391 and 336403, and the gaps grow without bound.

*Counterexample.* a(65603) = 336391 and a(65604) = 336403 differ by 12. Later differences outside the set: 14 (1830598, 1830612) and 16 (starting at 1833303).

- Check: [`Settled/A376360_refuted.lean`](Settled/A376360_refuted.lean)
- Earlier disproof: nothing found in a short search


### A384350

[A384350](https://oeis.org/A384350): Number of subsets of {1..n} containing at least one element that is a sum of distinct non-elements.

> Conjecture: Also the number of subsets of {1..n} such that it is possible in more than one way to choose a disjoint family of strict integer partitions, one of each element.
>
> unsigned in the entry; entry author Gus Wiseman, Jun 05 2025

**Proved.** Count the subsets of {1..n} in which some element is a sum of distinct numbers missing from the subset. The conjecture was that this equals the number of subsets whose elements can be written, in more than one way, as sums of distinct positive integers with no number used twice overall. This is now proved for every n, and the two conditions in fact pick out exactly the same subsets.

- Check: [`Settled/A384350.lean`](Settled/A384350.lean)
- Earlier proof: nothing found in a short search


### A398259

[A398259](https://oeis.org/A398259): a(1)=0; for n>=2, let s = digit sum of a(n-1); if s=a(m) for some m < n-1, let m be the greatest such index and set a(n)=n-1-m; otherwise set a(n) = 0.

> Among the first 10^6 terms there are 26 zeros, see A398307. No further zero was found through n=10^6. It is conjectured that these are all the zeros.
>
> Bence Bernáth, Jul 2026 (author of the sequence; repeated in A398307: "There are no further terms between 541 and 10^6. It is conjectured this list is complete.")

**False.** The author checked the first million terms, found 26 zeros and guessed there are no more. There are more: the 27th zero comes at position 700000442, because the term before it, 699999999, has digit sum 78 and 78 had never appeared in the sequence. More zeros follow, at least 127 by position 1000000631. So the list in A398307 is incomplete too.

*Counterexample.* a(700000442) = 0 is a 27th zero. It follows a(700000441) = 699999999, whose digit sum 78 is not an earlier term of the sequence.

- Check: [`refuted/A398259.cpp`](refuted/A398259.cpp)
- Earlier proof: not searched


### A026002

[A026002](https://oeis.org/A026002): a(n) = T(n,n+2), where T = Delannoy triangle (A008288).

> Conjecture: define an infinite array to have m(n,1) = m(1,n) = n*(n-1)+1 in the first row and column, and m(i,j) = m(i,j-1) + m(i-1,j-1) + m(i-1,j); then m(n,n) = a(n).
>
> J. M. Bergot, Apr 24 2013

**Proved.** J. M. Bergot conjectured that an array with n(n-1)+1 in its first row and column, filled by the rule west + north-west + north, has this sequence (the Delannoy numbers two steps off the diagonal) on its main diagonal. This is now proved for all n >= 1: the array is the average of two shifted Delannoy arrays.

*Why.* Let D(i,j), i,j >= 0, be the Delannoy numbers: D(i,0) = D(0,j) = 1 and D(i,j) = D(i,j-1) + D(i-1,j-1) + D(i-1,j). They are symmetric, D(1,j) = 2j+1, and D(2,j) = 2j^2+2j+1 because D(2,j+1) - D(2,j) = D(1,j) + D(1,j+1) = 4j+4. The entry counts rows and columns from 1, so a(n) = D(n-1,n+1): 1, 7, 41, ...

For i,j >= 1 put E(i,j) = (D(i+1,j-1) + D(i-1,j+1))/2.

- **Rule.** For i,j >= 2 neither summand lies on the border of D, so both obey the rule, and so does their average E.
- **Border.** E(1,n) = (D(2,n-1) + D(0,n+1))/2 = (2(n-1)^2 + 2(n-1) + 2)/2 = n(n-1)+1, and E(n,1) = E(1,n) by symmetry.

Border and rule determine the whole array, so m = E. On the diagonal the two summands are equal by symmetry, hence m(n,n) = D(n-1,n+1) = a(n).

- Check: [`Settled/A026002.lean`](Settled/A026002.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The Lean file numbers rows and columns of the Delannoy array from 1, as the entry does (offset 1, first term T(1,3) = 1), and checks the first nine terms. It shows that its array m has the prescribed border and recurrence, then proves m(n,n) = a(n) for all n >= 1.


### A103528

[A103528](https://oeis.org/A103528): a(n) = Sum_{k = 1..n-1 such that n == k (mod 2^k)} 2^(k-1).

> Conjecture: a(n) = (b(n) - b(n-1) - 1)/2 for n > 1 where b(n) = Sum_{k=0..A000523(n)} c(n-k, k) and c(n, m) = n - (n mod 2^m) with a(1) = 0.
>
> Mikhail Kurkov, Jun 01 2022

**Proved.** Mikhail Kurkov conjectured that the sum of 2^(k-1) over all k < n with n == k (mod 2^k) equals (b(n) - b(n-1) - 1)/2 for n > 1, where b(n) adds up the numbers n-k rounded down to multiples of 2^k for k = 0 to floor(log2 n). This is now proved as an exact identity, with no truncated subtraction or division.

*Why.* c(y,k) is the largest multiple of 2^k not above y. So for y ≥ 1, c(y,k) - c(y-1,k) is 2^k if 2^k divides y, else 0.

Let n ≥ 2 and L = floor(log2 n), so L < n and b(n) = Sum_{k=0..L} c(n-k,k).

Also b(n-1) = Sum_{k=0..L} c(n-1-k,k): this is the definition if floor(log2(n-1)) = L; otherwise n = 2^L and the one extra term c(2^L-1-L, L) is 0, because 0 ≤ 2^L-1-L < 2^L.

Subtract term by term with y = n-k ≥ 1: b(n) - b(n-1) is the sum of 2^k over those k in 0..L for which 2^k divides n-k. The term k = 0 gives 1.

In a(n), k runs over 1..n-1 with 2^k dividing n-k. As n-k ≥ 1, this forces 2^k ≤ n-k < n, so k ≤ L. The same k ≥ 1 occur in both sums, so b(n) - b(n-1) = 1 + 2a(n).

a(1) = 0 is an empty sum.

- Check: [`Settled/A103528.lean`](Settled/A103528.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The Lean statement is a(1) = 0 together with the identity for every n > 1, written in rational numbers so nothing is truncated. b and c use natural-number subtraction, but n-k ≥ 1 for all k ≤ floor(log2 n), so it is never cut off.


### A133907

[A133907](https://oeis.org/A133907): Least prime number p such that binomial(n+p, p) mod p = 1.

> Conjecture: a(n) is the smallest prime p such that Sum_{k=1..n} k^(p-1) == n (mod p). Thus a(n) >= A317358(n).
>
> Thomas Ordowski, Jul 29 2018

**Proved.** Asked: is the least prime p with binomial(n+p,p) = 1 mod p also the least prime p with 1^(p-1) + ... + n^(p-1) = n mod p? Yes, because each condition holds exactly when p divides floor(n/p).

*Why.* Let p be prime and t = floor(n/p), the number of multiples of p among 1..n.

**Binomial.** binomial(n+p,p) = (n+1)(n+2)...(n+p)/p!. Exactly one factor is a multiple of p, namely p(t+1). The other p-1 factors run through all nonzero residues, so their product is (p-1)! mod p. Cancel p, then the invertible (p-1)!: binomial(n+p,p) = t+1 (mod p). So the condition defining a(n) is: p divides t.

**Power sum.** By Fermat, k^(p-1) = 1 (mod p) if p does not divide k, and 0 otherwise. So the sum over k = 1..n is n-t (mod p), and it is congruent to n exactly when p divides t.

Both conditions select the same primes, so the smallest ones agree. One exists, since every prime p > n has t = 0.

**"Thus".** A317358(n) is the smallest integer k > 1, prime or not, satisfying the power sum condition. The prime a(n) is one such k, so a(n) >= A317358(n).

- Check: [`Settled/A133907.lean`](Settled/A133907.lean)
- Level: easy
- Follows from a known theorem: Half of it is already in the entry: the second comment says a(n) is the least prime p such that p divides floor(n/p) or p > n (this is Lucas' theorem), and Robert Israel's 2017 program uses it. The other half is Fermat's little theorem. The entry does not put the two together. A317358 also states the inequality a(n) <= A133907(n) as a plain remark. No web search was made.
- Does the check match the printed statement? The first sentence is proved exactly, for all n >= 0 (the entry starts at n = 1). The second sentence, 'Thus a(n) >= A317358(n)', is not in the Lean theorem. It follows immediately from the definition of A317358, as shown in the proof above.


### A164012

[A164012](https://oeis.org/A164012): Zero together with row 12 of the array in A163280.

> Conjecture: a(n) = A119412(n), n > 36.
>
> R. J. Mathar, Jul 31 2010

**Proved.** R. J. Mathar conjectured that for every n > 36 the 12th smallest number whose largest divisor not exceeding its square root is n equals n*(n+11). This is now proved for all n > 36.

*Why.* Let n > 25 (the entry asks only for n > 36). Column n of A163280 lists the j whose largest divisor d with d^2 <= j is n. Such j are multiples nm with m >= n, so the candidates are n^2, n(n+1), n(n+2), ...

**Claim:** for 0 <= i <= 11, j = n(n+i) is in column n. If not, j has a divisor d = n+a with a >= 1 and d^2 <= j. Then j/d >= d, so j/d = n+b with b >= a, and (n+a)(n+b) = n(n+i) gives

ab = n(i-a-b).

The left side is positive, so a+b <= i-1 <= 10 and ab <= 25; but the right side is at least n > 25. Contradiction.

So the first twelve candidates all belong to the column, and its 12th number is n(n+11) = A119412(n).

The bound 25 is best possible: 25·36 = 30·30 is missing from column 25, so a(25) = 925, not 900.

- Check: [`Settled/A164012.lean`](Settled/A164012.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The range n > 36 is the entry's, A119412(n) is written out as n(n+11), and the array is built from the description in A163280 (column n = numbers whose largest divisor at most the square root is n; row 12 = the twelfth of them). The first 17 terms are compared with the data.


### A182614

[A182614](https://oeis.org/A182614): Least k such that floor(k/r^n)=n, where r = golden ratio = (1+sqrt(5))/2.

> a(n) = 2*a(n-1) + 2*a(n-2) - 4*a(n-3) - 2*a(n-4) + 2*a(n-5) + a(n-6) for n > 6. G.f.: x*(-2*x^4 + 2*x^3 + 3*x^2 - 2*x - 2)/((x - 1)*(x + 1)*(x^2 + x - 1)^2).
>
> Chai Wah Wu, Jan 12 2023

**Proved.** a(n) is the smallest whole number k for which k divided by the n-th power of the golden ratio, rounded down, equals n. Wu's 2023 recurrence (for all n > 6) and generating function are now proved, because a(n) equals n times the n-th Lucas number, plus 1 when n is odd.

*Why.* floor(k/r^n) = n means n*r^n <= k < (n+1)*r^n. For n >= 1 this interval has length r^n > 1, so a(n) is n*r^n rounded up.

Let L(n) = r^n + (-1/r)^n (Lucas numbers). Then n*r^n = n*L(n) - (-1)^n * n/r^n. Here 0 < n/r^n < 1, because r^n > n by induction: r > 1, and r^(n+1) = r^n + r^(n-1) >= r^n + 1 > n + 1. Hence, for n >= 1, a(n) = n*L(n) for even n and a(n) = n*L(n) + 1 for odd n. Put a(0) = 0, which fits the same formula.

n*L(n) satisfies the recurrence with characteristic polynomial (x^2-x-1)^2, and the parity term 0, 1, 0, 1, ... the one with x^2-1. So a(n) satisfies the one with (x^2-1)(x^2-x-1)^2 = x^6 - 2x^5 - 2x^4 + 4x^3 + 2x^2 - 2x - 1. This is the conjectured recurrence, and it holds for all n >= 6 (for n = 6 with a(0) = 0).

G.f.: the printed denominator is -(1 - 2x - 2x^2 + 4x^3 + 2x^4 - 2x^5 - x^6). Times 2x + 6x^2 + 13x^3 + 28x^4 + 56x^5 + 108x^6 + ... it gives -2x - 2x^2 + 3x^3 + 2x^4 - 2x^5, the printed numerator. The coefficients from x^6 on vanish by the recurrence for n >= 6; for x^6 this reads 108 = 2*56 + 2*28 - 4*13 - 2*6 + 2*2 + 0.

- Check: [`Settled/A182614.lean`](Settled/A182614.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes: the recurrence for all n > 6 and the generating function (offset 1, constant term 0). The generating function is stated multiplied out (series times denominator = numerator), which is equivalent because the denominator has constant term -1.


### A203165

[A203165](https://oeis.org/A203165): (n-1)-st elementary symmetric function of the first n terms of the periodic sequence (3,4,1,2,3,4,1,2,...).

> Conjecture: G.f. x*(1+7*x+19*x^2+50*x^3+126*x^4+432*x^5+144*x^6) / (-1+24*x^4)^2 with a(n) = 48*a(n-4)-576*a(n-8).
>
> R. J. Mathar, Jul 02 2013

**Proved.** Take the first n terms of 3,4,1,2,3,4,1,2,... and add up all products of n-1 of them. Mathar's 2013 conjectures that these sums satisfy a(n) = 48a(n-4) - 576a(n-8), here proved for all n >= 9, and have the stated generating function are now proved.

*Why.* Let c_1, c_2, ... be 3,4,1,2,3,4,1,2,..., let P(n) be the product of the first n terms and H(n) = 1/c_1 + ... + 1/c_n. The (n-1)-st elementary symmetric function leaves out one factor at a time, so a(n) = P(n)H(n).

Any four consecutive terms have product 24 and reciprocal sum 1/3+1/4+1+1/2 = 25/12. So P(n+4) = 24P(n) and

a(n+4) = 24P(n)(H(n) + 25/12) = 24a(n) + 50P(n).

Used twice: a(n+8) = 24a(n+4) + 24·50P(n) = 24a(n+4) + 24(a(n+4) - 24a(n)) = 48a(n+4) - 576a(n) for n >= 1.

**Generating function.** (-1+24x^4)^2 = 1 - 48x^4 + 576x^8, so in G(x)(-1+24x^4)^2 all coefficients from x^9 on vanish. From a(1..8) = 1, 7, 19, 50, 174, 768, 1056, 2400 the first eight are 1, 7, 19, 50, 174-48 = 126, 768-336 = 432, 1056-912 = 144, 2400-2400 = 0: the stated numerator.

- Check: [`Settled/A203165.lean`](Settled/A203165.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The quotient is written multiplied out, G(x) times (-1+24x^4)^2 = numerator, which is equivalent because the denominator has constant term 1. The entry gives no range for the recurrence; Lean proves it for all n >= 9, the first n for which a(n-8) exists.


### A210196

[A210196](https://oeis.org/A210196): Triangle of coefficients of polynomials v(n,x) jointly generated with A210195; see the Formula section.

> Conjecture: T(n,0) = 1 and T(n,k) = 2^(k+1)*binomial(n-1,k) if k>0.
>
> Knud Werner, Jan 10 2022

**Proved.** The entry asked whether the triangle defined by two coupled recurrences has the closed form T(n,0) = 1 and T(n,k) = 2^(k+1)*binomial(n-1,k) for k > 0. It does, because the n-th row polynomial equals 2*(1+2x)^(n-1) - 1.

*Why.* Write u_n, v_n for the polynomials. Claim: v_n + 1 = 2(1+2x)^(n-1).

- n = 1: v_1 + 1 = 2.
- n = 2: v_2 = 2x + 2x + 1, so v_2 + 1 = 2(1+2x).
- n >= 3: the rule for v_(n-1) says 2x(u_(n-2) + v_(n-2)) = v_(n-1) - 1. Since u_(n-1) = u_(n-2) + v_(n-2) + 1, we get 2x*u_(n-1) = v_(n-1) - 1 + 2x. Therefore v_n = 2x*u_(n-1) + 2x*v_(n-1) + 1 = (1+2x)*v_(n-1) + 2x, which is the same as v_n + 1 = (1+2x)(v_(n-1) + 1).

So v_n = 2(1+2x)^(n-1) - 1. By the binomial theorem the coefficient of x^k in 2(1+2x)^(n-1) is 2^(k+1)*binomial(n-1,k). Subtracting 1 changes only the constant term, which becomes 2 - 1 = 1.

- Check: [`Settled/A210196.lean`](Settled/A210196.lean)
- Level: easy
- Follows from a known theorem: Not a theorem with a name, but the closest category. The entry points to A208510, whose general discussion (Clark Kimberling) gives for every such pair v(n,x) = (a+e)*v(n-1,x) + (b*d-a*e)*v(n-2,x) + c*d - a*f + f. With a = b = c = f = 1 and d = e = 2x this is v(n) = (1+2x)*v(n-1) + 2x, and the binomial theorem finishes. No proof or remark in the entry itself. A134347 carries a sibling conjecture b
- Does the check match the printed statement? Yes. T(n,k) is defined as the coefficient of x^k in v(n,x) with the recurrence and starting values of the formula section, for all rows n >= 1. The Lean statement covers all k > 0, also k >= n, where both sides are 0 (outside the printed triangle).


### A242396

[A242396](https://oeis.org/A242396): Number of rows of equilateral triangles (sides length = 1) that intersect the circumference of a circle of radius n centered at (0,0) or (1/2,0).

> G.f., conjectured: (-2*x^14 + 4*x^13 + 2*x^12 + 2*x^11 + 2*x^10 + 2*x^9 + 2*x^8 + 4*x^7 + 2*x^6 + 2*x^5 + 2*x^4 + 2*x^3 + 2*x^2 + 4*x)/(x^14 - x^13 - x + 1). - _Ralf Stephan_, May 18 2014
>
> Ralf Stephan, May 18 2014

**False.** Someone guessed a formula from the first 61 values. It uses a growth rate of 30/13, but the true rate is 4/sqrt(3), which is very slightly larger. The gap first shows at n = 97, where the formula gives 224 and the correct count is 226.

*Why.* The rows are horizontal strips of height h = sqrt(3)/2 with a row line through the centre, and the circle covers heights -n to n. So a(n) = 2*ceiling(n/h) = 2*ceiling(2n/sqrt(3)); this gives all 61 listed terms.

n = 97: 112h = 56*sqrt(3) < 97, because 3*56^2 = 9408 < 9409 = 97^2; and 113h > 97. So 113 rows above and 113 below are met: a(97) = 226.

The g.f. has denominator (1-x)(1-x^13), and its numerator coefficients add up to 30. Hence its coefficients satisfy c(n) = c(n-13) + 30 for n >= 14. From c(6) = 14 we get c(97) = 14 + 7*30 = 224, not 226. (Up to n = 96 it is right.)

The asymptotics fail too: a(n)/n tends to 4/sqrt(3) = 2.3094..., not 30/13 = 2.3077... No rational g.f. can work: the differences of a(n) are bounded integers, so they would be eventually periodic with a rational mean, but the mean 4/sqrt(3) is irrational.

- Check: [`refuted/A242396.py`](refuted/A242396.py)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program computes a(n) exactly in integers as 2*min{c : 3c^2 >= 4n^2} = 2*ceiling(2n/sqrt(3)), which is the geometric definition for both centres; I checked that it equals the entry's own program for n up to 1199. All numerator and denominator coefficients match the printed g.f., and the offset is right (x^1 belongs to a(1)). The program tests only the g.f. line; the asymptotic line a(n) ~ 30/13*n is not tested there, but it is false as well.


### A266982

[A266982](https://oeis.org/A266982): Triangle read by rows giving successive states of cellular automaton generated by "Rule 81" initiated with a single ON (black) cell.

> Conjecture: a(0)=1; for n>0, a(n) = ( Sum_{i=1..n-2} floor((n-2)/i) ) mod 2.
>
> Wesley Ivan Hurt, Mar 22 2016

**Proved.** The entry asks whether the cells of cellular automaton Rule 81, started from one black cell and read row by row, satisfy a(0) = 1 and, for n > 0, a(n) = (sum of floor((n-2)/i) for i = 1..n-2) mod 2. This is now proved for all n, with the empty sum at n = 1 counted as 0; for n >= 2 the common value is floor(sqrt(n-2)) mod 2.

*Why.* a(0) = 1 is the starting black cell.

81 = 64+16+1, so a cell becomes 1 exactly when (left, self, right) is 110, 100 or 000.

Claim: for k >= 1, row k has colour k mod 2 everywhere except at positions -k and -k+1, which have the other colour. Row 1: positions -1 and 0 see 001 and 010 and become 0; position 1 sees 100 and all others see 000, so they become 1. Going from row k to row k+1, only positions -k-1, -k, -k+1, -k+2 see both colours. For odd k they see 110, 100, 001, 011 and become 1, 1, 0, 0; every other position sees 111 and becomes 0. For even k they see 001, 011, 110, 100 and become 0, 0, 1, 1; every other position sees 000 and becomes 1. In both cases this is the claim for row k+1.

Row k consists of the cells -k, ..., k and fills the indices k^2 to k^2+2k. So for k >= 1, a(n) is k-1 mod 2 for n = k^2, k^2+1 and k mod 2 for n = k^2+2, ..., k^2+2k. Hence a(n) = floor(sqrt(n-2)) mod 2 for all n >= 2: in the first case (k-1)^2 <= n-2 < k^2, in the second k^2 <= n-2 < (k+1)^2.

Let n >= 2 and m = n-2. The sum of floor(m/i) over i = 1..m counts the pairs (i,j) of positive integers with ij <= m. Swapping i and j pairs them off except the floor(sqrt(m)) pairs (i,i), so the sum has the same parity as floor(sqrt(m)), and therefore as a(n). (For n = 2 the sum is empty and a(2) = 0.)

For n = 1 the sum is empty, and a(1) = 0 because row 1 begins with 0.

- Check: [`Settled/A266982.lean`](Settled/A266982.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Partly known before, or close to known work: No proof of the whole statement was found. The number-theory half is known: A006218 has the comment 'a(n) always has the same parity as floor(sqrt(n)) = A000196(n): see A211264 (proof in Diophante link). - Bernard Schott, Feb 13 2021'. What remains is the description of the Rule 81 rows. Not checked: the 492-problem list of the OEIS Open benchmark (arXiv 2608.11941), because its GitHub repositories were not accessible from this session; the paper's text does not name this sequence.
- Does the check match the printed statement? Yes. The automaton runs on the whole integer line from rule number 81, row k is read at cells -k..k, and the formula is proved for a(0) = 1 and all n > 0. For n = 1 the entry's sum runs from 1 to -1 and Lean's from 1 to 0; both are empty. The entry's side remark that Rule 113 gives the same triangle is not part of the conjecture and is not covered.


### A284005

[A284005](https://oeis.org/A284005): a(0) = 1, and for n > 1, a(n) = (1 + A000120(n))*a(floor(n/2)); also a(n) = A000005(A283477(n)).

> Conjecture: a(2^m*(2n+1)) = Sum_{k=0..m+1} binomial(m+1, k)*a(2^k*n) for m >= 0, n >= 0 with a(0) = 1.
>
> Mikhail Kurkov, Apr 24 2023

**Proved.** Mikhail Kurkov asked in 2023 whether a(2^m*(2n+1)) = Sum_{k=0..m+1} binomial(m+1,k)*a(2^k*n) holds for this sequence built from binary digit sums. It holds for all m, n >= 0 and is the binomial theorem in disguise; a rescaled form of the same identity is listed without proof in A341392, and two other conjectures by Kurkov in the entry remain untouched.

*Why.* Let w be the number of ones in the binary expansion of n. The rule a(N) = (1 + ones(N)) a(floor(N/2)) gives a(2n) = (1+w) a(n) and a(2n+1) = (2+w) a(n), also for n = 0 (w = 0, a(0) = 1, a(1) = 2).
Appending zeros does not change the number of ones, so a(2^k n) = (1+w)^k a(n).
2n+1 has w+1 ones, so the left side is a(2^m (2n+1)) = (2+w)^m a(2n+1) = (2+w)^(m+1) a(n).
The right side is a(n) * Sum_{k=0..m+1} binomial(m+1,k) (1+w)^k = a(n) (1 + (1+w))^(m+1) by the binomial theorem. The two sides agree.

- Check: [`Settled/A284005.lean`](Settled/A284005.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, for all m, n >= 0. It covers only this one of the entry's three conjectures; Kurkov's conjectures of Nov 10 2019 and Mar 10 2023 are not covered. The title says 'for n > 1, a(n) = (1 + A000120(n))*a(floor(n/2))'. Lean applies the rule from n = 1 on, which the printed value a(1) = 2 requires. The second description in the title, A000005(A283477(n)), is not used.


### A284364

[A284364](https://oeis.org/A284364): Fixed point of the morphism 0->1, 1->101010.

> Conjecture: The asymptotic mean of this sequence is lim_{m->oo} (1/m) * Sum_{k=1..m} a(k) = (sqrt(21) + 1)/10 = 0.558257... .
>
> Amiram Eldar, Apr 13 2025

**Proved.** Asked: in the 0-1 word fixed by 0->1, 1->101010, does the proportion of ones tend to (sqrt(21)+1)/10, about 0.558? Yes; the number of ones among the first m letters always stays within 40 of that proportion of m.

*Why.* Let q = (sqrt(21)+1)/10, so 5q^2 = q+1. Give letter x the weight x - q; let D(w) be the total weight of a word w, so D(w) = (number of 1s) - q·(length).

The morphism s multiplies D by -c with c = (1-q)/q = 0.791...: for the letter 0, D(1) = 1-q = -c(-q); for the letter 1, D(101010) = 3-6q, and 3-6q = -c(1-q) is equivalent to 5q^2 = q+1.

Let p be a nonempty prefix of the fixed point. Then p = s(p')R, where p' is a strictly shorter prefix (the first letter 1 has an image of length 6) and R is empty or 1, 10, 101, 1010, 10101. These have weights 0, 0.44, -0.12, 0.33, -0.23, 0.21, so |D(R)| < 0.5.

By induction |D(p)| < 3, because 0.8·3 + 0.5 < 3. So the number of 1s among the first m letters differs from qm by less than 3. Divide by m.

- Check: [`Settled/A284364.lean`](Settled/A284364.lean)
- Level: easy
- Follows from a known theorem: Perron-Frobenius theorem for primitive substitutions: in a fixed point of a primitive morphism the letter frequencies exist and are the normalised leading eigenvector (Queffélec; Allouche and Shallit, Automatic Sequences, Theorem 8.4.7, number cited from memory; the fact is also stated in arXiv:2304.00458). Here the matrix has eigenvalue v = (3+sqrt(21))/2 and the frequency of 1 is v/(v+3) = (1+sq
- Does the check match the printed statement? Yes for the mean conjecture. The entry also contains Clark Kimberling's 2017 conjecture (-2 < n·r - u(n) < 2 and -1 < n·s - v(n) < 2), which Lean does not touch; comments dated Nov 15 2026 in A284365 and A284366 already give counterexamples to its upper bounds. In Lean the k-th term is the k-th letter of the k-th iterate starting from 1, and the file proves that later iterates agree.


### A302706

[A302706](https://oeis.org/A302706): a(n) is the maximum remainder of x^2 + y^2 divided by x + y with 0 < x <= y <= n.

> Conjecture: lim_{n->inf} a(n)/(2n) = 1, with both variables x and y taking values asymptotically close to n.
>
> Andres Cicuttin, Oct 18 2018

**Proved.** The entry asked whether the largest remainder of x^2+y^2 on division by x+y, over 0 < x <= y <= n, grows like 2n with the best x and y both close to n. Both are true: the maximum lies between 2n - 8*sqrt(n) and 2n, and for every choice of best pairs x/n and y/n tend to 1.

*Why.* Upper bound: a remainder mod x+y is less than x+y <= 2n, so a(n) < 2n.

Lower bound: for n >= 1 let r = floor(sqrt(n)), e = r-1 >= 0, m = n-e, x = m-e, y = m+e = n. Then x+y = 2m and

x^2 + y^2 = 2m^2 + 2e^2 = m(x+y) + 2e^2.

We have e^2 + e = r^2 - r < n. Hence e^2 < n-e = m, so 2e^2 < x+y and the remainder is exactly 2e^2. Also 2e <= e^2+e < n for every integer e >= 0, so x = n-2e >= 1 and the pair is allowed. (For n = 1, 2, 3 this is e = 0 and x = y = n, with remainder 0.) So a(n) >= 2e^2 for all n >= 1.

For n >= 4 we have e > sqrt(n)-2 >= 0, so a(n) >= 2e^2 > 2(sqrt(n)-2)^2 > 2n - 8 sqrt(n). For n <= 3 the number 2n - 8 sqrt(n) is negative, so a(n) > 2n - 8 sqrt(n) holds there too.

So 1 - 4/sqrt(n) < a(n)/(2n) < 1 for every n >= 1, and the limit is 1.

Location: if (x,y) attains the maximum for n, then x+y > a(n) > 2n - 8 sqrt(n). As y <= n, x > n - 8 sqrt(n), and y >= x. So 1 - 8/sqrt(n) < x/n <= y/n <= 1, and both ratios tend to 1.

- Check: [`Settled/A302706.lean`](Settled/A302706.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, with one interpretation. a(n)/(2n) tends to 1 exactly as stated. The second half of the entry's sentence is informal; the file proves its strong reading: however the maximising pairs (x(n), y(n)) are chosen, x(n)/n and y(n)/n both tend to 1.


### A306562

[A306562](https://oeis.org/A306562): a(n) = 1 + 2 - 3 - 4 + 5 + 6 + 7 - 8 - 9 - 10 - 11 + 12 + 13 + 14 + 15 + ... + (+-1)*n, where, after the 1st summand there is one plus, two minuses, three plusses, etc.

> F(n) = ((-1)^(n+1)(2n+1)(2n^2+2n+5)+21)/16 gives local extrema 3, -4, 14, -24, 46, -71, 111, -157, ... (conjectured).
>
> Jean-François Alcover, Jun 01 2019

**Proved.** Start with 1, add the next number, subtract the next two, add the next three, and so on. The running totals turn around exactly j(j+1)/2 steps after the initial 1 (j = 1, 2, 3, ...), and the j-th turning value is ((-1)^(j+1)(2j+1)(2j^2+2j+5)+21)/16, as Alcover conjectured in 2019.

- Check: [`Settled/A306562.lean`](Settled/A306562.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, with the vague words made precise: 'local extremum' means strictly larger or strictly smaller than both neighbours, and the start n = 0 is not counted (the entry's list starts with 3, so this fits). Lean proves that the extrema are exactly at n = j(j+1)/2, j >= 1, with value F(j).


### A329278

[A329278](https://oeis.org/A329278): Irregular table read by rows. The n-th row is the permutation of {0, 1, 2, ..., 2^n-1} given by T(n,k) = k(k+1)/2 (mod 2^n).

> Conjecture: for n > 0, the n-th row has 2^(n-1)-1 descents.
>
> Peter Kagey, Nov 11 2019 (unsigned comment by the author of the entry)

**Proved.** Peter Kagey conjectured that the list of triangular numbers k(k+1)/2 mod 2^n, for k = 0 to 2^n - 1, steps down at exactly 2^(n-1) - 1 places for every n > 0. This is now proved: each descent is one subtraction of 2^n, so counting them is a single division.

*Why.* Let N = 2^n, n > 0. Going from column k to k+1 (0 <= k <= N-2) one adds k+1, where 1 <= k+1 <= N-1, and reduces mod N. So N is subtracted either not at all (the entry rises by k+1 > 0) or exactly once (the entry changes by k+1-N < 0, a descent). Let D be the number of descents. Adding all changes,

T(n,N-1) - T(n,0) = (1+2+...+(N-1)) - N·D = N(N-1)/2 - N·D.

Here T(n,0) = 0, and T(n,N-1) = N/2 because N(N-1)/2 = (N/2-1)N + N/2. So N·D = N(N-1)/2 - N/2 = N(N/2-1), that is D = 2^(n-1)-1.

Check n = 3: 0,1,3,6,2,7,5,4 has the 3 descents 6>2, 7>5, 5>4.

- Check: [`Settled/A329278.lean`](Settled/A329278.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. Rows n > 0, columns 0 to 2^n-1, T(n,k) = k(k+1)/2 mod 2^n; a descent is a position k with both k and k+1 in the row and T(n,k) > T(n,k+1).


### A343311

[A343311](https://oeis.org/A343311): Numbers of the form x + y + z with distinct positive integers x,y,z such that (x+y+z) | x*y*z.

> Conjecture: Consists of all composite numbers except 4, 8, 9, and 25.
>
> Robert Israel, Apr 12 2021

**Proved.** Robert Israel conjectured that the numbers x+y+z, with x, y, z distinct positive integers and x*y*z divisible by x+y+z, are exactly the composite numbers except 4, 8, 9 and 25. This is now proved in both directions.

*Why.* Let n = x+y+z with x, y, z distinct and positive; so n >= 6.

**Primes fail:** a prime n dividing xyz divides x, y or z, all smaller than n.

**8, 9, 25 fail.** 8 = 1+2+5 = 1+3+4, products 10, 12. 9 = 1+2+6 = 1+3+5 = 2+3+4, products 12, 15, 24. For 25: x, y, z are all below 25, so none of them is a multiple of 25, and 25 can divide xyz only if at least two of them are multiples of 5. Then so is the third, because the sum is 25; but 5+10+15 > 25.

**Every other composite n works.** Let p be its least prime factor, b = n/p >= p.

- b > p: take p, b, z = n-p-b = (p-1)(b-1)-1 >= 1; pb = n divides the product. The three are distinct: if z = p, then b = 2+2/(p-1) > p, so p = 2, b = 4, n = 8, which is excluded; if z = b, then b(p-2) = p, so p = b = 3, against b > p.
- b = p, n = p^2, so p >= 7 (4, 9 and 25 are excluded): take p, 2p, p(p-3): distinct, with sum p^2, and p^2 divides the product.

- Check: [`Settled/A343311.lean`](Settled/A343311.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The set is defined word for word as in the name (three distinct positive integers, n equal to their sum, the sum dividing their product), and 'composite' is written as 1 < n and n not prime.


### A372420

[A372420](https://oeis.org/A372420): Expansion of (1 + x) / ((1 - 2*x)*sqrt(1 - 4*x)).

> Conjecture: For p Pythagorean prime (A002144), a(p) - 5 == 0 (mod p). | Conjecture: For p prime of the form 4*k + 3 (A002145), a(p) + 1 == 0 (mod p).
>
> Mélika Tebni, Apr 30 2024

**Proved.** The entry asks whether, for the coefficients a(n) of (1+x)/((1-2x)*sqrt(1-4x)), the number a(p) - 5 is divisible by p for every prime p = 4k+1 and a(p) + 1 is divisible by p for every prime p = 4k+3. Both statements are now proved for all such primes.

*Why.* Let p = 2h+1 be prime and B(k) = binomial(2k,k), the coefficients of 1/sqrt(1-4x). Since (1+x)/(1-2x) = 1 + 3x/(1-2x), we get a(p) = B(p) + 3c with c = sum_{k<p} 2^(p-1-k) B(k).

**B(p).** B(p) = sum_i binomial(p,i)^2 = 1+1 = 2 (mod p).

**c.** For every k, B(k) = (-4)^k binomial(-1/2,k). Let k < p. Then k! is invertible mod p, and -1/2 = h (mod p), so B(k) = (-4)^k binomial(h,k) (mod p). With 2^(p-1) = 1 (mod p),

c = sum_{k<p} 2^(-k) (-4)^k binomial(h,k) = sum_{k<=h} (-2)^k binomial(h,k) = (1-2)^h = (-1)^h (mod p).

So a(p) = 2 + 3(-1)^h (mod p). If p = 1 (mod 4), h is even and a(p) = 5. If p = 3 (mod 4), h is odd and a(p) = -1.

- Check: [`Settled/A372420.lean`](Settled/A372420.lean)
- Level: easy
- Follows from a known theorem: Zhi-Wei Sun, 'Binomial coefficients, Catalan numbers and Lucas quotients', Sci. China Math. 53 (2010) 2473-2488, https://arxiv.org/abs/0909.5648, Corollary 1.1: sum_{k=0}^{p-1} binomial(2k,k)/2^k = (-1)^((p-1)/2) (mod p^2) for every odd prime p. Put this into the first formula printed in the entry, a(n) = binomial(2*n,n) + 3*Sum_{k=0..n-1} 2^(n-k-1)*binomial(2*k,k), and use binomial(2p,p) = 2 (mod
- Partly known before, or close to known work: No proof of this conjecture was found, but its key step is published: Zhi-Wei Sun, 'Binomial coefficients, Catalan numbers and Lucas quotients', https://arxiv.org/abs/0909.5648 (2009; Sci. China Math. 53, 2010) determines Sum_{k<p} C(2k,k)/m^k modulo p^2 (I read only the abstract). For m = 2 this gives the Legendre symbol (-1/p) modulo p (my specialisation). With the entry's own formula a(n) = binomial(2n,n) + 3*Sum_{k=0..n-1} 2^(n-k-1)*binomial(2k,k) and C(2p,p) == 2 (mod p) one gets a(p) == 2 + 3*(-1/p) (mod p), which is the conjecture.
- Does the check match the printed statement? Yes, both conjectures, for every prime of the two kinds. The sequence is defined as the coefficients of the generating function in the title, with lemmas confirming that the two series used really are 1/(1-2x) and 1/sqrt(1-4x). The prime 2 belongs to neither class, in the entry or in the file.


### A382074

[A382074](https://oeis.org/A382074): a(n) is the number of solutions to phi(x) + phi(n-x) = phi(n) where 1 <= x <= floor(n/2).

> Conjecture: a(2*A065381(n)) = 0 for n > 1.
>
> Felix Huber (entry author, Mar 22 2025; the comment carries no other attribution)

**False.** The refutation stands. If a prime p equals q + 2^k with q an odd prime, then x = 2q and 2p - x = 2^(k+1) always solve phi(x) + phi(2p - x) = phi(2p). The conjecture amounts to saying that primes p > 2 not of that form have no solution at all. That holds for the first 49 such primes after 2 but fails at p = 3697, where 959 + 6435 = 7394 and 816 + 2880 = 3696. It is not a one-off: 115 of the 1245 such primes between 2 and 10^5 fail. The author would very likely accept this, because his own published table already lists a(7394) = 1. It is a real but modest result: a numerical pattern that breaks once the numbers get larger, not a deep statement.

*Why.* Take p = 3697, n = 2p = 7394.

1. p is prime (no prime up to 60 divides it).
2. p is in A065381: p-2^k for k = 0,...,11 is 3696 = 2^4·3·7·11, 3695 = 5·739, 3693 = 3·1231, 3689 = 7·17·31, 3681 = 3^2·409, 3665 = 5·733, 3633 = 3·7·173, 3569 = 43·83, 3441 = 3·31·37, 3185 = 5·7^2·13, 2673 = 3^5·11, 1649 = 17·97; none is prime, and 2^12 > p.
3. phi(n) = 3696. For x = 959 = 7·137: phi(x) = 6·136 = 816. For n-x = 6435 = 3^2·5·11·13: phi = 6·4·10·12 = 2880. And 816+2880 = 3696, with x <= n/2.

So a(2·3697) >= 1 (exactly 1 by computer), although 3697 = A065381(51). By computer 3697 is the smallest counterexample; the next are 3877, 4153, 4813, 5077.

- Check: [`Settled/A382074_refuted.lean`](Settled/A382074_refuted.lean)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program uses the entry's definition (1 <= x <= floor(n/2)) and the definition of A065381 (primes not of the form q+2^k, q prime, k >= 0). The same conjecture is printed twice in the entry, in a comment and as a formula; both fall. The other statements of the entry (a(p) = 0 for primes p != 3, and a(2^k(2m-1)) > 0 for k > 1) carry proofs there and are not affected.


### A403966

[A403966](https://oeis.org/A403966): a(n) = n# * Sum_{k=0..n-1} k# * Bernoulli(k, 1), where k# is the primorial A034386(k).

> Conjecture: a(n) is squarefree (n >= 7).
>
> Peter Luschny, Dec 20 2026

**False.** The conjecture says that from n = 7 on, no a(n) is divisible by the square of a prime. That is false: a(1589), a number with 4469 digits, is divisible by 1709 squared, and a(1590) has the same value. I confirmed this with a separate program built only from the definition. The failure is real but not very surprising. The conjecture was five days old, and the published table stops at n = 450. A rough probability estimate, not a proof, also suggests that such square factors should turn up occasionally as n grows. The related entry A403965 has a similar conjecture, which this example does not settle.

*Why.* Counterexample: a(1589) is divisible by 1709^2 = 2920681 (1709 is prime). Also a(1590) = a(1589), because 1590 is not prime and Bernoulli(1589) = 0.
Check without huge numbers: by von Staudt-Clausen the denominators of B_0, ..., B_1588 contain only primes <= 1589, so everything can be done modulo M = 1709^2. Start with B_0 = 1, use B_m = -(1/(m+1)) * Sum_{j<m} binomial(m+1,j) B_j mod M (here B_1 = -1/2; use +1/2 in the final sum, as Bernoulli(1,1) = 1/2), keep the primorials k# mod M, and add up k# * B_k for k = 0..1588. The sum is 0 mod M. Since a(1589) = 1589# times this sum, M divides a(1589).
The computation takes about a second. The full 4469-digit integer a(1589), computed exactly, gives the same result.

- Check: [`refuted/A403966.py`](refuted/A403966.py)
- Level: easy
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program uses the definition in the title with exact integers and reproduces all 26 printed terms, and 1589 and 1590 lie in the stated range n >= 7. Neither the file nor I claim that 1589 is the smallest failure. The sister entry A403965 (Bernoulli(k,0) in place of Bernoulli(k,1)) has its own similar conjecture, which this does not touch.


### A084199

[A084199](https://oeis.org/A084199): Smallest prime q < prime(n) such that q+1 divides prime(n)+1, a(n) = 1 if no such q exists.

> Conjecture: A008578 is the range of values (or A000040 = range of values > 1).
>
> Reinhard Zumkeller, May 18 2003

**False.** The conjecture says every prime appears as a value. The prime 5 never can, because whenever 5 would qualify, the smaller prime 2 qualifies as well. This is certain and machine-checked, but very easy.

*Counterexample.* The prime 5 is never a value: if 5+1 = 6 divides prime(n)+1, then 2+1 = 3 divides it too, so the smallest q is 2. Likewise 7, 11, 17, 19 and 23 never occur.

- Check: [`Settled/A084199_refuted.lean`](Settled/A084199_refuted.lean)
- Earlier disproof: nothing found in a short search


### A163617

[A163617](https://oeis.org/A163617): a(2*n) = 2*a(n), a(2*n + 1) = 2*a(n) + 2 + (-1)^n, for all n in Z.

> Conjecture: a(n) = A003188(n) + (6*n + 1 - (-1)^n)/4.
>
> Velin Yanev, Dec 17 2016

**Proved.** The sequence with a(2n) = 2a(n) and a(2n+1) = 2a(n) + 2 + (-1)^n is the bitwise OR of n and 2n. It is now proved that for every n >= 0 it equals the binary Gray code of n plus 3n/2 rounded up, as conjectured in 2016.

- Check: [`Settled/A163617.lean`](Settled/A163617.lean)
- Earlier proof: nothing found in a short search


### A211516

[A211516](https://oeis.org/A211516): Number of ordered triples (w,x,y) with all terms in {1,...,n} and w^2=x+y.

> Conjecture: a(n) = -(2*n + 5/3)*w(n) + w(n)^2 + (2/3)*w(n)^3 + (2*n + 5/6)*w(2*n) - (1/2)*w(2*n)^2 - (1/3)*w(2*n)^3, where w = A000196.
>
> Velin Yanev, Nov 16 2021

**Proved.** Velin Yanev conjectured a closed formula, using only the integer parts of sqrt(n) and sqrt(2n), for the number of triples (w,x,y) with entries from 1 to n and w^2 = x + y. It is now proved for every n >= 0.

- Check: [`Settled/A211516.lean`](Settled/A211516.lean)
- Earlier proof: nothing found in a short search


### A221018

[A221018](https://oeis.org/A221018): Number k such that Fibonacci(k) is divisible by k, k + 1 and k - 1.

> a(n) % 10 == 0, 2, or 8 (conjectured). - _Chai Wah Wu_, Aug 06 2026
>
> Chai Wah Wu, Aug 06 2026

**Proved.** The question was whether k must end in 0, 2 or 8 whenever the k-th Fibonacci number is divisible by k-1, k and k+1. This is now proved for every such k, and all three endings really occur (for example 6480, 14930352 and 108).

- Check: [`Settled/A221018.lean`](Settled/A221018.lean)
- Earlier proof: nothing found in a short search


### A339147

[A339147](https://oeis.org/A339147): a(1) = 1; a(n) = max (A000005(n-1) , A000005(a(n-1))) , for n > 1.

> Empirically a(n) > A000005(n-1) for (n-1) = p, p >= 19 and for (n-1) = q^2, q >= 5; p, q primes.
>
> Ctibor O. Zizka, Nov 25 2020

**False.** The observed inequality for primes p >= 19 fails first at p = 1367. The term just before is 5, itself a prime, so the next term drops to 2, which equals the number of divisors of 1367.

*Counterexample.* p = 1367 (prime), n = 1368: a(1368) = 2 = A000005(1367), so it is not greater. The preceding values are a(1365..1367) = 12, 16, 5. Further failures: p = 1487, 2459, 3863, 4127, 4787, ...

- Check: [`Settled/A339147_refuted.lean`](Settled/A339147_refuted.lean)
- Earlier disproof: nothing found in a short search


### A339979

[A339979](https://oeis.org/A339979): Coreful Zumkeller numbers: numbers whose set of coreful divisors can be partitioned into two disjoint sets of equal sum.

> Proposition: If k is a term, then so is 2*k. Conjecture: The present sequence coincides with the coreful half-Zumkeller numbers; i.e., the numbers whose set of proper coreful divisors can be partitioned into two disjoint sets of equal sum.
>
> Ivan N. Ianakiev, Jun 01 2026

**False.** A coreful divisor of a number is a divisor that contains all of the number's primes. The conjecture says that two properties always go together: all coreful divisors can be split into two groups with equal sums, and the same works when the number itself is left out. For 3375 the second holds, because the smaller coreful divisors split into 1335 and 1335. The first fails, because with 3375 included the total is 6045, an odd number that cannot be halved. The conjecture is therefore false. The reason is a simple odd-even argument, and even numbers such as 6750 break it too.

*Counterexample.* k = 3375 = 15^3. Its proper coreful divisors 15, 45, 75, 135, 225, 375, 675, 1125 split as 75+135+1125 = 15+45+225+375+675 = 1335, so it is coreful half-Zumkeller. All its coreful divisors together have the odd sum 6045, so it is not a term. In the other direction, 99225 = 315^2 is a term but not coreful half-Zumkeller.

- Check: [`Settled/A339979_refuted.lean`](Settled/A339979_refuted.lean)
- Earlier disproof: nothing found in a short search


### A345993

[A345993](https://oeis.org/A345993): Let m = A344005(n) = smallest m such that n divides m*(m+1); a(n) = gcd(n,m+1).

> Empirical: For n >= 3, a(n) >= 3, and a(n) = 3 iff n in 3*{2^odd, primes == -1 mod 6}.
>
> Robert Dougherty-Bliss and N. J. A. Sloane (unsigned comment in their own entry, dated Jul 15 2021)

**False.** The refutation holds. The rule for a(n) = 3 allows 3 times a prime of the form 6k-1 but forgets odd powers of such primes. The first missed case is 375 = 3*5*5*5. The same wrong rule also stands in the sister entry A345992. With 'odd powers of primes' instead of 'primes', the rule is correct for every n above 3 and has a short proof.

*Counterexample.* n = 375 = 3*5^3. The smallest m >= 1 with 375 | m(m+1) is m = 125 (125*126 = 15750 = 42*375), so a(375) = gcd(375,126) = 3. But 375/3 = 125 is neither an odd power of 2 nor a prime. The next counterexamples are 3993 = 3*11^3, 9375 = 3*5^5, 14739 = 3*17^3, 36501 = 3*23^3, 73167 = 3*29^3.

- Check: [`Settled/A345993_refuted.lean`](Settled/A345993_refuted.lean)
- Earlier disproof: nothing found in a short search


### A376358

[A376358](https://oeis.org/A376358): Positions of numbers in A007961 that end in 1.

> Conjecture: {a(n+1) - a(n) : n >= 1} = {2,3,4,5,6,7}.
>
> Clark Kimberling, Sep 2024

**False.** For numbers whose base-of-squares representation ends in 1, the gaps were believed to stop at 7. A gap of 8 exists near 7.8*10^15, far beyond any direct search; it was found by construction.

*Counterexample.* 7789633076174397 and 7789633076174405 are consecutive terms, difference 8.

- Check: [`refuted/A376359.py`](refuted/A376359.py)
- Earlier disproof: nothing found in a short search


### A376359

[A376359](https://oeis.org/A376359): Positions of numbers in A007961 that end in 2.

> Conjecture: {a(n+1) - a(n) : n >= 1} = {3,4,5,6,7,8,9,10}.
>
> Clark Kimberling, Sep 2024

**False.** For numbers whose base-of-squares representation ends in 2, the gaps were believed to stop at 10. The first gap of 11 appears near 274 million, and larger ones must follow.

*Counterexample.* 274332960 and 274332971 are consecutive terms, difference 11.

- Check: [`refuted/A376359.py`](refuted/A376359.py)
- Earlier disproof: nothing found in a short search


### A391620

[A391620](https://oeis.org/A391620): Number of integer partitions of n > 0 that are not the first sums of any composition with all parts > 1.

> Conjecture: These are integer partitions of n whose least part is < 4.
>
> Gus Wiseman, Dec 30 2025 (unsigned comment by the author of the entry)

**Proved.** Gus Wiseman conjectured that the partitions of n that are not the neighbour sums (a+b, b+c, ...) of any composition with all parts at least 2 are exactly those whose smallest part is 1, 2 or 3. This is now proved for every n >= 1.

- Check: [`Settled/A391620.lean`](Settled/A391620.lean)
- Earlier proof: nothing found in a short search


### A044279

[A044279](https://oeis.org/A044279): Numbers k such that string 3,1 occurs in the base 9 representation of k but not of k-1.

> Conjecture: the sum of the digits of the terms of the sequence is always a multiple of 9 or 1 plus a multiple of 9.
>
> Harvey P. Dale, May 25 2025

**Proved.** Take the numbers k whose base-9 expansion contains the string 31 while that of k-1 does not; Harvey P. Dale conjectured in 2025 that the decimal digit sum of such a k is always a multiple of 9 or one more than a multiple of 9. This is true, because the last base-9 digit of such a k must be 0 or 1.

*Why.* Let k be a term and r its last base 9 digit. Suppose r >= 2. Then k-1 has the same base 9 digits as k, except that the last digit is r-1. An occurrence of the string 3,1 in k cannot use the last digit, because it would have to end there and r is not 1. So the string lies among the earlier digits, which k-1 shares, and k-1 contains it too. That contradicts the definition of a term.

Hence r is 0 or 1, that is k = 0 or 1 (mod 9). Every number is congruent to its decimal digit sum modulo 9, so the digit sum of k is 9j or 9j+1.

Both cases occur: 28 is 31 in base 9 (digit sum 10), 252 is 310 in base 9 (digit sum 9).

- Check: [`Settled/A044279.lean`](Settled/A044279.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. The Lean definition of a term is k >= 1, the string 3,1 occurs as consecutive base 9 digits of k, and it does not occur in k-1. The conclusion is about the decimal digit sum. The entry does not say 'decimal', but no other reading fits: the base 9 digit sum of 28 is 4. The data check in the file reproduces all 39 printed terms.


### A104863

[A104863](https://oeis.org/A104863): a(n) = floor(sqrt(a(n-1)^2 + a(n-2)^2)), a(1)=10, a(2)=30.

> For n>=17, a(n) = a(n-2) + a(n-4) + 1 (conjectured). If true then for m>5, a(2*m+1) = 4*F(m) + 25*F(m+1) + 1 and a(2*m+2) = 8*F(m) + 30*F(m+1) + 1 with F(n) = A000045(n).
>
> Ralf Stephan, Nov 15 2010

**False.** Start with 10 and 30. Each new number is the hypotenuse of a right triangle whose legs are the two previous numbers, rounded down: 10, 30, 31, 43, 53, 68, ... In 2010 Ralf Stephan conjectured that from the 13th term on, the numbers follow a simple Fibonacci formula. The OEIS listed only 32 terms at the time, and the formula fits every one from the 13th to the 32nd. It fails at the very next term: the 33rd number is 43873, but the formula gives 43874, and the gap grows from there. The add-on rule he printed also has a sign typo (+1 should be -1), but the corrected rule fails at the same place.

*Why.* Terms printed in the entry: a(13) = 358, a(15) = 578, a(17) = 935, a(29) = 16759, a(31) = 27116, a(32) = 34491, a(33) = 43873.

As printed, the conjecture fails at its first index: a(15) + a(13) + 1 = 937, but a(17) = 935.

The plus sign is evidently a misprint: the two Fibonacci formulas satisfy x(n) = x(n-2) + x(n-4) - 1, and with minus the recurrence holds for n = 17..32. It still fails at n = 33: 27116 + 16759 - 1 = 43874. So does the Fibonacci formula, at m = 16: 4·987 + 25·1597 + 1 = 43874.

Check of a(33): 34491^2 + 27116^2 = 1924906537 lies between 43873^2 = 1924840129 and 43874^2 = 1924927876.

The even-index formula first fails at m = 19: it gives a(40) = 8·4181 + 30·6765 + 1 = 236399; the entry has 236398.

- Check: [`refuted/A104863.py`](refuted/A104863.py)
- Level: one-line
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? The program tests three things: the recurrence exactly as printed (fails at n = 17), the version with the sign corrected to -1 (fails at n = 33), and the odd-index Fibonacci formula (fails at n = 33). It does not test the even-index formula, which first fails at n = 40. Failure at n = 17 alone is only the misprinted sign; the failure at n = 33 is the real counterexample.


### A187916

[A187916](https://oeis.org/A187916): a(n) = C(n) if n is odd, else C(n) - C(n/2); C(n) are Catalan numbers.

> Conjecture: -(n-2)*(n+2)*(n+1)*a(n) +8*(n+1)*(n^2-3*n+1)*a(n-1) +4*(-3*n^3+18*n^2-22*n+2)*a(n-2) -32*(n-2)*(n^2-3*n+1)*a(n-3) +16*(2*n-7)*(n-3)*(2*n-3)*a(n-4)=0.
>
> R. J. Mathar, Jul 21 2015

**Proved.** Asked: does the sequence C(n) for odd n, C(n) - C(n/2) for even n (C = Catalan numbers) satisfy Mathar's recurrence linking five successive terms? Yes, for every n >= 5, the first index at which all five terms exist.

*Why.* Let P0,...,P4 be the five coefficients, n >= 5, and e(n) := (n+1)C(n) - 2(2n-1)C(n-1), which is 0 for Catalan numbers.

Catalan part. Comparing the coefficients of C(n),...,C(n-4) one checks P0·C(n)+...+P4·C(n-4) = -(n-2)(n+2)·e(n) + 2n(2n-7)·e(n-1) + 4(n-2)(n+1)·e(n-2) - 8(2n-3)(n-3)·e(n-3) = 0.

Correction part: D(n) = C(n/2) for even n, 0 for odd n.

- n odd, h = (n-1)/2: e(h) = 0 reads (n+1)C(h) = 4(n-2)C(h-1). So P1·C(h)+P3·C(h-1) = 8(n^2-3n+1)·[(n+1)C(h)-4(n-2)C(h-1)] = 0.
- n even, h = n/2: (n+2)C(h) = 4(n-1)C(h-1) and n·C(h-1) = 4(n-3)C(h-2). So P0·C(h)+P2·C(h-1)+P4·C(h-2) = 4C(h-1)·[-(n-2)(n^2-1) + (-3n^3+18n^2-22n+2) + n(2n-7)(2n-3)], and the bracket expands to 0.

a = C - D, so the recurrence holds for a.

- Check: [`Settled/A187916.lean`](Settled/A187916.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, for n >= 5. The entry gives no range; its offset is 1, so n >= 5 is exactly the range in which all five terms exist. With a(0) = C(0)-C(0) = 0 the relation also holds at n = 4 (checked by hand), which the Lean statement does not include. The five polynomial coefficients match the entry term by term.


### A266753

[A266753](https://oeis.org/A266753): Decimal representation of the n-th iteration of the "Rule 163" elementary cellular automaton starting with a single ON (black) cell.

> Conjectures from Colin Barker, Jan 20 2016 and Apr 20 2019: a(n) = 5*a(n-1)-4*a(n-2) for n>2. G.f.: (1-x+2*x^2) / ((1-x)*(1-4*x)). | Empirical a(n) = (7*4^n - 4)/6 for n>1. | a(n) = 4*a(n-1) + 2, n>1, conjectured. | a(n) = 2*A020988(n) - A020988(n-1) = A020988(n) + 2^(2n-1) for n > 0, conjectured. | a(n) = A072197(n-1) + A002450(n), n > 0, conjectured.
>
> Colin Barker, Jan 20 2016, Nov 25 2016 and Apr 20 2019; Yosu Yurramendi, Jan 22 2017, Jan 24 2017 and Mar 03 2017

**Proved.** The entry lists several conjectured formulas for the rows of cellular automaton Rule 163, started from one black cell and read as binary numbers, among them a(n) = (7*4^n - 4)/6 for n > 1. All of them are now proved; from row 2 on, each row is the previous row with the digits 1 0 appended.

*Why.* Binary 163 = 10100011: a new cell is 1 exactly for the neighbourhoods 111, 101, 001, 000.

Claim: for n >= 1, cells -n..n read 1 00 (10)^(n-1), and all cells outside are 1.

n = 1: the background 000 becomes 1; cells -1, 0, 1 see 001, 010, 100 and become 1, 0, 0.

Step n to n+1. Old row: ...111 00 (10)^(n-1) 111..., where the last 1 before 00 is cell -n.
- Last 1 before 00 sees 110: 0. The two 0s see 100, 001: 0, 1.
- Inside the block, 1s see 010: 0; 0s see 101: 1.
- First 1 after the block sees 011: 0. All other 1s see 111: 1.

New row: ...111 00 (10)^n 111..., where 00 now sits in cells -n, -n+1 and (10)^n ends in cell n+1. So cells -(n+1)..n+1 read 1 00 (10)^n and all cells outside are 1, which is the claim for n+1.

So a(1) = 4 (binary 100), and each later row is the previous one with 10 appended: a(n) = 4a(n-1) + 2 for n > 1. Hence 6a(n) + 4 = 4(6a(n-1) + 4), and 6a(1) + 4 = 28, so 6a(n) + 4 = 7*4^n, that is a(n) = (7*4^n - 4)/6 for all n >= 1. (Not for n = 0, where a(0) = 1.)

Recurrence: for n > 2 subtract a(n-1) = 4a(n-2) + 2 from a(n) = 4a(n-1) + 2. This gives a(n) = 5a(n-1) - 4a(n-2).

G.f. times (1-x)(1-4x) = 1-5x+4x^2: the coefficients are 1, 4-5 = -1, 18-20+4 = 2, and then 0 by the recurrence. This is 1-x+2x^2.

The other formulas (n >= 1) follow by inserting A020988(n) = 2(4^n-1)/3, A072197(n) = (10*4^n-1)/3, A002450(n) = (4^n-1)/3; each of the three expressions becomes (7*4^n - 4)/6.

- Check: [`Settled/A266753.lean`](Settled/A266753.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, all six formula lines, each with the printed range (n > 2, n > 1 or n > 0). Differences of form only: the g.f. is stated multiplied out, (sum of a(n)x^n)*(1-x)*(1-4x) = 1-x+2x^2, and A020988, A072197, A002450 are defined inside the file by the formulas of their own entries. The automaton runs on the infinite line and a(n) reads cells -n..n from the left, as in the entry's program. The file's header drops the bracketed remark "n range correction" from its quotation.


### A276646

[A276646](https://oeis.org/A276646): a(n) = floor(Sum_{k=1..n} 0.k).

> Conjecture: function ((Sum_{k=1..n} 0.k) / n) is bounded above by values 0.55.
>
> Jaroslav Krizek, Sep 09 2016 (entry author and date; the line itself is unsigned)

**Proved.** Write 0.k for the decimal obtained by putting k after the decimal point (0.12 for k = 12). The entry conjectured that the average of 0.1, 0.2, ..., 0.n never exceeds 0.55; this is now proved, with strict inequality for every n >= 1, and an exact formula at n = 10^d - 1 shows that no smaller bound works.

*Why.* Split 1,...,n by number of digits. The numbers with e+1 digits that occur run from 10^e to some K <= 10^(e+1)-1, and 0.k = k/10^(e+1) is an arithmetic progression there, so its mean is

(10^e+K)/(2·10^(e+1)) <= (11·10^e-1)/(20·10^e) < 11/20 = 0.55.

Every block has mean below 0.55, so the overall mean, (Sum 0.k)/n, is below 0.55.

The constant is best possible: a full block sums to 9·10^e·(11·10^e-1)/(20·10^e) = 4.95·10^e-0.45, and adding e = 0,...,D-1 gives, for n = 10^D-1, Sum = 0.55n-0.45D, so the ratio tends to 0.55. (Check D=1: 0.1+...+0.9 = 4.5; D=2: 53.55.)

- Check: [`Settled/A276646.lean`](Settled/A276646.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, and slightly stronger: strict inequality for every n >= 1. 0.k is k divided by 10^(number of digits of k), the same as the entry's Magma program. The file also proves that 0.55 cannot be lowered, which the entry does not claim.


### A285129

[A285129](https://oeis.org/A285129): Positions of 0 in A285128; complement of A285130.

> Conjecture: -1 < n*r - a(n) < 1 for n>=1, where r = 1.3903...
>
> Clark Kimberling (author of A285128/A285129, Apr 2017; the comment itself is unsigned)

**False.** Take the endless 0/1 word built by repeatedly replacing 0 with 10 and 1 with 0000, and list where the zeros stand: 2, 4, 6, 8, 9, ... The conjecture says the n-th zero always stands less than 1 away from n times 1.3903. The second zero already breaks this: it stands at 4, but 2 times 1.3903 is only 2.78. This is not just a slip at the start. Among the first 833,049 zeros, only the 1st and the 8th obey the rule, and the gap keeps growing without limit (about 651 at n = 448,894 and about 1,589 at n = 2,948,041). Neither a different constant nor a wider fixed margin can rescue the statement. It is an easy refutation, because the failure is visible in the first few listed terms.

*Why.* The printed data already refute it: a(2) = 4, and with r = 1.3903... we get 2r - a(2) = 2.780... - 4 = -1.219..., below -1.

No other r helps: a(4) = 8 needs 4r - 8 > -1, so r > 1.75, while a(8) = 12 needs 8r - 12 < 1, so r < 1.625.

The gap is even unbounded. Let B_m be the block that 0 becomes after m steps of 0->10, 1->0000, and let z_m and o_m count its 0s and 1s. Then z_0 = 1, o_0 = 0, z_(m+1) = z_m + 4 o_m and o_(m+1) = z_m. Every B_m ends in 0, because 10 and 0000 do. Two steps turn 0 into 000010, which starts with 0, so B_m is the beginning of B_(m+2). The word A285128 is the limit of the B_m with m odd, so it starts with B_m for every odd m. The last letter of B_m is its z_m-th 0, hence a(z_m) = z_m + o_m for odd m.

Let L = (1+sqrt(17))/2 = 2.56..., so L^2 = L+4. The entry does not say what r is; the natural value, which matches its digits, is r = 1 + 1/L = 1.390388... By the recurrences, z_m/L - o_m starts at 1/L and is multiplied by 1-L at each step (use 4/L = L-1). So for n = z_m with m odd,

n r - a(n) = z_m/L - o_m = (1-L)^m / L.

As 1-L = -1.56..., this tends to minus infinity through odd m. Example: m = 3, n = 9, a(9) = 14, gap -1.4865.

For any other real number s in place of r, the gap at n = z_m is (s-r) z_m + (1-L)^m / L. Here z_m = (L^(m+1) - (1-L)^(m+1))/sqrt(17) grows like L^m, and L > |1-L|, so the first term dominates and the gap is unbounded as well.

- Check: [`refuted/A285129.py`](refuted/A285129.py)
- Level: one-line
- Earlier disproof: nothing found in a short search
- Does the check match the printed statement? Yes. The program builds the word from the morphism of A285128 with an odd number of steps, as that entry specifies, checks it against all printed terms of A285129 and the printed terms of A285128, and tests the inequality for every r between 1.3903 and 1.3904, so the truncated decimal does not matter. I ran it: it finishes in seconds, and of the first 833049 terms only two are not violations; with the exact r those are n = 1 and n = 8. The entry never says what r is; the program takes r = (3+sqr


### A390088

[A390088](https://oeis.org/A390088): a(n) is the least integer base b > 1 in which the representation of n uses only prime digits; or 0 if no such base exists.

> Conjecture: Exactly the values k = 0, 1, 4, 6, 9 satisfy a(k) = 0.
>
> unsigned comment in the entry by Felix Huber, Oct 29 2025

**Proved.** The question was which numbers cannot be written with only prime digits in any base. They are exactly 0, 1, 4, 6 and 9: every even number from 8 on is "22" and every odd number from 11 on is "23" in a suitable base, while 2, 3, 5 and 7 are single digits.

*Why.* Numbers with a good base:

- k = 2, 3, 5, 7: in base k+1 the number is the single digit k, a prime.
- k even, k >= 8: b = (k-2)/2 >= 3 and k = 2b+2, written 22 in base b.
- k odd, k >= 11: b = (k-3)/2 >= 4 and k = 2b+3, written 23 in base b.

So a(k) > 0 for every k except possibly 0, 1, 4, 6, 9.

These five have no good base. In a base b > k the number is the single digit k, which is not prime; this settles 0 and 1. For b = 2,...,k:

- 4 = 100, 11, 10;
- 6 = 110, 20, 12, 11, 10;
- 9 = 1001, 100, 21, 14, 13, 12, 11, 10.

Each of these contains a digit 0 or 1. So a(k) = 0 exactly for 0, 1, 4, 6, 9.

- Check: [`Settled/A390088.lean`](Settled/A390088.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes, for all k >= 0. The number 0 is taken to be written with the single digit 0, which agrees with a(0) = 0 in the entry. The file also shows that its computable version equals the definition and compares it with the published data.


### A173644

[A173644](https://oeis.org/A173644): a(n) = smallest positive integer m such that n^2+7m is a square.

> Conjecture: a(n)= +2*a(n-7) -a(n-14).
>
> Zak Seidov, Dec 05 2010 (the conjecture line itself is unsigned; this is the author and date of the entry)

**Proved.** Let a(n) be the smallest positive integer m such that n^2 + 7m is a perfect square (n = 1, 2, 3, ...); the OEIS entry states as a conjecture that a(n) = 2a(n-7) - a(n-14). This is now proved for every n >= 15, the full range in which the formula makes sense for this entry, by a short elementary argument modulo 7: n^2 + 7a(n) = (n+d)^2, where the step d depends only on n mod 7, so 7a(n) = d(2n+d).

- Check: [`Settled/A173644.lean`](Settled/A173644.lean)
- Earlier proof: nothing found in a short search


### A203299

[A203299](https://oeis.org/A203299): Second elementary symmetric function of the first n terms of (2,2,3,3,4,4,5,5...).

> Empirical: a(n) = n^3/3 +25*n^2/32 -23*n/24 -11/64 +n^4/32 +(-1)^n* (-n^2/32 -n/8 +11/64). - _R. J. Mathar_, Oct 01 2016
>
> R. J. Mathar, Oct 01 2016

**Proved.** Take the first n terms of 2,2,3,3,4,4,5,5,..., multiply every pair of terms at different positions and add up the products. R. J. Mathar had guessed an explicit fourth-degree formula for this sum from the data, and it is now proved for every n.

- Check: [`Settled/A203299.lean`](Settled/A203299.lean)
- Earlier proof: not searched
- Partly known before, or close to known work: I found no published proof of this exact formula, but it is only a small step from a known one. Sela Fried, 'On A203246' (Dec 22 2024, https://oeis.org/A203246/a203246.pdf, linked in the sibling entry A203246) proves Mathar's matching formula for 1,1,2,2,3,3,... and says: 'The same method should apply to the analogue sequences A203298 and A203299.' The formula here also follows from Fried's in one line: a(n) = A203246(n+2) - 1 - 2*(sum of the first n terms of 2,2,3,3,...), which I checked on all 39 listed terms. If this result is reported, credit that note and do not present it as a discovery.


### A254074

[A254074](https://oeis.org/A254074): Numbers k such that the decimal expansions of both k and k^2 have 5 as the digit with the smallest value and 9 as the digit with the largest value.

> Conjecture: no term is a multiple of 5.
>
> Chai Wah Wu, Sep 10 2017

**Proved.** Chai Wah Wu conjectured in 2017 that if k and k^2 both have smallest digit 5 and largest digit 9, then k is never a multiple of 5. This is true by a one-line argument: such a k would have to end in 5, so its square would end in 25 and contain the digit 2.

- Check: [`Settled/A254074.lean`](Settled/A254074.lean)
- Earlier proof: nothing found in a short search


### A285127

[A285127](https://oeis.org/A285127): Positions of 1 in A285125; complement of A285126.

> Conjecture: -3 < n*r - a(n) < 0 for n>=1, where r = 3.5621...
>
> Clark Kimberling (unsigned comment in his own entry, dated Apr 19 2017)

**False.** The statement is false and cannot be repaired: the positions of the ones drift further and further from any straight line. But it already fails at the second number printed in the entry, so it was probably never checked. It is a correct but very minor find.

*Counterexample.* n = 2: a(2) = 11 and 2*3.5621 - 11 = -3.88 < -3. It fails for every real r: a(1) = 5 forces r < 5, while a(4) = 23 forces 4r > 20, i.e. r > 5.

- Check: [`refuted/A285127.py`](refuted/A285127.py)
- Earlier proof: not searched


### A285140

[A285140](https://oeis.org/A285140): Positions of 0 in A285139; complement of A285141.

> Conjecture: -1 < n*r - a(n) < 1 for n>=1, where r = (3 + sqrt(3))/3.
>
> Clark Kimberling

**False.** The entry claims that a(n) stays within 1 of n*r. This already fails at n = 2, where the difference is about 1.15, and it keeps failing for about one n in twelve.

*Counterexample.* n = 2: a(2) = 2 and 2r - 2 = 1.1547 > 1. The upper bound also fails at n = 6, 7, 16, 26, 30, ..., 1000002, ...; the lower bound fails at n = 504, 1072, 2624, ..., 1000216, ...

- Check: [`refuted/A285140.py`](refuted/A285140.py)
- Earlier disproof: nothing found in a short search


### A288999

[A288999](https://oeis.org/A288999): Positions of 1 in A288997; complement of A288998.

> a(n) = 2n+round(n*sqrt(2)) (conjectured).
>
> Chai Wah Wu, Feb 06 2025

**False.** The suggested rounding formula is right for the first ten terms and wrong at the eleventh, then wrong again for roughly one term in twelve. A slightly different floor formula fits the tested terms.

*Counterexample.* n = 11: a(11) = 37 (visible in the published data), but the formula gives 22 + round(15.556) = 38. Next failures: n = 23, 40, 52, 64, 69, ...

- Check: [`refuted/A288999.py`](refuted/A288999.py)
- Earlier disproof: nothing found in a short search


### A292273

[A292273](https://oeis.org/A292273): For odd n: a(n) = 0, and for even n: a(n) = -mu(n), where mu is Moebius function (A008683).

> Conjecture: a(n) = Re(A008683(n)*(i^n)).
>
> Mats Granvik, Jul 06 2024

**Proved.** Mats Granvik conjectured in 2024 that the sequence equal to 0 at odd n and -mu(n) at even n is the real part of mu(n)*i^n. This is true for every n >= 1 and follows almost directly from the definition: the real part is 0 for odd n, i^n = -1 when n is twice an odd number, and mu(n) = 0 when 4 divides n.

- Check: [`Settled/A292273.lean`](Settled/A292273.lean)
- Earlier proof: nothing found in a short search


### A324017

[A324017](https://oeis.org/A324017): Square array A(m,n) (m>=1, n>=1) read by antidiagonals: A(m,n) = (2*n - 1)^^m mod (2*n)^m (see Comments for definition of ^^).

> Conjecture: For m > 1, where (2*n - 1)^^m == j (mod (2*n)^(m + 1)), A(m + 1,n) = j. For example, A(6,3) = 563 and A(6,4) = 16115; 11^^3 == 563 (mod 12^3) and 11^^3 == 16115 (mod 12^4).
>
> Davis Smith, Mar 28 2019 (author of the entry; the comment itself is unsigned)

**False.** The entry (Davis Smith, 2019) conjectured that for m > 1 the power tower of height m with base 2n-1, reduced modulo (2n)^(m+1), already equals the table value A(m+1,n), which is defined by the tower one storey higher. This is false: 3^3 = 27 leaves 27 modulo 64 while A(3,2) = 59, and 5^5 = 3125 leaves 101 modulo 216 while A(3,3) = 29.

- Check: [`Settled/A324017_3.lean`](Settled/A324017_3.lean)
- Earlier proof: nothing found in a short search


### A394343

[A394343](https://oeis.org/A394343): Numbers k >= 2 not expressible as (x*y + gcd(x-1,y-1) + 1)/2 with x, y >= 3.

> Empirically every term k > 5 also satisfies k == 2 (mod 6) (checked to 10000).
>
> Sam Rocket Muirhead, May 31 2026 (author of the entry; the comment itself is unsigned)

**Proved.** Consider the integers k >= 2 that cannot be written as (x*y + gcd(x-1,y-1) + 1)/2 with x, y >= 3. It was observed up to 10000, and is now proved, that every such k greater than 5 leaves remainder 2 on division by 6.

- Check: [`Settled/A394343.lean`](Settled/A394343.lean)
- Earlier proof: nothing found in a short search


### A025060

[A025060](https://oeis.org/A025060): Numbers of the form i*j + j*k + k*i, where 1 <= i < j < k.

> Conjecture: If i, j and k are allowed to be negative, but not zero, and are still distinct, then the sequence is all the integers.
>
> Jon Perry, Apr 21 2013

**Proved.** Jon Perry asked whether every integer has the form i*j + j*k + k*i once i, j, k may be negative but must stay nonzero and distinct. The answer is yes: take i = |N|+3, j = -(|N|+2), k = N + (|N|+3)(|N|+2). Since i + j = 1, this is a one-line identity.

*Why.* Let N be any integer. Put t = |N| + 3, i = t, j = 1 - t, k = N + t(t-1).

Since i + j = 1, ij + jk + ki = ij + k(i+j) = t(1-t) + N + t(t-1) = N.

Nonzero and distinct: i = t ≥ 3 is positive and j = 1 - t ≤ -2 is negative. As t - 1 ≥ 2, t(t-1) ≥ 2t = 2|N| + 6, so k ≥ -|N| + 2|N| + 6 = |N| + 6 > t. Hence j < 0 < i < k.

No small cases are needed. Example: N = 0 gives (3, -2, 6), and -6 - 12 + 18 = 0.

- Check: [`Settled/A025060.lean`](Settled/A025060.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes. Lean proves that the set of all ij + jk + ki with i, j, k integers, nonzero and pairwise distinct, equals all of Z. The order i < j < k is dropped, which changes nothing because the expression is symmetric.


### A114213

[A114213](https://oeis.org/A114213): A generalized Pascal triangle modulo 2.

> Row sums of inverse are 0^n (conjecture).
>
> unsigned comment in the entry by Paul Barry, Nov 17 2005

**Proved.** The question was whether the inverse of this 0-1 triangle, a modulo 2 variant of Pascal's triangle, has first row sum 1 and all other row sums 0. Yes, simply because the first column of the triangle consists of ones.

*Why.* Let T be the infinite lower triangular matrix of the triangle.

- **Diagonal.** For k = n only j = 0 occurs in the formula, so T(n,n) = 1. Hence T has an inverse, again lower triangular, with integer entries.
- **First column.** For k = 0 the factor C(0,j) vanishes unless j = 0, so T(n,0) = 1 for every n.

Let e be the column (1,0,0,...) and u the column (1,1,1,...). T e is the first column of T, so T e = u. Multiply by the inverse: T^(-1) u = e. The n-th entry of T^(-1) u is the sum of row n of T^(-1) (a finite sum). So the row sums of the inverse are 1, 0, 0, ..., that is, 0^n.

Nothing else about the triangle is used: every lower triangular matrix with first column all ones and nonzero diagonal has this property. The same lines work modulo 2.

- Check: [`Settled/A114213.lean`](Settled/A114213.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Partly known before, or close to known work: Not confirmed. Shallit and Spiegelhofer, Continuants, Run Lengths, and Barry's Modified Pascal Triangle (https://www.combinatorics.org/ojs/index.php/eljc/article/view/v26i1p32), cite as reference [2]: "P. Barry, Notes on A114213. Unpublished manuscript, October 31, 2017." I could not read that manuscript. The paper itself does not mention the inverse. Barry's 2006 paper (https://cs.uwaterloo.ca/journals/JIS/VOL9/Barry/barry91.pdf, Corollary 28) proves the same property for a related family of triangles, not for this one.
- Does the check match the printed statement? Equivalent, not literally the same. (1) Lean states it for the first N rows and columns, for every N, instead of for the infinite matrix; for lower triangular matrices the N by N corner of the inverse is the inverse of the N by N corner, so nothing is lost. (2) The inverse is taken over the rational numbers (its entries are integers). The entry does not say whether it means this or the inverse modulo 2; the argument covers both.


### A131418

[A131418](https://oeis.org/A131418): Numbers n such that Sum_digits(n)=Sum_digits[n+Sum_digits(n)], with n>=0.

> Conjecture: all terms are divisible by 9.
>
> Harvey P. Dale, Mar 28 2019

**Proved.** The entry asked whether every number n whose digit sum equals the digit sum of n + (digit sum of n) is a multiple of 9. It is: the condition forces n and 2n to leave the same remainder modulo 9.

*Why.* Let s(n) be the digit sum. A number and its digit sum leave the same remainder modulo 9, because every power of 10 leaves remainder 1. Apply this to n and to n + s(n), modulo 9:

- n is congruent to s(n),
- n + s(n) is congruent to s(n + s(n)).

If n is a term, the two right-hand sides are equal. So n is congruent to n + s(n), hence 9 divides s(n), hence 9 divides n.

(The converse fails: 90 is divisible by 9, but s(90) = 9 and s(99) = 18.)

- Check: [`Settled/A131418.lean`](Settled/A131418.lean)
- Level: one-line
- Follows from a known theorem: Casting out nines (a number is congruent to its digit sum modulo 9), used twice. The entry contains no remark that settles it. No web search made, since it is a one-line result.
- Does the check match the printed statement? Yes. Same definition as the entry (decimal digit sum, all n >= 0 including 0), and the conclusion is "9 divides n" for every term.


### A337949

[A337949](https://oeis.org/A337949): a(n) = 2^(n*(n-1)/2) + 2^(n*(n+1)/2) for n > 0, with a(0) = 1.

> a(2*n+1) = 0 (mod 3), a(4*n+2) = 1 (mod 3), a(4*n+4) = 2 (mod 3), for n >= 0 (conjecture).
>
> Paul D. Hanna, Oct 03 2020 (the formula line itself is unsigned; name and date are the entry's author line)

**Proved.** For n >= 1 let a(n) = 2^(n(n-1)/2) + 2^(n(n+1)/2). The entry conjectures that the remainders of a(1), a(2), a(3), ... modulo 3 repeat in the pattern 0, 1, 0, 2, and this is now proved by an easy parity argument.

*Why.* 2^e mod 3 is 1 for even e and 2 for odd e, so only the parities of the exponents u = N(N-1)/2 and v = N(N+1)/2 matter; note v - u = N.
N odd: u and v have different parity, so a(N) = 1 + 2 = 0 mod 3.
N = 4n+2: u = (2n+1)(4n+1) and v = (2n+1)(4n+3) are both odd, so a(N) = 2 + 2 = 1 mod 3.
N = 4n+4: u = (2n+2)(4n+3) and v = (2n+2)(4n+5) are both even, so a(N) = 1 + 1 = 2 mod 3.

- Check: [`Settled/A337949.lean`](Settled/A337949.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Does the check match the printed statement? Yes: all three congruences, for all n >= 0, with a(0) = 1 as in the entry (the statement does not touch a(0)).


## Settled on paper only

These 24 statements have a written proof that a second agent has read and tested line by line, but no Lean file. Trust them less than the ones above.


### A091155 (on paper)

[A091155](https://oeis.org/A091155): Numbers m such that m - 2^k is squarefree for all 1 <= 2^k < m.

> It appears that m == 3 (mod 12) except for m = 2, 4, 7 and 23.
>
> T. D. Noe, Dec 23 2003 (author of the entry; the comment itself is unsigned)

**Proved.** If m minus every smaller power of 2 is squarefree, then m leaves remainder 3 on division by 12, apart from 2, 4, 7 and 23. Any other m has a difference m - 2^k that is divisible by 4 or by 9.

*Why.* The entry starts at m = 2 (m = 1 is vacuous). Let m >= 2 be a term: m-2^k is squarefree whenever 1 <= 2^k < m.

**Step 1: m = 2, m = 4 or m == 3 (mod 4).** If m > 4 is even, then m-2 and m-4 are positive and one of them is divisible by 4, a contradiction. If m > 1 and m == 1 (mod 4), then m-1 is positive and divisible by 4, a contradiction.

**Step 2: if 3 does not divide m, then m <= 32.** The numbers 1, 2, 4, 8, 16, 32 are 1, 2, 4, 8, 7, 5 (mod 9): all six residues mod 9 not divisible by 3. So 2^k == m (mod 9) for some k <= 5. If m > 32, then m-2^k is a positive multiple of 9, hence not squarefree, a contradiction.

**Step 3: small cases.** By Steps 1 and 2, a term other than 2 and 4 that is not divisible by 3 is one of 7, 11, 19, 23, 31. But 11-2 = 9, 19-1 = 18 and 31-4 = 27 are multiples of 9, so only 7 and 23 remain.

**Conclusion.** Every term except 2, 4, 7, 23 is == 3 (mod 4) and divisible by 3, hence == 3 (mod 12). The four exceptions are terms: the differences are 1 (m=2); 3, 2 (m=4); 6, 5, 3 (m=7); 22, 21, 19, 15, 7 (m=23), all squarefree. QED

- Level: easy
- Tested: All m from 2 to 1,700,000 with a squarefree sieve: 10372 terms (the entry says its b-file has 10000), and the only terms not == 3 (mod 12) are 2, 4, 7, 23. The 53 terms printed in the entry are reproduced.
- In the entry already: no. The entry says only "It appears that", and I know of no named theorem that states it.


### A387957 (on paper)

[A387957](https://oeis.org/A387957): Number of integer partitions of n with parts colored by {0, 1, 2, 3} such that the sum of colors is congruent to 1 (mod 4).

> Conjectured g.f.: (1/4) * (Product_{j>=1} 1/(1-x^j)^4 - Product_{j>=1} 1/(1-x^(2*j))^2). Conjectured g.f.: (1/4) * (G.f. of A023003(x) - G.f. of A000712(x^2)).
>
> Thomas Hutton, Nov 09 2025 (author of the entry; the formula lines are unsigned)

**Proved.** Both printed forms of the generating function are correct, and they are the same series. Averaging the two-variable generating function over the four fourth roots of unity picks out colour sum 1 mod 4, and the terms for i and -i cancel.

*Why.* A partition of this type is a multiset of pairs (part j >= 1, colour c in {0,1,2,3}), as in the entry's examples for n = 2. Let T(n,s) be the number with part sum n and colour sum s. The multiplicities of the pairs are chosen independently, so, as power series in x with coefficients in Z[w],

F(x,w) = Sum T(n,s) x^n w^s = Product_{j>=1} Product_{c=0..3} 1/(1 - w^c x^j).

For fixed n only finitely many s occur, so w may be set to a fourth root of unity. Since 1 + i^m + i^(2m) + i^(3m) is 4 if 4 | m and 0 otherwise, the partitions with s == r (mod 4) have g.f.

G_r(x) = (1/4) * Sum_{t=0..3} i^(-rt) F(x, i^t).

The four values are:

- F(x,1) = Product 1/(1-x^j)^4.
- F(x,-1) = Product 1/((1-x^j)^2 (1+x^j)^2) = Product 1/(1-x^(2j))^2 (colours 0, 2 give 1-x^j; colours 1, 3 give 1+x^j).
- F(x,i) = F(x,-i) = Product 1/(1-x^(4j)), because (1-y)(1-iy)(1+y)(1+iy) = 1-y^4.

For r = 1 the weights i^(-t), t = 0,1,2,3, are 1, -i, -1, i. The terms t = 1 and t = 3 cancel, because F(x,i) = F(x,-i). Hence

G_1(x) = (1/4) * (Product 1/(1-x^j)^4 - Product 1/(1-x^(2j))^2),

the first conjectured g.f. The second is the same series, since A023003 and A000712 have g.f. Product 1/(1-x^j)^4 and Product 1/(1-x^j)^2.

For r = 3 the weights are 1, i, -1, -i, so G_3 = G_1, the entry's first comment. QED

- Level: easy
- Tested: A direct count with the colour sum tracked mod 4 agrees with the formula for every n <= 160, for residue 1 and for residue 3 (the entry's b-file stops at n = 56). It reproduces the 33 printed terms. A separate explicit enumeration of the partitions agrees with that count for n <= 9.
- In the entry already: no. Both forms are labelled "Conjectured g.f.". The method is the standard roots-of-unity filter.


### A287614 (on paper)

[A287614](https://oeis.org/A287614): Primes of the form (1 + x)^y + (-x)^y for some positive x, y.

> Conjecture: If x is a positive number and (1 + x)^y + (-x)^y is an odd prime number, then y is other odd prime number or even power of two.
>
> Juri-Stepan Gerasimov, May 27 2017 (author of the entry; the comment is unsigned)

**Proved.** For positive integers x and y, if (1+x)^y + (-x)^y is prime, then y is an odd prime different from that value, or one of 2, 4, 8, 16, .... Any other exponent gives an algebraic factorisation.

*Why.* Here x, y are positive integers (as in the Name), and "even power of two" means 2, 4, 8, 16, ... (the entry's examples include y = 2 and 8). Let N = (1+x)^y + (-x)^y be prime.

**y odd.** Then N = (1+x)^y - x^y, and y > 1 because y = 1 gives N = 1. For d >= 2 the binomial theorem gives

(1+x)^d - x^d = Sum_{i=0..d-1} C(d,i) x^i >= 1 + d*x. (*)

Suppose y = d*e with d, e > 1. Put A = (1+x)^d, B = x^d. Then

N = A^e - B^e = (A-B)(A^(e-1) + A^(e-2)*B + ... + B^(e-1)).

The first factor exceeds 1 by (*); the second is at least A^(e-1) > 1. So N is composite, a contradiction. Hence y is an odd prime. It differs from N, because (*) with d = y gives N >= 1 + y*x > y.

**y even.** Then N = (1+x)^y + x^y. Write y = h*q with h = 2^s, s >= 1, q odd. Suppose q >= 3. Put A = (1+x)^h >= 4, B = x^h >= 1. As q is odd,

N = A^q + B^q = (A+B)(A^(q-1) - A^(q-2)*B + ... + B^(q-1)),

so A+B divides N. Also 1 < A+B < A^q + B^q = N, since A^q > A and B^q >= B. So N is composite, a contradiction. Hence q = 1 and y = 2^s with s >= 1. QED

- Level: easy
- Tested: All x <= 120 and y <= 64: 339 prime values and no violation (Miller-Rabin with the first 12 primes as bases, so the largest values are only probable primes). The 54 printed terms are reproduced.
- In the entry already: Not in A287614 itself, but it is not new to the OEIS. The cross-referenced entry A285929 states the same conjecture, followed by "The above conjecture can be proved by considering algebraic factorizations of the polynomials involved. - Jeppe Stig Nielsen, Feb 19 2023", with no proof written out. A283653 (Giovanni Resta, Mar 12 2017) also notes "3^n+2^n can be a prime with n>0 only if n is a power 


### A287723 (on paper)

[A287723](https://oeis.org/A287723): Positions of 0 in A287722; complement of A287724.

> Conjecture: -1 < n*r - a(n) < 1 for n >= 1, where r = (7 + sqrt(5))/4.
>
> Clark Kimberling, Jun 02 2017 (author of the entry; the comment is unsigned)

**Proved.** The n-th position of 0 always lies within 1 of n*(7+sqrt(5))/4. The proof gives explicit formulas for the positions and the sharper bounds -(sqrt(5)-1)/4 < n*r - a(n) < 1.

*Why.* Positions start at 1. Let f = 01001010... be the Fibonacci word, fixed by S: 0 -> 01, 1 -> 0, and let Q_j, P_j be the positions of its j-th 0 and j-th 1. Put g = (1+sqrt(5))/2, so g^2 = g+1 = (3+sqrt(5))/2. A287722 is f with 0 -> 1, 1 -> 010.

**1. P_j = floor(j*g^2).** In f = S(f) the j-th 1 ends the image of the j-th 0, so P_j is the length of S(f_1...f_(Q_j)), which is Q_j + j (one extra letter per 0). Both sequences increase and together partition the positive integers, so Q_j is the least positive integer not among the Q_i, P_i with i < j. These rules determine both sequences. By Beatty's theorem (1/g + 1/g^2 = 1), floor(j*g) and floor(j*g^2) = floor(j*g) + j obey the same rules.

**2. Positions of 0.** Each 1 of f gives two 0's, each 0 of f none. Before the j-th 1 of f stand j-1 ones and P_j-j zeros, whose images fill 3(j-1) + P_j-j = P_j+2j-3 places. The next block 010 gives

a(2j-1) = P_j+2j-2, a(2j) = P_j+2j.

**3. Bounds.** Let u = j*g^2 - floor(j*g^2); 0 < u < 1 as g^2 is irrational. Since 2r = 2+g^2,

2j*r - a(2j) = u,
(2j-1)*r - a(2j-1) = u+2-r = u - (sqrt(5)-1)/4.

So -0.3091 < -(sqrt(5)-1)/4 < n*r - a(n) < 1 for all n >= 1. QED

- Level: easy
- Tested: The word was generated by the substitution itself. For its first 392,836 zeros, exact integer arithmetic confirms the formulas for a(2j-1) and a(2j), the conjectured window and the sharper lower bound. The observed range is -0.3090147 to 0.9999963. The 61 printed terms of A287723 and 86 terms of A287722 are reproduced. Note: the program printed in A287723 has 1 -> "011", which gives 2, 7, 11, 16, 
- In the entry already: no. The proof uses the known fact that the 1's of the Fibonacci word A003849 sit at floor(j*phi^2) (A001950, counting from 1). Step 1 proves that fact, using Beatty's theorem.


### A361033 (on paper)

[A361033](https://oeis.org/A361033): a(n) = 3*(4*n)!/(n!*(n+1)!^3).

> Conjecture: a(n) is odd iff n = 2^k - 1 for some k >= 0.
>
> Peter Bala, Mar 01 2023 (author line of the entry; the comment itself is unsigned)

**Proved.** The exact power of 2 dividing a(n) = 3*(4n)!/(n!*(n+1)!^3) is 8^(s-1), where s is the number of 1s in the binary form of n+1. So a(n) is odd exactly when n+1 is a power of 2. The proof also shows that a(n) is always an integer, which the entry only says 'appears' to hold.

*Why.* Notation: C(m,j) is a binomial coefficient, v(x) the exponent of 2 in x, s(m) the number of 1s of m in binary.

**2a(n) is an integer.** For n >= 1, C(4n,n+1) = C(4n,n)*3n/(n+1), so n+1 divides 3n*C(4n,n); since gcd(n,n+1) = 1, n+1 divides 3*C(4n,n). Likewise C(3n,n+1) = C(3n,n)*2n/(n+1), so n+1 divides 2*C(3n,n). Also n+1 divides C(2n,n) (Catalan numbers). For n = 0 all this is trivial. As C(4n,n)*C(3n,n)*C(2n,n) = (4n)!/n!^4 and n!*(n+1)!^3 = n!^4*(n+1)^3, the product of the three integers

3C(4n,n)/(n+1), 2C(3n,n)/(n+1), C(2n,n)/(n+1)

equals 6*(4n)!/(n!*(n+1)!^3) = 2a(n).

**The exponent of 2.** Legendre's formula says v(m!) = m - s(m). Multiplying by 4 appends two binary zeros, so s(4n) = s(n). Since 3 is odd,

v(a(n)) = (4n - s(n)) - (n - s(n)) - 3*(n+1 - s(n+1)) = 3*(s(n+1) - 1).

Because n+1 >= 1, s(n+1) >= 1, so v(a(n)) >= 0. Hence the integer 2a(n) is even, and a(n) is an integer.

**Conclusion.** a(n) is odd iff v(a(n)) = 0, iff s(n+1) = 1, iff n+1 = 2^k for some k >= 0, that is, n = 2^k - 1. More precisely, the exact power of 2 dividing a(n) is 8^(s(n+1)-1). QED

- Level: easy
- Tested: n = 0..5000 with exact integers: a(n) is an integer, v(a(n)) = 3*(s(n+1)-1) every time, and a(n) is odd exactly at n = 0, 1, 3, 7, 15, ..., 4095. All 16 printed terms were reproduced. The three-factor product for 2a(n) was checked for n <= 300.
- In the entry already: No proof in the entry. The parity statement is immediate from a named classical theorem, Legendre's formula v2(m!) = m - s2(m). The entry prints 'a(n) = (1/2)*A007228(n)*A007226(n)*A000108(n)', which is the product used for integrality, but on integrality it only says the numbers 'appear to have the property that 3*A008977(n) is divisible by (n + 1)^3'.


### A285678 (on paper)

[A285678](https://oeis.org/A285678): Positions of 0 in A285677.

> Conjecture: a(n) - a(n-1) is in {2,3,4,5} for n>=2.
>
> Clark Kimberling, May 11 2017 (author line of the entry; the comment itself is unsigned)

**Proved.** True, and more is true: the gaps are only 2, 3 and 5, and 4 never occurs. Every second gap is 2; the others are 5 or 3, following the Fibonacci word with an extra 0 in front (0 gives 5, 1 gives 3).

*Why.* Let s: 0->01, 1->0, and f = A003849 = s(f), starting with 0. Put A = s^5(0) = 0100101001001, B = 01001001; also s^5(1) = 01001010.

**Step 1: f = A*F(f), where F: 0->A, 1->B.** Write out: s^5(1)*A = 010010100100101001001 = A*B, and s^5(0)*A = A*A. So s^5(x)*A = A*F(x) for each letter x, and letter by letter s^5(u)*A = A*F(u) for each finite word u. If u is a prefix of f, then s^5(u) is a prefix of s^5(f) = f and of A*F(u), hence of A*F(f). Let the length of u grow.

**Step 2: the replacement.** A285677 comes from reading f left to right: if the next four letters are 0010, write 2 and skip them; otherwise copy one letter. Started at the beginning of a block A or B of Step 1, this cuts

A = 0|1|0010|1|0010|0|1, writing 0121201,

B = 0|1|0010|0|1, writing 01201.

Indeed each copied 0 is followed by 1 inside its block, so no 0010 starts there, and each 0010 used lies inside its block. The reading stops exactly where the next block begins. By induction A285677 is the word 0f with 0 replaced by 0121201 and 1 by 01201.

**Step 3: the gaps.** In 0121201 the zeros are at places 1 and 6, and the next block starts with 0 at place 8: gaps 5, 2. In 01201 they are at 1 and 4, then 6: gaps 3, 2. So every a(n)-a(n-1), n >= 2, is 2, 3 or 5. QED

- Level: easy
- Tested: Literal left-to-right scan of the first 600000 letters of the Fibonacci word: 108203 zeros, with gap 2 occurring 54101 times, gap 3 20664 times, gap 5 33437 times and gap 4 never. All 59 printed terms were reproduced. The block formula of Step 2 matches 124729 letters of A285677, and the gap rule matches 57312 terms of A285678.
- In the entry already: No. The entry has no proof or comment on the conjecture. The neighbouring entries A285679 and A285683 carry Michel Dekking's proof (Oct 09 2018) of the analogous statement for the positions of 2 (gaps in {2,5}), not for the positions of 0.


### A020963 (on paper)

[A020963](https://oeis.org/A020963): a(n) = Sum_{k>=1} floor( 2*(1+sqrt(2))^(n-k) ).

> a(n) = 3*a(n-1) - 4*a(n-3) + a(n-4) + a(n-5) for n > 5 (conjectured). G.f.: x*(x^4 - 2*x^3 + x^2 - 2)/((x - 1)^2*(x + 1)*(x^2 + 2*x - 1)) (conjectured).
>
> Chai Wah Wu, Jun 02 2016

**Proved.** Both the recurrence (for every n > 5) and the generating function are correct. Each floor is twice a Pell-Lucas number, minus 1 when the exponent is even, so the sums have a rational generating function.

*Why.* Let r = 1+sqrt2, s = 1-sqrt2, Q_j = r^j + s^j. Then Q_0 = Q_1 = 2 and Q_(j+2) = 2Q_(j+1) + Q_j, so all Q_j are integers and Sum_{j>=0} Q_j x^j = (2-2x)/(1-2x-x^2).

If k > n, then 0 < 2r^(n-k) <= 2/r = 2(sqrt2-1) < 1, so these terms are 0. Hence a(n) = f_0 + ... + f_(n-1), where f_j = floor(2r^j) = floor(2Q_j - 2s^j).

- f_0 = 2 = 2Q_0 - 2.
- j odd: 0 < -2s^j <= 2(sqrt2-1) < 1, so f_j = 2Q_j.
- j >= 2 even: 0 < 2s^j <= 2s^2 = 6-4sqrt2 < 1, so f_j = 2Q_j - 1.

So F(x) = Sum f_j x^j = 4(1-x)/(1-2x-x^2) - 1/(1-x^2) - 1 = (2-x^2+2x^3-x^4)/((1-2x-x^2)(1-x^2)), because 4(1-x)(1-x^2) - (1-2x-x^2)(2-x^2) = 2-x^2+2x^3-x^4.

Taking partial sums, Sum_{n>=1} a(n)x^n = x F(x)/(1-x) = x(2-x^2+2x^3-x^4)/((1-x)^2(1+x)(1-2x-x^2)). Changing the sign of numerator and denominator gives the printed g.f.

The denominator is (1-x-x^2+x^3)(1-2x-x^2) = 1-3x+4x^3-x^4-x^5, and the numerator has degree 5. Comparing coefficients of x^n for n >= 6 gives a(n) = 3a(n-1) - 4a(n-3) + a(n-4) + a(n-5), i.e. for all n > 5. QED

- Level: easy
- Tested: Exact integer arithmetic (floors by integer square root): the 26 published terms reproduced, the recurrence checked for n = 6..400 and the g.f. for n = 1..400. The polynomial identities in the proof were expanded by script. The range n > 5 is sharp: with a(0) = 0 the recurrence would give 113 at n = 5, but a(5) = 112.
- In the entry already: no (both formulas are marked "(conjectured)"; the entry cites Amer. Math. Monthly Problem 10520, which I did not look up)


### A337951 (on paper)

[A337951](https://oeis.org/A337951): a(n) = 4^(n*(n-1)/2) + 4^(n*(n+1)/2) for n > 0, with a(0) = 1.

> a(2*n+1) = 0 (mod 5), a(4*n+2) = 3 (mod 5), a(4*n+4) = 2 (mod 5), for n >= 0 (conjecture).
>
> unsigned formula line; the entry's author is Paul D. Hanna, Oct 03 2020

**Proved.** True for all n >= 0. Since 4 = -1 modulo 5, each of the two powers of 4 is +1 or -1, and only the parity of its exponent matters.

*Why.* For n >= 1, a(n) = 4^u + 4^v with u = n(n-1)/2 and v = n(n+1)/2 = u + n. Since 4 = -1 (mod 5), a(n) = (-1)^u + (-1)^v (mod 5).

- Index 2n+1: v - u is odd, so the two signs are opposite and the sum is 0 (mod 5).
- Index 4n+2: u = (2n+1)(4n+1) is odd, and v = u + (4n+2) is odd, so the sum is -2 = 3 (mod 5).
- Index 4n+4: u = (2n+2)(4n+3) is even, and v = u + (4n+4) is even, so the sum is 2 (mod 5).

Each case holds for every n >= 0. QED

- Level: one-line
- Tested: The first 10 published terms reproduced, and all residues mod 5 checked for indices 1..600.
- In the entry already: no (it follows at once from the formula in the entry's title, but the entry does not say so)


### A288317 (on paper)

[A288317](https://oeis.org/A288317): a(n) = a(n-1) + 3*a(n-2) - 2*a(n-3) - a(n-4) for n >= 4, where a(0) = 2, a(1) = 4, a(2) = 7, a(3) = 12.

> Conjecture: a(n) is the number of letters (0's and 1's) in the n-th iteration of the mapping 00->0001, 1->00, starting with 00; see A288314.
>
> unsigned comment; the entry's author is Clark Kimberling, Jun 09 2017

**Proved.** True for all n >= 0 for the sequence as tabulated (data, g.f. and program). The title has an off-by-one slip: its recurrence "for n >= 4" gives 23 at n = 4, while the data, the g.f. and the real word length are all 22, so it should start at n = 5.

*Why.* T is one left-to-right pass: 00 becomes 0001, 1 becomes 00, a 0 not followed by 0 is copied. w_0 = 00, w_(n+1) = T(w_n), L_n = |w_n|.

**Blocks.** A = 00, E = 0100, C = 1. On a product of blocks followed by one final 0, T works block by block (E is read 0|1|00; the final 0 is copied): T(A) = 0001, T(E) = 0000001, T(C) = 00. Let g(A) = E, g(E) = AACA, g(C) = A. In each case T(X)00 = 00g(X), so T(u)00 = 00g(u) for every product u of blocks.

**Claim.** For n >= 2, w_n = 00.u_n.0, where u_n is a product of blocks ending in E or C, each C directly after an A. w_2 = 00.0100.0, so u_2 = E. Step: g(u_n) ends in A, say g(u_n) = vA. Then T(u_n) = 00v, so w_(n+1) = 0001.00v.0 = 00.Ev.0 and u_(n+1) = Ev. Each C of v lies in some g(E) = AACA, so follows an A. If u_n ends in E, v ends in C; if in AC, v ends in g(A) = E.

**Count.** If u_n has x, y, z blocks A, E, C, then u_(n+1) has 3y+z-1, x+1, y. So L_n = 3+2x+4y+z, L_(n+1) = 5+4x+7y+2z, L_(n+3) = 15+14x+25y+7z, hence L_(n+3) = 3L_(n+1)+L_n-3 for n >= 2, and for n=1 (22=21+4-3). Subtracting consecutive instances, L_m = L_(m-1)+3L_(m-2)-2L_(m-3)-L_(m-4) for m >= 5. With L_0..L_4 = 2,4,7,12,22 this is the printed data and g.f. QED

- Level: moderate
- Tested: Words generated directly for n = 0..25: lengths match the data. A compressed simulation of the literal pass, which does not use the block structure, reached n = 60, past the published n = 34; it matches all 35 data terms and satisfies the recurrence for n = 5..60. The block counts match the data and the g.f. up to n = 2000. Every step of the Claim was checked on real words for n = 2..17.
- In the entry already: no (the similar entry A286062 has a token proof by Pierre Guirguis, Nov 27 2026, for a different mapping)


### A165640 (on paper)

[A165640](https://oeis.org/A165640): Number of distinct multisets of n integers, each of which is -2, +1, or +3, such that the sum of the members of each multiset is 3.

> Conjecture: a(n) = floor(4*(n+4)/5) - floor(2*(n+4)/3).
>
> John W. Layman, Sep 23 2009 (unsigned formula line, so by the author of the entry)

**Proved.** The number of multisets of n integers from {-2, 1, 3} with sum 3 is floor((n+3)/3) - floor((n+3)/5), and the conjectured formula is the same number written another way. It holds for every n >= 1, which is the whole range of the entry.

*Why.* Let a, b, c >= 0 be the multiplicities of -2, 1, 3. We need a+b+c=n and -2a+b+3c=3. Subtracting gives 2c=3a+3-n, so a and n-1 have the same parity; write a=n-1-2t with t an integer. Then c=n-3t and b=n-a-c=5t-(n-1). Conversely, for every integer t the triple (n-1-2t, 5t-n+1, n-3t) satisfies both equations, and different t give different triples.

**Signs.** b>=0 iff t>=(n-1)/5, and c>=0 iff t<=n/3. Then a>=0 is automatic for n>=1: 3a=2(n-3t)+(n-3)=2c+n-3>=-2, so a>-1.

Hence a(n) is the number of integers t with (n-1)/5 <= t <= n/3. This is floor(n/3)-ceil((n-1)/5)+1, provided that expression is not negative. As ceil((n-1)/5)=floor((n+3)/5), the expression equals

floor(m/3)-floor(m/5), where m=n+3,

and this is >=0 because m/3>=m/5. So a(n)=floor(m/3)-floor(m/5) for all n>=1.

**The conjectured form.** For integers d>=2 and m>=0 we have ceil((m+1)/d)=floor(m/d)+1, so

floor((d-1)(m+1)/d) = (m+1)-ceil((m+1)/d) = m-floor(m/d).

Take d=5 and d=3 and note m+1=n+4:

floor(4(n+4)/5)-floor(2(n+4)/3) = (m-floor(m/5))-(m-floor(m/3)) = floor(m/3)-floor(m/5) = a(n). QED

No finite check is used.

- Level: easy
- Tested: Direct count of all (a,c) for n = 1..250 equals the conjectured formula, the form floor((n+3)/3)-floor((n+3)/5), and the count of t. All 92 published terms agree.
- In the entry already: no


### A165640 (g.f.) (on paper)

[A165640](https://oeis.org/A165640): Number of distinct multisets of n integers, each of which is -2, +1, or +3, such that the sum of the members of each multiset is 3.

> Empirical g.f.: -x*(x^7-x^4-x^2-1) / ((x-1)^2*(x^2+x+1)*(x^4+x^3+x^2+x+1)).
>
> Colin Barker, Nov 06 2014

**Proved.** Bonus item, not separately assigned: the empirical generating function in the same entry follows from the closed form. It simplifies to (1+x)/((1-x^3)(1-x^5)) - 1.

*Why.* By the item for A165640, a(n)=floor((n+3)/3)-floor((n+3)/5) for n>=1.

floor((n+3)/3) is the number of elements of {0,3,6,...} that are <=n, so its generating function over n>=0 is 1/((1-x)(1-x^3)).

floor((n+3)/5) is the number of j>=1 with 5j-3<=n, that is, the number of elements of {2,7,12,...} that are <=n, so its generating function over n>=0 is x^2/((1-x)(1-x^5)).

The difference of the two is

[(1-x^5)-x^2(1-x^3)]/((1-x)(1-x^3)(1-x^5)) = (1-x^2)/((1-x)(1-x^3)(1-x^5)) = (1+x)/((1-x^3)(1-x^5)).

Its constant term is 1, while the sequence starts at n=1, so subtract 1:

Sum_{n>=1} a(n)x^n = (1+x-(1-x^3)(1-x^5))/((1-x^3)(1-x^5)) = (x+x^3+x^5-x^8)/((1-x^3)(1-x^5)).

The numerator is -x(x^7-x^4-x^2-1). The denominator is (x-1)^2(x^2+x+1)(x^4+x^3+x^2+x+1), because 1-x^3=(1-x)(1+x+x^2) and 1-x^5=(1-x)(1+x+x^2+x^3+x^4). QED

- Level: easy
- Tested: The power series of the printed rational function agrees with the direct count for every n = 1..250.
- In the entry already: no


### A256386 (on paper)

[A256386](https://oeis.org/A256386): Numbers m such that m-2, m-1, m+1, m+2 cannot all be represented in the form x*y + x + y for values x, y with x >= y > 1.

> Conjectures: 1. A255361(a(n)) > 0 for n > 4. 2. All terms > 8 are primes. 3. All terms > 8 are terms of these supersequences: A118072, A171667, A176821, A181602, A181669.
>
> Alex Ratushnyak, Mar 31 2015

**Proved.** All three numbered conjectures are true. Every term m above 8 has the form m = 2r+1 with r, r+2, m and m+2 all prime, and the three statements follow from that.

*Why.* Since xy+x+y+1=(x+1)(y+1), a number k>=0 is representable iff k+1=AB with A>=B>=3.

**Range of m.** The entry describes its terms as the indices of A255361 surrounded by pairs of zeros, and A255361 starts at index 0. So m-2>=0, that is, m>=2. (The numbers 0 and 1 have no representable neighbour either, but the entry starts at 2.)

**Lemma.** N>=1 is not such a product iff N is in S = {1, 8, primes, twice primes}. Members of S clearly are not. Let N be outside S, so N is composite. N odd: any nontrivial factorization has both factors >=3. N=2M, M odd: M is composite, M=CD with C,D>=3, and N=(2C)D. N=4K: N is not 4 or 8, so K>=3 and N=4*K.

A term is an m>=2 with none of m-2, m-1, m+1, m+2 representable (see the entry's example), i.e. m-1, m, m+2, m+3 are all in S. S contains 1-8, 10, 11, not 9, so the terms up to 8 are 2,3,4,5,8. In particular a(5)=8, and a(n)>8 for n>5.

**Conjecture 2.** Let m>8 be a term. If m is even, m=2p and m+2=2(p+1) with p, p+1 prime and p>4: impossible, one is even. So m is odd, and m, m+2 are odd members of S, hence primes. Thus m>=11, and m-1, m+3 are even members of S above 8, so r=(m-1)/2 and r+2=(m+3)/2 are primes, with r>=5.

**Conjecture 1.** a(5)=8=2*2+2+2. If m>8, then m and m+2 are primes >3, so 3 divides m+1, and m+1=3*((m+1)/3) with (m+1)/3>=4.

**Conjecture 3.** Let m>8, so m=2r+1 with r, r+2, m, m+2 prime and r>=5.
- A118072: m=r+(r+2)-1 is prime.
- A171667: m, m+2 are twin primes, and m-1=2r and m+3=2(r+2) each have exactly 4 divisors, because r and r+2 are odd primes.
- A176821: 2r<m<m+2<2(r+2), with r, r+2 and m, m+2 twin primes.
- A181602: m-1=2r is a semiprime, m+2 is prime.
- A181669: also m=5 (mod 6), since m is odd and 3 divides m+1. QED

- Level: easy
- Tested: All 149 terms up to 2,000,000 were computed from the definition; the 40 published terms agree. Conjectures 1 and 2 hold for all of them. The lemma was checked for every k < 200,000. For conjecture 3, the A171667 divisor condition and m = 5 (mod 6) were checked for all terms from 11 to 2,000,000, and membership was checked against the published parts of the five supersequences.
- In the entry already: no. The entry only says "Conjecture 2 would follow if we establish the equivalence ...". The lemma is already a remark in A254636: "0, 7 and numbers n such that n+1 is either prime or twice a prime. - Robert Israel, Aug 05 2015".


### A256386 (Ngom's formula) (on paper)

[A256386](https://oeis.org/A256386): Numbers m such that m-2, m-1, m+1, m+2 cannot all be represented in the form x*y + x + y for values x, y with x >= y > 1.

> a(n) = A158870(n-5) - 2, n > 5 (conjectured).
>
> Lamine Ngom, Feb 12 2022

**Proved.** Bonus item from the same entry: the terms above 8 are exactly the numbers 2r+1 with r, r+2, 2r+1, 2r+3 all prime, which is A158870 shifted by 2. This also proves Ngom's comment "It appears that b(n) = a(n) for n > 5", reading b as the list that starts at 11.

*Why.* Use the item for A256386: with S={1, 8, primes, twice primes}, m is a term iff m>=2 and m-1, m, m+2, m+3 are all in S, and a term m>8 has the form m=2r+1 with r, r+2, m, m+2 all prime. (The condition m>=2 holds because the entry's terms are indices of A255361 surrounded by pairs of zeros, and A255361 starts at index 0.)

Conversely, if r, r+2, m=2r+1, m+2=2r+3 are all prime, then m-1=2r, m, m+2 and m+3=2(r+2) are in S, so m is a term. Here m>8 automatically: r=2 gives r+2=4 and r=3 gives 2r+3=9, not primes, so r>=5 and m>=11.

So the terms above 8 are exactly the set

T={2r+1 : r, r+2, 2r+1, 2r+3 all prime}.

**A158870.** Its terms are r+(r+2)+1=2r+3, with r, r+2 prime, such that 2r+3 is an upper twin prime, i.e. 2r+1 and 2r+3 are prime. So its terms minus 2 are exactly T.

**Index shift.** All terms are >=2, and exactly five of them are <=8. The smallest representable number is 8=2*2+2+2, so 2, 3, 4, 5 are terms (m-2>=0 and m+2<8), 6 and 7 are not (8 is a neighbour), and 8 is a term because 7, 8, 10, 11 are in S. All lists are increasing, so a(n) for n>5 is the (n-5)-th element of T, which is A158870(n-5)-2.

**b(n).** With r=(p-1)/2 and q=p+2 we have (q+1)/2=r+2, so the numbers p in the definition of b are exactly T. Hence b, listed from its first term 11, satisfies b(n-5)=a(n) for n>5. This is Ngom's comment up to the index shift. QED

- Level: easy
- Tested: Up to 2,000,000 the terms above 8, computed from the definition, are exactly the numbers m with m, m+2, (m-1)/2, (m+3)/2 all prime. The 33 published terms of A158870, minus 2, equal a(6)..a(38).
- In the entry already: no. The entry marks it "(conjectured)" and says "Verified for all terms < 10^9".


### A363151 (on paper)

[A363151](https://oeis.org/A363151): a(n) = denominator(Sum_{j=0..n} Bernoulli(j, 1) * Bernoulli(n - j, 1)).

> Conjecture: a(n) is cubefree. (An integer is cubefree if it is not divisible by the cube of a prime number.)
>
> Peter Luschny, May 18 2023

**Proved.** Every Bernoulli denominator is squarefree, so each product of two Bernoulli numbers has at most the square of any prime in its denominator, and adding such fractions cannot raise that. The conjecture holds for all n >= 0.

*Why.* Write B_j(1) for Bernoulli(j,1) and r(n) for the sum, so a(n) is the denominator of r(n) in lowest terms.

**Each factor has squarefree denominator.** B_0(1)=1, B_1(1)=1/2, and B_j(1)=B_j for j>=2. For odd j>=3, B_j=0. For even j>=2 the von Staudt-Clausen theorem says that the denominator of B_j is the product of the distinct primes p with p-1 dividing j. So every B_j(1) has a squarefree denominator.

**The sum.** Fix a prime p and call a rational p-integral if p does not divide its denominator in lowest terms. Sums and products of p-integral rationals are p-integral. By the first step p*B_j(1) is p-integral for every j. Hence

p^2*B_j(1)*B_{n-j}(1) = (p*B_j(1))*(p*B_{n-j}(1))

is p-integral for each j, and summing over j=0..n, p^2*r(n) is p-integral.

If p^3 divided a(n), write r(n)=u/a(n) in lowest terms, so p does not divide u. Then p^2*r(n)=u/(a(n)/p^2) is still in lowest terms and p divides a(n)/p^2, a contradiction. So no prime cube divides a(n), for every n>=0. QED

"Cubefree" cannot be sharpened to "squarefree": a(4)=180=2^2*3^2*5. The same proof settles the identical conjecture in A363152, since A363152(n)=A363151(2n).

- Level: one-line
- Tested: a(n) computed exactly for n = 0..240; every value is cubefree and all its prime factors are at most 241, so the cube test was complete. The 37 published terms agree.
- In the entry already: The entry has no proof, but the result is immediate from the classical von Staudt-Clausen theorem on denominators of Bernoulli numbers.


### A394407 (on paper)

[A394407](https://oeis.org/A394407): Positive integers k such that there is no m < k with phi(m)/tau(m) = phi(k)/tau(k).

> Conjecture: All primes p != 3 are in the sequence; equivalently, for every prime p != 3 there is no m < p with phi(m)/tau(m) = phi(p)/tau(p) = (p - 1)/2; equivalently, the sequence is a supersequence of A045344. Verified for all primes p < 10^6.
>
> Felix Huber, Mar 28 2026 (unsigned comment; name and date from the author line)

**Proved.** Every prime other than 3 is in the sequence. A smaller number m >= 2 has at least 2 divisors and too few coprime residues to reach the ratio (p-1)/2, and m = 1 reaches it only for p = 3.

*Why.* Let p be prime and suppose 1 <= m < p with phi(m)/tau(m) = phi(p)/tau(p). Since phi(p) = p - 1 and tau(p) = 2, the right side is (p - 1)/2.

**Case m >= 2.** The numbers 1 and m are two different divisors of m, so tau(m) >= 2. Among 1, ..., m the number m itself is not coprime to m, so phi(m) <= m - 1 < p - 1. Hence phi(m)/tau(m) <= (m - 1)/2 < (p - 1)/2, a contradiction.

**Case m = 1.** Here phi(1)/tau(1) = 1, so (p - 1)/2 = 1, that is p = 3.

So for a prime p != 3 there is no such m, and p is a term by the definition of the sequence. (For p = 2 the only candidate is m = 1, which is covered.) For p = 3 the value m = 1 does work, so 3 is the only prime that is not a term. A045344 lists exactly the primes other than 3, so the sequence contains A045344. QED

- Level: one-line
- Tested: Sequence regenerated for all k <= 200000: it reproduces every printed term (up to 127), and the only prime <= 200000 missing from it is 3.
- In the entry already: no (the entry only says "Verified for all primes p < 10^6.")


### A364421 [a(A190300(n)) = 3] (on paper)

[A364421](https://oeis.org/A364421): For n >= 3, r >= 0, y an integer, a(n) is the number of integral solutions to the elliptic equation y^2 = n^3 + n^2 + 2*r*n + r^2.

> Conjecture: a(A190300(n)) = 3.
>
> Thomas Scheuerle, Sep 04 2023

**False.** False as printed, but only at the first index: A190300(1) = 4 and a(4) = 2. For every index n >= 2 the statement is true, and the proof covers that too.

*Why.* **Criterion** (Visser's comment in the entry): a(n) is the number of divisors d of n^3 with g(d) = d - n^3/d even and >= 2n. Note that g increases with d.

**Counterexample, index 1.** A190300(1) = 4. For n = 4, n^3 = 64 and 2n = 8. For d = 1, 2, 4, 8, g <= 0; d = 16 gives 12 and d = 32 gives 30, both count; d = 64 gives 63, odd. So a(4) = 2, not 3. This is also the second printed term (offset 3).

**It is the only one.** Let m > 6 be composite and not Brazilian. If m = uv with 2 <= u < v-1, then m = u(v-1) + u is "uu" in base v-1, and 2 <= v-1 <= m-2, so m is Brazilian. Hence m = uv with 2 <= u <= v forces v <= u+1. If m is even, u = 2 gives m <= 6, impossible. So m, u, v are odd and v = u; with u the least prime factor, m = q^2, q an odd prime. So from index 2 on the terms are 6 and such q^2.

- a(6) = 3 is printed (r = 9, 19, 47).
- n = q^2: d = q^j, 0 <= j <= 6, all odd. g(q^3) = 0 and g(q^4) = q^2*(q^2-1) >= 8q^2 > 2n, so exactly j = 4, 5, 6 count and a(q^2) = 3. QED

- Level: easy
- Tested: a(4) = 2 and a(6) = 3, by the criterion and by direct search over r. a(p^2) = 3 for all 429 odd primes p < 3000. The composite non-Brazilian numbers below 1500 were computed from the definition: 4, 6, 9, 25, 49, 169, 289, ..., all 4, 6 or squares of odd primes.
- In the entry already: Not stated, but the counterexample is visible in the printed data: a(4) = 2 is the second term. The criterion is in Robin Visser's comment of Sep 30 2023, which says "This resolves some of Thomas Scheuerle's conjectures" without saying which ones or in which direction.


### A364421 [a(A196226(n)) = 4] (on paper)

[A364421](https://oeis.org/A364421): For n >= 3, r >= 0, y an integer, a(n) is the number of integral solutions to the elliptic equation y^2 = n^3 + n^2 + 2*r*n + r^2.

> Conjecture: a(A196226(n)) = 4.
>
> Thomas Scheuerle, Sep 04 2023

**False.** False: 690 is a term of A196226, and a(690) is at least 5 (64 by computer). The statement is true for the terms 8 and 2p with p >= 5 prime.

*Why.* **690 is a term of A196226.** 690 = 2*3*5*23, so sigma(690) = 3*4*6*24 = 1728 = 2*690 + 348, and 348 = 3 + 690/2. (R. J. Mathar's comment there also lists it.)

**a(690) >= 5.** Here 690^3 = 8*345^3 and 345^3 = 3^3 * 5^3 * 23^3 = 41063625. For j = 1, 3, 5, 9, 15, each a divisor of 345^3, put

y = 345^3/j + 2j, r = 345^3/j - 2j - 690.

Then y - 690 - r = 4j and y + 690 + r = 2*345^3/j, so y^2 - (690+r)^2 = 8*345^3 = 690^3, which is the equation y^2 = n^3 + n^2 + 2rn + r^2 with n = 690. The five values of r are

41062933, 13687179, 8212025, 4561917, 2736855,

all different and >= 0. So a(690) >= 5, and the conjecture fails at m = 690.

**What remains true.** a(8) = 4 is printed. For m = 2p, p >= 5 prime, use the entry's criterion: count d | 8p^3 with g = d - 8p^3/d even and >= 4p. Evenness means d = 2p^j or 4p^j. For d = 2p^j: j = 1 gives 2p - 4p^2 < 0, j = 2 gives 2p(p-2) >= 6p. For d = 4p^j: j = 1 gives 2p(2-p) < 0, j = 2 gives 4p^2 - 2p >= 18p. As g increases with d, exactly j = 2, 3 count in both families, so a(2p) = 4. QED

- Level: easy
- Tested: All terms of A196226 up to 13100 were computed from the definition. a(m) = 4 for all of them except m = 690 (68th term, a = 64) and m = 12978 (842nd term, a = 112), so 690 is the smallest counterexample. The five solutions for n = 690 were substituted into the equation exactly. a(2p) = 4 for all primes 5 <= p < 3000.
- In the entry already: No. The entry gives only the criterion (Robin Visser, Sep 30 2023) and does not say that this conjecture fails. A196226 lists the exceptional terms: "The terms in this sequence which are not even semiprimes are 8, 690, 12978, 176946, ... - _R. J. Mathar_, Aug 24 2023"


### A284658 (on paper)

[A284658](https://oeis.org/A284658): Positions of 1 in A284656; complement of A284657.

> Conjecture: -1 < n*sqrt(3) - a(n) < 2 for n >= 1.
>
> Clark Kimberling, Apr 08 2017 (unsigned comment; name and date from the author line)

**Proved.** True for all n >= 1, with the stronger upper bound sqrt(3) in place of 2: -1 < n*sqrt(3) - a(n) < sqrt(3). The morphism multiplies the error by 1 - sqrt(3) at each step, and an induction that tracks the next letter gives exactly these bounds.

*Why.* Let s: 0 -> 1, 1 -> 0110 and u = sqrt(3)-1, so u^2 = 2-2u and 1/2 < u < 1. For words P put f(P) = u*(number of 1s) - (number of 0s). Then f(s(0)) = u = -u*f(0) and f(s(1)) = 2u-2 = -u*f(1), so f(s(P)) = -u*f(P).

**Claim.** If Px (x a letter) is a prefix of s^k(0), then -1-u < f(P) < 1 for x = 1, and -u < f(P) < 1+u for x = 0.

Induction on k. If k = 0, P is empty, x = 0, f(P)=0. Step: a prefix Px of s^(k+1)(0) has P = s(P')t with P'c a prefix of s^k(0) and tx a prefix of s(c), so f(P) = -u*f(P') + f(t).

- c = 0: t empty, x = 1; -1-u < u-2 = -u-u^2 < f(P) < u^2 < 1.
- c = 1: -u < -u*f(P') < u+u^2 = 2-u. Adding f(t):
  - t empty, x = 0: -u < f(P) < 2-u < 1+u.
  - t = 0, x = 1: -1-u < f(P) < 1-u.
  - t = 01, x = 1: -1 < f(P) < 1.
  - t = 011, x = 0: -u < u-1 < f(P) < 1+u.

A284656 is the limit of s^k(0), k odd. Its prefix P1 ending at the n-th 1 has n ones and a(n)-n zeros, so n*sqrt(3) - a(n) = f(P1) = f(P)+u, strictly between -1 and 1+u = sqrt(3) < 2. QED

- Level: moderate
- Tested: The word was generated with 13 iterations (length 236224) and its start agrees with the printed terms. For all n <= 136384 the inequalities -1 < n*sqrt(3) - a(n) < sqrt(3) were checked exactly in integers, with no violation. The observed range is -0.95897 (n = 86464) to 1.70836 (n = 49921). The two-case claim was also checked in floating point for every prefix of s^k(0), k = 0..11.
- In the entry already: no


### A227721 (on paper)

[A227721](https://oeis.org/A227721): Floor(1/s(n)), where s(n) = (2n+1)/(2n+2) - n*log((n+1)/n).

> a(n) = 2 + 9*n + 6*n^2 (conjectured). a(n) = 3*a(n-1) - 3*a(n-2) + a(n-3) (conjectured). G.f.: (-17 + 7 x - 2 x^2)/(-1 + x)^3 (conjectured).
>
> Clark Kimberling, Jul 22 2013 (author line of the entry; the formula lines are unsigned)

**Proved.** With s(n) = (2n+1)/(2n+2) - n*log((n+1)/n), the value 1/s(n) always lies strictly between 6n^2+9n+2 and 6n^2+9n+3, so its floor is exactly 6n^2+9n+2 for every n >= 1. Two sign checks of a derivative give both bounds, with no finite check left over.

*Why.* For real t>0 and c>0 put g_c(t)=log(1+1/t)-(2t+1)/(2t(t+1))+1/(t(6t^2+9t+c)). For integers n>=1,
n*g_c(n)=1/(6n^2+9n+c)-s(n). (1)

Derivative. Since (2t+1)/(2t(t+1))=(1/t+1/(t+1))/2, the first two terms contribute
-1/(t(t+1))+(1/t^2+1/(t+1)^2)/2=(1/t-1/(t+1))^2/2=1/(2t^2(t+1)^2);
the third contributes -(18t^2+18t+c)/(t^2(6t^2+9t+c)^2). So
g_c'(t)=N_c(t)/(2t^2(t+1)^2(6t^2+9t+c)^2), where N_c(t)=(6t^2+9t+c)^2-2(t+1)^2(18t^2+18t+c).
The two parts expand to 36t^4+108t^3+(81+12c)t^2+18ct+c^2 and 36t^4+108t^3+(108+2c)t^2+(36+4c)t+2c, so
N_c(t)=(10c-27)t^2+(14c-36)t+c(c-2).

c=2: N_2(t)=-7t^2-8t<0, so g_2 strictly decreases; its limit at infinity is 0, so g_2>0.
c=3: N_3(t)=3(t+1)^2>0, so g_3 strictly increases to its limit 0, so g_3<0.

By (1), 1/(6n^2+9n+3)<s(n)<1/(6n^2+9n+2), so 6n^2+9n+2<1/s(n)<6n^2+9n+3 for every n>=1, and a(n)=floor(1/s(n))=6n^2+9n+2. No finite check is needed.

Recurrence: third differences of a quadratic vanish, so a(n)=3a(n-1)-3a(n-2)+a(n-3) for n>=4.
G.f.: hence (1-x)^3*sum_{n>=0} a(n+1)x^n=17+(44-3*17)x+(83-3*44+3*17)x^2=17-7x+2x^2, which is the printed formula (indexed from x^0; multiply by x for offset 1). QED

- Level: easy
- Tested: With 80-digit decimals: floor(1/s(n)) = 6n^2+9n+2 for n = 1..3000 (b-file stops at 1000) and for n = 10^k-1, 10^k, 10^k+1 with k = 4..12; 1/s(n)-6n^2-9n ran from 2.589 to 2.700. All 45 published terms match. The identity for N_c was checked on a grid larger than its degree, g_c' against a difference quotient, and the g.f. against 40 terms.
- In the entry already: no (all three formulas are marked "(conjectured)" and the entry has no proof; no literature search was made)


### A227721 (comment) (on paper)

[A227721](https://oeis.org/A227721): Floor(1/s(n)), where s(n) = (2n+1)/(2n+2) - n*log((n+1)/n).

> For the first, closeness to 0 is indicated by A227719 and A227720, and for the second, by A227721 and a sequence which possibly equals A094159. Conjecture: the four sequences are linearly recurrent.
>
> Clark Kimberling, Jul 22 2013 (author line of the entry; the comment itself is unsigned; the same sentence is printed in A227719 and A227720)

**Proved.** All four sequences built from the two gaps around n*log((n+1)/n) are linearly recurrent, with explicit formulas: 6n^2+9n+2, 6n^2+9n+3 (which is A094159(n+1)), floor((12n^2+9n-1)/4) for A227719 and floor((12n^2+9n+1)/4) for A227720. The recurrence printed in A227719 and A227720 has a sign slip: it starts with +2*a(n-1), not -2*a(n-1).

*Why.* (A) s(n)=(2n+1)/(2n+2)-n*log(1+1/n). The previous item gives A227721(n)=6n^2+9n+2 and 1/s(n)<6n^2+9n+3. In its notation take c=5/2: N_c(t)=-2t^2-t+5/4<0 for t>=1, so g_c decreases to 0 on [1,oo), is positive there, and 1/s(n)>6n^2+9n+5/2. So Round(1/s(n))=6n^2+9n+3=3(n+1)(2n+1)=A094159(n+1).

(B) r(n)=n*log(1+1/n)-(2n-1)/(2n) defines A227719=floor(1/r), A227720=Round(1/r). For 0<=c<=9/80 put Q=3t^2+9t/4-c (>0 for t>=1), h_c(t)=log(1+1/t)-1/t+1/(2t^2)-1/(tQ); then n*h_c(n)=r(n)-1/Q(n). Since -1/(t(t+1))+1/t^2-1/t^3=-1/(t^3(t+1)),
h_c'(t)=[t(t+1)(9t^2+9t/2-c)-Q^2]/(t^3(t+1)Q^2), and the bracket expands to (5c-9/16)t^2+(7c/2)t-c^2.
c=0: negative, so h_0 decreases to 0 and h_0>0. c=9/80: it is (63/160)t-81/6400>0 for t>=1, so h_c increases to 0 and h_c<0. Hence V-9/80<1/r(n)<V for all n>=1, where V=3n^2+9n/4.
V has fractional part (n mod 4)/4. For n mod 4=0,1,2,3 the number 1/r(n)-floor(V) lies in (-.1125,0), (.1375,.25), (.3875,.5), (.6375,.75). So
A227719(n)=floor((12n^2+9n-1)/4), A227720(n)=floor((12n^2+9n+1)/4).

(C) Both have the form q(n)=V+u(n mod 4), so q(n)-q(n-4)=24n-39, whose second differences vanish:
q(n)=2q(n-1)-q(n-2)+q(n-4)-2q(n-5)+q(n-6) for n>=7.
The two sequences in (A) are quadratics, so they satisfy a(n)=3a(n-1)-3a(n-2)+a(n-3). QED

- Level: moderate
- Tested: With 80-digit decimals: all four closed forms and the bounds -9/80 < 1/r(n)-3n^2-9n/4 < 0 hold for n = 1..3000 and around 10^k, k = 4..12. The 47 published terms of A227719 and of A227720 match, and so do their printed generating functions (47 terms each). The recurrence as printed there, "a(n) = -2*a(n-1) - a(n-2) + a(n-4) - 2*a(n-5) + a(n-6) (conjectured)", fails at n = 7 for A227719 (it gives -
- In the entry already: no (A227719, A227720 and A227721 all mark their formulas "(conjectured)", and A227721 only says "possibly equals A094159"; no literature search was made)


### A048715 (on paper)

[A048715](https://oeis.org/A048715): Binary expansion matches (100(0)*)*(0|1|10)?; or, Zeckendorf-like expansion of n using recurrence f(n) = f(n-1) + f(n-3).

> Appears to be the set of numbers x such that (x AND 5*x) = x and (x OR 3*x)/x = 3.
>
> _Gary Detlefs_, Jun 08 2024

**Proved.** The two conditions say that the 1-bits of x are also 1-bits of 5x and of 3x. This happens exactly when no two 1s of x are at distance 2 or at distance 1, which is the definition of the sequence. One caveat: 0 is a term, but the printed quotient is 0/0 there, so the statement holds literally for x >= 1.

*Why.* Let x_i be the binary digits of x (x_i = 0 for i < 0). In the defining expression every 1, except possibly the last, is followed by at least two 0s. Conversely, let x >= 1 have this property and cut its binary word in front of each 1: every piece except the last is 100...0 with at least two 0s, and the last piece is 1, 10 or again 100...0, so the word matches the expression. (x = 0 matches through the word 0.) So x is a term iff no i has x_i = x_{i+1} = 1 and no i has x_i = x_{i+2} = 1.

**Lemma.** For k >= 1: every 1-bit of x is a 1-bit of x + 2^k x iff no i has x_i = x_{i+k} = 1.

*Proof.* Digit j of 2^k x is x_{j-k}. If no such i exists, x_j and x_{j-k} are never both 1, so there is no carry and x + 2^k x = x OR 2^k x contains x. Otherwise take the least such i. For j < i+k, x_j and x_{j-k} are not both 1, so no carry arises below position i+k. There the sum has digit 1+1+0 == 0 (mod 2), but x_{i+k} = 1. QED

Let x >= 1.

- x AND 5x = x says: every 1-bit of x is a 1-bit of x + 4x. By the lemma (k=2): no i has x_i = x_{i+2} = 1.
- (x OR 3x)/x = 3 says x OR 3x = 3x: every 1-bit of x is a 1-bit of x + 2x. By the lemma (k=1): no i has x_i = x_{i+1} = 1.

Both hold iff x is a term. QED

x = 0 is a term; 0/0 is undefined, but x OR 3x = 3x holds.

- Level: easy
- Tested: The equivalence was checked for all 1 <= x < 2^20 (2744 positive terms; the b-file stops at n = 1275). The defining regular expression was compared with the 'no two 1s at distance 1 or 2' form for all x < 2^16. The quotient must be exact: with floor division the non-terms 3, 6, 12, 19, ... would also pass.
- In the entry already: no


### A242560 (on paper)

[A242560](https://oeis.org/A242560): Least positive number k such that (n!-k)/(n-k) is an integer.

> It is conjectured that a(2n) = n.
>
> unsigned comment in the entry by _Derek Orr_, May 21 2014

**Proved.** For k below N, the quotient (N!-k)/(N-k) is an integer exactly when N-k divides N. So the least k is N minus the largest proper divisor of N, which for N = 2n is n.

*Why.* More generally, for every N >= 2, a(N) = N - D(N), where D(N) is the largest proper divisor of N.

Let 1 <= k <= N-1 and put d = N - k, so 1 <= d <= N-1. Then d is one of the factors of N! = 1*2*...*N, so d divides N!. Hence

(N! - k)/(N - k) is an integer iff d divides k = N - d iff d divides N.

So the admissible k below N are exactly the numbers N - d, where d runs through the proper divisors of N. There is at least one, because d = 1 divides N. (k = N is excluded, since the denominator is 0; larger k do not matter.) The least admissible k belongs to the largest d, so a(N) = N - D(N).

Now let N = 2n with n >= 1. A proper divisor of 2n has the form 2n/q with q >= 2, so it is at most n, and n itself divides 2n. So D(2n) = n and a(2n) = 2n - n = n. QED

- Level: one-line
- Tested: a(N) was computed directly from the definition with exact factorials for all N <= 600, so a(2n) = n is checked for n <= 300. The 70 printed terms were reproduced.
- In the entry already: The entry states a stronger formula without a proof: "a(n) = A060681(n) = n - A032742(n) for n > 1. - _Alper Ferudun_, Oct 06 2026". It gives a(2n) = n at once, since A032742(2n) = n.


### A242560 (on paper)

[A242560](https://oeis.org/A242560): Least positive number k such that (n!-k)/(n-k) is an integer.

> Does a(n) = A060681(n) for n>1?
>
> _Michel Marcus_, Oct 24 2015

**Proved.** Yes. Both numbers equal n minus the largest proper divisor of n, for every n > 1.

*Why.* Yes. Let n >= 2 and let D be the largest proper divisor of n.

**a(n) = n - D.** For 1 <= k <= n-1 put d = n - k. Since 1 <= d <= n-1, d divides n!. So (n! - k)/(n - k) is an integer iff d divides k = n - d iff d divides n. The admissible k below n are therefore the numbers n - d with d a proper divisor of n. There is at least one (d = 1), and the least one is n - D.

**A060681(n) = n - D.** A060681(n) is the largest difference between consecutive divisors of n. The two largest divisors are D and n, with difference n - D. Since D = n/q for some q >= 2, D <= n/2, so n - D >= n/2. Any other two consecutive divisors lie in the interval from 1 to D, so their difference is at most D - 1 < n/2. So the largest difference is n - D.

Hence a(n) = A060681(n) for all n > 1. (For n = 1 the two differ: a(1) = 2 and A060681(1) = 0.) QED

- Level: easy
- Tested: a(n) = n - (largest proper divisor of n) was checked for 2 <= n <= 600, with a(n) computed directly from the definition. The identity A060681(n) = n - D was proved but not run separately.
- In the entry already: The entry states the formula without a proof: "a(n) = A060681(n) = n - A032742(n) for n > 1. - _Alper Ferudun_, Oct 06 2026"


### A111018 (on paper)

[A111018](https://oeis.org/A111018): Indices of Catalan numbers that are divisible by 3.

> Conjecture: The sequence contains all numbers n such that n and n+1 are both in the sequence A074940, or, equivalently, such that neither n nor n+1 is in the sequence A005836.
>
> _L. Edson Jeffery_, Dec 02 2015

**Proved.** The n-th Catalan number is divisible by 3 exactly when n and n+1 both have a digit 2 in base 3. So the numbers described are not only contained in the sequence, they are the whole sequence. This was already proved in 2015: the cross-referenced entry A265100 credits Robert Israel.

*Why.* A074940 is the set of numbers with a digit 2 in base 3, A005836 its complement, so the two formulations agree. I prove both directions: for n >= 0, 3 divides C_n iff n and n+1 both have a digit 2 in base 3.

Facts used:

1. (n+1) C_n = binom(2n,n).
2. (n+2) C_{n+1} = 2(2n+1) C_n.
3. 3 divides binom(2n,n) iff n has a digit 2. By Kummer's theorem, 3 divides it iff adding n + n in base 3 produces a carry. Digits 0 and 1 give sums at most 2, never a carry; a digit 2 gives at least 4, a carry.

**Case 1: n == 0 or 1 (mod 3).** Then 3 does not divide n+1, so by facts 1 and 3

(A) 3 divides C_n iff n has a digit 2.

The last digit of n is 0 or 1, so n+1 differs from n only in the last digit. A digit 2 of n is not the last digit, so n+1 has it too. So "n has a digit 2" is the same as "n and n+1 both have a digit 2".

**Case 2: n == 2 (mod 3).** Then n has a digit 2. Also n+2 == 1 and 2n+1 == 2 (mod 3), so n+2 and 2(2n+1) are prime to 3. By fact 2, 3 divides C_n iff 3 divides C_{n+1}. Since n+1 == 0 (mod 3), (A) applies to n+1: 3 divides C_{n+1} iff n+1 has a digit 2. QED

- Level: easy
- Tested: The equivalence, in both directions, was checked with exact Catalan numbers for 0 <= n < 3000 and with Legendre's formula for the exponent of 3 for 0 <= n < 200000. The printed terms up to 100 were reproduced.
- In the entry already: Not in A111018 itself, but the cross-referenced entry A265100 (also by Jeffery) says: "Conjecture 5: C(n) == 0 (mod 3) if and only if the base 3 representations of n and n + 1 both contain at least one 2. [This conjecture has been proved by _Robert Israel_ (see link for the proof)]." Its link is a Sequence Fans Mailing List post, December 2015, which I did not open. From memory, not looked up: the


The following were looked at too, but the entry itself already contains the proof or the counterexample, at least in part: [A010924](https://oeis.org/A010924), [A034496](https://oeis.org/A034496), [A048715](https://oeis.org/A048715), [A060264](https://oeis.org/A060264), [A115881](https://oeis.org/A115881), [A120987](https://oeis.org/A120987), [A182381](https://oeis.org/A182381), [A258455](https://oeis.org/A258455), [A272027](https://oeis.org/A272027), [A364421](https://oeis.org/A364421).


## Correct, but not new

These were marked as conjectures in the entry, but a proof already existed or another line of the entry already gives them.


### A224928

[A224928](https://oeis.org/A224928): Numbers of pairs {x, y} such that x <= y and triangular(x) + triangular(y) = 2^n.

> Conjectures: 1. a(n) = 0 for odd n > 1.
>
> Alex Ratushnyak, May 08 2013 (author of the entry; the comment itself is unsigned)

**Proved.** Asked: is it true that no 2^n with n odd and n > 1 is a sum of two triangular numbers? Yes; this is equivalent to a known result of Curtis that 2^m + 1 is a sum of two squares only when m is even or m = 3. The entry's second conjecture, about even n, is not settled here.

*Why.* Put m = n+2, odd, m >= 5. If T(x)+T(y) = 2^n then 2^m+1 = 4(T(x)+T(y))+1 = (x+y+1)^2+(y-x)^2. So it suffices to find a prime p = 3 mod 4 with odd exponent in 2^m+1 (two-squares theorem).

Let q be the largest prime factor of m.

Case q >= 5. 2^q = 2 or 5 mod 9, so 2^q+1 = 3N with 3 not dividing N; 3N = 1 mod 8 gives N = 3 mod 8. So some prime p = 3 mod 4, p > 3, has odd exponent in N, hence in 2^q+1. The order of 2 mod p divides 2q and is not 1, 2 (p > 3) or q (2^q = -1), so it is 2q; thus p > 2q and p does not divide m. Lifting the exponent: v_p(2^m+1) = v_p(2^q+1)+v_p(m/q) = v_p(2^q+1), odd.

Case q = 3. Then m = 3^k, k >= 2. Since 2^9+1 = 27·19, the same lemma gives v_19(2^m+1) = 1.

- Check: [`Settled/A224928.lean`](Settled/A224928.lean)
- Level: moderate
- Earlier work: Keenan Curtis, 'Sums of two squares: an analysis of numbers of the form 2^n + 1 and 3^n + 1' (preprint), as reported in Dresden, Hess, Islam, Rouse, Schmitt, Stamm, Warren, Yue, When is a^n + 1 the sum of two squares?, Involve 12 no. 4 (2019), https://arxiv.org/pdf/1609.04391, introduction: 'Curtis showed that 2^n + 1 is the sum of two squares if and only if n is even or n = 3.' Since T(x) + T(y) = 2^n is equivalent to (x+y+1)^2 + (y-x)^2 = 2^(n+2) + 1, conjecture 1 is exactly the case of odd exponents n+2 >= 5.
- Does the check match the printed statement? Only the first of the entry's two conjectures. For that one, yes: a(n) is the number of pairs x <= y of nonnegative integers with T(x)+T(y) = 2^n, and the claim is for all odd n > 1. The second conjecture ("a(n) is even for even n > 14") is not treated; it would imply that there is no Fermat prime above 65537, so it is out of reach. The file's header says this.


### A248982

[A248982](https://oeis.org/A248982): Sequence of distinct least positive numbers such that the average of the first n terms is a Fibonacci number.

> Conjecture: For n > 4, a(2*n+1) = A000045(n+3).
>
> Derek Orr, Oct 18 2014 (author of the entry; the formula line itself is unsigned)

**Proved.** Asked: in the greedy sequence of distinct positive integers whose running averages are all Fibonacci numbers, does a(2n+1) equal the Fibonacci number F(n+3) for every n > 4? Yes; a 2025 preprint, since withdrawn by its author, already gave a proof, and this one is machine-checked.

*Why.* F = Fibonacci, c_j = (2j+3)F(j+2) + F(j+1). Claim for j ≥ 5: the first 2j terms have sum 2jF(j+3), are all < c_j, and none equals F(m) with m ≥ j+3.

j = 5: 1,3,2,6,13,5,26,8,53,93 has sum 210 = 10F(8); c_5 = 177.

Term 2j+1: average ≤ F(j+2) needs a term ≤ F(j+2) - 2jF(j+1) < 0; average F(j+3) needs F(j+3), unused. So a(2j+1) = F(j+3).

Term 2j+2: average ≤ F(j+2) again needs a negative term; average F(j+3) needs F(j+3), just used; average F(j+4) needs (2j+2)F(j+4) - (2j+1)F(j+3) = c_j. This is larger than all earlier terms (F(j+3) < c_j), so it is new. The sum is now (2j+2)F(j+4), and all terms are ≤ c_j < c_(j+1). So the claim passes to j+1 once c_j is not a Fibonacci number.

Suppose c_j = F(m). As c_j > F(j+3), m = j+2+t with t ≥ 2, and F(m) = F(j+1)F(t) + F(j+2)F(t+1). So F(j+1)(F(t)-1) = F(j+2)(2j+3-F(t+1)) ≥ 0. Neighbouring Fibonacci numbers are coprime, so F(j+2) divides F(t)-1. But F(t)-1 ≤ F(t+1)-1 ≤ 2j+2 < F(j+2): for j = 5 this is 12 < 13, and when j grows by 1 the left side grows by 2 and the right side by at least 8. So F(t) = 1, t = 2, and then 2j+3 = F(3) = 2: impossible.

- Check: [`Settled/A248982.lean`](Settled/A248982.lean)
- Level: moderate
- Earlier work: Duc Hieu Le, Conjectures About Cyclic Numbers: Resolutions and Counterexamples, https://arxiv.org/pdf/2509.26138v1 (2025), Theorem 23, which states for every m >= 5 that a_{2m+1} = F_{m+3}. The A248982 entry itself links this paper. It was later withdrawn (v3, Nov 2025) with the comment 'Proofs in this paper were AI-generated and I just found out some of them were incorrect.' Background: S. Fried, J. Integer Seq. 28 (2025), Article 25.4.3, gives the same closed form as a conjecture and says only the disjointness of the even- and odd-indexed values was missing.
- Does the check match the printed statement? Yes for this one conjecture, with the sequence defined as the greedy rule (least unused positive number that makes the average a Fibonacci number). The entry holds two more conjectural formulas, Colin Barker's recurrence for n > 17 and his generating function; the Lean statement does not cover them. The recurrence follows from the closed forms in the proof (odd terms F(j+3), even terms c_j); I checked both formulas numerically up to n = 60.


### A144837

[A144837](https://oeis.org/A144837): a(n) = Lucas(5^n).

> Conjecture: a(n+1) == a(n) (mod 5^(n+r+1)) for n >= r.
>
> Peter Bala, Nov 14 2022

**Proved.** Asked: is Lucas(5^(n+1)) - Lucas(5^n) divisible by 5^(n+r+1) whenever r <= n? Yes; it is always divisible by 5^(2n+1), which covers every such r.

*Why.* Use the recurrence printed in the entry: a(n+1) = x^5 + 5x^3 + 5x with x = a(n). (Proof: x = u - 1/u with u = phi^(5^n), and u^5 - 1/u^5 = x^5 + 5x^3 + 5x.)

Two identities, checked by expanding:

(1) a(n+1) - x = x(x^2+1)(x^2+4)

(2) a(n+1)^2 + 4 = (x^2+4)(x^4+3x^2+1)^2

Claim: 5^(2n+1) divides a(n)^2 + 4. For n = 1: 11^2 + 4 = 125 = 5^3. Step: if 5 divides x^2+4, then x^2 = 1 mod 5, so x^4+3x^2+1 = 1+3+1 = 0 mod 5, and by (2) the power of 5 grows by at least 2.

By (1), 5^(2n+1) divides a(n+1) - a(n). If n ≥ r then n+r+1 ≤ 2n+1, which is the conjecture.

The exponent is exact: with x^2 = 5s-4, x^4+3x^2+1 = 5 - 25s + 25s^2 is not divisible by 25, and x(x^2+1) is not divisible by 5. So n ≥ r cannot be weakened.

- Check: [`Settled/A144837.lean`](Settled/A144837.lean)
- Level: easy
- Earlier work: Proved three years before the conjecture was posted: T. Lengyel, 'On p-adic properties of some Fibonacci and Lucas numbers', INTEGERS 19 (2019), #A63, Theorem 3.6, equation (3.9): the exact power of 5 in L(a·5^(n+1)) - L(a·5^n) is 2n+1 for positive integers a, n with a not divisible by 5. Take a = 1. https://math.colgate.edu/~integers/t63/t63.pdf (I read the theorem and its proof). The OEIS entry does not mention this paper.
- Does the check match the printed statement? Yes. Same congruence for all n ≥ r. Lean also covers n = 0 (with a(0) = Lucas(1) = 1), although the entry starts at n = 1, and r may be 0. Lean's route is different (Fibonacci identities), and it does not prove that the exponent 2n+1 is exact.


### A305550

[A305550](https://oeis.org/A305550): Expansion of e.g.f. Product_{k>=1} (1 + (exp(x) - 1)^k).

> Conjecture: Let k be a positive integer. The sequence obtained by reducing a(n) modulo k is eventually periodic with the period dividing phi(k) = A000010(k). For example, modulo 16 we obtain the sequence [1, 1, 3, 3, 7, 3, 15, 11, 7, 3, 15, 11, 7, 3, 15, 11, ...], with an apparent period of 4 beginning at a(4). Cf. A167137. More generally, we conjecture that the same property holds for integer sequences having an e.g.f. of the form G(exp(x) - 1), where G(x) is an integral power series.
>
> Peter Bala, Jul 08 2022

**Proved.** Peter Bala asked whether the remainders of this sequence modulo any k eventually repeat with a period dividing phi(k), and whether the same holds for every integer sequence with e.g.f. G(exp(x)-1), G an integer power series. Both are true, but Ahaan Kallat already proved the general statement in September 2026, so the Lean file is a formal check of a known result.

*Why.* Let G(y) = sum g_j y^j with integers g_j. (Here G is the product of 1+y^i, and g_j counts partitions of j into distinct parts.)

Let E(n,j) = n! [x^n] (e^x-1)^j. Two standard facts:
1. E(n,j) = j! S(n,j), S a Stirling number of the second kind.
2. E(n,j) = sum_{i<=j} (-1)^(j-i) binomial(j,i) i^n, by the binomial theorem.

So a(n) = sum_j g_j E(n,j). Fix k. If j >= k, then k divides j!, hence E(n,j). So modulo k only j < k matter, and by fact 2 a(n) is a fixed integer combination of the powers i^n, 0 <= i < k.

Let n >= k. Then i^(n+phi(k)) = i^n (mod k). Check each prime power p^e exactly dividing k. If p divides i, both sides are 0 mod p^e, since n >= k >= p^e > e. If not, use Euler: phi(p^e) divides phi(k).

So a(n+phi(k)) = a(n) (mod k) for n >= k. The least eventual period divides every eventual period, hence phi(k).

- Check: [`Settled/A305550.lean`](Settled/A305550.lean)
- Level: moderate
- Earlier work: Ahaan Kallat, 'A Proof of Bala's Congruence Conjectures for A158690', https://arxiv.org/abs/2609.07238 (7 Sep 2026). I read the PDF. Proposition 2.1: 'Let G(y) in Z[[y]], and let b(n) be defined by (3) [G(e^t-1) = Sum b(n) t^n/n!]. For every k >= 2, lambda(k) is an eventual period of b(n) modulo k. Since lambda(k) | phi(k), this implies that b(n) has an eventual period dividing phi(k).' This is exactly the general half of the claim. The A305550 half is the case G = Product(1+y^k). The method is the same as in the Lean file (m!*Stirling2 is divisible by k for m >= k, then a power-sum formula). 
- Does the check match the printed statement? Yes: both parts are proved, for A305550 and for every integer sequence with e.g.f. G(exp(x)-1). 'Period dividing phi(k)' is stated as: some p > 0 dividing phi(k) satisfies b(n+p) = b(n) mod k from some point on, which is equivalent. The infinite product is cut after n factors, with a lemma that later factors do not change the coefficient. The mod 16 example is not in the Lean theorem. It follows from the sharper version: lambda(16) = 4, and the cycle starts by n = 4, the largest exponent in 16 =


### A009003

[A009003](https://oeis.org/A009003): Hypotenuse numbers (squares are sums of 2 nonzero squares).

> Conjecture: Numbers m such that the limit: Limit_{s->1} zeta(s)*Sum_{k=1..m} [k|m]*A008683(k)*(i^k)/(k^(s - 1)) exists, which is equivalent to numbers m such that abs(Sum_{k=1..m} [k|m]*A008683(k)*(i^k)) = 0.
>
> Mats Granvik, Jul 06 2024

**Proved.** Mats Granvik asked in 2024 whether the hypotenuse numbers are exactly the m for which a certain zeta-function limit exists, or equivalently for which the sum of mu(k)*i^k over the divisors k of m is zero. Both descriptions are now proved for every m >= 1; the main step for the sum was already proved by Chai Wah Wu in 2024 (A374366).

*Why.* Let S(m) = Sum_{d|m} mu(d) i^d and D(s) = Sum_{d|m} mu(d) i^d d^(1-s).
1. Near s=1, zeta(s) = 1/(s-1) + analytic, and D(1) = S(m). If S(m)=0, then zeta(s)D(s) -> D'(1); otherwise it is unbounded. So the limit exists iff S(m)=0.
2. If a prime p=4j+1 divides m, pair each squarefree divisor d of m that is prime to p with pd: i^(pd) = i^d and mu(pd) = -mu(d), so S(m)=0.
3. If no such p divides m: chi(d) = Im(i^d), which is 1, -1, 0 for d = 1 mod 4, 3 mod 4, even, is multiplicative. So Im S(m) = Product_{p|m} (1-chi(p)), all factors 1 or 2 (for m = 1 the product is 1), and S(m) is not 0.
4. Classical: m is a hypotenuse number iff a prime p=4j+1 divides it. If m = pc with such a p, then p = u^2+v^2 (Fermat's two-square theorem). Here u and v are positive and different, because an odd prime is neither a square nor twice a square. So m^2 = (c(u^2-v^2))^2 + (2cuv)^2 is a sum of two nonzero squares. Conversely, let m^2 = a^2+b^2 and suppose only primes 2 and 4j+3 divide m. Each prime q dividing m divides both a and b (q = 2: squares are 0 or 1 mod 4; q = 4j+3: -1 is not a square mod q). Cancel q and repeat until 1 = a^2+b^2: then a or b is 0. So m is not a hypotenuse number.

- Check: [`Settled/A009003.lean`](Settled/A009003.lean)
- Level: easy
- Earlier work: https://oeis.org/A374366, a(n) = Im(Sum_{d|n} mu(d)*(i^d)), comment by Chai Wah Wu, Jul 06-07 2024: "This implies that a(n) = 0 if n has a prime factor of the form 4*m+1 and a(n) = 2^(number of prime factors of n of the form 4*m+3) otherwise. ... This means that Conjectures 1 and 2 above are true." Conjecture 1 there is: "Numbers n such that a(n) = 0 is A009003." This covers the imaginary part of the sum only. I found no earlier proof of the limit half.
- Does the check match the printed statement? Yes for this conjecture, for all m >= 1, and both halves are proved (the limit exists; the absolute value of the sum is 0). Readings chosen: 'exists' means a finite limit, with s -> 1 through complex numbers different from 1. The entry does not say real or complex, and the argument is the same for real s. Membership is defined by the title of the entry (m^2 = a^2 + b^2 with a, b > 0). Not covered: the other conjecture in the same entry, by Patrick A. Thomas (Mar 01 2020), on n-adic solutions of 


### A037301

[A037301](https://oeis.org/A037301): Numbers whose base-2 and base-3 expansions have the same digit sum.

> a(5) = 10, a(6) = 11, a(7) = 12 and a(8) = 13 is the first time that four consecutive terms appear in this sequence. Conjecture: There is no occurrence of five or more consecutive terms of a(n). Tested by exhaustive search up to a(n) = 3^29.
>
> Thomas König, Aug 15 2020

**Proved.** Asked: can five or more consecutive integers all have equal binary and ternary digit sums? No, runs have length at most four; Spiegelhofer already showed this in 2021 in the paper the entry links to.

*Why.* Write s_b(n) for the digit sum of n in base b.

(1) s_2(4q+1) = s_2(4q+2) = s_2(q) + 1: in binary the two numbers are q followed by 01 and by 10.

(2) s_3(n) has the same parity as n: n is a sum of digits d_i times 3^i, and every 3^i is odd.

Suppose 4q+1 and 4q+2 were both terms. Then s_3(4q+1) = s_2(4q+1) = s_2(4q+2) = s_3(4q+2). By (2) the left side is odd and the right side is even, a contradiction. So the sequence never contains both 4q+1 and 4q+2.

Among five consecutive integers n, ..., n+4, one of the first four is congruent to 1 mod 4, and its successor is still in the block. So five consecutive integers are never all terms, and neither is any longer block.

Four is possible: 10, 11, 12, 13 have digit sums 2, 3, 2, 3 in both bases.

- Check: [`Settled/A037301.lean`](Settled/A037301.lean)
- Level: easy
- Earlier work: Lukas Spiegelhofer, Collisions of digit sums in bases 2 and 3, arXiv:2105.11173, page 4, Remarks (https://arxiv.org/pdf/2105.11173#page=4). The A037301 entry itself links this paper. Quote: 'Note the subsequence (10, 11, 12, 13); contiguous subsequences of N of length greater than four do not appear in s2,3 , since s3 on such a subsequence contains two consecutive up-steps, while s2 decreases or stays constant after one up-step.' The paper defines s2,3 as A037301. The same parity argument, with a Lean proof, is also published for the sister sequence A330904 by Blake Stone (2026), linked in tha
- Does the check match the printed statement? Yes in substance. "Five or more consecutive terms" is read, as the example 10, 11, 12, 13 requires, as five or more consecutive integers that are all terms: for all n and all L >= 5, the numbers n, ..., n+L-1 are not all terms. A second theorem says the same for successive values a(k), ..., a(k+4). Terms are defined by the digit sums in bases 2 and 3 and compared with all printed terms.


### A092028

[A092028](https://oeis.org/A092028): a(n) is the smallest m > 1 such that m divides n^m-1.

> Each prime factor of n-1 is a solution of the equation n^x-1 == 0 (mod x), so a(n) is not greater than the smallest prime factor of n-1. Conjecture 1: All terms of this sequence are primes. Conjecture 2: a(n) is the smallest prime factor of n-1 or for n>2, A092028(n) = A020639(n-1).
>
> Farideh Firoozbakht, Mar 26 2004 (author of the entry; the comment itself is unsigned)

**Proved.** Asked: is the smallest m > 1 that divides n^m - 1 always the smallest prime factor of n - 1? Yes for every n >= 3, so it is always a prime; this follows at once from a published theorem on numbers m dividing a^m - b^m.

*Why.* Let n >= 3 and let q be the smallest prime factor of n-1.
q is admissible: n = 1 mod q, so n^q = 1 mod q.
Nothing smaller is: let m > 1 divide n^m - 1 and let p be the smallest prime factor of m. Then n^m = 1 mod p, so n is prime to p; let d be the order of n modulo p. d divides m, and d divides p-1 (Fermat). If d > 1, a prime factor of d would divide m and be at most p-1, against the choice of p. So d = 1, i.e. p divides n-1. Hence m >= p >= q.
So a(n) = q. That is Conjecture 2, and it contains Conjecture 1.

- Check: [`Settled/A092028.lean`](Settled/A092028.lean)
- Level: easy
- Earlier work: The divisibility of a^n - b^n by powers of n, arXiv:0909.2598 (https://arxiv.org/pdf/0909.2598), Theorem 1: for gcd(a,b) = 1, the n dividing a^n - b^n are those n = p1^k1 ... pr^kr (p1 < p2 < ... < pr) with pi | a^(ni) - b^(ni), 'with n1 = 1'. Taking b = 1 and i = 1 says that the smallest prime factor of any such number divides a - 1. The paper adds that the result is 'essentially contained in' an earlier reference. Related: entry A092067 holds a 2019 proof by Charlie Neder of the twin statement for n^m + 1.
- Does the check match the printed statement? Yes. Both conjectures, for every n >= 3, which is the entry's offset. a(n) is defined as the least element (infimum) of the set of admissible m, exactly as in the title.


### A171482

[A171482](https://oeis.org/A171482): a(n) = a(a(n-1)) + a(n - a(n-1) - 2) with a(0) = a(1) = a(2) = 1.

> Conjecture 1: a(n) - a(n-1) = 0 or 1.
>
> Jaroslav Krizek, Dec 09 2009 (unsigned comment by the author of the entry)

**Proved.** Jaroslav Krizek conjectured in 2009 that the sequence a(n) = a(a(n-1)) + a(n-a(n-1)-2), starting 1, 1, 1, never changes by anything other than 0 or 1 from one term to the next. This is true, and it already follows from a general theorem of Isgur and Rahman published in 2011. His second conjecture, that a(n)/n tends to 1/3, is not addressed.

*Why.* Let D(n) = a(n) - a(n-1). Since a(3) = a(1) + a(0) = 2, we have D(1), D(2), D(3) = 0, 0, 1.

Let n >= 3 and suppose D(1), ..., D(n) are all 0 or 1. Put x = a(n-1). As a(2) = 1 and each later step adds at most 1, 1 <= x <= n-2. So all indices below are between 0 and n-1.

By the rule, a(n) = a(x) + a(n-2-x) and a(n+1) = a(a(n)) + a(n-1-a(n)).

Case a(n) = x. Then a(n+1) = a(x) + a(n-1-x), so D(n+1) = a(n-1-x) - a(n-2-x) = D(n-1-x), where 1 <= n-1-x <= n-2.

Case a(n) = x+1. Then a(n+1) = a(x+1) + a(n-2-x), so D(n+1) = a(x+1) - a(x) = D(x+1), where 2 <= x+1 <= n-1.

In both cases D(n+1) equals an earlier difference, so it is 0 or 1. Induction finishes the proof, and also shows that the rule never asks for a negative index.

- Check: [`Settled/A171482.lean`](Settled/A171482.lean)
- Level: easy
- Earlier work: A. Isgur and M. Rahman, On variants of Conway and Conolly's Meta-Fibonacci recursions, Electronic J. Combinatorics 18(1) (2011), #P96, https://arxiv.org/abs/1407.0425, Proposition 1: 'Let A(n) = A(n - a - A^k(n - b)) + A(A^k(n - b)) with a >= 0, b >= 1, and k >= 1 integers. Suppose that A(n) is given b + j initial conditions (j >= 0) that satisfy: I) The b + j initial conditions are positive integers, slow-growing, and A(1) = 1. II) A(b + j + 1) is defined and satisfies A(b + j + 1) - A(b + j) in {0, 1}. Then A(n) is defined for all positive integers n, remains slow-growing, and is unbounded.'
- Does the check match the printed statement? Only Conjecture 1 of the entry's two is treated; Conjecture 2 (a(n)/n tends to 1/3) is not, and the file says so. Conjecture 1 itself matches: for every n >= 1 the integer a(n) - a(n-1) is 0 or 1. The file also proves that the index n - a(n-1) - 2 is never negative, so natural-number subtraction hides nothing.


### A306761

[A306761](https://oeis.org/A306761): Let digsum(k) = A007953(k) denote the digital sum of k. The sequence lists the smallest integer k such that digsum(k) = digsum (k/d(1)) = digsum (k/d(2)) = ... = digsum (k/d(n)) where d(i) are the n distinct prime factors of k.

> Conjecture 2: a(n)/27 is a squarefree number for n > 1.
>
> Michel Lagneau (entry author), Mar 08 2019

**False.** The tenth term is 1069808930190, and it is divisible by 49, so dividing it by 27 does not leave a squarefree number. A 2019 comment in the entry already pointed to this number. The new part is the proof that no smaller number qualifies.

*Why.* Counterexample at n = 10: a(10) = K = 1069808930190 = 2 * 3^3 * 5 * 7^2 * 11 * 13 * 17 * 29 * 31 * 37. K/27 is divisible by 49, so it is not squarefree.

**K qualifies.** K and its ten quotients K/2 = 534904465095, K/3 = 356602976730, ..., K/37 = 28913754870 all have digit sum 54.

**Nothing smaller qualifies.** Digit sums preserve residues mod 9, so 9 divides (p-1)(k/p) for every prime p dividing k. If 3 does not divide k, all ten primes are 1 mod 9, and k >= 19*37*73*109*127*163*181*... > K. If 3 divides k, taking p = 3 gives 27 | k.

If k is odd, then k >= 27*5*7*11*13*17*19*23*29*31 = 902522205585; the next candidate (37 for 31) exceeds K. That number has digit sum 45, but its fifth, 180504441117, has 36.

If k is even, it is a multiple of 54. By computer: 7210 multiples of 54 up to K have exactly ten prime factors, and only K passes.

- Check: [`refuted/A306761.cpp`](refuted/A306761.cpp)
- Level: easy
- Earlier work: Almost all of it is in the entry. Giovanni Resta wrote on Mar 08 2019 that the smallest multiple of 54 that can be a(10) is 1069808930190, 'which is also a multiple of 7^2, so the two conjectures above cannot be both true'. What was missing is only which of the two fails: one has to exclude smaller candidates that are not multiples of 54. The mod 9 argument leaves a single such number, 902522205585, and it fails. No web search was made.
- Does the check match the printed statement? The program tests exactly the definition in the entry (exactly n different prime factors, equal digit sums for k and every k/p). Differences: (1) only Conjecture 2 is refuted. Conjecture 1 (a(n) == 0 mod 54 for n > 1) is not settled; it holds at n = 10. (2) The search limits are command-line arguments and the file does not record the run. For a complete search it needs 10 prime factors, limit 1069808930190 and a prime bound of at least 4795. (3) The small check script confirms that K qualifies a


### A049473

[A049473](https://oeis.org/A049473): Nearest integer to n/sqrt(2).

> Let s(n) = zeta(3) - Sum_{k=1..n} 1/k^3. Conjecture: for n >=1, s(a(n)) < 1/n^2 < s(a(n)-1), and the difference sequence of A049473 consists solely of 0's and 1, in positions given by the nonhomogeneous Beatty sequences A001954 and A001953, respectively.
>
> Clark Kimberling, Oct 05 2014

**Proved.** Kimberling asked in 2014 whether, for every n >= 1 and a(n) the integer nearest n/sqrt(2), the remainder of the series 1/1^3 + 1/2^3 + ... is below 1/n^2 after a(n) terms but above 1/n^2 after a(n)-1 terms, and whether a(n+1)-a(n) is always 0 or 1, being 0 exactly when n is in A001954 and 1 exactly when n is in A001953. All of this is true, but it was already proved in Lean by someone else in August 2026.

- Check: [`Settled/A049473.lean`](Settled/A049473.lean)
- Earlier work: Both halves already have a public Lean proof: https://github.com/KitaKen1/oeis-a049473-zeta3-beatty (commit b3a74bf, 2026-08-21), theorem oeis_a049473_conjecture_solved in lean/OeisA49473FC.lean, lines 667-673. Google DeepMind's formal-conjectures repository lists the conjecture as solved and links to that proof: https://github.com/google-deepmind/formal-conjectures/blob/main/FormalConjectures/OEIS/49473.lean, tagged 'category research solved ... formal_proof using lean4 at' that URL. Its statement is: for n >= 1, s(a n) < 1/n^2 and 1/n^2 < s(a n - 1); and the difference a n - a(n-1) is 0 iff 


### A248802 (Conjecture 6)

[A248802](https://oeis.org/A248802): Smallest prime factor of 2^(2^n+2) + 3.

> Conjecture 6: a(44n+10) = 2383 for n >= 0 and when it is not covered by Conjectures 1-5.
>
> Chai Wah Wu, Oct 21 2019

**False.** The prediction fails: at index 3486 the prime 1759 divides the number, and it is smaller than the predicted 2383. However, a preprint from 9 December 2026 already reported that two of these seven formulas are false and corrected them.

*Counterexample.* n = 79: index 44*79+10 = 3486 is not covered by Conjectures 1-5 (3486 mod 10, 36, 84, 58, 138 = 6, 30, 42, 6, 36; covered would need 2, 16, 22, 26, 6), but 1759 divides 2^(2^3486+2)+3 and a(3486) = 1759, not 2383. Next failures: n = 135 (2203), 152 (1759), 225 (1759), 371 (1759).

- Check: [`refuted/A248802.py`](refuted/A248802.py)
- Earlier work: YES, already published. Deep Bhattacharjee, preprints.org 202612.0981 (https://www.preprints.org/manuscript/202612.0981). The v1 abstract (9 Dec 2026) says: 'We prove three more, show that the remaining two are false, and prove corrected forms of both.' The v2 abstract (10 Dec 2026, 'Proof of a Progression Law for the Least Prime Factors of Fermat-Type Numbers') says this settles all seven formulas of Chai Wah Wu: 'five hold, and two fail and are corrected'. I read both abstracts through Crossref. The full text was behind a bot check, so I have not seen which counterexamples it gives. The abst


### A321770

[A321770](https://oeis.org/A321770): Consider the tree of triples P(n, k) with n > 0 and 0 < k <= 3^(n-1), such that P(1, 1) = [3; 4; 5] and each triple t on some row branches to the triples A*t, B*t, C*t on the next row (with A = [1, -2, 2; 2, -1, 2; 2, -2, 3], B = [1, 2, 2; 2, 1, 2; 2, 2, 3] and C = [-1, 2, 2; -2, 1, 2; -2, 2, 3]); T(n, k) is the third component of P(n, k).

> Empirically: - T(n, 1) = A001844(n), - T(n, (3^(n-1) + 1)/2) = A001653(n+1), - T(n, 3^(n-1)) = A053755(n).
>
> unsigned in the entry; entry author Rémy Sigrist, Nov 18 2018

**Proved.** In the three-way tree that generates all primitive Pythagorean triples from (3,4,5), the hypotenuses at the left end, the middle and the right end of row n are 2n(n+1)+1, the (n+1)-th number s for which 2s^2-1 is a square, and 4n^2+1. The OEIS entry lists these only as observations, but they were already known; the Lean file is a correct formal proof of them.

- Check: [`Settled/A321770.lean`](Settled/A321770.lean)
- Earlier work: Janickova and Csokasi, 'Metric properties in Berggren tree of primitive Pythagorean triples', arXiv:2304.05230 (April 2023), https://arxiv.org/abs/2304.05230. First entry: Lemma 2.4 proves A^(n-1)(3,4,5) = (2n+1, 2n^2+2n, 2n^2+2n+1). Last entry: the proof of Prop. 3.7 gives C^n(3,4,5) = (4n^2+8n+3, 4n+4, 4n^2+8n+5). Middle entry: the proof of Prop. 3.6 gives the hypotenuse of B^n(3,4,5) as ((5*sqrt2-7)(3-2*sqrt2)^n + (5*sqrt2+7)(3+2*sqrt2)^n)/(2*sqrt2), the usual closed form of A001653(n+2). The middle formula is also stated as fact in A001653, which the entry cites (Stuart E Anderson, Feb 05 


### A363798

[A363798](https://oeis.org/A363798): Numbers k such that there is no prime p for which p^k + 2*k is prime.

> Includes k = (q^2-1)/2 + j*(q^2-q) for odd primes q and nonnegative integers j such that q^k + 2*k is not prime, since for primes p <> q we have q | p^k + 2*k. Conjecture: all terms are of this form.
>
> Robert Israel, Jun 23 2023 (author of the sequence, comment in the entry)

**False.** The author guessed that p^k + 2k can fail to be prime for every prime p only when one fixed small prime q forces it. That is false for k = 320000: the number always splits algebraically into two factors, and no such q exists. The result is correct, but the author added this same counterexample to the OEIS himself earlier today, so it is not a new finding.

*Counterexample.* k = 320000. It is a term: 2k = 640000 = 4*20^4 and 4 | k, so with x = p^80000 we get p^k + 2k = x^4 + 4*20^4 = ((x+20)^2+400)*((x-20)^2+400), which is composite for every p. It is not of the form: the form implies q | 2k+1 and (q-1) | k, but 2k+1 = 640001 = 29^2*761, and neither 28 nor 760 divides 320000.

- Check: [`Settled/A363798_refuted.lean`](Settled/A363798_refuted.lean)
- Earlier work: YES, already published in the OEIS. The live entry A363798 (revision #13, approved 25 Dec 2026, 14:54 UTC) has a comment by the author Robert Israel: "The conjecture is false: a counterexample (found by Google Gemini) is k = 320000." It gives the same Sophie Germain factorisation and the same check 640001 = 29^2 * 761. A363796 (revision #19) carries the same comment. The edit history shows it was first submitted at 05:55 UTC the same day. The local snapshot still holds the old revisions (#4 and #14), so the claim looked new.


### A000178

[A000178](https://oeis.org/A000178): Superfactorials: product of first n factorials.

> Empirical: a(n-1) is the determinant of order n in which the (i,j)-th entry is the (j-1)-th derivative of x^(x+i-1) evaluated at x=1.
>
> John M. Campbell, Dec 13 2016

**Proved.** The entry notes as an observation that the n X n determinant whose (i,j) entry is the (j-1)-th derivative of x^(x+i-1) at x = 1 equals 1!*2!*...*(n-1)!. This is now proved for every n >= 1; Campbell's second empirical remark (Dec 27 2016) is not covered.

*Why.* Near x = 1 write x^(x+i-1) = f(x)*g_i(x) with f(x) = x^x and g_i(x) = x^(i-1); note f(1) = 1. By Leibniz' rule the (j-1)-th derivative of f*g_i is the sum over k = 1..j of C(j-1,k-1) * g_i^(k-1) * f^(j-k) (upper indices are derivatives). So at x = 1 the matrix equals G*U, where G(i,k) = g_i^(k-1)(1), and U(k,j) = C(j-1,k-1) * f^(j-k)(1) for k <= j, U(k,j) = 0 for k > j.

U is upper triangular with diagonal entries f(1) = 1, so det U = 1.

G(i,k) = (i-1)(i-2)...(i-k+1) is 0 for k > i and (i-1)! for k = i. So G is lower triangular and det G = 0! * 1! * ... * (n-1)! = a(n-1).

Check n = 2: x^x has value 1 and derivative 1 at x = 1, x^(x+1) has value 1 and derivative 2; the determinant is 1*2 - 1*1 = 1 = a(1).

- Check: [`Settled/A000178.lean`](Settled/A000178.lean)
- Level: easy
- Earlier work: Formula line in the same entry: 'a(n) = Wronskian(1, x, x^2, ..., x^n). - Mohammed Yaseen, Aug 01 2023'. The functions in Campbell's remark are x^x times 1, x, ..., x^(n-1), and the textbook rule W(f*g_1,...,f*g_n) = f^n * W(g_1,...,g_n) with f = x^x, f(1) = 1 turns that line into the remark. So one textbook step is still needed. The entry still marks the remark 'Empirical', and I found no written proof of it. Not checked: the 492-problem list of the OEIS Open benchmark (arXiv 2608.11941), because its GitHub repositories were not accessible from this session; the paper's text does not name thi
- Does the check match the printed statement? Yes for this conjecture: order n >= 1, indices run from 0 in Lean and are shifted, ordinary real derivatives at x = 1. Difference in scope: the entry has a second empirical statement by the same author (Dec 27 2016, about f(x)/((1-x)^(i-1)) at x = 0) which the Lean file does not cover.


### A008676

[A008676](https://oeis.org/A008676): Expansion of 1/((1-x^3)*(1-x^5)).

> Conjecture: a(n) = Floor(2*(n + 3)/3) - Floor(3*(n + 3)/5).
>
> John W. Layman, Sep 23 2009

**Proved.** Asked: is the number of partitions of n into parts 3 and 5 equal to floor(2(n+3)/3) - floor(3(n+3)/5)? Yes, for every n >= 0; it is another form of a formula the entry has listed since 2013.

*Why.* a(n) counts the pairs i,j >= 0 with 3i+5j = n. Since gcd(3,5)=1, all integer solutions are i = 2n-5t, j = 3t-n (t an integer). Both are >= 0 exactly when n/3 <= t <= 2n/5. For n >= 0 we have n/3 <= 2n/5, so the number of such integers t is floor(2n/5) - ceil(n/3) + 1 (this correctly gives 0 when there is none, as for n = 1, 2, 4, 7). So a(n) = floor(2n/5) - ceil(n/3) + 1. (This is Akinari's formula in the entry.)

Now use floor(x)+ceil(n-x) = n twice: ceil(n/3) = n - floor(2n/3), and floor(2n/5) = n - ceil(3n/5) = n - floor((3n+4)/5). Hence a(n) = floor(2n/3) - floor((3n+4)/5) + 1.

Finally floor(2(n+3)/3) = floor(2n/3)+2 and floor(3(n+3)/5) = floor((3n+4)/5)+1, so the conjectured right side equals floor(2n/3) - floor((3n+4)/5) + 1 = a(n). Check n=0: 2-1 = 1.

- Check: [`Settled/A008676.lean`](Settled/A008676.lean)
- Level: easy
- Earlier work: Entry A008676, formula line stated without hedging: 'a(n) = floor((2*n+5)/5) - floor((n+2)/3). - Tani Akinari, Aug 07 2013'. This is the same function, because floor(2(n+3)/3) = n+2 - floor((n+2)/3) and floor(3(n+3)/5) = n+2 - floor((2n+5)/5). The entry also lists the order-8 recurrence, from which either formula follows by a finite check.
- Does the check match the printed statement? Yes for this conjecture: a(n) is the coefficient of x^n in 1/((1-x^3)(1-x^5)), all n >= 0 (offset 0), true floor function. Not covered: two other unproved remarks in the same entry ("it appears that a(n) gives the number of distinct multisets...", Layman 2009; "Appears to be the number of ordered triples...", Wiseman 2022).


### A034097

[A034097](https://oeis.org/A034097): Fractional part of square root of a(n) starts with digit 1.

> For any a(n) in this sequence, letting k = integer part of sqrt( a(n) ), a(n) belongs to a run of round( 1/25 + 1/5 k ) consecutive terms that differ by one (conjectured). E.g. round( 1/25 + 1/5 floor( sqrt( 330 ) ) ) =4 and 330 is in the run 328, 329, 330, 331, consecutive terms of the series differing by one.
>
> Dimitri Papadopoulos, Oct 28 2016

**Proved.** The entry asked whether each number whose square root has first decimal 1 lies in a block of exactly round(1/25 + k/5) consecutive such numbers, where k is the integer part of the root. It does, and this follows quickly from Robert Israel's 2016 description of the blocks in the same entry.

*Why.* Let m be a term, k = floor(sqrt(m)), m = k^2 + j with 0 <= j <= 2k. The first decimal of sqrt(m) is 1 exactly when k + 0.1 <= sqrt(m) < k + 0.2. Squaring and multiplying by 100 gives 20k + 1 <= 100j < 40k + 4, that is 5j >= k + 1/20 and 5j < 2k + 1/5. For integers this says k < 5j <= 2k.

So the terms belonging to k are k^2 + j for j = floor(k/5)+1, ..., floor(2k/5): a block of L = floor(2k/5) - floor(k/5) consecutive integers. The j just before and just after it still belong to k (floor(2k/5)+1 <= 2k) and fail the condition, so the run is complete.

Length: write k = 5q + r. For r = 0, 1, 2, 3, 4 we have L = q + floor(2r/5) = q, q, q, q+1, q+1, and 1/25 + k/5 is q plus 0.04, 0.24, 0.44, 0.64, 0.84, which rounds to the same.

- Check: [`Settled/A034097.lean`](Settled/A034097.lean)
- Level: easy
- Earlier work: Robert Israel's comment in A034097 itself, Oct 31 2016 (three days after the conjecture): 'Numbers n such that m^2 + m/5 < n <= m^2 + 2m/5 for some positive integer m.' This describes each run explicitly, so its length is floor(2m/5) - floor(m/5). The comment does not mention the conjecture or the rounding formula; the only step left is a five-case check modulo 5 that this equals round(1/25 + m/5).
- Does the check match the printed statement? Yes, and slightly stronger. The Lean theorem reads "run" as a complete run: the numbers just before and just after it are shown not to be terms, which the entry does not say explicitly. A term is defined by floor(10*frac(sqrt(m))) = 1, i.e. first digit after the decimal point equal to 1, for every natural number m, without using the index n. Rounding ties cannot occur, because 1/25 + k/5 is never a half-integer.


### A165719

[A165719](https://oeis.org/A165719): Integers of the form k*(k+9)/8.

> Conjecture: Valid k values are pairs of the form (8*m-1,8*m) for m=1,2,3.... If true, 17 is the only prime term.
>
> Bill McEachen, May 06 2026

**Proved.** The question was for which k >= 1 the number k(k+9)/8 is an integer, and whether 17 is the only prime that arises. It is an integer exactly when k = 8m-1 or k = 8m with m >= 1, and 17 (from k = 8) is the only prime; the first part was already contained in the entry's own formula.

*Why.* k and k+9 have opposite parity, so one of them is odd. Hence 8 divides k(k+9) exactly when 8 divides k or 8 divides k+9. For k >= 1 this means k = 8m or k = 8m-1 with m >= 1 (in the second case k+9 = 8(m+1)).

- k = 8m gives the term m(8m+9).
- k = 8m-1 gives the term (8m-1)(m+1).

The second is a product of a factor >= 7 and a factor >= 2, so it is never prime. The first is a product of m and 8m+9 >= 17, so it is composite for m >= 2; for m = 1 it is 17, which is prime. So 17 is the only prime term.

- Check: [`Settled/A165719.lean`](Settled/A165719.lean)
- Level: easy
- Earlier work: A165719 itself, https://oeis.org/A165719. Formula line: 'a(n) = k*(k+9)/8 where k=A047521(n+1)', and the comment 'for k see A047521'. A047521 is 'Numbers that are congruent to {0, 7} mod 8', which is exactly the first half of the conjecture. Harvey P. Dale's 2020 program in the entry lists the terms as 9n+8n^2 and 14+23n+8n^2, which factor as n(8n+9) and (n+2)(8n+7), so 17 being the only prime follows in one line. The same factoring argument is already written out for the sibling sequences A165717 (Bruno Berselli, Apr 07 2013) and A165718 (Derek Orr, Feb 26 2017).
- Does the check match the printed statement? Yes. k runs over 1, 2, 3, ... as in the entry's example section (k = 0 and negative k are left out there too). Both sentences are proved: 8 divides k(k+9) if and only if k = 8m-1 or k = 8m for some m >= 1, and a term v is prime if and only if v = 17. The second sentence is proved outright, not as "if true, then".


### A190302

[A190302](https://oeis.org/A190302): Smallest number h such that the decimal expansion of n*h starts with 1.

> Conjecture: a(n) < 6 for all n (verified to n = 10022141).
>
> Felix Fröhlich, Jul 28 2018

**Proved.** The question was whether the smallest multiplier h for which n*h starts with the digit 1 is always below 6. It is, for every n >= 1, because one of n, 2n, 4n, 5n always starts with 1; the related entry A187285 had already stated this bound in 2011, without a proof.

*Why.* A number starts with the digit 1 exactly when it lies in [10^j, 2·10^j) for some j ≥ 0. Let 10^k ≤ n < 10^(k+1).

- If n < 2·10^k, n itself starts with 1.
- If 2·10^k ≤ n < 4·10^k, then 10^(k+1) ≤ 5n < 2·10^(k+1), so h = 5 works.
- If 4·10^k ≤ n < 5·10^k, then 1.6·10^(k+1) ≤ 4n < 2·10^(k+1), so h = 4 works.
- If 5·10^k ≤ n < 10^(k+1), then 10^(k+1) ≤ 2n < 2·10^(k+1), so h = 2 works.

So the smallest h is at most 5 for every n ≥ 1. The value 5 occurs: for n = 2 the multiples 2, 4, 6, 8 fail and 10 works.

- Check: [`Settled/A190302.lean`](Settled/A190302.lean)
- Level: one-line
- Earlier work: A190302's formula line is 'a(n) = A187285(n) / n'. The cited entry A187285 (https://oeis.org/A187285) carries the comment 'a(n) is in {n, 2n, 3n, 4n, 5n}. [Charles R Greathouse IV, Mar 07 2011]', and its PARI program searches only up to 5*n. Dividing by n gives a(n) <= 5, which is the conjecture, seven years before it was posed. The comment states this as a fact and gives no proof.
- Does the check match the printed statement? Yes. a(n) is defined for n ≥ 1 as the smallest h ≥ 1 such that the decimal expansion of n·h starts with 1, and Lean proves a(n) < 6 for every n ≥ 1, which is the entry's range.


### A224832

[A224832](https://oeis.org/A224832): Numbers k such that the sum of reciprocals of even divisors of k is an integer.

> Conjecture: if a(n) is a non-twice even perfect numbers, the sum of reciprocals of even divisors equals 2.
>
> Michel Lagneau, Jul 21 2013 (author of the entry; the conjecture line itself is unsigned)

**False.** The entry conjectures that for every term which is not twice an even perfect number, the reciprocals of its even divisors add up to 2. This is false: for the term 308691112171541299200, which is twice the known 6-perfect number 154345556085770649600, they add up to 3.

*Why.* The even divisors of k = 2m are the numbers 2d with d | m, so their reciprocals add up to (1/2) * sum of 1/d = sigma(m)/(2m). If sigma(m) = 6m, the sum is 3. Take the known 6-perfect number

m = 154345556085770649600 = 2^15 * 3^5 * 5^2 * 7^2 * 11 * 13 * 17 * 19 * 31 * 43 * 257.

The values of sigma at these prime powers are 65535 = 3*5*17*257, 364 = 4*7*13, 31, 57 = 3*19, 12, 14, 18, 20, 32, 44, 258 = 6*43. Their product is 2^16 * 3^6 * 5^2 * 7^2 * 11 * 13 * 17 * 19 * 31 * 43 * 257 = 6m.

So k = 2m = 308691112171541299200 is a term with reciprocal sum 3, not 2. It is not twice a perfect number, because those give sum 1.

- Check: [`Settled/A224832.lean`](Settled/A224832.lean)
- Level: one-line
- Earlier work: I found no statement that the conjecture is false, but the ingredients are already in the OEIS. The entry's formula a(n) = 2*A325637(n) (Amiram Eldar, Jun 26 2024) links it to multiply-perfect numbers with even abundancy; the counterexample 308691112171541299200 is term 28 of the entry's own b-file (https://oeis.org/A224832/b224832.txt); and its half, 154345556085770649600, is the first term of A046061 (6-multiperfect numbers), which a search summary of the Prime Pages glossary credits to Carmichael, 1907. Not checked: the 492-problem list of the OEIS Open benchmark (arXiv 2608.11941), because
- Does the check match the printed statement? Yes. The Lean predicate asks for a positive sum (k has an even divisor), exactly as the entry's Maple program does. It shows one term that is not twice an even perfect number and has sum 3; it does not say which index n that term has.


### A267604

[A267604](https://oeis.org/A267604): Decimal representation of the middle column of the "Rule 175" elementary cellular automaton starting with a single ON (black) cell.

> a(n) = A086224(n-2), for n > 1. a(n) = ceiling((7/4)*2^n - 1).
>
> Altug Alkan, Jan 18 2016

**Proved.** Run the cellular automaton Rule 175 from one black cell and read the first n+1 cells of its middle column as a binary number. The result is 7*2^(n-2) - 1 for n > 1 and ceiling((7/4)*2^n - 1) for all n >= 0, as Alkan conjectured in 2016; this already followed from a formula stated without proof in OEIS A266678.

*Why.* In binary 175 = 10101111; only the bits for the neighbourhoods 110 and 100 are 0. So a cell becomes white exactly when its left neighbour is black and its right neighbour is white.

Row 0 has only cell 0 black, so in row 1 only cell 1 is white. If exactly one cell j is white, then in the next row exactly cell j-1 is white. So row t >= 1 has one white cell, at position 2-t. The middle column (position 0) is therefore 1,1,0,1,1,1,... with its only 0 at t = 2.

Reading in base 2: a(0), a(1), a(2) = 1, 3, 6 and a(n) = 2a(n-1)+1 for n >= 3. So a(n)+1 doubles each time, and a(n) = 7*2^(n-2) - 1 = A086224(n-2) for n >= 2.

For n >= 2 the number (7/4)*2^n - 1 is this integer. For n = 0, 1 it is 0.75 and 2.5, with ceilings 1 and 3.

The other two conjectures (Barker's recurrence and g.f.) follow by substitution.

- Check: [`Settled/A267604.lean`](Settled/A267604.lean)
- Level: easy
- Earlier work: Not in A267604 itself, but in the sister entry A266678 that it is built from ("Middle column of the Rule 175 elementary cellular automaton", https://oeis.org/A266678). That entry states as fact, without proof: "a(n)=1 for n>=3. - R. J. Mathar, Aug 08 2025" and "G.f.: 1 + x + x^3/(1-x)" (Elmo R. Oliveira, Sep 24 2025). A267604(n) is by definition the first n+1 terms of A266678 read in base 2, so both conjectured formulas follow in one line. A265186 also displays the pattern of the single moving 0.
- Does the check match the printed statement? The Lean theorem says exactly what Altug Alkan's two formulas say. The entry prints two more conjectured formulas, by Colin Barker (Jan 18 2016 and Apr 20 2019): a(n) = 3*a(n-1)-2*a(n-2) for n>3, and the g.f. (1-x^2+x^3)/((1-x)*(1-2*x)). They are not in the Lean file. Both follow at once from the formula, so all four are settled, but only two are formally proved. The automaton is modelled on an infinite line with white background, as in the entry's program.


### A298865

[A298865](https://oeis.org/A298865): The primes p and products 4*p in increasing order.

> Conjecture: except for the first term, these are the nonsquares n for which there is a unique pair (x,y) such that x^2 - y^2 = n and x > y >= 0; see A257408.
>
> Clark Kimberling, Feb 13 2018 (unsigned comment by the author of the entry)

**Proved.** Clark Kimberling conjectured that, apart from 2, the primes and four-times-primes are exactly the nonsquare numbers that are a difference of two squares x^2 - y^2 (x > y >= 0) in exactly one way. This is true, and it already followed from a published formula for the number of such representations.

*Why.* Let n be a nonsquare, r = x-y, s = x+y. Pairs with x^2 - y^2 = n, x > y >= 0 correspond to factorizations n = r*s with r < s and r, s of equal parity (back: x = (r+s)/2, y = (s-r)/2; r = s would make n a square).

Fact F: a nonsquare m >= 2 equals 1*m, and has another factorization r*s, r < s, exactly when it is composite (m = a*b with a, b > 1 forces a != b).

- n odd: parity is automatic, so by F the pair is unique exactly when n is prime.
- n even: r and s are both even, so n = 4m, m = (r/2)(s/2), with no further condition. m is also a nonsquare, so by F the pair is unique exactly when m is prime. (n = 4t+2 has no pair.)

Result: the odd primes and the numbers 4p (never squares), that is, the sequence without its first term 2.

- Check: [`Settled/A298865.lean`](Settled/A298865.lean)
- Level: easy
- Earlier work: It is an immediate corollary of a published theorem. M. A. Nyblom, On the Representation of the Integers as a Difference of Squares, Fibonacci Quart. 40 (2002), 243-246, https://www.fq.math.ca/Scanned/40-3/nyblom.pdf, Theorem 1.1 (read by me) gives the exact number of representations as a difference of two squares of nonnegative integers. OEIS A034178 states the same count (Bernard Schott, Apr 11 2019, citing Crux Mathematicorum Problem 1717, 1993; I did not open the Crux page): 'a(n) = 0 if n == 2 (mod 4)', 'a(n) = floor((A000005(n) + 1)/2) if n == 1 or n == 3 (mod 4)', 'a(n) = floor((A000005
- Does the check match the printed statement? Yes. The sequence is treated as the set of all p and 4p; "except for the first term" is the set minus {2}, and a separate theorem shows that 2 is its smallest element. x, y, n are natural numbers and the equation is written x^2 = y^2 + n to avoid subtraction. Both directions are proved.


### A069004

[A069004](https://oeis.org/A069004): Number of times n^2 + s^2 is prime for positive integers s < n.

> Stronger conjecture: Let pi(n) be the prime counting function (A000720). Then pi(n) >= a(n) >= pi(n)/5 for n>1, with the following equalities: pi(2)=a(2), pi(10)=a(10) and a(12)=pi(12)/5.
>
> T. D. Noe, Feb 26 2007

**False.** The entry claims that the number of s < n for which n^2 + s^2 is prime is never larger than the number of primes up to n. That is false: for n = 512720 there are 42666 such s, but only 42493 primes up to n. I recomputed this with two programs and it holds. However, someone else already published the same counterexample, with the same n, on 10 September 2026, so it is not a new discovery.

*Counterexample.* n = 512720 = 2^4*5*13*17*29: a(n) = 42666 > 42493 = pi(n). Further failures found: n = 544765 (45365 > 44930), n = 640900 (52368 > 52140), n = 2371330 = 2*5*13*17*29*37 (181405 > 174343, about 4 percent). Only the upper bound pi(n) >= a(n) is refuted; the lower bound a(n) >= pi(n)/5 was not attacked.

- Check: [`refuted/A069004.py`](refuted/A069004.py)
- Earlier work: YES, with exactly the same n. google-deepmind/formal-conjectures PR #5453 (author j2d9w5xtjn-png, title 'fix(OEIS/69004): the upper bound in conjecture2 fails at n = 512720', opened and merged 10 Sep 2026) gives a(512720) = 42666 > pi(512720) = 42493 and does not claim minimality (https://github.com/google-deepmind/formal-conjectures/pull/5453; I read the PR page through a web-fetch summary). I read the resulting file FormalConjectures/OEIS/69004.lean directly: it marks conjecture2 as solved (false) and has a theorem conjecture2.variants.upper_bound_false citing n = 512720. It also points to a


### A196020

[A196020](https://oeis.org/A196020): Irregular triangle read by rows: T(n,k), n >= 1, k >= 1, in which column k lists the odd numbers interleaved with k-1 zeros, and the first element of column k is in row k(k+1)/2.

> Conjecture: T(n,k) is the difference between the square of the total number of partitions of all positive integers <= n into exactly k consecutive parts, and the square of the total number of partitions of all positive integers < n into exactly k consecutive parts.
>
> Omar E. Pol, Feb 14 2018

**Proved.** Omar E. Pol conjectured that every entry T(n,k) of this triangle equals N(n)^2 - N(n-1)^2, where N(n) counts the partitions of all numbers from 1 to n into exactly k consecutive parts. This is true for all n, k >= 1 and now has a machine-checked proof, but it already followed from OEIS comments of 2018 and 2020.

- Check: [`Settled/A196020.lean`](Settled/A196020.lean)
- Earlier work: https://oeis.org/A235791 has the comment: "Conjecture: T(n,k) is also the total number of partitions of all positive integers <= n into exactly k consecutive parts ... - Omar E. Pol, Apr 28 2017, Nov 24 2020", followed by "The above conjecture is true. The proof will be added soon (it uses the generating function for the columns). - N. J. A. Sloane, Nov 24 2020". That entry also gives the column generating function x^(k*(k+1)/2)/((1-x)*(1-x^k)). https://oeis.org/A236104 says its entries are the squares of A235791, and A196020 itself has the formula "T(n,k) = A236104(n,k) - A236104(n-1,k) ... -


### A213859

[A213859](https://oeis.org/A213859): a(n) = 2^n mod (n+2).

> 1. Indices of zeros: 2^(x+2)-2, x >= 0.
>
> Alex Ratushnyak, Jun 22 2012 (unsigned comment by the author of the entry)

**Proved.** Alex Ratushnyak conjectured that 2^n mod (n+2) is 0 exactly for n = 2^(x+2) - 2 with x >= 0, that is for n = 2, 6, 14, 30, and so on. This is true and now machine-checked, but Robert Israel gave the same argument in 2015 for the sister sequence A213381; conjectures 2 to 4 of the entry are not addressed.

- Check: [`Settled/A213859.lean`](Settled/A213859.lean)
- Earlier work: https://oeis.org/A213381 (n^n mod (n+2), same author, conjecture 1 in the same words) has this comment by Robert Israel, May 05 2015: "Conjecture 1) is true: with m = n+2, a(n) = (-2)^(m-2) mod m = 0 iff m divides 2^(m-2), i.e., m = 2^k for some k with k <= m-2 (which is true for k >= 2)." The condition "m divides 2^(m-2)" is exactly A213859(n) = 0, because the sign does not matter for divisibility, so his argument covers A213859 word for word. The A213859 entry does not cite it and still lists the statement as a conjecture.


### A233656

[A233656](https://oeis.org/A233656): a(n) = 3*a(n-1) - 2*(n-1), with a(0) = 1.

> Conjecture: Last digit of a(n) has repeating pattern of 20 digits as follows: {1, 3, 7, 7, 5, 7, 1, 1, 9, 1, 5, 5, 3, 5, 9, 9, 7, 9, 3, 3}, with an equal frequency of the five odd digits.
>
> Richard R. Forberg, Dec 14 2013 (unsigned comment by the author of the entry)

**Proved.** Richard R. Forberg conjectured that the last digits of the sequence a(n) = 3*a(n-1) - 2*(n-1), a(0) = 1, repeat for ever with a given block of 20 digits in which 1, 3, 5, 7 and 9 occur equally often. This is true and now machine-checked, but it follows at once from the formula a(n) = (1 + 3^n + 2n)/2 already in the entry.

- Check: [`Settled/A233656.lean`](Settled/A233656.lean)
- Earlier work: https://oeis.org/A233656 has the formula line "a(n) = (1 + 3^n + 2*n)/2" (Colin Barker, Dec 17 2013). So 2*a(n) = 1 + 3^n + 2n; modulo 20, 3^n has period 4 and 2n has period 10, hence the last digit has period 20. The definition and the listed terms are already enough: a(20) = 1743392221 ends in 1 like a(0), and the recurrence depends only on the last digit and n mod 10. I found no place where someone states this as a proof of the conjecture.


### A258454

[A258454](https://oeis.org/A258454): Numbers n such that phi(n) = 2*phi(n-2).

> Conjecture: a prime p is in the sequence iff p is a Fermat prime (A019434).
>
> Unattributed comment; the entry's author is Jaroslav Krizek, Sep 24 2015

**False.** The counterexample is right: 83623937 is a prime with phi(p) = 2*phi(p-2), and it is not a Fermat prime. It is also the smallest one. But this is old news. The OEIS entry has said so directly under the conjecture since 2015, and related entries had it in 2013, so it should not be counted as a new result. The one leftover is that the Fermat primes entry, A019434, still lists the same false conjecture without a correction.

*Counterexample.* p = 83623937 = 2^18*11*29 + 1 is prime and not a Fermat number. p-2 = 83623935 = 3*5*17*353*929, so phi(p-2) = 2*4*16*352*928 = 41811968, and 2*phi(p-2) = 83623936 = phi(p). So p is in A258454.

- Check: [`refuted/A258454.py`](refuted/A258454.py)
- Earlier work: Yes, long known, and stated in the entry itself. Directly below the conjecture, A258454 has: 'This is not correct: the first non-Fermat prime term is 83623937 = 2^18*11*29 + 1. - Joerg Arndt, Oct 11 2015'. It is also older than the conjecture. A232720 (Michel Marcus, Nov 28 2013) says its 6th term, 83623937, 'is prime but is not a Fermat number'. A074057 has a comment by Marcus from the same day that the corresponding conjecture there 'appears to be false' because of 83623937. A050474 traces the solution x = 83623935 of 2*phi(x) = x+1 back to D. H. Lehmer (1932). Web searches turned up the sam


### A352425

[A352425](https://oeis.org/A352425): Irregular triangle read by rows in which row n lists the partitions of n into an odd number of consecutive parts.

> Conjecture: the total number of parts in all partitions of n into an odd number of consecutive parts equals the sum of odd divisors of n that are <= A003056(n). In other words: row n has A341309(n) terms.
>
> Omar E. Pol, Mar 15 2022 (author of the entry; the comment itself is unsigned; also stated in A341309, signed Mar 16 2022)

**Proved.** Write n in every possible way as a sum of an odd number of consecutive positive integers and count all the summands used. The total equals the sum of the odd divisors d of n with 1+2+...+d at most n; OEIS still lists this as a conjecture, but it follows directly from a theorem published by Robert Guy in 1982.

- Check: [`Settled/A352425.lean`](Settled/A352425.lean)
- Earlier work: Robert Guy, 'Sums of Consecutive Integers', Fibonacci Quarterly 20 (Feb 1982), pp. 36-38, Theorem 1, https://www.mathstat.dal.ca/FQ/Scanned/20-1/guy.pdf : 'C_o(n) is the number of odd divisors d of n such that d(d+1)/2 <= n', where C_o(n) counts representations of n as a sum of an odd number of consecutive positive integers. I read the printed page. The proof shows that the number of terms b is itself the odd divisor, and that the first term a = n/b - (b-1)/2 is fixed by b. Adding up b instead of counting gives the conjecture, because d(d+1)/2 <= n means d <= A003056(n). OEIS also has it in pi


### A379907

[A379907](https://oeis.org/A379907): Triangle read by rows: T(n, k) = Sum_{i=0..n-k} (-1)^(n - k - i) * binomial(n - k, i) * binomial(k + 2*i, i) * (k + 1) / (k + 1 + i).

> Conjecture: T(n, k) = T(n, k-1) + T(n-1, k-1) - T(n-1, k-2) - T(n-2, k-2) for 2 <= k <= n.
>
> Werner Schulte, Jan 05 2025 (the line itself is unsigned; he is the author of the entry)

**Proved.** The entry for this number triangle conjectures that every entry T(n, k) with 2 <= k <= n equals T(n, k-1) + T(n-1, k-1) - T(n-1, k-2) - T(n-2, k-2). This is now formally proved for all such n and k, but it also follows in two lines from the generating function already printed in the entry.

- Check: [`Settled/A379907.lean`](Settled/A379907.lean)
- Earlier work: No earlier written proof was found, but the entry's own unconditional formula line gives the recurrence in two lines. Quote (%F, https://oeis.org/A379907): "Riordan array ((1 + t - sqrt(1 - 2*t - 3*t^2))/(2*t*(1 + t)), (1 + t - sqrt(1-2*t-3*t^2))/2)." This says T(n,k) = [t^n] g(t)*f(t)^k with f = (1+t-sqrt(1-2t-3t^2))/2. Squaring out the root gives f^2 = f + t*f - t - t^2 (I checked this symbolically). Multiplying by g*f^(k-2) and taking the coefficient of t^n gives exactly T(n,k) = T(n,k-1) + T(n-1,k-1) - T(n-1,k-2) - T(n-2,k-2). The entry states this formula as a fact, not as a conjecture, a


### A059324

[A059324](https://oeis.org/A059324): Numbers n such that 6n + 5 is composite.

> Conjecture: There exists no pair of primes (p, q > p^2) such that q - p^2 = 6*n - 4 (see A138479).
>
> Philippe LALLOUET, Mar 20 2008

**Proved.** The entry conjectured that when 6n+5 is composite, no prime q lies exactly 6n-4 above the square of a prime p. This is true, but it was already recorded as known in the related entry A138685 in April 2008; the Lean file adds a short formal proof.

*Why.* Let n be a term, so 6n+5 is composite (hence n >= 1), and suppose p and q = p^2+6n-4 are primes with q > p^2.

- p = 2: q = 6n, not prime.
- p = 3: q = 6n+5, composite by assumption.
- p > 3: p^2 leaves remainder 1 mod 3, so q = 1+0-4 = 0 mod 3; and q > p^2 > 3, so q is not prime.

Every case is a contradiction. (Conversely, if 6n+5 is prime and n >= 1, then p = 3, q = 6n+5 is such a pair. So among the numbers n >= 1 the property describes the sequence exactly. At n = 0 there is also no such pair, although 5 is prime, simply because q = p^2-4 < p^2.)

- Check: [`Settled/A059324.lean`](Settled/A059324.lean)
- Level: one-line
- Earlier work: https://oeis.org/A138685 ("Numbers k such that there is no prime of the form 2k + p^2 for any prime p"), formula line signed N. J. A. Sloane, Apr 20 2008: "Based on comments from Zak Seidov, Don Reble and M. F. Hasler, we now know that these are the numbers k such that k == 1 (mod 3) and 2k + 9 is composite." Put k = 3n-2: then k == 1 (mod 3) always, 2k = 6n-4 and 2k+9 = 6n+5, which is exactly this conjecture. That entry states the result as known but does not print a proof. The programs in https://oeis.org/A138479, the entry the conjecture itself cites, already use the same rule: Farideh Firo
- Does the check match the printed statement? Yes. The entry does not say which n is meant; the Lean file takes n to be a term of the sequence (6n+5 > 1 and not prime), which is the only reading under which the sentence is true. p, q are primes with q > p^2, and the difference is taken in the integers.


### A133212

[A133212](https://oeis.org/A133212): a(n) = 4*a(n-1) - 6*a(n-2) + 4*a(n-3), n > 3; a(0) = 1, a(1) = 4, a(2) = 12, a(3) = 32.

> Conjecture: a(n) = 2*A038503(n+3) if n > 0.
>
> R. J. Mathar, Oct 23 2007

**Proved.** R. J. Mathar conjectured in 2007 that for n > 0 the sequence 1, 4, 12, 32, 72, 144, ... (a(n) = 4a(n-1) - 6a(n-2) + 4a(n-3) for n > 3) is twice the sum of every fourth entry, starting with 'choose 0', of row n+3 of Pascal's triangle. This is true, and it already follows from the recurrence listed in A038503 since 2004 by comparing three values.

*Why.* Let s(N) = A038503(N), the sum of binomial(N,k) over all k divisible by 4. Adding the binomial expansions of (1+w)^N over the four fourth roots of unity w = 1, i, -1, -i gives

4 s(N) = 2^N + (1+i)^N + 0^N + (1-i)^N.

For N >= 1 the term 0^N is 0. The numbers 2, 1+i, 1-i are the roots of (x-2)(x^2-2x+2) = x^3 - 4x^2 + 6x - 4. Hence s(N) = 4s(N-1) - 6s(N-2) + 4s(N-3) for all N >= 4.

So b(n) = 2 s(n+3) satisfies b(n) = 4b(n-1) - 6b(n-2) + 4b(n-3) for n > 3, which is the rule defining a(n).

The starting values agree: s(4) = 1+1 = 2, s(5) = 1+5 = 6, s(6) = 1+15 = 16, so b(1), b(2), b(3) = 4, 12, 32 = a(1), a(2), a(3). By induction a(n) = b(n) for all n >= 1.

(At n = 0 it fails: a(0) = 1 but 2 s(3) = 2.)

- Check: [`Settled/A133212.lean`](Settled/A133212.lean)
- Level: one-line
- Earlier work: The entry's own definition combined with the cited entry A038503 (https://oeis.org/A038503), whose formula section says 'a(n) = 4a(n-1) - 6a(n-2) + 4a(n-3)' (Paul Barry, Jul 25 2004). Both entries carry the signature (4,-6,4). A133212 has this recurrence by definition for n > 3, so comparing three values settles it: 4, 12, 32 = 2*(2, 6, 16). It also follows from the two e.g.f.s in the entries (A133212: Stefano Spezia, Jan 03 2023; A038503: Peter Luschny, Jul 10 2012): twice the third derivative of the second equals the first plus 1, so they differ only at n = 0.
- Does the check match the printed statement? Yes. a is defined by the entry's recurrence and starting values, A038503 as the sum of binomial(n,k) over k <= n divisible by 4, and the theorem is a(n) = 2*A038503(n+3) for every n > 0. No difference found.


### A141419

[A141419](https://oeis.org/A141419): Triangle read by rows: T(n, k) = A000217(n) - A000217(n - k) with 1 <= k <= n.

> Conjecture: 2*n + 1 is composite if and only if gcd(t(n,m),m) != 1, for some m.
>
> L. Edson Jeffery, Jan 30 2018

**False.** The printed claim, that 2n+1 is composite exactly when gcd(t(n,m), m) differs from 1 for some m, is false: for n = 3 and m = 3 the gcd is 3, yet 7 is prime. It is probably a misprint, and with gcd(t(n,m), 2n+1) in its place the claim is true.

*Why.* Take n = 3. Row 3 of the triangle is 3, 5, 6, and gcd(t(3,3),3) = gcd(6,3) = 3, which is not 1; but 2*3+1 = 7 is prime. In fact t(n,3) = 3(n-1), so the condition on the right holds for every n >= 3 (with m = 3) and says nothing about 2n+1.

Probably gcd(t(n,m), 2n+1) was meant, and that version is true. Put N = 2n+1; then 2*t(n,m) = m*(N-m).

- N prime: N divides neither m nor N-m for 1 <= m <= n, so every gcd is 1.
- N composite: its least prime factor p is odd and p^2 <= N, so p <= n. Take m = p: p divides p*(N-p) = 2*t(n,p), hence p divides t(n,p), and p divides N, so the gcd is not 1.

- Check: [`Settled/A141419.lean`](Settled/A141419.lean)
- Level: one-line
- Earlier work: Nobody in the entry says that the conjecture is false, but its own data contradict it (row 3 is 3, 5, 6), and so does the later formula by Stefano Spezia (Oct 14 2018), 'T(n, 3) = A008585(n - 1) for n > 2', that is t(n,3) = 3(n-1). No web search was made (one-line result).
- Does the check match the printed statement? Yes for the statement as printed, with n >= 1 and 1 <= m <= n made explicit. The file also proves the presumably intended version with gcd(t(n,m), 2n+1); that version is not what the entry prints. This should be reported as a probable misprint, not as a deep refutation.


### A143132

[A143132](https://oeis.org/A143132): Binomial transform of [1, 5, 15, 35, 70, 0, 0, 0, ...].

> Conjecture: rightmost digit of terms is cyclic: (1, 6, 6, 6, ... repeat).
>
> unsigned comment in the entry by Gary W. Adamson, Jul 27 2008

**Proved.** The question was whether the last digits of the binomial transform of 1, 5, 15, 35, 70 repeat 1, 6, 6, 6 forever. Yes; the terms are values of a degree-4 polynomial already listed in the entry, so a finite check settles it.

*Why.* Count from n = 0: a(n) = 1 + 5 C(n,1) + 15 C(n,2) + 35 C(n,3) + 70 C(n,4).
Mod 5 only the 1 survives, so every term ends in 1 (if odd) or 6 (if even).
Mod 2, a(n) = 1 + n + C(n,2) + C(n,3). This has period 4 mod 2, because C(n+4,2) = C(n,2) + 4n + 6 and C(n+4,3) = C(n,3) + 4 C(n,2) + 6n + 4. For n = 0, 1, 2, 3 it is 2^n = 1, 2, 4, 8 (full row sums of Pascal's triangle): odd, even, even, even.
So the last digits are 1, 6, 6, 6, repeated.

- Check: [`Settled/A143132.lean`](Settled/A143132.lean)
- Level: one-line
- Earlier work: https://oeis.org/A143132, formula line by T. D. Noe, Aug 22 2008: "a(n) = (552 - 1190*n + 895*n^2 - 280*n^3 + 35*n^4)/12". Since 12*a(n) is a polynomial with integer coefficients, the last digit repeats with a period dividing 120; I checked n = 1..120 and the digits are 1, 6, 6, 6 throughout. The entry itself does not draw this conclusion.
- Does the check match the printed statement? Yes, up to numbering. Lean counts the terms from 0 (first term a(0) = 1), while the entry has offset 1 (first term a(1) = 1). The Lean statement is that terms number 4k, 4k+1, 4k+2, 4k+3, counted from 0, end in 1, 6, 6, 6. The definition used is the binomial transform itself, checked against the 34 printed terms.


### A260619

[A260619](https://oeis.org/A260619): Arithmetic derivative of hyperfactorial(n).

> a(n) = A002109(n)*A190121(n) (conjectured).
>
> unattributed

**Proved.** Asked: is the arithmetic derivative of 1^1*2^2*...*n^n equal to that product times the sum of the arithmetic derivatives of 1, ..., n? Yes, for every n >= 0, by the product rule.

*Why.* Write x' for the arithmetic derivative and L(x) = x'/x for x >= 1. Dividing the product rule (xy)' = x'y + xy' by xy gives L(xy) = L(x) + L(y). So L turns products into sums, and L(k^k) = k·L(k) = k'.

For the hyperfactorial H = 1^1 · 2^2 · ... · n^n this gives L(H) = 1' + 2' + ... + n' = A190121(n). Multiply by H: a(n) = H' = H·A190121(n).

For n = 0 both sides are 0. Example n = 3: H = 108 and 108·(0+1+1) = 216 = a(3).

- Check: [`Settled/A260619.lean`](Settled/A260619.lean)
- Level: one-line
- Earlier work: Entry A260619, Maple program by Alois P. Heinz, Sep 18 2015, computes a(n) = n^n * (a(n-1) + h(n-1)*n*add(i[2]/i[1], i=ifactors(n)[2])) with h the hyperfactorial, that is a(n) = n^n*a(n-1) + h(n)*n'. Dividing by h(n) and summing gives a(n) = h(n)*(1' + ... + n'). The cross-referenced A068327 also states 'a(n) = n^n * A003415(n)' (Heinz, Jun 09 2015).
- Does the check match the printed statement? Yes. It also covers n = 0, where A190121 (offset 1) is read as the empty sum 0. The arithmetic derivative is defined by the formula n times the sum of e/p, and the file proves p' = 1 for primes and the product rule, which are the defining rules in A003415.


### A274536

[A274536](https://oeis.org/A274536): a(n) = 6 * sigma(n).

> Conjecture: a(n) = sigma(5*n) = A283118(n) iff n is not a multiple of 5.
>
> Omar E. Pol, Oct 02 2018

**Proved.** Omar Pol asked whether 6*sigma(n) = sigma(5n) holds exactly when 5 does not divide n. It does, but this is a standard consequence of sigma being multiplicative, and the statement for every prime was already answered in A272027 in 2019.

*Why.* Write n = 5^k * m with m not divisible by 5. Since sigma is multiplicative and sigma(5^(k+1)) = 1 + 5*sigma(5^k),

sigma(5n) = sigma(5^(k+1)) * sigma(m) = 5*sigma(n) + sigma(m).

So sigma(5n) = 6*sigma(n) exactly when sigma(m) = sigma(n) = sigma(5^k) * sigma(m), that is, when sigma(5^k) = 1, that is, when k = 0, that is, when n is not a multiple of 5.

(The same proof works for every prime p: sigma(p*n) = (p+1)*sigma(n) iff p does not divide n.)

- Check: [`Settled/A274536.lean`](Settled/A274536.lean)
- Level: one-line
- Earlier work: https://oeis.org/A272027, which this entry cites, states the claim for every prime (Omar E. Pol, Oct 02 2018): 'If p is prime then (p + 1)*sigma(n) = sigma(p*n) iff n is not a multiple of p', answered by Antti Karttunen, Nov 21 2019: 'The above claims easily follow from the fact that sigma is multiplicative function, thus if p does not divide n, then sigma(p*n) = sigma(p)*sigma(n).' The case p = 5 is this conjecture. Karttunen spells out only the 'if' direction. Jianing Song's proof in https://oeis.org/A239050 (Feb 03 2019) gives both directions for p = 3, and the same argument works for p = 5
- Does the check match the printed statement? Yes, for all n >= 1. A283118(n) is replaced by its definition sigma(5*n).


### A355007

[A355007](https://oeis.org/A355007): Triangle read by rows. T(n, k) = n^k * |Stirling1(n, k)|.

> Conjecture: T(n,k) = A056856(n,k)*n.
>
> R. J. Mathar, Mar 31 2023

**Proved.** Asked: is n^k times the unsigned Stirling number of the first kind equal to n times the A056856 entry in row n, column k? Yes, for all n, k >= 1; it follows at once from the product formula for the rows of A056856.

*Why.* For n >= 1 the unsigned Stirling numbers of the first kind are the coefficients of the rising factorial:

y(y+1)(y+2)...(y+n-1) = Sum_k |Stirling1(n,k)| y^k.

Replace y by n*y:

n*y * Product_{j=1..n-1} (j + n*y) = Sum_k |Stirling1(n,k)| n^k y^k = Sum_k T(n,k) y^k.

By the formula in A056856 the product on the left is Sum_{k=1..n} A056856(n,k) y^(k-1). So the coefficient of y^k on the left is n*A056856(n,k), and on the right it is T(n,k).

Check with row 4: 4*(6, 44, 96, 64) = (24, 176, 384, 256).

- Check: [`Settled/A355007.lean`](Settled/A355007.lean)
- Level: one-line
- Earlier work: Entry A056856, which the conjecture refers to: 'Formula for row n: Sum_{k = 0..n-1} T(n,k)*y^k = Product_{k = 1..n-1} (k + n*y)'. Entry A130534, name: coefficients of (x+1)(x+2)...(x+n), 'also the unsigned Stirling number |s(n+1, k+1)|'. Substituting x = n*y gives the claim at once.
- Does the check match the printed statement? Yes, with the index range made explicit: the Lean theorem is for n >= 1 and k >= 1, while the entry names no range. Row 0 and column 0 of A355007 have no counterpart in A056856, whose columns are counted from 1 here, as in the programs there. One formula line in A056856 counts k from 0; read that way the printed identity would be false (T(2,1) = 2, not 4), so counting from 1 is the only sensible reading.

