// open_scan.cpp SECONDS : integer scan of all full dances (all depths) that begin with K, one class after the other.
// For every size n = 2x+2, 2x+3 it prints the number of ways to close the middle. Mirror image K' is not needed.
#include "scan.h"
#include <chrono>
static bool promisesOK(const Disc &d) { // Lemma 4 (d), as in deep.cpp
    int need = 0; vector<char> used(d.U.size(), 0);
    for (auto &v : d.V) if (v[1]) { bool f = false; for (size_t j = 0; j < d.U.size(); j++) if (!used[j] && d.U[j][0] == mate[v[0]] && d.U[j][1] == v[1]) { used[j] = 1; f = true; break; } if (!f) need = 1; }
    return d.X + need <= 2;
}
int main(int argc, char **argv) {
    double sec = argc > 1 ? atof(argv[1]) : 60; D = 120; auto t0 = chrono::steady_clock::now(); auto el = [&] { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    int P[4] = {0, 1 << wT | 1 << wR | 1 << wBp | 1 << wLp, 1 << wB | 1 << wRp, 1 << wB | 1 << wTp | 1 << wL | 1 << wRp}; vector<Two> B[4]; B[1] = {{8 + TR, 1}}; B[3] = {{wBp, 1}};
    unordered_map<string, u64> cur; initial([&](Disc &d, int C) { if (C != 1) return; St s; s.d = d; s.a.assign(d.U.size(), 0); cur[enc(s)]++; });
    for (int x = 1; x < 120 && el() < sec; x++) {
        unordered_map<string, u64> nx; if (x <= 3) { onlyP = P[x]; wantB = &B[x]; } else { onlyP = -1; wantB = 0; }
        for (auto &p : cur) step(dec(p.first), x, [&](St &z) { if (promisesOK(z.d)) nx[enc(z)] += p.second; });
        cur.swap(nx); u64 e = 0, o = 0; size_t big = 0; for (auto &p : cur) { St s = dec(p.first); if (closeNoMiddle(s)) e += p.second; if (closeMiddle(adv(s), x + 1)) o += p.second; bool shut = s.d.ed == 4 && s.d.V.empty(); for (int k = 0; k < 4; k++) if (s.d.b[k] != BO && s.d.b[k] != XX) shut = false; if (!shut) big++; }
        printf("class %d: %zu states (%zu not shut), n=%d: %llu dances, n=%d: %llu dances, %.1f s\n", x, cur.size(), big, 2 * x + 2, e, 2 * x + 3, o, el()); fflush(stdout);
    }
}
