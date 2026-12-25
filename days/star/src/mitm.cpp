// mitm.cpp -- exact count of normal magic stars {n/2} by meeting in the middle.
//
// Points: outer P_i, inner Q_i (i mod n).  Line i = {P_i, P_{i+2}, Q_i, Q_{i+1}}, sum M = 4n+2.
// Fix k at P_0.  Take out the two "gap" lines  -1 = {P_{-1},P_1,Q_{-1},Q_0}  and  LA = {P_LA,P_{LA+2},Q_LA,Q_{LA+1}}.
// The other n-2 lines fall into two arcs, A (LA lines) and B (LB lines), that share only the points
// P_0 = k and b = P_{LA+1}.  B, read backwards from P_0, is an arc of the same shape as A.
// A star = an A-arc and a B-arc with the same (k,b), v_A + v_B = M where v = P_1+Q_0 (this is gap line -1),
// and complementary sets of used numbers; the other gap line then holds automatically (sum of everything).
//
// Normalisation: numbers are taken in complementary pairs (k_1,K_1),(k_2,K_2)...; stage j counts the stars
// with k_j at an outer point while all numbers of earlier pairs are at inner points.  A star with K_j at an
// inner point gets weight 2 (it also stands for its complement x -> 2n+1-x).  a(n) = sum over stages / 2
// (each class is met twice, once per reflection through P_0).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <chrono>
#include <immintrin.h>
#include <sys/mman.h>
typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;

static int n, N2, M, LA, LB, kk, KK;
static u64 ALL, allowP, rAllowP, addQ[64], half_[200];

static inline u64 shrev(u64 r, int c) { return c <= 63 ? r >> (63 - c) : r << (c - 63); }

