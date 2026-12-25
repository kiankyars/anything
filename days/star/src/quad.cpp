// quad.cpp -- exact count of normal magic stars {n/2}: four quarter-arcs, joined pairwise, then met in the middle.
//
// Points: outer P_i, inner Q_i (i mod n).  Line i = {P_i, P_{i+2}, Q_i, Q_{i+1}}, sum M = 4n+2.
// Four "gap" lines cut the star into four short arcs that share only four outer points  k=P_0, c, b, c'.
//   side A (LA lines) :  k --(a1 lines)-- c --(L2 lines)-- b      side B (LB lines), mirrored:  k --(b1)-- c' --(L2)-- b
// * A half-side is a list of (set of numbers used), bucketed by (shared point c, pair-sum at the gap line).
// * Two half-sides fit iff their pair-sums add up to M and their sets are disjoint: tested 16 at a time (AVX-512).
// * Side A and side B fit iff v_A + v_B = M (v = pair-sum next to k) and their sets are complementary.
//   The last gap line then holds automatically.  Everything is split by the pattern T of a few "witness" numbers,
//   so that one T at a time fits in cache; a bitmap filter throws out sides without a partner; survivors are
//   matched exactly in a hash table.
// Normalisation (any order of the complementary pairs may be given): stage j counts stars with k_j at an outer point
// and all numbers of earlier pairs at inner points; a star whose K_j = 2n+1-k_j sits at an inner point has weight 2.
//   a(n) = sum over stages, over b, of [ sum_{v<M/2} J(v) + J(M/2)/2 ].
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
static int n, N, M, kk, KK, w; static u64 ALL, allowP, Wm, Rm; static u32 rmask;
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

static void* bigalloc(size_t bytes) {               // zeroed, huge pages if possible
  size_t sz = (bytes + (2u << 20) - 1) & ~(size_t)((2u << 20) - 1); void* p = aligned_alloc(2 << 20, sz);
  madvise(p, sz, MADV_HUGEPAGE); memset(p, 0, sz); return p; }
template <class T> struct Arr { T* p = nullptr; size_t cap = 0;            // growable huge-page array (contents lost on growth)
  void need(size_t c) { if (c > cap) { free(p); cap = c + c / 4 + 1024; p = (T*)bigalloc(cap * sizeof(T)); } }
  T& operator[](size_t i) { return p[i]; } const T& operator[](size_t i) const { return p[i]; } };

// ---------------- quarter arcs ----------------
struct Item { u32 idx, rest; };                    // idx = pattern * cells + cell
static int cells() { return (N + 1) * (4 * n); }
struct Table {                                     // items grouped by (pattern, cell)
  Arr<u32> off, rest; std::vector<u32> pos;
  struct Run { u32 cell, a, b; }; std::vector<Run> runs; std::vector<u32> runoff;   // non-empty cells per pattern
  void build(const std::vector<Item>& it) {
    size_t nb = (size_t)(3 << w) * cells(); off.need(nb + 1); memset(off.p, 0, 4 * (nb + 1));
    for (auto& e : it) off[e.idx + 1]++;
    for (size_t i = 0; i < nb; i++) off[i + 1] += off[i];
    pos.assign(off.p, off.p + nb); rest.need(it.size() + 32); for (size_t i = it.size(); i < it.size() + 32; i++) rest[i] = 0xffffffffu;
    for (auto& e : it) rest[pos[e.idx]++] = e.rest;
    runs.clear(); runoff.assign((3 << w) + 1, 0);
    for (int p = 0; p < (3 << w); p++) { runoff[p] = runs.size();
      for (int c = 0; c < cells(); c++) { u32 a = off[(size_t)p * cells() + c], b = off[(size_t)p * cells() + c + 1]; if (a < b) runs.push_back({(u32)c, a, b}); } }
    runoff[3 << w] = runs.size();
  }
};
struct Sub {                                       // depth-first enumeration of the arcs of L lines from outer point s
  int L; bool isX; std::vector<Item>* out;
  void rec(int left, u64 av, int pi, int pi1, int qi, u64 used, int st) {
    if (left == 0) {                               // end crossing point e = pi1, pair-sum t = pi + qi
      int e = pi1, t = pi + qi; u64 s = used & ~(1ull << e); int stat = st;
      if (e == KK) stat = 0;                       // K is the shared point: counted on the X side only
      if (isX) { s |= 1ull << e; if (e == KK) stat = 1; } else t = M - t;
      if (t < 3 || t > 4 * n - 1) return;
      u32 patt = (u32)_pext_u64(s, Wm) | (u32)stat << w;
      out->push_back({patt * (u32)cells() + (u32)(e * 4 * n + t), (u32)_pext_u64(s, Rm)});
      return;
    }
    int c = M - pi - qi;
    for (u64 m = av; m; m &= m - 1) {
      int x = __builtin_ctzll(m), y = c - x;
      if (y < 1 || y > N || y == x || !(av >> y & 1) || !(allowP >> y & 1)) continue;
      rec(left - 1, av & ~(1ull << x) & ~(1ull << y), pi1, y, x, used | 1ull << x | 1ull << y, x == KK ? 2 : y == KK ? 1 : st);
    }
  }
  void run(int s, u64 av, int v) {                 // v = 0: any start sum
    out->clear();
    for (int q = 1; q <= N; q++) for (int p = v ? v - q : 1; p <= (v ? v - q : N); p++) {
      if (p < 1 || p > N || p == q || !(av >> q & 1) || !(av >> p & 1) || !(allowP >> p & 1)) continue;
      rec(L, av & ~(1ull << p) & ~(1ull << q), s, p, q, 1ull << p | 1ull << q, q == KK ? 2 : p == KK ? 1 : 0);
    }
  }
};

