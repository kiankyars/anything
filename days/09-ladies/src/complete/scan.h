// scan.h : the scan with integers.  A state = labels (core.h) + ages of the balls in U, rests of the balls in V, depths of the lines L.
#pragma once
#include "core.h"
#include <set>
struct St { Disc d; vector<int> a, r, k; };
static int D; // greatest allowed depth. A queen of depth > D is never placed, so older balls are dead and lines deeper than D take no more queens.

static string enc(const St &s) { // the state as a string, with the order of equal things removed
    vector<string> u, v, l;
    auto t = [](int a, int b, int c) { string z; z += char(a); z += char(b); z += char(c); return z; };
    for (size_t i = 0; i < s.a.size(); i++) u.push_back(t(s.d.U[i][0], s.a[i], s.d.U[i][1]));
    for (size_t i = 0; i < s.r.size(); i++) v.push_back(t(s.d.V[i][0], s.r[i], s.d.V[i][1]));
    for (size_t i = 0; i < s.k.size(); i++) l.push_back(t(s.k[i], s.d.L[i][0], s.d.L[i][1]));
    sort(u.begin(), u.end()); sort(v.begin(), v.end()); sort(l.begin(), l.end());
    string z = t(s.d.ed, s.d.X, s.d.eo);
    for (int i = 0; i < 4; i++) z += char(s.d.b[i]);
    z += char(u.size()); z += char(v.size());
    for (auto &x : u) z += x; for (auto &x : v) z += x; for (auto &x : l) z += x;
    return z;
}
static St dec(const string &z) {
    St s; int p = 0; s.d.ed = z[p++]; s.d.X = z[p++]; s.d.eo = z[p++];
    for (int i = 0; i < 4; i++) s.d.b[i] = z[p++];
    int nu = z[p++], nv = z[p++];
    for (int i = 0; i < nu; i++, p += 3) { s.d.U.push_back({z[p], z[p + 2]}); s.a.push_back(z[p + 1]); }
    for (int i = 0; i < nv; i++, p += 3) { s.d.V.push_back({z[p], z[p + 2]}); s.r.push_back(z[p + 1]); }
    for (; p < (int)z.size(); p += 3) { s.k.push_back(z[p]); s.d.L.push_back({z[p + 1], z[p + 2]}); }
    return s;
}
static int curP; static vector<Two> curBalls; // for the self tests only: what was placed in the step reported by cb (border queens, balls as (position, depth), ties as (8+quarter, x))
static const vector<Two> *wantB = 0; // test_steps.cpp only: look only at this sorted list of placed balls
static St adv(St s) { for (int &a : s.a) a++; for (int &r : s.r) r--; return s; } // one class further, nothing placed yet

