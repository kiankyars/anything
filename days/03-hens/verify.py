#!/usr/bin/env python3
"""verify.py - checks every claim of the "Three French hens" door (Poulet numbers).
Python 3 standard library only.  Reads data.json next to this file.  Prints PASS/FAIL lines.

A Poulet number is a composite n with 2^(n-1) = 1 (mod n)  (odd base-2 Fermat pseudoprime).
"""
import json, math, os, sys, time, itertools

T0 = time.time()
D = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "data.json")))
G = D["geometric"]
FAILS = 0


def check(name, ok):
    global FAILS
    print(("PASS " if ok else "FAIL ") + name, flush=True)
    if not ok:
        FAILS += 1


# Deterministic Miller-Rabin: the first 13 primes as bases are enough below 3.317e24
# (Sorenson & Webster, Math. Comp. 86 (2017)).
SW13 = 3317044064679887385961981
B13 = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41]


def mr13(n):
    if n < 2:
        return False
    for p in B13:
        if n % p == 0:
            return n == p
    assert n < SW13
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in B13:
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def pocklington(c):
    """Lucas-Pocklington certificate: n-1 fully factored, witness a; leaves checked by mr13."""
    n = int(c["n"])
    if "mr13" in c:
        return n < SW13 and mr13(n)
    a, F, ok = c["a"], 1, True
    for f in c["n_minus_1"]:
        q, e = int(f["q"]), f["e"]
        F *= q ** e
        # the sub-certificate must be about this very q (otherwise it would prove some other number prime)
        ok = ok and int(f["cert"]["n"]) == q and pocklington(f["cert"]) and math.gcd(pow(a, (n - 1) // q, n) - 1, n) == 1
    return ok and F == n - 1 and pow(a, n - 1, n) == 1


def fermat(n):
    return n > 3 and n % 2 == 1 and pow(2, n - 1, n) == 1


# ---------------------------------------------------------------- 1. the factorisation of 2^1092-1
R1 = G["ratio1093"]
F1 = [(int(p), e) for p, e in R1["factorisation_2^1092-1"]]
check("2^1092-1 equals the product of the 45 listed prime powers", math.prod(p ** e for p, e in F1) == 2 ** 1092 - 1)
certs = G["pocklington_certificates"]
allprime = True
for p, e in F1:
    if p < SW13:
        allprime &= mr13(p)
    else:
        allprime &= str(p) in certs and int(certs[str(p)]["n"]) == p and pocklington(certs[str(p)])
check("all 45 factors are proven prime (deterministic Miller-Rabin, or Pocklington certificate for the 3 largest)", allprime)

A1 = [int(q) for q in R1["allowed_primes"]]
L1 = {int(q): l for q, l in R1["orders"].items()}
Q1 = [p for p, e in F1 if p != 1093]
ok = sorted(A1 + R1["excluded_never_possible"]) == sorted(Q1)
for q in A1:
    l = L1[q]
    ok &= 1092 % l == 0 and pow(2, l, q) == 1 and all(pow(2, l // r, q) != 1 for r in (2, 3, 7, 13) if l % r == 0)
check("the 42 allowed primes (all prime factors of 2^1092-1 except 1093, 7, 13) have the stated orders of 2", ok)

# ---------------------------------------------------------------- 2. Wieferich facts used in the proof
ok = pow(2, 364, 1093 ** 2) == 1 and pow(2, 1092, 1093 ** 3) != 1 and pow(2, 1755, 3511 ** 2) == 1 and pow(2, 3510, 3511 ** 3) != 1
check("1093^2 | 2^364-1 and 3511^2 | 2^1755-1, but 1093^3 and 3511^3 never divide a Poulet number", ok)
check("none of the other 44 primes of 2^1092-1 is a Wieferich prime (so w is squarefree)", all(pow(2, q - 1, q * q) != 1 for q in Q1))
check("ratios 3511/1093 and 1093*3511 are impossible (they would need 3511 = 1 mod 364)", 3511 % 364 != 1 and 1093 % 364 == 1)


# ---------------------------------------------------------------- 3. counting w (method 1: sequential DP)
def rule_ok(w, primes, L, base):
    m = math.lcm(base, *[L[q] for q in primes])
    return len(primes) >= 2 and w % m == 1


def dp_tables(primes, L, M):
    """counts[(lcm, size<=2)] = list over residues mod M of the number of subsets."""
    st = {(1, 0): [0] * M}
    st[(1, 0)][1] = 1
    for q in primes:
        inv = math.gcd(q, M) == 1
        perm = [(r * pow(q, -1, M)) % M for r in range(M)] if inv else None  # new[r] = old[r * q^-1]
        nd = {k: v[:] for k, v in st.items()}
        for (l, s), v in st.items():
            key = (math.lcm(l, L[q]), min(s + 1, 2))
            if inv:
                shifted = [v[i] for i in perm]
            else:                                   # q shares a factor with M (q = 3): scatter
                shifted = [0] * M
                for r, c in enumerate(v):
                    if c:
                        shifted[r * q % M] += c
            if key in nd:
                nd[key] = [x + y for x, y in zip(nd[key], shifted)]
            else:
                nd[key] = shifted
        st = nd
    return st


def count_from_tables(st, base):
    tot = 0
    for (l, s), v in st.items():
        if s >= 2:
            m = math.lcm(base, l)
            tot += sum(c for r, c in enumerate(v) if r % m == 1 % m)
    return tot


t = time.time()
c1 = count_from_tables(dp_tables(A1, L1, 1092), 364)
check(f"method 1 (dynamic programming over the 42 primes): {c1} trios with ratio 1093", c1 == R1["total"] == 7834968050)


# ---------------------------------------------------------------- 4. method 2: split the primes in two halves
def split_count(primes, L, M, base):
    def tables(half):
        st = {(1, 0): {1: 1}}
        for q in half:
            nd = {}
            for (l, s), v in st.items():
                for key, mult in (((l, s), 1), ((math.lcm(l, L[q]), min(s + 1, 2)), q)):
                    tgt = nd.setdefault(key, {})
                    for r, c in v.items():
                        rr = r * mult % M
                        tgt[rr] = tgt.get(rr, 0) + c
            st = nd
        return st
    TA, TB = tables(primes[0::2]), tables(primes[1::2])
    tot = 0
    for (la, sa), va in TA.items():
        for (lb, sb), vb in TB.items():
            if sa + sb < 2:
                continue
            m = math.lcm(base, la, lb)
            fb = {}
            for r, c in vb.items():
                fb[r % m] = fb.get(r % m, 0) + c
            for r, c in va.items():
                x = r % m
                if math.gcd(x, m) == 1:
                    tot += c * fb.get(pow(x, -1, m), 0)
    return tot


c2 = split_count(A1, L1, 1092, 364)
check(f"method 2 (meet in the middle: odd/even halves combined by modular inverses): {c2}", c2 == c1)
check("the counts by number of prime factors of w add up to the total", sum(R1["by_number_of_prime_factors_of_w"].values()) == c1)

# ---------------------------------------------------------------- 5. the rule against genuine Fermat tests
small = A1[:14]
ok, n43 = True, 0
for k in range(2, len(small) + 1):
    for S in itertools.combinations(small, k):
        w = math.prod(S)
        real = fermat(w) and fermat(1093 * w) and fermat(1093 * 1093 * w)  # all composite: k>=2 factors
        ok &= real == rule_ok(w, S, L1, 364)
        n43 += real
check(f"rule == genuine Fermat tests for all {2**14 - 15} products of >=2 of the 14 smallest allowed primes ({n43} trios)", ok)

# ---------------------------------------------------------------- 6. all trios with w <= 10^12, from the primes alone
W = []
def dfs(i, w, l, k, lim):
    if k >= 2 and w % math.lcm(364, l) == 1:
        W.append(w)
    for j in range(i, len(A1)):
        if w * A1[j] > lim:
            break
        dfs(j + 1, w * A1[j], math.lcm(l, L1[A1[j]]), k + 1, lim)
dfs(0, 1, 1, 0, 10 ** 12)
W.sort()
check(f"the {len(W)} values of w <= 10^12 built from the primes equal the stored list (data.json) found by scanning the published Poulet numbers", W == R1["w_up_to_1e12"] and len(W) == 142)
check("each of these 142 trios (w, 1093w, 1093^2 w) passes the Fermat test", all(fermat(w) and fermat(1093 * w) and fermat(1093 ** 2 * w) for w in W))
check("smallest trio is 3277, 3581761, 3914864773", R1["smallest"] == [3277, 3581761, 3914864773] and W[0] == 3277)

# ---------------------------------------------------------------- 7. the largest trio
wb = int(R1["largest_w"])
Sb = [q for q in A1 if q not in R1["largest_w_omits"]]
ok = wb == math.prod(Sb) and rule_ok(wb, Sb, L1, 364) and fermat(wb) and fermat(1093 * wb) and fermat(1093 ** 2 * wb)
full = math.prod(A1)
bigger = []                        # any valid w > wb omits a set of primes with product < 3*5*547
def omit(i, prod, chosen):
    if chosen and rule_ok(full // prod, [q for q in A1 if q not in chosen], L1, 364):
        bigger.append(chosen[:])
    for j in range(i, len(A1)):
        if prod * A1[j] >= 3 * 5 * 547:
            break
        omit(j + 1, prod * A1[j], chosen + [A1[j]])
omit(0, 1, [])
check(f"largest trio: w has {len(str(wb))} digits, 1093^2 w has {len(str(1093**2*wb))} digits; Fermat tests pass; nothing larger", ok and not bigger and not rule_ok(full, A1, L1, 364))

# ---------------------------------------------------------------- 8. ratio 3511 and the count below 10^18
R2 = G["ratio3511"]
F2 = [(int(p), e) for p, e in R2["factorisation_2^3510-1"]]
check("2^3510-1 equals the product of its 67 listed prime-power factors", math.prod(p ** e for p, e in F2) == 2 ** 3510 - 1)
smallp = [p for p, e in F2 if p < SW13]
check(f"its {len(smallp)} factors below 3.3e24 are proven prime; the other {len(F2)-len(smallp)} are only probable primes", all(mr13(p) for p in smallp) and len(F2) - len(smallp) == len(R2["unproven_probable_primes"]))
A2 = [int(q) for q in R2["allowed_primes"]]
L2 = {int(q): l for q, l in R2["orders"].items()}
ok = all(3510 % L2[q] == 0 and pow(2, L2[q], q) == 1 and all(pow(2, L2[q] // r, q) != 1 for r in (2, 3, 5, 13) if L2[q] % r == 0) for q in A2)
c3 = count_from_tables(dp_tables(A2, L2, 3510), 1755)
check(f"ratio 3511: {c3} trios IF those probable primes are prime (conditional, recounted here)", ok and c3 == R2["total_conditional"])
W2 = R2["w_up_to_1e12"]
check(f"the {len(W2)} ratio-3511 trios with w <= 10^12: w composite, all three pass the Fermat test; smallest {R2['smallest']}", all(not mr13(w) and fermat(w) and fermat(3511 * w) and fermat(3511 ** 2 * w) for w in W2))
n1 = sum(1 for w in W if 1093 ** 2 * w < 10 ** 18)
n2 = sum(1 for w in W2 if 3511 ** 2 * w < 10 ** 18)
check(f"geometric trios of Poulet numbers below 10^18: {n1} (ratio 1093) + {n2} (ratio 3511) = {n1+n2}", n1 + n2 == G["below_1e18"]["total"] == 158)
W19 = []
def dfs19(i, w, l, k, lim):
    if k >= 2 and w % math.lcm(364, l) == 1:
        W19.append(w)
    for j in range(i, len(A1)):
        if w * A1[j] > lim:
            break
        dfs19(j + 1, w * A1[j], math.lcm(l, L1[A1[j]]), k + 1, lim)
dfs19(0, 1, 1, 0, 10 ** 19 // 1093 ** 2)
m1 = len(W19)
m2 = sum(1 for w in W2 if 3511 ** 2 * w < 10 ** 19)   # needs w < 8.1e11: inside the list below 10^12
check(f"below 10^19: {m1} (ratio 1093, from the primes alone) + {m2} (ratio 3511) = {m1+m2}", m1 + m2 == G["below_1e19"]["total"] == 235)

B64 = G["below_2^64"]
A2s = sorted(q for q in A2 if q <= 2 ** 64 // 3511 ** 2)
W3 = []
def dfs3(i, w, l, k, lim):
    if k >= 2 and w % math.lcm(1755, l) == 1:
        W3.append(w)
    for j in range(i, len(A2s)):
        if w * A2s[j] > lim:
            break
        dfs3(j + 1, w * A2s[j], math.lcm(l, L2[A2s[j]]), k + 1, lim)
dfs3(0, 1, 1, 0, 2 ** 64 // 3511 ** 2)
W3.sort()
ok = W3[:len(W2)] == W2 and W3[len(W2):] == B64["ratio3511_extra_w_above_1e12"]
ok &= all(fermat(w) and fermat(3511 * w) and fermat(3511 ** 2 * w) for w in W3)

W64 = []
def dfs64(i, w, l, k, lim):
    if k >= 2 and w % math.lcm(364, l) == 1:
        W64.append(w)
    for j in range(i, len(A1)):
        if w * A1[j] > lim:
            break
        dfs64(j + 1, w * A1[j], math.lcm(l, L1[A1[j]]), k + 1, lim)
dfs64(0, 1, 1, 0, 2 ** 64 // 1093 ** 2)
check(f"below 2^64: {len(W64)} trios with ratio 1093 + {len(W3)} with ratio 3511 = {len(W64)+len(W3)} (all pass Fermat tests)", ok and len(W64) + len(W3) == B64["total"] == 259)

# Is a prime below 2.2e11 missing from the factorisation of 2^3510-1?  If not, the 41 ratio-3511 trios are all.
def divisors(n):
    return [d for d in range(1, n + 1) if n % d == 0]
def mobius(n):
    m, p = 1, 2
    while p * p <= n:
        if n % p == 0:
            n //= p
            if n % p == 0:
                return 0
            m = -m
        p += 1
    return -m if n > 1 else m
def cyclo2(n):                          # the cyclotomic number Phi_n(2); 2^3510-1 is the product over n | 3510
    num = den = 1
    for d in divisors(n):
        mu = mobius(n // d)
        if mu == 1:
            num *= 2 ** d - 1
        elif mu == -1:
            den *= 2 ** d - 1
    return num // den
def exact_order(q, e):
    return pow(2, e, q) == 1 and all(pow(2, e // r, q) != 1 for r in (2, 3, 5, 13) if e % r == 0)
PRP = [int(x) for x in R2["unproven_probable_primes"]]
proven = [p for p, e in F2 if p not in PRP]
ok = set(A2) == {p for p, e in F2} - {3, 3511}          # 3 and 3511 can never divide w
for d in divisors(3510):
    R = cyclo2(d)
    for p in proven:
        while R % p == 0:
            R //= p
    ok &= R == math.prod(N for N in PRP if exact_order(N, d))
check("each probable-prime factor sits in Phi_e(2) for its order e, so all its prime factors q have q = 1 (mod e)", ok)
small_ok = True                      # the part of the C++ search below 3e7, redone here
known = {p for p, e in F2}
for e, qs in B64["primes_found_by_search"].items():
    e = int(e); s = 2 * e if e % 2 else e
    sm = [q for q in range(1 + s, 3 * 10 ** 7, s) if pow(2, e, q) == 1 and all(pow(2, e // r, q) != 1 for r in (2, 3, 5, 13) if e % r == 0) and mr13(q)]
    small_ok &= all(q in known for q in sm) and set(sm) <= set(qs) and all(q in known for q in qs)
check("the sieve search, redone here below 3*10^7, finds only primes already in the factorisation", small_ok)
TD = B64["trial_division"]                # method 2: trial division of the probable primes themselves (trialdiv.cpp)
def candidates(e, bound):                 # q = 1 (mod e or 2e), and q = +-1 (mod 8) exactly when (q-1)/e is even
    step = e if e % 2 == 0 else 2 * e
    return [q for q in range(1 + step, bound, step) if ((q % 8) in (1, 7)) == (((q - 1) // e) % 2 == 0)]
ok = agree = True
for e_str, hits in TD["divisors_found"].items():
    e = int(e_str)
    Re = math.prod(N for N in PRP if exact_order(N, e))
    ok &= hits == [] and not any(Re % q == 0 for q in candidates(e, 10 ** 8))          # redone here below 10^8
    ctrl = TD["control_primes_dividing_Phi_e"][e_str]
    Phi = cyclo2(e)
    ok &= [q for q in candidates(e, 10 ** 8) if Phi % q == 0 and mr13(q)] == [q for q in ctrl if q < 10 ** 8]
    agree &= ctrl == [q for q in B64["primes_found_by_search"][e_str] if q < TD["control_bound"]]
check("trial division: no q below 2.2*10^11 of the right form divides the ten probable primes (stored C++ result; redone here below 10^8)", ok)
check("two different searches agree (stored results of the sieve over orders and of the trial-division control run), so no prime is missing: exactly 41", agree)

# ---------------------------------------------------------------- 9. small Poulet numbers by brute force
LIM = 3 * 10 ** 6
sieve = bytearray([1]) * LIM
sieve[0:2] = b"\x00\x00"
for i in range(2, int(LIM ** 0.5) + 1):
    if sieve[i]:
        sieve[i * i::i] = bytes(len(range(i * i, LIM, i)))
P = [n for n in range(9, LIM, 2) if not sieve[n] and pow(2, n - 1, n) == 1]
cnt = D["poulet_count_below_10^k"]["count"]
check(f"brute force: {len(P)} Poulet numbers below 3*10^6; counts below 10^3..10^6 = {cnt[:4]} (OEIS A055550)", [sum(1 for x in P if x < 10 ** k) for k in range(3, 7)] == cnt[:4])
check("no three consecutive Poulet numbers below 3*10^6 are evenly spaced", all(P[i + 1] - P[i] != P[i + 2] - P[i + 1] for i in range(len(P) - 2)))
x, y, z = D["consecutive"]["tightest_triples_below_1e12"][0]
i = P.index(x)
ok = P[i + 1] == y and P[i + 2] == z and min(P[j + 2] - P[j] for j in range(len(P) - 2)) == z - x
check(f"tightest flock: {x}, {y}, {z} are consecutive Poulet numbers, span {z-x}, the smallest span below 3*10^6", ok)
x, y, z = D["consecutive"]["closest_calls"][0]["triple"]
between = [n for n in range(x + 2, z, 2) if n != y and pow(2, n - 1, n) == 1 and not mr13(n)]
check(f"closest call {x}, {y}, {z} (gaps {y-x} and {z-y}): all three are Poulet numbers, none lies between", all(fermat(t) and not mr13(t) for t in (x, y, z)) and not between)
ok = True
for ap in D["arithmetic_min_last_term"]:
    terms = [ap["first"] + i * ap["diff"] for i in range(ap["k"])]
    ok &= all(fermat(t) and not mr13(t) for t in terms)
check("the smallest-last-term arithmetic progressions of k = 3..7 Poulet numbers all consist of Poulet numbers", ok)
S = set(P)
ok = True
for ap in D["arithmetic_min_last_term"][:3]:            # minimality for k=3,4,5 (last term < 3*10^6)
    k, last = ap["k"], ap["first"] + (ap["k"] - 1) * ap["diff"]
    for c in P:
        if c >= last:
            break
        for b in P:
            if b >= c:
                break
            d = c - b
            if c - (k - 1) * d > 0 and all((c - i * d) in S for i in range(2, k)):
                ok = False
check("minimality for k = 3, 4, 5 confirmed by brute force", ok)

print(f"# {time.time()-T0:.1f} s; {FAILS} failure(s). Claims about all Poulet numbers below 10^12 rest on the published list (see README).")
sys.exit(1 if FAILS else 0)
