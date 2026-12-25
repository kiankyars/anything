// trialdiv.cpp - second, independent check that no prime up to B is missing from the factorisation of 2^3510-1.
// For a big number Phi (given in hex) it tries EVERY q = 1 + k*step <= B (prime or not) and prints each q | Phi.
// Every prime factor q of Phi_d(2) with q not dividing d has order d, so q = 1 (mod step), step = d or 2d.
// Remainders use a double-precision reciprocal (exact after one correction); every 1024th q is re-done
// exactly with 128-bit arithmetic as a self-test.            usage: trialdiv INPUT   (lines: label step B hex)
#include <bits/stdc++.h>
typedef unsigned long long u64; typedef long long i64; typedef unsigned __int128 u128;
int main(int argc, char** argv) {
  FILE* f = fopen(argv[1], "r"); static char label[64], hex[8192]; u64 step, B;
  while (fscanf(f, "%63s %llu %llu %8191s", label, &step, &B, hex) == 4) {
    std::string h(hex); h = std::string((6 - h.size() % 6) % 6, '0') + h;          // 24-bit chunks, top first
    std::vector<u64> ch; for (size_t i = 0; i < h.size(); i += 6) ch.push_back(strtoull(h.substr(i, 6).c_str(), 0, 16));
    std::string h16(hex); h16 = std::string((16 - h16.size() % 16) % 16, '0') + h16; // 64-bit limbs for the self-test
    std::vector<u64> lb; for (size_t i = 0; i < h16.size(); i += 16) lb.push_back(strtoull(h16.substr(i, 16).c_str(), 0, 16));
    auto exact = [&](u64 q) { u128 r = 0; for (u64 x : lb) r = ((r << 64) | x) % q; return (u64)r; };
    u64 tested = 0, found = 0, selftests = 0; const int W = 8;
    u64 q = 1 + step;
    for (; q <= B && q < (1ULL << 20); q += step) { tested++; if (exact(q) == 0) { printf("%s %llu\n", label, q); found++; } }
    for (; q <= B; q += W * step) {
      u64 qq[W]; double inv[W]; i64 r[W];
      for (int j = 0; j < W; j++) { qq[j] = q + j * step; inv[j] = 1.0 / (double)qq[j]; r[j] = 0; }
      for (u64 c : ch)
        for (int j = 0; j < W; j++) {
          u64 x = ((u64)r[j] << 24) | c;                       // < 2^62 because r < q < 2^38
          u64 e = (u64)(i64)((double)(i64)x * inv[j]);          // floor(x/q) - 1, floor(x/q) or floor(x/q) + 1
          i64 rr = (i64)(x - e * qq[j]);
          if (rr < 0) rr += (i64)qq[j]; else if (rr >= (i64)qq[j]) rr -= (i64)qq[j];
          r[j] = rr;
        }
      for (int j = 0; j < W; j++) {
        if (qq[j] > B) continue;
        tested++;
        if ((tested & 1023) == 0) { selftests++; if (exact(qq[j]) != (u64)r[j]) { fprintf(stderr, "SELFTEST FAIL q=%llu\n", qq[j]); return 2; } }
        if (r[j] == 0) { printf("%s %llu\n", label, qq[j]); found++; }
      }
    }
    fprintf(stderr, "%s: step %llu, tried %llu values of q up to %llu, %llu divide, %llu exact self-tests passed\n", label, step, tested, B, found, selftests);
    fflush(stdout);
  }
  return 0;
}
