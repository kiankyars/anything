// budget.cpp : another complete count for all boards n >= 3, worked out separately from the other programs in this folder (it shares no code
// with them) and WITHOUT the recipe, the flip lemma or the cover count. It counts ALL placements, turned and mirrored copies included.
//
// Facts used (proof.md, sections 1 and 6):
// (1) 2n-2 queens with two hands each leave exactly 4 of the 6n-2 lines (rows, columns, diagonals) empty.
// (2) A budget for every t = 1..n-1. Write d = row-col and a = row+col-(n-1); then |d|+|a| = n-1-2*(distance to the edge). Call the diagonals with
//     |d| >= t or |a| >= n-t "outer for t": there are 2n of them and no square lies on two. So for the 2n-2 queens
//        (empty outer lines) = 2 + (surplus queens on outer lines) + (queens on no outer line),
//     and with 4 empty lines in all this leaves room for at most two surplus or "inner" queens for every single t.
// (3) A queen that already has two hands forbids all squares on her other rays; a square that sees three queens is forbidden.
// Method: take the line that still needs a queen and has the fewest free squares (outermost first), try each square, then "stays empty".
// (4) Memory: in how many ways a half filled board can be finished depends only on its free squares, the directions in which each of them already sees a
//     queen, and the queens that still miss a hand. Boards with the same future are counted once, so the coin flips cost (almost) nothing.
// (5) The pattern of occupied corners is fixed up to the 8 symmetries (6 cases with their weights).
// usage: budget n [log2 of the number of memory entries, default 22]
// for n > 64: g++ -O3 -march=native -DNMAX=128 -o budget128 budget.cpp && ulimit -s unlimited && ./budget128 66
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef uint8_t u8; typedef uint64_t u64; typedef unsigned __int128 u128;
#ifndef NMAX
#define NMAX 64
#endif
static const int SQ = NMAX * NMAX, LN = 6 * NMAX;
static const int DR[8] = {0, 1, 1, 1, 0, -1, -1, -1}, DC[8] = {1, 1, 0, -1, -1, -1, 0, 1}; // direction i+4 is opposite to direction i
static int n, N, squares, lines, padded;                 // N = 2n-2 queens
static int lineOf[SQ][4], kind[LN], level[LN], nearRim[LN];  // kind 0 row, 1 column, 2 difference, 3 sum; level = |d| or |a|
static u8 ad[SQ], inner[SQ];                             // |d| and n-1-|a| : the square is "inner" exactly for ad < t <= inner
static vector<int> onLine[LN], ray[SQ][8];

struct Board {
  u8 closed[SQ], sees[SQ], queen[SQ];                    // closed = no queen can be added here; sees = bit mask of directions with a queen
  u8 freeOn[LN], hit[LN], empty[LN]; signed char budget[NMAX + 1];
  int queens, empties, waiting; short wait[2 * NMAX];    // wait = queens that still miss a hand
  bool dead, newZero; int nNew; short newLine[8];
};
static inline int bits(int x) { return __builtin_popcount(x); }

static inline void spend(Board &b, int t0, int t1) { for (int t = t0; t <= t1; t++) { int v = --b.budget[t]; if (v < 0) b.dead = true; if (v == 0) b.newZero = true; } }
static void lineEmpty(Board &b, int l) {
  if (b.empty[l] || b.hit[l]) return;
  b.empty[l] = 1; if (++b.empties > 4) { b.dead = true; return; }
  // one empty line less in reserve for every t, but it counts for those t for which it is an outer line
  spend(b, kind[l] == 2 ? level[l] + 1 : 1, kind[l] == 3 ? n - 1 - level[l] : n - 1);
}
static inline void closeSq(Board &b, int c) {
  if (b.closed[c]) return;
  b.closed[c] = 1; for (int i = 0; i < 4; i++) { int l = lineOf[c][i]; if (--b.freeOn[l] == 0 && !b.hit[l]) lineEmpty(b, l); }
}
static void closeRays(Board &b, int q) { for (int d = 0; d < 8; d++) if (!(b.sees[q] >> d & 1)) for (int x : ray[q][d]) closeSq(b, x); }

static void put(Board &b, int c) {
  if (++b.queens > N) { b.dead = true; return; }
  spend(b, ad[c] + 1, inner[c]);
  if (b.hit[lineOf[c][2]]) spend(b, 1, ad[c]); else b.newLine[b.nNew++] = lineOf[c][2];
  if (b.hit[lineOf[c][3]]) spend(b, inner[c] + 1, n - 1); else b.newLine[b.nNew++] = lineOf[c][3];
  if (b.dead) return;
  for (int i = 0; i < 4; i++) b.hit[lineOf[c][i]]++;
  b.queen[c] = 1; closeSq(b, c); b.wait[b.waiting++] = c;
  for (int d = 0; d < 8; d++) {
    int back = d ^ 4;
    for (int x : ray[c][d]) {
      if (b.sees[x] >> back & 1) break;                  // x and everything behind it already saw a queen in this direction
      b.sees[x] |= 1 << back; int k = bits(b.sees[x]);
      if (b.queen[x]) { if (k > 2) { b.dead = true; return; } if (k == 2) closeRays(b, x); break; }
      if (k > 2) closeSq(b, x);
    }
    if (b.dead) return;
  }
  int k = bits(b.sees[c]); if (k > 2) b.dead = true; else if (k == 2) closeRays(b, c);
}