// ---------------- bitmap filter ----------------
static int HB; static u32* bm; static const u32 HC = 0x9E3779B1u;
static inline u32 hsh(u32 m) { return (m * HC) >> (32 - HB); }
static void bmset(const u32* a, size_t c) { for (size_t i = 0; i < c; i++) { u32 h = hsh(a[i]); bm[h >> 5] |= 1u << (h & 31); } }
static void bmclear() { memset(bm, 0, 1ull << (HB - 3)); }
template <bool COMPL> static inline size_t bmfilter(const u32* a, size_t c, u32* o) {   // keep the elements whose bit is set
  __m512i C = _mm512_set1_epi32(HC), R = _mm512_set1_epi32(rmask), one = _mm512_set1_epi32(1), l5 = _mm512_set1_epi32(31); u32* o0 = o;
  for (size_t i = 0; i < c; i += 16) {
    __mmask16 t = c - i >= 16 ? 0xffff : (__mmask16)((1u << (c - i)) - 1);
    __m512i m = _mm512_maskz_loadu_epi32(t, a + i); if (COMPL) m = _mm512_andnot_si512(m, R);
    __m512i h = _mm512_srli_epi32(_mm512_mullo_epi32(m, C), 32 - HB);
    __m512i g = _mm512_mask_i32gather_epi32(_mm512_setzero_si512(), t, _mm512_srli_epi32(h, 5), bm, 4);
    __mmask16 k = _mm512_mask_test_epi32_mask(t, g, _mm512_sllv_epi32(one, _mm512_and_si512(h, l5)));
    _mm512_storeu_si512(o, _mm512_maskz_compress_epi32(k, m)); o += __builtin_popcount(k);
  }
  return o - o0;
}
// ---------------- joining two quarter arcs ----------------
template <class Sink> static inline void joinPair(const Table& X, const Table& Y, int p1, int p2, Sink& S) {
  const u32 *yoff = Y.off.p + (size_t)p2 * cells(), *Yr = Y.rest.p, *Xr = X.rest.p; const Table::Run* R = X.runs.data() + X.runoff[p1], *E = X.runs.data() + X.runoff[p1 + 1];
  for (; R < E; R++) {
    if (R + 6 < E) { const char* q = (const char*)(Yr + yoff[R[6].cell]); _mm_prefetch(q, _MM_HINT_T0); _mm_prefetch(q + 64, _MM_HINT_T0); _mm_prefetch(q + 128, _MM_HINT_T0); }
    u32 y0 = yoff[R->cell], y1 = yoff[R->cell + 1]; if (y0 == y1) continue;
    u32 nx = R->b - R->a, nv = (y1 - y0 + 15) >> 4; __mmask16 last = (__mmask16)(0xffffu >> ((16 - (y1 - y0)) & 15));
    if (nx <= nv) {                                  // few x: walk along the y list for each x
      for (u32 x = R->a; x < R->b; x++) { __m512i xv = _mm512_set1_epi32(Xr[x]); u32 y = y0;
        while (y < y1) { u32 ye = std::min(y1, y + 4096); u32* o = S.room();
          for (; y < ye; y += 16) { __m512i yv = _mm512_loadu_si512(Yr + y); __mmask16 k = _mm512_testn_epi32_mask(yv, xv);
            if (y + 16 >= y1) k &= last;
            _mm512_storeu_si512(o, _mm512_maskz_compress_epi32(k, _mm512_or_si512(yv, xv))); o += __builtin_popcount(k); }
          S.done(o); } }
    } else
      for (u32 xa = R->a; xa < R->b; xa += 256) { u32 xb = std::min(R->b, xa + 256);
        for (u32 y = y0; y < y1; y += 16) { __mmask16 t = y + 16 >= y1 ? last : 0xffff;
          __m512i yv = _mm512_loadu_si512(Yr + y); u32* o = S.room();
          for (u32 x = xa; x < xb; x++) { __m512i xv = _mm512_set1_epi32(Xr[x]);
            __mmask16 k = _mm512_mask_testn_epi32_mask(t, yv, xv);
            _mm512_storeu_si512(o, _mm512_maskz_compress_epi32(k, _mm512_or_si512(yv, xv))); o += __builtin_popcount(k); }
          S.done(o); } }
  }
}
template <class Sink> static void side(const Table& X, const Table& Y, int T, int stat, Sink& S) {   // all sides with pattern (T,stat)
  for (int T1 = T;; T1 = (T1 - 1) & T) { int T2 = T ^ T1;
    if (stat == 0) joinPair(X, Y, T1, T2, S);
    else { joinPair(X, Y, T1 | stat << w, T2, S); joinPair(X, Y, T1, T2 | stat << w, S); }
    if (!T1) break; }
}
struct Big { u32* v = nullptr; size_t c = 0, cap = 0;
  u32* room() { if (__builtin_expect(c + 8192 > cap, 0)) { size_t nc = cap * 2 + (1 << 19); u32* q = (u32*)bigalloc(nc * 4); if (c) memcpy(q, v, c * 4); free(v); v = q; cap = nc; } return v + c; }
  void done(u32* o) { c = o - v; } };
