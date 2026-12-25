# A069004: a(n) = number of s with 1 <= s < n such that n^2 + s^2 is prime.
# Conjecture (T. D. Noe, Feb 26 2007): "Let pi(n) be the prime counting function (A000720).
#   Then pi(n) >= a(n) >= pi(n)/5 for n>1, with the following equalities: ..."
# Result: DISPROVED. The upper bound pi(n) >= a(n) fails at n = 512720 = 2^4*5*13*17*29
#   (a(n) = 42666 > 42493 = pi(n)). Further failures: 544765 (45365 > 44930),
#   640900 (52368 > 52140), 2371330 = 2*5*13*17*29*37 (181405 > 174343, about 4 percent).
#   512720 is the smallest n found, but not proved to be the smallest one: below it only
#   those n were counted whose heuristic ratio (singular series) was above 0.93 (n < 400000) or 0.955 (n >= 400000).
# Everything is computed from the definition; primality by deterministic Miller-Rabin (valid below 3.4e14).
import sys
def isprime(n):
    if n < 2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2,3,5,7,11,13,17):
        x = pow(a, d, n)
        if x == 1 or x == n-1: continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
def a(n): return sum(1 for s in range(1, n) if (n*n+s*s) % 2 and isprime(n*n+s*s)) if n > 1 else 0
def pi(n):
    c = bytearray([1])*(n+1); c[0:2] = b"\0\0"
    for i in range(2, int(n**0.5)+1):
        if c[i]: c[i*i::i] = bytes(len(range(i*i, n+1, i)))
    return sum(c)
if __name__ == "__main__":
    print([a(n) for n in range(1, 35)])   # data: 0,1,1,1,2,2,1,3,1,4,2,1,4,3,...
    for n in ([int(x) for x in sys.argv[1:]] or [512720]):
        A, P = a(n), pi(n)
        print("n =", n, " a(n) =", A, " pi(n) =", P, " pi(n) >= a(n) is", P >= A)