// ---- partitioned output with software write combining -------------------------------------------------
static int LOW, PB; static u32 LOWMASK;
struct Out {
  u32* base; size_t cap; std::vector<u64> cnt; u32* wc; u64 mk; int fk;
  void init(size_t capPerPart) {
    size_t np = 1ull << PB; cap = capPerPart; cnt.assign(np, 0);
    base = (u32*)mmap(0, np * cap * 4, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (base == MAP_FAILED) { perror("mmap"); exit(1); }
    wc = (u32*)aligned_alloc(64, np * 64);
  }
  void reset(int b) { std::fill(cnt.begin(), cnt.end(), 0); mk = ALL & ~(1ull << b) & ~(1ull << kk); fk = kk; }
  inline __attribute__((always_inline)) void emit(u64 s) {
    u64 key = _pext_u64(s, mk); size_t p = key >> LOW;
    u32 val = ((u32)key & LOWMASK) | ((u32)(s >> fk) << 31);
    u64 c = cnt[p]++; u32* w = wc + p * 16; w[c & 15] = val;
    if ((c & 15) == 15) {
      if (__builtin_expect(c >= cap, 0)) { fprintf(stderr, "partition overflow\n"); exit(2); }
      _mm512_stream_si512((__m512i*)(base + p * cap + (c & ~15ull)), _mm512_load_si512(w));
    }
  }
  void flush() {
    for (size_t p = 0; p < cnt.size(); p++) { u64 c = cnt[p], r = c & 15;
      if (c + 16 > cap) { fprintf(stderr, "partition overflow\n"); exit(2); }
      if (r) memcpy(base + p * cap + (c - r), wc + p * 16, r * 4); }
    _mm_sfence();
  }
  u64 total() const { u64 s = 0; for (u64 c : cnt) s += c; return s; }
};
struct Counter { u64 c; inline __attribute__((always_inline)) void emit(u64) { c++; } };

// ---- arcs ------------------------------------------------------------------------------------------------
template <int R, class E>
static inline __attribute__((always_inline)) void last2(u64 av, u64 r, int pi, int pi1, int qi, u64 used, int b, E& out) {
  int c1 = M - pi - qi, c2 = M - pi1 - b;
  if (c1 == c2) return;
  u64 m = av & shrev(r & rAllowP, c1) & shrev(r, c2) & half_[c1] & half_[c2];
  while (m) { int x = __builtin_ctzll(m); m &= m - 1; out.emit(used | addQ[x] | (1ull << (c1 - x)) | addQ[c2 - x]); }
}
template <int R, class E>
static void rec(u64 av, u64 r, int pi, int pi1, int qi, u64 used, int b, E& out) {
  int c1 = M - pi - qi;
  u64 m = av & shrev(r & rAllowP, c1) & half_[c1];
  while (m) {
    int x = __builtin_ctzll(m); m &= m - 1; int y = c1 - x;
    u64 av2 = av ^ (1ull << x) ^ (1ull << y), r2 = r ^ (1ull << (63 - x)) ^ (1ull << (63 - y)), u2 = used | addQ[x] | (1ull << y);
    if constexpr (R == 3) last2<2>(av2, r2, pi1, y, x, u2, b, out);
    else rec<R - 1>(av2, r2, pi1, y, x, u2, b, out);
  }
}
static u64 rev(u64 a) { u64 r = 0; for (int x = 1; x <= N2; x++) if (a >> x & 1) r |= 1ull << (63 - x); return r; }
template <class E> static void arcs(int L, int b, int v, E& out) {
  u64 av = ALL & ~(1ull << kk) & ~(1ull << b);
  for (int q = 1; q <= N2; q++) {
    int p = v - q; if (p < 1 || p > N2 || p == q || !(av >> q & 1) || !(av >> p & 1) || !(allowP >> p & 1)) continue;
    u64 a = av & ~(1ull << p) & ~(1ull << q), u = addQ[q] | 1ull << p, r = rev(a);
    switch (L) {
      case 2: last2<2>(a, r, kk, p, q, u, b, out); break;
      case 3: rec<3>(a, r, kk, p, q, u, b, out); break;   case 4: rec<4>(a, r, kk, p, q, u, b, out); break;
      case 5: rec<5>(a, r, kk, p, q, u, b, out); break;   case 6: rec<6>(a, r, kk, p, q, u, b, out); break;
      case 7: rec<7>(a, r, kk, p, q, u, b, out); break;   case 8: rec<8>(a, r, kk, p, q, u, b, out); break;
      case 9: rec<9>(a, r, kk, p, q, u, b, out); break;   case 10: rec<10>(a, r, kk, p, q, u, b, out); break;
      default: fprintf(stderr, "bad L\n"); exit(1);
    }
  }
}
static u8* tab;
static u64 join(Out& A, Out& B) {           // sum over complementary pairs of the product of weights
  u64 total = 0; size_t np = 1ull << PB;
  for (size_t p = 0; p < np; p++) {
    size_t q = np - 1 - p; u64 ca = A.cnt[p], cb = B.cnt[q]; if (!ca || !cb) continue;
    const u32 *a = A.base + p * A.cap, *b = B.base + q * B.cap; u32 mx = 0;
    for (u64 i = 0; i < ca; i++) { u32 e = a[i]; mx |= (tab[e & LOWMASK] += 1 + (e >> 31)); }
    if (mx & 0x80) { fprintf(stderr, "counter near overflow\n"); exit(3); }
    u64 s = 0; for (u64 i = 0; i < cb; i++) { u32 e = b[i]; s += (u32)tab[~e & LOWMASK] << (e >> 31); }
    total += s;
    if (ca > (LOWMASK >> 6)) memset(tab, 0, (size_t)LOWMASK + 1); else for (u64 i = 0; i < ca; i++) tab[a[i] & LOWMASK] = 0;
  }
  return total;
}
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

int main(int argc, char** argv) {
  // mitm n LA order(0=extreme first,1=centre first) stage(1..) bmode(-1 = all, or a value) dir(0,1,2=auto) [count]
  if (argc < 7) { fprintf(stderr, "usage: mitm n LA order stage|0 b|-1 dir [count]\n"); return 1; }
  n = atoi(argv[1]); LA = atoi(argv[2]); int order = atoi(argv[3]), stage = atoi(argv[4]), bsel = atoi(argv[5]), dir = atoi(argv[6]);
  int blo = 1, bhi = 99; if (const char* d = strchr(argv[5], ':')) { blo = atoi(argv[5]); bhi = atoi(d + 1); bsel = -1; }
  bool countOnly = argc > 7;
  N2 = 2 * n; M = 4 * n + 2; LB = n - 2 - LA; ALL = ((1ull << N2) - 1) << 1;
  for (int c = 0; c < 200; c++) half_[c] = (c % 2 == 0 && c / 2 < 64) ? ~(1ull << (c / 2)) : ~0ull;
  int bits = N2 - 2; LOW = std::min(20, bits); PB = std::max(0, bits - LOW); if (PB < 4) { PB = 4; LOW = bits - 4; }
  LOWMASK = (u32)((1ull << LOW) - 1);
  tab = (u8*)aligned_alloc(4096, std::max<size_t>(4096, 1ull << LOW)); memset(tab, 0, 1ull << LOW);
  Out A, B; if (!countOnly) { size_t cap = (n >= 17 ? 1ull << 20 : 1ull << 19); A.init(cap); B.init(cap); }
  int s0 = stage ? stage : 1, s1 = stage ? stage : n / 2 + 1; u64 grand = 0;
  for (int j = s0; j <= s1; j++) {
    allowP = ALL;
    for (int i = 1; i <= j; i++) { kk = order == 0 ? i : n + 1 - i; KK = N2 + 1 - kk; if (i < j) allowP &= ~(1ull << kk) & ~(1ull << KK); }
    rAllowP = rev(allowP);
    for (int x = 0; x < 64; x++) addQ[x] = 1ull << x; addQ[KK] |= 1ull << kk;
    u64 S = 0, H = 0, na = 0, nb = 0; double t0 = now(), tg = 0, tj = 0;
    for (int b = 1; b <= N2; b++) {
      if (b == kk || !(allowP >> b & 1) || (bsel > 0 && b != bsel) || b < blo || b > bhi) continue;
      u64 Sb = 0, Hb = 0, nab = 0, nbb = 0;
      for (int v = 3; v <= M / 2; v++) {
        int va = v, vb = M - v; if (dir == 1) std::swap(va, vb);
        if (countOnly) { Counter ca{0}, cb{0}; arcs(LA, b, va, ca); arcs(LB, b, vb, cb); nab += ca.c; nbb += cb.c;
           if (bsel > 0) printf("  v=%d arcsA(%d)=%llu arcsB(%d)=%llu\n", v, va, (unsigned long long)ca.c, vb, (unsigned long long)cb.c); continue; }
        double t1 = now();
        A.reset(b); arcs(LA, b, va, A); A.flush(); B.reset(b); arcs(LB, b, vb, B); B.flush();
        double t2 = now(); u64 J = join(A, B); double t3 = now(); tg += t2 - t1; tj += t3 - t2;
        nab += A.total(); nbb += B.total();
        if (v < M - v) Sb += J; else Hb += J;
      }
      S += Sb; H += Hb; na += nab; nb += nbb;
      if (bsel > 0 || n >= 16) { printf("R n=%d LA=%d ord=%d dir=%d stage=%d k=%d b=%d S=%llu H=%llu arcsA=%llu arcsB=%llu t=%.1f\n", n, LA, order, dir, j, kk, b,
        (unsigned long long)Sb, (unsigned long long)Hb, (unsigned long long)nab, (unsigned long long)nbb, now() - t0); fflush(stdout); }
    }
    printf("n=%d LA=%d ord=%d dir=%d stage=%d k=%d: S=%llu H=%llu arcsA=%.4g arcsB=%.4g gen %.1fs join %.1fs\n", n, LA, order, dir, j, kk,
      (unsigned long long)S, (unsigned long long)H, (double)na, (double)nb, tg, tj); fflush(stdout);
    grand += 2 * S + H;
  }
  if (!stage && bsel < 0 && !countOnly) printf("n=%d LA=%d ord=%d dir=%d  a(n) = %llu%s\n", n, LA, order, dir, (unsigned long long)(grand / 2), grand % 2 ? " (ODD!)" : "");
}
