// shallow.cpp D : counts the full dances of ALL sizes in which every queen has distance at most D to the edge.
// Classes 1..D are done one by one. After that the rules do not depend on the class any more: a finite automaton.
#include "scan.h"
struct Big { unsigned a[64]; Big(u64 z = 0) { memset(a, 0, sizeof a); for (int i = 0; z; i++) { a[i] = z & ((1u << 30) - 1); z >>= 30; } } }; // 1920 bits
static void addmul(Big &x, const Big &y, u64 k) { // x += k*y
    u64 c = 0; for (int i = 0; i < 64; i++) { u64 t = x.a[i] + (u64)y.a[i] * k + c; x.a[i] = t & ((1u << 30) - 1); c = t >> 30; }
    if (c) { printf("number too big\n"); exit(1); } }
static bool eq(const Big &x, const Big &y) { return !memcmp(x.a, y.a, sizeof x.a); }

int main(int argc, char **argv) {
    D = atoi(argv[1]); unordered_map<string, u64> cur;
    initial([&](Disc &d, int) { St s; s.d = d; s.a.assign(d.U.size(), 0); cur[enc(s)]++; });
    for (int x = 1; x <= D; x++) {
        unordered_map<string, u64> nx; for (auto &p : cur) step(dec(p.first), x, [&](St &z) { nx[enc(z)] += p.second; });
        cur.swap(nx); printf("class %d: %zu states\n", x, cur.size()); }
    // all states that can be reached from here
    vector<string> name; unordered_map<string, int> id; vector<vector<pair<int, u64>>> to;
    auto get = [&](const string &k) { auto it = id.find(k); if (it != id.end()) return it->second; int i = name.size(); id[k] = i; name.push_back(k); return i; };
    for (auto &p : cur) get(p.first);
    for (size_t i = 0; i < name.size(); i++) { map<int, u64> m; step(dec(name[i]), D + 1, [&](St &z) { m[get(enc(z))]++; }); to.push_back(vector<pair<int, u64>>(m.begin(), m.end())); }
    // the states from which the middle can be closed at once or later
    int N = name.size(); vector<int> even(N), odd(N), q; vector<vector<int>> from(N); vector<char> live(N, 0);
    for (int i = 0; i < N; i++) { St s = dec(name[i]); even[i] = closeNoMiddle(s); odd[i] = closeMiddle(adv(s), D + 1); for (auto &t : to[i]) from[t.first].push_back(i); if (even[i] || odd[i]) { live[i] = 1; q.push_back(i); } }
    for (size_t h = 0; h < q.size(); h++) for (int j : from[q[h]]) if (!live[j]) { live[j] = 1; q.push_back(j); }
    int L = q.size(); printf("automaton: %d states, %d of them can be completed\n", N, L);
    // compare with the formula
    vector<Big> cnt(N); for (auto &p : cur) cnt[id[p.first]] = Big(p.second);
    bool ok = true; int steps = 0; Big two(1); // 2^(x-3)
    for (int x = D; steps < L + 8; x++) {
        Big ev, od; for (int i : q) { addmul(ev, cnt[i], even[i]); addmul(od, cnt[i], odd[i]); }
        if (x <= 8) printf("n=%d: %llu   n=%d: %llu\n", 2 * x + 2, ev.a[0] + ((u64)ev.a[1] << 30), 2 * x + 3, od.a[0] + ((u64)od.a[1] << 30));
        if (x >= 3) { steps++;
            Big fe(8), fo, lhs = od; addmul(fe, two, 8);          // n = 2x+2: 8*(2^((n-8)/2) + 1)
            addmul(lhs, Big(2 * x + 3), 8); addmul(fo, two, 192); // n = 2x+3: 8*(3*2^((n-3)/2) - n), here with 8n added on both sides
            if (!eq(ev, fe) || !eq(lhs, fo)) { ok = false; if (steps < 10) printf("n=%d or n=%d differs from the formula\n", 2 * x + 2, 2 * x + 3); }
            Big t; addmul(t, two, 2); two = t; }
        vector<Big> nx(N); for (int i : q) for (auto &t : to[i]) if (live[t.first]) addmul(nx[t.first], cnt[i], t.second);
        cnt.swap(nx); }
    printf("%s for x = 3 .. %d (%d consecutive classes; the recurrence has order at most %d)\n", ok ? "count = 8*a(n)" : "count differs from 8*a(n)", steps + 2, steps, L + 3);
}
