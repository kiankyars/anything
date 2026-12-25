// calm.cpp -- magic stars {n/2} whose tips hold n consecutive middle numbers.  Plain search.  usage: ./calm n1 n2 n3 ...
// n even: the tips are n/2+1 .. 3n/2.   n odd: there are two "middles", (n+1)/2 .. (3n-1)/2 and the same shifted by one;
// swapping x for 2n+1-x turns one kind into the other, so both must give the same count (a small self-check).
// Points: tips P_i, inner points Q_i (i mod n).  Line i = {P_i, P_{i+2}, Q_i, Q_{i+1}}, sum M = 4n+2.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
typedef uint64_t u64;
static int n, M, P[64], Q[64]; static u64 cnt;
static void rec(int i, u64 tips, u64 inner) {            // tips, inner: numbers still free for the two kinds of places
  int c = M - P[i] - Q[i];                               // line i still needs c = Q_{i+1} + P_{i+2}
  if (i == n - 2) {                                      // only Q_{n-1} is left; lines n-2 and n-1 must both be right
    int q = c - P[0]; if (q >= 1 && q <= 2 * n && (inner >> q & 1) && P[n-1] + P[1] + q + Q[0] == M) cnt++; return; }
  for (u64 m = inner; m; m &= m - 1) { int q = __builtin_ctzll(m), p = c - q; if (p < 1 || p > 2 * n || !(tips >> p & 1)) continue;
    Q[i+1] = q; P[i+2] = p; rec(i + 1, tips & ~(1ull << p), inner & ~(1ull << q)); }
}
int main(int argc, char** argv) {
  for (int a = 1; a < argc; a++) { n = atoi(argv[a]); M = 4 * n + 2;
    for (int lo = n / 2 + 1; lo <= n / 2 + 1 + n % 2; lo++) {
      u64 all = ((1ull << (2 * n)) - 1) << 1, mid = ((1ull << n) - 1) << lo, out = all & ~mid; cnt = 0; P[0] = lo;   // smallest tip first
      for (int x = lo + 1; x < lo + n; x++) for (int y = 1; y <= 2 * n; y++) if (out >> y & 1) {
        P[1] = x; Q[0] = y; rec(0, mid & ~(1ull << lo) & ~(1ull << x), out & ~(1ull << y)); }
      printf("n = %d, tips %d..%d: %llu stars\n", n, lo, lo + n - 1, (unsigned long long)cnt / 2); fflush(stdout); } }   // /2: two directions
}
