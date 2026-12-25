// fiveparts.cpp -- extents on five bells made of FIVE equal parts, counted by their first four changes, with fair random examples.
//
// A block of 24 changes is rung five times and must produce all 120 rows.  If the block ends in row g (a renaming of the bells that
// is a 5-cycle), then part i+1 is part 1 with the bells renamed by g^i.  Glue together rows that differ by such a renaming:
// 24 classes remain, and the block has to visit each class once.  There are 6 groups of renamings of order 5, one run for each.
// Method: a table over (set of 12 classes, last class, renaming collected) holds the number of ways to walk 12 changes;
// all first halves are listed one by one and completed with one look into the table.
// usage: fiveparts g0 g1     groups g0..g1-1 of the six (10 seconds and 1.3 GB each)       g++ -O3 -march=native -o fiveparts fiveparts.cpp
// output (JSON): per group the total, then the number of extents for every way to begin (4 changes), then random examples
#include <bits/stdc++.h>
using namespace std;
typedef uint64_t u64;
typedef uint32_t u32;
static const int SW[7][2] = {
    {0, 2},  {1, 3},  {0, 3}, {0, -1},
    {1, -1}, {2, -1}, {3, -1}};  // changes 0..6 = 5, 1, 3, 345, 145, 125, 123 (named by the places that stay)