struct Filt { alignas(64) u32 buf[8192 + 64]; size_t c = 0; Big* out; u64 seen = 0;
  u32* room() { return buf + c; } void done(u32* o) { c = o - buf; if (c > 4096) flush(); }
  void flush() { seen += c; size_t i = 0; while (i < c) { size_t m = std::min<size_t>(4096, c - i); u32* o = out->room(); out->done(o + bmfilter<true>(buf + i, m, o)); i += m; } c = 0; } };

// exact matching of the survivors: sum over equal keys of the product of weights (weight 1 before a1 / b1, 2 after).
// Keys have R bits.  key -> key*C mod 2^R (C odd) is a bijection; its top bits pick a slot, its low bits (at most 8) are the
// tag kept in the slot, so slot + tag identify the key exactly.  Slot = tag<<8 | weight.  Every a writes its tag (the last
// writer wins); then the a's that own their slot add their weight; the rest, and the unmatched b's, go to the next level (new C).
static uint16_t* slot_; static int RB;
static u64 exact(u32* a, size_t a1, size_t ac, u32* b, size_t b1, size_t bc) {
  static const u32 CC[4] = {0x9E3779B1u, 0x85EBCA77u, 0xC2B2AE3Du, 0x27D4EB2Fu}; u64 total = 0; const u32 RM = RB == 32 ? 0xffffffffu : (1u << RB) - 1;
  for (int lev = 0; ac && bc; lev++) {
    if (lev > 400) { fprintf(stderr, "exact: no progress\n"); exit(4); }
    u32 C = CC[lev & 3] + 0x1234u * (lev >> 2); int lg = std::max(8, RB - 8); while (lg < 18 && lg < RB && (1ull << lg) < 2 * ac) lg++; int tb = RB - lg; u32 TM = (1u << tb) - 1;
    memset(slot_, 0, 2ull << lg);
    for (size_t i = 0; i < ac; i++) { u32 p = (a[i] * C) & RM; slot_[p >> tb] = (uint16_t)((p & TM) << 8); }
    size_t oa = 0, oa1 = 0; u32 mx = 0;
    for (int part = 0; part < 2; part++) { size_t i = part ? a1 : 0, e = part ? ac : a1; u32 wt = part ? 2 : 1;
      for (; i < e; i++) { u32 x = a[i], p = (x * C) & RM, sl = slot_[p >> tb]; bool eq = (sl >> 8) == (p & TM); u32 nw = sl + (eq ? wt : 0); slot_[p >> tb] = (uint16_t)nw; mx |= nw; a[oa] = x; oa += !eq; }
      if (!part) oa1 = oa; }
    if (mx & 0x80) { fprintf(stderr, "weight near overflow\n"); exit(3); }
    size_t ob = 0, ob1 = 0; const __m512i vc = _mm512_set1_epi32(C), vr = _mm512_set1_epi32(RM), vt = _mm512_set1_epi32(TM), v255 = _mm512_set1_epi32(255); const __m128i sh = _mm_cvtsi32_si128(tb);
    for (int part = 0; part < 2; part++) { size_t i = part ? b1 : 0, e = part ? bc : b1; __m512i acc = _mm512_setzero_si512();
      for (; i < e; i += 16) { __mmask16 t = e - i >= 16 ? 0xffff : (__mmask16)((1u << (e - i)) - 1);
        __m512i x = _mm512_maskz_loadu_epi32(t, b + i), p = _mm512_and_si512(_mm512_mullo_epi32(x, vc), vr);
        __m512i g = _mm512_mask_i32gather_epi32(_mm512_setzero_si512(), t, _mm512_srl_epi32(p, sh), slot_, 2);
        __m512i wv = _mm512_and_si512(g, v255), tg = _mm512_and_si512(_mm512_srli_epi32(g, 8), v255);
        __mmask16 eq = _mm512_mask_cmpeq_epi32_mask(_mm512_test_epi32_mask(wv, wv) & t, tg, _mm512_and_si512(p, vt));
        acc = _mm512_mask_add_epi32(acc, eq, acc, wv); __mmask16 no = t & ~eq;
        _mm512_mask_compressstoreu_epi32(b + ob, no, x); ob += __builtin_popcount(no); }   // must not touch what follows
      total += (u64)_mm512_reduce_add_epi32(acc) * (part ? 2 : 1); if (!part) ob1 = ob; }
    ac = oa; a1 = oa1; bc = ob; b1 = ob1;
  }
  return total;
}
static u64 nA, nB;
static Big Ab, Bs, As;
static u64 join(const Table& XA, const Table& XB, const Table& Y, bool bIsK) {
  u64 J = 0; static Filt F;
  for (int T = 0; T < (1 << w); T++) for (int cs = 0; cs < (bIsK ? 1 : 2); cs++) {
    int Tc = ((1 << w) - 1) ^ T; size_t a1, b1; Ab.c = 0; Bs.c = 0; As.c = 0;
    if (bIsK) { side(XA, Y, T, 0, Ab); a1 = Ab.c; }
    else if (cs == 0) { side(XA, Y, T, 0, Ab); a1 = Ab.c; }
    else { side(XA, Y, T, 1, Ab); a1 = Ab.c; side(XA, Y, T, 2, Ab); }
    nA += Ab.c; if (!Ab.c) continue;
    bmset(Ab.v, Ab.c); F.out = &Bs; F.c = 0; F.seen = 0;
    if (bIsK || cs == 1) { side(XB, Y, Tc, 0, F); F.flush(); b1 = Bs.c; }
    else { side(XB, Y, Tc, 1, F); F.flush(); b1 = Bs.c; side(XB, Y, Tc, 2, F); F.flush(); }
    nB += F.seen; bmclear();
    if (!Bs.c) continue;
    // reverse filter
    bmset(Bs.v, Bs.c); size_t as1 = 0;
    for (int part = 0; part < 2; part++) { size_t i = part ? a1 : 0, e = part ? Ab.c : a1;
      while (i < e) { size_t m = std::min<size_t>(4096, e - i); u32* o = As.room(); As.done(o + bmfilter<false>(Ab.v + i, m, o)); i += m; }
      if (!part) as1 = As.c; }
    bmclear();
    if (As.c) J += exact(As.v, as1, As.c, Bs.v, b1, Bs.c);
  }
  return J;
}

