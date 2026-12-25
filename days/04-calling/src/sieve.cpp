// sieve.cpp -- throws out most of the networks that cannot work, before networks.cpp plays all courses of calls on the rest.
//
//   geng -c -q 17 19:19 r/m | ./sieve 6 | ./networks 6         (geng is part of nauty; r/m = part r of m)
//
// Follow one bird's news.  Every bird that hears it can pass it on, one friend per round.  Let G(k,w,from) be the most birds
// that w, who heard it from "from", can be responsible for in k more rounds, itself included, if no two chains of calls ever
// met.  With d other friends, w can use at most min(k,d) rounds, one friend in each, and the earlier the better:
//     G(k,w,from) = 1 + best choice of different friends y1, y2, ... of  G(k-1,y1,w) + G(k-2,y2,w) + ...
// For up to three friends the best choice is computed exactly, for more it is replaced by something that is never smaller
// (in every round the best friend, even if it is the same one twice).  So G is never too small, and a network in which some
// bird's news reaches fewer than all birds within T rounds even by this count is impossible.  Nothing else is thrown out.
// Then the first round: a bird whose news cannot reach everybody in T-1 rounds must be in a call at once, and a first call
// between v and w is only worth something if G(T-1,v,w) + G(T-1,w,v) is at least the number of birds.  If there is no set of
// disjoint calls of that kind which reaches every bird that must be in one, the network is impossible, too.
// The numbers of networks read and kept go to stderr.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using std::max;
static bool cover(unsigned must, unsigned free, const unsigned* a) {     // disjoint calls along a[] that reach every bird in must?
  if (!must) return true;
  int v = __builtin_ctz(must); for (unsigned x = must; x; x &= x - 1) { int u = __builtin_ctz(x); if (__builtin_popcount(a[u] & free) < __builtin_popcount(a[v] & free)) v = u; }
  for (unsigned x = a[v] & free; x; x &= x - 1) { unsigned z = ~(1u << v) & ~(x & -x); if (cover(must & z, free & z, a)) return true; }
  return false;
}
int main(int argc, char** argv) {
  const int T = atoi(argv[1]); static char line[256]; unsigned long long read = 0, kept = 0;
  static int deg[32], nb[32][32], back[32][32], G[9][32][33];          // back[w][i] = place of w in the list of its i-th friend
  while (fgets(line, sizeof line, stdin)) {
    const int n = line[0] - 63; const char* p = line + 1; int bit = 0; read++;
    memset(deg, 0, sizeof deg);
    for (int j = 1; j < n; j++) for (int i = 0; i < j; i++, bit++) if ((p[bit / 6] - 63) >> (5 - bit % 6) & 1) {
      nb[i][deg[i]] = j; nb[j][deg[j]] = i; back[i][deg[i]] = deg[j]; back[j][deg[j]] = deg[i]; deg[i]++; deg[j]++; }
    for (int w = 0; w < n; w++) for (int s = 0; s <= deg[w]; s++) G[0][w][s] = 1;
    bool ok = true;
    for (int k = 1; k <= T; k++) for (int w = 0; w < n; w++) { const int d = deg[w];
      for (int s = 0; s <= d; s++) {                                     // s = where the news came from; s = d means: it is w's own
        if (k == T && s < d) continue;                                   // only needed for the start
        int y[32], c = 0; for (int i = 0; i < d; i++) if (i != s) y[c++] = i;
        auto g = [&](int r, int i) { return k - r < 0 ? 0 : G[k - r][nb[w][i]][back[w][i]]; };       // friend i called in round r of the k
        int b = 0;
        if (c == 1) b = g(1, y[0]);
        else if (c == 2) b = max(g(1, y[0]) + g(2, y[1]), g(1, y[1]) + g(2, y[0]));
        else if (c == 3) { static const int P[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
          for (auto& q : P) b = max(b, g(1, y[q[0]]) + g(2, y[q[1]]) + g(3, y[q[2]])); }
        else for (int r = 1; r <= c && r <= k; r++) { int m = 0; for (int i = 0; i < c; i++) m = max(m, g(r, y[i])); b += m; }
        G[k][w][s] = 1 + b;
      }
      if (k == T && G[T][w][d] < n) { ok = false; break; } }
    if (ok) { unsigned must = 0, a[32];
      for (int v = 0; v < n; v++) { if (G[T - 1][v][deg[v]] < n) must |= 1u << v; a[v] = 0;
        for (int i = 0; i < deg[v]; i++) if (G[T - 1][v][i] + G[T - 1][nb[v][i]][back[v][i]] >= n) a[v] |= 1u << nb[v][i]; }
      ok = cover(must, (1u << n) - 1, a); }
    if (ok) { kept++; fputs(line, stdout); }
  }
  fprintf(stderr, "read %llu kept %llu\n", read, kept);
}