// The step from class x-1 to class x. Calls cb(new state) once for every possibility.
template <class CB> static void step(const St &s0, int x, CB cb) {
    St s = adv(s0); int nu = s.a.size(); vector<char> hit; vector<Rev> rv;
    for (int a : s.a) if (a > D) return;
    for (int r : s.r) hit.push_back(r == 0);
    function<void(int)> rec = [&](int i) { // which balls are placed, and where
        if (i == nu) {
            if (wantB) { vector<Two> b; for (auto &r : rv) b.push_back({r.w >= 0 ? r.w : 8 + TI[s.d.U[r.u][0] - 4][r.tie].c, s.a[r.u]}); sort(b.begin(), b.end()); if (b != *wantB) return; }
            trans(s.d, hit, rv, [&](const Out &o) {
                curP = o.P; curBalls.clear(); for (auto &r : rv) curBalls.push_back({r.w >= 0 ? r.w : 8 + TI[s.d.U[r.u][0] - 4][r.tie].c, s.a[r.u]});
                St z; z.d.ed = o.ed; z.d.X = o.X; z.d.eo = s.d.eo; memcpy(z.d.b, o.b, sizeof o.b);
                for (auto &l : o.oldL) { z.d.L.push_back({s.d.L[l[0]][0], l[1]}); z.k.push_back(s.k[l[0]]); }
                for (auto &l : o.newL) {
                    if (x <= D) { z.d.L.push_back(l); z.k.push_back(x); }
                    else if (l[1] == E) z.d.eo++;     // this line stays empty for ever
                    else if (l[1] != BO) return;      // a queen is promised that can never come
                }
                if (z.d.ed + z.d.eo > MAXE) return;
                for (int j : o.keepU) { z.d.U.push_back(s.d.U[j]); z.a.push_back(s.a[j]); }
                for (auto &u : o.newU) { z.d.U.push_back(u); z.a.push_back(0); }
                for (int j : o.keepV) { z.d.V.push_back(s.d.V[j]); z.r.push_back(s.r[j]); }
                for (auto &v : o.newV) { z.d.V.push_back({v[0], v[1]}); z.r.push_back(s.a[v[2]]); }
                if (booksOK(z.d)) cb(z);
            });
            return;
        }
        // equal balls: count every choice once (kept balls first, then the first position, then the second)
        bool tw = i > 0 && s.d.U[i - 1] == s.d.U[i] && s.a[i - 1] == s.a[i]; int l = s.d.U[i][0], prev = -1;
        if (tw) for (auto &r : rv) if (r.u == i - 1) prev = r.w >= 0 ? (r.w == lw[l][1]) : r.tie;
        if (prev < 0) rec(i + 1);
        for (int t = prev + 1; t < 2; t++) {
            if (l >= 4) { if (s.a[i] == x) { rv.push_back({i, -1, t, -1, 1000}); rec(i + 1); rv.pop_back(); } continue; }
            for (size_t j = 0; j < s.k.size(); j++) if (s.d.L[j][0] == dK[lw[l][t]] && s.k[j] == s.a[i]) { rv.push_back({i, lw[l][t], 0, (int)j, s.a[i]}); rec(i + 1); rv.pop_back(); }
        }
    };
    rec(0);
}

