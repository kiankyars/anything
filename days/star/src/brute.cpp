// brute.cpp -- plain depth-first count of normal magic stars {n/2}.  No tricks beyond bitmasks.
// Points: outer P_0..P_{n-1}, inner Q_0..Q_{n-1};  line i = {P_i, P_{i+2}, Q_i, Q_{i+1}},  sum 4n+2.
// Counts labelled stars with 1 at P_0 (n1) and with 1 at Q_0 (n2); each class (mod the 2n rotations and
// reflections) is counted exactly twice in one of them, so a(n) = (n1+n2)/2.
// usage: ./brute n1 n2 n3 ...
#include <cstdio>
#include <cstdlib>
#include <cstdint>
typedef uint64_t u64;
static int n, M; static int P[64], Q[64]; static u64 cnt; static u64 nodes;
static void rec(int i, u64 av) {           // lines 0..i-1 done; P_0..P_{i+1}, Q_0..Q_i placed
  nodes++;
  int c = M - P[i] - Q[i];
  if (i == n - 2) {                        // line n-2 = {P_{n-2}, P_0, Q_{n-2}, Q_{n-1}}
    int q = c - P[0];
    if (q < 1 || q > 2*n || !(av >> q & 1)) return;
    // line n-1 = {P_{n-1}, P_1, Q_{n-1}, Q_0}
    if (P[n-1] + P[1] + q + Q[0] == M) cnt++;
    return;
  }
  for (int q = 1; q <= 2*n; q++) if (av >> q & 1) {
    int p = c - q;
    if (p < 1 || p > 2*n || p == q || !(av >> p & 1)) continue;
    Q[i+1] = q; P[i+2] = p;
    rec(i+1, av & ~(1ull << q) & ~(1ull << p));
  }
}
int main(int argc, char** argv) {
  for (int a = 1; a < argc; a++) {
    n = atoi(argv[a]); M = 4*n + 2; u64 all = ((1ull << (2*n)) - 1) << 1;
    u64 r[2];
    nodes = 0;
    for (int t = 0; t < 2; t++) {
      cnt = 0;
      for (int x = 2; x <= 2*n; x++) for (int y = 2; y <= 2*n; y++) if (x != y) {
        if (t == 0) { P[0] = 1; P[1] = x; Q[0] = y; } else { Q[0] = 1; P[0] = x; P[1] = y; }
        rec(0, all & ~2ull & ~(1ull << x) & ~(1ull << y));
      }
      r[t] = cnt;
    }
    printf("n=%d n1=%llu n2=%llu a=%llu%s nodes=%llu\n", n, (unsigned long long)r[0], (unsigned long long)r[1],
           (unsigned long long)((r[0]+r[1])/2), (r[0]+r[1])%2 ? " ODD!" : "", (unsigned long long)nodes);
    fflush(stdout);
  }
}
