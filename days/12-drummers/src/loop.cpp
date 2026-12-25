// loop.cpp - perfect rhythmic LOOPS: the beats 0..Kn-1 stand on a circle; n drummers play K strokes each, evenly spaced (a, a+d, ..., a+(K-1)d mod Kn),
// every beat gets exactly one stroke, and no two drummers play the same rhythm at different moments: d and -d are the same rhythm, and so are all
// spacings of order K (they fill a whole coset of the subgroup of order K; only d = n is kept).
// Exhaustive search with look-ahead; N = Kn <= 64. Rotations and multiplications by units are used: only voices through beat 0 with one
// representative spacing per unit-orbit are tried at the root, with the right weight.
// usage: loop K n [list]     prints the labelled total T, and with "list" one line per solution found (not reduced)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <numeric>
#include <chrono>
using namespace std; typedef uint64_t u64;
static int K, n, N, D; static u64 FULL; static vector<int> ds; static vector<vector<u64>> pat;                                     // pat[i][a] = beats of voice (a, ds[i])
static int idx[64]; static bool cosetv[64]; static u64 nodes, sols; static bool list_ = false; static int pick[64][2]; static double weight_;
static inline u64 rot(u64 x, int s) { s %= N; return s ? ((x << s) | (x >> (N - s))) & FULL : x; }                             // beat b -> b+s
static void rec(int k, u64 F, u64 un, int spare) {
  nodes++; if (!F) { sols++; if (list_) { printf("S %g", weight_); for (int i = 0; i < k; i++) printf(" %d:%d", pick[i][0], pick[i][1]); printf("\n"); } return; }
  u64 S[64], c0 = 0, c1 = 0, c2 = 0; int al[64], na = 0;
  for (u64 q = un; q; q &= q - 1) { int i = __builtin_ctzll(q), d = ds[i]; u64 s = F; for (int j = 1; j < K; j++) s &= rot(F, N - j * d % N); if (cosetv[i]) s &= (1ULL << (N / K)) - 1; // a coset has K names, keep one
    if (!s) { un &= ~(1ULL << i); if (--spare < 0) return; continue; } S[i] = s; al[na++] = i;
    u64 x = s; for (int j = 0; j < K; j++) { u64 k0 = c0 & x; c0 = (c0 ^ x) | (c2 & (c0 | x)); u64 k1 = c1 & k0; c1 ^= k0; c2 |= k1; x = rot(x, d); } }
  if (F & ~(c0 | c1 | c2)) return; u64 lo = F & ~c2, one = lo & c0 & ~c1, two = lo & c1 & ~c0, three = lo & c0 & c1; int x = __builtin_ctzll(one ? one : two ? two : three ? three : F);
  if (!one && spare == 0) { int best = two ? 2 : three ? 3 : 99, bi = -1; for (int t = 0; t < na; t++) { int c = __builtin_popcountll(S[al[t]]); if (c < best) { best = c; bi = al[t]; } }
    if (bi >= 0) { for (u64 s = S[bi]; s; s &= s - 1) { int a = __builtin_ctzll(s); pick[k][0] = ds[bi]; pick[k][1] = a; rec(k + 1, F & ~pat[bi][a], un & ~(1ULL << bi), spare); } return; } }
  for (int t = 0; t < na; t++) { int i = al[t], d = ds[i], a = x; for (int j = 0; j < K; j++, a = (a - d % N + N) % N) if (S[i] >> a & 1) { pick[k][0] = d; pick[k][1] = a; rec(k + 1, F & ~pat[i][a], un & ~(1ULL << i), spare); } }
}
int main(int c, char **v) {
  K = atoi(v[1]); n = atoi(v[2]); list_ = c > 3; N = K * n; if (N > 64) return 1; FULL = N == 64 ? ~0ULL : (1ULL << N) - 1; auto t0 = chrono::steady_clock::now();
  for (int d = 1; 2 * d <= N; d++) if (N / gcd(d, N) > K || d == n) { idx[ds.size()] = d; cosetv[ds.size()] = N / gcd(d, N) == K; ds.push_back(d); }
  D = ds.size(); if (D < n) { printf("K=%d n=%d N=%d: only %d spacings, impossible\n", K, n, N, D); return 0; }
  for (int d : ds) { vector<u64> p; for (int a = 0; a < N; a++) { u64 m = 0; for (int j = 0; j < K; j++) m |= 1ULL << ((a + j * d) % N); p.push_back(m); } pat.push_back(p); }
  u64 all = D == 64 ? ~0ULL : (1ULL << D) - 1; double T = 0; vector<char> done(D, 0);
  for (int i = 0; i < D; i++) if (!done[i]) { int orb = 0; for (int u = 1; u < N; u++) if (gcd(u, N) == 1) { int e = u * ds[i] % N; if (2 * e > N) e = N - e; for (int j = 0; j < D; j++) if (ds[j] == e && !done[j]) { done[j] = 1; orb++; } }
    sols = 0; weight_ = orb * (cosetv[i] ? 1 : K); pick[0][0] = ds[i]; pick[0][1] = 0; rec(1, FULL & ~pat[i][0], all & ~(1ULL << i), D - n); T += weight_ * sols;
    fprintf(stderr, "  voice through beat 0 with spacing %d (orbit of %d): %llu solutions, %.3g nodes so far\n", ds[i], orb, (unsigned long long)sols, (double)nodes); }
  int units = 0; for (int u = 1; u < N; u++) units += gcd(u, N) == 1; if (N == 1) units = 1;
  printf("K=%d n=%d N=%d spacings %d: T = %.0f loops (T / %d rotations = %.4f, T / %d symmetries = %.4f), nodes %.4g, %.2f s\n", K, n, N, D, T, N, T / N, N * units, T / N / units, (double)nodes, chrono::duration<double>(chrono::steady_clock::now() - t0).count());
}
