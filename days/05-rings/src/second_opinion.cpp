// second_opinion.cpp -- an independent recount of the extents on five bells made of k equal parts (k = 5 or 6).
// Written by a referee from the definition alone, before looking at the other programs in this folder.
//
// A block of L = 120/k changes is rung k times.  Let g be the row at the end of the first block.  All 120 rows appear once if
// and only if g has order k and the L rows of the first part lie in L different families {r, g r, g^2 r, ...}.
// Karp's idea: fix the group <g>, pick a set S of families, and count ALL walks of L changes from rounds that stay inside S and
// end in a row that generates the group.  Add these counts up with sign + or - according to the size of S: every walk that misses
// a family cancels, and only the walks that visit all L families survive.  No table of partial tours is needed, only 120 counters.
// All sums are taken modulo 2^64; the true results are far smaller, so they come out exactly.
//
// g++ -O3 -march=native -o second_opinion second_opinion.cpp        (AVX-512: eight sets S at a time)
//   ./second_opinion 5        all 6 groups, about 6 seconds each:  5987814904 each,  35926889424 together
//   ./second_opinion 6        all 10 groups, well under a second each: 2979152 each,  29791520 together
//   ./second_opinion 5 0 23   only group 0 and only single swaps (bit mask of allowed changes): 60576
#include <immintrin.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <set>
#include <vector>
using namespace std;
typedef unsigned long long u64;
typedef array<int, 5> Row;
static vector<Row> R;                                                                  // the 120 rows in alphabetical order
static int id(const Row& p) { return lower_bound(R.begin(), R.end(), p) - R.begin(); }
static int mul(int a, int b) {                                                         // first b (places), then a (bell names)
  Row r;
  for (int i = 0; i < 5; i++) r[i] = R[a][R[b][i]];
  return id(r);
}
int main(int argc, char** argv) {
  int k = argc > 1 ? atoi(argv[1]) : 5, only = argc > 2 ? atoi(argv[2]) : -1, allowed = argc > 3 ? strtol(argv[3], 0, 0) : 127;
  if (k != 5 && k != 6) return puts("k must be 5 or 6"), 1;
  Row p = {0, 1, 2, 3, 4};
  do R.push_back(p);
  while (next_permutation(p.begin(), p.end()));
  vector<int> change;                                                                  // every bell moves at most one place
  for (int g = 1; g < 120; g++) {
    bool ok = true;
    for (int i = 0; i < 5; i++) ok &= abs(R[g][i] - i) <= 1;
    if (ok) change.push_back(g);
  }
  if (change.size() != 7) return 1;
  vector<int> use;
  for (int c = 0; c < 7; c++)
    if (allowed >> c & 1) use.push_back(change[c]);
  static int next[120][7];
  int nc = use.size();
  for (int x = 0; x < 120; x++)
    for (int c = 0; c < nc; c++) next[x][c] = mul(x, use[c]);
  vector<vector<int>> groups;                                                          // groups[i][j] = g^j
  set<vector<int>> seen;
  for (int g = 1; g < 120; g++) {
    vector<int> h = {0};
    for (int q = g; q; q = mul(q, g)) h.push_back(q);
    auto s = h;
    sort(s.begin(), s.end());
    if ((int)h.size() == k && seen.insert(s).second) groups.push_back(h);
  }
  const int L = 120 / k;
  u64 total = 0;
  for (int gi = 0; gi < (int)groups.size(); gi++) {
    if (only >= 0 && gi != only) continue;
    static int left[6][120];                                                           // left[j][x] = g^j x
    for (int j = 0; j < k; j++)
      for (int x = 0; x < 120; x++) left[j][x] = mul(groups[gi][j], x);
    vector<vector<int>> family;                                                        // family 0 contains rounds
    vector<char> done(120, 0);
    for (int x = 0; x < 120; x++)
      if (!done[x]) {
        family.push_back({});
        for (int j = 0; j < k; j++) done[left[j][x]] = 1, family.back().push_back(left[j][x]);
      }
    if ((int)family.size() != L) return 1;
    // families 1, 2, 3 are switched on and off by the eight lanes, families 4..L-1 by the counter o
    const u64 lane[4] = {0xff, 0xAA, 0xCC, 0xF0};
    __m512i plus = _mm512_setzero_si512(), A[120], B[120];
    for (u64 o = 0; o < 1ull << (L - 4); o++) {
      int act[32], na = 0;
      for (int f = 0; f < L; f++)
        if (f < 4 || o >> (f - 4) & 1) act[na++] = f;
      for (int x = 0; x < 120; x++) A[x] = B[x] = _mm512_setzero_si512();
      A[0] = _mm512_set1_epi64(1);
      __m512i *a = A, *b = B;
      for (int step = 0; step < L / 2; step++) {                                       // walks of L/2 changes from rounds to x inside S
        for (int q = 0; q < na; q++)
          for (int x : family[act[q]]) {
            __m512i t = a[next[x][0]];
            for (int c = 1; c < nc; c++) t = _mm512_add_epi64(t, a[next[x][c]]);
            b[x] = _mm512_maskz_mov_epi64(act[q] < 4 ? lane[act[q]] : 0xff, t);
          }
        swap(a, b);
      }
      __m512i sum = _mm512_setzero_si512();                                            // glue: rounds -> x -> g^j, j prime to k
      for (int q = 0; q < na; q++)
        for (int x : family[act[q]]) {
          __m512i t = _mm512_setzero_si512();
          for (int j = 1; j < k; j++)
            if (gcd(j, k) == 1) t = _mm512_add_epi64(t, a[left[k - j][x]]);
          sum = _mm512_add_epi64(sum, _mm512_mullo_epi64(a[x], t));
        }
      plus = __builtin_popcountll(o) & 1 ? _mm512_sub_epi64(plus, sum) : _mm512_add_epi64(plus, sum);
    }
    u64 r[8], t = 0;
    _mm512_storeu_si512(r, plus);
    for (int l = 0; l < 8; l++) t += __builtin_popcount(l) & 1 ? -r[l] : r[l];
    if ((L - 1) & 1) t = -t;
    const Row& g = R[groups[gi][1]];
    printf("group %d (one part turns 12345 into %d%d%d%d%d or a power of it): %llu blocks\n", gi, g[0] + 1, g[1] + 1, g[2] + 1, g[3] + 1,
           g[4] + 1, t);
    fflush(stdout);
    total += t;
  }
  printf("together: %llu\n", total);
}
