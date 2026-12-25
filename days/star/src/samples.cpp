// samples.cpp -- a handful of magic stars for each n: random beginning, exact completion, one completion picked at random.
// usage: ./samples how_many n1 n2 n3 ...
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <random>
typedef uint64_t u64; static int n, M, P[64], Q[64]; static std::vector<std::vector<int>> sol;
static void complete(int i, u64 av) {
  if (sol.size() > 200) return; int c = M - P[i] - Q[i];
  if (i == n - 2) { int q = c - P[0]; if (q >= 1 && q <= 2 * n && (av >> q & 1) && P[n-1] + P[1] + q + Q[0] == M) { Q[n-1] = q;
      std::vector<int> s(P, P + n); s.insert(s.end(), Q, Q + n); sol.push_back(s); } return; }
  for (u64 m = av; m; m &= m - 1) { int q = __builtin_ctzll(m), p = c - q; if (p < 1 || p > 2 * n || p == q || !(av >> p & 1)) continue;
    Q[i+1] = q; P[i+2] = p; complete(i + 1, av & ~(1ull << q) & ~(1ull << p)); }
}
int main(int argc, char** argv) {
  int want = atoi(argv[1]); std::mt19937_64 g(20261225);
  for (int a = 2; a < argc; a++) { n = atoi(argv[a]); M = 4 * n + 2; u64 all = ((1ull << (2 * n)) - 1) << 1; int R = n <= 9 ? 1 : n <= 12 ? 3 : n - 9; int got = 0;
    while (got < want) { int x = 2 + g() % (2 * n - 1), y = 2 + g() % (2 * n - 1); if (x == y) continue;
      if (got % 2 == 0) { P[0] = 1; P[1] = x; Q[0] = y; } else { Q[0] = 1; P[0] = x; P[1] = y; }
      u64 av = all & ~2ull & ~(1ull << x) & ~(1ull << y); bool ok = true;
      for (int i = 0; i < R && ok; i++) { int c = M - P[i] - Q[i]; std::vector<int> ch;
        for (int q = 1; q <= 2 * n; q++) { int p = c - q; if ((av >> q & 1) && p >= 1 && p <= 2 * n && p != q && (av >> p & 1)) ch.push_back(q); }
        if (ch.empty()) { ok = false; break; } int q = ch[g() % ch.size()]; Q[i+1] = q; P[i+2] = c - q; av &= ~(1ull << q) & ~(1ull << (c - q)); }
      if (!ok) continue; sol.clear(); complete(R, av); if (sol.empty()) continue; auto& s = sol[g() % sol.size()]; got++;
      printf("%d", n); for (int v : s) printf(" %d", v); printf("\n"); } }
}