static bool linesDone(const Disc &s, int &eo) { // no line waits for a queen ; eo = number of empty rows and columns
    for (int k = 0; k < 4; k++) { if (s.b[k] == E) eo++; else if (s.b[k] == F1 || s.b[k] == S1) return false; }
    for (auto &l : s.L) { if (l[1] == E) eo++; else if (l[1] == F1 || l[1] == S1) return false; }
    return true;
}
// n = 2x+2, x is the last class: every queen reaching across the middle is seen twice, as a ball of V and as a ball of U.
static int closeNoMiddle(const St &s) {
    int eo = s.d.eo; vector<array<int, 3>> A, B;
    if (s.a.size() != s.r.size() || !linesDone(s.d, eo) || (BUDGET && s.d.ed + eo != MAXE)) return 0;
    for (size_t i = 0; i < s.r.size(); i++) A.push_back({mate[s.d.V[i][0]], s.r[i] - 1, s.d.V[i][1]});
    for (size_t i = 0; i < s.a.size(); i++) B.push_back({s.d.U[i][0], s.a[i], s.d.U[i][1]});
    sort(A.begin(), A.end()); sort(B.begin(), B.end());
    return A == B;
}
// n = 2x+3: there is a middle row and a middle column, class M = x+1 ; s is the state after class x, moved on to M with adv().
// Returns the number of ways to fill the middle row and column.
static int midDepth; // greatest depth of a queen on a middle line, over all ways found by the last call
static vector<vector<Two>> *midSets = 0; // test_steps.cpp only: the queens on the middle lines of every way (half, depth)
static int closeMiddle(const St &s, int M) {
    midDepth = 0;
    vector<array<int, 3>> u; vector<int> hf[4]; int nh[4] = {0, 0, 0, 0}, ways = 0;
    for (size_t i = 0; i < s.a.size(); i++) u.push_back({s.d.U[i][0], s.a[i], s.d.U[i][1]});
    for (size_t i = 0; i < s.r.size(); i++) {
        int c = s.d.V[i][0];
        if (s.r[i] == 0) { nh[c]++; hf[c].push_back(s.d.V[i][1]); continue; } // lands on a diagonal of class M
        array<int, 3> w = {mate[c], s.r[i], s.d.V[i][1]}; auto it = find(u.begin(), u.end(), w); // reaches across the middle
        if (it == u.end()) return 0;
        u.erase(it);
    }
    if (u.size() % 2) return 0;
    sort(u.begin(), u.end());
    struct MQ { int w, d, h; }; vector<MQ> mq; set<vector<array<int, 3>>> tried; // queens on the middle lines: 0 top half, 1 bottom half, 2 left half, 3 right half, 4 centre ; depth, hands
    function<void(vector<array<int, 3>>)> pr = [&](vector<array<int, 3>> v) { // both diagonals of such a queen are long: two balls of U with equal age
        if (v.empty()) {
            vector<array<int, 3>> key; for (auto &q : mq) key.push_back({q.w, q.d, q.h}); sort(key.begin(), key.end()); if (!tried.insert(key).second) return; // same queens again (twin balls exchanged)
            for (int P = 0; P < 16; P++) { // border queens in the middle of the four sides
                static const int cw[4][2] = {{0, 2}, {1, 3}, {0, 3}, {1, 2}}, bc[4][2] = {{TL, TR}, {BL, BR}, {TL, BL}, {TR, BR}}, mk[4] = {R1, R2, C1, C2};
                int ed = s.d.ed, X = s.d.X, hc[4]; bool ok = true;
                for (int c = 0; c < 4 && ok; c++) { int nb = (P >> cw[c][0] & 1) + (P >> cw[c][1] & 1), n = nh[c] + nb; hc[c] = n >= 2; if (!n) ed++; else X += n - 1; if (!flagsOK(nb, hf[c])) ok = false; }
                if (!ok || ed > MAXE || X > 2) continue;
                vector<MQ> al = mq; for (int w = 0; w < 4; w++) if (P >> w & 1) al.push_back({w, 0, hc[bc[w][0]] + hc[bc[w][1]]});
                vector<int> h; for (auto &q : al) h.push_back(q.h);
                int eo = s.d.eo;
                for (int o = 0; o < 2; o++) { // hands on the middle column, the middle row
                    vector<Two> z;
                    for (size_t i = 0; i < al.size(); i++) { int w = al[i].w; if (w == 4) z.push_back({M, (int)i}); else if (w / 2 == o) z.push_back({w % 2 ? 2 * M - al[i].d : al[i].d, (int)i}); }
                    sort(z.begin(), z.end()); int n = z.size(); if (!n) eo++;
                    for (int i = 0; i < n; i++) h[z[i][1]] += (i > 0) + (i < n - 1);
                }
                Disc t = s.d;
                for (size_t i = 0; i < al.size() && ok; i++) {
                    int w = al[i].w, *st = 0; if (w == 4) { if (h[i] != 2) ok = false; continue; }
                    if (!al[i].d) st = &t.b[mk[w]]; else for (size_t j = 0; j < t.L.size(); j++) if (t.L[j][0] == mk[w] && s.k[j] == al[i].d) st = &t.L[j][1];
                    if (!st) { ok = false; break; }
                    int hd = *st == E ? 0 : *st == BO ? 2 : *st == XX ? -9 : 1; if (h[i] + hd != 2) ok = false; if (*st != BO) *st = XX;
                }
                if (!ok || !linesDone(t, eo) || (BUDGET && ed + eo != MAXE)) continue;
                ways++; for (auto &q : mq) midDepth = max(midDepth, q.d);
                if (midSets) { vector<Two> b; for (auto &q : al) b.push_back({q.w, q.d}); sort(b.begin(), b.end()); midSets->push_back(b); }
            }
            return;
        }
        auto a = v[0];
        for (size_t i = 1; i < v.size(); i++) {
            auto b = v[i]; if (b[1] != a[1]) continue; bool dup = false; for (size_t j = 1; j < i; j++) if (v[j] == b) dup = true; if (dup) continue;
            int w = a[0] == Dm && b[0] == Sm ? 0 : a[0] == Dp && b[0] == Sp ? 1 : a[0] == Dp && b[0] == Sm ? 2 : a[0] == Dm && b[0] == Sp ? 3 : a[0] == D0 && b[0] == S0 ? 4 : -1;
            if (w < 0) continue;
            bool twice = false; for (auto &q : mq) if (q.w == w && q.d == a[1]) twice = true; if (twice) continue;
            mq.push_back({w, a[1], a[2] + b[2]}); vector<array<int, 3>> z; for (size_t j = 1; j < v.size(); j++) if (j != i) z.push_back(v[j]);
            pr(z); mq.pop_back();
        }
    };
    pr(u);
    return ways;
}
