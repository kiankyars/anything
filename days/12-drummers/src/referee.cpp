// referee.cpp - an exhaustive counter for "n drummers, K strokes each, K*n beats", written from the definition alone as a
// check on the other programs here.  A drummer (d,a) hits a, a+d, ..., a+(K-1)d; all d differ; every beat is hit once.
//   mode L: beats on a line          mode R: circle, every drummer inside one round, (K-1)d < Kn
//   mode C: circle, 1 <= d <= Kn/2, the K hits differ, and of the steps whose K hits close up into a regular polygon only d = n
//   steps : all = every step of that mode, each used at most once;  free = only steps not divisible by K (K = 5: enough for n <= 20)
//           or a comma list
// usage: referee K n L|R|C all|free|d1,d2,... [-v] [-parts P p] [-fix d:a,d:a,...]        (K*n <= 127; AVX-512 with VBMI2 and VPOPCNTDQ)
//
// Method. For every step and every stroke number j there is one row of beats: bit b is set while the placement of that step
// whose stroke j falls on beat b is still possible.  Putting a drummer down removes all clashing placements with one AND per row
// (one precomputed row set per step, turned to the right start).  A bit-sliced adder then counts, for all beats at once, how many
// placements can still hit them; the search branches on the beat with the fewest, or on the step with the fewest starts when every
// step must be used.  Circle: when all steps are used, one drummer is turned to beat 0 and a second one is halved by the mirror; otherwise
// the smallest used step is turned to beat 0.  Each solution found is checked again beat by beat.
#include <immintrin.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <set>
#include <string>
#include <vector>
using namespace std;
typedef unsigned __int128 B; typedef __m512i Z; typedef uint64_t u64;
enum { GMAX = 24 };                                    // rows are stored in groups of 8: low words and high words apart
struct Rows { Z lo[GMAX], hi[GMAX]; };
static int K, n, N, M, G, GP, d_[64], sel[64], mirror_ = -1, parts = 1, part = 0, basek = 0;
static char mode; static bool forced, show = false; static B full;
static Z T[64][4][GMAX];                               // T[s]: rows that survive drummer (step s, start 0), written twice in a row (2N bits)
static B hit[64][128]; static int start_[GMAX * 8][128], step_[GMAX * 8]; static bool selfmirror[128];
static u64 nodes, found, ctr; static double weight, total;
static inline B bit(int b) { return (B)1 << b; }
static int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }
#define MAJ(a, b, c) _mm512_ternarylogic_epi64(a, b, c, 0xE8)
#define XOR(a, b, c) _mm512_ternarylogic_epi64(a, b, c, 0x96)

