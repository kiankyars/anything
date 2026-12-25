// direct.cpp -- an independent, deliberately plain check of the counts found by engine.cpp.
//   * lists the half walks with an ordinary depth-first search (no peeling, no reordering of rows),
//   * then compares EVERY first half with EVERY second half, 512 at a time, and adds up the pairs that share no row.
// usage: direct path a b            ways to ring a+b changes without repeating a row
//        direct loop a b [i0 i1]    ways that come home after a+b changes; the half-way rows x fall into 44 kinds (x, its inverse and
//                                   their mirror images count the same); only kinds i0..i1-1 are done, so that a long run can be split
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std; typedef unsigned __int128 u128; typedef uint64_t u64;
struct Set { u128 rows; u64 ways; };
static int nb[120][7]; static vector<string> name; static map<string,int> number;
static int kind_of[120];                                   // -1: row not wanted, else index of its list
static vector<vector<u128>> lists;

static void walk(int v, u128 seen, int left) {             // every walk of 'left' more changes; filed under its last row
  if (!left) { if (kind_of[v] >= 0) lists[kind_of[v]].push_back(seen & ~(u128)1 & ~((u128)1 << v)); return; }
  for (int t : nb[v]) if (!(seen >> t & 1)) walk(t, seen | (u128)1 << t, left - 1);
}
static void walk_open(int v, u128 seen, int left, vector<u128>& out) {
  if (!left) { out.push_back(seen & ~(u128)1); return; }
  for (int t : nb[v]) if (!(seen >> t & 1)) walk_open(t, seen | (u128)1 << t, left - 1, out);
}
static vector<Set> tally(vector<u128>& o) {                // equal sets of rows are kept once, with the number of ways
  sort(o.begin(), o.end()); vector<Set> r;
  for (u128 m : o) if (r.size() && r.back().rows == m) r.back().ways++; else r.push_back({m, 1});
  vector<u128>().swap(o); return r;
}
static u64 disjoint_pairs(const vector<Set>& A, const vector<Set>& B, bool same) {   // same: A = B, look at each pair of blocks once
  __m512i total = _mm512_setzero_si512(); size_t n = B.size(); u64 mw = 1; for (auto& s : B) mw |= s.ways;
  int planes = 64 - __builtin_clzll(mw); vector<array<unsigned char, 16>> el(A.size()); vector<int> len(A.size());
  for (size_t i = 0; i < A.size(); i++) for (int v = 0; v < 120; v++) if (A[i].rows >> v & 1) el[i][len[i]++] = v;
  for (size_t c = 0; c < n; c += 512) {
    alignas(64) u64 has[120][8] = {}, pl[40][8] = {};      // has[v] = which of these 512 sets contain row v;  pl = bits of the numbers of ways
    for (size_t j = c; j < min(n, c + 512); j++) { u64 bit = 1ull << (j & 63); int q = (j - c) >> 6;
      for (int v = 0; v < 120; v++) if (B[j].rows >> v & 1) has[v][q] |= bit;
      for (int p = 0; p < planes; p++) if (B[j].ways >> p & 1) pl[p][q] |= bit; }
    for (size_t i = same ? c : 0; i < A.size(); i++) {
      __m512i U = _mm512_setzero_si512(), s = U; for (int z = 0; z < len[i]; z++) U = _mm512_or_si512(U, _mm512_load_si512(has[el[i][z]]));
      for (int p = planes - 1; p >= 0; p--) s = _mm512_add_epi64(_mm512_add_epi64(s, s), _mm512_popcnt_epi64(_mm512_andnot_si512(U, _mm512_load_si512(pl[p]))));
      total = _mm512_add_epi64(total, _mm512_mullo_epi64(s, _mm512_set1_epi64(A[i].ways << (same && i >= c + 512)))); }
  }
  return _mm512_reduce_add_epi64(total);
}
int main(int argc, char** argv) {
  string p = "12345"; do { number[p] = name.size(); name.push_back(p); } while (next_permutation(p.begin(), p.end()));
  const int ch[7][2] = {{0, -1}, {1, -1}, {2, -1}, {3, -1}, {0, 2}, {0, 3}, {1, 3}};                      // which neighbouring pairs swap
  for (int v = 0; v < 120; v++) for (int k = 0; k < 7; k++) { string q = name[v]; for (int z : ch[k]) if (z >= 0) swap(q[z], q[z + 1]); nb[v][k] = number[q]; }
  string mode = argv[1]; int a = atoi(argv[2]), b = atoi(argv[3]); if (a > b) swap(a, b);
  if (mode == "path") {
    vector<u128> o; walk_open(0, 1, a, o); auto A = tally(o); walk_open(0, 1, b, o); auto B = tally(o);
    printf("path %d+%d: %zu x %zu sets, count %llu\n", a, b, A.size(), B.size(), (unsigned long long)disjoint_pairs(A, B, a == b)); return 0; }
  auto inverse = [&](const string& r) { string q = r; for (int i = 0; i < 5; i++) q[r[i] - '1'] = '1' + i; return q; };
  auto mirror = [&](const string& r) { string q = r; for (int i = 0; i < 5; i++) q[i] = '6' - (r[4 - i] - '0'); return q; };
  vector<vector<int>> kinds; vector<char> seen(120, 0);
  for (int x = 1; x < 120; x++) if (!seen[x]) { set<int> s = {x, number[inverse(name[x])], number[mirror(name[x])], number[mirror(inverse(name[x]))]}; for (int y : s) seen[y] = 1; kinds.push_back(vector<int>(s.begin(), s.end())); }
  int i0 = argc > 4 ? atoi(argv[4]) : 0, i1 = argc > 5 ? min(atoi(argv[5]), (int)kinds.size()) : kinds.size();
  fill(kind_of, kind_of + 120, -1); for (int i = i0; i < i1; i++) kind_of[kinds[i][0]] = i - i0;
  vector<vector<u128>> LA; lists.assign(i1 - i0, {}); walk(0, 1, a); LA.swap(lists); if (a != b) { lists.assign(i1 - i0, {}); walk(0, 1, b); }
  u64 T = 0; for (int i = i0; i < i1; i++) { auto A = tally(LA[i - i0]); u64 c; if (a == b) c = disjoint_pairs(A, A, true); else { auto B = tally(lists[i - i0]); c = disjoint_pairs(A, B, false); }
    printf("X %d %zu direct %d+%d=%llu\n", kinds[i][0], kinds[i].size(), a, b, (unsigned long long)c); fflush(stdout); T += c * kinds[i].size(); }
  printf("loop %d+%d, kinds %d..%d: weighted sum %llu\n", a, b, i0, i1 - 1, (unsigned long long)T);
}