static void settle(Board &b) {                           // close all squares for which some budget is too small; look for queens that cannot get two hands
  int z[NMAX + 1];                                       // z[t] = number of exhausted budgets up to t
  while (!b.dead && (b.newZero || b.nNew)) {
    z[0] = 0; for (int t = 1; t < n; t++) z[t] = z[t - 1] + (b.budget[t] == 0);
    bool all = b.newZero; b.newZero = false; int k = b.nNew; short ls[8]; memcpy(ls, b.newLine, sizeof ls); b.nNew = 0;
    if (!z[n - 1]) break;
    auto test = [&](int c) { int p = z[ad[c]], q = z[inner[c]];
      if (q > p || (p && b.hit[lineOf[c][2]]) || (z[n - 1] > q && b.hit[lineOf[c][3]])) closeSq(b, c); };
    if (all) { for (int c = 0; c < squares && !b.dead; c++) if (!b.closed[c]) test(c); }
    else for (int i = 0; i < k; i++) for (int c : onLine[ls[i]]) if (!b.closed[c] && !b.dead) test(c);
  }
  if (b.dead) return;
  int j = 0;
  for (int i = 0; i < b.waiting; i++) {
    int q = b.wait[i], need = 2 - bits(b.sees[q]); if (need <= 0) continue;
    b.wait[j++] = q;
    for (int d = 0; d < 8 && need > 0; d++) if (!(b.sees[q] >> d & 1)) for (int x : ray[q][d]) if (!b.closed[x]) { need--; break; }
    if (need > 0) { b.dead = true; return; }
  }
  b.waiting = j;
}

static u128 futureOf(const Board &b) {                   // 128 bit fingerprint of everything the future depends on
  u8 a[SQ]; for (int c = 0; c < padded; c++) a[c] = b.closed[c] ? 0xFF : b.sees[c];
  for (int i = 0; i < b.waiting; i++) { int q = b.wait[i], s = b.sees[q]; if (bits(s) < 2) a[q] = s ? (u8)~s : 0x0F; }
  u64 h1 = 0x9E3779B97F4A7C15ull ^ b.queens, h2 = 0xC2B2AE3D27D4EB4Full + b.queens * 0x100000001B3ull;
  for (int i = 0; i < padded / 8; i++) {
    u64 w; memcpy(&w, a + 8 * i, 8);
    u128 p = (u128)(h1 ^ w) * 0xD6E8FEB86659FD93ull, q = (u128)(h2 + w) * 0xE7037ED1A0B428DBull;
    h1 = (u64)p ^ (u64)(p >> 64) ^ 0xA0761D6478BD642Full * (i + 1); h2 = ((u64)q ^ (u64)(q >> 64)) + 0x8EBC6AF09C88C6E3ull * (i + 1); h2 = h2 << 23 | h2 >> 41;
  }
  return (u128)h1 << 64 | h2;
}
static bool finished(const Board &b) { for (int i = 0; i < b.waiting; i++) if (bits(b.sees[b.wait[i]]) != 2) return false; return b.queens == N; } // two hands each

struct Entry { u64 a, b, ways; };
static Entry *memory; static u64 mask, steps = 0;