static void leaf() {                                   // re-check from the definition, then count with its symmetry weight
  B u = 0; set<int> st; double w = weight;
  for (int i = 0; i < n; i++) { int s = sel[i] >> 8, a = sel[i] & 255, d = d_[s]; st.insert(d);
    for (int j = 0; j < K; j++) { int x = a + j * d; if ((mode == 'L' && x >= N) || (u >> (x % N) & 1)) { puts("BAD"); exit(3); } u |= bit(x % N); }
    if (s == mirror_ && !selfmirror[a]) w *= 2; }
  if (u != full || (int)st.size() != n) { puts("BAD"); exit(3); }
  found++; total += w;
  if (show) { printf("loop"); for (int i = 0; i < n; i++) printf(" %d:%d", d_[sel[i] >> 8], sel[i] & 255); puts(""); fflush(stdout); }
}
static void rec(int k, B F, const Rows &A, u64 used);
static inline void put(int k, int s, int a, B F, const Rows &A, u64 used) {
  Rows C; int t = N - a, w = t >> 6; Z c = _mm512_set1_epi64(t & 63); const Z *q0 = T[s][w], *q1 = T[s][w + 1], *q2 = w < 2 ? T[s][w + 2] : q1;
  for (int g = 0; g < G; g++) { C.lo[g] = _mm512_and_si512(A.lo[g], _mm512_shrdv_epi64(q0[g], q1[g], c)); C.hi[g] = _mm512_and_si512(A.hi[g], _mm512_shrdv_epi64(q1[g], q2[g], c)); }
  for (int g = G; g < GP; g++) C.lo[g] = C.hi[g] = _mm512_setzero_si512();
  sel[k] = s << 8 | a; rec(k + 1, F & ~hit[s][a], C, used | 1ull << s);
}
static inline void tally(const Z *v, Z *p) {           // p[0..4] = binary digits of the number of set bits, column by column
  Z o = _mm512_setzero_si512(), t = o, f = o, e = o, x = o;
  for (int g = 0; g < GP; g += 4) { Z a = MAJ(o, v[g], v[g + 1]); o = XOR(o, v[g], v[g + 1]); Z b = MAJ(o, v[g + 2], v[g + 3]); o = XOR(o, v[g + 2], v[g + 3]);
    Z c = MAJ(t, a, b); t = XOR(t, a, b); Z c2 = _mm512_and_si512(f, c); f = _mm512_xor_si512(f, c); Z c3 = _mm512_and_si512(e, c2); e = _mm512_xor_si512(e, c2); x = _mm512_or_si512(x, c3); }
  p[0] = o; p[1] = t; p[2] = f; p[3] = e; p[4] = x;
}
static void rec(int k, B F, const Rows &A, u64 used) {
  if (parts > 1 && k - basek == 3 && (int)(ctr++ % parts) != part) return;
  nodes++; if (k == n) { leaf(); return; }
  Z l[5], h[5], q[6], c = _mm512_setzero_si512(); tally(A.lo, l); tally(A.hi, h);
  for (int i = 0; i < 5; i++) { Z a = _mm512_unpacklo_epi64(l[i], h[i]), b = _mm512_unpackhi_epi64(l[i], h[i]); q[i] = XOR(a, b, c); c = MAJ(a, b, c); } q[5] = c;
  __m256i r[7], cy = _mm256_setzero_si256(); for (int i = 0; i < 6; i++) { __m256i a = _mm512_castsi512_si256(q[i]), b = _mm512_extracti64x4_epi64(q[i], 1); r[i] = _mm256_ternarylogic_epi64(a, b, cy, 0x96); cy = _mm256_ternarylogic_epi64(a, b, cy, 0xE8); } r[6] = cy;
  __m128i w[8], cz = _mm_setzero_si128(); for (int i = 0; i < 7; i++) { __m128i a = _mm256_castsi256_si128(r[i]), b = _mm256_extracti128_si256(r[i], 1); w[i] = _mm_ternarylogic_epi64(a, b, cz, 0x96); cz = _mm_ternarylogic_epi64(a, b, cz, 0xE8); } w[7] = cz;
  __m128i E = _mm_set_epi64x((long long)(u64)(F >> 64), (long long)(u64)F); int least = 0;     // empty beats with the fewest placements
  for (int i = 7; i >= 0; i--) { __m128i t = _mm_andnot_si128(w[i], E); if (_mm_testz_si128(t, t)) least |= 1 << i; else E = t; }
  if (!least) return;
  if (forced && least > 1) {                           // rows of stroke 0 = the possible starts of each step
    int bs = -1; for (int g = 0; 8 * g < M; g++) { unsigned lanes = M - 8 * g >= 8 ? 255 : (1u << (M - 8 * g)) - 1, un = lanes & ~(unsigned)(used >> (8 * g)) & 255; if (!un) continue;
      Z p = _mm512_add_epi64(_mm512_popcnt_epi64(A.lo[g]), _mm512_popcnt_epi64(A.hi[g])); int m = (int)_mm512_mask_reduce_min_epu64(un, p); if (!m) return;
      if (m < least) { least = m; bs = 8 * g + __builtin_ctz(_mm512_mask_cmpeq_epi64_mask(un, p, _mm512_set1_epi64(m))); } }
    if (bs >= 0) { u64 x[2] = {((const u64 *)&A.lo[bs >> 3])[bs & 7], ((const u64 *)&A.hi[bs >> 3])[bs & 7]}; for (int i = 0; i < 2; i++) for (; x[i]; x[i] &= x[i] - 1) put(k, bs, __builtin_ctzll(x[i]) + 64 * i, F, A, used); return; } }
  u64 e[2]; _mm_storeu_si128((__m128i *)e, E); int b = e[0] ? __builtin_ctzll(e[0]) : 64 + __builtin_ctzll(e[1]); const Z *v = b < 64 ? A.lo : A.hi, bm = _mm512_set1_epi64(1ull << (b & 63));
  for (int g = 0; g < G; g++) for (unsigned m = _mm512_test_epi64_mask(v[g], bm); m; m &= m - 1) { int row = 8 * g + __builtin_ctz(m); put(k, step_[row], start_[row][b], F, A, used); }
}
int main(int argc, char **argv) {
  if (argc < 5) { puts("usage: referee K n L|R|C all|free|d1,d2,... [-v] [-parts P p] [-fix d:a,...]"); return 1; }
  K = atoi(argv[1]); n = atoi(argv[2]); mode = argv[3][0]; string st = argv[4]; N = K * n; if (N > 127) return 1; full = bit(N) - 1; vector<int> S; vector<pair<int, int>> fix;
  for (int i = 5; i < argc; i++) { string a = argv[i]; if (a == "-v") show = true; else if (a == "-parts") { parts = atoi(argv[++i]); part = atoi(argv[++i]); } else if (a == "-fix") for (char *p = strtok(argv[++i], ","); p; p = strtok(0, ",")) { int d, x; sscanf(p, "%d:%d", &d, &x); fix.push_back({d, x}); } }
  auto polygon = [](int d) { return N / gcd(d, N) == K; };
  if (st == "all" || st == "free") { for (int d = 1; mode == 'C' ? 2 * d <= N : (K - 1) * d < N; d++) { if (st == "free" && d % K == 0) continue; if (mode == 'C' && (N / gcd(d, N) < K || (polygon(d) && d != n))) continue; if (!(polygon(d) && d == n)) S.push_back(d); }
    if ((mode == 'C' ? 2 * n <= N : (K - 1) * n < N) && !(st == "free" && n % K == 0)) S.push_back(n); }      // step n last: its starts repeat after n beats
  else for (char *p = strtok(argv[4], ","); p; p = strtok(0, ",")) S.push_back(atoi(p));
  M = S.size(); G = (K * M + 7) / 8; GP = (G + 3) / 4 * 4; forced = M == n; if (GP > GMAX) { puts("too many rows"); return 1; }
  if (M < n) { printf("K=%d n=%d mode %c: only %d steps, none\n", K, n, mode, M); return 0; }
  vector<vector<B>> base(M, vector<B>(K * M, 0));
  for (int s = 0; s < M; s++) { d_[s] = S[s]; for (int a = 0; a < N; a++) { hit[s][a] = 0; for (int j = 0; j < K; j++) hit[s][a] |= bit((a + j * S[s]) % N); } }
  for (int s = 0; s < M; s++) for (int j = 0; j < K; j++) for (int a = 0; a < N; a++) { int r = j * M + s, b = (a + j * S[s]) % N; step_[r] = s; start_[r][b] = a; for (int t = 0; t < M; t++) if (t != s && !(hit[s][a] & hit[t][0])) base[t][r] |= bit(b); }
  memset(T, 0, sizeof T); for (int t = 0; t < M; t++) for (int r = 0; r < K * M; r++) for (int b = 0; b < 2 * N; b++) if (base[t][r] >> (b % N) & 1) ((u64 *)&T[t][b >> 6][r >> 3])[r & 7] |= 1ull << (b & 63);
  auto legal = [&](int s, int a) { if (mode == 'L') return a + (K - 1) * S[s] < N; return !(polygon(S[s]) && a >= n); };
  auto begin = [&](auto ok) { Rows R; memset(&R, 0, sizeof R); for (int s = 0; s < M; s++) for (int a = 0; a < N; a++) if (legal(s, a) && ok(s, a)) for (int j = 0; j < K; j++) { int r = j * M + s, b = (a + j * S[s]) % N; ((u64 *)(b < 64 ? &R.lo[r >> 3] : &R.hi[r >> 3]))[r & 7] |= 1ull << (b & 63); } return R; };
  clock_t t0 = clock(); weight = 1;
  if (!fix.empty()) { B F = full; u64 used = 0; int k = 0; Rows R = begin([&](int s, int a) { for (auto &f : fix) { int t = 0; while (S[t] != f.first) t++; if (t == s || (hit[s][a] & hit[t][f.second])) return false; } return true; });
    for (auto &f : fix) { int t = 0; while (S[t] != f.first) t++; F &= ~hit[t][f.second]; used |= 1ull << t; sel[k++] = t << 8 | f.second; } basek = k; rec(k, F, R, used); }
  else if (mode == 'L') rec(0, full, begin([](int, int) { return true; }), 0);
  else if (forced && n > 1) { int s0 = polygon(S[M - 1]) && n > 1 ? 0 : M - 1; mirror_ = s0 ? s0 - 1 : 1; vector<char> can(N, 0);      // all steps used: turn, then mirror
    for (int a = 0; a < N; a++) { int m = (((K - 1) * (S[s0] - S[mirror_]) - a) % N + 4 * N) % N; if (polygon(S[mirror_])) m %= n; can[a] = a <= m; selfmirror[a] = a == m; }
    weight = N; basek = 1; put(0, s0, 0, full, begin([&](int s, int a) { return s != mirror_ || can[a]; }), 0); }
  else for (int s0 = 0; s0 + n <= M; s0++) { weight = polygon(S[s0]) ? n : N; if (n == 1) weight = 1; basek = 1; put(0, s0, 0, full, begin([&](int s, int) { return s >= s0; }), 0); }
  printf("K=%d n=%d mode %c, %d steps%s, part %d/%d: found %llu, total %.0f, nodes %llu, %.2f s\n", K, n, mode, M, forced ? " (all used)" : "", part, parts, (unsigned long long)found, total, (unsigned long long)nodes, (double)(clock() - t0) / CLOCKS_PER_SEC);
}
