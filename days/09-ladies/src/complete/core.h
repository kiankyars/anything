// core.h : what can happen at ONE class x (the 12 lines at distance x from the corners / from the main diagonals).
// There are no numbers here, only labels.  Used by shallow.cpp (numbers are integers) and by deep.cpp (numbers are linear forms).
// Words: "ball" = queen that is not on the edge. She is met first on her long diagonal (class y-d: the ball starts, list U),
// then on her position line (class y: she is placed), then on her short diagonal (class y+d: she lands, list V).
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
typedef unsigned long long u64;
typedef array<int, 2> Two;

enum { E = 0, F1 = 1, S1 = 2, BO = 3, XX = 4 }; // status of a row or column: no queen yet / queens on the first side only and one more must come /
                                                // the same with the second side / queens on both sides / closed for ever
enum { TL = 0, BR = 1, TR = 2, BL = 3 };        // corners = short diagonals.  TL, BR belong to system A, TR, BL to system B
enum { Dm = 0, Dp = 1, Sm = 2, Sp = 3, D0 = 4, S0 = 5 }; // long diagonals: r-c=-x, r-c=x (system A), r+c=m-x, r+c=m+x (B), and the two main ones
enum { R1 = 0, R2 = 1, C1 = 2, C2 = 3 };                 // row k, row m-k, column k, column m-k ; first side = left / top
enum { wT, wB, wTp, wBp, wL, wR, wLp, wRp };             // the eight positions (d,y),(m-d,y),(d,m-y),(m-d,m-y),(y,d),(y,m-d),(m-y,d),(m-y,m-d)

static const int oK[8] = {C1, C1, C2, C2, R1, R1, R2, R2}, oS[8] = {0, 1, 0, 1, 0, 1, 0, 1}; // position line (class y) and the side on it
static const int dK[8] = {R1, R2, R1, R2, C1, C2, C1, C2}, dS[8] = {0, 0, 1, 1, 0, 0, 1, 1}; // depth line (class d) and the side on it
static const int sC[8] = {TL, BL, TR, BR, TL, TR, BL, BR}, lL[8] = {Dm, Sp, Sm, Dp, Dp, Sp, Sm, Dm}; // short diagonal (y+d), long diagonal (y-d)
static const int lw[4][2] = {{wT, wRp}, {wL, wBp}, {wTp, wLp}, {wB, wR}};                      // the two positions on a long diagonal
struct Tie { int c, k1, s1, k2, s2; }; // a queen on a main diagonal, d = y : her corner and her two position lines
static const Tie TI[2][2] = {{{TL, R1, 0, C1, 0}, {BR, R2, 1, C2, 1}}, {{TR, R1, 1, C2, 0}, {BL, R2, 0, C1, 1}}};
static const int mate[4] = {Sm, Sp, Dm, Dp}; // a "short" diagonal beyond the middle is this long diagonal of the other system
static inline bool lA(int l) { return l == Dm || l == Dp || l == D0; }
static inline bool cA(int c) { return c == TL || c == BR; }

// the state without numbers. ed = empty diagonals so far, X = surplus queens on diagonals so far, eo = rows/columns given up as empty,
// b = status of the four border lines, U = (long diagonal, hands on it), V = (corner, promised hands), L = (kind of line, status)
struct Disc { int ed, X, eo; int b[4]; vector<Two> U, V, L; };
struct Rev { int u, w, tie, line, rank; }; // ball u is placed: position w and depth line number 'line', or tie number 'tie'; rank = order by depth
struct Out {
    int ed, X, b[4]; vector<Two> oldL /* index, status */, newL, newU; vector<array<int, 3>> newV /* corner, promise, ball */;
    vector<int> keepU, keepV; int P; bool plain;
};
static bool BUDGET = true; // false only in the self test: no limit for empty lines, no Lemma "books", but never three queens on a diagonal
static int MAXE = 4;       // number of empty lines of a full dance
static int onlyP = -1;     // test_steps.cpp only: look at one set of border queens

