// deep.cpp : the scan of core.h for ALL sizes and ALL depths at once. The numbers of a state (class, ages, rests, classes of the
// remembered lines) are linear forms in unknown parameters p >= 0 with linear side conditions c(p) >= 0 (sections 5 and 6 of the proof).
// The program looks for a full dance, n >= 6, with a queen of depth >= 3. It ends when no unexplored state is left.
// Usage: deep [corners [seconds]]  ; corners = 1 (top left) + 2 (bottom right) + 4 (top right) + 8 (bottom left) ; no argument: all cases
#include "core.h"
#include <unordered_set>
#include <deque>
#include <set>
#include <chrono>
typedef long long ll;
struct Rat {
  int n, d;
}; // exact fractions, always reduced, d>0 ; the program stops if a number gets bigger than 10^9 (it does not happen)
static ll gcdll(ll a, ll b) {
  if (a < 0) a = -a;
  if (b < 0) b = -b;
  while (b) {
    ll t = a % b;
    a = b;
    b = t;
  }
  return a;
}
static Rat mk(ll n, ll d) {
  if (d == 1) {
    if (n > 1000000000 || n < -1000000000) {
      printf("OVERFLOW\n");
      exit(1);
    }
    return {(int)n, 1};
  }
  if (!n) return {0, 1};
  if (d < 0) {
    n = -n;
    d = -d;
  }
  ll g = gcdll(n, d);
  n /= g;
  d /= g;
  if (n > 1000000000 || n < -1000000000 || d > 1000000000) {
    printf("OVERFLOW\n");
    exit(1);
  }
  return {(int)n, (int)d};
}
static inline Rat operator+(Rat a, Rat b) { return a.d == 1 && b.d == 1 ? mk((ll)a.n + b.n, 1) : mk((ll)a.n * b.d + (ll)b.n * a.d, (ll)a.d * b.d); }
static inline Rat operator-(Rat a) { return {-a.n, a.d}; }
static inline Rat operator-(Rat a, Rat b) { return a + (-b); }
static inline Rat operator*(Rat a, Rat b) { return a.d == 1 && b.d == 1 ? mk((ll)a.n * b.n, 1) : mk((ll)a.n * b.n, (ll)a.d * b.d); }
static inline Rat inv(Rat a) { return a.n < 0 ? Rat{-a.d, -a.n} : Rat{a.d, a.n}; }
static inline bool operator==(Rat a, Rat b) { return a.n == b.n && a.d == b.d; }
static inline bool z(Rat a) { return a.n == 0; }
typedef vector<Rat> F; // F[0] constant, F[j] coefficient of parameter j (all parameters are >= 0)
static F operator+(const F &a, const F &b) {
  F r(max(a.size(), b.size()), Rat{0, 1});
  for (size_t i = 0; i < a.size(); i++) r[i] = a[i];
  for (size_t i = 0; i < b.size(); i++) r[i] = r[i] + b[i];
  return r;
}
static F scal(const F &a, Rat s) {
  F r = a;
  for (auto &x : r) x = x * s;
  return r;
}
static F operator-(const F &a, const F &b) { return a + scal(b, {-1, 1}); }
static F cst(int c) { return F{Rat{c, 1}}; }
static bool isConst(const F &f) {
  for (size_t i = 1; i < f.size(); i++)
    if (!z(f[i])) return false;
  return true;
}
static bool eqF(const F &a, const F &b) {
  size_t n = max(a.size(), b.size());
  for (size_t i = 0; i < n; i++) {
    Rat x = i < a.size() ? a[i] : Rat{0, 1}, y = i < b.size() ? b[i] : Rat{0, 1};
    if (!(x == y)) return false;
  }
  return true;
}
static void norm(F &f, int np) {
  f.resize(np + 1, Rat{0, 1});
  ll l = 1;
  for (auto &x : f) {
    l = l / gcdll(l, x.d) * x.d;
    if (l > 1000000000) {
      printf("OVERFLOW\n");
      exit(1);
    }
  }
  ll g = 0;
  for (auto &x : f) g = gcdll(g, (ll)x.n * (l / x.d));
  if (!g) return;
  for (auto &x : f) x = mk((ll)x.n * (l / x.d) / g, 1);
}                                              // to coprime integers, same sign
static bool feas(const vector<F> &c, int np) { // is there p>=0 with all c>=0 ? exact dual simplex method with Bland's rule (no objective)
  int m = c.size();
  static vector<vector<Rat>> T;
  if ((int)T.size() < m) T.resize(m);
  vector<int> bas(m), nb(np);
  bool neg = false;
  for (int i = 0; i < m; i++) {
    T[i].assign(np + 1, Rat{0, 1});
    for (size_t j = 0; j < c[i].size(); j++) T[i][j] = c[i][j];
    bas[i] = np + i;
    if (T[i][0].n < 0) neg = true;
  }
  if (!neg) return true;
  for (int j = 0; j < np; j++) nb[j] = j;
  for (;;) {
    int r = -1;
    for (int i = 0; i < m; i++)
      if (T[i][0].n < 0 && (r < 0 || bas[i] < bas[r])) r = i;
    if (r < 0) return true;
    int e = -1;
    for (int j = 0; j < np; j++)
      if (T[r][j + 1].n > 0 && (e < 0 || nb[j] < nb[e])) e = j;
    if (e < 0) return false;
    // pivot: bas[r] = T[r][0]+sum T[r][j] nb_j  -> solve for nb[e]
    Rat iv = inv(T[r][e + 1]);
    vector<Rat> &R = T[r];
    for (int j = 0; j <= np; j++)
      if (j != e + 1) R[j] = -(R[j] * iv);
    R[e + 1] = iv;
    for (int i = 0; i < m; i++)
      if (i != r && !z(T[i][e + 1])) {
        Rat f = T[i][e + 1];
        T[i][e + 1] = Rat{0, 1};
        for (int j = 0; j <= np; j++)
          if (!z(R[j])) T[i][j] = T[i][j] + f * R[j];
      }
    swap(bas[r], nb[e]);
  }
}
struct Num {
  int np = 0;
  vector<F> q, c;
}; // q[0]=x, then depths of the lines, ages of U, rests of V ; c>=0
static int addParam(Num &n) {
  n.np++;
  return n.np;
}
static F par(int j) {
  F f(j + 1, Rat{0, 1});
  f[j] = Rat{1, 1};
  return f;
}
static void subst(F &f, int j, const F &e) {
  if ((int)f.size() <= j || z(f[j])) return;
  Rat s = f[j];
  f[j] = Rat{0, 1};
  f = f + scal(e, s);
}
static bool imposeEq(Num &n, F f) {
  f.resize(n.np + 1, Rat{0, 1});
  int j = -1;
  for (int i = 1; i <= n.np; i++)
    if (!z(f[i])) j = i;
  if (j < 0) return z(f[0]);
  Rat s = f[j];
  f[j] = Rat{0, 1};
  F e = scal(f, -inv(s));
  for (auto &x : n.q) subst(x, j, e);
  for (auto &x : n.c) subst(x, j, e);
  n.c.push_back(e);
  return true;
}                          // eliminated parameter must stay >=0
static bool tidy(Num &n) { // normal form of the constraints ; false = contradiction seen
  vector<F> r;
  for (auto &f : n.c) {
    if (isConst(f)) {
      if (f.empty() || f[0].n >= 0) continue;
      return false;
    }
    bool pos = true;
    for (auto &x : f)
      if (x.n < 0) pos = false;
    if (pos) continue;
    norm(f, n.np);
    r.push_back(f);
  }
  sort(r.begin(), r.end(), [](const F &a, const F &b) {
    for (size_t i = a.size(); i-- > 0;)
      if (!(a[i] == b[i])) return a[i].n < b[i].n;
    return false;
  });
  vector<F> s;
  for (auto &f : r) {
    if (!s.empty()) {
      bool same = true;
      for (size_t i = 1; i < f.size(); i++)
        if (!(f[i] == s.back()[i])) same = false;
      if (same) continue;
    }
    s.push_back(f);
  }
  n.c = s;
  return true;
}
// make the parameters equal to quantities (first independent ones), project away the parameters nobody sees
static bool canon(Num &n, vector<int> &piv) {
  piv.clear();
  vector<char> used(n.np + 1, 0);
  vector<int> owner(n.np + 1, -1);
  for (size_t i = 0; i < n.q.size(); i++) {
    n.q[i].resize(n.np + 1, Rat{0, 1});
    int j = -1;
    for (int k = 1; k <= n.np; k++)
      if (!used[k] && !z(n.q[i][k])) {
        j = k;
        break;
      }
    if (j < 0) continue;
    F f = n.q[i];
    Rat s = f[j];
    f[j] = Rat{0, 1};
    F e = scal(f, -inv(s));
    e.resize(n.np + 1, Rat{0, 1});
    e[j] = inv(s); // old p_j = e(new p_j)
    auto rep = [&](F &g) {
      g.resize(n.np + 1, Rat{0, 1});
      if (z(g[j])) return;
      Rat t = g[j];
      g[j] = Rat{0, 1};
      g = g + scal(e, t);
    };
    for (auto &g : n.q) rep(g);
    for (auto &g : n.c) rep(g);
    n.c.push_back(e);
    used[j] = 1;
    owner[j] = i;
  }
  for (int h = 1; h <= n.np; h++)
    if (!used[h]) {
      vector<F> P, N, O;
      for (auto &g : n.c) {
        g.resize(n.np + 1, Rat{0, 1});
        if (z(g[h]))
          O.push_back(g);
        else if (g[h].n > 0)
          P.push_back(g);
        else
          N.push_back(g);
      }
      P.push_back(par(h));
      for (auto &a : P)
        for (auto &b : N) {
          F g = scal(a, -b[h]) + scal(b, a[h]);
          O.push_back(g);
        }
      n.c = O;
      if (!tidy(n)) return false;
    }
  vector<int> ord;
  for (int k = 1; k <= n.np; k++)
    if (used[k]) ord.push_back(k);
  sort(ord.begin(), ord.end(), [&](int a, int b) { return owner[a] < owner[b]; });
  auto re = [&](F &g) {
    g.resize(n.np + 1, Rat{0, 1});
    F r{g[0]};
    for (int k : ord) r.push_back(g[k]);
    g = r;
  };
  for (auto &g : n.q) re(g);
  for (auto &g : n.c) re(g);
  n.np = ord.size();
  for (int k : ord) piv.push_back(owner[k]);
  return tidy(n);
}
static bool implied(const vector<F> &c, int np, F f) {
  if (isConst(f)) return f.empty() || f[0].n >= 0;
  bool pos = true;
  for (auto &x : f)
    if (x.n < 0) pos = false;
  if (pos) return true;
  norm(f, np);
  for (auto &g : c) {
    bool same = true;
    for (size_t i = 1; i < f.size(); i++)
      if (!(f[i] == g[i])) same = false;
    if (same && f[0].n >= g[0].n) return true;
  }
  vector<F> d = c;
  F g = scal(f, {-1, 1});
  g[0] = g[0] - Rat{1, 1};
  d.push_back(g);
  return !feas(d, np);
}
static bool promisesOK(const Disc &d) { // a placed ball with a promised hand needs a double still to come, or a started twin (the same queen seen from the other half)
  int need = 0;
  vector<char> used(d.U.size(), 0);
  for (auto &v : d.V)
    if (v[1]) {
      bool f = false;
      for (size_t j = 0; j < d.U.size(); j++)
        if (!used[j] && d.U[j][0] == mate[v[0]] && d.U[j][1] == v[1]) {
          used[j] = 1;
          f = true;
          break;
        }
      if (!f) need = 1;
    }
  return d.X + need <= 2;
}
struct Node {
  Disc d;
  Num n;
  vector<int> piv;
  int parent, lev, deep;
};
struct Pack {
  string sg;
  vector<Rat> v;
  short np, nq, nc;
  vector<char> piv;
  int parent, lev;
};
static vector<Pack> all;
static unordered_map<string, vector<int>> seen;
static int XMIN = 2, DEEP = 3; // only sizes n >= 2*XMIN+2 ; depth >= DEEP is "deep"