static u64 count(Board &b) {                             // number of ways to finish b
  int best; bool mayStayEmpty;
  for (;;) {
    steps++; if (b.queens == N) return finished(b);       // all queens are on the board: is it a dance?
    int lo[NMAX + 1], hi[NMAX + 2]; lo[0] = hi[n] = 9;     // smallest budget up to t / from t on
    for (int t = 1; t < n; t++) lo[t] = min(lo[t - 1], (int)b.budget[t]);
    for (int t = n - 1; t > 0; t--) hi[t] = min(hi[t + 1], (int)b.budget[t]);
    int cost = 1 << 30; best = -1; mayStayEmpty = false; bool forced = false;
    for (int l = 0; l < lines; l++) if (!b.hit[l] && !b.empty[l]) {
      if (1000 * b.freeOn[l] + nearRim[l] >= cost) continue;
      bool e = b.empties < 4 && (kind[l] < 2 ? lo[n - 1] : kind[l] == 2 ? hi[level[l] + 1] : lo[n - 1 - level[l]]) >= 1;
      if (b.freeOn[l] == 1 && !e) { best = l; forced = true; break; }
      int v = 1000 * (b.freeOn[l] + e) + nearRim[l]; if (v < cost) { cost = v; best = l; mayStayEmpty = e; }
    }
    if (best < 0) {                                      // every line has a queen or is empty: at most one more queen can be missing
      u64 w = 0; if (b.queens == N - 1) for (int c = 0; c < squares; c++) if (!b.closed[c]) { Board t = b; put(t, c); w += !t.dead && finished(t); }
      return w;
    }
    if (!forced) break;
    int c = -1; for (int x : onLine[best]) if (!b.closed[x]) { c = x; break; }
    put(b, c); if (!b.dead) settle(b); if (b.dead) return 0;
  }
  u128 key = futureOf(b); u64 k1 = (u64)(key >> 64), k2 = (u64)key; Entry &e = memory[(k1 ^ k2 * 0x9E3779B97F4A7C15ull) & mask];
  if (e.a == k1 && e.b == k2) return e.ways;
  u64 w = 0; Board rest = b;
  for (int c : onLine[best]) if (!b.closed[c]) {
    if (rest.dead) break;
    if (rest.closed[c]) continue;
    Board t = rest; put(t, c); if (!t.dead) settle(t); if (!t.dead) w += count(t);
    closeSq(rest, c); if (!rest.dead) settle(rest);      // from now on: no queen on c
  }
  if (mayStayEmpty && !rest.dead) w += count(rest);      // now the whole line is closed
  e.a = k1; e.b = k2; e.ways = w; return w;
}

int main(int argc, char **argv) {
  n = argc > 1 ? atoi(argv[1]) : 9; int lg = argc > 2 ? atoi(argv[2]) : 22;
  if (n < 3 || n > NMAX) { printf("3 <= n <= %d please\n", NMAX); return 1; }
  N = 2 * n - 2; squares = n * n; lines = 6 * n - 2; padded = (squares + 7) / 8 * 8; int m = n - 1;
  static Board start; vector<int> depth(squares);
  for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) {
    int s = r * n + c, d = r - c, a = r + c - m, L[4] = {r, n + c, 2 * n + d + m, 4 * n - 1 + a + m};
    ad[s] = abs(d); inner[s] = m - abs(a); depth[s] = min(min(r, c), min(m - r, m - c));
    for (int i = 0; i < 4; i++) { lineOf[s][i] = L[i]; onLine[L[i]].push_back(s); }
    for (int k = 0; k < 8; k++) for (int x = r + DR[k], y = c + DC[k]; x >= 0 && y >= 0 && x < n && y < n; x += DR[k], y += DC[k]) ray[s][k].push_back(x * n + y);
  }
  for (int l = 0; l < lines; l++) {
    kind[l] = l < n ? 0 : l < 2 * n ? 1 : l < 4 * n - 1 ? 2 : 3;
    level[l] = kind[l] == 2 ? abs(l - 2 * n - m) : kind[l] == 3 ? abs(l - (4 * n - 1) - m) : 0;
    int o = kind[l] < 2 ? min(l % n, m - l % n) : min(level[l], m - level[l]); nearRim[l] = o;
    sort(onLine[l].begin(), onLine[l].end(), [&](int p, int q) { return depth[p] != depth[q] ? depth[p] < depth[q] : p < q; });
    start.freeOn[l] = onLine[l].size();
  }
  memset(start.closed + squares, 1, SQ - squares); for (int t = 1; t < n; t++) start.budget[t] = 2;   // 4 empty lines in reserve, minus 2
  mask = (1ull << lg) - 1; memory = (Entry *)calloc(mask + 1, sizeof(Entry));
  int corner[4] = {0, m, m * n, m * n + m}, pattern[6][5] = {{0, 0, 0, 0, 1}, {1, 0, 0, 0, 4}, {1, 1, 0, 0, 4}, {1, 0, 0, 1, 2}, {1, 1, 1, 0, 4}, {1, 1, 1, 1, 1}};
  u64 total = 0;
  for (auto &p : pattern) {
    Board b = start; for (int i = 0; i < 4; i++) if (p[i] && !b.dead) put(b, corner[i]);
    for (int i = 0; i < 4; i++) if (!p[i] && !b.dead) closeSq(b, corner[i]);
    if (!b.dead) settle(b);
    if (!b.dead) total += p[4] * count(b);
  }
  u64 f = n % 2 ? 3 * (1ull << (n - 3) / 2) - n : n >= 8 ? (1ull << (n - 8) / 2) + 1 : 0;
  printf("n=%d placements=%llu", n, (unsigned long long)total);
  if (n >= 5) printf(" = 8*%llu%s", (unsigned long long)total / 8, total % 8 ? " + REST" : "");
  if (f) printf(" formula=%llu %s", (unsigned long long)f, total == 8 * f ? "MATCH" : "DIFFERENT");
  printf(" steps=%llu\n", (unsigned long long)steps); return f && total != 8 * f;
}
