// parts.cpp -- count the extents on five bells that are made of p equal parts (p = 2..6).
//
// An extent rings all 120 rows once and comes back to rounds.  It has p equal parts when its 120 changes are one block of
// n = 120/p changes rung p times.  If the block turns rounds into the row g, then g has order p and every later part is the first
// part with its bells renamed by g.  So: glue together rows that differ by a renaming g^k (120/p = n classes); the block must visit
// every class exactly once and come back to the class of rounds having collected a renaming g^K with K prime to p.
// Two independent ways to count these closed tours:
//   A  subset table: ways to walk n/2 changes through a given set of classes, then fit two halves together
//   B  Karp's inclusion-exclusion: closed walks of n changes that may repeat classes but stay inside a set T, with signs
// usage: parts A|B row_g [piece pieces]      row_g like 23451 (order 5) or 23154 (order 6); method B can be split into pieces
// g++ -O3 -march=native -o parts parts.cpp   (AVX-512; A needs 1.5 GB for five parts and seconds, B about ten minutes)
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
typedef uint64_t u64;
typedef uint32_t u32;
static const int SW[7][2] = {{0, -1}, {1, -1}, {2, -1}, {3, -1}, {0, 2}, {0, 3}, {1, 3}};
static int n, p;
static vector<array<int, 3>> E[64];  // E[u] = {v, voltage, change}
int main(int argc, char** argv) {
  char how = argv[1][0];
  string g = argv[2];
  vector<string> rows;
  string s = "12345";
  do rows.push_back(s);
  while (next_permutation(s.begin(), s.end()));
  auto ren = [&](const string& r) {
    string q = r;
    for (auto& c : q) c = g[c - '1'];
    return q;
  };  // rename the bells by g
  map<string, pair<int, int>> cl;
  for (auto& r : rows)
    if (!cl.count(r)) {
      string q = r;
      int k = 0;
      do {
        cl[q] = {n, k++};
        q = ren(q);
      } while (q != r);
      p = k;
      n++;
    }  // class, power of g
  if (n * p != 120) {
    puts("renaming does not act freely?");
    return 1;
  }
  vector<string> rep(n);
  for (auto& c : cl)
    if (c.second.second == 0) rep[c.second.first] = c.first;
  for (int u = 0; u < n; u++)
    for (int c = 0; c < 7; c++) {
      string q = rep[u];
      for (int z = 0; z < 2; z++)
        if (SW[c][z] >= 0) swap(q[SW[c][z]], q[SW[c][z] + 1]);
      auto t = cl[q];
      if (t.first != u) E[u].push_back({t.first, t.second, c});
    }
  int deg = 0;
  for (int u = 0; u < n; u++) deg += E[u].size();
  vector<u64> H(p, 0);
  if (how == 'A') {
    int m = n - 1, h = n / 2;  // classes 1..m ; first half: h steps
    vector<u32> idx((size_t)1 << m);
    vector<u32> prev, cur;
    vector<u32> setsPrev = {0}, sets;  // level k: sets of k classes visited after rounds, the last one is the end
    // table level k : cur[rank*m*p + end*p + volt]
    prev.assign((size_t)m * p, 0);
    for (int k = 1; k <= h; k++) {
      sets.clear();  // all k-subsets in order
      for (u32 S = ((u32)1 << k) - 1; S < ((u64)1 << m);) {
        idx[S] = sets.size();
        sets.push_back(S);
        u32 c = S & -S, r = S + c;
        if (!c) break;
        u64 nx = (((u64)(r ^ S) >> 2) / c) | r;
        if (nx >= ((u64)1 << m)) break;
        S = (u32)nx;
      }
      cur.assign(sets.size() * (size_t)m * p, 0);
      if (k == 1) {
        for (auto& e : E[0]) cur[(size_t)idx[1u << (e[0] - 1)] * m * p + (e[0] - 1) * p + e[1]]++;
      } else
        for (size_t i = 0; i < setsPrev.size(); i++) {
          u32 S = setsPrev[i];
          for (int v = 0; v < m; v++)
            if (S >> v & 1) {
              u32* src = &prev[(i * m + v) * p];
              bool z = true;
              for (int a = 0; a < p; a++)
                if (src[a]) z = false;
              if (z) continue;
              for (auto& e : E[v + 1])
                if (e[0] && !(S >> (e[0] - 1) & 1)) {
                  int t = e[0] - 1;
                  u32* dst = &cur[((size_t)idx[S | 1u << t] * m + t) * p];
                  for (int a = 0; a < p; a++) {
                    int b = a + e[1];
                    if (b >= p) b -= p;
                    if (__builtin_add_overflow(dst[b], src[a], &dst[b])) {
                      puts("overflow");
                      return 1;
                    }
                  }
                }
            }
        }
      prev.swap(cur);
      setsPrev = sets;
    }
    // two halves meeting in class v: interiors complementary. n even.
    if (n % 2) {
      puts("n odd");
      return 1;
    }
    u32 full = (u32)(((u64)1 << m) - 1);
    for (size_t i = 0; i < setsPrev.size(); i++) {
      u32 S = setsPrev[i];
      for (int v = 0; v < m; v++)
        if (S >> v & 1) {
          u32 T = (full ^ S) | (1u << v);
          u32 *a = &prev[(i * m + v) * p], *b = &prev[((size_t)idx[T] * m + v) * p];
          for (int x = 0; x < p; x++)
            if (a[x])
              for (int y = 0; y < p; y++) H[(x - y + p) % p] += (u64)a[x] * b[y];
        }
    }
  } else {
    // W[v] = vector over voltages of the number of walks rounds->v inside T
    int m = n - 1, h = n / 2;
    if (n % 2) {
      puts("n odd");
      return 1;
    }
    __m512i rot[8];
    for (int k = 0; k < p; k++) {
      alignas(64) u64 q[8];
      for (int z = 0; z < 8; z++) q[z] = z < p ? (z - k + p) % p : z;
      rot[k] = _mm512_load_si512(q);
    }
    int j0 = argc > 3 ? atoi(argv[3]) : 0, j1 = argc > 4 ? atoi(argv[4]) : 1;
    u64 lo = ((u64)1 << m) * j0 / j1, hi = ((u64)1 << m) * (j0 + 1) / j1;
    for (u64 T = lo; T < hi; T++) {
      u64 A = T << 1 | 1;
      int vs[64], nv = 0;
      for (u64 a = A; a; a &= a - 1) vs[nv++] = __builtin_ctzll(a);
      __m512i W[64], X[64];
      for (int i = 0; i < nv; i++) W[vs[i]] = _mm512_setzero_si512();
      W[0] = _mm512_set_epi64(0, 0, 0, 0, 0, 0, 0, 1);
      static struct {
        int v, k;
      } L[64][8];
      int d[64];
      for (int i = 0; i < nv; i++) {
        int v = vs[i];
        d[i] = 0;
        for (auto& e : E[v])
          if (A >> e[0] & 1) L[i][d[i]++] = {e[0], (p - e[1]) % p};
      }  // walk into v from e[0]: voltage is minus that of v->e[0]
      for (int s = 0; s < h; s++) {
        for (int i = 0; i < nv; i++) {
          __m512i a = _mm512_setzero_si512();
          for (int j = 0; j < d[i]; j++) a = _mm512_add_epi64(a, _mm512_permutexvar_epi64(rot[L[i][j].k], W[L[i][j].v]));
          X[i] = a;
        }
        for (int i = 0; i < nv; i++) W[vs[i]] = X[i];
      }
      u64 sg = ((m - __builtin_popcountll(T)) & 1) ? -1ull : 1ull;
      for (int i = 0; i < nv; i++) {
        alignas(64) u64 w[8];
        _mm512_store_si512(w, W[vs[i]]);
        for (int x = 0; x < p; x++)
          for (int y = 0; y < p; y++) H[(x - y + p) % p] += sg * w[x] * w[y];
      }
    }
  }
  printf("%c g=%s order %d classes %d roads %d :", how, g.c_str(), p, n, deg / 2);
  u64 good = 0, all = 0;
  for (int K = 0; K < p; K++) {
    printf(" K%d=%llu", K, (unsigned long long)H[K]);
    all += H[K];
    if (__gcd(K, p) == 1) good += H[K];
  }
  printf("  tours %llu  good %llu\n", (unsigned long long)all, (unsigned long long)good);
}
