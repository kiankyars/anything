// test_steps.cpp : self test of core.h and scan.h with queens of EVERY depth.
// "Loose dance" = any set of queens (any number, any number of empty lines) in which every queen has exactly two hands, no diagonal holds
// three queens and at most two diagonals hold two. Part 1: all loose dances for n = 2..5, brute force against the scan without budget rules.
// Part 2: random loose dances on bigger boards; the scan must find a way through each of them (exactly one).
#include "scan.h"
#include <chrono>
#include <random>
static int n, X, hands[256], need[256], rowl[20], coll[20], dl[48], al[48]; static u64 total; static bool rnd; static mt19937 rg(1); static double pq; static vector<vector<Two>> found; static long budget;
static void brute(int sq) { // squares in reading order ; hands = -1: no queen
    if (rnd && (!found.empty() || --budget < 0)) return;
    if (sq == n * n) {
        for (int i = 0; i < n * n; i++) if (hands[i] == 1 || hands[i] == 0) return;
        total++; if (rnd) { found.emplace_back(); for (int i = 0; i < n * n; i++) if (hands[i] >= 0) found.back().push_back({i / n, i % n}); } return; }
    int r = sq / n, c = sq % n;
    if (c == 0) for (int i = 0; i < sq; i++) if (hands[i] >= 0 && hands[i] < 2) { // can she still get her hands from below?
        int ri = i / n, ci = i % n, f = (coll[ci] == i) + (dl[ri - ci + n] == i && ci + (r - ri) < n) + (al[ri + ci] == i && ci - (r - ri) >= 0); if (hands[i] + f < 2) return; }
    int w = c ? rowl[r] : -1, nn = coll[c], a = dl[r - c + n], b = al[r + c], h = (w >= 0) + (nn >= 0) + (a >= 0) + (b >= 0), x = (a >= 0) + (b >= 0), lst[4] = {w, nn, a, b};
    bool can = h <= 2 && X + x <= 2 && !(a >= 0 && need[a] & 1) && !(b >= 0 && need[b] & 2); for (int i : lst) if (i >= 0 && hands[i] >= 2) can = false;
    bool first = rnd && uniform_real_distribution<>(0, 1)(rg) < pq;
    for (int turn = 0; turn < 2; turn++) {
        if ((turn == 0) != first) { rowl[r] = w; brute(sq + 1); rowl[r] = w; continue; }
        if (!can) continue;
        for (int i : lst) if (i >= 0) hands[i]++;
        hands[sq] = h; need[sq] = (a >= 0) | (b >= 0) << 1; X += x; rowl[r] = coll[c] = dl[r - c + n] = al[r + c] = sq;
        brute(sq + 1);
        rowl[r] = w; coll[c] = nn; dl[r - c + n] = a; al[r + c] = b; X -= x; hands[sq] = -1; for (int i : lst) if (i >= 0) hands[i]--;
    }
}
static void start(int nn) { n = nn; memset(hands, -1, sizeof hands); memset(coll, -1, sizeof coll); memset(dl, -1, sizeof dl); memset(al, -1, sizeof al); memset(rowl, -1, sizeof rowl); X = 0; total = 0; found.clear(); brute(0); }
static u64 follow(const vector<Two> &q) { // number of ways of the scan that place exactly the queens q
    int m = n - 1; map<int, int> P; map<int, vector<Two>> B; vector<Two> mid; int C = 0;
    for (auto &z : q) { int r = z[0], c = z[1], a = min(r, m - r), b = min(c, m - c), d = min(a, b), y = max(a, b); if (y == 0) { C |= 1 << (r ? (c ? BR : BL) : (c ? TR : TL)); continue; } if (2 * y == m) { if (a == b) mid.push_back({4, a}); else if (2 * c == m) mid.push_back({r > c, a}); else mid.push_back({2 + (c > r), b}); continue; }
        int w = a < b ? (r == a ? (c == b ? wT : wTp) : (c == b ? wB : wBp)) : (c == b ? (r == a ? wL : wLp) : (r == a ? wR : wRp));
        if (d == 0) P[y] |= 1 << w; else if (d == y) B[y].push_back({8 + (r == y ? (c == y ? TL : TR) : (c == y ? BL : BR)), y}); else B[y].push_back({w, d}); }
    sort(mid.begin(), mid.end()); for (auto &p : B) sort(p.second.begin(), p.second.end());
    unordered_map<string, u64> cur; initial([&](Disc &d, int cc) { if (cc != C) return; St s; s.d = d; s.a.assign(d.U.size(), 0); cur[enc(s)]++; });
    int last = (n - 2) / 2; for (int x = 1; x <= last; x++) { unordered_map<string, u64> nx; onlyP = P[x]; wantB = &B[x]; for (auto &p : cur) step(dec(p.first), x, [&](St &z) { if (curP != P[x]) return; vector<Two> b = curBalls; sort(b.begin(), b.end()); if (b != B[x]) return; nx[enc(z)] += p.second; }); onlyP = -1; wantB = 0; cur.swap(nx); }
    u64 ways = 0; for (auto &p : cur) { St s = dec(p.first); if (n % 2 == 0) ways += p.second * closeNoMiddle(s); else { vector<vector<Two>> ms; midSets = &ms; closeMiddle(adv(s), last + 1); midSets = 0; for (auto &b : ms) if (b == mid) ways += p.second; } }
    return ways; }
int main(int argc, char **argv) {
    double sec = argc > 1 ? atof(argv[1]) : 30; BUDGET = false; MAXE = 99; D = 99; u64 scan[8] = {0};
    unordered_map<string, u64> cur; initial([&](Disc &d, int) { St s; s.d = d; s.a.assign(d.U.size(), 0); cur[enc(s)]++; });
    for (int x = 0; x <= (argc > 2); x++) { if (x) { unordered_map<string, u64> nx; for (auto &p : cur) step(dec(p.first), x, [&](St &z) { nx[enc(z)] += p.second; }); cur.swap(nx); }
        for (auto &p : cur) { St s = dec(p.first); scan[2 * x + 2] += p.second * closeNoMiddle(s); scan[2 * x + 3] += p.second * closeMiddle(adv(s), x + 1); } }
    rnd = false; for (int k = 2; k <= (argc > 2 ? 5 : 3); k++) { start(k); printf("n=%d: %llu loose dances by brute force, %llu by the scan: %s\n", k, total, scan[k], total == scan[k] ? "ok" : "DIFFERENT"); fflush(stdout); }
    rnd = true; auto t0 = chrono::steady_clock::now(); map<int, array<long, 3>> st; map<int, long> deep; long bad = 0;
    while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < sec) { int k = 6 + rg() % 6; pq = 0.1 + 0.4 * uniform_real_distribution<>(0, 1)(rg); budget = 300000; start(k); if (found.empty() || found[0].empty()) continue; auto q = found[0]; int dm = 0; for (auto &z : q) dm = max(dm, min(min(z[0], n - 1 - z[0]), min(z[1], n - 1 - z[1]))); u64 w = follow(q); st[k][0]++; if (w == 1) st[k][1]++; else { bad++; if (bad < 4) { printf("n=%d: %llu ways for", n, w); for (auto &z : q) printf(" (%d,%d)", z[0], z[1]); printf("\n"); } } deep[dm]++; }
    for (auto &p : st) printf("n=%d: %ld random loose dances, exactly one way through the scan for %ld of them\n", p.first, p.second[0], p.second[1]);
    for (auto &p : deep) printf("greatest depth %d: %ld dances\n", p.first, p.second); printf(bad ? "NOT OK\n" : "ok\n"); }
