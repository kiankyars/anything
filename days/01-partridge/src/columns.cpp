// A third search for the tube, the ribbon and the wreath, with a different idea. The method was worked out as a cross-check from the rules
// alone, before looking at the other programs here. This is a tidied version of it. No vector instructions: it runs on any computer.
//
// THE IDEA. Take one unit-wide column of the T x T sheet. The squares it crosses have sides that add up to T.
// A square of size k is crossed by k columns, so all T columns together cross 1*1 + 2*2 + ... + n*n squares.
// For n = 7 that is 140 squares for 28 columns: exactly 5 per column on average. No column can do with fewer than 4 (7+7+7+7). So
//   either (A) some column crosses exactly four squares, all of size 7,   or (B) every column crosses exactly five squares.
// In case (A) we start from such a column, in case (B) from the column of the 1x1. We try every way to stack squares on it, cut the
// sheet open there, and fill the rest from left to right. The same counting works for every n (n = 2 and 4 need no search at all).
//
//   g++ -O3 -march=native -o columns columns.cpp
//   ./columns 7 tube ; ./columns 7 ribbon ; ./columns 7 wreath       (about a minute each or less, 300 MB of memory)
//   ./columns 8 flat                       the ordinary box. It should find 18656 = 8 x 2332, but this takes long and was not run to the end
//   ./columns test 7 ribbon 3  3 3 2 1     a test on a 7 x 7 sheet with three 1x1, three 2x2, two 3x3 and one 4x4: counts the tilings
//                                          whose column 0 crosses exactly 3 squares (wreath: and one of them starts in row 0; flat: all
//                                          tilings). A naive counter must give the same number.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <vector>
using namespace std; typedef unsigned long long u64;

static int n, T, stock[12], squaresLeft;      // squares of each size still to be placed
static bool ring;                             // wreath: a column closes up into a ring
static uint8_t top[64];                       // along the cut column: how far the free part reaches (the floor is passed along)
static bool allEqual; static int spare, lost[64];  // case (B): a column loses n-k for every k-square it crosses; it may lose exactly `spare`
static u64 positions = 0;
static uint32_t weight[12], code; static vector<u64> sums;   // code: number of the current stock; sums[code]: which lengths it can add up to
struct Entry { uint8_t floor[48]; uint32_t code, start; u64 ways; };     // the whole position is stored, so mix-ups are impossible
static Entry *memory; static u64 SLOTS = 1 << 22; static uint32_t startNo = 0;

static void prepare(const int *all) {
  uint32_t m = 1; for (int k = 1; k <= n; k++) { weight[k] = m; m *= all[k] + 1; }
  sums.assign(m, 0);
  for (uint32_t c = 0; c < m; c++) { u64 r = 1; uint32_t t = c; for (int k = 1; k <= n; k++) { for (int j = t % (all[k]+1); j; j--) r |= r << k; t /= all[k]+1; } sums[c] = r; }
  memory = (Entry *)malloc(SLOTS * sizeof(Entry)); memset((void *)memory, 255, SLOTS * sizeof(Entry));
}