int main(int argc, char** argv) {
  if (argc < 7) { fprintf(stderr, "usage: quad n order(comma list of leading k's or -) stage|0 blo:bhi|-1 dir w [HB]\n"); return 1; }
  n = atoi(argv[1]); N = 2 * n; M = 4 * n + 2; ALL = ((1ull << N) - 1) << 1;
  std::vector<int> ord; { char* s = strdup(argv[2]); for (char* p = strtok(s, ","); p; p = strtok(0, ",")) if (atoi(p) > 0) ord.push_back(atoi(p)); }
  for (int i = 1; i <= n; i++) if (std::find(ord.begin(), ord.end(), i) == ord.end()) ord.push_back(i);
  int stage = atoi(argv[3]), blo = 1, bhi = 99, dir = atoi(argv[5]); w = atoi(argv[6]); HB = argc > 7 ? atoi(argv[7]) : 22;
  if (const char* d = strchr(argv[4], ':')) { blo = atoi(argv[4]); bhi = atoi(d + 1); }
  int vlo = 3, vhi = 999; if (argc > 8) { vlo = atoi(argv[8]); vhi = atoi(strchr(argv[8], ':') + 1); }
  int LA = (n - 2) / 2, LB = n - 2 - LA, L2 = LA >= 5 ? 3 : (LA - 1) / 2; if (L2 < 1) L2 = 1; if (n == 13) L2 = 3;
  int a1 = LA - 1 - L2, b1 = LB - 1 - L2; if (a1 < 1 || b1 < 1) { fprintf(stderr, "n too small\n"); return 1; }
  slot_ = (uint16_t*)bigalloc((2ull << 24) + 64); bm = (u32*)bigalloc(1ull << (HB - 3));
  u64 grand = 0; int s0 = stage ? stage : 1, s1 = stage ? stage : n / 2 + 1;
  for (int j = s0; j <= s1; j++) {
    allowP = ALL; for (int i = 0; i < j - 1; i++) allowP &= ~(1ull << ord[i]) & ~(1ull << (N + 1 - ord[i]));
    kk = ord[j - 1]; KK = N + 1 - kk; u64 S = 0, H = 0; u64 sA = 0, sB = 0; double t0 = now();
    for (int b = blo; b <= std::min(bhi, N); b++) {
      if (b == kk || !(allowP >> b & 1)) continue; double t1 = now();
      // witness numbers: the most central ones that are free
      int need = w; Wm = 0; for (int d = 0; need > 0 && d < n; d++) for (int s = 0; s < 2 && need > 0; s++) { int x = s ? n + 1 + d : n - d;
        if (x != kk && x != KK && x != b) { Wm |= 1ull << x; need--; } }
      u64 U = ALL & ~(1ull << kk) & ~(1ull << b); Rm = U & ~Wm; if (b != KK) Rm &= ~(1ull << KK);
      int r = __builtin_popcountll(Rm); if (r > 32) { fprintf(stderr, "need more witnesses\n"); return 1; }
      rmask = r == 32 ? 0xffffffffu : (1u << r) - 1; RB = r;
      static std::vector<Item> it; static Table Y, XA, XB; Sub sy{L2, false, &it}, sa{a1, true, &it}, sb{b1, true, &it};
      sy.run(b, U, 0); Y.build(it); double tj = 0; u64 Sb = 0, Hb = 0; nA = nB = 0;
      for (int v = vlo; v <= std::min(vhi, M / 2); v++) {
        int va = dir ? M - v : v, vb = M - va;
        sa.run(kk, U, va); if (it.empty()) continue; XA.build(it); sb.run(kk, U, vb); if (it.empty()) continue; XB.build(it);
        double t2 = now(); u64 J = join(XA, XB, Y, b == KK); tj += now() - t2;
        if (v < M - v) Sb += J; else Hb += J;
      }
      S += Sb; H += Hb; sA += nA; sB += nB;
      if (n >= 16) { printf("R n=%d k=%d stage=%d b=%d dir=%d S=%llu H=%llu arcsA=%llu arcsB=%llu t=%.1f join=%.1f\n", n, kk, j, b, dir, (unsigned long long)Sb,
        (unsigned long long)Hb, (unsigned long long)nA, (unsigned long long)nB, now() - t1, tj); fflush(stdout); }
    }
    printf("n=%d stage=%d k=%d dir=%d b=%d:%d S=%llu H=%llu arcsA=%.4g arcsB=%.4g t=%.1f\n", n, j, kk, dir, blo, bhi, (unsigned long long)S, (unsigned long long)H,
      (double)sA, (double)sB, now() - t0); fflush(stdout);
    grand += 2 * S + H;
  }
  if (!stage && blo == 1 && bhi == 99) printf("n=%d order=%s dir=%d  a(n) = %llu%s\n", n, argv[2], dir, (unsigned long long)(grand / 2), grand % 2 ? " (ODD!)" : "");
}
