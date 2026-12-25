// test_deep.cpp : self tests of deep.cpp against the integer scan (scan.h).
// Part 1: random artificial states with numbers: tryClose (symbolic, any number T of coins, then the middle) against closeNoMiddle / closeMiddle for T = 0, 1, 2, ...
// Part 2: run the symbolic search for one set of corners, then random walks with integers (depths unlimited): every state met must belong to a stored symbolic state.
#define NO_MAIN
#include "deep.cpp"
#include "scan.h"
#include <random>
static void forget() { all.clear(); seen.clear(); work.clear(); }
static mt19937 rg(7); static int rnd(int a, int b) { return a + rg() % (b - a + 1); }
static Num numbers(const St &s, int x) { Num n; n.q.push_back(cst(x)); for (int k : s.k) n.q.push_back(cst(k)); for (int a : s.a) n.q.push_back(cst(a)); for (int r : s.r) n.q.push_back(cst(r)); return n; }
static void closings(int rounds) {
    long yes = 0, no = 0, deepYes = 0, bad = 0, extra = 0; XMIN = 0; D = 99;
    for (int it = 0; it < rounds; it++) {
        St s; int x = rnd(3, 9), T = rnd(0, 3), mid = rg() % 3 ? 1 : 0; s.d.eo = 0; auto stat = [&]() { int z = rnd(0, 5); return z < 3 ? BO : z == 3 ? E : z == 4 ? F1 : S1; };
        for (int k = 0; k < 4; k++) s.d.b[k] = rg() % 5 ? BO : rg() % 2 ? XX : stat();
        int tw = rnd(0, 2), land = mid ? rnd(0, 2) : 0, pairs = mid ? rnd(0, 2) : 0;
        for (int i = 0; i < tw; i++) { int c = rnd(0, 3), f = rg() % 4 == 0, a = rnd(0, x - 1), r = a + 2 * T + 1 + mid; s.d.U.push_back({mate[c], f}); s.a.push_back(a); s.d.V.push_back({c, rg() % 15 ? f : 1 - f}); s.r.push_back(rg() % 15 ? r : max(1, r + rnd(-1, 1))); }
        for (int i = 0; i < land; i++) { s.d.V.push_back({rnd(0, 3), rnd(0, 1)}); s.r.push_back(T + 1); }
        for (int i = 0; i < pairs; i++) { static const int pl[5][3] = {{Dm, Sm, R1}, {Dp, Sp, R2}, {Dp, Sm, C1}, {Dm, Sp, C2}, {D0, S0, -1}}; int w = rnd(0, 9) % 5, a = w == 4 ? x : rnd(0, x - 1), dep = a + T + 1; for (int t = 0; t < 2; t++) { s.d.U.push_back({pl[w][t], rg() % 6 == 0}); s.a.push_back(a); }
            if (w < 4 && dep <= x && rg() % 12) { bool dup = false; for (size_t j = 0; j < s.k.size(); j++) if (s.k[j] == dep && s.d.L[j][0] == pl[w][2]) dup = true; if (!dup) { s.k.push_back(dep); s.d.L.push_back({pl[w][2], stat()}); } } }
        int e0 = 0; for (int k = 0; k < 4; k++) e0 += s.d.b[k] == E; for (auto &l : s.d.L) e0 += l[1] == E;
        s.d.ed = max(0, 4 - e0 - (mid ? rnd(0, 3) : 0)); s.d.X = rnd(0, 2);
        bool col = colourOK(s.d.b, 0) || colourOK(s.d.b, 1), want = false, wantDeep = false; St t = s;
        for (int g = 0; g < 14; g++) { bool dead = false; if (g) { if (!col) break; t = adv(t); for (int r : t.r) if (r <= 0) dead = true; } if (dead) break; if (closeNoMiddle(t)) want = true; if (closeMiddle(adv(t), x + g + 1)) { want = true; if (midDepth >= 3) wantDeep = true; } }
        Node N; N.d = s.d; N.n = numbers(s, x); N.deep = 0; N.parent = -1; N.lev = 0; long a = nleaf, b = ndeep; VERB = -1; tryClose(N); bool got = nleaf > a, gotDeep = ndeep > b;
        extra += (got && !want) || (gotDeep && !wantDeep);
        if ((want && !got) || (wantDeep && !gotDeep)) { if (bad++ < 5) printf("DIFFERENT: want %d %d got %d %d T=%d: %s\n", want, wantDeep, got, gotDeep, T, show(N.d, N.n).c_str()); }
        (want ? yes : no)++; deepYes += wantDeep; }
    printf("closings: %d random states, %ld can be closed (%ld with a deep queen), %ld cannot. Missed by tryClose: %ld. Accepted by tryClose only (e.g. with fractional numbers, harmless): %ld\n", rounds, yes, deepYes, no, bad, extra); }
