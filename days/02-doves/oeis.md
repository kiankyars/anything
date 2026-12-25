# DRAFT lines for the OEIS - NOT SUBMITTED (contributor name to be filled in as _Your Name_)

> **Please do not paste this into the encyclopedia.** Its [rules](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) (5 December 2026) ask for a
> human author who has understood and checked every term, formula and comment, and who writes the comments in their own words.
> This file is only a collection of material for such a person.

Everything below is proved in `src/proofs.txt` and checked by `verify.py`. Offsets are unchanged.

## A367537 (couples; no self, no partner, no swaps)

    %S 0,2,48,2652,251328,34213080,6362490816,1551337330704,480482366593536,184332038299209504,
    %T 85820211628542938880,47674886554576124319168,31154392717101753950794752,23659841747838894931305468288
    %C The fraction a(n)/(2n)! of all drawings tends to exp(-5/2) = 0.0820849986... It equals 1/12 for n = 2, has its minimum over n >= 2 at n = 4 (221/3360) and increases from there on. - _Your Name_, Dec 25 2026
    %C More generally let a(n,s) be the number of such assignments among n couples and s single persons. Among all (n,s) with a(n,s) > 0 the fraction a(n,s)/(2n+s)! is minimal exactly for (n,s) = (4,0). - _Your Name_, Dec 25 2026
    %H _Your Name_, Table of n, a(n) for n = 1..200  [src/b367537.txt]
    %F a(n) = Sum_{j=0..n} (-2)^j*binomial(n,j)*W(2*n-2*j,j) with W(p,q) = Sum_{i=0..floor(p/2)} (-1)^i*p!/(2^i*i!*(p-2*i)!)*A000166(p+q-2*i).
    %F E.g.f. (with a(0) = 1): sqrt(1+2*x)/(1+6*x+4*x^2)*exp(2*x+x/(1+2*x))*Sum_{k>=0} (2*k)!/k!*(x*(1+2*x)/(1+6*x+4*x^2)^2)^k.
    %F E.g.f. (with a(0) = 1): exp(B(x)), where B(x) is the e.g.f. of A322750 (compare the formula of A. Howroyd in A322751).
    %F E.g.f. A(x) (with a(0) = 1) satisfies 4*x^2*A'(x) = (1-2*x-12*x^2-16*x^3)*(A(x)-E(x)) with E(x) = (1+2*x)^(-3/2)*exp(2*x+x/(1+2*x)).
    %F a(n) = 2*n*(2*n-1)*a(n-1) + 12*n*(n-1)*a(n-2) + 16*n*(n-1)*(n-2)*a(n-3) + e(n) - 2*n*e(n-1) - 12*n*(n-1)*e(n-2) - 16*n*(n-1)*(n-2)*e(n-3), where a(0) = 1, Sum e(n)*x^n/n! = E(x), and e(n+1) = -4*n*e(n) - 2*n*(2*n-3)*e(n-1) + 8*n*(n-1)*e(n-2), e(0) = 1, e(1) = 0, e(2) = 2 (terms with negative index are 0).
    %F D-finite with recurrence (4*n^3+38*n^2+123*n+141)*a(n+6) = 2*(n+5)*(8*n^4+120*n^3+668*n^2+1657*n+1603)*a(n+5) + 2*(n+5)*(32*n^5+624*n^4+4844*n^3+18710*n^2+36007*n+27709)*a(n+4) + 4*(n+4)*(n+5)*(16*n^5+328*n^4+2648*n^3+10514*n^2+20601*n+15977)*a(n+3) + 8*(n+3)*(n+4)*(n+5)*(40*n^4+536*n^3+2596*n^2+5393*n+3919)*a(n+2) + 32*(n+2)*(n+3)*(n+4)*(n+5)*(8*n^4+92*n^3+334*n^2+312*n-313)*a(n+1) - 128*(n+1)*(n+2)*(n+3)*(n+4)*(n+5)*(4*n^3+50*n^2+211*n+306)*a(n), with a(0) = 1.
    %F a(n) ~ exp(-5/2)*(2*n)!*(1 - 3/(4*n) - 7/(32*n^2) + 19/(128*n^3) + ...).
    %Y Cf. A322750 (connected assignments), A322751.
    Keyword: remove "more".

