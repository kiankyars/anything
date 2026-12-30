#!/usr/bin/env python3
"""
A248802: a(n) = smallest prime factor of 2^(2^n+2) + 3.
Conjectures by Chai Wah Wu, Oct 21 2019, verbatim:
  "Conjecture 5: a(138n+6) = 1669 for n >= 0 and n <> 2 mod 5."
  "Conjecture 6: a(44n+10) = 2383 for n >= 0 and when it is not covered by Conjectures 1-5."
Result: both DISPROVED.
  Conjecture 6: n = 79, index 3486 (not covered by Conjectures 1-5): a(3486) = 1759, not 2383.  Smallest counterexample.
  Conjecture 5 (as stated): n = 51, index 7044: a(7044) = 1399, not 1669.  Smallest counterexample.
     (7044 = 58*121+26, so this is what the already proved Conjecture 4 says; the author probably forgot
      "when it is not covered by Conjectures 1-4".  With that addition no failure exists for n < 3000.)
Method: 2^(2^k) mod p by k-fold squaring, straight from the definition.  No packages needed.
"""
def primes(n): return [p for p in range(2, n + 1) if all(p % q for q in range(2, int(p**.5) + 1))]
P = primes(2400)
def residue(k, p):              # (2^(2^k+2)+3) mod p
    x = 2 % p
    for _ in range(k): x = x * x % p
    return (4 * x + 3) % p
def a(k, bound): return next((p for p in P if p <= bound and residue(k, p) == 0), None)
def covered(k):                 # by Conjectures 1-5
    return (k % 10 == 2 or (k % 36 == 16 and (k // 36) % 5 != 1) or (k % 84 == 22 and (k // 84) % 5 != 0)
            or k % 58 == 26 or (k % 138 == 6 and (k // 138) % 5 != 2))
if __name__ == "__main__":
    assert [a(k, 2383) for k in (0, 1, 2, 3, 5, 6, 7, 9, 10, 11, 12, 13)] == [11, 19, 67, 13, 13, 1669, 13, 13, 2383, 13, 67, 13]
    f5 = next(n for n in range(200) if n % 5 != 2 and a(138 * n + 6, 1669) != 1669)
    f6 = next(n for n in range(200) if not covered(44 * n + 10) and a(44 * n + 10, 2383) != 2383)
    print("Conjecture 5 first fails at n =", f5, "index", 138 * f5 + 6, "smallest prime factor", a(138 * f5 + 6, 1669))
    print("Conjecture 6 first fails at n =", f6, "index", 44 * f6 + 10, "smallest prime factor", a(44 * f6 + 10, 2383))
    k = 3486; print("index 3486 mod 10, 36, 84, 58, 138 =", k % 10, k % 36, k % 84, k % 58, k % 138, " (covered would need 2, 16, 22, 26, 6)")
    # second method: reduce the exponent modulo p-1 (Fermat)
    for k, p in ((7044, 1399), (3486, 1759)): assert (pow(2, pow(2, k, p - 1) + 2, p) + 3) % p == 0
    assert (f5, f6) == (51, 79); print("OK")