// A new queen on her depth line sees h neighbours there. New status, or -1 = impossible.
static int app(int st, int side, int h) {
    int mine = side ? S1 : F1;
    if (st == E) return h == 0 ? XX : h == 1 ? mine : -1;
    if (st == BO) return h == 2 ? BO : -1;
    if (st == XX) return -1;
    if (st == mine) return h == 2 ? st : h == 1 ? XX : -1;
    return h == 1 ? BO : -1;
}
static const int COL[2] = {1 << wT | 1 << wR | 1 << wBp | 1 << wLp, 1 << wTp | 1 << wRp | 1 << wB | 1 << wL}; // heads, tails
static bool colourOK(const int *b, int col) { // may a plain coin of this colour stand here without changing anything?
    for (int w = 0; w < 8; w++)
        if (COL[col] >> w & 1 && app(b[dK[w]], dS[w], 2) != b[dK[w]]) return false;
    return true;
}
// nb border queens and the balls with promised hands f meet on one short diagonal (border queens stand at its ends)
static bool flagsOK(int nb, const vector<int> &f) {
    int n = nb + f.size();
    if (f.empty()) return n <= 2;
    if (n == 1) return f[0] == 0;
    if (n == 2) { for (int z : f) if (z != 1) return false; return true; }
    if (n == 3 && BUDGET) { int two = 0; for (int z : f) { if (z == 0) return false; two += z == 2; } return two == 1; }
    return false;
}

