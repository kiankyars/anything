// calm.cpp -- magic stars {n/2} whose tips hold exactly the n middle numbers n/2+1 .. 3n/2 (n even).  Plain search.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
typedef uint64_t u64; static int n, M, P[64], Q[64]; static u64 cnt; static int shown, want;
static void rec(int i, u64 ap, u64 aq) {
  int c = M - P[i] - Q[i];
  if (i == n - 2) { int q = c - P[0]; if (q >= 1 && q <= 2*n && (aq >> q & 1) && P[n-1] + P[1] + q + Q[0] == M) { cnt++; Q[n-1] = q;
      if (shown < want && cnt % 97 == 1) { shown++; printf("%d", n); for (int j = 0; j < n; j++) printf(" %d", P[j]); for (int j = 0; j < n; j++) printf(" %d", Q[j]); printf("\n"); } } return; }
  for (u64 m = aq; m; m &= m - 1) { int q = __builtin_ctzll(m), p = c - q; if (p < 1 || p > 2*n || !(ap >> p & 1)) continue;
    Q[i+1] = q; P[i+2] = p; rec(i + 1, ap & ~(1ull << p), aq & ~(1ull << q)); }
}
int main(int argc, char** argv) { want = atoi(argv[1]);
  for (int a = 2; a < argc; a++) { n = atoi(argv[a]); M = 4*n + 2; cnt = 0; shown = 0; u64 all = ((1ull << (2*n)) - 1) << 1, mid = ((1ull << n) - 1) << (n/2 + 1), out = all & ~mid; int k = n/2 + 1; P[0] = k;
    for (int x = 1; x <= 2*n; x++) if ((mid >> x & 1) && x != k) for (int y = 1; y <= 2*n; y++) if (out >> y & 1) { P[1] = x; Q[0] = y; rec(0, mid & ~(1ull << k) & ~(1ull << x), out & ~(1ull << y)); }
    printf("# n=%d middle numbers on the tips: labelled with P0=%d: %llu -> %llu stars\n", n, k, (unsigned long long)cnt, (unsigned long long)cnt/2); fflush(stdout); } }