static bool known(const St &s, int x, int deep) { // is this numeric state in a stored symbolic state?
    int nl = s.k.size(), nu = s.a.size(), nv = s.r.size(); vector<int> o(nl), u(nu), v(nv); for (int i = 0; i < nl; i++) o[i] = i; for (int i = 0; i < nu; i++) u[i] = i; for (int i = 0; i < nv; i++) v[i] = i;
    sort(o.begin(), o.end(), [&](int a, int b) { return s.k[a] < s.k[b]; }); sort(u.begin(), u.end(), [&](int a, int b) { return s.a[a] > s.a[b]; });
    do { St t = s; for (int i = 0; i < nl; i++) { t.k[i] = s.k[o[i]]; t.d.L[i] = s.d.L[o[i]]; } for (int i = 0; i < nu; i++) { t.a[i] = s.a[u[i]]; t.d.U[i] = s.d.U[u[i]]; } for (int i = 0; i < nv; i++) { t.r[i] = s.r[v[i]]; t.d.V[i] = s.d.V[v[i]]; }
        Num n = numbers(t, x), w; w.np = 0; for (auto &g : SY) { Disc e; vector<F> r; apply(g, t.d, n.q, e, r); w.q = r; auto it = seen.find(sig(e, deep)); if (it != seen.end()) for (int j : it->second) if (covers(all[j], w)) return true; }
    } while (next_permutation(v.begin(), v.end())); return false; }
static void walks(int C, double sec) {
    D = 99; vector<pair<string, int>> S0; initial([&](Disc &d, int c) { if (c != C) return; St s; s.d = d; s.a.assign(d.U.size(), 0); S0.push_back({enc(s), 0}); });
    auto t0 = chrono::steady_clock::now(); long nw = 0, checked = 0, missing = 0, plainN = 0, longest = 0; map<int, long> dp;
    while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < sec) { nw++; St s = dec(S0[rg() % S0.size()].first); int deep = 0; if (!known(s, 0, 0)) { printf("start state missing\n"); missing++; }
        for (int x = 1; x <= 16; x++) { vector<string> nx; vector<int> dd; vector<char> pl; Disc old = s.d; step(s, x, [&](St &z) { if (!promisesOK(z.d)) return; int m = 0; for (auto &q : curBalls) m = max(m, q[1]); nx.push_back(enc(z)); dd.push_back(m); pl.push_back(curBalls.empty() && (curP == COL[0] || curP == COL[1]) && z.d.ed == old.ed && z.d.X == old.X && z.d.U.size() == old.U.size() && z.d.V.size() == old.V.size() && z.d.L.size() == old.L.size() && !memcmp(z.d.b, old.b, sizeof old.b)); });
            if (nx.empty()) break; int i = rg() % nx.size(); for (int tr = 0; tr < 3 && !dd[i]; tr++) i = rg() % nx.size(); s = dec(nx[i]); if (dd[i] >= DEEP) deep = 1; if (pl[i]) { plainN++; continue; } dp[dd[i]]++; longest = max(longest, (long)x);
            checked++; bool shut = s.d.ed == 4 && s.d.V.empty(); for (int k = 0; k < 4; k++) if (s.d.b[k] != BO && s.d.b[k] != XX) shut = false; if (shut) break; if (!known(s, x, deep)) { if (missing++ < 3) { St t = s; printf("MISSING at class %d: %s\n", x, show(t.d, numbers(t, x)).c_str()); } break; } } }
    printf("corners %d: %ld random walks, %ld states checked (%ld plain classes passed, last class %ld), %ld missing\n", C, nw, checked, plainN, longest, missing); for (auto &p : dp) printf("  greatest depth placed in the step %d: %ld\n", p.first, p.second); }
