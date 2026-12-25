// beats.cpp - perfect rhythms: the beats 0..5n-1 on a line or on a circle are shared out among n drummers. Every drummer plays 5 strokes, spaced d beats
// apart, and is done within one round (4d < 5n); all spacings are different; every beat gets exactly one stroke. 5n <= 127.
//
// Residue rule: a spacing divisible by 5 keeps a drummer inside one class of beats mod 5, every other spacing visits each class once. Each class has n
// beats, so every class holds the same number u of drummers of the first kind.
// Search: at every node the legal starts of all unused spacings are computed (four spacings per AVX-512 register). A spacing without a legal start is
// dead, and only so many may die. A beat that nothing can cover ends the branch. We branch on the beat (or, when no spacing may die any more, on
// the spacing) with the fewest choices.
// Symmetry: D = largest spacing used. Circle: turn it so that D starts at beat 0. Line: mirror it so that D starts in the first half of its range.
//
// usage: beats line|loop n u all [part parts]          exhaustive: counts everything (parts split the first branching levels)
//        beats line|loop n u find seconds seed limit   random restarts, stops at the first solution
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <immintrin.h>
using namespace std; typedef uint64_t u64; typedef unsigned __int128 B; typedef __m512i Z;
enum { K = 5 };
static int n, N, L, U, G; static bool wrap, random_ = false; static B FULL, CLS[K]; static u64 MULT, nodes, sols, limit_ = ~0ULL, maxsol = ~0ULL; static double weight = 1, total = 0;
static int pick[64][2]; static B P[64][128]; static short from[128][64][K]; static int part = 0, parts = 1; static u64 cut;
struct Sh { Z i0, i1, c; __mmask8 m0, m1; };
static Sh back[16][K], backw[16][K], step[16], stepw[16]; static Z keep[16], Zfull; static __mmask8 multlane[16], twice[16];
static inline Z SHL(Z x, const Sh &s) { return _mm512_shldv_epi64(_mm512_maskz_permutexvar_epi64(s.m0, s.i0, x), _mm512_maskz_permutexvar_epi64(s.m1, s.i1, x), s.c); }
static inline Z SHR(Z x, const Sh &s) { return _mm512_shrdv_epi64(_mm512_maskz_permutexvar_epi64(s.m0, s.i0, x), _mm512_maskz_permutexvar_epi64(s.m1, s.i1, x), s.c); }
static Sh mk(const int *amount, bool left) { alignas(64) u64 a[8], b[8], c[8]; Sh s; s.m0 = s.m1 = 0; for (int l = 0; l < 4; l++) for (int i = 0; i < 2; i++) { int v = amount[l], q = v >> 6, w = 2 * l + i, p = left ? i - q : i + q, p1 = left ? p - 1 : p + 1; bool gone = v >= 128;
    a[w] = b[w] = 0; c[w] = v & 63; if (!gone && p >= 0 && p < 2) { s.m0 |= 1 << w; a[w] = 2 * l + p; } if (!gone && p1 >= 0 && p1 < 2) { s.m1 |= 1 << w; b[w] = 2 * l + p1; } }
  s.i0 = _mm512_load_si512(a); s.i1 = _mm512_load_si512(b); s.c = _mm512_load_si512(c); return s; }