// In how many ways can the free part between `floor` and `top` be filled? 255 marks a finished row.
static u64 fill(const uint8_t *floor) {
  positions++; if (!squaresLeft) return 1;
  int first = 0, S = 0, at[64], wide[64], high[64], best = -1; bool level = false;
  if (ring) { while (first < T && floor[first] == floor[(first+T-1) % T]) first++; level = first == T; }
  if (!level) {
    for (int q = 0; q < T; S++) { int x = (first+q) % T, w = 1; while (q+w < T && floor[(x+w) % T] == floor[x]) w++; at[S] = x; wide[S] = w; high[S] = floor[x]; q += w; }
    for (int i = 0; i < S; i++) if (high[i] != 255) {                      // look at every valley; choose the narrowest
      int l = i ? high[i-1] : ring ? high[S-1] : 255, r = i+1 < S ? high[i+1] : ring ? high[0] : 255, w = wide[i];
      if (l < high[i] || r < high[i]) continue;
      if (!(sums[code] >> w & 1)) return 0;                                 // its bottom cannot be covered exactly
      if (w < n) { int need = 0, have = 0, deep = min(l, r) - high[i];      // it is too deep for the squares that are narrow enough
        for (int j = 0; j < w; j++) need += min(deep, top[(at[i]+j) % T] - high[i]);
        for (int k = 1; k <= w; k++) have += k*k*stock[k];
        if (have < need) return 0; }
      if (best < 0 || w < wide[best]) best = i; } }
  Entry *e = 0;
  if (!allEqual && squaresLeft > 5) {
    u64 h = code * 0x9E3779B97F4A7C15ull ^ (u64)startNo << 32; for (int i = 0; i < 6; i++) { u64 p; memcpy(&p, floor+8*i, 8); h = (h ^ p) * 0xff51afd7ed558ccdull; h ^= h >> 32; }
    e = memory + h % SLOTS; if (e->code == code && e->start == startNo && !memcmp(e->floor, floor, 48)) return e->ways; }
  u64 ways = 0; int x0 = level ? 0 : at[best], w = level ? n : min(n, wide[best]), y = floor[x0];
  for (int k = 1; k <= w; k++) if (stock[k]) for (int off = 0; off < (level ? k : 1); off++) {   // level ring: the square may start anywhere
    int x = (x0 - off + T) % T; bool ok = true;
    for (int j = 0; j < k; j++) if (top[(x+j) % T] < y+k) ok = false;
    if (ok && allEqual) for (int c = y; c < y+k; c++) if (lost[c % T] + n-k > spare) ok = false;
    if (!ok) continue;
    if (allEqual) for (int c = y; c < y+k; c++) lost[c % T] += n-k;
    uint8_t f[64]; memcpy(f, floor, 64); for (int j = 0; j < k; j++) { int q = (x+j) % T; f[q] = top[q] == y+k ? 255 : y+k; }
    stock[k]--; squaresLeft--; code -= weight[k]; ways += fill(f); stock[k]++; squaresLeft++; code += weight[k];
    if (allEqual) for (int c = y; c < y+k; c++) lost[c % T] -= n-k; }
  if (e) { memcpy(e->floor, floor, 48); e->code = code; e->start = startNo; e->ways = ways; }
  return ways;
}