// All possibilities for one class. hit[i]: ball i of V lands here. rv: the balls placed here. Calls cb(Out) for each possibility.
template <class CB> static void trans(const Disc &s, const vector<char> &hit, const vector<Rev> &rv, CB cb) {
    int nh[4] = {0, 0, 0, 0}, fa = 0, fb = 0; // landings per corner ; balls in the air per system
    vector<int> hf[4];
    for (size_t i = 0; i < s.V.size(); i++)
        if (hit[i]) { nh[s.V[i][0]]++; hf[s.V[i][0]].push_back(s.V[i][1]); } else (cA(s.V[i][0]) ? fa : fb)++;
    for (auto &u : s.U) (lA(u[0]) ? fa : fb)++;
    if (BUDGET && (fa > 2 || fb > 2)) return; // Lemma 4 (a)
    Out o; vector<char> gone(s.U.size(), 0);
    for (auto &r : rv) gone[r.u] = 1;
    for (size_t i = 0; i < s.U.size(); i++) if (!gone[i]) o.keepU.push_back(i);
    for (size_t i = 0; i < s.V.size(); i++) if (!hit[i]) o.keepV.push_back(i);
    struct Q { int type, w, r, hL, hS, c; }; // type 0 border queen, 1 placed ball, 2 placed ball on a main diagonal ; hands on the two diagonals
    for (int P = 0; P < 256; P++) {          // P = set of border queens of this class
        if (onlyP >= 0 && P != onlyP) continue;
        int nbS[4] = {0, 0, 0, 0}, nbL[4] = {0, 0, 0, 0}, ed = s.ed, X = s.X, hSb[4]; bool ok = true;
        for (int w = 0; w < 8; w++) if (P >> w & 1) { nbS[sC[w]]++; nbL[lL[w]]++; if (s.b[dK[w]] == XX) ok = false; }
        for (int c = 0; c < 4 && ok; c++) { // the four short diagonals
            int n = nh[c] + nbS[c]; hSb[c] = n >= 2;
            if (!n) ed++; else X += n - 1;
            if (!flagsOK(nbS[c], hf[c])) ok = false;
        }
        if (!ok || X > 2 || ed + s.eo > MAXE) continue;
        vector<Q> q; vector<Two> side[4][2]; // queens on the four position lines, by side, from the edge inwards
        for (int w = 0; w < 8; w++) if (P >> w & 1) { side[oK[w]][oS[w]].push_back({-1, (int)q.size()}); q.push_back({0, w, -1, 0, hSb[sC[w]], sC[w]}); }
        for (size_t j = 0; j < rv.size(); j++) {
            auto &r = rv[j]; int h = s.U[r.u][1], k = q.size();
            if (r.w >= 0) { side[oK[r.w]][oS[r.w]].push_back({r.rank, k}); q.push_back({1, r.w, (int)j, h, 0, sC[r.w]}); }
            else { const Tie &t = TI[s.U[r.u][0] - 4][r.tie]; side[t.k1][t.s1].push_back({1000, k}); side[t.k2][t.s2].push_back({1000, k}); q.push_back({2, -1, (int)j, h, 0, t.c}); }
        }
        int can = 0; // position lines with queens on one side only: is there a further queen between them (open) or not?
        for (int k = 0; k < 4; k++) { sort(side[k][0].begin(), side[k][0].end()); sort(side[k][1].begin(), side[k][1].end()); if (side[k][0].empty() != side[k][1].empty()) can |= 1 << k; }
        for (int op = 0; op < 16; op++) {
            if (op & ~can) continue;
            int nst[4]; vector<int> hO(q.size(), 0); // new status and hands on the position lines
            for (int k = 0; k < 4; k++) {
                int a = side[k][0].size(), b = side[k][1].size();
                if (a + b == 0) { nst[k] = E; continue; }
                bool open = op >> k & 1; nst[k] = a && b ? BO : open ? (a ? F1 : S1) : XX;
                for (int t = 0; t < 2; t++) { auto &v = side[k][t]; int n = v.size();
                    for (int i = 0; i < n; i++) hO[v[i][1]] += (i > 0) + (i < n - 1 || nst[k] != XX); }
            }
            bool bad = false;
            for (size_t i = 0; i < q.size(); i++) if (hO[i] + q[i].hL + q[i].hS > 2) bad = true;
            if (bad) continue;
            int st[4]; // number of new balls on the four long diagonals of this class
            function<void(int, int, int, int, int)> go = [&](int l, int e2, int x2, int A, int B) {
                if (e2 + s.eo > MAXE || x2 > 2 || (BUDGET && (A > 2 || B > 2))) return;
                if (l < 4) {
                    for (int k = 0; k <= (BUDGET ? 3 : 2) - nbL[l]; k++) { int n = nbL[l] + k; st[l] = k; go(l + 1, e2 + (n == 0), x2 + (n ? n - 1 : 0), A + (l < 2 ? k : 0), B + (l < 2 ? 0 : k)); }
                    return;
                }
                vector<int> hL(q.size());
                for (size_t i = 0; i < q.size(); i++) { hL[i] = q[i].type ? q[i].hL : (nbL[lL[q[i].w]] + st[lL[q[i].w]] >= 2); if (hO[i] + hL[i] + q[i].hS > 2) return; }
                o.newU.clear();
                for (int l = 0; l < 4; l++) { int n = nbL[l] + st[l]; for (int i = 0; i < st[l]; i++) o.newU.push_back({l, n == 1 ? 0 : n == 2 ? 1 : i == 0 ? 2 : 1}); }
                int b[4]; memcpy(b, s.b, sizeof b);
                vector<int> ls(s.L.size()), hS(q.size(), 0);
                for (size_t i = 0; i < ls.size(); i++) ls[i] = s.L[i][1];
                function<void(size_t)> dep = [&](size_t i) { // the missing hands are on the depth line or (balls) promised on the short diagonal
                    if (i == q.size()) {
                        o.ed = e2; o.X = x2; memcpy(o.b, b, sizeof b); o.oldL.clear(); o.newL.clear(); o.newV.clear();
                        for (size_t j = 0; j < ls.size(); j++) if (ls[j] != XX) o.oldL.push_back({(int)j, ls[j]});
                        for (int k = 0; k < 4; k++) if (nst[k] != XX) o.newL.push_back({k, nst[k]});
                        for (size_t j = 0; j < q.size(); j++) if (q[j].type) o.newV.push_back({q[j].c, hS[j], rv[q[j].r].u});
                        o.P = P;
                        o.plain = rv.empty() && o.keepV.size() == s.V.size() && (P == COL[0] || P == COL[1]) && o.newU.empty() && o.newL.empty() && !memcmp(b, s.b, sizeof b) && e2 == s.ed && x2 == s.X;
                        cb(o); return;
                    }
                    Q &a = q[i]; int need = 2 - hO[i] - hL[i] - a.hS;
                    if (a.type == 0) { int k = dK[a.w], z = b[k], n = app(z, dS[a.w], need); if (n < 0) return; b[k] = n; dep(i + 1); b[k] = z; }
                    else if (a.type == 1) { int j = rv[a.r].line, z = ls[j]; for (int h = 0; h <= need; h++) { int n = app(z, dS[a.w], h); if (n < 0) continue; ls[j] = n; hS[i] = need - h; dep(i + 1); ls[j] = z; } }
                    else { hS[i] = need; dep(i + 1); }
                };
                dep(0);
            };
            go(0, ed, X, fa, fb);
        }
    }
}

