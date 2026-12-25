// referee.cpp -- METHOD 3: a referee's check, written before looking at the other two programs and tidied up afterwards.
// Only for 13 or 15 birds (5 rounds).  It takes the one-line birds off first, and it tests a network with a formula instead of
// playing the calls.  Networks that work are printed (graph6 format, with repeats); the count goes to stderr.
//
//   g++ -O3 -march=native -o referee referee.cpp
//   for p in 0 1 2 3 4 5 6; do geng -c -q -d2 $((13-p)) $((16-p)):$((16-p)); done | ./referee 13
//   geng -c -q 13 16:16 | ./referee 13        (slower: tests every network as it is, no birds taken off first)
//
// (few lines)  Count how many birds can hear the news of a bird v: a first call with a friend in round i brings it to at most
//    2^(5-i) more birds, a repeated call in round i costs 2^(5-i) again, because the friend could have told somebody new.
//    With 13 or more birds this count, read forwards and backwards in time, shows:
//    (A) a bird with one or two lines has to call in round 1 and in round 5;
//    (B) the only friend of a one-line bird has at least three other lines, and calls others in rounds 2, 3 and 4.
//    So no two one-line birds share a friend.  Without its one-line birds the network is a "core" in which everybody has
//    at least two lines.  geng lists the cores; here p one-line birds are hung on p different core birds with >= 3 core lines.
// (formula)  After round 1 the two ends of a call know the same.  Call such a pair, or a bird silent in round 1, a teller X.
//    In the same way let a listener Y be a pair that calls in round 5, or a bird silent in round 5.  Then everybody learns
//    everything exactly if for all X and Y:  X, enlarged by its calls in round 2 and then in round 3,  meets
//    Y, enlarged by its calls in round 4.
// (tidy)  Extra calls never hurt, so every round is a maximal set of disjoint calls.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef uint16_t Set;                                             // a set of birds
static int n; static Set adj[16], ALL;
struct Round { int8_t mate[16]; Set busy; };                      // mate[v] = v for a silent bird
static vector<Round> rounds;
static inline int size(Set s) { return __builtin_popcount(s); }
static inline int first(Set s) { return __builtin_ctz(s); }

static void list_rounds(Set busy, Set silent, Round& r) {         // all maximal sets of disjoint calls
  Set left = ALL & ~(busy | silent);
  if (!left) { r.busy = busy; rounds.push_back(r); return; }
  int v = first(left);
  for (Set c = adj[v] & left; c; c &= c - 1) { int w = first(c); r.mate[v] = w; r.mate[w] = v;
    list_rounds(busy | 1 << v | 1 << w, silent, r); r.mate[v] = v; r.mate[w] = w; }
  if (!(adj[v] & silent)) list_rounds(busy, silent | 1 << v, r);
}
static bool can_cover(Set must, Set busy) {                       // is there a round in which all of "must" call?
  Set left = must & ~busy; if (!left) return true;
  int v = first(left);
  for (Set c = adj[v] & ~busy; c; c &= c - 1) if (can_cover(must, busy | 1 << v | 1 << first(c))) return true;
  return false;
}
static inline Set enlarge(Set s, const Round& r) { Set t = s; for (; s; s &= s - 1) t |= 1 << r.mate[first(s)]; return t; }