struct Ed {
  int v, k, c;
};
static vector<Ed> E[24];
static const int m = 23, h = 12;
static vector<u32> idx((size_t)1 << m);
static vector<u32> tab;
static u64 pre[2401];
static u64 total, allt;
static int path[24];
static mt19937_64 rng(1677);
struct Pick {
  int first[12];
  u32 rest = 0;
  int v = 0, a = 0;
};
static vector<Pick> picks;
static const int NP = 40;
static u64 want[NP + 1];                       // sorted random ranks
static void dfs(int d, int v, u32 S, int a) {  // S = classes visited (without the start), v = current class
  if (d == h) {
    u32 T = (((u32)1 << m) - 1) ^ S;
    T |= 1u << (v - 1);
    const u32* t = &tab[((size_t)idx[T] * m + (v - 1)) * 5];
    u64 all = (u64)t[0] + t[1] + t[2] + t[3] + t[4], good = all - t[a];  // second half reversed collects b, total a-b must not be 0
    if (!all) return;
    allt += all;
    if (!good) return;
    total += good;
    pre[((path[0] * 7 + path[1]) * 7 + path[2]) * 7 + path[3]] += good;
    while (picks.size() < (size_t)NP && want[picks.size()] < total) {
      Pick p;
      memcpy(p.first, path, sizeof p.first);
      p.rest = T;
      p.v = v;
      p.a = a;
      picks.push_back(p);
    }
    return;
  }
  for (auto& e : E[v])
    if (e.v && !(S >> (e.v - 1) & 1)) {
      path[d] = e.c;
      dfs(d + 1, e.v, S | 1u << (e.v - 1), (a + e.k) % 5);
    }
}
static vector<vector<int>> seconds;
static int sp[12];
static void back(int d, int v, u32 left, int a,
                 int bad) {  // from the start, 12 changes through all of 'left' ending in class 'goal' (= last remaining)
  extern int goal;
  if (d == h) {
    if (v == goal && a != bad) seconds.push_back(vector<int>(sp, sp + 12));
    return;
  }
  for (auto& e : E[v])
    if (e.v && (left >> (e.v - 1) & 1) && (e.v != goal || d == h - 1)) {
      sp[d] = e.c;
      back(d + 1, e.v, left & ~(1u << (e.v - 1)), (a + e.k) % 5, bad);
    }
}
int goal;
int main(int argc, char** argv) {
  int g0 = argc > 1 ? atoi(argv[1]) : 0, g1 = argc > 2 ? atoi(argv[2]) : 6;  // which of the 6 groups
  vector<string> rows;
  string s = "12345";
  do rows.push_back(s);
  while (next_permutation(s.begin(), s.end()));
  vector<string> gs;
  set<string> used;
  for (auto& g : rows) {
    string q = "12345";
    int o = 0;
    vector<string> pw;
    do {
      for (auto& c : q) c = g[c - '1'];
      o++;
      pw.push_back(q);
    } while (q != "12345");
    if (o == 5 && !used.count(g)) {
      gs.push_back(g);
      for (auto& x : pw) used.insert(x);
    }
  }
  printf("{\"groups\":[");
  map<string, u64> P;
  vector<string> ex;
  u64 grand = 0;
  for (size_t gi = g0; gi < (size_t)g1; gi++) {
    string g = gs[gi];
    for (auto& e : E) e.clear();
    int n = 0;
    map<string, pair<int, int>> cl;
    vector<string> rep;
    for (auto& r : rows)
      if (!cl.count(r)) {
        string q = r;
        int k = 0;
        do {
          cl[q] = {n, k++};
          for (auto& c : q) c = g[c - '1'];
        } while (q != r);
        rep.push_back(r);
        n++;
      }
    for (int u = 0; u < 24; u++)
      for (int c = 0; c < 7; c++) {
        string q = rep[u];
        for (int z = 0; z < 2; z++)
          if (SW[c][z] >= 0) swap(q[SW[c][z]], q[SW[c][z] + 1]);
        auto t = cl[q];
        assert(t.first != u);
        E[u].push_back({t.first, t.second, c});
      }
    vector<u32> prev((size_t)m * 5, 0), cur, setsPrev = {0}, sets;
    for (int k = 1; k <= h; k++) {
      sets.clear();
      for (u64 S = ((u64)1 << k) - 1; S < ((u64)1 << m);) {
        idx[S] = sets.size();
        sets.push_back((u32)S);
        u64 c = S & -S, r = S + c;
        S = (((r ^ S) >> 2) / c) | r;
      }
      cur.assign(sets.size() * (size_t)m * 5, 0);
      if (k == 1)
        for (auto& e : E[0]) cur[(size_t)idx[1u << (e.v - 1)] * m * 5 + (e.v - 1) * 5 + e.k]++;
      else
        for (size_t i = 0; i < setsPrev.size(); i++) {
          u32 S = setsPrev[i];
          for (u32 q = S; q; q &= q - 1) {
            int v = __builtin_ctz(q);
            u32* src = &prev[(i * m + v) * 5];
            if (!(src[0] | src[1] | src[2] | src[3] | src[4])) continue;
            for (auto& e : E[v + 1])
              if (e.v && !(S >> (e.v - 1) & 1)) {
                int t = e.v - 1;
                u32* dst = &cur[((size_t)idx[S | 1u << t] * m + t) * 5];
                for (int a = 0; a < 5; a++) {
                  u32& x = dst[(a + e.k) % 5];
                  x += src[a];
                  if (x < src[a]) {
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
    tab.swap(
        prev);  // the total first (both halves from the table), so that fair random ranks can be drawn before the listing starts
    u64 tot = 0;
    for (size_t i = 0; i < setsPrev.size(); i++) {
      u32 S = setsPrev[i];
      for (u32 q = S; q; q &= q - 1) {
        int v = __builtin_ctz(q);
        u32 T = ((((u32)1 << m) - 1) ^ S) | (1u << v);
        u32 *a = &tab[(i * m + v) * 5], *b = &tab[((size_t)idx[T] * m + v) * 5];
        for (int x = 0; x < 5; x++)
          for (int y = 0; y < 5; y++)
            if (x != y) tot += (u64)a[x] * b[y];
      }
    }
    rng.seed(1677 + gi);
    for (int i = 0; i < NP; i++) want[i] = rng() % tot;
    want[NP] = ~0ull;
    sort(want, want + NP);
    total = allt = 0;
    memset(pre, 0, sizeof pre);
    picks.clear();
    dfs(0, 0, 0, 0);
    assert(total == tot && picks.size() == (size_t)NP);
    printf("%s{\"g\":\"%s\",\"extents\":%llu,\"tours\":%llu}", gi > (size_t)g0 ? "," : "", g.c_str(), (unsigned long long)total,
           (unsigned long long)allt);
    fflush(stdout);
    grand += total;
    for (int i = 0; i < 2401; i++)
      if (pre[i]) {
        string q;
        int x = i;
        for (int z = 0; z < 4; z++) {
          q = char('0' + x % 7) + q;
          x /= 7;
        }
        P[q] += pre[i];
      }
    for (auto& p : picks) {
      seconds.clear();
      goal = p.v;
      back(0, 0, p.rest, 0, p.a);
      assert(seconds.size());
      auto& w = seconds[rng() % seconds.size()];
      string q;
      for (int z = 0; z < 12; z++) q += char('0' + p.first[z]);
      for (int z = 11; z >= 0; z--) q += char('0' + w[z]);
      ex.push_back(q);
    }
  }
  printf("],\"total\":%llu,\n\"begin4\":{", (unsigned long long)grand);
  bool f = true;
  for (auto& x : P) {
    printf("%s\"%s\":%llu", f ? "" : ",", x.first.c_str(), (unsigned long long)x.second);
    f = false;
  }
  printf("},\n\"examples\":[");
  for (size_t i = 0; i < ex.size(); i++) printf("%s\"%s\"", i ? "," : "", ex[i].c_str());
  printf("]}\n");
}