struct Stack { vector<int> size, back; };     // squares on the cut column from bottom to top; `back`: how far each reaches to the left of it
static u64 run(const Stack &s, char surface, const int *all) {
  uint8_t floor[64]; memset(floor, 255, 64); memset(top, 0, 64); memset(lost, 0, sizeof lost); memcpy(stock, all, sizeof stock); startNo++;
  int p = 0; for (size_t i = 0; i < s.size.size(); i++) { int k = s.size[i], b = s.back[i]; if (--stock[k] < 0) return 0;
    for (int j = 0; j < k; j++, p++) { floor[p] = k-b; top[surface == 'r' ? T-1-p : p] = T-b; }                  // the ribbon comes back upside down
    for (int c = -b; c < k-b; c++) lost[(c+T) % T] += n-k; }
  if (allEqual) for (int c = 0; c < T; c++) if (lost[c] > spare) return 0;
  squaresLeft = code = 0; for (int k = 1; k <= n; k++) { squaresLeft += stock[k]; code += stock[k]*weight[k]; }
  for (int q = 0; q < T; q++) { if (floor[q] > top[q]) return 0; if (floor[q] == top[q]) floor[q] = 255; }
  ring = surface == 'w'; int hi = *max_element(top, top+T);                    // a notch in the ceiling must be covered exactly, too
  for (int q = 0; q < T; q++) if (top[q] == hi && !(q ? top[q-1] == hi : ring && top[T-1] == hi)) { int w = 0; while (w < T && (ring || q+w < T) && top[(q+w) % T] == hi) w++; if (!(sums[code] >> w & 1)) return 0; }
  return fill(floor);
}
static void stacks(int c, int rest, int *all, Stack &s, vector<Stack> &out) {   // all stacks of c squares with total height T
  if (!c) { if (!rest) out.push_back(s); return; }
  for (int k = 1; k <= min(n, rest); k++) if (all[k]) for (int b = 0; b < k; b++) { all[k]--; s.size.push_back(k); s.back.push_back(b); stacks(c-1, rest-k, all, s, out); all[k]++; s.size.pop_back(); s.back.pop_back(); }
}
static vector<int> smallestImage(const Stack &s, char surface) {               // turned upside down, seen from behind, and (wreath) turned along the ring
  int c = s.size.size(); vector<int> best;
  for (int behind = 0; behind < 2; behind++) { vector<int> b(c); for (int i = 0; i < c; i++) b[i] = behind ? s.size[i]-1-s.back[i] : s.back[i]; int lo = *min_element(b.begin(), b.end());
    for (int flip = 0; flip < 2; flip++) for (int t = 0; t < (surface == 'w' ? c : 1); t++) { vector<int> v; for (int i = 0; i < c; i++) { int j = ((flip ? c-1-i : i) + t) % c; v.push_back(s.size[j]); v.push_back(b[j]-lo); } if (best.empty() || v < best) best = v; } }
  return best;
}
int main(int argc, char **argv) {
  if (argc < 3) { puts("columns n flat|tube|ribbon|wreath     or     columns test T flat|tube|ribbon|wreath c  how-many-1x1 how-many-2x2 ..."); return 1; }
  int all[12] = {0}; Stack s; vector<Stack> list;
  auto box = [&] { uint8_t floor[64]; memset(floor, 255, 64); memset(floor, 0, T); memset(top, T, 64); memcpy(stock, all, sizeof stock); allEqual = ring = false;   // the ordinary box, filled from the bottom
    squaresLeft = 0; code = 0; for (int k = 1; k <= n; k++) { squaresLeft += all[k]; code += all[k]*weight[k]; } return fill(floor); };
  if (string(argv[1]) == "test") { SLOTS = 1 << 10; T = atoi(argv[2]); n = argc-5; for (int k = 1; k <= n; k++) all[k] = atoi(argv[4+k]); prepare(all); if (argv[3][0] == 'f') { printf("%llu\n", (u64)box()); return 0; }
    allEqual = getenv("EQUAL"); int c = atoi(argv[4]); spare = c*n-T;
    stacks(c, T, all, s, list); u64 t = 0; for (auto &q : list) t += run(q, argv[3][0], all); printf("%llu\n", t); return 0; }
  n = atoi(argv[1]); T = n*(n+1)/2; char surface = argv[2][0]; int total = 0; for (int k = 1; k <= n; k++) { all[k] = k; total += k*k; } prepare(all);
  printf("n = %d, %s: %d columns cross %d squares altogether, and no column crosses fewer than %d\n", n, argv[2], T, total, (T+n-1)/n);
  if (surface == 'f') { u64 r = box(); printf("n = %d, flat: %llu solutions, %llu positions\n", n, r, positions); return 0; }
  u64 found = 0;
  for (int c = (T+n-1)/n; c*T <= total; c++) {                                  // some column crosses c squares; keep the first column of its kind (a square starts there)
    allEqual = c*T == total; spare = c*n-T; list.clear(); stacks(c, T, all, s, list); set<vector<int>> seen; u64 before = positions, ways = 0;
    for (auto &q : list) { if (*min_element(q.back.begin(), q.back.end())) continue; if (allEqual && !count(q.size.begin(), q.size.end(), 1)) continue; if (seen.insert(smallestImage(q, surface)).second) ways += run(q, surface, all); }
    printf("  %s %d squares: %zu starting columns, %llu positions, %llu solutions\n", allEqual ? "every column crosses" : "some column crosses", c, seen.size(), positions-before, ways); fflush(stdout); found += ways; }
  printf("n = %d, %s: %llu solutions, %llu positions\n", n, argv[2], found, positions); return 0;
}
