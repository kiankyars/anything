// Separate count of legal draws for n couples, written from the rules alone: no formula, nothing is subtracted.
//     g++ -O3 -o /tmp/couples src/couples.cpp && /tmp/couples 1 10        (10 couples: a few seconds, 11: about a minute)
//
// Step 1: list every table M with M[a][b] = number of gifts from couple a to couple b.  Rows and columns add up to 2 and the
//         diagonal is 0 (nobody draws themselves or their partner).  Couples nobody has mentioned yet are interchangeable, so
//         only the first of them is tried and the result is multiplied by how many there are.
// Step 2: count the draws behind one table.  There are 4^n / 2^(number of 2s) of them.  Without swaps remain:
//         * M[a][b] = 2 and M[b][a] = 2 : half (the two arrows back must cross);
//         * M[a][b] = 2 and M[b][a] = 1 : half;
//         * M[a][b] = M[b][a] = 1 ("link"): a swap happens exactly if in a and in b the giver along the link is also the receiver
//           along it ("aligned").  In a couple with two links both are aligned or both are not.  So every linked couple carries one
//           fair coin, and "no swap" means: no two linked couples are both aligned.  In a path of k couples that leaves
//           Fibonacci(k+2) of 2^k coin patterns, in a closed ring of k >= 3 couples Lucas(k) of 2^k.
// Step 3: the mirror rule forbids exactly the 2s.
#include <cstdio>
#include <cstdlib>
typedef unsigned __int128 big;
static int n, M[16][16], room[16];                 // room[b] = gifts couple b can still receive
static big rules12, rules123;
static unsigned long long fib[40], lucas[40];

static void one_table(big times) {
  int bits = 2 * n, nb[16][2], deg[16] = {0};
  bool two = false, seen[16] = {false};
  unsigned long long w = 1;
  for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
    if (M[a][b] == 2) { two = true; bits--; if (M[b][a] == 1 || (M[b][a] == 2 && a < b)) bits--; }
    else if (M[a][b] == 1 && M[b][a] == 1) nb[a][deg[a]++] = b;
  }
  for (int a = 0; a < n; a++) if (deg[a] == 1 && !seen[a]) {            // paths, from one end to the other
    int k = 0, last = -1, c = a;
    while (c >= 0) { seen[c] = true; k++; int next = -1; for (int i = 0; i < deg[c]; i++) if (nb[c][i] != last) next = nb[c][i]; last = c; c = next; }
    w *= fib[k + 2]; bits -= k;
  }
  for (int a = 0; a < n; a++) if (deg[a] == 2 && !seen[a]) {            // closed rings
    int k = 1, last = a, c = nb[a][0]; seen[a] = true;
    while (c != a) { seen[c] = true; k++; int next = nb[c][0] == last ? nb[c][1] : nb[c][0]; last = c; c = next; }
    w *= lucas[k]; bits -= k;
  }
  big x = times * w * ((big)1 << bits);
  rules12 += x; if (!two) rules123 += x;
}

static void put(int a, int b, int g) { M[a][b] += g; room[b] -= g; }
static void row(int a, int known, big times) {     // rows 0..a-1 are filled; couples 0..known-1 have been mentioned
  if (a == n) { one_table(times); return; }
  if (a >= known) known = a + 1;
  int fresh = n - known;
  for (int b = 0; b < known; b++) if (b != a && room[b] > 0) {
    if (room[b] == 2) { put(a, b, 2); row(a + 1, known, times); put(a, b, -2); }
    put(a, b, 1);
    for (int c = b + 1; c < known; c++) if (c != a && room[c] > 0) { put(a, c, 1); row(a + 1, known, times); put(a, c, -1); }
    if (fresh) { put(a, known, 1); row(a + 1, known + 1, times * fresh); put(a, known, -1); }
    put(a, b, -1);
  }
  if (fresh) { put(a, known, 2); row(a + 1, known + 1, times * fresh); put(a, known, -2); }
  if (fresh > 1) { put(a, known, 1); put(a, known + 1, 1); row(a + 1, known + 2, times * (fresh * (fresh - 1) / 2)); put(a, known, -1); put(a, known + 1, -1); }
}

static void print(big x) { if (x > 9) print(x / 10); putchar('0' + (int)(x % 10)); }
int main(int argc, char **argv) {
  int from = argc > 1 ? atoi(argv[1]) : 1, to = argc > 2 ? atoi(argv[2]) : 9;
  fib[1] = fib[2] = 1; lucas[1] = 1; lucas[2] = 3;
  for (int i = 3; i < 40; i++) { fib[i] = fib[i - 1] + fib[i - 2]; lucas[i] = lucas[i - 1] + lucas[i - 2]; }
  for (n = from; n <= to && n < 14; n++) {
    for (int b = 0; b < 16; b++) room[b] = 2;
    rules12 = rules123 = 0;
    row(0, 0, 1);
    printf("%d couples: rules 1+2: ", n); print(rules12); printf("   with the mirror rule: "); print(rules123); putchar('\n'); fflush(stdout);
  }
}
