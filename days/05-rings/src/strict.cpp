// strict.cpp -- extents in p equal parts that also obey the ringers' old wish that no bell stays in one place for more than two rows
// running (so two changes in a row never leave the same place unmoved, also across the join of two parts).
// A plain search: every one of them is listed.  Output is JSON, with every block as a string of digits 0..6 (order of NM below).
// "classes": how many are left if starting point, direction and mirror image are ignored.  For p = 5 that must be 101, the number
// found by Richard Smith in 2006.  With the word "single" the rule is dropped, but only one swap at a time is allowed: 3799 classes for
// p = 5, also published by him (http://ex-parrot.com/~richard/doubles/extents/).
// usage: strict p [single]      (p = 4, 5 or 6 equal parts: seconds)      g++ -O3 -o strict strict.cpp
#include <bits/stdc++.h>
using namespace std;
typedef uint64_t u64;
static const int SW[7][2] = {{0, 2}, {1, 3}, {0, 3}, {0, -1}, {1, -1}, {2, -1}, {3, -1}};
static const char* NM[7] = {"5", "1", "3", "345", "145", "125", "123"};
struct Ed {
  int v, k;  // leads to class v and collects the renaming g^k
};
static Ed E[60][7];
static bool okp[7][7];  // may change b follow change a?
static int n, p;
static u64 cnt, nodes;
static int path[64];
static vector<string> ex;
static bool single_only;
static string smallest(string w) {  // the same for every starting point, direction and mirror image
  string best = w;
  for (int f = 0; f < 4; f++) {
    string x = w;
    if (f & 1) reverse(x.begin(), x.end());
    if (f & 2)
      for (auto& c : x) c = "1026543"[c - '0'];
    for (size_t i = 0; i < x.size(); i++) best = min(best, x.substr(i) + x.substr(0, i));
  }
  return best;
}
// d changes rung, now in class v, classes in fr still to visit, renaming g^a collected so far, last change rung
static void dfs(int d, int v, u64 fr, int a, int last) {
  nodes++;
  for (int c = 0; c < 7; c++) {
    if (single_only ? c < 3 : last >= 0 && !okp[last][c]) continue;
    auto e = E[v][c];
    if (e.v == v) continue;
    if (d == n - 1) {
      if (e.v == 0 && (single_only || okp[c][path[0]]) && __gcd((a + e.k) % p, p) == 1) {
        cnt++;
        path[d] = c;
        if (ex.size() < 2000000) {
          string s;
          for (int i = 0; i < n; i++) s += char('0' + path[i]);
          ex.push_back(s);
        }
      }
    } else if (e.v && (fr >> e.v & 1)) {
      path[d] = c;
      dfs(d + 1, e.v, fr & ~(1ull << e.v), (a + e.k) % p, c);
    }
  }
}
int main(int argc, char** argv) {
  p = atoi(argv[1]);
  single_only = argc > 2;
  for (int a = 0; a < 7; a++)
    for (int b = 0; b < 7; b++) {
      okp[a][b] = true;
      for (const char* x = NM[a]; *x; x++)
        if (strchr(NM[b], *x)) okp[a][b] = false;
    }
  vector<string> rows;
  string s = "12345";
  do rows.push_back(s);
  while (next_permutation(s.begin(), s.end()));
  set<string> used;
  u64 T = 0;
  printf("{\"p\":%d,\"groups\":[", p);
  bool first = true;
  for (auto& g : rows) {
    string q = "12345";
    vector<string> pw;
    do {
      for (auto& c : q) c = g[c - '1'];
      pw.push_back(q);
    } while (q != "12345");
    if ((int)pw.size() != p || used.count(g)) continue;  // one g for each group of p renamings
    for (int i = 0; i < p; i++)
      if (__gcd(i + 1, p) == 1) used.insert(pw[i]);
    map<string, pair<int, int>> cl;  // glue: row -> (class, power of g)
    vector<string> rep;
    n = 0;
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
    for (int u = 0; u < n; u++)
      for (int c = 0; c < 7; c++) {
        string q = rep[u];
        for (int z = 0; z < 2; z++)
          if (SW[c][z] >= 0) swap(q[SW[c][z]], q[SW[c][z] + 1]);
        auto t = cl[q];
        E[u][c] = {t.first, t.second};
      }
    cnt = 0;
    dfs(0, 0, ((1ull << n) - 1) & ~1ull, 0, -1);
    T += cnt;
    printf("%s{\"g\":\"%s\",\"extents\":%llu}", first ? "" : ",", g.c_str(), (unsigned long long)cnt);
    first = false;
    fflush(stdout);
  }
  set<string> classes;
  for (auto& w : ex) classes.insert(smallest(w));
  printf("],\"total\":%llu,\"classes\":%zu,\"examples\":[", (unsigned long long)T, classes.size());
  for (size_t i = 0; i < ex.size(); i++) printf("%s\"%s\"", i ? "," : "", ex[i].c_str());
  printf("]}\n");
}