static inline int ctz(B x) { u64 l = (u64)x; return l ? __builtin_ctzll(l) : 64 + __builtin_ctzll((u64)(x >> 64)); }
static inline int pop(B x) { return __builtin_popcountll((u64)x) + __builtin_popcountll((u64)(x >> 64)); }
static u64 s0 = 1, s1 = 88172645463325252ULL; static inline u64 rnd() { u64 a = s0, b = s1; s0 = b; a ^= a << 23; s1 = a ^ b ^ (a >> 17) ^ (b >> 26); return s1 + b; }
#define ADD(c0, c1, c2, x) { Z k0 = _mm512_and_si512(c0, x); c0 = _mm512_xor_si512(c0, x); Z k1 = _mm512_and_si512(c1, k0); c1 = _mm512_xor_si512(c1, k0); c2 = _mm512_or_si512(c2, k1); }
static inline void put(int k, int d, int a) { pick[k][0] = d; pick[k][1] = a; }
static bool verify() { int c[128] = {0}; u64 used = 0; for (int i = 0; i < n; i++) { int d = pick[i][0], a = pick[i][1]; if (used >> d & 1 || 4 * d >= N) return false; used |= 1ULL << d; for (int j = 0; j < K; j++) { int x = a + j * d; if (!wrap && x >= N) return false; c[x % N]++; } } for (int x = 0; x < N; x++) if (c[x] != 1) return false; return true; }
static void rec(int k, B F, u64 un, int spN, int spM, int cls) {
  nodes++; if (!F) { sols++; total += weight; if (sols <= 5) { printf("SOLUTION %s n=%d verified=%d:", wrap ? "loop" : "line", n, verify()); for (int i = 0; i < k; i++) printf(" %d:%d", pick[i][0], pick[i][1]); printf("\n"); fflush(stdout); } return; }
  if (nodes > limit_) return; if (k == 4 && parts > 1 && (int)(cut++ % parts) != part) return;
  alignas(64) B S[64]; B ok = 0; for (int c = 0; c < K; c++) if ((cls >> (3 * c) & 7) < U) ok |= CLS[c];
  Z f = _mm512_broadcast_i32x4(_mm_set_epi64x((u64)(F >> 64), (u64)F)), okz = _mm512_broadcast_i32x4(_mm_set_epi64x((u64)(ok >> 64), (u64)ok)), c0 = _mm512_setzero_si512(), c1 = c0, c2 = c0; u64 alive = 0;
  for (int g = G - 1; g >= 0; g--) { unsigned lanes = un >> (4 * g + 1) & 15; if (!lanes) continue; Z s = _mm512_and_si512(f, keep[g]);
    for (int j = 1; j < K; j++) { Z y = SHR(f, back[g][j]); if (wrap) y = _mm512_or_si512(y, SHL(f, backw[g][j])); s = _mm512_and_si512(s, y); }
    s = _mm512_mask_and_epi64(s, multlane[g], s, okz); s = _mm512_maskz_mov_epi64(twice[lanes], s); unsigned t = _mm512_test_epi64_mask(s, s); unsigned live = _pext_u32(t | t >> 1, 0x55); u64 dead = (u64)(lanes & ~live) << (4 * g + 1);
    if (dead) { un &= ~dead; spN -= __builtin_popcountll(dead & ~MULT); spM -= __builtin_popcountll(dead & MULT); if (spN < 0 || spM < 0) return; } alive |= (u64)live << (4 * g + 1); _mm512_store_si512(&S[4 * g], s);
    for (int j = 0;; j++) { ADD(c0, c1, c2, s); if (j == K - 1) break; Z y = SHL(s, step[g]); if (wrap) y = _mm512_and_si512(_mm512_or_si512(y, SHR(s, stepw[g])), Zfull); s = y; } }
  // add up the four lanes (c2 = "4 or more", sticky)
  alignas(64) B a0[4], a1[4], a2[4]; _mm512_store_si512(a0, c0); _mm512_store_si512(a1, c1); _mm512_store_si512(a2, c2); B x0 = a0[0], x1 = a1[0], x2 = a2[0]; for (int l = 1; l < 4; l++) { B k0 = x0 & a0[l]; x0 ^= a0[l]; B k1 = (x1 & a1[l]) | (k0 & (x1 | a1[l])); x1 ^= a1[l] ^ k0; x2 |= a2[l] | k1; }
  if (F & ~(x0 | x1 | x2)) return; B lo = F & ~x2, one = lo & x0 & ~x1, two = lo & x1 & ~x0, three = lo & x0 & x1; int x, need; if (one) x = ctz(one), need = 1; else if (two) x = ctz(two), need = 2; else if (three) x = ctz(three), need = 3; else x = ctz(F), need = 9;
  if (need > 1 && (!spN || !spM)) { int best = need, bi = -1; for (u64 q = alive; q; q &= q - 1) { int d = __builtin_ctzll(q); if ((MULT >> d & 1) ? spM : spN) continue; int c = pop(S[d - 1]); if (c < best) { best = c; bi = d; } }
    if (bi >= 0) { bool mu = MULT >> bi & 1; for (B s = S[bi - 1]; s; s &= s - 1) { int a = ctz(s); put(k, bi, a); rec(k + 1, F & ~P[bi][a], un & ~(1ULL << bi), spN, spM, mu ? cls + (1 << (3 * (a % K))) : cls); if (sols >= maxsol) return; } return; } }
  short od[320], oa[320]; int m = 0; for (u64 q = alive; q; q &= q - 1) { int d = __builtin_ctzll(q); B s = S[d - 1]; for (int j = 0; j < K; j++) { int a = from[x][d][j]; if (a >= 0 && (s >> a & 1)) { od[m] = d; oa[m++] = a; } } }
  if (random_) for (int i = m - 1; i > 0; i--) { int j = rnd() % (i + 1); short t = od[i]; od[i] = od[j]; od[j] = t; t = oa[i]; oa[i] = oa[j]; oa[j] = t; }
  for (int i = 0; i < m; i++) { int d = od[i], a = oa[i]; bool mu = MULT >> d & 1; put(k, d, a); rec(k + 1, F & ~P[d][a], un & ~(1ULL << d), spN, spM, mu ? cls + (1 << (3 * (a % K))) : cls); if (sols >= maxsol) return; }
}
int main(int c, char **v) {
  wrap = !strcmp(v[1], "loop"); n = atoi(v[2]); U = atoi(v[3]); random_ = !strcmp(v[4], "find"); N = K * n; L = (N - 1) / (K - 1); G = (L + 3) / 4; if (N > 127 || L > 60) return 1; FULL = (((B)1) << N) - 1; int nm = 0;
  for (int q = 0; q < K; q++) { CLS[q] = 0; for (int x = q; x < N; x += K) CLS[q] |= ((B)1) << x; } for (int d = K; d <= L; d += K) { MULT |= 1ULL << d; nm++; }
  for (int d = 1; d <= L; d++) for (int a = 0; a < N; a++) { P[d][a] = 0; for (int j = 0; j < K; j++) if (wrap || a + j * d < N) P[d][a] |= ((B)1) << ((a + j * d) % N); }
  for (int x = 0; x < N; x++) for (int d = 1; d <= L; d++) for (int j = 0; j < K; j++) { int a = x - j * d; from[x][d][j] = a >= 0 ? a : wrap ? a + N : -1; }
  for (int q = 0; q < 16; q++) { twice[q] = 0; for (int l = 0; l < 4; l++) if (q >> l & 1) twice[q] |= 3 << (2 * l); } { alignas(64) B z[4] = {FULL, FULL, FULL, FULL}; Zfull = _mm512_load_si512(z); }
  for (int g = 0; g < G; g++) { alignas(64) B z[4]; multlane[g] = 0; int s[4]; for (int l = 0; l < 4; l++) { int d = 4 * g + 1 + l; z[l] = K * d == N && wrap ? (((B)1) << d) - 1 : FULL; if (d % K == 0) multlane[g] |= 3 << (2 * l); } keep[g] = _mm512_load_si512(z);
    for (int j = 1; j < K; j++) { for (int l = 0; l < 4; l++) s[l] = j * (4 * g + 1 + l); back[g][j] = mk(s, false); for (int l = 0; l < 4; l++) { s[l] = N - s[l]; if (s[l] < 0) s[l] = 128; } backw[g][j] = mk(s, true); }
    for (int l = 0; l < 4; l++) s[l] = 4 * g + 1 + l; step[g] = mk(s, true); for (int l = 0; l < 4; l++) s[l] = N - s[l]; stepw[g] = mk(s, false); }
  int needN = n - K * U, needM = K * U, haveN = L - nm; if (needN < 0 || haveN < needN || nm < needM) { printf("%s n=%d u=%d: impossible, there are only %d + %d spacings for %d + %d drummers\n", v[1], n, U, haveN, nm, needN, needM); return 0; }
  auto t0 = chrono::steady_clock::now(); auto el = [&] { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); }; u64 un = ((1ULL << L) - 1) << 1; if (U == 0) un &= ~MULT;
  auto root = [&](u64 w, int D, int a) { bool mu = MULT >> D & 1; int sN = __builtin_popcountll(w & ~MULT) - (needN - !mu), sM = U ? __builtin_popcountll(w & MULT) - (needM - mu) : 0; if (sN < 0 || sM < 0 || (mu && !needM)) return; put(0, D, a); rec(1, FULL & ~P[D][a], w, sN, sM, mu ? 1 << (3 * (a % K)) : 0); };
  if (!random_) { if (c > 6) { part = atoi(v[5]); parts = atoi(v[6]); }
    for (int D = L; D >= 1; D--) { if (!(un >> D & 1)) continue; un &= ~(1ULL << D); if (wrap) { weight = 1; root(un, D, 0); } else { int last = N - 4 * D - 1; for (int a = 0; 2 * a <= last; a++) { weight = 2 * a == last ? 1 : 2; root(un, D, a); } }
      if (__builtin_popcountll(un & ~MULT) < needN || (U && __builtin_popcountll(un & MULT) < needM)) { bool mu = MULT >> D & 1; if (mu ? __builtin_popcountll(un & MULT) < needM : __builtin_popcountll(un & ~MULT) < needN) break; } }
    printf("%s n=%d u=%d part %d/%d: found %llu, counted with mirror images %.0f%s, nodes %llu, %.2f s\n", v[1], n, U, part, parts, (unsigned long long)sols, total, wrap ? " (up to turning)" : "", (unsigned long long)nodes, el()); return 0; }
  double secs = atof(v[5]); s0 = strtoull(v[6], 0, 10) * 0x9e3779b97f4a7c15ULL + 7; for (int i = 0; i < 20; i++) rnd(); u64 lim = (u64)atof(v[7]), sum = 0, tries = 0; maxsol = 1;
  while (!sols && el() < secs) { tries++; nodes = 0; limit_ = lim; int D; do D = 1 + rnd() % L; while (!(un >> D & 1)); root(un & ~(1ULL << D), D, wrap ? 0 : rnd() % (N - 4 * D)); sum += nodes; }
  printf("%s n=%d u=%d: %s after %llu tries, %.4g nodes, %.1f s\n", v[1], n, U, sols ? "FOUND" : "nothing", (unsigned long long)tries, (double)sum, el());
}