## A367538 (as above, and no "mirror" couples)

    %S 0,0,32,1200,126720,17862400,3403153920,844582798080,265117133496320,102781615806259200,
    %T 48256823127990067200,26993174161568195891200,17741151715599667971686400,13539080714009004029730816000
    %C "Partner" rule (iii) is meant for every person A, so both orientations are excluded; for n = 3 the one-sided reading k -> m, k+n -> m+n with k,m <= n would give 34 instead of 32.
    %C The fraction a(n)/(2n)! tends to exp(-3) = 0.0497870683... Over n >= 3 its minimum is at n = 4 (5/168), and it increases from there on. - _Your Name_, Dec 25 2026
    %H _Your Name_, Table of n, a(n) for n = 1..200  [src/b367538.txt]
    %F E.g.f. (with a(0) = 1): exp(4*x-3*x^2+x/(1+2*x))/(sqrt(1+2*x)*(1+6*x-8*x^3))*Sum_{k>=0} (2*k)!/k!*(x*(1-4*x^2)/(1+6*x-8*x^3)^2)^k.
    %F E.g.f. B(x) (with a(0) = 1) satisfies 4*x^2*(1-4*x^2)^2*B'(x) = (1-2*x-32*x^2-64*x^3+48*x^4+64*x^5-448*x^6-384*x^7+768*x^8)*B(x) - (1-6*x-12*x^2+16*x^3-96*x^5)*E(x) with E(x) = (1+2*x)^(-1/2)*exp(4*x-3*x^2+x/(1+2*x)).
    %F a(n) ~ exp(-3)*(2*n)!*(1 - 3/(2*n) - 1/(4*n^2) + 19/(24*n^3) + ...).
    Keyword: remove "more".

## A322750 (answers the question in the comment section)

    %C The limit asked for above exists and equals exp(-5/2) = 0.0820849986... (for A322751 it is exp(-2)). Reason: a random permutation has asymptotically independent Poisson numbers of fixed points (mean 1), of edges inside a pair (mean 1) and of 2-cycles (mean 1/2), and the fraction of non-connected graphs tends to 0. Over n >= 2 the fraction is smallest at n = 4 (11/168). - _Your Name_, Dec 25 2026
    %F E.g.f.: log(A(x)), where A(x) is the e.g.f. of A367537 with A(0) = 1.
    %F a(n) ~ exp(-5/2)*(2*n)!.

## A322751

    %C The limit asked for above equals exp(-2) = 0.1353352832... = lim A000316(n)/(2n)! (Penrice, 1991), since the fraction of non-connected graphs tends to 0. - _Your Name_, Dec 25 2026

## Two possible new sequences (the "unlabeled" versions wished for in the 2023 discussion of A367537)

Not in the OEIS on 25 Dec 2026 (searched by terms). Three methods agree, see `src/patterns.py` and section 11 of `src/proofs.txt`.

    %N Number of Secret Santa assignments among n couples as in A367537 (no self, no partner, no 2-cycles), up to renaming the couples and exchanging the partners within couples.
    %S 0,1,4,14,87,839,10212,152340,2601879,49782116,1052405132,24346232364,611691667877,16586505798962,482796652286787,
    %T 15015334818087570,496925284920365261,17436611530036573469,646620680725513985913,25269719964761931632230
    %O 1,3
    %C Orbits of the hyperoctahedral group B_n acting on the permutations of A367537 by conjugation.
    %F a(n) ~ exp(-5/2)*(2*n-1)!!. a(n) >= A367537(n)/A000165(n).
    %F G.f. (with a(0) = 1): Product_{L>=1} Sum_{p,q>=0} N_L(p,q)*x^(L*p+L*q/2)/((2*L)^p*p!*L^q*q!), where N_L(p,q) = Integral_{t>=0} exp(-t)*(U^2-2*w-2*e)^p*U^q dt with e = 1 for even L, 0 for odd L, w = L*t-1-e, and U^m standing for H_m(w), H_0 = 1, H_1 = w, H_{m+1} = w*H_m - m*L*H_{m-1} (q = 0 for odd L).
    %e a(3) = 4: the 48 assignments of A367537(3) fall into classes of size 8, 8, 8 and 24.
    %Y Cf. A367537, A367538.

    %N Number of Secret Santa assignments among n couples as in A367538, up to renaming the couples and exchanging the partners within couples.
    %S 0,0,2,6,42,438,5419,82502,1430523,27682336,590498933,13760635470,347829628172,9479860297061,277141107399531,
    %T 8651751065468679,287265972069193958,10109006387826201141,375843813465138790216,14721450179712932193298
    %O 1,3
    %C Orbits of the hyperoctahedral group B_n acting on the permutations of A367538 by conjugation.
    %F a(n) ~ exp(-3)*(2*n-1)!!. a(n) >= A367538(n)/A000165(n).
    %e a(3) = 2: the 32 assignments of A367538(3) fall into classes of size 8 and 24.
    %Y Cf. A367537, A367538.
