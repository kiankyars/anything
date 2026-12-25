// puzzles.cpp -- star puzzles with exactly one answer: take a random magic star, wipe numbers one by one as long as the
// answer stays unique (checked by complete search), and print clues + answer.
// usage: ./puzzles tries < stars.txt     (each line: n, the n tips, the n inner points; tries = attempts per star)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <random>
#include <algorithm>
typedef uint64_t u64; static int n, N, M; static int L[64][4]; static std::vector<int> on[64]; static long nodes, lim; static bool over;
static int solve(std::vector<int>& x, u64 free_, int want) {         // number of completions, stops at `want`
  if (++nodes > lim) { over = true; return want; }
  // forced moves
  int best = -1, bu = 9; std::vector<std::pair<int,int>> undo; bool bad = false, again = true; int res = 0;
  while (again && !bad) { again = false; best = -1; bu = 9;
    for (int i = 0; i < n && !bad; i++) { int u = 0, s = M, w = -1; for (int j = 0; j < 4; j++) { if (x[L[i][j]]) s -= x[L[i][j]]; else { u++; w = L[i][j]; } }
      if (u == 0) { if (s) bad = true; }
      else if (u == 1) { if (s < 1 || s > N || !(free_ >> s & 1)) bad = true; else { x[w] = s; free_ &= ~(1ull << s); undo.push_back({w, s}); again = true; } }
      else if (u < bu) { bu = u; best = i; } } }
  if (!bad) { if (best < 0) res = 1;
    else { int w = -1; for (int j = 0; j < 4; j++) if (!x[L[best][j]]) { w = L[best][j]; break; }
      for (u64 m = free_; m && res < want; m &= m - 1) { int v = __builtin_ctzll(m); x[w] = v; res += solve(x, free_ & ~(1ull << v), want - res); x[w] = 0; } } }
  for (auto& p : undo) x[p.first] = 0;
  return res;
}
int main(int argc, char** argv) {                                     // reads "n P... Q..." lines; argv[1] = tries per star
  int tries = atoi(argv[1]); std::mt19937 g(12); 
  while (scanf("%d", &n) == 1) { N = 2 * n; M = 4 * n + 2; std::vector<int> s(N); for (int& v : s) if (scanf("%d", &v) != 1) return 1;
    for (int i = 0; i < n; i++) { L[i][0] = i; L[i][1] = (i + 2) % n; L[i][2] = n + i; L[i][3] = n + (i + 1) % n; }
    std::vector<int> bestc; 
    for (int t = 0; t < tries; t++) { std::vector<int> x = s, ord(N); for (int i = 0; i < N; i++) ord[i] = i; std::shuffle(ord.begin(), ord.end(), g);
      for (int i : ord) { int v = x[i]; x[i] = 0; u64 f = 0; for (int z = 1; z <= N; z++) f |= 1ull << z; for (int z : x) if (z) f &= ~(1ull << z);
        nodes = 0; lim = 200000; over = false; std::vector<int> y = x; if (solve(y, f, 2) != 1 || over) x[i] = v; }
      int c = 0; for (int z : x) c += z > 0; int b = 0; for (int z : bestc) b += z > 0; if (bestc.empty() || c < b) bestc = x; }
    int c = 0; for (int z : bestc) c += z > 0; printf("%d %d |", n, c); for (int z : bestc) printf(" %d", z); printf(" |"); for (int z : s) printf(" %d", z); printf("\n"); fflush(stdout); }
}
