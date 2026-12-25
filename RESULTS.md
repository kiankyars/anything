# Conjectures settled one by one

68 conjectures printed in the OEIS: 61 proved, 7 disproved. Each has a proof checked by the Lean kernel (`Settled/`) or, for a counterexample too heavy for Lean, a short program (`refuted/`). Most of them are easy once looked at; the level is given for each one. "Nothing found" means that a short search found no earlier proof, not that none exists. No mathematician has reviewed this file.

| Sequence | Result | In one sentence |
|---|---|---|
| [A224928](#a224928) | proved | Triangular numbers are 0, 1, 3, 6, 10, 15, ... The powers 8, 32, 128, 512, ... (2 to an odd power above 1) are never a sum of two of them. |
| [A000178](#a000178) | proved | Take the functions x^x, x^(x+1), x^(x+2), ... and tabulate their values and successive derivatives at x = 1. The determinant of that square table is always the product of factorials 0!*1!*...*(n-1)!; a pattern seen in examples now holds for every size. |
| [A009003](#a009003) | proved | The longest sides of right triangles with whole-number sides (5, 10, 13, 15, ...) are exactly the numbers for which a certain signed sum over the divisors cancels to zero. Equivalently, they are the numbers for which a certain expression with the zeta function stays finite at s = 1. |
| [A026002](#a026002) | proved | Fill a square table whose border reads 1, 3, 7, 13, 21, ... and in which every other number is the sum of its left, upper-left and upper neighbours. The numbers on its diagonal, 1, 7, 41, 231, ..., are the Delannoy numbers two steps off the main diagonal of the Delannoy table. |
| [A058764](#a058764) | proved | Count the numbers from 1 to x that share a factor with x. To get exactly 2^n of them, the smallest possible x is 3*2^(n-1) for every n > 1 (12 for a count of 8, 24 for 16, and so on). |
| [A092028](#a092028) | proved | Look for the smallest m > 1 that divides n^m - 1. It is always a prime, namely the smallest prime factor of n - 1. |
| [A103528](#a103528) | proved | Two differently written sums over powers of two produce the same sequence: it can be read off from the differences of a second, simpler sum. The proof is bookkeeping, term by term. |
| [A133907](#a133907) | proved | Two different-looking tests for a prime p, one with a binomial coefficient and one with a sum of powers, are passed by exactly the same primes. So the smallest prime passing one test is also the smallest passing the other. |
| [A142591](#a142591) | proved | Take a composite number, add each divisor to its partner, and ask that the most balanced pair's sum divides all the other sums. Such a number is always a product of exactly two primes p and q, with p+q dividing pq+1. |
| [A164012](#a164012) | proved | Sort the whole numbers by their largest divisor that does not exceed their square root. The twelfth number that belongs to the divisor n is simply n(n+11) as soon as n is larger than 36 (in fact, as soon as n is larger than 25). |
| [A182336](#a182336) | proved | To reach a larger number that differs from n in exactly four binary digits, you never have to go more than about one eighth above n (once n is bigger than 96). |
| [A182614](#a182614) | proved | The sequence is n times the n-th power of the golden ratio, rounded up. That turns out to be n times the n-th Lucas number, plus 1 when n is odd, and this explains the guessed recurrence and generating function. |
| [A187916](#a187916) | proved | The sequence is the Catalan numbers with a small correction at even positions. A rule that computes each term from the four before it, guessed by computer, holds for every n. |
| [A188570](#a188570) | false | Raise 1 + sqrt 2 + sqrt 3 to the n-th power and keep the whole-number part that carries no root. The entry guessed that every prime divides infinitely many of these numbers; in fact 23 divides none of them. |
| [A203165](#a203165) | proved | Take the first n numbers of 3, 4, 1, 2, 3, 4, 1, 2, ... and add up all products that leave out exactly one of them. From the ninth value on, each result is 48 times the value four places back minus 576 times the value eight places back. |
| [A210196](#a210196) | proved | A number triangle made by a two-step recipe for polynomials has a simple formula: its first column is all 1s, and every other entry is twice the matching coefficient of (1+2x)^(n-1). |
| [A219431](#a219431) | proved | Overpartitions are ways of writing a number as a sum in which some parts may carry an extra mark. A sequence built from counting them for square numbers leaves remainder 2 on division by 4 at odd positions and 0 at even positions. |
| [A221130](#a221130) | proved | Some whole numbers can be written as a multiple of a power of two plus the exponent, with the multiplier smaller than that power. The first time n such numbers come in a row is exactly at 2^(2n-1) + n. |
| [A237930](#a237930) | proved | The numbers 3, 10, 31, 94, 283, ... (each is three times the previous one plus 1) never have a prime factor that leaves remainder 11, 13, 23, 61, 71 or 73 on division by 84. |
| [A266753](#a266753) | proved | The cellular automaton "Rule 163", started from one black cell, adds the two digits 1 0 to the end of its row at every step after the first. So the row, read as a binary number, is exactly (7*4^n - 4)/6, and all the guessed formulas in the entry are right. |
| [A266982](#a266982) | proved | The black-and-white pattern that the cellular automaton Rule 81 grows from one black cell can be read off from a simple sum. The n-th cell is black exactly when floor((n-2)/1) + floor((n-2)/2) + ... is odd. |
| [A267604](#a267604) | proved | In this simple black-and-white cell pattern, every row after the first has exactly one white cell, and it slides one step left each time. So the middle column is all black except for one cell, which gives an exact formula. |
| [A284005](#a284005) | proved | The terms are products that depend on the ones in the binary digits of n. A guessed formula that builds a term from other terms with binomial coefficients is always right, because it is the binomial theorem in disguise. |
| [A284364](#a284364) | proved | Start with 1 and keep replacing every 0 by 1 and every 1 by 101010. In the endless string this produces, the share of 1s settles at (sqrt(21)+1)/10, about 55.8 percent. |
| [A295520](#a295520) | proved | Take the smallest number that turns n into a prime when the two are combined bit by bit with XOR. For every odd n from 5 on, this number is exactly one less than for the even number just before n. |
| [A298865](#a298865) | proved | Take a number that is not a square. It can be written as a difference of two squares in exactly one way precisely when it is an odd prime or four times a prime. |
| [A302706](#a302706) | proved | Take whole numbers x <= y up to n and divide x^2+y^2 by x+y. The largest remainder you can get is close to 2n, about as big as it could possibly be, and it only happens when x and y are both close to n. |
| [A306562](#a306562) | proved | Add and subtract the numbers 1, 2, 3, ... in blocks of growing length with alternating signs. The turning points 3, -4, 14, -24, 46, ... follow one explicit cubic formula for ever. |
| [A329278](#a329278) | proved | Take the triangular numbers 0, 1, 3, 6, 10, ... and keep only the remainder after dividing by 2^n. Among the first 2^n of them, the list steps down exactly 2^(n-1)-1 times. |
| [A340991](#a340991) | proved | A number triangle built by repeatedly combining the list of primes with itself can also be produced row by row with a short rule. The rule has nothing to do with primes: it works for any list of numbers. |
| [A343311](#a343311) | proved | Which whole numbers n can be split into three different positive parts whose product is divisible by n? Exactly the composite numbers, apart from 4, 8, 9 and 25. |
| [A364919](#a364919) | proved | At each step this sequence takes the smallest unused number that can be built from an allowed set of primes. In the end it uses every positive whole number exactly once. |
| [A372420](#a372420) | proved | Look at the p-th term for an odd prime p. If p leaves remainder 1 on division by 4, the term is 5 more than a multiple of p; if p leaves remainder 3, it is 1 less than a multiple of p. |
| [A382074](#a382074) | false | Euler's phi(n) counts the numbers up to n that share no factor with n. For certain special primes p it was guessed that phi(2p) can never be split as phi(x) + phi(2p-x). It can for p = 3697, with x = 959. |
| [A389000](#a389000) | proved | For n = 5, 14, 23, 32, ... the smallest number whose digit sum and whose square's digit sum are both divisible by n is a 1 followed by nines: 19, 1999, 199999, ... |
| [A049473](#a049473) | proved | Take a(n), the integer nearest to n/sqrt(2). Cutting the series 1/1^3 + 1/2^3 + ... after a(n) terms always leaves a remainder below 1/n^2, while stopping one term earlier always leaves one above 1/n^2. Also, a(n) only ever grows by 0 or 1 per step: by 0 exactly when n is a term floor((j+1/2)*(2+sqrt(2))) of A001954, and by 1 exactly when n is a term floor((j+1/2)*sqrt(2)) of A001953. |
| [A084199](#a084199) | false | The conjecture says every prime turns up as a value. The prime 5 never does, because whenever 5 would qualify, 2 qualifies as well and is smaller. |
| [A163617](#a163617) | proved |  |
| [A173644](#a173644) | proved | Let a(n) be the smallest positive m for which n^2 + 7m is a perfect square. It is now proved that a(n) = 2a(n-7) - a(n-14) for every n >= 15, which is the full range the entry (starting at n = 1) allows. The reason is that the smallest step d from n to the next suitable square root depends only on n mod 7, and 7*a(n) = d(2n+d). |
| [A196020](#a196020) | proved | Every entry of this triangle (odd numbers interleaved with zeros) equals N(n)^2 - N(n-1)^2, where N(n) counts the partitions of all numbers up to n into exactly k consecutive parts. This is proved for all n >= 1 and k >= 1. |
| [A203299](#a203299) | proved |  |
| [A211516](#a211516) | proved | The number of triples (w,x,y) with entries in 1..n and w^2 = x+y is given for every n >= 0 by the conjectured closed formula in the integer square roots of n and 2n. |
| [A213859](#a213859) | proved | 2^n is divisible by n+2 exactly when n = 2^(x+2) - 2 for some x >= 0. This settles only number 1 of the four separate conjectures in the entry; numbers 2 to 4 are untouched. |
| [A226838](#a226838) | proved |  |
| [A233656](#a233656) | proved | For the sequence a(n) = 3*a(n-1) - 2*(n-1), a(0) = 1, the last digits repeat for ever with the listed block of 20 digits, and each of 1, 3, 5, 7, 9 occurs four times in that block. |
| [A254074](#a254074) | proved |  |
| [A292273](#a292273) | proved |  |
| [A321770](#a321770) | proved |  |
| [A324017](#a324017) | false | The claim was that a power tower of height m with base 2n-1 already has the same last m+1 base-2n digits as the tower one storey higher. This is false already for m = 2, n = 3: 5^5 = 3125 leaves remainder 101 modulo 6^3 = 216, but 5^(5^5) leaves 29, which is also the value A(3,3) printed in the entry's own table. |
| [A339147](#a339147) | false | The recursion can run into a prime value just before a prime index, and then the next term drops to 2. The first time this happens for a prime p >= 19 is p = 1367. |
| [A352425](#a352425) | proved |  |
| [A363798](#a363798) | false |  |
| [A376360](#a376360) | false | The gap 12, which was believed not to occur, does occur just beyond the range that was checked. Even larger gaps follow, without any bound. |
| [A384350](#a384350) | proved |  |
| [A391620](#a391620) | proved | A partition of n, written in decreasing order, is the list of neighbour sums (c1+c2, c2+c3, ...) of some composition with all parts at least 2 exactly when all its parts are at least 4. So the partitions counted by the sequence are precisely those with least part below 4. |
| [A394343](#a394343) | proved |  |
| [A025060](#a025060) | proved | Take three different non-zero whole numbers, multiply them in pairs and add the three products. If negative numbers are allowed, every whole number can be made this way, and there is a simple recipe for it. |
| [A044279](#a044279) | proved | Take the numbers whose base 9 writing contains the digits 3,1 next to each other while the number just before does not. Adding up their ordinary decimal digits always gives a multiple of 9, or one more than a multiple of 9. |
| [A114213](#a114213) | proved | A certain triangle of zeros and ones can be read as an infinite matrix and inverted. In the inverse the first row adds up to 1 and every other row adds up to 0. |
| [A131418](#a131418) | proved | Add to a number the sum of its digits. If the digit sum does not change (315 + 9 = 324, both have digit sum 9), the number was a multiple of 9. This is the old rule of casting out nines. |
| [A133212](#a133212) | proved | From its second term on, this sequence is exactly twice what you get by adding every fourth number along a row of Pascal's triangle. |
| [A143132](#a143132) | proved | The last digits of this sequence repeat 1, 6, 6, 6 forever. |
| [A260619](#a260619) | proved | The arithmetic derivative gives every prime the derivative 1 and obeys the product rule of calculus. The derivative of 1^1 · 2^2 · ... · n^n is that number times the sum of the derivatives of 1, 2, ..., n. |
| [A274536](#a274536) | proved | Multiplying n by 5 multiplies the sum of its divisors by 6 exactly when n was not already a multiple of 5. |
| [A276646](#a276646) | proved | Write each whole number behind a decimal point: 0.1, 0.2, ..., 0.9, 0.10, 0.11, and so on. The average of the first n of these is always below 0.55, and it gets as close to 0.55 as you like. |
| [A337949](#a337949) | proved | From the term a(1) on, the remainders of the terms on division by 3 repeat the pattern 0, 1, 0, 2. |
| [A355007](#a355007) | proved | Two number triangles in the encyclopedia are the same up to a factor: row n of one is n times row n of the other. It shows at once when y is replaced by n*y in the standard product formula for the Stirling numbers. |
| [A390088](#a390088) | proved | Every whole number except 0, 1, 4, 6 and 9 can be written in some number base using only prime digits. From 10 on, the digits 22 or 23 always work. |

### A224928

[A224928](https://oeis.org/A224928): Numbers of pairs {x, y} such that x <= y and triangular(x) + triangular(y) = 2^n.

> Conjectures: 1. a(n) = 0 for odd n > 1.
>
> Alex Ratushnyak, May 08 2013 (author of the entry; the comment itself is unsigned)

**Proved.** Triangular numbers are 0, 1, 3, 6, 10, 15, ... The powers 8, 32, 128, 512, ... (2 to an odd power above 1) are never a sum of two of them.

- Check: [`Settled/A224928.lean`](Settled/A224928.lean)
- Level: moderate
- Follows from a known theorem: Curtis's theorem is exactly what is needed: "Curtis showed that 2^n+1 is the sum of two squares if and only if n is even or n=3", quoted in G. Dresden, K. Hess, S. Islam, J. Rouse, A. Schmitt, E. Stamm, T. Warren, P. Yue, 'When is a^n+1 the sum of two squares?', Involve 12 (2019) no. 4, https://arxiv.org/abs/1609.04391 (sentence checked in the arXiv text). Original: Keenan Curtis, 'Sums of two squ
- Difference from the printed text: Only the first of the entry's two conjectures. For that one, yes: a(n) is the number of pairs x <= y of nonnegative integers with T(x)+T(y) = 2^n, and the claim is for all odd n > 1. The second conjecture ("a(n) is even for even n > 14") is not treated; it would imply that there is no Fermat prime above 65537, so it is out of reach. The file's header says this.


### A000178

[A000178](https://oeis.org/A000178): Superfactorials: product of first n factorials.

> Empirical: a(n-1) is the determinant of order n in which the (i,j)-th entry is the (j-1)-th derivative of x^(x+i-1) evaluated at x=1.
>
> John M. Campbell, Dec 13 2016

**Proved.** Take the functions x^x, x^(x+1), x^(x+2), ... and tabulate their values and successive derivatives at x = 1. The determinant of that square table is always the product of factorials 0!*1!*...*(n-1)!; a pattern seen in examples now holds for every size.

- Check: [`Settled/A000178.lean`](Settled/A000178.lean)
- Level: easy
- Follows from a known theorem: It is the classical Wronskian product rule W(f*g_1,...,f*g_n) = f^n * W(g_1,...,g_n) with f = x^x, f(1) = 1. The rest is already a formula in the entry: 'a(n) = Wronskian(1, x, x^2, ..., x^n). - Mohammed Yaseen, Aug 01 2023'. The search showed the product rule stated in, e.g., 'Critical points of master functions and flag varieties' (https://arxiv.org/pdf/math/0209017, Lemma 9.2) and 'Wronskian/Ca
- Difference from the printed text: Yes for this conjecture: order n >= 1, indices run from 0 in Lean and are shifted, ordinary real derivatives at x = 1. Difference in scope: the entry has a second empirical statement by the same author (Dec 27 2016, about f(x)/((1-x)^(i-1)) at x = 0) which the Lean file does not cover.


### A009003

[A009003](https://oeis.org/A009003): Hypotenuse numbers (squares are sums of 2 nonzero squares).

> Conjecture: Numbers m such that the limit: Limit_{s->1} zeta(s)*Sum_{k=1..m} [k|m]*A008683(k)*(i^k)/(k^(s - 1)) exists, which is equivalent to numbers m such that abs(Sum_{k=1..m} [k|m]*A008683(k)*(i^k)) = 0.
>
> Mats Granvik, Jul 06 2024

**Proved.** The longest sides of right triangles with whole-number sides (5, 10, 13, 15, ...) are exactly the numbers for which a certain signed sum over the divisors cancels to zero. Equivalently, they are the numbers for which a certain expression with the zeta function stays finite at s = 1.

*Why.* Let S(m) = Sum_{d|m} mu(d) i^d and D(s) = Sum_{d|m} mu(d) i^d d^(1-s).
1. Near s=1, zeta(s) = 1/(s-1) + analytic, and D(1) = S(m). If S(m)=0, then zeta(s)D(s) -> D'(1); otherwise it is unbounded. So the limit exists iff S(m)=0.
2. If a prime p=4j+1 divides m, pair each squarefree divisor d of m that is prime to p with pd: i^(pd) = i^d and mu(pd) = -mu(d), so S(m)=0.
3. If no such p divides m: chi(d) = Im(i^d), which is 1, -1, 0 for d = 1 mod 4, 3 mod 4, even, is multiplicative. So Im S(m) = Product_{p|m} (1-chi(p)), all factors 1 or 2 (for m = 1 the product is 1), and S(m) is not 0.
4. Classical: m is a hypotenuse number iff a prime p=4j+1 divides it. If m = pc with such a p, then p = u^2+v^2 (Fermat's two-square theorem). Here u and v are positive and different, because an odd prime is neither a square nor twice a square. So m^2 = (c(u^2-v^2))^2 + (2cuv)^2 is a sum of two nonzero squares. Conversely, let m^2 = a^2+b^2 and suppose only primes 2 and 4j+3 divide m. Each prime q dividing m divides both a and b (q = 2: squares are 0 or 1 mod 4; q = 4j+3: -1 is not a square mod q). Cancel q and repeat until 1 = a^2+b^2: then a or b is 0. So m is not a hypotenuse number.

- Check: [`Settled/A009003.lean`](Settled/A009003.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes for this conjecture, for all m >= 1, and both halves are proved (the limit exists; the absolute value of the sum is 0). Readings chosen: 'exists' means a finite limit, with s -> 1 through complex numbers different from 1. The entry does not say real or complex, and the argument is the same for real s. Membership is defined by the title of the entry (m^2 = a^2 + b^2 with a, b > 0). Not covered: the other conjecture in the same entry, by Patrick A. Thomas (Mar 01 2020), on n-adic solutions of 


### A026002

[A026002](https://oeis.org/A026002): a(n) = T(n,n+2), where T = Delannoy triangle (A008288).

> Conjecture: define an infinite array to have m(n,1) = m(1,n) = n*(n-1)+1 in the first row and column, and m(i,j) = m(i,j-1) + m(i-1,j-1) + m(i-1,j); then m(n,n) = a(n).
>
> J. M. Bergot, Apr 24 2013

**Proved.** Fill a square table whose border reads 1, 3, 7, 13, 21, ... and in which every other number is the sum of its left, upper-left and upper neighbours. The numbers on its diagonal, 1, 7, 41, 231, ..., are the Delannoy numbers two steps off the main diagonal of the Delannoy table.

- Check: [`Settled/A026002.lean`](Settled/A026002.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: yes. The Lean file numbers rows and columns of the Delannoy array from 1, as the entry does (offset 1, first term T(1,3) = 1), and checks the first nine terms. It shows that its array m has the prescribed border and recurrence, then proves m(n,n) = a(n) for all n >= 1.


### A058764

[A058764](https://oeis.org/A058764): Smallest number x such that cototient(x) = 2^n.

> a(n) = (if n>1 then 3 else 4)*2^(n-1) = A007283(n-1) for n>1. (Conjectured.)
>
> M. F. Hasler, Nov 10 2016

**Proved.** Count the numbers from 1 to x that share a factor with x. To get exactly 2^n of them, the smallest possible x is 3*2^(n-1) for every n > 1 (12 for a count of 8, 24 for 16, and so on).

- Check: [`Settled/A058764.lean`](Settled/A058764.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. The Lean theorem covers all n >= 0 and both branches (at n = 0 the factor 2^(n-1) = 1/2 is read in the rationals), and separately a(n) = 3*2^(n-1) for n > 1. The minimum is taken over all natural numbers including 0, which changes nothing because 0 has cototient 0.


### A092028

[A092028](https://oeis.org/A092028): a(n) is the smallest m > 1 such that m divides n^m-1.

> Each prime factor of n-1 is a solution of the equation n^x-1 == 0 (mod x), so a(n) is not greater than the smallest prime factor of n-1. Conjecture 1: All terms of this sequence are primes. Conjecture 2: a(n) is the smallest prime factor of n-1 or for n>2, A092028(n) = A020639(n-1).
>
> Farideh Firoozbakht, Mar 26 2004 (author of the entry; the comment itself is unsigned)

**Proved.** Look for the smallest m > 1 that divides n^m - 1. It is always a prime, namely the smallest prime factor of n - 1.

*Why.* Let n >= 3 and let q be the smallest prime factor of n-1.
q is admissible: n = 1 mod q, so n^q = 1 mod q.
Nothing smaller is: let m > 1 divide n^m - 1 and let p be the smallest prime factor of m. Then n^m = 1 mod p, so n is prime to p; let d be the order of n modulo p. d divides m, and d divides p-1 (Fermat). If d > 1, a prime factor of d would divide m and be at most p-1, against the choice of p. So d = 1, i.e. p divides n-1. Hence m >= p >= q.
So a(n) = q. That is Conjecture 2, and it contains Conjecture 1.

- Check: [`Settled/A092028.lean`](Settled/A092028.lean)
- Level: easy
- Follows from a known theorem: Theorem 1 of Chris Smyth, 'The divisibility of a^n - b^n by powers of n', arXiv:0909.2598 (14 Sep 2009), https://arxiv.org/abs/0909.2598. For gcd(a,b) = 1 it says that if n divides a^n - b^n, the smallest prime factor of n divides a - b. With b = 1 this is the key step here (I read the theorem in the paper). The same argument is the standard solution of Putnam 1972 A5, 'n does not divide 2^n - 1',
- Difference from the printed text: Yes. Both conjectures, for every n >= 3, which is the entry's offset. a(n) is defined as the least element (infimum) of the set of admissible m, exactly as in the title.


### A103528

[A103528](https://oeis.org/A103528): a(n) = Sum_{k = 1..n-1 such that n == k (mod 2^k)} 2^(k-1).

> Conjecture: a(n) = (b(n) - b(n-1) - 1)/2 for n > 1 where b(n) = Sum_{k=0..A000523(n)} c(n-k, k) and c(n, m) = n - (n mod 2^m) with a(1) = 0.
>
> Mikhail Kurkov, Jun 01 2022

**Proved.** Two differently written sums over powers of two produce the same sequence: it can be read off from the differences of a second, simpler sum. The proof is bookkeeping, term by term.

- Check: [`Settled/A103528.lean`](Settled/A103528.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. The Lean statement is a(1) = 0 together with the identity for every n > 1, written in rational numbers so nothing is truncated. b and c use natural-number subtraction, but n-k ≥ 1 for all k ≤ floor(log2 n), so it is never cut off.


### A133907

[A133907](https://oeis.org/A133907): Least prime number p such that binomial(n+p, p) mod p = 1.

> Conjecture: a(n) is the smallest prime p such that Sum_{k=1..n} k^(p-1) == n (mod p). Thus a(n) >= A317358(n).
>
> Thomas Ordowski, Jul 29 2018

**Proved.** Two different-looking tests for a prime p, one with a binomial coefficient and one with a sum of powers, are passed by exactly the same primes. So the smallest prime passing one test is also the smallest passing the other.

- Check: [`Settled/A133907.lean`](Settled/A133907.lean)
- Level: easy
- Follows from a known theorem: Half of it is already in the entry: the second comment says a(n) is the least prime p such that p divides floor(n/p) or p > n (this is Lucas' theorem), and Robert Israel's 2017 program uses it. The other half is Fermat's little theorem. The entry does not put the two together. A317358 also states the inequality a(n) <= A133907(n) as a plain remark. No web search was made.
- Difference from the printed text: The first sentence is proved exactly, for all n >= 0 (the entry starts at n = 1). The second sentence, 'Thus a(n) >= A317358(n)', is not in the Lean theorem. It follows immediately from the definition of A317358, as shown in the proof above.


### A142591

[A142591](https://oeis.org/A142591): Composite terms in A143578.

> Conjecture: This consists exactly of the semiprimes p*q for which p + q divides p*q + 1.
>
> Mohamed Bouhamida, Aug 17 2009 (comment edited by N. J. A. Sloane, Sep 01 2019)

**Proved.** Take a composite number, add each divisor to its partner, and ask that the most balanced pair's sum divides all the other sums. Such a number is always a product of exactly two primes p and q, with p+q dividing pq+1.

- Check: [`Settled/A142591.lean`](Settled/A142591.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. The definition is copied from A143578 (j the largest divisor with j*j <= n; j+n/j divides k+n/k for every divisor k), composite means > 1 and not prime, and the statement is an if-and-only-if for every n. p = q is not excluded in the Lean statement, as in the entry, but it never satisfies the condition.


### A164012

[A164012](https://oeis.org/A164012): Zero together with row 12 of the array in A163280.

> Conjecture: a(n) = A119412(n), n > 36.
>
> R. J. Mathar, Jul 31 2010

**Proved.** Sort the whole numbers by their largest divisor that does not exceed their square root. The twelfth number that belongs to the divisor n is simply n(n+11) as soon as n is larger than 36 (in fact, as soon as n is larger than 25).

- Check: [`Settled/A164012.lean`](Settled/A164012.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: yes. The range n > 36 is the entry's, A119412(n) is written out as n(n+11), and the array is built from the description in A163280 (column n = numbers whose largest divisor at most the square root is n; row 12 = the twelfth of them). The first 17 terms are compared with the data.


### A182336

[A182336](https://oeis.org/A182336): a(n) is the least m>=n, such that the Hamming distance D(n,m)=4.

> Conjecture: for n > 96, n + 1 <= a(n) <= 9n/8 + 1.
>
> Charles R Greathouse IV, Apr 25 2012

**Proved.** To reach a larger number that differs from n in exactly four binary digits, you never have to go more than about one eighth above n (once n is bigger than 96).

- Check: [`Settled/A182336.lean`](Settled/A182336.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. a(n) is defined as the least m >= n whose binary digits differ from those of n in exactly 4 places, and the bound is stated with the exact fraction 9n/8, for all n > 96. The Lean proof splits the cases differently (a machine check of the last six digits and of n = 97..111). The proof given here needs no machine check; I also tested its construction for every n up to 20000.


### A182614

[A182614](https://oeis.org/A182614): Least k such that floor(k/r^n)=n, where r = golden ratio = (1+sqrt(5))/2.

> a(n) = 2*a(n-1) + 2*a(n-2) - 4*a(n-3) - 2*a(n-4) + 2*a(n-5) + a(n-6) for n > 6. G.f.: x*(-2*x^4 + 2*x^3 + 3*x^2 - 2*x - 2)/((x - 1)*(x + 1)*(x^2 + x - 1)^2).
>
> Chai Wah Wu, Jan 12 2023

**Proved.** The sequence is n times the n-th power of the golden ratio, rounded up. That turns out to be n times the n-th Lucas number, plus 1 when n is odd, and this explains the guessed recurrence and generating function.

- Check: [`Settled/A182614.lean`](Settled/A182614.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes: the recurrence for all n > 6 and the generating function (offset 1, constant term 0). The generating function is stated multiplied out (series times denominator = numerator), which is equivalent because the denominator has constant term -1.


### A187916

[A187916](https://oeis.org/A187916): a(n) = C(n) if n is odd, else C(n) - C(n/2); C(n) are Catalan numbers.

> Conjecture: -(n-2)*(n+2)*(n+1)*a(n) +8*(n+1)*(n^2-3*n+1)*a(n-1) +4*(-3*n^3+18*n^2-22*n+2)*a(n-2) -32*(n-2)*(n^2-3*n+1)*a(n-3) +16*(2*n-7)*(n-3)*(2*n-3)*a(n-4)=0.
>
> R. J. Mathar, Jul 21 2015

**Proved.** The sequence is the Catalan numbers with a small correction at even positions. A rule that computes each term from the four before it, guessed by computer, holds for every n.

- Check: [`Settled/A187916.lean`](Settled/A187916.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, for n >= 5. The entry gives no range; its offset is 1, so n >= 5 is exactly the range in which all five terms exist. With a(0) = C(0)-C(0) = 0 the relation also holds at n = 4 (checked by hand), which the Lean statement does not include. The five polynomial coefficients match the entry term by term.


### A188570

[A188570](https://oeis.org/A188570): a(n) = coefficient of the term that is independent of sqrt(2) and sqrt(3) in the expansion of (1 + sqrt(2) + sqrt(3))^n.

> Conjecture: every prime divides a(n) for infinitely many n, and if K(p) = (k(1), k(2),...) is the maximal subsequence of indices n such that p divides a(n), then the difference sequence of K(p) is eventually periodic; indeed, K(p) is purely periodic for the first 6 primes, with respective period lengths 1,5,5,3,3,5 and these periods: p = 2: (4) | p = 3: (8, 1, 4, 3, 8) | p = 5: (9, 10, 1, 20, 20) | p = 7: (9, 9, 18) | p = 11: (10, 11, 43) | p = 13: (7, 21, 21, 7, 28)
>
> Clark Kimberling, Oct 23 2024

**False.** Raise 1 + sqrt 2 + sqrt 3 to the n-th power and keep the whole-number part that carries no root. The entry guessed that every prime divides infinitely many of these numbers; in fact 23 divides none of them.

*Why.* Counterexample: p = 23 divides no a(n).
Averaging over the four sign choices removes the terms with sqrt 2, sqrt 3, sqrt 6, so 4a(n) is the sum of (1 ± sqrt 2 ± sqrt 3)^n over all signs.
Mod 23, 5^2 = 2 and 7^2 = 3, so sqrt 2 -> 5, sqrt 3 -> 7 is a ring map from Z[sqrt 2, sqrt 3] to the field with 23 elements. The bases 1+5+7, 1-5+7, 1-5-7, 1+5-7 become 13, 3, 12, -1. Hence 4a(n) = T(n) + (-1)^n mod 23 with T(n) = 3^n + 12^n + 13^n.
3 = 7^2, 12 = 9^2, 13 = 6^2 mod 23, so their 11th powers are 1 (Fermat) and T has period 11. For n = 0..10, T(n) mod 23 is
3, 5, 0, 19, 20, 12, 8, 4, 16, 2, 3.
Neither 1 nor 22 occurs, so 4a(n) is never 0 mod 23.

- Check: [`Settled/A188570.lean`](Settled/A188570.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: The file refutes only the first clause, 'every prime divides a(n) for infinitely many n', by proving more: 23 divides no term at all. It does not address the second clause (eventually periodic differences). That clause is true for any prime dividing infinitely many terms, since a linear recurrence modulo p is eventually periodic. It also does not address the printed table of periods, which is mislabelled (see notes). a(n) is defined by a coordinate recursion, and the file proves that this is the


### A203165

[A203165](https://oeis.org/A203165): (n-1)-st elementary symmetric function of the first n terms of the periodic sequence (3,4,1,2,3,4,1,2,...).

> Conjecture: G.f. x*(1+7*x+19*x^2+50*x^3+126*x^4+432*x^5+144*x^6) / (-1+24*x^4)^2 with a(n) = 48*a(n-4)-576*a(n-8).
>
> R. J. Mathar, Jul 02 2013

**Proved.** Take the first n numbers of 3, 4, 1, 2, 3, 4, 1, 2, ... and add up all products that leave out exactly one of them. From the ninth value on, each result is 48 times the value four places back minus 576 times the value eight places back.

- Check: [`Settled/A203165.lean`](Settled/A203165.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: yes. The quotient is written multiplied out, G(x) times (-1+24x^4)^2 = numerator, which is equivalent because the denominator has constant term 1. The entry gives no range for the recurrence; Lean proves it for all n >= 9, the first n for which a(n-8) exists.


### A210196

[A210196](https://oeis.org/A210196): Triangle of coefficients of polynomials v(n,x) jointly generated with A210195; see the Formula section.

> Conjecture: T(n,0) = 1 and T(n,k) = 2^(k+1)*binomial(n-1,k) if k>0.
>
> Knud Werner, Jan 10 2022

**Proved.** A number triangle made by a two-step recipe for polynomials has a simple formula: its first column is all 1s, and every other entry is twice the matching coefficient of (1+2x)^(n-1).

*Why.* Write u_n, v_n for the polynomials. Claim: v_n + 1 = 2(1+2x)^(n-1).

- n = 1: v_1 + 1 = 2.
- n = 2: v_2 = 2x + 2x + 1, so v_2 + 1 = 2(1+2x).
- n >= 3: the rule for v_(n-1) says 2x(u_(n-2) + v_(n-2)) = v_(n-1) - 1. Since u_(n-1) = u_(n-2) + v_(n-2) + 1, we get 2x*u_(n-1) = v_(n-1) - 1 + 2x. Therefore v_n = 2x*u_(n-1) + 2x*v_(n-1) + 1 = (1+2x)*v_(n-1) + 2x, which is the same as v_n + 1 = (1+2x)(v_(n-1) + 1).

So v_n = 2(1+2x)^(n-1) - 1. By the binomial theorem the coefficient of x^k in 2(1+2x)^(n-1) is 2^(k+1)*binomial(n-1,k). Subtracting 1 changes only the constant term, which becomes 2 - 1 = 1.

- Check: [`Settled/A210196.lean`](Settled/A210196.lean)
- Level: easy
- Follows from a known theorem: Not a theorem with a name, but the closest category. The entry points to A208510, whose general discussion (Clark Kimberling) gives for every such pair v(n,x) = (a+e)*v(n-1,x) + (b*d-a*e)*v(n-2,x) + c*d - a*f + f. With a = b = c = f = 1 and d = e = 2x this is v(n) = (1+2x)*v(n-1) + 2x, and the binomial theorem finishes. No proof or remark in the entry itself. A134347 carries a sibling conjecture b
- Difference from the printed text: Yes. T(n,k) is defined as the coefficient of x^k in v(n,x) with the recurrence and starting values of the formula section, for all rows n >= 1. The Lean statement covers all k > 0, also k >= n, where both sides are 0 (outside the printed triangle).


### A219431

[A219431](https://oeis.org/A219431): Logarithmic derivative of the g.f. of the overpartitions of n^2 (A219430).

> Conjecture: a(2*n+1) == 2 (mod 4), a(2*n) == 0 (mod 4).
>
> unsigned comment in the entry by Paul D. Hanna, Nov 19 2012

**Proved.** Overpartitions are ways of writing a number as a sum in which some parts may carry an extra mark. A sequence built from counting them for square numbers leaves remainder 2 on division by 4 at odd positions and 0 at even positions.

- Check: [`Settled/A219431.lean`](Settled/A219431.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. a(n) is the coefficient of x^(n-1) in G'/G, where G is the generating function of A219430 built from genuine overpartitions. One harmless addition: the even case is stated for n >= 1, because the entry starts at offset 1 and has no a(0).


### A221130

[A221130](https://oeis.org/A221130): a(n) = 2^(2*n - 1) + n.

> Conjecture: a(n) = the smallest numbers w such that numbers w, w+1, ..., w+k-1 for k=1..n are numbers of form h*2^m + m, where 1 <= h < 2^m, m = natural number (see A221129).
>
> Jaroslav Krizek, Jan 02 2013 (author of the entry; the comment itself is unsigned)

**Proved.** Some whole numbers can be written as a multiple of a power of two plus the exponent, with the multiplier smaller than that power. The first time n such numbers come in a row is exactly at 2^(2n-1) + n.

- Check: [`Settled/A221130.lean`](Settled/A221130.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, for every n >= 1. The loose wording 'w, w+1, ..., w+k-1 for k=1..n' is read as: all of w, ..., w+n-1 have the form. This is the only sensible reading and matches the entry's example. 'Natural number' is taken as m >= 1; allowing m = 0 changes nothing, since 1 <= h < 2^0 is impossible.


### A237930

[A237930](https://oeis.org/A237930): a(n) = 3^(n+1) + (3^n-1)/2.

> Conjecture: This sequence contains no prime factors p == {11, 13, 23, 61 71, 73} (mod 84).
>
> Klaus Purath, Apr 13 2020

**Proved.** The numbers 3, 10, 31, 94, 283, ... (each is three times the previous one plus 1) never have a prime factor that leaves remainder 11, 13, 23, 61, 71 or 73 on division by 84.

*Why.* a(n) = (7*3^n - 1)/2, so 7*3^n = 2a(n) + 1. Let a prime p in one of the six classes divide a(n). Then 7*3^n = 1 mod p, so 7*3^n is a nonzero square mod p.
Quadratic reciprocity: 3 is a square mod p iff p = ±1 mod 12; 7 is a square mod p iff p = ±1, ±3, ±9 mod 28.
The classes 11, 13, 23, 61, 71, 73 mod 84 are 11, 1, 11, 1, 11, 1 mod 12, so 3 is a square. Mod 28 they are 11, 13, 23, 5, 15, 17, that is ±5, ±11, ±13, so 7 is not a square.
Then 7*3^n is (non-square)*(square)^n, a non-square: contradiction.

- Check: [`Settled/A237930.lean`](Settled/A237930.lean)
- Level: easy
- Follows from a known theorem: It is quadratic reciprocity for 3 and 7 applied to 7*3^n = 2a(n) + 1. The formula a(n) = (7*3^n - 1)/2 is already in the entry (Eric W. Weisstein, Mar 13 2018), but nobody there draws the consequence. The six listed classes are exactly those where 3 is a square and 7 is not. No web search was made for this easy result.
- Difference from the printed text: Yes, for all n >= 0 and all primes p. The missing comma in '61 71' is read as 61, 71. The file proves slightly more: no divisor of a term, prime or not, lies in these six classes.


### A266753

[A266753](https://oeis.org/A266753): Decimal representation of the n-th iteration of the "Rule 163" elementary cellular automaton starting with a single ON (black) cell.

> Conjectures from Colin Barker, Jan 20 2016 and Apr 20 2019: a(n) = 5*a(n-1)-4*a(n-2) for n>2. G.f.: (1-x+2*x^2) / ((1-x)*(1-4*x)). | Empirical a(n) = (7*4^n - 4)/6 for n>1. | a(n) = 4*a(n-1) + 2, n>1, conjectured. | a(n) = 2*A020988(n) - A020988(n-1) = A020988(n) + 2^(2n-1) for n > 0, conjectured. | a(n) = A072197(n-1) + A002450(n), n > 0, conjectured.
>
> Colin Barker, Jan 20 2016, Nov 25 2016 and Apr 20 2019; Yosu Yurramendi, Jan 22 2017, Jan 24 2017 and Mar 03 2017

**Proved.** The cellular automaton "Rule 163", started from one black cell, adds the two digits 1 0 to the end of its row at every step after the first. So the row, read as a binary number, is exactly (7*4^n - 4)/6, and all the guessed formulas in the entry are right.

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
- Difference from the printed text: Yes, all six formula lines, each with the printed range (n > 2, n > 1 or n > 0). Differences of form only: the g.f. is stated multiplied out, (sum of a(n)x^n)*(1-x)*(1-4x) = 1-x+2x^2, and A020988, A072197, A002450 are defined inside the file by the formulas of their own entries. The automaton runs on the infinite line and a(n) reads cells -n..n from the left, as in the entry's program. The file's header drops the bracketed remark "n range correction" from its quotation.


### A266982

[A266982](https://oeis.org/A266982): Triangle read by rows giving successive states of cellular automaton generated by "Rule 81" initiated with a single ON (black) cell.

> Conjecture: a(0)=1; for n>0, a(n) = ( Sum_{i=1..n-2} floor((n-2)/i) ) mod 2.
>
> Wesley Ivan Hurt, Mar 22 2016

**Proved.** The black-and-white pattern that the cellular automaton Rule 81 grows from one black cell can be read off from a simple sum. The n-th cell is black exactly when floor((n-2)/1) + floor((n-2)/2) + ... is odd.

- Check: [`Settled/A266982.lean`](Settled/A266982.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. The automaton runs on the whole integer line from rule number 81, row k is read at cells -k..k, and the formula is proved for a(0) = 1 and all n > 0. For n = 1 the entry's sum runs from 1 to -1 and Lean's from 1 to 0; both are empty. The entry's side remark that Rule 113 gives the same triangle is not part of the conjecture and is not covered.


### A267604

[A267604](https://oeis.org/A267604): Decimal representation of the middle column of the "Rule 175" elementary cellular automaton starting with a single ON (black) cell.

> a(n) = A086224(n-2), for n > 1. a(n) = ceiling((7/4)*2^n - 1).
>
> Altug Alkan, Jan 18 2016

**Proved.** In this simple black-and-white cell pattern, every row after the first has exactly one white cell, and it slides one step left each time. So the middle column is all black except for one cell, which gives an exact formula.

- Check: [`Settled/A267604.lean`](Settled/A267604.lean)
- Level: easy
- Earlier proof: not searched
- Difference from the printed text: The Lean theorem says exactly what Altug Alkan's two formulas say. The entry prints two more conjectured formulas, by Colin Barker (Jan 18 2016 and Apr 20 2019): a(n) = 3*a(n-1)-2*a(n-2) for n>3, and the g.f. (1-x^2+x^3)/((1-x)*(1-2*x)). They are not in the Lean file. Both follow at once from the formula, so all four are settled, but only two are formally proved. The automaton is modelled on an infinite line with white background, as in the entry's program.


### A284005

[A284005](https://oeis.org/A284005): a(0) = 1, and for n > 1, a(n) = (1 + A000120(n))*a(floor(n/2)); also a(n) = A000005(A283477(n)).

> Conjecture: a(2^m*(2n+1)) = Sum_{k=0..m+1} binomial(m+1, k)*a(2^k*n) for m >= 0, n >= 0 with a(0) = 1.
>
> Mikhail Kurkov, Apr 24 2023

**Proved.** The terms are products that depend on the ones in the binary digits of n. A guessed formula that builds a term from other terms with binomial coefficients is always right, because it is the binomial theorem in disguise.

*Why.* Let w be the number of ones in the binary expansion of n. The rule a(N) = (1 + ones(N)) a(floor(N/2)) gives a(2n) = (1+w) a(n) and a(2n+1) = (2+w) a(n), also for n = 0 (w = 0, a(0) = 1, a(1) = 2).
Appending zeros does not change the number of ones, so a(2^k n) = (1+w)^k a(n).
2n+1 has w+1 ones, so the left side is a(2^m (2n+1)) = (2+w)^m a(2n+1) = (2+w)^(m+1) a(n).
The right side is a(n) * Sum_{k=0..m+1} binomial(m+1,k) (1+w)^k = a(n) (1 + (1+w))^(m+1) by the binomial theorem. The two sides agree.

- Check: [`Settled/A284005.lean`](Settled/A284005.lean)
- Level: easy
- Earlier proof: not searched
- Difference from the printed text: Yes, for all m, n >= 0. It covers only this one of the entry's three conjectures; Kurkov's conjectures of Nov 10 2019 and Mar 10 2023 are not covered. The title says 'for n > 1, a(n) = (1 + A000120(n))*a(floor(n/2))'. Lean applies the rule from n = 1 on, which the printed value a(1) = 2 requires. The second description in the title, A000005(A283477(n)), is not used.


### A284364

[A284364](https://oeis.org/A284364): Fixed point of the morphism 0->1, 1->101010.

> Conjecture: The asymptotic mean of this sequence is lim_{m->oo} (1/m) * Sum_{k=1..m} a(k) = (sqrt(21) + 1)/10 = 0.558257... .
>
> Amiram Eldar, Apr 13 2025

**Proved.** Start with 1 and keep replacing every 0 by 1 and every 1 by 101010. In the endless string this produces, the share of 1s settles at (sqrt(21)+1)/10, about 55.8 percent.

- Check: [`Settled/A284364.lean`](Settled/A284364.lean)
- Level: easy
- Follows from a known theorem: Perron-Frobenius theorem for primitive substitutions: in a fixed point of a primitive morphism the letter frequencies exist and are the normalised leading eigenvector (Queffélec; Allouche and Shallit, Automatic Sequences, Theorem 8.4.7, number cited from memory; the fact is also stated in arXiv:2304.00458). Here the matrix has eigenvalue v = (3+sqrt(21))/2 and the frequency of 1 is v/(v+3) = (1+sq
- Difference from the printed text: Yes for the mean conjecture. The entry also contains Clark Kimberling's 2017 conjecture (-2 < n·r - u(n) < 2 and -1 < n·s - v(n) < 2), which Lean does not touch; comments dated Nov 15 2026 in A284365 and A284366 already give counterexamples to its upper bounds. In Lean the k-th term is the k-th letter of the k-th iterate starting from 1, and the file proves that later iterates agree.


### A295520

[A295520](https://oeis.org/A295520): a(n) is the least k >= 0 such that n XOR k is prime (where XOR denotes the bitwise XOR operator).

> Empirically, for any k > 1, a(2*k+1) = a(2*k)-1.
>
> Rémy Sigrist, Nov 23 2017 (entry author and date; the line itself is unsigned)

**Proved.** Take the smallest number that turns n into a prime when the two are combined bit by bit with XOR. For every odd n from 5 on, this number is exactly one less than for the even number just before n.

- Check: [`Settled/A295520.lean`](Settled/A295520.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: yes. The range k > 1 is the entry's (the formula is false for k = 0 and k = 1, where the pairs are 2,2 and 0,0). Lean states it in the integers, so that the minus sign is an ordinary subtraction, and compares 85 terms with the data.


### A298865

[A298865](https://oeis.org/A298865): The primes p and products 4*p in increasing order.

> Conjecture: except for the first term, these are the nonsquares n for which there is a unique pair (x,y) such that x^2 - y^2 = n and x > y >= 0; see A257408.
>
> Clark Kimberling, Feb 13 2018 (unsigned comment by the author of the entry)

**Proved.** Take a number that is not a square. It can be written as a difference of two squares in exactly one way precisely when it is an odd prime or four times a prime.

*Why.* Let n be a nonsquare, r = x-y, s = x+y. Pairs with x^2 - y^2 = n, x > y >= 0 correspond to factorizations n = r*s with r < s and r, s of equal parity (back: x = (r+s)/2, y = (s-r)/2; r = s would make n a square).

Fact F: a nonsquare m >= 2 equals 1*m, and has another factorization r*s, r < s, exactly when it is composite (m = a*b with a, b > 1 forces a != b).

- n odd: parity is automatic, so by F the pair is unique exactly when n is prime.
- n even: r and s are both even, so n = 4m, m = (r/2)(s/2), with no further condition. m is also a nonsquare, so by F the pair is unique exactly when m is prime. (n = 4t+2 has no pair.)

Result: the odd primes and the numbers 4p (never squares), that is, the sequence without its first term 2.

- Check: [`Settled/A298865.lean`](Settled/A298865.lean)
- Level: easy
- Follows from a known theorem: The number of such pairs is a known formula: M. A. Nyblom, On the Representation of the Integers as a Difference of Squares, Fibonacci Quarterly 40 (2002), 243-246, Theorem 1.1 (https://www.fq.math.ca/Scanned/40-3/nyblom.pdf, read). A034178, to which A257408 refers, has it as formulas by Bernard Schott, Apr 11 2019, after Crux Mathematicorum Problem 1717 (1993): floor((d(n)+1)/2) for odd n, floor(
- Difference from the printed text: Yes. The sequence is treated as the set of all p and 4p; "except for the first term" is the set minus {2}, and a separate theorem shows that 2 is its smallest element. x, y, n are natural numbers and the equation is written x^2 = y^2 + n to avoid subtraction. Both directions are proved.


### A302706

[A302706](https://oeis.org/A302706): a(n) is the maximum remainder of x^2 + y^2 divided by x + y with 0 < x <= y <= n.

> Conjecture: lim_{n->inf} a(n)/(2n) = 1, with both variables x and y taking values asymptotically close to n.
>
> Andres Cicuttin, Oct 18 2018

**Proved.** Take whole numbers x <= y up to n and divide x^2+y^2 by x+y. The largest remainder you can get is close to 2n, about as big as it could possibly be, and it only happens when x and y are both close to n.

- Check: [`Settled/A302706.lean`](Settled/A302706.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, with one interpretation. a(n)/(2n) tends to 1 exactly as stated. The second half of the entry's sentence is informal; the file proves its strong reading: however the maximising pairs (x(n), y(n)) are chosen, x(n)/n and y(n)/n both tend to 1.


### A306562

[A306562](https://oeis.org/A306562): a(n) = 1 + 2 - 3 - 4 + 5 + 6 + 7 - 8 - 9 - 10 - 11 + 12 + 13 + 14 + 15 + ... + (+-1)*n, where, after the 1st summand there is one plus, two minuses, three plusses, etc.

> F(n) = ((-1)^(n+1)(2n+1)(2n^2+2n+5)+21)/16 gives local extrema 3, -4, 14, -24, 46, -71, 111, -157, ... (conjectured).
>
> Jean-François Alcover, Jun 01 2019

**Proved.** Add and subtract the numbers 1, 2, 3, ... in blocks of growing length with alternating signs. The turning points 3, -4, 14, -24, 46, ... follow one explicit cubic formula for ever.

- Check: [`Settled/A306562.lean`](Settled/A306562.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, with the vague words made precise: 'local extremum' means strictly larger or strictly smaller than both neighbours, and the start n = 0 is not counted (the entry's list starts with 3, so this fits). Lean proves that the extrema are exactly at n = j(j+1)/2, j >= 1, with value F(j).


### A329278

[A329278](https://oeis.org/A329278): Irregular table read by rows. The n-th row is the permutation of {0, 1, 2, ..., 2^n-1} given by T(n,k) = k(k+1)/2 (mod 2^n).

> Conjecture: for n > 0, the n-th row has 2^(n-1)-1 descents.
>
> Peter Kagey, Nov 11 2019 (unsigned comment by the author of the entry)

**Proved.** Take the triangular numbers 0, 1, 3, 6, 10, ... and keep only the remainder after dividing by 2^n. Among the first 2^n of them, the list steps down exactly 2^(n-1)-1 times.

- Check: [`Settled/A329278.lean`](Settled/A329278.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. Rows n > 0, columns 0 to 2^n-1, T(n,k) = k(k+1)/2 mod 2^n; a descent is a position k with both k and k+1 in the row and T(n,k) > T(n,k+1).


### A340991

[A340991](https://oeis.org/A340991): Triangle T(n,k) whose k-th column is the k-fold self-convolution of the primes; triangle T(n,k), n>=0, 0<=k<=n, read by rows.

> Conjecture: row polynomials are x*R(n,1) for n > 0 where R(n,k) = R(n-1,k+1) + x*R(n-1,1)*R(1,k) for n > 1, k > 0 with R(1,k) = prime(k) for k > 0. The same recursion seems to work for self-convolution of any other sequence.
>
> Mikhail Kurkov, Apr 05 2025

**Proved.** A number triangle built by repeatedly combining the list of primes with itself can also be produced row by row with a short rule. The rule has nothing to do with primes: it works for any list of numbers.

- Check: [`Settled/A340991.lean`](Settled/A340991.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, both sentences: the statement for the primes, and the statement for an arbitrary sequence, with values in any commutative ring. T(n,k) is the coefficient formula printed in the entry, and the file proves that its R satisfies exactly the stated recursion. Values at k = 0 exist in Lean but are never used.


### A343311

[A343311](https://oeis.org/A343311): Numbers of the form x + y + z with distinct positive integers x,y,z such that (x+y+z) | x*y*z.

> Conjecture: Consists of all composite numbers except 4, 8, 9, and 25.
>
> Robert Israel, Apr 12 2021

**Proved.** Which whole numbers n can be split into three different positive parts whose product is divisible by n? Exactly the composite numbers, apart from 4, 8, 9 and 25.

- Check: [`Settled/A343311.lean`](Settled/A343311.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: yes. The set is defined word for word as in the name (three distinct positive integers, n equal to their sum, the sum dividing their product), and 'composite' is written as 1 < n and n not prime.


### A364919

[A364919](https://oeis.org/A364919): a(0) = 1; a(n) is the smallest number m not already in the sequence such that rad(m) divides A019565(n).

> Conjecture: permutation of natural numbers.
>
> Michael De Vlieger, Aug 30 2023 (entry author and date; the line itself is unsigned)

**Proved.** At each step this sequence takes the smallest unused number that can be built from an allowed set of primes. In the end it uses every positive whole number exactly once.

- Check: [`Settled/A364919.lean`](Settled/A364919.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. "Permutation of natural numbers" is read as: every value is positive, none repeats, and every positive integer occurs. (The entry has offset 0 and a(0) = 1, so the map goes from 0, 1, 2, ... onto 1, 2, 3, ....) The candidate m is required to be positive, and the file proves that a candidate always exists.


### A372420

[A372420](https://oeis.org/A372420): Expansion of (1 + x) / ((1 - 2*x)*sqrt(1 - 4*x)).

> Conjecture: For p Pythagorean prime (A002144), a(p) - 5 == 0 (mod p). | Conjecture: For p prime of the form 4*k + 3 (A002145), a(p) + 1 == 0 (mod p).
>
> Mélika Tebni, Apr 30 2024

**Proved.** Look at the p-th term for an odd prime p. If p leaves remainder 1 on division by 4, the term is 5 more than a multiple of p; if p leaves remainder 3, it is 1 less than a multiple of p.

- Check: [`Settled/A372420.lean`](Settled/A372420.lean)
- Level: easy
- Follows from a known theorem: Zhi-Wei Sun, 'Binomial coefficients, Catalan numbers and Lucas quotients', Sci. China Math. 53 (2010) 2473-2488, https://arxiv.org/abs/0909.5648, Corollary 1.1: sum_{k=0}^{p-1} binomial(2k,k)/2^k = (-1)^((p-1)/2) (mod p^2) for every odd prime p. Put this into the first formula printed in the entry, a(n) = binomial(2*n,n) + 3*Sum_{k=0..n-1} 2^(n-k-1)*binomial(2*k,k), and use binomial(2p,p) = 2 (mod
- Difference from the printed text: Yes, both conjectures, for every prime of the two kinds. The sequence is defined as the coefficients of the generating function in the title, with lemmas confirming that the two series used really are 1/(1-2x) and 1/sqrt(1-4x). The prime 2 belongs to neither class, in the entry or in the file.


### A382074

[A382074](https://oeis.org/A382074): a(n) is the number of solutions to phi(x) + phi(n-x) = phi(n) where 1 <= x <= floor(n/2).

> Conjecture: a(2*A065381(n)) = 0 for n > 1.
>
> Felix Huber (entry author, Mar 22 2025; the comment carries no other attribution)

**False.** Euler's phi(n) counts the numbers up to n that share no factor with n. For certain special primes p it was guessed that phi(2p) can never be split as phi(x) + phi(2p-x). It can for p = 3697, with x = 959.

*Counterexample.* p = 3697 is a term of A065381 (it is prime, and 3697 - 2^k is composite for k = 0..11), but a(2*3697) = a(7394) = 1. The witness is x = 959: phi(959) + phi(6435) = 816 + 2880 = 3696 = phi(7394).

- Check: [`Settled/A382074_refuted.lean`](Settled/A382074_refuted.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes. The program uses the entry's definition (1 <= x <= floor(n/2)) and the definition of A065381 (primes not of the form q+2^k, q prime, k >= 0). The same conjecture is printed twice in the entry, in a comment and as a formula; both fall. The other statements of the entry (a(p) = 0 for primes p != 3, and a(2^k(2m-1)) > 0 for k > 1) carry proofs there and are not affected.


### A389000

[A389000](https://oeis.org/A389000): Smallest k such that the sums of digits of k and k^2 in base 10 are both divisible by n or a(n) = -1 if no such k exists.

> Conjecture: a(9*m+5) = 2*10^(2*m+1)-1 for m >= 0.
>
> Chai Wah Wu, Oct 01 2025

**Proved.** For n = 5, 14, 23, 32, ... the smallest number whose digit sum and whose square's digit sum are both divisible by n is a 1 followed by nines: 19, 1999, 199999, ...

- Check: [`Settled/A389000.lean`](Settled/A389000.lean)
- Level: easy
- Earlier proof: nothing found in a short search
- Difference from the printed text: Yes, for all m >= 0, including the convention a(n) = -1 when no k exists. One thing is made explicit: k must be positive. The entry does not say so, but its data show it is meant (k = 0 would satisfy the condition trivially). The entry's other open question (does digsum(a(n))/n depend only on n mod 9) is not treated.


### A049473

[A049473](https://oeis.org/A049473): Nearest integer to n/sqrt(2).

> Let s(n) = zeta(3) - Sum_{k=1..n} 1/k^3. Conjecture: for n >=1, s(a(n)) < 1/n^2 < s(a(n)-1), and the difference sequence of A049473 consists solely of 0's and 1, in positions given by the nonhomogeneous Beatty sequences A001954 and A001953, respectively.
>
> Clark Kimberling, Oct 05 2014

**Proved.** Take a(n), the integer nearest to n/sqrt(2). Cutting the series 1/1^3 + 1/2^3 + ... after a(n) terms always leaves a remainder below 1/n^2, while stopping one term earlier always leaves one above 1/n^2. Also, a(n) only ever grows by 0 or 1 per step: by 0 exactly when n is a term floor((j+1/2)*(2+sqrt(2))) of A001954, and by 1 exactly when n is a term floor((j+1/2)*sqrt(2)) of A001953.

- Check: [`Settled/A049473.lean`](Settled/A049473.lean)
- Earlier proof: not searched


### A084199

[A084199](https://oeis.org/A084199): Smallest prime q < prime(n) such that q+1 divides prime(n)+1, a(n) = 1 if no such q exists.

> Conjecture: A008578 is the range of values (or A000040 = range of values > 1).
>
> Reinhard Zumkeller, May 18 2003

**False.** The conjecture says every prime turns up as a value. The prime 5 never does, because whenever 5 would qualify, 2 qualifies as well and is smaller.

*Counterexample.* The prime 5 is never a value: if 5+1 = 6 divides prime(n)+1, then 2+1 = 3 divides it too, so the smallest q is 2. Likewise 7, 11, 17, 19 and 23 never occur.

- Check: [`Settled/A084199_refuted.lean`](Settled/A084199_refuted.lean)
- Earlier proof: not searched


### A163617

[A163617](https://oeis.org/A163617): a(2*n) = 2*a(n), a(2*n + 1) = 2*a(n) + 2 + (-1)^n, for all n in Z.

> 
>
> 

**Proved.** 

- Check: [`Settled/A163617.lean`](Settled/A163617.lean)
- Earlier proof: not searched


### A173644

[A173644](https://oeis.org/A173644): a(n) = smallest positive integer m such that n^2+7m is a square.

> Conjecture: a(n)= +2*a(n-7) -a(n-14).
>
> Zak Seidov, Dec 05 2010 (the conjecture line itself is unsigned; this is the author and date of the entry)

**Proved.** Let a(n) be the smallest positive m for which n^2 + 7m is a perfect square. It is now proved that a(n) = 2a(n-7) - a(n-14) for every n >= 15, which is the full range the entry (starting at n = 1) allows. The reason is that the smallest step d from n to the next suitable square root depends only on n mod 7, and 7*a(n) = d(2n+d).

- Check: [`Settled/A173644.lean`](Settled/A173644.lean)
- Earlier proof: not searched


### A196020

[A196020](https://oeis.org/A196020): Irregular triangle read by rows: T(n,k), n >= 1, k >= 1, in which column k lists the odd numbers interleaved with k-1 zeros, and the first element of column k is in row k(k+1)/2.

> Conjecture: T(n,k) is the difference between the square of the total number of partitions of all positive integers <= n into exactly k consecutive parts, and the square of the total number of partitions of all positive integers < n into exactly k consecutive parts.
>
> Omar E. Pol, Feb 14 2018

**Proved.** Every entry of this triangle (odd numbers interleaved with zeros) equals N(n)^2 - N(n-1)^2, where N(n) counts the partitions of all numbers up to n into exactly k consecutive parts. This is proved for all n >= 1 and k >= 1.

- Check: [`Settled/A196020.lean`](Settled/A196020.lean)
- Earlier proof: not searched


### A203299

[A203299](https://oeis.org/A203299): Second elementary symmetric function of the first n terms of (2,2,3,3,4,4,5,5...).

> 
>
> 

**Proved.** 

- Check: [`Settled/A203299.lean`](Settled/A203299.lean)
- Earlier proof: not searched


### A211516

[A211516](https://oeis.org/A211516): Number of ordered triples (w,x,y) with all terms in {1,...,n} and w^2=x+y.

> Conjecture: a(n) = -(2*n + 5/3)*w(n) + w(n)^2 + (2/3)*w(n)^3 + (2*n + 5/6)*w(2*n) - (1/2)*w(2*n)^2 - (1/3)*w(2*n)^3, where w = A000196.
>
> Velin Yanev, Nov 16 2021

**Proved.** The number of triples (w,x,y) with entries in 1..n and w^2 = x+y is given for every n >= 0 by the conjectured closed formula in the integer square roots of n and 2n.

- Check: [`Settled/A211516.lean`](Settled/A211516.lean)
- Earlier proof: not searched


### A213859

[A213859](https://oeis.org/A213859): a(n) = 2^n mod (n+2).

> 1. Indices of zeros: 2^(x+2)-2, x >= 0.
>
> Alex Ratushnyak, Jun 22 2012 (unsigned comment by the author of the entry)

**Proved.** 2^n is divisible by n+2 exactly when n = 2^(x+2) - 2 for some x >= 0. This settles only number 1 of the four separate conjectures in the entry; numbers 2 to 4 are untouched.

- Check: [`Settled/A213859.lean`](Settled/A213859.lean)
- Earlier proof: not searched


### A226838

[A226838](https://oeis.org/A226838): E.g.f.: exp( Sum_{n>=1} x^(n^2) / n^n ).

> 
>
> 

**Proved.** 

- Check: [`Settled/A226838.lean`](Settled/A226838.lean)
- Earlier proof: not searched


### A233656

[A233656](https://oeis.org/A233656): a(n) = 3*a(n-1) - 2*(n-1), with a(0) = 1.

> Conjecture: Last digit of a(n) has repeating pattern of 20 digits as follows: {1, 3, 7, 7, 5, 7, 1, 1, 9, 1, 5, 5, 3, 5, 9, 9, 7, 9, 3, 3}, with an equal frequency of the five odd digits.
>
> Richard R. Forberg, Dec 14 2013 (unsigned comment by the author of the entry)

**Proved.** For the sequence a(n) = 3*a(n-1) - 2*(n-1), a(0) = 1, the last digits repeat for ever with the listed block of 20 digits, and each of 1, 3, 5, 7, 9 occurs four times in that block.

- Check: [`Settled/A233656.lean`](Settled/A233656.lean)
- Earlier proof: not searched


### A254074

[A254074](https://oeis.org/A254074): Numbers k such that the decimal expansions of both k and k^2 have 5 as the digit with the smallest value and 9 as the digit with the largest value.

> 
>
> 

**Proved.** 

- Check: [`Settled/A254074.lean`](Settled/A254074.lean)
- Earlier proof: not searched


### A292273

[A292273](https://oeis.org/A292273): For odd n: a(n) = 0, and for even n: a(n) = -mu(n), where mu is Moebius function (A008683).

> 
>
> 

**Proved.** 

- Check: [`Settled/A292273.lean`](Settled/A292273.lean)
- Earlier proof: not searched


### A321770

[A321770](https://oeis.org/A321770): Consider the tree of triples P(n, k) with n > 0 and 0 < k <= 3^(n-1), such that P(1, 1) = [3; 4; 5] and each triple t on some row branches to the triples A*t, B*t, C*t on the next row (with A = [1, -2, 2; 2, -1, 2; 2, -2, 3], B = [1, 2, 2; 2, 1, 2; 2, 2, 3] and C = [-1, 2, 2; -2, 1, 2; -2, 2, 3]); T(n, k) is the third component of P(n, k).

> 
>
> 

**Proved.** 

- Check: [`Settled/A321770.lean`](Settled/A321770.lean)
- Earlier proof: not searched


### A324017

[A324017](https://oeis.org/A324017): Square array A(m,n) (m>=1, n>=1) read by antidiagonals: A(m,n) = (2*n - 1)^^m mod (2*n)^m (see Comments for definition of ^^).

> Conjecture: For m > 1, where (2*n - 1)^^m == j (mod (2*n)^(m + 1)), A(m + 1,n) = j. For example, A(6,3) = 563 and A(6,4) = 16115; 11^^3 == 563 (mod 12^3) and 11^^3 == 16115 (mod 12^4).
>
> Davis Smith, Mar 28 2019 (author of the entry; the comment itself is unsigned)

**False.** The claim was that a power tower of height m with base 2n-1 already has the same last m+1 base-2n digits as the tower one storey higher. This is false already for m = 2, n = 3: 5^5 = 3125 leaves remainder 101 modulo 6^3 = 216, but 5^(5^5) leaves 29, which is also the value A(3,3) printed in the entry's own table.

- Check: [`Settled/A324017_3.lean`](Settled/A324017_3.lean)
- Earlier proof: not searched


### A339147

[A339147](https://oeis.org/A339147): a(1) = 1; a(n) = max (A000005(n-1) , A000005(a(n-1))) , for n > 1.

> Empirically a(n) > A000005(n-1) for (n-1) = p, p >= 19 and for (n-1) = q^2, q >= 5; p, q primes.
>
> Ctibor O. Zizka, Nov 25 2020

**False.** The recursion can run into a prime value just before a prime index, and then the next term drops to 2. The first time this happens for a prime p >= 19 is p = 1367.

*Counterexample.* p = 1367 (prime), n = 1368: a(1368) = 2 = A000005(1367), so it is not greater. The preceding values are a(1365..1367) = 12, 16, 5. Further failures: p = 1487, 2459, 3863, 4127, 4787, ...

- Check: [`Settled/A339147_refuted.lean`](Settled/A339147_refuted.lean)
- Earlier proof: not searched


### A352425

[A352425](https://oeis.org/A352425): Irregular triangle read by rows in which row n lists the partitions of n into an odd number of consecutive parts.

> 
>
> 

**Proved.** 

- Check: [`Settled/A352425.lean`](Settled/A352425.lean)
- Earlier proof: not searched


### A363798

[A363798](https://oeis.org/A363798): Numbers k such that there is no prime p for which p^k + 2*k is prime.

> 
>
> 

**False.** 

- Check: [`Settled/A363798_refuted.lean`](Settled/A363798_refuted.lean)
- Earlier proof: not searched


### A376360

[A376360](https://oeis.org/A376360): Positions of numbers in A007961 that end in 3.

> Conjecture: {a(n+1) - a(n) : n >= 1} = {4,5,6,7,8,9,10,11,13}. It has been checked that a(n+1) - a(n) is not 12 for 1<=n<=300000.
>
> Clark Kimberling, Sep 25 2024

**False.** The gap 12, which was believed not to occur, does occur just beyond the range that was checked. Even larger gaps follow, without any bound.

*Counterexample.* a(65603) = 336391 and a(65604) = 336403 differ by 12. Later differences outside the set: 14 (1830598, 1830612) and 16 (starting at 1833303).

- Check: [`Settled/A376360_refuted.lean`](Settled/A376360_refuted.lean)
- Earlier proof: not searched


### A384350

[A384350](https://oeis.org/A384350): Number of subsets of {1..n} containing at least one element that is a sum of distinct non-elements.

> 
>
> 

**Proved.** 

- Check: [`Settled/A384350.lean`](Settled/A384350.lean)
- Earlier proof: not searched


### A391620

[A391620](https://oeis.org/A391620): Number of integer partitions of n > 0 that are not the first sums of any composition with all parts > 1.

> Conjecture: These are integer partitions of n whose least part is < 4.
>
> Gus Wiseman, Dec 30 2025 (unsigned comment by the author of the entry)

**Proved.** A partition of n, written in decreasing order, is the list of neighbour sums (c1+c2, c2+c3, ...) of some composition with all parts at least 2 exactly when all its parts are at least 4. So the partitions counted by the sequence are precisely those with least part below 4.

- Check: [`Settled/A391620.lean`](Settled/A391620.lean)
- Earlier proof: not searched


### A394343

[A394343](https://oeis.org/A394343): Numbers k >= 2 not expressible as (x*y + gcd(x-1,y-1) + 1)/2 with x, y >= 3.

> 
>
> 

**Proved.** 

- Check: [`Settled/A394343.lean`](Settled/A394343.lean)
- Earlier proof: not searched


### A025060

[A025060](https://oeis.org/A025060): Numbers of the form i*j + j*k + k*i, where 1 <= i < j < k.

> Conjecture: If i, j and k are allowed to be negative, but not zero, and are still distinct, then the sequence is all the integers.
>
> Jon Perry, Apr 21 2013

**Proved.** Take three different non-zero whole numbers, multiply them in pairs and add the three products. If negative numbers are allowed, every whole number can be made this way, and there is a simple recipe for it.

- Check: [`Settled/A025060.lean`](Settled/A025060.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes. Lean proves that the set of all ij + jk + ki with i, j, k integers, nonzero and pairwise distinct, equals all of Z. The order i < j < k is dropped, which changes nothing because the expression is symmetric.


### A044279

[A044279](https://oeis.org/A044279): Numbers k such that string 3,1 occurs in the base 9 representation of k but not of k-1.

> Conjecture: the sum of the digits of the terms of the sequence is always a multiple of 9 or 1 plus a multiple of 9.
>
> Harvey P. Dale, May 25 2025

**Proved.** Take the numbers whose base 9 writing contains the digits 3,1 next to each other while the number just before does not. Adding up their ordinary decimal digits always gives a multiple of 9, or one more than a multiple of 9.

- Check: [`Settled/A044279.lean`](Settled/A044279.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes. The Lean definition of a term is k >= 1, the string 3,1 occurs as consecutive base 9 digits of k, and it does not occur in k-1. The conclusion is about the decimal digit sum. The entry does not say 'decimal', but no other reading fits: the base 9 digit sum of 28 is 4. The data check in the file reproduces all 39 printed terms.


### A114213

[A114213](https://oeis.org/A114213): A generalized Pascal triangle modulo 2.

> Row sums of inverse are 0^n (conjecture).
>
> unsigned comment in the entry by Paul Barry, Nov 17 2005

**Proved.** A certain triangle of zeros and ones can be read as an infinite matrix and inverted. In the inverse the first row adds up to 1 and every other row adds up to 0.

- Check: [`Settled/A114213.lean`](Settled/A114213.lean)
- Level: one-line
- Earlier proof: nothing found in a short search
- Difference from the printed text: Equivalent, not literally the same. (1) Lean states it for the first N rows and columns, for every N, instead of for the infinite matrix; for lower triangular matrices the N by N corner of the inverse is the inverse of the N by N corner, so nothing is lost. (2) The inverse is taken over the rational numbers (its entries are integers). The entry does not say whether it means this or the inverse modulo 2; the argument covers both.


### A131418

[A131418](https://oeis.org/A131418): Numbers n such that Sum_digits(n)=Sum_digits[n+Sum_digits(n)], with n>=0.

> Conjecture: all terms are divisible by 9.
>
> Harvey P. Dale, Mar 28 2019

**Proved.** Add to a number the sum of its digits. If the digit sum does not change (315 + 9 = 324, both have digit sum 9), the number was a multiple of 9. This is the old rule of casting out nines.

*Why.* Let s(n) be the digit sum. A number and its digit sum leave the same remainder modulo 9, because every power of 10 leaves remainder 1. Apply this to n and to n + s(n), modulo 9:

- n is congruent to s(n),
- n + s(n) is congruent to s(n + s(n)).

If n is a term, the two right-hand sides are equal. So n is congruent to n + s(n), hence 9 divides s(n), hence 9 divides n.

(The converse fails: 90 is divisible by 9, but s(90) = 9 and s(99) = 18.)

- Check: [`Settled/A131418.lean`](Settled/A131418.lean)
- Level: one-line
- Follows from a known theorem: Casting out nines (a number is congruent to its digit sum modulo 9), used twice. The entry contains no remark that settles it. No web search made, since it is a one-line result.
- Difference from the printed text: Yes. Same definition as the entry (decimal digit sum, all n >= 0 including 0), and the conclusion is "9 divides n" for every term.


### A133212

[A133212](https://oeis.org/A133212): a(n) = 4*a(n-1) - 6*a(n-2) + 4*a(n-3), n > 3; a(0) = 1, a(1) = 4, a(2) = 12, a(3) = 32.

> Conjecture: a(n) = 2*A038503(n+3) if n > 0.
>
> R. J. Mathar, Oct 23 2007

**Proved.** From its second term on, this sequence is exactly twice what you get by adding every fourth number along a row of Pascal's triangle.

- Check: [`Settled/A133212.lean`](Settled/A133212.lean)
- Level: one-line
- Follows from a known theorem: No web search (one-line result). The closed form used is Ramus's identity for sums of every r-th binomial coefficient. The entry A038503 has printed both that closed form and the recurrence a(n) = 4a(n-1) - 6a(n-2) + 4a(n-3) since 2004 (formulas signed Paul Barry, Mar 18 and Jul 25 2004), three years before the conjecture. So only three starting values had to be compared. Nothing in A133212 itself
- Difference from the printed text: Yes. a is defined by the entry's recurrence and starting values, A038503 as the sum of binomial(n,k) over k <= n divisible by 4, and the theorem is a(n) = 2*A038503(n+3) for every n > 0. No difference found.


### A143132

[A143132](https://oeis.org/A143132): Binomial transform of [1, 5, 15, 35, 70, 0, 0, 0, ...].

> Conjecture: rightmost digit of terms is cyclic: (1, 6, 6, 6, ... repeat).
>
> unsigned comment in the entry by Gary W. Adamson, Jul 27 2008

**Proved.** The last digits of this sequence repeat 1, 6, 6, 6 forever.

*Why.* Count from n = 0: a(n) = 1 + 5 C(n,1) + 15 C(n,2) + 35 C(n,3) + 70 C(n,4).
Mod 5 only the 1 survives, so every term ends in 1 (if odd) or 6 (if even).
Mod 2, a(n) = 1 + n + C(n,2) + C(n,3). This has period 4 mod 2, because C(n+4,2) = C(n,2) + 4n + 6 and C(n+4,3) = C(n,3) + 4 C(n,2) + 6n + 4. For n = 0, 1, 2, 3 it is 2^n = 1, 2, 4, 8 (full row sums of Pascal's triangle): odd, even, even, even.
So the last digits are 1, 6, 6, 6, repeated.

- Check: [`Settled/A143132.lean`](Settled/A143132.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes, up to numbering. Lean counts the terms from 0 (first term a(0) = 1), while the entry has offset 1 (first term a(1) = 1). The Lean statement is that terms number 4k, 4k+1, 4k+2, 4k+3, counted from 0, end in 1, 6, 6, 6. The definition used is the binomial transform itself, checked against the 34 printed terms.


### A260619

[A260619](https://oeis.org/A260619): Arithmetic derivative of hyperfactorial(n).

> a(n) = A002109(n)*A190121(n) (conjectured).
>
> unattributed

**Proved.** The arithmetic derivative gives every prime the derivative 1 and obeys the product rule of calculus. The derivative of 1^1 · 2^2 · ... · n^n is that number times the sum of the derivatives of 1, 2, ..., n.

- Check: [`Settled/A260619.lean`](Settled/A260619.lean)
- Level: one-line
- Follows from a known theorem: It is the product (Leibniz) rule for the arithmetic derivative, in the form that the logarithmic derivative is additive; see J. Kovic, The Arithmetic Derivative and Antiderivative, J. Integer Seq. 15 (2012), Article 12.3.8, https://cs.uwaterloo.ca/journals/JIS/VOL15/Kovic/kovic4.html. The Maple program in the entry itself (Alois P. Heinz, Sep 18 2015) computes a(n) = n^n·(a(n-1) + h(n-1)·n'), with
- Difference from the printed text: yes. It also covers n = 0, where A190121 (offset 1) is read as the empty sum 0. The arithmetic derivative is defined by the formula n times the sum of e/p, and the file proves p' = 1 for primes and the product rule, which are the defining rules in A003415.


### A274536

[A274536](https://oeis.org/A274536): a(n) = 6 * sigma(n).

> Conjecture: a(n) = sigma(5*n) = A283118(n) iff n is not a multiple of 5.
>
> Omar E. Pol, Oct 02 2018

**Proved.** Multiplying n by 5 multiplies the sum of its divisors by 6 exactly when n was not already a multiple of 5.

- Check: [`Settled/A274536.lean`](Settled/A274536.lean)
- Level: one-line
- Follows from a known theorem: It is a case of the textbook multiplication rule for sigma, sigma(p)*sigma(n) = sigma(p*n) + p*sigma(n/p) with the last term absent when p does not divide n (the Hecke relation). Nothing in the entry or in A283118 proves or comments on it. No web search was made (one-line result).
- Difference from the printed text: Yes, for all n >= 1. A283118(n) is replaced by its definition sigma(5*n).


### A276646

[A276646](https://oeis.org/A276646): a(n) = floor(Sum_{k=1..n} 0.k).

> Conjecture: function ((Sum_{k=1..n} 0.k) / n) is bounded above by values 0.55.
>
> Jaroslav Krizek, Sep 09 2016 (entry author and date; the line itself is unsigned)

**Proved.** Write each whole number behind a decimal point: 0.1, 0.2, ..., 0.9, 0.10, 0.11, and so on. The average of the first n of these is always below 0.55, and it gets as close to 0.55 as you like.

- Check: [`Settled/A276646.lean`](Settled/A276646.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes, and slightly stronger: strict inequality for every n >= 1. 0.k is k divided by 10^(number of digits of k), the same as the entry's Magma program. The file also proves that 0.55 cannot be lowered, which the entry does not claim.


### A337949

[A337949](https://oeis.org/A337949): a(n) = 2^(n*(n-1)/2) + 2^(n*(n+1)/2) for n > 0, with a(0) = 1.

> a(2*n+1) = 0 (mod 3), a(4*n+2) = 1 (mod 3), a(4*n+4) = 2 (mod 3), for n >= 0 (conjecture).
>
> Paul D. Hanna, Oct 03 2020 (the formula line itself is unsigned; name and date are the entry's author line)

**Proved.** From the term a(1) on, the remainders of the terms on division by 3 repeat the pattern 0, 1, 0, 2.

*Why.* 2^e mod 3 is 1 for even e and 2 for odd e, so only the parities of the exponents u = N(N-1)/2 and v = N(N+1)/2 matter; note v - u = N.
N odd: u and v have different parity, so a(N) = 1 + 2 = 0 mod 3.
N = 4n+2: u = (2n+1)(4n+1) and v = (2n+1)(4n+3) are both odd, so a(N) = 2 + 2 = 1 mod 3.
N = 4n+4: u = (2n+2)(4n+3) and v = (2n+2)(4n+5) are both even, so a(N) = 1 + 1 = 2 mod 3.

- Check: [`Settled/A337949.lean`](Settled/A337949.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes: all three congruences, for all n >= 0, with a(0) = 1 as in the entry (the statement does not touch a(0)).


### A355007

[A355007](https://oeis.org/A355007): Triangle read by rows. T(n, k) = n^k * |Stirling1(n, k)|.

> Conjecture: T(n,k) = A056856(n,k)*n.
>
> R. J. Mathar, Mar 31 2023

**Proved.** Two number triangles in the encyclopedia are the same up to a factor: row n of one is n times row n of the other. It shows at once when y is replaced by n*y in the standard product formula for the Stirling numbers.

*Why.* For n >= 1 the unsigned Stirling numbers of the first kind are the coefficients of the rising factorial:

y(y+1)(y+2)...(y+n-1) = Sum_k |Stirling1(n,k)| y^k.

Replace y by n*y:

n*y * Product_{j=1..n-1} (j + n*y) = Sum_k |Stirling1(n,k)| n^k y^k = Sum_k T(n,k) y^k.

By the formula in A056856 the product on the left is Sum_{k=1..n} A056856(n,k) y^(k-1). So the coefficient of y^k on the left is n*A056856(n,k), and on the right it is T(n,k).

Check with row 4: 4*(6, 44, 96, 64) = (24, 176, 384, 256).

- Check: [`Settled/A355007.lean`](Settled/A355007.lean)
- Level: one-line
- Follows from a known theorem: It is the standard generating function (rising factorial) of the unsigned Stirling numbers of the first kind, combined with the product formula already printed in A056856. Michael Somos's program there (Aug 01 2019), T(n,k) = coefficient of z^k in (-1)^(n-k)*binomial(n*z,n)*(n-1)!, says the same thing. No web search made, since it is a one-line result.
- Difference from the printed text: Yes, with the index range made explicit: the Lean theorem is for n >= 1 and k >= 1, while the entry names no range. Row 0 and column 0 of A355007 have no counterpart in A056856, whose columns are counted from 1 here, as in the programs there. One formula line in A056856 counts k from 0; read that way the printed identity would be false (T(2,1) = 2, not 4), so counting from 1 is the only sensible reading.


### A390088

[A390088](https://oeis.org/A390088): a(n) is the least integer base b > 1 in which the representation of n uses only prime digits; or 0 if no such base exists.

> Conjecture: Exactly the values k = 0, 1, 4, 6, 9 satisfy a(k) = 0.
>
> unsigned comment in the entry by Felix Huber, Oct 29 2025

**Proved.** Every whole number except 0, 1, 4, 6 and 9 can be written in some number base using only prime digits. From 10 on, the digits 22 or 23 always work.

- Check: [`Settled/A390088.lean`](Settled/A390088.lean)
- Level: one-line
- Earlier proof: not searched
- Difference from the printed text: Yes, for all k >= 0. The number 0 is taken to be written with the single digit 0, which agrees with a(0) = 0 in the entry. The file also shows that its computable version equals the definition and compares it with the published data.


## Settled on paper only

These 9 statements have a written proof that a second agent has read and tested line by line, but no Lean file. Trust them less than the ones above.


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


The following were looked at too, but the entry itself already contains the proof or the counterexample, at least in part: [A034496](https://oeis.org/A034496), [A060264](https://oeis.org/A060264), [A258455](https://oeis.org/A258455), [A364421](https://oeis.org/A364421).


## Correct, but not new

These were marked as conjectures in the entry, but a proof already existed or another line of the entry already gives them.


### A248982

[A248982](https://oeis.org/A248982): Sequence of distinct least positive numbers such that the average of the first n terms is a Fibonacci number.

> Conjecture: For n > 4, a(2*n+1) = A000045(n+3).
>
> Derek Orr, Oct 18 2014 (author of the entry; the formula line itself is unsigned)

**Proved.** Keep adding the smallest unused positive number that makes the running average a Fibonacci number. From the 11th term on, every second number you add is itself a Fibonacci number, in order: 21, 34, 55, 89 and so on.

- Check: [`Settled/A248982.lean`](Settled/A248982.lean)
- Level: moderate
- Earlier work: Not new. The entry links two papers. (1) Sela Fried, arXiv:2410.07237 = J. Integer Seq. 28 (2025), 25.4.3, refines the conjecture and leaves open exactly the hard step (no even-indexed term is a Fibonacci number). (2) Duc Hieu Le, arXiv:2509.26138 (30 Sep 2025), Theorem 23, proves a(2m+1) = F(m+3) for all m ≥ 5 and the formula for the even terms, by essentially the same coprimality argument; its abstract says GPT-5 assisted. Caution: the author withdrew that paper on 6 Nov 2025 because some of its AI-generated proofs were incorrect. I read its proof of Theorem 23 and found it correct, apart fr
- Difference from the printed text: Yes for this one conjecture, with the sequence defined as the greedy rule (least unused positive number that makes the average a Fibonacci number). The entry holds two more conjectural formulas, Colin Barker's recurrence for n > 17 and his generating function; the Lean statement does not cover them. The recurrence follows from the closed forms in the proof (odd terms F(j+3), even terms c_j); I checked both formulas numerically up to n = 60.


### A305550

[A305550](https://oeis.org/A305550): Expansion of e.g.f. Product_{k>=1} (1 + (exp(x) - 1)^k).

> Conjecture: Let k be a positive integer. The sequence obtained by reducing a(n) modulo k is eventually periodic with the period dividing phi(k) = A000010(k). For example, modulo 16 we obtain the sequence [1, 1, 3, 3, 7, 3, 15, 11, 7, 3, 15, 11, 7, 3, 15, 11, ...], with an apparent period of 4 beginning at a(4). Cf. A167137. More generally, we conjecture that the same property holds for integer sequences having an e.g.f. of the form G(exp(x) - 1), where G(x) is an integral power series.
>
> Peter Bala, Jul 08 2022

**Proved.** Divide the terms of this fast-growing sequence by any fixed number and write down the remainders: from some point on they repeat in a cycle, and the cycle length divides a known number, Euler's phi. The same is true for a whole family of similar sequences.

- Check: [`Settled/A305550.lean`](Settled/A305550.lean)
- Level: moderate
- Earlier work: NOT NEW. Ahaan Kallat, 'A Proof of Bala's Congruence Conjectures for A158690', arXiv:2609.07238 (7 Sep 2026), https://arxiv.org/abs/2609.07238, proves the general statement in Proposition 2.1 and Theorem 2.6: for every G with integer coefficients, lambda(k) (Carmichael's function, which divides phi(k)) is an eventual period mod k. The argument is the same as the one here, and the paper says it applies 'without change to any other integer sequence' of this form. It also reports a Lean 4 verification of the phi(k) statement for A158690. The A158690 entry already links this paper; the A305550 ent
- Difference from the printed text: Yes: both parts are proved, for A305550 and for every integer sequence with e.g.f. G(exp(x)-1). 'Period dividing phi(k)' is stated as: some p > 0 dividing phi(k) satisfies b(n+p) = b(n) mod k from some point on, which is equivalent. The infinite product is cut after n factors, with a lemma that later factors do not change the coefficient. The mod 16 example is not in the Lean theorem. It follows from the sharper version: lambda(16) = 4, and the cycle starts by n = 4, the largest exponent in 16 =


### A008676

[A008676](https://oeis.org/A008676): Expansion of 1/((1-x^3)*(1-x^5)).

> Conjecture: a(n) = Floor(2*(n + 3)/3) - Floor(3*(n + 3)/5).
>
> John W. Layman, Sep 23 2009

**Proved.** The number of ways to pay an amount n using only coins worth 3 and 5 is given by a short formula with two rounded-down fractions. The formula guessed in 2009 is right for every n.

- Check: [`Settled/A008676.lean`](Settled/A008676.lean)
- Level: easy
- Earlier work: The entry has the formula line "a(n) = floor((2*n+5)/5) - floor((n+2)/3). - Tani Akinari, Aug 07 2013", printed without the word conjecture (and without a proof). It is the same formula: floor((2n+5)/5) = floor(2n/5)+1 and floor((n+2)/3) = ceil(n/3), and the two rounding identities in the proof turn one into the other. It is also just the textbook count of solutions of 3i+5j=n. No web search made.
- Difference from the printed text: Yes for this conjecture: a(n) is the coefficient of x^n in 1/((1-x^3)(1-x^5)), all n >= 0 (offset 0), true floor function. Not covered: two other unproved remarks in the same entry ("it appears that a(n) gives the number of distinct multisets...", Layman 2009; "Appears to be the number of ordered triples...", Wiseman 2022).


### A034097

[A034097](https://oeis.org/A034097): Fractional part of square root of a(n) starts with digit 1.

> For any a(n) in this sequence, letting k = integer part of sqrt( a(n) ), a(n) belongs to a run of round( 1/25 + 1/5 k ) consecutive terms that differ by one (conjectured). E.g. round( 1/25 + 1/5 floor( sqrt( 330 ) ) ) =4 and 330 is in the run 328, 329, 330, 331, consecutive terms of the series differing by one.
>
> Dimitri Papadopoulos, Oct 28 2016

**Proved.** Numbers whose square root has a 1 right after the decimal point (10, 17, 27, ..., 328, 329, 330, 331, ...) come in blocks of neighbours. The numbers from k*k up to the next square contain one such block, and its length is k/5 + 1/25 rounded to the nearest whole number (0 for k = 1 and 2, so no block there).

*Why.* Let m be a term, k = floor(sqrt(m)), m = k^2 + j with 0 <= j <= 2k. The first decimal of sqrt(m) is 1 exactly when k + 0.1 <= sqrt(m) < k + 0.2. Squaring and multiplying by 100 gives 20k + 1 <= 100j < 40k + 4, that is 5j >= k + 1/20 and 5j < 2k + 1/5. For integers this says k < 5j <= 2k.

So the terms belonging to k are k^2 + j for j = floor(k/5)+1, ..., floor(2k/5): a block of L = floor(2k/5) - floor(k/5) consecutive integers. The j just before and just after it still belong to k (floor(2k/5)+1 <= 2k) and fail the condition, so the run is complete.

Length: write k = 5q + r. For r = 0, 1, 2, 3, 4 we have L = q + floor(2r/5) = q, q, q, q+1, q+1, and 1/25 + k/5 is q plus 0.04, 0.24, 0.44, 0.64, 0.84, which rounds to the same.

- Check: [`Settled/A034097.lean`](Settled/A034097.lean)
- Level: easy
- Earlier work: The decisive step is in the entry. Robert Israel's comment of Oct 31 2016, three days after the conjecture, gives the exact intervals: "Numbers n such that m^2 + m/5 < n <= m^2 + 2m/5 for some positive integer m." The run length floor(2m/5) - floor(m/5) can be read off from that; only the check of m modulo 5 is missing. The entry does not say that this settles the conjecture, which is still marked "conjectured". One web search found only the entry itself.
- Difference from the printed text: Yes, and slightly stronger. The Lean theorem reads "run" as a complete run: the numbers just before and just after it are shown not to be terms, which the entry does not say explicitly. A term is defined by floor(10*frac(sqrt(m))) = 1, i.e. first digit after the decimal point equal to 1, for every natural number m, without using the index n. Rounding ties cannot occur, because 1/25 + k/5 is never a half-integer.


### A037301

[A037301](https://oeis.org/A037301): Numbers whose base-2 and base-3 expansions have the same digit sum.

> a(5) = 10, a(6) = 11, a(7) = 12 and a(8) = 13 is the first time that four consecutive terms appear in this sequence. Conjecture: There is no occurrence of five or more consecutive terms of a(n). Tested by exhaustive search up to a(n) = 3^29.
>
> Thomas König, Aug 15 2020

**Proved.** Some numbers have the same digit sum in binary as in base 3, and 10, 11, 12, 13 are four such numbers in a row. There are never five in a row.

- Check: [`Settled/A037301.lean`](Settled/A037301.lean)
- Level: easy
- Earlier work: NOT NEW. The conjecture is proved in the paper the entry itself links: Lukas Spiegelhofer, Collisions of digit sums in bases 2 and 3, [arXiv:2105.11173](https://arxiv.org/abs/2105.11173) (v1 of 24 May 2021, accepted by Israel J. Math.). In the Remarks after the list of first collisions: "contiguous subsequences of N of length greater than four do not appear in s2,3, since s3 on such a subsequence contains two consecutive up-steps, while s2 decreases or stays constant after one up-step." I read this sentence in the PDFs of v1 and v2 and checked that the argument is right. The entry's link line 
- Difference from the printed text: Yes in substance. "Five or more consecutive terms" is read, as the example 10, 11, 12, 13 requires, as five or more consecutive integers that are all terms: for all n and all L >= 5, the numbers n, ..., n+L-1 are not all terms. A second theorem says the same for successive values a(k), ..., a(k+4). Terms are defined by the digit sums in bases 2 and 3 and compared with all printed terms.


### A144837

[A144837](https://oeis.org/A144837): a(n) = Lucas(5^n).

> Conjecture: a(n+1) == a(n) (mod 5^(n+r+1)) for n >= r.
>
> Peter Bala, Nov 14 2022

**Proved.** Take the Lucas numbers at positions 5, 25, 125 and so on, and write them in base 5. Each one agrees with the next in its last 2n+1 digits, about twice as many as the known general rule guarantees.

- Check: [`Settled/A144837.lean`](Settled/A144837.lean)
- Level: easy
- Earlier work: Proved three years before the conjecture was posted: T. Lengyel, 'On p-adic properties of some Fibonacci and Lucas numbers', INTEGERS 19 (2019), #A63, Theorem 3.6, equation (3.9): the exact power of 5 in L(a·5^(n+1)) - L(a·5^n) is 2n+1 for positive integers a, n with a not divisible by 5. Take a = 1. https://math.colgate.edu/~integers/t63/t63.pdf (I read the theorem and its proof). The OEIS entry does not mention this paper.
- Difference from the printed text: Yes. Same congruence for all n ≥ r. Lean also covers n = 0 (with a(0) = Lucas(1) = 1), although the entry starts at n = 1, and r may be 0. Lean's route is different (Fibonacci identities), and it does not prove that the exponent 2n+1 is exact.


### A165719

[A165719](https://oeis.org/A165719): Integers of the form k*(k+9)/8.

> Conjecture: Valid k values are pairs of the form (8*m-1,8*m) for m=1,2,3.... If true, 17 is the only prime term.
>
> Bill McEachen, May 06 2026

**Proved.** Among the whole numbers of the form k(k+9)/8 only one is a prime, namely 17 (from k = 8). The usable k are exactly the multiples of 8 and the numbers just before them.

*Why.* k and k+9 have opposite parity, so one of them is odd. Hence 8 divides k(k+9) exactly when 8 divides k or 8 divides k+9. For k >= 1 this means k = 8m or k = 8m-1 with m >= 1 (in the second case k+9 = 8(m+1)).

- k = 8m gives the term m(8m+9).
- k = 8m-1 gives the term (8m-1)(m+1).

The second is a product of a factor >= 7 and a factor >= 2, so it is never prime. The first is a product of m and 8m+9 >= 17, so it is composite for m >= 2; for m = 1 it is 17, which is prime. So 17 is the only prime term.

- Check: [`Settled/A165719.lean`](Settled/A165719.lean)
- Level: easy
- Earlier work: The first half was already stated as a fact in the formula section: "a(n) = k*(k+9)/8 where k=A047521(n+1)", and A047521 is the list of numbers congruent to 0 or 7 mod 8. Harvey P. Dale's program of Jan 07 2020 lists the terms as 9n+8n^2 and 14+23n+8n^2, which are n(8n+9) and (n+2)(8n+7); only the remark that these factor is missing. Nobody in the entry draws the conclusion about 17. One web search found nothing further.
- Difference from the printed text: Yes. k runs over 1, 2, 3, ... as in the entry's example section (k = 0 and negative k are left out there too). Both sentences are proved: 8 divides k(k+9) if and only if k = 8m-1 or k = 8m for some m >= 1, and a term v is prime if and only if v = 17. The second sentence is proved outright, not as "if true, then".


### A171482

[A171482](https://oeis.org/A171482): a(n) = a(a(n-1)) + a(n - a(n-1) - 2) with a(0) = a(1) = a(2) = 1.

> Conjecture 1: a(n) - a(n-1) = 0 or 1.
>
> Jaroslav Krizek, Dec 09 2009 (unsigned comment by the author of the entry)

**Proved.** In this self-referential sequence each term is looked up from earlier terms at positions the sequence itself names. Going from one term to the next, the value either stays the same or rises by exactly one.

- Check: [`Settled/A171482.lean`](Settled/A171482.lean)
- Level: easy
- Earlier work: NOT NEW. It is a special case of a published theorem with the same proof: Abraham Isgur and Mustazee Rahman, On variants of Conway and Conolly's Meta-Fibonacci recursions, Electronic J. Combin. 18 (2011) P96, [arXiv:1407.0425](https://arxiv.org/abs/1407.0425), Proposition 1. For A(n) = A(n-a-A^k(n-b)) + A(A^k(n-b)) with positive starting values, A(1) = 1, steps of 0 or 1 among them, and a first computed term that exists and rises by 0 or 1, the sequence is defined forever and every step is 0 or 1. Take k = 1, a = 2, b = 1 and starting values A(1..4) = 1, 1, 2, 2; then A(5) = A(1) + A(2) = 2, s
- Difference from the printed text: Only Conjecture 1 of the entry's two is treated; Conjecture 2 (a(n)/n tends to 1/3) is not, and the file says so. Conjecture 1 itself matches: for every n >= 1 the integer a(n) - a(n-1) is 0 or 1. The file also proves that the index n - a(n-1) - 2 is never negative, so natural-number subtraction hides nothing.


### A059324

[A059324](https://oeis.org/A059324): Numbers n such that 6n + 5 is composite.

> Conjecture: There exists no pair of primes (p, q > p^2) such that q - p^2 = 6*n - 4 (see A138479).
>
> Philippe LALLOUET, Mar 20 2008

**Proved.** If 6n+5 is not prime, then no prime number is exactly 6n-4 larger than the square of another prime. The reason is only divisibility by 2 and 3.

- Check: [`Settled/A059324.lean`](Settled/A059324.lean)
- Level: one-line
- Earlier work: Settled in OEIS one month after it was made. A138685 ("Numbers k such that there is no prime of the form 2k + p^2 for any prime p") has this line by N. J. A. Sloane, Apr 20 2008: "Based on comments from Zak Seidov, Don Reble and M. F. Hasler, we now know that these are the numbers k such that k == 1 (mod 3) and 2k + 9 is composite." With k = 3n-2 this is exactly the conjecture (2k = 6n-4, 2k+9 = 6n+5). The Maple program in A138479 (Alois P. Heinz, 2014) relies on the same fact. Only the A059324 entry was never updated. Found in the local copy of OEIS; no web search made.
- Difference from the printed text: Yes. The entry does not say which n is meant; the Lean file takes n to be a term of the sequence (6n+5 > 1 and not prime), which is the only reading under which the sentence is true. p, q are primes with q > p^2, and the difference is taken in the integers.


### A141419

[A141419](https://oeis.org/A141419): Triangle read by rows: T(n, k) = A000217(n) - A000217(n - k) with 1 <= k <= n.

> Conjecture: 2*n + 1 is composite if and only if gcd(t(n,m),m) != 1, for some m.
>
> L. Edson Jeffery, Jan 30 2018

**False.** The entry offers a test for whether 2n+1 is composite. As printed it fails at once: for n = 3 the test says composite, but 7 is prime. With a small correction (probably what was meant) the test is right.

- Check: [`Settled/A141419.lean`](Settled/A141419.lean)
- Level: one-line
- Earlier work: Nobody in the entry says that the conjecture is false, but its own data contradict it (row 3 is 3, 5, 6), and so does the later formula by Stefano Spezia (Oct 14 2018), 'T(n, 3) = A008585(n - 1) for n > 2', that is t(n,3) = 3(n-1). No web search was made (one-line result).
- Difference from the printed text: Yes for the statement as printed, with n >= 1 and 1 <= m <= n made explicit. The file also proves the presumably intended version with gcd(t(n,m), 2n+1); that version is not what the entry prints. This should be reported as a probable misprint, not as a deep refutation.


### A190302

[A190302](https://oeis.org/A190302): Smallest number h such that the decimal expansion of n*h starts with 1.

> Conjecture: a(n) < 6 for all n (verified to n = 10022141).
>
> Felix Fröhlich, Jul 28 2018

**Proved.** Whatever number n you start with, at least one of n, 2n, 3n, 4n, 5n begins with the digit 1.

- Check: [`Settled/A190302.lean`](Settled/A190302.lean)
- Level: one-line
- Earlier work: Already stated as a fact, without proof, seven years before the conjecture, in the companion entry A187285 (smallest multiple of n beginning with 1): 'a(n) is in {n, 2n, 3n, 4n, 5n}', Charles R Greathouse IV, Mar 07 2011. A190302 itself says a(n) = A187285(n)/n, so this is the same statement. https://oeis.org/A187285 . No web search (one-line result).
- Difference from the printed text: Yes. a(n) is defined for n ≥ 1 as the smallest h ≥ 1 such that the decimal expansion of n·h starts with 1, and Lean proves a(n) < 6 for every n ≥ 1, which is the entry's range.


### A224832

[A224832](https://oeis.org/A224832): Numbers k such that the sum of reciprocals of even divisors of k is an integer.

> Conjecture: if a(n) is a non-twice even perfect numbers, the sum of reciprocals of even divisors equals 2.
>
> Michel Lagneau, Jul 21 2013 (author of the entry; the conjecture line itself is unsigned)

**False.** For some numbers the reciprocals of the even divisors add up to a whole number. The entry guessed that the total is always 2 unless the number is twice an even perfect number (total 1); the 21-digit number 308691112171541299200 gives 3.

- Check: [`Settled/A224832.lean`](Settled/A224832.lean)
- Level: one-line
- Earlier work: The number is classical: the smallest 6-perfect number, credited to R. D. Carmichael 1907 (https://en.wikipedia.org/wiki/Multiply_perfect_number, https://proofwiki.org/wiki/Smallest_Multiply_Perfect_Number_of_Order_6); Fermat had a larger 6-perfect number in 1643 (https://t5k.org/glossary/xpage/MultiplyPerfect.html). It is A007539(6) and the first term of A046061. The entry's own later formula a(n) = 2*A325637(n) (Amiram Eldar, Jun 26 2024), with A325637 = multiply-perfect numbers with an even abundancy index, makes the conjecture false at once, but no remark in the entry says so. One search f
- Difference from the printed text: Yes. The Lean predicate asks for a positive sum (k has an even divisor), exactly as the entry's Maple program does. It shows one term that is not twice an even perfect number and has sum 3; it does not say which index n that term has.

