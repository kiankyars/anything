// second_opinion_walks.cpp -- an independent recount of the table "ringing n different rows on five bells" (OEIS A324944, A324945).
// Written by a referee from the definition, before looking at the other programs in this folder.
//
// Cut every ringing in the middle: two walks without repeats that start in the same row and share no other row (and, for the ways
// home, end in the same row).  Number of pairs without a common row = sum over all sets T of rows of (-1)^|T| * (walks through all
// of T, first kind) * (same, second kind).  Each walk is a bit mask of the rows it uses; equal masks are merged, and the list is kept
// SORTED.  To deal with one row, split the list at the top bit into L0 (row not used) and L1 (row used, bit removed), then
//     pairs(L) = pairs(merge(L0, L1)) - pairs(L1),
// which needs nothing but merging of sorted lists.  Short lists are finished by testing all pairs (AVX-512).
// Arithmetic is modulo 2^64; the true results are smaller, so they come out exactly.
//
// g++ -O3 -march=native -o walks second_opinion_walks.cpp
//   ./walks home m1 m2 32 [part parts]   ways home with n = m1+m2 rows (m1 = m2 or m1 = m2+1), one line per half-way row (44 classes;
//                                        the same numbers as closed_by_halfway_row in data.json).  "0 44" does only the first class.
//                                        10 10: 10 s for n = 20.   12 12: 5 to 15 s per class for n = 24.
//   ./walks open m1 m2 32 [i0 i1]        ways to ring n = m1+m2+1 rows (m1 = m2 or m1 = m2+1).  9 9: 6 s for n = 19.  With i0 i1: only the
//                                        share of rows i0..i1-1 in the order of peeling (pieces that need less memory; the result is
//                                        allpairs + the sum of the shares, modulo 2^64).  For n = 23: 0 29, 29 41, 41 59, 59 119.
#include <immintrin.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <ctime>
#include <sys/mman.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 K;
typedef array<int, 5> P5;
static vector<P5> R;
static int idx(const P5& p) { return lower_bound(R.begin(), R.end(), p) - R.begin(); }
static P5 mul(const P5& a, const P5& b) {
  P5 r;
  for (int i = 0; i < 5; i++) r[i] = a[b[i]];
  return r;
}
static int nb[120][7], mir[120], inv_[120];
static K bitof[120];
static int LEAF = 16;
static u64 work_ = 0, work128 = 0;
template <class KT, int W>
struct __attribute__((packed, aligned(8))) En {
  KT k;
  u64 w[W];
};
static inline int tb(K k) {
  u64 h = k >> 64;
  return h ? 127 - __builtin_clzll(h) : 63 - __builtin_clzll((u64)k);
}
static inline int tb(u64 k) { return 63 - __builtin_clzll(k); }
// direct test of all pairs in a short list (AVX-512): sum over ordered pairs i,j with disjoint keys of a_i*b_j
static const int LMAX = 128;
template <class KT, int W>
static inline u64 leaf(const En<KT, W>* L, size_t n) {
  alignas(64) static u64 kl[LMAX + 8], kh[LMAX + 8], w0[LMAX + 8], w1[LMAX + 8];
  const bool wide = sizeof(KT) == 16;
  for (size_t i = 0; i < n; i++) {
    kl[i] = (u64)L[i].k;
    if (wide) kh[i] = (u64)((K)L[i].k >> 64);
    w0[i] = L[i].w[0];
    if (W == 2) w1[i] = L[i].w[W - 1];
  }
  for (size_t i = n; i < ((n + 7) & ~7ull); i++) {
    kl[i] = ~0ull;
    if (wide) kh[i] = ~0ull;
    w0[i] = 0;
    if (W == 2) w1[i] = 0;
  }
  u64 s = 0;
  if (L[0].k == 0) s += L[0].w[0] * L[0].w[W - 1];
  for (size_t i = 1; i < n; i++) {
    __m512i q = _mm512_set1_epi64(kl[i]), qh;
    if (wide) qh = _mm512_set1_epi64(kh[i]);
    __m512i a = _mm512_setzero_si512(), b = a;
    size_t last = i >> 3;
    for (size_t j = 0; j <= last; j++) {
      __mmask8 m = _mm512_testn_epi64_mask(q, _mm512_load_si512(kl + 8 * j));
      if (wide) m &= _mm512_testn_epi64_mask(qh, _mm512_load_si512(kh + 8 * j));
      if (j == last) m &= (1u << (i & 7)) - 1;
      a = _mm512_mask_add_epi64(a, m, a, _mm512_load_si512(w0 + 8 * j));
      if (W == 2) b = _mm512_mask_add_epi64(b, m, b, _mm512_load_si512(w1 + 8 * j));
    }
    if (W == 1) s += 2 * w0[i] * (u64)_mm512_reduce_add_epi64(a);
    else s += w0[i] * (u64)_mm512_reduce_add_epi64(b) + w1[i] * (u64)_mm512_reduce_add_epi64(a);
  }
  return s;
}
template <class KT, int W>
static inline size_t mergeto(const En<KT, W>* a, size_t na, const En<KT, W>* b, size_t nbb,
                             En<KT, W>* out) {  // a[na],b[nbb] must be readable sentinels larger than every key
  size_t i = 0, j = 0, o = 0;
  while (i < na || j < nbb) {
    KT x = a[i].k, y = b[j].k;
    bool ta = x <= y, tbb = y <= x;
    out[o].k = ta ? x : y;
    for (int w = 0; w < W; w++) out[o].w[w] = (a[i].w[w] & -(u64)ta) + (b[j].w[w] & -(u64)tbb);
    i += ta;
    j += tbb;
    o++;
  }
  return o;
}
template <int W>
static u64 G(const En<u64, W>* L, size_t n, char* mem) {
  typedef En<u64, W> T;
  u64 res = 0;
  T* buf[2] = {(T*)mem, (T*)mem + n + 2};
  T* nx = buf[1] + n + 2;
  int w = 0;
  for (;;) {
    if (n == 0) return res;
    if ((int)n <= LEAF) return res + leaf<u64, W>(L, n);
    int b = tb(L[n - 1].k);
    u64 bit = 1ull << b;
    size_t lo = 0, hi = n;
    while (lo < hi) {
      size_t m = (lo + hi) / 2;
      if (L[m].k < bit) lo = m + 1;
      else hi = m;
    }
    size_t s = lo, n1 = n - s;
    work_ += n;
    for (size_t i = 0; i < n1; i++) {
      nx[i] = L[s + i];
      nx[i].k ^= bit;
    }
    nx[n1].k = ~0ull;
    res -= G<W>(nx, n1, (char*)(nx + n1 + 1));
    T* out = buf[w];
    if (out == L) {
      w ^= 1;
      out = buf[w];
    }
    n = mergeto<u64, W>(L, s, nx, n1, out);
    out[n].k = ~0ull;
    L = out;
    w ^= 1;
  }
}
template <int W>
static u64 G(const En<K, W>* L, size_t n, char* mem) {
  typedef En<K, W> T;
  u64 res = 0;
  mem = (char*)(((size_t)mem + 15) & ~15ull);
  T* buf[2] = {(T*)mem, (T*)mem + n + 2};
  T* nx = buf[1] + n + 2;
  int w = 0;
  for (;;) {
    if (n == 0) return res;
    if ((int)n <= LEAF) return res + leaf<K, W>(L, n);
    int b = tb(L[n - 1].k);
    if (b < 63) {
      typedef En<u64, W> S;
      S* q = (S*)nx;
      for (size_t i = 0; i < n; i++) {
        q[i].k = (u64)L[i].k;
        for (int z = 0; z < W; z++) q[i].w[z] = L[i].w[z];
      }
      q[n].k = ~0ull;
      return res + G<W>(q, n, (char*)(q + n + 1));
    }
    K bit = (K)1 << b;
    size_t lo = 0, hi = n;
    while (lo < hi) {
      size_t m = (lo + hi) / 2;
      if (L[m].k < bit) lo = m + 1;
      else hi = m;
    }
    size_t s = lo, n1 = n - s;
    work128 += n;
    for (size_t i = 0; i < n1; i++) {
      nx[i] = L[s + i];
      nx[i].k ^= bit;
    }
    nx[n1].k = ~(K)0;
    res -= G<W>(nx, n1, (char*)(nx + n1 + 1));
    T* out = buf[w];
    if (out == L) {
      w ^= 1;
      out = buf[w];
    }
    n = mergeto<K, W>(L, s, nx, n1, out);
    out[n].k = ~(K)0;
    L = out;
    w ^= 1;
  }
}
template <int W>
static void compress(vector<En<K, W>>& A) {
  sort(A.begin(), A.end(), [](const En<K, W>& x, const En<K, W>& y) { return x.k < y.k; });
  size_t o = 0;
  for (size_t i = 0; i < A.size();) {
    auto e = A[i++];
    while (i < A.size() && A[i].k == e.k) {
      for (int w = 0; w < W; w++) e.w[w] += A[i].w[w];
      i++;
    }
    A[o++] = e;
  }
  A.resize(o);
  En<K, W> z;
  memset(&z, 0, sizeof z);
  z.k = ~(K)0;
  A.push_back(z);
}  // last = sentinel
static char* mem_;
// ---- enumeration of self avoiding walks from row 0
static int st_[32];
static bool on_[120];
static int dv_[120];  // dv_ = distance to the end point (all 0 for open walks)