// Lemma 4 (a)-(c): a double count of the future queens. If it fails the state cannot be completed to a full dance.
static bool booksOK(const Disc &s) {
    if (!BUDGET) return true;
    int fA = 0, fB = 0, U = s.U.size(), hu = 0, hv = 0, pi = 2 * s.eo;
    for (auto &u : s.U) { hu += u[1]; (lA(u[0]) ? fA : fB)++; }
    for (auto &v : s.V) { hv += v[1]; (cA(v[0]) ? fA : fB)++; }
    if (fA > 2 || fB > 2) return false;
    auto weight = [](int st) { return st == E ? 2 : st == F1 || st == S1 ? 1 : 0; };
    for (int k = 0; k < 4; k++) pi += weight(s.b[k]);
    for (auto &l : s.L) pi += weight(l[1]);
    int t = 2 * U + 4 - 2 * s.X + hu - hv - pi;
    if (t % 2) { printf("ODD BOOKS\n"); exit(1); }
    int sL = t / 2; // = surplus - empty, over the long diagonals met so far
    for (int e = 4; e >= 2; e--) { // e = number of empty diagonals in the end ; still to come: rE empty ones, El of them long, and rX surplus, Xl of it long
        int rE = e - s.ed, rX = e - 2 - s.X;
        if (rE < 0 || rX < 0 || s.eo > 4 - e) continue;
        for (int El = 0; El <= rE; El++) for (int Xl = 0; Xl <= rX; Xl++) {
            int g = sL + Xl - El, Es = rE - El, Xs = rX - Xl;
            if (g >= 0 && g <= 2 && fA + fB + Es - Xs + Xl - El == 2 * g && abs(fA - g) + abs(fB - g) <= rE + rX) return true;
        }
    }
    return false;
}

// class 0: the four corner squares and the two main diagonals. cb(state, set of occupied corners)
template <class CB> static void initial(CB cb) {
    static const int cl[4][2] = {{TL, TR}, {BL, BR}, {TL, BL}, {TR, BR}}; // corners on row 0, row m, column 0, column m
    for (int C = 0; C < 16; C++) {
        bool c[4]; int ed = 0;
        for (int i = 0; i < 4; i++) { c[i] = C >> i & 1; ed += !c[i]; }
        for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) { // a, b balls start on the two main diagonals
            int n1 = c[TL] + c[BR] + a, n2 = c[TR] + c[BL] + b, e = ed + (n1 == 0) + (n2 == 0), X = (n1 ? n1 - 1 : 0) + (n2 ? n2 - 1 : 0);
            if (e > MAXE || X > 2 || (!BUDGET && (n1 > 2 || n2 > 2))) continue;
            for (int op = 0; op < 16; op++) {
                Disc s; s.ed = e; s.X = X; s.eo = 0; int hh[4] = {0, 0, 0, 0}; bool ok = true;
                for (int k = 0; k < 4; k++) {
                    int f = cl[k][0], g = cl[k][1]; bool open = op >> k & 1;
                    if (c[f] == c[g]) { if (open) ok = false; s.b[k] = c[f] ? BO : E; if (c[f]) { hh[f]++; hh[g]++; } }
                    else if (open) { s.b[k] = c[f] ? F1 : S1; hh[c[f] ? f : g]++; }
                    else s.b[k] = XX;
                }
                for (int i = 0; i < 4; i++) if (c[i] && hh[i] + ((i < 2 ? n1 : n2) >= 2) != 2) ok = false;
                if (!ok) continue;
                for (int i = 0; i < a; i++) s.U.push_back({D0, n1 == 1 ? 0 : n1 == 2 ? 1 : i == 0 ? 2 : 1});
                for (int i = 0; i < b; i++) s.U.push_back({S0, n2 == 1 ? 0 : n2 == 2 ? 1 : i == 0 ? 2 : 1});
                if (booksOK(s)) cb(s, C);
            }
        }
    }
}