static string sig(const Disc &d, int deep) {
  string s;
  s += char(d.ed);
  s += char(d.X);
  for (int i = 0; i < 4; i++) s += char(d.b[i]);
  s += char(d.L.size());
  s += char(d.U.size());
  for (auto &l : d.L) {
    s += char(l[0]);
    s += char(l[1]);
  }
  for (auto &l : d.U) {
    s += char(l[0]);
    s += char(l[1]);
  }
  for (auto &l : d.V) {
    s += char(l[0]);
    s += char(l[1]);
  }
  s += char(deep);
  return s;
}
static Node unpack(int i) {
  const Pack &p = all[i];
  Node N;
  N.parent = p.parent;
  N.lev = p.lev;
  const string &s = p.sg;
  N.d.ed = s[0];
  N.d.X = s[1];
  N.d.eo = 0;
  for (int k = 0; k < 4; k++) N.d.b[k] = s[2 + k];
  int nl = s[6], nu = s[7];
  size_t q = 8;
  for (int k = 0; k < nl; k++, q += 2) N.d.L.push_back({s[q], s[q + 1]});
  for (int k = 0; k < nu; k++, q += 2) N.d.U.push_back({s[q], s[q + 1]});
  for (; q + 1 < s.size(); q += 2) N.d.V.push_back({s[q], s[q + 1]});
  N.deep = s.back();
  N.n.np = p.np;
  size_t z = 0;
  for (int k = 0; k < p.nq + p.nc; k++, z += p.np + 1) {
    F f(p.v.begin() + z, p.v.begin() + z + p.np + 1);
    (k < p.nq ? N.n.q : N.n.c).push_back(f);
  }
  for (char c : p.piv) N.piv.push_back(c);
  return N;
}
static Pack pack(const Node &N, const string &sg) {
  Pack p;
  p.sg = sg;
  p.np = N.n.np;
  p.nq = N.n.q.size();
  p.nc = N.n.c.size();
  p.v.reserve((p.nq + p.nc) * (p.np + 1));
  for (auto &f : N.n.q) p.v.insert(p.v.end(), f.begin(), f.end());
  for (auto &f : N.n.c) p.v.insert(p.v.end(), f.begin(), f.end());
  for (int c : N.piv) p.piv.push_back(c);
  p.parent = N.parent;
  p.lev = N.lev;
  return p;
}
// the 8 symmetries of the board, acting on labels
struct Sym {
  int l[6], c[4], k[4], sw[4];
};
static vector<Sym> SY;
static void initSym() {
  Sym id;
  for (int i = 0; i < 6; i++) id.l[i] = i;
  for (int i = 0; i < 4; i++) {
    id.c[i] = id.k[i] = i;
    id.sw[i] = 0;
  }
  Sym mu = {{Sm, Sp, Dm, Dp, S0, D0}, {TR, BL, TL, BR}, {R1, R2, C2, C1}, {1, 1, 0, 0}},
      ta = {{Dp, Dm, Sm, Sp, D0, S0}, {TL, BR, BL, TR}, {C1, C2, R1, R2}, {0, 0, 0, 0}};
  SY = {id};
  auto comp = [](const Sym &a, const Sym &b) {
    Sym r;
    for (int i = 0; i < 6; i++) r.l[i] = b.l[a.l[i]];
    for (int i = 0; i < 4; i++) {
      r.c[i] = b.c[a.c[i]];
      r.k[i] = b.k[a.k[i]];
      r.sw[i] = a.sw[i] ^ b.sw[a.k[i]];
    }
    return r;
  };
  for (size_t i = 0; i < SY.size(); i++)
    for (auto *g : {&mu, &ta}) {
      Sym r = comp(SY[i], *g);
      bool f = false;
      for (auto &h : SY)
        if (!memcmp(&h, &r, sizeof r)) f = true;
      if (!f) SY.push_back(r);
    }
}
static int sws(int s, int w) { return w && (s == F1 || s == S1) ? F1 + S1 - s : s; }
static void apply(const Sym &g, const Disc &d, const vector<F> &q, Disc &e, vector<F> &r) {
  e.ed = d.ed;
  e.X = d.X;
  e.eo = 0;
  for (int k = 0; k < 4; k++) e.b[g.k[k]] = sws(d.b[k], g.sw[k]);
  int nl = d.L.size(), nu = d.U.size(), nv = d.V.size();
  r.clear();
  r.push_back(q[0]);
  e.L.clear();
  e.U.clear();
  e.V.clear();
  auto put = [&](int from, int n, bool grouped, function<array<int, 2>(int)> lab, vector<array<int, 2>> &out) {
    vector<array<int, 2>> v;
    vector<int> grp;
    for (int i = 0; i < n; i++) {
      v.push_back(lab(i));
      grp.push_back(!grouped ? 0 : i && eqF(q[from + i], q[from + i - 1]) ? grp.back() : i);
    }
    vector<int> o(n);
    for (int i = 0; i < n; i++) o[i] = i;
    stable_sort(o.begin(), o.end(), [&](int a, int b) { return grp[a] != grp[b] ? grp[a] < grp[b] : v[a] < v[b]; });
    for (int i : o) {
      out.push_back(v[i]);
      r.push_back(q[from + i]);
    }
  };
  put(1, nl, true, [&](int i) { return array<int, 2>{g.k[d.L[i][0]], sws(d.L[i][1], g.sw[d.L[i][0]])}; }, e.L);
  put(1 + nl, nu, true, [&](int i) { return array<int, 2>{g.l[d.U[i][0]], d.U[i][1]}; }, e.U);
  put(1 + nl + nu, nv, false, [&](int i) { return array<int, 2>{g.c[d.V[i][0]], d.V[i][1]}; }, e.V);
}
static bool covers(const Pack &o, const Num &w) { // every numeric state of w is one of o (same labels) ?
  static vector<Rat> r;
  int m = o.np + 1;
  auto sub = [&](const Rat *f) {
    r.assign(w.np + 1, Rat{0, 1});
    r[0] = f[0];
    for (int j = 1; j < m; j++)
      if (!z(f[j])) {
        const F &g = w.q[o.piv[j - 1]];
        for (size_t i = 0; i < g.size(); i++)
          if (!z(g[i])) r[i] = r[i] + g[i] * f[j];
      }
  };
  for (int i = 0; i < o.nq; i++) {
    sub(&o.v[i * m]);
    const F &g = w.q[i];
    for (int k = 0; k <= w.np; k++)
      if (!(r[k] == (k < (int)g.size() ? g[k] : Rat{0, 1}))) return false;
  }
  for (int i = 0; i < o.nc; i++) {
    sub(&o.v[(o.nq + i) * m]);
    if (!implied(w.c, w.np, r)) return false;
  }
  return true;
}
static string fs(const F &f) {
  string s;
  char b[40];
  for (size_t i = 0; i < f.size(); i++)
    if (!z(f[i])) {
      if (f[i].d == 1)
        sprintf(b, "%+d", f[i].n);
      else
        sprintf(b, "%+d/%d", f[i].n, f[i].d);
      s += b;
      if (i) { s += char('a' + i - 1); }
    }
  return s.empty() ? "0" : s;
}
static string show(const Disc &d, const Num &n) {
  static const char *LN[6] = {"D-", "D+", "S-", "S+", "D0", "S0"}, *CN[4] = {"TL", "BR", "TR", "BL"}, *KN[4] = {"row", "row-", "col", "col-"},
                    *SN[5] = {"E", "F", "S", "FS", "X"};
  string r = "x=" + fs(n.q[0]) + " ed=" + to_string(d.ed) + " X=" + to_string(d.X) + " border";
  for (int i = 0; i < 4; i++) r += string(" ") + SN[d.b[i]];
  size_t p = 1;
  r += " |";
  for (auto &l : d.L) r += string(" ") + KN[l[0]] + "[" + fs(n.q[p++]) + "]:" + SN[l[1]];
  r += " | U";
  for (auto &u : d.U) r += string(" ") + LN[u[0]] + (u[1] ? u[1] == 1 ? "*" : "**" : "") + "[" + fs(n.q[p++]) + "]";
  r += " | V";
  for (auto &u : d.V) r += string(" ") + CN[u[0]] + (u[1] ? u[1] == 1 ? "*" : "**" : "") + "[" + fs(n.q[p++]) + "]";
  r += " | need";
  for (auto &g : n.c) r += " (" + fs(g) + ")";
  return r;
}
static void path(int i) {
  vector<int> v;
  for (; i >= 0; i = all[i].parent) v.push_back(i);
  reverse(v.begin(), v.end());
  for (int j : v) {
    Node N = unpack(j);
    printf("    [%d]%s %s\n", j, N.deep ? " deep" : "", show(N.d, N.n).c_str());
  }
}
static long nleaf = 0, ndeep = 0;
static int VERB = 1;
struct WQ {
  set<array<int, 3>> q;
  bool empty() const { return q.empty(); }
  size_t size() const { return q.size(); }
  void clear() { q.clear(); }
  int front() const { return (*q.begin())[2]; }
  void pop_front() { q.erase(q.begin()); }
  void push_back(int id) { q.insert({-(int)all[id].np, all[id].lev, id}); }
  vector<int> ids() const {
    vector<int> r;
    for (auto &a : q) r.push_back(a[2]);
    return r;
  }
};
static WQ work; // the work list: states with most free parameters first
static void leaf(const Node &N, const string &how, bool deep) {
  nleaf++;
  if (deep) ndeep++;
  if (VERB >= 0 && (deep || VERB > 1)) {
    printf("%s %ld %s\n", deep ? "DEEP LEAF" : "leaf", nleaf, how.c_str());
    path(N.parent);
    printf("    last %s\n", show(N.d, N.n).c_str());
    fflush(stdout);
  }
}
static void tryClose(const Node &N) {
  const Disc &d = N.d;
  int nl = d.L.size(), nu = d.U.size(), nv = d.V.size();
  bool col = colourOK(d.b, 0) || colourOK(d.b, 1);
  Num b = N.n;
  F T = cst(0);
  if (col) T = par(addParam(b));
  auto A = [&](Num &n, int i) -> F & { return n.q[1 + nl + i]; };
  auto R = [&](Num &n, int i) -> F & { return n.q[1 + nl + nu + i]; };
  {
    F f = b.q[0] + T;
    f = f - cst(XMIN);
    b.c.push_back(f);
  }
  // n = 2x'+2: no middle row, x' = x+T
  int eo = 0;
  bool ok = true;
  for (int k = 0; k < 4; k++) {
    if (d.b[k] == E) eo++;
    if (d.b[k] == F1 || d.b[k] == S1) ok = false;
  }
  for (auto &l : d.L) {
    if (l[1] == E) eo++;
    if (l[1] == F1 || l[1] == S1) ok = false;
  }
  if (ok && nu == nv && d.ed + eo == 4) {
    vector<int> pm(nu);
    for (int i = 0; i < nu; i++) pm[i] = i;
    do {
      bool g = true;
      for (int i = 0; i < nv && g; i++)
        if (d.U[pm[i]][0] != mate[d.V[i][0]] || d.U[pm[i]][1] != d.V[i][1]) g = false;
      if (!g) continue;
      Num n = b; // equalities are imposed one after the other on the changing forms, T is kept as an extra quantity
      n.q.push_back(T);
      for (int i = 0; i < nv && g; i++) {
        F f = R(n, i) - A(n, pm[i]) - scal(n.q.back(), {2, 1}) - cst(1);
        g = imposeEq(n, f);
      }
      if (!g || !tidy(n) || !feas(n.c, n.np)) continue;
      leaf(N, "no middle row", N.deep);
      break;
    } while (next_permutation(pm.begin(), pm.end()));
  }
  // middle row and column, class M = x+T+1
  vector<int> what(nv, -2), uu(nu, 0);               // V: -1 hits at M, j>=0 matched with U j
  function<void(int, Num)> mid = [&](int i, Num n) { // n.q.back() = T
    if (i < nv) {
      {
        Num m = n;
        F f = R(m, i) - m.q.back() - cst(1);
        if (imposeEq(m, f)) {
          what[i] = -1;
          mid(i + 1, m);
        }
      }
      for (int j = 0; j < nu; j++)
        if (!uu[j] && d.U[j][0] == mate[d.V[i][0]] && d.U[j][1] == d.V[i][1]) {
          Num m = n;
          F f = R(m, i) - A(m, j) - scal(m.q.back(), {2, 1}) - cst(2);
          if (!imposeEq(m, f)) continue;
          m.c.push_back(R(m, i) - m.q.back() - cst(2));
          uu[j] = 1;
          what[i] = j;
          mid(i + 1, m);
          uu[j] = 0;
        }
      return;
    }
    vector<int> rest;
    for (int j = 0; j < nu; j++)
      if (!uu[j]) rest.push_back(j);
    if (rest.size() % 2 || rest.size() > 4) return;
    if (!tidy(n) || !feas(n.c, n.np)) return;
    struct MQ {
      int w, h, line, u;
    };
    vector<MQ> mq;
    function<void(vector<int>, Num)> pr = [&](vector<int> v, Num m) {
      if (v.empty()) {
        if (!tidy(m) || !feas(m.c, m.np)) return;
        int nh[4] = {0, 0, 0, 0};
        vector<int> hf[4];
        for (int k = 0; k < nv; k++)
          if (what[k] == -1) {
            nh[d.V[k][0]]++;
            hf[d.V[k][0]].push_back(d.V[k][1]);
          }
        for (int P = 0; P < 16; P++) {
          static const int cw[4][2] = {{0, 2}, {1, 3}, {0, 3}, {1, 2}}, bc[4][2] = {{TL, TR}, {BL, BR}, {TL, BL}, {TR, BR}}, mkd[4] = {R1, R2, C1, C2};
          int ed = d.ed, X = d.X;
          bool ok = true;
          int hc[4];
          for (int c = 0; c < 4 && ok; c++) {
            int nb = (P >> cw[c][0] & 1) + (P >> cw[c][1] & 1), nn = nh[c] + nb;
            hc[c] = nn >= 2;
            if (!nn)
              ed++;
            else
              X += nn - 1;
            if (!flagsOK(nb, hf[c])) ok = false;
          }
          if (!ok || ed > 4 || X > 2) continue;
          for (int sw = 0; sw < 2; sw++) {
            vector<MQ> al = mq;
            if (sw) {
              if (al.size() < 2 || al[0].w != al[1].w) continue;
              swap(al[0], al[1]);
            } // sw: which of two queens on the same half is further out (both orders are allowed: too many cases do no harm)
            for (int w = 0; w < 4; w++)
              if (P >> w & 1) al.push_back({w, hc[bc[w][0]] + hc[bc[w][1]], -1, -1});
            vector<int> h;
            for (auto &q : al) h.push_back(q.h);
            int eo = 0;
            for (int o = 0; o < 2; o++) {
              vector<array<int, 2>> zz;
              for (size_t k = 0; k < al.size(); k++) {
                int w = al[k].w, dd = al[k].u < 0 ? 0 : (int)k + 1;
                if (w == 4)
                  zz.push_back({50, (int)k});
                else if (w / 2 == o)
                  zz.push_back({w % 2 ? 100 - dd : dd, (int)k});
              }
              sort(zz.begin(), zz.end());
              int nn = zz.size();
              if (!nn) eo++;
              if (nn > 1)
                for (int k = 0; k < nn; k++) h[zz[k][1]] += (k == 0 || k == nn - 1) ? 1 : 2;
            }
            Disc t = d;
            bool good = true;
            for (size_t k = 0; k < al.size() && good; k++) {
              int w = al[k].w;
              if (w == 4) {
                if (h[k] != 2) good = false;
                continue;
              }
              int *st = al[k].u < 0 ? &t.b[mkd[w]] : &t.L[al[k].line][1];
              int hd = *st == E ? 0 : *st == BO ? 2 : *st == XX ? -9 : 1;
              if (h[k] + hd != 2) good = false;
              if (*st != BO) *st = XX;
            }
            if (!good) continue;
            for (int k = 0; k < 4; k++) {
              if (t.b[k] == E) eo++;
              if (t.b[k] == F1 || t.b[k] == S1) good = false;
            }
            for (auto &l : t.L) {
              if (l[1] == E) eo++;
              if (l[1] == F1 || l[1] == S1) good = false;
            }
            if (!good || ed + eo != 4) continue;
            bool dp = N.deep;
            for (auto &q : mq) {
              if (q.w == 4)
                dp = true;
              else {
                vector<F> cc = m.c;
                cc.push_back(m.q[1 + q.line] - cst(DEEP));
                if (feas(cc, m.np)) dp = true;
              }
            }
            leaf(N, "middle row, P=" + to_string(P), dp);
            return;
          }
        }
        return;
      }
      int a = v[0];
      for (size_t k = 1; k < v.size(); k++) {
        int e = v[k], la = d.U[a][0], lb = d.U[e][0], w = -1;
        int x1 = a, x2 = e;
        if (!lA(la)) {
          swap(la, lb);
          swap(x1, x2);
        }
        if (la == Dm && lb == Sm) w = 0;
        if (la == Dp && lb == Sp) w = 1;
        if (la == Dp && lb == Sm) w = 2;
        if (la == Dm && lb == Sp) w = 3;
        if (la == D0 && lb == S0) w = 4;
        if (w < 0) continue;
        Num m2 = m;
        if (!imposeEq(m2, A(m2, a) - A(m2, e))) continue;
        vector<int> r;
        for (size_t y = 1; y < v.size(); y++)
          if (y != k) r.push_back(v[y]);
        static const int mkd[4] = {R1, R2, C1, C2};
        int hh = d.U[a][1] + d.U[e][1];
        if (w == 4) {
          mq.push_back({4, hh, -1, a});
          pr(r, m2);
          mq.pop_back();
        } else
          for (int l = 0; l < nl; l++)
            if (d.L[l][0] == mkd[w] && d.L[l][1] != XX) {
              Num m3 = m2;
              if (!imposeEq(m3, A(m3, a) + m3.q.back() + cst(1) - m3.q[1 + l])) continue;
              mq.push_back({w, hh, l, a});
              pr(r, m3);
              mq.pop_back();
            }
      }
    };
    pr(rest, n);
  };
  {
    Num n = b;
    n.q.push_back(T);
    mid(0, n);
  }
}
static int EAGER = 2;
static void addNode(const Disc &d0, const Num &n0, int parent, int deep) {
  Disc d;
  Num n;
  n.np = n0.np;
  n.c = n0.c;
  string s;
  {
    bool first = true;
    for (auto &g : SY) {
      Disc e;
      vector<F> r;
      apply(g, d0, n0.q, e, r);
      string t = sig(e, deep);
      if (first || t < s) {
        first = false;
        s = t;
        d = e;
        n.q = r;
      }
    }
  }
  if (EAGER && d.ed == 4 && !d.V.empty() && (int)(d.U.size() + d.V.size()) <= EAGER) {
    bool bo = true;
    for (int k = 0; k < 4; k++)
      if (d.b[k] != BO) bo = false;
    int nl = d.L.size(), nu = d.U.size(), nv = d.V.size();
    if (bo && nu >= nv) {
      F t = par(addParam(n));
      n.q[0] = n.q[0] + t;
      for (int i = 0; i < nu - nv; i++) n.q[1 + nl + i] = n.q[1 + nl + i] + t;
    }
  } // eager widening
  vector<int> piv;
  if (!canon(n, piv) || !feas(n.c, n.np)) return;
  auto it = seen.find(s);
  if (it != seen.end())
    for (int j : it->second)
      if (covers(all[j], n)) { return; }
  // widening: the same labels were met before on this path. If the new state is "old state, t classes later, with some balls just waiting", allow every t >= 0.
  bool don = false;
  for (int j = parent; j >= 0 && !don; j = all[j].parent)
    if (all[j].sg == s) {
      Node a = unpack(j);
      int nl = d.L.size(), nu = d.U.size(), nv = d.V.size();
      for (int S = 0; S < (1 << (nu + nv)) && !don; S++) {
        Num w = a.n;
        F t = par(addParam(w));
        w.q[0] = w.q[0] + t;
        for (int i = 0; i < nu; i++)
          if (S >> i & 1) w.q[1 + nl + i] = w.q[1 + nl + i] + t;
        for (int i = 0; i < nv; i++)
          if (S >> (nu + i) & 1) {
            F &r = w.q[1 + nl + nu + i];
            r = r - t;
            w.c.push_back(r - cst(1));
          }
        Node tmp;
        tmp.d = d;
        tmp.n = w;
        if (!canon(tmp.n, tmp.piv)) continue;
        if (covers(pack(tmp, s), n)) {
          n = tmp.n;
          piv = tmp.piv;
          don = true;
        }
      }
    }
  Node N;
  N.d = d;
  N.n = n;
  N.piv = piv;
  N.parent = parent;
  N.lev = parent < 0 ? 0 : all[parent].lev + 1;
  N.deep = deep;
  tryClose(N);
  // nothing can happen any more before the middle: no ball will land, no empty or doubled diagonal is left, no edge wall can end
  if (d.ed == 4 && d.V.empty()) {
    bool ends = false;
    for (int k = 0; k < 4; k++)
      if (d.b[k] != BO && d.b[k] != XX) ends = true;
    if (!ends) { return; }
  }
  int id = all.size();
  all.push_back(pack(N, s));
  seen[s].push_back(id);
  work.push_back(id);
}
static void expandNode(int id) {
  const Node N = unpack(id);
  for (int j : seen[all[id].sg])
    if (j > id && covers(all[j], N.n)) return;
  const Disc &d = N.d;
  int nl = d.L.size(), nu = d.U.size(), nv = d.V.size();
  bool col = colourOK(d.b, 0) || colourOK(d.b, 1);
  auto A = [&](Num &n, int i) -> F & { return n.q[1 + nl + i]; };
  auto R = [&](Num &n, int i) -> F & { return n.q[1 + nl + nu + i]; };
  for (int J = 0; J < (1 << nv); J++) {
    Num n = N.n;
    F G;
    int j0 = -1;
    for (int i = 0; i < nv; i++)
      if (J >> i & 1) {
        j0 = i;
        break;
      }
    bool ok = true;
    if (j0 < 0) {
      if (col) {
        int g = addParam(n);
        G = par(g);
        n.c.push_back(G - cst(1));
      } else
        G = cst(1);
      n.q.push_back(G);
    } else {
      n.q.push_back(R(n, j0));
      if (!col) ok = imposeEq(n, n.q.back() - cst(1));
      for (int i = 0; i < nv && ok; i++)
        if (i != j0 && (J >> i & 1)) ok = imposeEq(n, R(n, i) - n.q.back());
    }
    if (!ok) continue;
    for (int i = 0; i < nv; i++)
      if (!(J >> i & 1)) n.c.push_back(R(n, i) - n.q.back() - cst(1));
    if (!tidy(n) || !feas(n.c, n.np)) continue;
    G = n.q.back();
    n.q.pop_back();
    n.q[0] = n.q[0] + G;
    for (int i = 0; i < nu; i++) A(n, i) = A(n, i) + G;
    for (int i = 0; i < nv; i++) R(n, i) = R(n, i) - G;
    vector<char> hit(nv, 0);
    for (int i = 0; i < nv; i++) hit[i] = J >> i & 1;
    vector<Rev> rv;
    function<void(int, const Num &)> rec = [&](int i, const Num &m) {
      if (i == nu) { // order of two placed balls on the same side of the same line
        function<void(vector<Rev>, const Num &, size_t, size_t, int)> ord = [&](vector<Rev> r, const Num &m, size_t a, size_t b, int dp) { // decide all pairs
          if (a == r.size()) {                                                                                                             // ranks from pair decisions
            trans(d, hit, r, [&](const Out &o) {
              if (o.plain) return;
              Disc z;
              z.ed = o.ed;
              z.X = o.X;
              z.eo = 0;
              memcpy(z.b, o.b, sizeof o.b);
              Num w;
              w.np = m.np;
              w.c = m.c;
              Num mm = m;
              w.q.push_back(mm.q[0]);
              for (auto &l : o.oldL) {
                z.L.push_back({d.L[l[0]][0], l[1]});
                w.q.push_back(mm.q[1 + l[0]]);
              }
              for (auto &l : o.newL) {
                z.L.push_back(l);
                w.q.push_back(mm.q[0]);
              }
              for (int j : o.keepU) {
                z.U.push_back(d.U[j]);
                w.q.push_back(A(mm, j));
              }
              for (auto &u : o.newU) {
                z.U.push_back(u);
                w.q.push_back(cst(0));
              }
              vector<pair<array<int, 2>, F>> vs;
              for (int j : o.keepV) vs.push_back({d.V[j], R(mm, j)});
              for (auto &v : o.newV) vs.push_back({{v[0], v[1]}, A(mm, v[2])});
              stable_sort(vs.begin(), vs.end(), [](const pair<array<int, 2>, F> &a, const pair<array<int, 2>, F> &b) { return a.first < b.first; });
              for (auto &v : vs) {
                z.V.push_back(v.first);
                w.q.push_back(v.second);
              }
              if (!booksOK(z) || !promisesOK(z)) return;
              addNode(z, w, id, dp);
            });
            return;
          }
          if (b == r.size()) {
            ord(r, m, a + 1, a + 2, dp);
            return;
          }
          if (r[a].w >= 0 && r[a].w == r[b].w) {
            for (int s = 0; s < 2; s++) {
              Num w = m;
              Num mm = m;
              F da = A(mm, r[a].u), db = A(mm, r[b].u);
              w.c.push_back(s ? da - db - cst(1) : db - da - cst(1));
              if (!tidy(w) || !feas(w.c, w.np)) continue;
              vector<Rev> r2 = r;
              r2[s ? a : b].rank++;
              ord(r2, w, a, b + 1, dp);
            }
            return;
          }
          ord(r, m, a, b + 1, dp);
        };
        // is a queen of depth 3 or more placed here ? (split into depth 1, 2, >= 3)
        function<void(size_t, const Num &)> dep = [&](size_t y, const Num &m) {
          if (N.deep || y == rv.size()) {
            ord(rv, m, 0, 1, N.deep);
            return;
          }
          Num mm = m;
          F f = A(mm, rv[y].u);
          if (isConst(f)) {
            if (f[0].n >= DEEP)
              ord(rv, m, 0, 1, 1);
            else
              dep(y + 1, m);
            return;
          }
          for (int v = 1; v < DEEP; v++) {
            Num w = m;
            if (imposeEq(w, A(w, rv[y].u) - cst(v)) && tidy(w) && feas(w.c, w.np)) dep(y + 1, w);
          }
          Num w = m;
          w.c.push_back(f - cst(DEEP));
          if (tidy(w) && feas(w.c, w.np)) ord(rv, w, 0, 1, 1);
        };
        dep(0, m);
        return;
      }
      rec(i + 1, m);
      int l = d.U[i][0];
      for (int t = 0; t < 2; t++) {
        if (l >= 4) {
          rv.push_back({i, -1, t, -1, 0});
          rec(i + 1, m);
          rv.pop_back();
          continue;
        }
        int w = lw[l][t];
        for (int j = 0; j < nl; j++)
          if (d.L[j][0] == dK[w]) {
            bool dup = false;
            for (auto &r : rv)
              if (r.w == w && r.line == j) dup = true;
            if (dup) continue;
            Num m2 = m;
            if (!imposeEq(m2, A(m2, i) - m2.q[1 + j]) || !tidy(m2) || !feas(m2.c, m2.np)) continue;
            rv.push_back({i, w, 0, j, 0});
            rec(i + 1, m2);
            rv.pop_back();
          }
      }
    };
    rec(0, n);
  }
}
#ifndef NO_MAIN
// ---- the search for one set of occupied corners
static chrono::steady_clock::time_point t0;
static double el() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); }
static size_t total = 0;
static int openStates = 0;
static double LIMIT = 1e9;
static bool run(const string &name) { // treats all stored states until nothing is left
  double a = el(), pn = a + 30;
  long done = 0;
  while (!work.empty() && el() - a < LIMIT) {
    int i = work.front();
    work.pop_front();
    expandNode(i);
    done++;
    if (el() > pn) {
      pn += 30;
      printf("    %s: %.0f s, states stored %zu, waiting %zu\n", name.c_str(), el() - a, all.size(), work.size());
      fflush(stdout);
    }
  }
  total += all.size();
  return work.empty();
}
static void forget() {
  all.clear();
  seen.clear();
  work.clear();
}
int main(int argc, char **argv) { // deep [corners [limit in seconds per search]] ; corners = 1 (TL) + 2 (BR) + 4 (TR) + 8 (BL) ; without arguments: all cases
  int only = argc > 1 ? atoi(argv[1]) : -1;
  if (argc > 2) LIMIT = atof(argv[2]);
  if (getenv("XMIN")) XMIN = atoi(getenv("XMIN"));
  if (getenv("DEEP")) DEEP = atoi(getenv("DEEP"));
  if (getenv("EAGER")) EAGER = atoi(getenv("EAGER"));
  if (getenv("VERB")) VERB = atoi(getenv("VERB"));
  t0 = chrono::steady_clock::now();
  initSym();
  bool allDone = true;
  const char *text[6] = {"no corner", "one corner", "two corners on one side", "two opposite corners", "three corners", "four corners"};
  int code[6] = {0, 1, 5, 3, 13, 15};
  for (int k : {3, 4, 5, 2, 0, 1}) {
    int C = code[k];
    if (only >= 0 && C != only) continue;
    double a = el();
    long l0 = nleaf, d0 = ndeep;
    total = 0;
    bool ok = true;
    size_t roots = 1;
    vector<Node> st;
    initial([&](Disc &d, int c) {
      if (c != C) return;
      Node N;
      N.d = d;
      N.n.q.push_back(cst(0));
      for (size_t i = 0; i < d.U.size(); i++) N.n.q.push_back(cst(0));
      N.deep = 0;
      st.push_back(N);
    });
    if (C != 1) {
      forget();
      for (auto &N : st) addNode(N.d, N.n, -1, 0);
      ok = run(text[k]);
    } else { // one occupied corner: every state after the first interesting class gets a search of its own; three states whose search does not end are replaced by their
             // results (Lemma 13)
      static const char *CUT[3] = {
          "x=+1 ed=3 X=0 border F S S FS | row[+1]:S col[+1]:FS | U | V BL[+1] | need",
          "x=+2 ed=4 X=0 border F FS FS FS | row-[+1]:F col-[+1]:FS row[+2]:E row-[+2]:S col[+2]:S col-[+2]:E | U D+[0] S-[0] | V | need",
          "x=+2 ed=4 X=1 border F FS FS FS | row-[+1]:F col-[+1]:FS row[+2]:E row-[+2]:S col[+2]:S col-[+2]:E | U D+[0] S-*[0] S-*[0] | V | need"};
      static const char *OPEN[2] = {
          "x=+1a ed=4 X=0 border FS FS FS FS | row[+1]:FS col[+1]:FS row[+2]:E row-[+2]:F col[+2]:F col-[+2]:E row[+3]:FS | U S+[+1] | V TL[+1] | need (-3+1a)",
          "x=+3 ed=4 X=1 border FS FS FS FS | row[+1]:FS col[+1]:FS row[+2]:E row-[+2]:F col[+2]:F col-[+2]:E row[+3]:FS | U S+*[+1] S+*[+1] | V TL[+1] | need"};
      vector<Node> ch = st;
      auto results = [&](const Node &N) {
        forget();
        addNode(N.d, N.n, -1, N.deep);
        if (work.empty()) return;
        int i = work.front();
        work.pop_front();
        expandNode(i);
        for (int j : work.ids()) ch.push_back(unpack(j));
      };
      for (size_t r = 0; r < st.size(); r++) results(st[r]);
      roots = 0;
      int open = 0;
      for (size_t r = st.size(); r < ch.size(); r++) {
        string name = show(ch[r].d, ch[r].n);
        bool cut = false, op = false;
        for (auto c : CUT)
          if (name == c) cut = true;
        for (auto c : OPEN)
          if (name == c) op = true;
        if (cut) {
          size_t a = ch.size();
          Node N = ch[r];
          results(N);
          printf("  replaced by its %zu results: %s\n", ch.size() - a, name.c_str());
          continue;
        }
        if (op) {
          open++;
          printf("  OPEN: %s\n", name.c_str());
          continue;
        }
        roots++;
        forget();
        addNode(ch[r].d, ch[r].n, -1, ch[r].deep);
        if (!run("one corner, state " + to_string(r))) {
          ok = false;
          printf("  NOT FINISHED: %s\n", name.c_str());
        }
        fflush(stdout);
      }
      if (open) printf("  %d open states\n", open);
      openStates += open;
    }
    if (!ok) allDone = false;
    printf("%s: %s, %zu start states, %zu searches, %zu symbolic states stored, closings found %ld, with a deep queen %ld, %.1f s\n", text[k],
           ok ? "FINISHED" : "NOT FINISHED", st.size(), roots, total, nleaf - l0, ndeep - d0, el() - a);
    fflush(stdout);
  }
  printf("%s\n", allDone && !ndeep
                     ? (openStates ? "all searches finished, no queen of depth >= 3 outside the open states" : "all searches finished, no queen of depth >= 3")
                     : "NO PROOF");
}
#endif
