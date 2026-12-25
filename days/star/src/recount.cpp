// recount.cpp -- a third exact count of normal magic stars {n/2}, n = 6..17, written separately from mitm.cpp and quad.cpp
// as a check on them.  It uses the cut described in the README and prints every partial count, so the partial counts in
// data.json can be compared one by one.
//
// Points: tips P_i, inner points Q_i (i mod n).  Line i = {P_i, Q_i, Q_{i+1}, P_{i+2}}, sum S = 4n+2.
// Stage k: k = P_0, all tips lie between k and K = 2n+1-k.  Arc A = LA lines from P_0 to the right, arc B = LB lines to the
// left; they share only P_0 = k and the far tip b.  They fit iff (P_1+Q_0) + (P_{-1}+Q_{-1}) = S and their number sets are
// complementary.  An arc with K at an inner point has weight 2 (that star also stands for its swap x -> 2n+1-x).
// Each arc becomes a 31-bit key: the numbers used by A, the numbers left over by B.  Equal keys = a magic star.
// (n = 17 needs 32 bits, but all sets have the same size, so the last bit follows from the others and is dropped.)
//
// g++ -O3 -march=native -std=c++17 -o recount recount.cpp      (needs AVX-512 and BMI2)
// ./recount n stage(0 = all) [b_from b_to [v_from v_to]]       DIR=1 in the environment: arc B gets the lighter pair
//   n = 16: about 3 minutes on a free core;  per far tip b:  S = pairs with the lighter sum v < 2n+1, H = pairs with v = 2n+1
#include <immintrin.h>
#include <sys/mman.h>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
static const u32 HEAVY = 1u << 31, MUL = 0x2545F491u;       // weight flag; odd multiplier (scrambles keys, stays one-to-one)
static int n, N, S, LOW, PB;                                // key = PB partition bits + LOW table bits
static u32 KEY;                                             // mask of the key bits
static u64 U, revTip;                                       // numbers free for the two arcs; allowed tips, mirrored
static u64 put[70], mir[70], notHalf[160]; static u8 shl[160], shr[160];
alignas(64) static u32 pairKey[160][32], lastKey[160][32];  // key changes for (x, T-x) and for T-x, by rank of x