// Two rounds at the beginning (1, then 2), or read backwards at the end (5, then 4): the enlarged tellers / listeners.
struct Pair { Set part[16]; int parts, outer, inner; Set silent; };
static bool replay(const int* plan) {                             // plays a schedule by the rules of the game
  Set knows[16]; for (int v = 0; v < n; v++) knows[v] = 1 << v;
  for (int t = 0; t < 5; t++) { Set old[16]; memcpy(old, knows, sizeof old);
    for (int v = 0; v < n; v++) { int w = rounds[plan[t]].mate[v]; if (w != v && !(adj[v] >> w & 1)) return false; knows[v] = old[v] | old[w]; } }
  for (int v = 0; v < n; v++) if (knows[v] != ALL) return false;
  return true;
}
static bool works() {
  Set must = 0, hosts = 0;                                        // (A) who has to call in rounds 1 and 5; (B) friends of one-line birds
  for (int v = 0; v < n; v++) { if (size(adj[v]) <= 2) must |= 1 << v; if (size(adj[v]) == 1) hosts |= adj[v]; }
  must |= hosts;
  if (!can_cover(must, 0)) return false;
  rounds.clear(); Round r; for (int v = 0; v < 16; v++) r.mate[v] = v; list_rounds(0, 0, r);
  static vector<Pair> S; S.clear();
  for (size_t i = 0; i < rounds.size(); i++) if ((rounds[i].busy & must) == must)
    for (size_t j = 0; j < rounds.size(); j++) {
      Pair p; p.silent = ALL & ~rounds[i].busy;                   // news must reach 2 birds in two rounds, so silent in 1 -> busy in 2
      if ((p.silent | hosts) & ~rounds[j].busy) continue;
      p.outer = i; p.inner = j; p.parts = 0; for (Set& q : p.part) q = 0xFFFF;
      for (int v = 0; v < n; v++) { int w = rounds[i].mate[v]; if (w >= v) p.part[p.parts++] = enlarge(1 << v | 1 << w, rounds[j]); }
      S.push_back(p);
    }
  // ends[g] = bit set of all endings in S in which every listener meets the set g
  static vector<uint64_t> bits; static vector<uint32_t> stamp(65536, 0); static vector<size_t> where(65536); static uint32_t now = 0;
  size_t words = (S.size() + 63) / 64; bits.clear(); now++;
  auto ends = [&](Set g) { if (stamp[g] != now) { stamp[g] = now; where[g] = bits.size(); bits.resize(bits.size() + words, 0);
      for (size_t z = 0; z < S.size(); z++) { unsigned miss = 0; for (int k = 0; k < 16; k++) miss |= (S[z].part[k] & g) == 0;
        if (!miss) bits[where[g] + z / 64] |= 1ull << z % 64; } }
    return where[g]; };
  for (size_t a = 0; a < S.size(); a++) for (size_t j = 0; j < rounds.size(); j++) {
    if ((S[a].silent | hosts) & ~rounds[j].busy) continue;        // silent in 1 -> busy in 3 as well (4 birds must know after round 3)
    size_t at[16]; int k = 0;
    for (; k < S[a].parts; k++) { Set g = enlarge(S[a].part[k], rounds[j]); if (size(g) < 4) break; at[k] = g; }
    if (k < S[a].parts) continue;                                 // some news is known to fewer than 4 birds after round 3: hopeless
    for (k = 0; k < S[a].parts; k++) at[k] = ends((Set)at[k]);
    for (size_t w = a / 64; w < words; w++) {                     // the film may run backwards, so endings before a were tried already
      uint64_t x = w == a / 64 ? ~0ull << a % 64 : ~0ull;
      for (k = 0; k < S[a].parts && x; k++) x &= bits[at[k] + w];
      if (x) { const Pair& z = S[w * 64 + __builtin_ctzll(x)]; int plan[5] = {S[a].outer, S[a].inner, (int)j, z.inner, z.outer};
        if (!replay(plan)) { fprintf(stderr, "formula and replay disagree\n"); exit(2); }
        return true; }
    }
  }
  return false;
}
static void print_graph6() {
  putchar(63 + n); int k = 0, b = 0;
  for (int j = 1; j < n; j++) for (int i = 0; i < j; i++) { b = b << 1 | (adj[i] >> j & 1); if (++k % 6 == 0) { putchar(63 + b); b = 0; } }
  if (k % 6) putchar(63 + (b << (6 - k % 6)));
  putchar('\n');
}
int main(int argc, char** argv) {
  n = argc > 1 ? atoi(argv[1]) : 0;
  if (n != 13 && n != 15) { fprintf(stderr, "usage: geng -c -q -d2 ... | referee 13 (or 15)\n"); return 1; }
  ALL = (1u << n) - 1; char line[256]; long long cores = 0, tested = 0, good = 0;
  while (fgets(line, sizeof line, stdin)) {
    if (line[0] == '>') continue;
    int k = line[0] - 63, b = 0; Set core[16] = {0}; cores++;
    for (int j = 1; j < k; j++) for (int i = 0; i < j; i++, b++) if ((line[1 + b / 6] - 63) >> (5 - b % 6) & 1) { core[i] |= 1 << j; core[j] |= 1 << i; }
    vector<int> host; for (int v = 0; v < k; v++) if (size(core[v]) >= 3) host.push_back(v);
    for (int s = 0; s < 1 << host.size(); s++) if (__builtin_popcount(s) == n - k) {
      memcpy(adj, core, sizeof adj); int shy = k;
      for (size_t i = 0; i < host.size(); i++) if (s >> i & 1) { adj[host[i]] |= 1 << shy; adj[shy++] = 1 << host[i]; }
      tested++; if (works()) { good++; print_graph6(); }
    }
  }
  fprintf(stderr, "%d birds: %lld cores read, %lld networks tested, %lld work\n", n, cores, tested, good);
}