template <class F>
static void walk(int x, int left, int d, int end, F& f) {
  if (left == 0) {
    if (end < 0 || x == end) f(d);
    return;
  }
  for (int c = 0; c < 7; c++) {
    int y = nb[x][c];
    if (on_[y] || dv_[y] >= left || (y == end && left > 1)) continue;
    on_[y] = 1;
    st_[d] = y;
    walk(y, left - 1, d + 1, end, f);
    on_[y] = 0;
  }
}
static double secs(clock_t t0) { return double(clock() - t0) / CLOCKS_PER_SEC; }
template <int W>
static u64 closedAt(int v, int m1, int m2, size_t& raw, size_t& dis) {  // interior rows only
  for (int x = 0; x < 120; x++) dv_[x] = -1;
  {
    vector<int> q = {v};
    dv_[v] = 0;
    for (size_t i = 0; i < q.size(); i++)
      for (int c = 0; c < 7; c++) {
        int y = nb[q[i]][c];
        if (dv_[y] < 0) {
          dv_[y] = dv_[q[i]] + 1;
          q.push_back(y);
        }
      }
  }
  vector<u64> fr(120, 0);
  auto cnt = [&](int d) {
    for (int i = 0; i < d - 1; i++) fr[st_[i]]++;
    raw++;
  };
  walk(0, m1, 0, v, cnt);
  if (W == 2) walk(0, m2, 0, v, cnt);
  vector<int> o;
  for (int x = 1; x < 120; x++) o.push_back(x);
  stable_sort(o.begin(), o.end(), [&](int a, int b) { return fr[a] < fr[b]; });
  for (int i = 0; i < 119; i++) bitof[o[i]] = (K)1 << (118 - i);
  vector<En<K, W>> A;
  int wh = 0;
  auto put = [&](int d) {
    En<K, W> e;
    memset(&e, 0, sizeof e);
    for (int i = 0; i < d - 1; i++) e.k |= bitof[st_[i]];
    e.w[wh] = 1;
    A.push_back(e);
  };
  walk(0, m1, 0, v, put);
  if (W == 2) {
    wh = 1;
    walk(0, m2, 0, v, put);
  }
  compress<W>(A);
  dis += A.size() - 1;
  return G<W>(A.data(), A.size() - 1, mem_);
}
// all pairs of an m1-walk and an m2-walk from the same row without another common row; W = 1 if m1 = m2, else 2
template <int W>
static void openPairs(int m1, int m2, int i0, int i1, clock_t t0) {
  vector<u64> fr(120, 0);
  u64 made[2] = {0, 0};  // how many walks of each kind
  int kind = 0, fm = min(m1, 8);
  auto cnt = [&](int d) {
    for (int i = 0; i < d; i++) fr[st_[i]]++;
  };
  walk(0, fm, 0, -1, cnt);
  vector<int> o;
  for (int x = 1; x < 120; x++) o.push_back(x);
  sort(o.begin(), o.end(), [&](int a, int b) {
    if (fr[a] != fr[b]) return fr[a] < fr[b];
    int A = min(a, mir[a]), B = min(b, mir[b]);
    if (A != B) return A < B;
    return a < b;
  });
  // keep mirror pairs together; do not cut a pair at a range end
  if (i1 < 119 && mir[o[i1 - 1]] == o[i1] && mir[o[i1]] != o[i1]) {
    fprintf(stderr, "range end cuts a mirror pair\n");
    exit(1);
  }
  if (i0 > 0 && mir[o[i0 - 1]] == o[i0] && mir[o[i0]] != o[i0]) {
    fprintf(stderr, "range start cuts a mirror pair\n");
    exit(1);
  }
  for (int i = 0; i < 119; i++) bitof[o[i]] = i < i0 ? (K)0 : (K)1 << (118 - i);
  K need = 0;
  for (int i = i0; i < i1; i++) need |= (K)1 << (118 - i);
  typedef En<K, W> T;
  vector<T> A, B;
  size_t raw = 0;
  const size_t CH = 8000000;
  A.reserve(CH);
  auto flush = [&]() {
    if (A.empty()) return;
    compress<W>(A);
    if (B.empty()) {
      B.swap(A);
    } else {
      vector<T> D(A.size() + B.size());
      size_t n = mergeto<K, W>(A.data(), A.size() - 1, B.data(), B.size() - 1, D.data());
      D[n].k = ~(K)0;
      D.resize(n + 1);
      B.swap(D);
    }
    A.clear();
  };
  auto put = [&](int d) {
    made[kind]++;
    K k = 0;
    for (int i = 0; i < d; i++) k |= bitof[st_[i]];
    if (!(k & need)) return;
    raw++;
    T e;
    memset(&e, 0, sizeof e);
    e.k = k;
    e.w[kind] = 1;
    A.push_back(e);
    if (A.size() == CH) flush();
  };
  walk(0, m1, 0, -1, put);
  if (W == 2) {
    kind = 1;
    walk(0, m2, 0, -1, put);
  }
  flush();
  { vector<T>().swap(A); }
  size_t dis = B.empty() ? 0 : B.size() - 1;
  double tg = secs(t0);
  u64 tot = 0;
  vector<T> L;
  L.swap(B);
  size_t n = dis;
  for (int i = i0; i < i1 && n;) {
    int v = o[i];
    bool pair = mir[v] != v;
    if (pair && (i + 1 >= 119 || o[i + 1] != mir[v])) {
      fprintf(stderr, "order problem\n");
      exit(1);
    }
    auto lb = [&](K x) {
      size_t lo = 0, hi = n;
      while (lo < hi) {
        size_t mm = (lo + hi) / 2;
        if (L[mm].k < x) lo = mm + 1;
        else hi = mm;
      }
      return lo;
    };
    T sent;
    memset(&sent, 0, sizeof sent);
    sent.k = ~(K)0;
    K b1 = (K)1 << (118 - i);
    if (!pair) {
      size_t s = lb(b1);
      vector<T> X(L.begin() + s, L.begin() + n);
      for (auto& e : X) e.k ^= b1;
      X.push_back(sent);
      tot -= G<W>(X.data(), X.size() - 1, mem_);
      vector<T> O(n + 1);
      L[s].k = ~(K)0;
      size_t q = mergeto<K, W>(L.data(), s, X.data(), X.size() - 1, O.data());
      O[q] = sent;
      O.resize(q + 1);
      L.swap(O);
      n = q;
      i++;
    } else {
      K b2 = (K)1 << (118 - i - 1);
      size_t s01 = lb(b2), s10 = lb(b1), s11 = lb(b1 | b2);  // 00 | 01 | 10 | 11
      auto seg = [&](size_t a, size_t b) {
        vector<T> X(L.begin() + a, L.begin() + b);
        for (auto& e : X) e.k &= ~(b1 | b2);
        X.push_back(sent);
        return X;
      };
      vector<T> X00 = seg(0, s01), X01 = seg(s01, s10), X10 = seg(s10, s11), X11 = seg(s11, n);
      { vector<T>().swap(L); }
      if (X11.size() > 1) tot += G<W>(X11.data(), X11.size() - 1, mem_);
      vector<T> Y(X10.size() + X11.size());
      size_t q = mergeto<K, W>(X10.data(), X10.size() - 1, X11.data(), X11.size() - 1, Y.data());
      Y[q] = sent;
      Y.resize(q + 1);
      tot -= 2 * G<W>(Y.data(), q, mem_);
      vector<T> Z(X00.size() + X01.size());
      q = mergeto<K, W>(X00.data(), X00.size() - 1, X01.data(), X01.size() - 1, Z.data());
      Z[q] = sent;
      Z.resize(q + 1);
      {
        vector<T>().swap(X00);
        vector<T>().swap(X01);
      }
      vector<T> O(Z.size() + Y.size());
      q = mergeto<K, W>(Z.data(), Z.size() - 1, Y.data(), Y.size() - 1, O.data());
      O[q] = sent;
      O.resize(q + 1);
      L.swap(O);
      n = q;
      i += 2;
    }
  }
  u64 all = made[0] * made[W - 1];
  if (i0 == 0 && i1 == 119) printf("open(%d) = %llu  ", m1 + m2 + 1, all + tot);
  printf("[%d+%d] rows [%d,%d) allpairs %llu share %llu walks %zu distinct %zu work %llu+%llu leaf %d list %.1fs total %.1fs\n", m1, m2, i0, i1, all,
         tot, raw, dis, work_, work128, LEAF, tg, secs(t0));
}
int main(int argc, char** argv) {
  string mode = argv[1];
  clock_t t0 = clock();
  P5 p = {0, 1, 2, 3, 4};
  do R.push_back(p);
  while (next_permutation(p.begin(), p.end()));
  vector<P5> C;
  for (auto& g : R) {
    bool ok = true;
    for (int i = 0; i < 5; i++)
      if (abs(g[i] - i) > 1) ok = false;
    if (ok && idx(g) != 0) C.push_back(g);
  }
  if (C.size() != 7) return 1;
  for (int x = 0; x < 120; x++) {
    for (int c = 0; c < 7; c++) nb[x][c] = idx(mul(R[x], C[c]));
    P5 q;
    for (int i = 0; i < 5; i++) q[i] = 4 - R[x][4 - i];
    mir[x] = idx(q);
    for (int i = 0; i < 5; i++) q[R[x][i]] = i;
    inv_[x] = idx(q);
  }
  mem_ = (char*)mmap(0, 64ull << 30, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  on_[0] = 1;
  if (mode == "home") {
    int m1 = atoi(argv[2]), m2 = atoi(argv[3]);
    LEAF = atoi(argv[4]);
    int part = argc > 5 ? atoi(argv[5]) : 0, parts = argc > 6 ? atoi(argv[6]) : 1;
    u64 tot = 0;
    size_t raw = 0, dis = 0;
    int cls = 0;
    for (int v = 1; v < 120; v++) {
      int o[4] = {v, mir[v], inv_[v], mir[inv_[v]]};
      sort(o, o + 4);
      int mult = unique(o, o + 4) - o;
      if (o[0] != v) continue;
      if (cls++ % parts != part) continue;
      size_t d0 = dis;
      double s0 = secs(t0);
      u64 g = m1 == m2 ? closedAt<1>(v, m1, m2, raw, dis) : closedAt<2>(v, m1, m2, raw, dis);
      tot += g * mult;
      if (m1 + m2 >= 19) {
        printf("  end %d mult %d value %llu distinct %zu %.1fs\n", v, mult, g, dis - d0, secs(t0) - s0);
        fflush(stdout);
      }
    }
    printf("home(%d) part %d/%d = %llu [%d+%d] walks %zu distinct %zu work %llu+%llu leaf %d total %.1fs\n", m1 + m2, part, parts, tot, m1,
           m2, raw, dis, work_, work128, LEAF, secs(t0));
  }
  if (mode == "open") {
    int m1 = atoi(argv[2]), m2 = atoi(argv[3]);
    LEAF = atoi(argv[4]);
    int i0 = argc > 5 ? atoi(argv[5]) : 0, i1 = argc > 6 ? atoi(argv[6]) : 119;
    if (m1 == m2) openPairs<1>(m1, m2, i0, i1, t0);
    else openPairs<2>(m1, m2, i0, i1, t0);
  }
}