// ---- lists of keys, split into 2^PB parts (streamed out in blocks of 16)
static const size_t CAP = 1 << 17;
struct Parts { u32* base; u32 cnt[4096]; alignas(64) u32 wc[4096][16]; u64 total; };
static Parts A, B, *cur; alignas(64) static u32 buf[8256], tmp[8256]; static u32 *outp, flip;
static void flush() {
  size_t c = outp - buf; const __m512i m = _mm512_set1_epi32(KEY), h = _mm512_set1_epi32(MUL), w = _mm512_set1_epi32(HEAVY);
  for (size_t i = 0; i < c; i += 16) { __m512i v = _mm512_load_si512(buf + i);
    _mm512_store_si512(tmp + i, _mm512_or_si512(_mm512_and_si512(_mm512_mullo_epi32(_mm512_and_si512(v, m), h), m), _mm512_and_si512(v, w))); }
  for (size_t i = 0; i < c; i++) { u32 e = tmp[i], p = (e & ~HEAVY) >> LOW, k = cur->cnt[p]++; cur->wc[p][k & 15] = e;
    if ((k & 15) == 15) { if (k >= CAP - 16) { fprintf(stderr, "part overflow\n"); exit(3); }
      _mm512_stream_si512((__m512i*)(cur->base + p * CAP + (k & ~15u)), _mm512_load_si512(cur->wc[p])); } }
  cur->total += c; outp = buf;
}
// ---- arcs, line by line.  av = free numbers (bit 63: K sits at an inner point), rv = the same mirrored (x -> 2n+1-x)
static inline u64 partners(u64 r, int T) { return (r << shl[T]) >> shr[T]; }      // all x with T-x in the mirrored set r
static inline void lastTwo(u64 av, u64 rv, int p0, int q, int p1, int b) {        // x+y = T1, x+z = T2: ends at the far tip b
  int T1 = S - p0 - q, T2 = S - p1 - b; if (T1 == T2) return;
  u32 ok = _pext_u64(av & partners(rv & revTip, T1) & partners(rv, T2) & notHalf[T1] & notHalf[T2], U);
  __m512i v = _mm512_set1_epi32((((u32)_pext_u64(av, U) & KEY) ^ flip) | (u32)(av >> 63) << 31);
  for (int h = 0; h < 2; h++, ok >>= 16) { __mmask16 t = ok & 0xffff;             // 16 values of x at a time
    __m512i k = _mm512_xor_si512(v, _mm512_xor_si512(_mm512_load_si512(pairKey[T1] + 16 * h), _mm512_load_si512(lastKey[T2] + 16 * h)));
    _mm512_storeu_si512(outp, _mm512_maskz_compress_epi32(t, k)); outp += __builtin_popcount(t); }
}
template <int L> static void go(u64 av, u64 rv, int p0, int q, int p1, int b) {   // L lines left
  if constexpr (L == 2) lastTwo(av, rv, p0, q, p1, b);
  else { int T = S - p0 - q;
    for (u64 c = av & partners(rv & revTip, T) & notHalf[T]; c; c &= c - 1) { int x = __builtin_ctzll(c), y = T - x;
      go<L - 1>(av ^ put[x] ^ (1ull << y), rv ^ mir[x] ^ mir[y], p1, x, y, b); }
    if constexpr (L == 3) if (outp > buf + 4096) flush(); }
}
static void arcs(int L, int k, int b, int v, Parts& P, bool used) {               // all arcs with P_1 + Q_0 = v
  cur = &P; memset(P.cnt, 0, sizeof(u32) << PB); P.total = 0; outp = buf; flip = used ? KEY : 0;
  for (int q = 1; q < v; q++) { int p = v - q; if (q > N || p > N || p == q || !(U >> q & 1) || !(U >> p & 1) || !(revTip >> (N + 1 - p) & 1)) continue;
    u64 av = U ^ put[q] ^ (1ull << p), rv = 0; for (int x = 1; x <= N; x++) if (av >> x & 1) rv |= mir[x];
    switch (L) { case 2: go<2>(av, rv, k, q, p, b); break; case 3: go<3>(av, rv, k, q, p, b); break; case 4: go<4>(av, rv, k, q, p, b); break;
      case 5: go<5>(av, rv, k, q, p, b); break; case 6: go<6>(av, rv, k, q, p, b); break; case 7: go<7>(av, rv, k, q, p, b); break; case 8: go<8>(av, rv, k, q, p, b); }
    if (outp > buf + 4096) flush(); }
  flush(); for (int p = 0; p < 1 << PB; p++) { u32 r = P.cnt[p] & 15; if (r) memcpy(P.base + p * CAP + (P.cnt[p] - r), P.wc[p], 4 * r); } _mm_sfence();
}
static u8* table;
static u64 join() {                                         // sum over equal keys of weight * weight
  u64 total = 0; const u32 M = (1u << LOW) - 1;
  for (size_t p = 0; p < (size_t)1 << PB; p++) { u32 ca = A.cnt[p], cb = B.cnt[p], top = 0; const u32 *a = A.base + p * CAP, *b = B.base + p * CAP; if (!ca || !cb) continue;
    for (u32 i = 0; i < ca; i++) top |= (table[a[i] & M] += 1 + (a[i] >> 31));
    if (top & 0x80) { fprintf(stderr, "table overflow\n"); exit(5); }
    for (u32 i = 0; i < cb; i++) total += (u32)table[b[i] & M] << (b[i] >> 31);
    for (u32 i = 0; i < ca; i++) table[a[i] & M] = 0; }
  return total;
}
int main(int argc, char** argv) {
  if (argc < 3) { puts("usage: recount n stage|0 [b_from b_to [v_from v_to]]"); return 1; }
  auto arg = [&](int i, int d) { return argc > i ? atoi(argv[i]) : d; };
  n = arg(1, 0); int only = arg(2, 0), b0 = arg(3, 1), b1 = arg(4, 99), v0 = arg(5, 3), v1 = arg(6, 99), dir = getenv("DIR") ? atoi(getenv("DIR")) : 0;
  if (n < 6 || n > 17) return 1;
  N = 2 * n; S = 4 * n + 2; int bits = std::min(N - 2, 31), LA = (n - 2) / 2, LB = n - 2 - LA; KEY = (1u << bits) - 1; PB = std::max(3, bits - 20); LOW = bits - PB;
  table = (u8*)aligned_alloc(4096, std::max(4096, 1 << LOW)); memset(table, 0, 1 << LOW);
  for (Parts* P : {&A, &B}) if ((P->base = (u32*)mmap(0, 4096 * CAP * 4, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0)) == MAP_FAILED) return 1;
  for (int T = 0; T < 160; T++) { int s = T - N - 1; shl[T] = std::min(std::max(s, 0), 63); shr[T] = std::min(std::max(-s, 0), 63);
    notHalf[T] = ~(1ull << 63) & (T % 2 || T / 2 > 62 ? ~0ull : ~(1ull << T / 2)); }                    // never use one number twice
  u64 grand = 0;
  for (int k = 1; k <= n / 2 + 1; k++) { if (only && k != only) continue;
    int K = N + 1 - k; u64 SS = 0, HH = 0; revTip = 0; for (int x = k; x <= K; x++) revTip |= 1ull << (N + 1 - x);
    for (int x = 1; x <= N; x++) { put[x] = 1ull << x | (x == K ? 1ull << 63 : 0); mir[x] = 1ull << (N + 1 - x); }
    for (int b = std::max(k + 1, b0); b <= std::min(K, b1); b++) {
      U = ((1ull << (N + 1)) - 2) & ~(1ull << k) & ~(1ull << b); int rank[70], num[70], r = 0; for (int x = 1; x <= N; x++) if (U >> x & 1) { rank[x] = r; num[r++] = x; }
      auto bit = [](int i) { return i < 31 ? 1u << i : 0u; }; memset(pairKey, 0, sizeof pairKey); memset(lastKey, 0, sizeof lastKey);
      for (int T = 3; T < 2 * N; T++) for (int i = 0; i < r; i++) { int x = num[i], y = T - x; if (y < 1 || y > N || !(U >> y & 1)) continue;
        pairKey[T][i] = bit(i) ^ bit(rank[y]) ^ (x == K ? HEAVY : 0); lastKey[T][i] = bit(rank[y]) ^ (y == K ? HEAVY : 0); }
      u64 Sb = 0, Hb = 0, ea = 0, eb = 0;
      for (int v = std::max(3, v0); v <= std::min(S / 2, v1); v++) { arcs(LA, k, b, dir ? S - v : v, A, true); arcs(LB, k, b, dir ? v : S - v, B, false);
        ea += A.total; eb += B.total; (2 * v < S ? Sb : Hb) += join(); }
      printf("n=%d stage=%d b=%d S=%llu H=%llu arcsA=%llu arcsB=%llu\n", n, k, b, (unsigned long long)Sb, (unsigned long long)Hb, (unsigned long long)ea, (unsigned long long)eb); fflush(stdout);
      SS += Sb; HH += Hb; }
    printf("n=%d stage %d (tips %d..%d, with %d or %d among them): %llu stars\n", n, k, k, K, k, K, (unsigned long long)((2 * SS + HH) / 2)); fflush(stdout);
    grand += 2 * SS + HH; }                                 // every star is met twice: once per direction around the star
  if (!only && b0 == 1 && b1 == 99 && v0 == 3 && v1 == 99) printf("a(%d) = %llu\n", n, (unsigned long long)(grand / 2));
}