// Part 3 (one corner): pick a random state after the first interesting class that belongs to one of the start states of the searches, run this search (if it is short), walk on from there.
static void walks1(double sec) {
    D = 99; vector<St> S0; vector<Node> ch; initial([&](Disc &d, int c) { if (c != 1) return; St s; s.d = d; s.a.assign(d.U.size(), 0); S0.push_back(s); Num n; n.q.push_back(cst(0)); for (size_t i = 0; i < d.U.size(); i++) n.q.push_back(cst(0));
        forget(); addNode(d, n, -1, 0); if (work.empty()) return; int i = work.front(); work.pop_front(); expandNode(i); for (int j : work.ids()) ch.push_back(unpack(j)); });
    vector<Pack> root; for (auto &c : ch) { forget(); addNode(c.d, c.n, -1, c.deep); root.push_back(all.empty() ? Pack() : all[0]); }
    auto t0 = chrono::steady_clock::now(); auto now = [&] { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); }; long searches = 0, longOnes = 0, checked = 0, missing = 0, nowhere = 0, nw = 0; set<int> used;
    while (now() < sec) { St s = S0[rg() % S0.size()]; vector<string> nx; vector<int> dd; step(s, 1, [&](St &z) { if (!promisesOK(z.d)) return; int m = 0; for (auto &q : curBalls) m = max(m, q[1]); bool shut = z.d.ed == 4 && z.d.V.empty(); for (int k = 0; k < 4; k++) if (z.d.b[k] != BO && z.d.b[k] != XX) shut = false; if (!shut) nx.push_back(enc(z)); }); if (nx.empty()) continue;
        string pick = nx[rg() % nx.size()]; int r = -1; St z = dec(pick); for (size_t k = 0; k < root.size() && r < 0; k++) if (!root[k].sg.empty()) { forget(); all.push_back(root[k]); seen[root[k].sg].push_back(0); if (known(z, 1, 0)) r = k; }
        if (r < 0) { nowhere++; if (nowhere < 3) printf("in no start state: %s\n", show(z.d, numbers(z, 1)).c_str()); continue; }
        forget(); addNode(ch[r].d, ch[r].n, -1, ch[r].deep); double a = now(); while (!work.empty() && now() - a < 1.5) { int i = work.front(); work.pop_front(); expandNode(i); } if (!work.empty()) { longOnes++; continue; } searches++; used.insert(r);
        for (int rep = 0; rep < 30; rep++) { nw++; St y = z; int deep = 0; for (int x = 2; x <= 14; x++) { vector<string> n2; vector<int> d2; vector<char> pl; Disc old = y.d; step(y, x, [&](St &w) { if (!promisesOK(w.d)) return; int m = 0; for (auto &q : curBalls) m = max(m, q[1]); n2.push_back(enc(w)); d2.push_back(m); pl.push_back(curBalls.empty() && (curP == COL[0] || curP == COL[1]) && w.d.ed == old.ed && w.d.X == old.X && w.d.U.size() == old.U.size() && w.d.V.size() == old.V.size() && w.d.L.size() == old.L.size() && !memcmp(w.d.b, old.b, sizeof old.b)); });
                if (n2.empty()) break; int i = rg() % n2.size(); for (int tr = 0; tr < 3 && !d2[i]; tr++) i = rg() % n2.size(); y = dec(n2[i]); if (d2[i] >= DEEP) deep = 1; if (pl[i]) continue; checked++; bool shut = y.d.ed == 4 && y.d.V.empty(); for (int k = 0; k < 4; k++) if (y.d.b[k] != BO && y.d.b[k] != XX) shut = false; if (shut) break; if (!known(y, x, deep)) { if (missing++ < 3) printf("MISSING at class %d: %s\n", x, show(y.d, numbers(y, x)).c_str()); break; } } } }
    printf("one corner: %ld random states after class 1 (%zu different start states), %ld searches too long for the test, %ld in no start state; %ld random walks, %ld states checked, %ld missing\n", searches, used.size(), longOnes, nowhere, nw, checked, missing); }
int main(int argc, char **argv) { initSym(); int C = atoi(argv[1]); double sec = atof(argv[2]); if (C == 1) { VERB = 0; walks1(sec); return 0; } closings(300000); forget(); XMIN = 2; VERB = 0;
    initial([&](Disc &d, int c) { if (c != C) return; Num n; n.q.push_back(cst(0)); for (size_t i = 0; i < d.U.size(); i++) n.q.push_back(cst(0)); addNode(d, n, -1, 0); }); while (!work.empty()) { int i = work.front(); work.pop_front(); expandNode(i); } printf("search finished: %zu symbolic states\n", all.size()); walks(C, sec); }
