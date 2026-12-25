# Second stage of data.json: python3 extras.py data.json SIEVE_DIR [b001567.txt]
#   SIEVE_DIR holds p_<e>.txt from  ./pspgen <2.2e11*(e+1)> e e 10  (primes above sqrt(X) whose order of 2 is e),
#   and prp.out/prp.err, ctrl.out from  ./trialdiv  run on the probable-prime part R_e (bound 2.2e11) and on
#   Phi_e(2) (bound 3e9, a positive control).
# Adds: counts below 10^19 and 2^64, the "no missing prime" evidence, toy examples, tight triples, notes.
import json, math, random, sys
from sympy import isprime
fn, sdir = sys.argv[1:3]
D = json.load(open(fn)); G = D["geometric"]; R1, R2 = G["ratio1093"], G["ratio3511"]
A1 = [int(q) for q in R1["allowed_primes"]]; L1 = {int(q): l for q, l in R1["orders"].items()}
A2 = [int(q) for q in R2["allowed_primes"]]; L2 = {int(q): l for q, l in R2["orders"].items()}
W2 = R2["w_up_to_1e12"]
def dfs_all(A, L, base, lim):                  # every w <= lim allowed by the factor rule
    A = sorted(q for q in A if q <= lim); W = []
    def go(i, w, l, k):
        if k >= 2 and w % math.lcm(base, l) == 1: W.append(w)
        for j in range(i, len(A)):
            if w * A[j] > lim: break
            go(j + 1, w * A[j], math.lcm(l, L[A[j]]), k + 1)
    go(0, 1, 1, 0); return sorted(W)
G["below_1e19"] = {"ratio1093": len(dfs_all(A1, L1, 364, 10**19 // 1093**2)),
                   "ratio3511": sum(1 for w in W2 if 3511**2 * w < 10**19)}
G["below_1e19"]["total"] = G["below_1e19"]["ratio1093"] + G["below_1e19"]["ratio3511"]
W3 = dfs_all(A2, L2, 1755, 2**64 // 3511**2); assert W3[:len(W2)] == W2
def exact_order(q, e): return pow(2, e, q) == 1 and all(pow(2, e // r, q) != 1 for r in (2, 3, 5, 13) if e % r == 0)
found = {}
for e, P1 in ((195, 6566583), (585, 11354295), (702, 12436238), (1170, 16050546), (1755, 19655025), (3510, 27792446)):
    s = e if e % 2 == 0 else 2 * e             # P1 = isqrt(X)+1 as printed by pspgen
    small = [q for q in range(1 + s, P1 + 1, s) if exact_order(q, e) and isprime(q)]
    big = [int(x) for x in open(f"{sdir}/p_{e}.txt")]
    found[str(e)] = sorted(set(small) | {q for q in big if exact_order(q, e)})
def read_td(path, skip):
    out = {}
    for line in open(path):
        lab, q = line.split(); out.setdefault(lab[skip:], []).append(int(q))
    return out
hits, ctrl = read_td(f"{sdir}/prp.out", 1), read_td(f"{sdir}/ctrl.out", 3)
tried = {l.split(":")[0][1:]: int(l.split(",")[1].split()[0]) for l in open(f"{sdir}/prp.err") if l.startswith("R")}
G["below_2^64"] = {"ratio1093": len(dfs_all(A1, L1, 364, 2**64 // 1093**2)), "ratio3511": len(W3),
  "ratio3511_extra_w_above_1e12": [w for w in W3 if w > 10**12],
  "search": "pspgen.cpp sieve: every prime q <= 2.2e11 whose order of 2 is 195, 585, 702, 1170, 1755 or 3510 (the orders of the 10 unproven factors) is already in the factorisation of 2^3510-1",
  "primes_found_by_search": found,
  "trial_division": {"bound": 220000000000,
     "method": "trialdiv.cpp: R_e = product of the probable primes of order e; every q <= bound with q = 1 (mod e), the right class mod 8 and no prime factor below 16384 (except q itself) is tried",
     "candidates_tried": tried, "divisors_found": {e: sorted(hits.get(e, [])) for e in found},
     "control_bound": 3000000000, "control_primes_dividing_Phi_e": {e: sorted(ctrl.get(e, [])) for e in found}}}
G["below_2^64"]["total"] = G["below_2^64"]["ratio1093"] + G["below_2^64"]["ratio3511"]
random.seed(20261225); samples = []           # random valid ratio-1093 trios for the toy (indices into allowed_primes)
while len(samples) < 24:
    S = [i for i in range(len(A1)) if random.random() < 0.5]
    if len(S) >= 2 and math.prod(A1[i] for i in S) % math.lcm(364, *[L1[A1[i]] for i in S]) == 1: samples.append(S)
R1["random_examples_prime_indices"] = samples
a = [int(x) for x in open(sys.argv[4])] if len(sys.argv) > 4 else None
if a:
    sp = sorted((a[i + 2] - a[i], a[i], a[i + 1], a[i + 2]) for i in range(len(a) - 2))[:5]
    D["consecutive"]["tightest_triples_below_1e12"] = [[x, y, z] for _, x, y, z in sp]
    D["consecutive"]["tightest_note"] = "three consecutive Poulet numbers with the smallest span (last minus first); 665281, 665333, 665401 has span 120"
for ap in D["arithmetic_min_last_term"]:
    if ap["k"] in (6, 7): ap["known"] = "primepuzzles.net Puzzle 170 (A. Jameel, April 2026), from the OEIS b-file"
D["first_8_term_progression"] = "no 8-term progression of Poulet numbers ends below 10^12 (asked in primepuzzles.net Puzzle 170)"
D["list_below_1e12_check"] = "all 101629 entries of the OEIS b-file (Pinch) pass the Fermat test and are composite; the count matches A055550(12), whose table is credited to Feitsma and Galway"
json.dump(D, open(fn, "w"), separators=(",", ":"))
print("below 1e19", G["below_1e19"], "below 2^64", {k: G["below_2^64"][k] for k in ("ratio1093", "ratio3511", "total")})
