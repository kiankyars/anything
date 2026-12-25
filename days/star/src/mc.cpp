// mc.cpp -- independent statistical check: unbiased Monte-Carlo estimate of the number of magic stars {n/2}.
// Put 1 at P_0 (or at Q_0), choose the first R lines at random (each time uniformly among the legal choices, weight =
// product of the numbers of choices), then count ALL completions of that beginning exactly by depth-first search.
// The mean of weight * completions is exactly the number of labelled stars with 1 at that point; a(n) = (n1 + n2)/2.
// usage: ./mc n R seconds seed     (R = number of random lines, below n - 2; for example ./mc 16 8 60 1)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <ctime>
typedef uint64_t u64;
static int n, M, P[64], Q[64]; static u64 s[2];
static inline u64 rnd() { u64 a = s[0], b = s[1]; s[0] = b; a ^= a << 23; s[1] = a ^ b ^ (a >> 17) ^ (b >> 26); return s[1] + b; }
static inline int below(int m) { return (int)(((unsigned __int128)rnd() * m) >> 64); }
static u64 complete(int i, u64 av) {
  int c = M - P[i] - Q[i];
  if (i == n - 2) { int q = c - P[0]; return q >= 1 && q <= 2 * n && (av >> q & 1) && P[n-1] + P[1] + q + Q[0] == M; }
  u64 r = 0;
  for (u64 m = av; m; m &= m - 1) { int q = __builtin_ctzll(m), p = c - q;
    if (p < 1 || p > 2 * n || p == q || !(av >> p & 1)) continue;
    Q[i+1] = q; P[i+2] = p; r += complete(i + 1, av & ~(1ull << q) & ~(1ull << p)); }
  return r;
}
int main(int argc, char** argv) {
  n = atoi(argv[1]); int R = atoi(argv[2]); double secs = atof(argv[3]); s[0] = atoi(argv[4]) * 0x9E3779B97F4A7C15ull + 1; s[1] = 0xD1B54A32D192ED03ull ^ s[0];
  for (int i = 0; i < 20; i++) rnd(); M = 4 * n + 2; u64 all = ((1ull << (2 * n)) - 1) << 1; double res[2], se[2]; u64 cnt[2];
  for (int t = 0; t < 2; t++) { double sum = 0, sq = 0; u64 k = 0; clock_t t0 = clock();
    while ((k & 1023) || (double)(clock() - t0) / CLOCKS_PER_SEC < secs) { k++;
      int x = 2 + below(2 * n - 1), y = 2 + below(2 * n - 2); if (y >= x) y++; double w = (2.0 * n - 1) * (2.0 * n - 2);
      if (t == 0) { P[0] = 1; P[1] = x; Q[0] = y; } else { Q[0] = 1; P[0] = x; P[1] = y; }
      u64 av = all & ~2ull & ~(1ull << x) & ~(1ull << y); bool ok = true;
      for (int i = 0; i < R && ok; i++) { int c = M - P[i] - Q[i], ch[64], m = 0;
        for (u64 z = av; z; z &= z - 1) { int q = __builtin_ctzll(z), p = c - q; if (p >= 1 && p <= 2 * n && p != q && (av >> p & 1)) ch[m++] = q; }
        if (!m) { ok = false; break; }
        w *= m; int q = ch[below(m)]; Q[i+1] = q; P[i+2] = c - q; av &= ~(1ull << q) & ~(1ull << (c - q)); }
      if (ok) { double z = w * (double)complete(R, av); sum += z; sq += z * z; } }
    res[t] = sum / k; se[t] = sqrt((sq / k - res[t] * res[t]) / k); cnt[t] = k; }
  double a = (res[0] + res[1]) / 2, e = sqrt(se[0] * se[0] + se[1] * se[1]) / 2;
  printf("n=%d R=%d  n1~%.6g+-%.2g n2~%.6g+-%.2g  a(n) ~ %.6g +- %.2g (%.3f%%)  samples %llu %llu\n", n, R, res[0], se[0], res[1], se[1], a, e, 100 * e / a, (unsigned long long)cnt[0], (unsigned long long)cnt[1]);
}
