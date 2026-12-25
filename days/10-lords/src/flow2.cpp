// flow2.cpp : a second test, written separately from flow.cpp and only from the definition of the leap.
//   g++ -O3 -march=native -o flow2 flow2.cpp ;  ./flow2 12 348       (n = 12, all even lengths up to 348)
//   ./flow2 6 76 show                                                 (also prints how many leaps are missing)
// Question: can every square of the (2n+1) x N hall get exactly two leaps (a "pairing")?  The squares are coloured like a chessboard
// and each leap changes the colour.  Max flow: every dark square sends 2, every light square takes 2, every leap carries at most 1.
// A hall of length N lies inside one of length N+2, so each flow is continued instead of started again.
// When the flow falls short, the minimum cut is recounted from scratch: a set of dark squares that need more leap-ends than
// their neighbours have seats.  So every "impossible" below is certified, not just reported.
#include <bits/stdc++.h>
using namespace std;
int n, W, N;                        // hall W = 2n+1 wide (x), N long (y); square (x,y) has number y*W+x
int DX[8], DY[8];                   // the eight leaps; leap 7-m is the reverse of leap m
vector<unsigned char> used;         // bit m: leap m is used here (kept at both ends)
vector<int> dist_, it_;
bool inside(int x, int y) { return x >= 0 && x < W && y >= 0 && y < N; }
bool dark(int v) { return ((v / W + v % W) & 1) == 0; }
int deg(int v) { return __builtin_popcount(used[v]); }
template <class F> void each(int v, F f) { for (int m = 0; m < 8; m++) { int x = v % W + DX[m], y = v / W + DY[m]; if (inside(x, y)) f(m, y * W + x); } }
bool bfs() {
  fill(dist_.begin(), dist_.end(), -1); vector<int> q; bool found = false;
  for (int v = 0; v < W * N; v++) if (dark(v) && deg(v) < 2) { dist_[v] = 0; q.push_back(v); }
  for (size_t h = 0; h < q.size(); h++) {
    int v = q[h]; bool d = dark(v);
    if (!d && deg(v) < 2) found = true;
    each(v, [&](int m, int w) { if (d != bool(used[v] >> m & 1) && dist_[w] < 0) { dist_[w] = dist_[v] + 1; q.push_back(w); } });
  }
  return found;
}
bool dfs(int v) {
  bool d = dark(v);
  if (!d && deg(v) < 2) return true;
  for (int &m = it_[v]; m < 8; m++) {
    int x = v % W + DX[m], y = v / W + DY[m], w = y * W + x;
    if (!inside(x, y) || d == bool(used[v] >> m & 1) || dist_[w] != dist_[v] + 1) continue;
    if (dfs(w)) { used[v] ^= 1 << m; used[w] ^= 1 << (7 - m); return true; }
  }
  return false;
}
int main(int argc, char **argv) {
  n = atoi(argv[1]); int top = atoi(argv[2]); bool show = argc > 3; W = 2 * n + 1;
  int a[4] = {n, n, n + 1, n + 1}, b[4] = {n + 1, -(n + 1), n, -n};
  for (int i = 0; i < 4; i++) { DX[i] = a[i]; DY[i] = b[i]; DX[7 - i] = -a[i]; DY[7 - i] = -b[i]; }
  used.assign(W * top, 0); dist_.assign(W * top, -1); it_.assign(W * top, 0);
  bool same = true; vector<int> no;
  for (N = 2; N <= top; N += 2) {
    while (bfs()) { fill(it_.begin(), it_.end(), 0); for (int v = 0; v < W * N; v++) if (dark(v)) while (deg(v) < 2 && dfs(v)) {} }
    long missing = 0; for (int v = 0; v < W * N; v++) if (dark(v)) missing += 2 - deg(v);
    if (missing) {
      long need = 0, seats = 0;                              // recount the cut
      for (int v = 0; v < W * N; v++) {
        if (dark(v)) need += 2 * (dist_[v] >= 0);
        else { int c = 0; each(v, [&](int, int w) { c += dist_[w] >= 0; }); seats += min(2, c); }
      }
      if (need <= seats) { printf("cut does not prove it?! N=%d\n", N); return 1; }
      no.push_back(N); if (show) printf("  length %d: %ld leaps missing\n", N, missing);
    } else for (int v = 0; v < W * N; v++) { int c = 0; each(v, [&](int m, int w) { if (used[v] >> m & 1) c += used[w] >> (7 - m) & 1; });
      if (c != 2) { printf("bad pairing?! N=%d\n", N); return 1; } }
    bool proofA = N <= n * (2 * n + 1) || (2 * n * (n + 1) < N && N <= (n + 1) * (2 * n + 1));
    same &= proofA == (missing > 0);
  }
  printf("n=%d, %d wide, even lengths up to %d: no pairing for", n, W, top);
  for (size_t i = 0; i < no.size();) { size_t j = i; while (j + 1 < no.size() && no[j + 1] == no[j] + 2) j++; printf(" %d..%d", no[i], no[j]); i = j + 1; }
  printf("  %s\n", same ? "exactly as in proof A" : "NOT as in proof A");
  return !same;
}
