// trialdiv.cpp - second, independent check that no prime up to B divides the probable-prime part of 2^3510-1.
// Input lines: label e B hex   (hex = a number all of whose prime factors q have order of 2 equal to e)
// Such q satisfy q = 1 (mod e) (mod 2e if e is odd), and q = +-1 (mod 8) exactly when (q-1)/e is even.
// The candidates q are sieved by the primes below 16384, then the remainder of the big number mod q is computed
// directly (24-bit chunks, double-precision reciprocal, one correction).  Every 1024th remainder is re-done
// exactly with 128-bit arithmetic as a self-test.  Prints every candidate q that divides the number.
#include <bits/stdc++.h>
typedef unsigned long long u64; typedef long long i64; typedef unsigned __int128 u128;
int main(int argc, char** argv) {
  std::vector<int> sp; for (int p = 3; p < 16384; p++) { bool pr = true; for (int d = 2; d * d <= p; d++) if (p % d == 0) pr = false; if (pr) sp.push_back(p); }
  FILE* f = fopen(argv[1], "r"); static char label[64], hex[8192]; u64 e, B;
  while (fscanf(f, "%63s %llu %llu %8191s", label, &e, &B, hex) == 4) {
    u64 step = (e % 2) ? 2 * e : e;
    std::string h(hex); h = std::string((6 - h.size() % 6) % 6, '0') + h;
    std::vector<u64> ch; for (size_t i = 0; i < h.size(); i += 6) ch.push_back(strtoull(h.substr(i, 6).c_str(), 0, 16));
    std::string h16(hex); h16 = std::string((16 - h16.size() % 16) % 16, '0') + h16;
    std::vector<u64> lb; for (size_t i = 0; i < h16.size(); i += 16) lb.push_back(strtoull(h16.substr(i, 16).c_str(), 0, 16));
    auto exact = [&](u64 q) { u128 r = 0; for (u64 x : lb) r = ((r << 64) | x) % q; return (u64)r; };
    const u64 K = 1 << 20; std::vector<char> bad(K);
    u64 tested = 0, found = 0, selft = 0, kmax = (B - 1) / step;
    for (u64 k0 = 1; k0 <= kmax; k0 += K) {                 // q = 1 + k*step, k = k0 .. k0+K-1
      std::fill(bad.begin(), bad.end(), 0);
      for (int p : sp) {                                    // mark k with p | q (q itself may equal p: keep it)
        if (step % p == 0) continue;
        u64 s = step % p, q0 = (1 + (k0 % p) * s) % p;      // q(k0) mod p
        u64 inv = 1, b = s, x = p - 2; while (x) { if (x & 1) inv = inv * b % p; b = b * b % p; x >>= 1; }  // s^(p-2)
        u64 j = (p - q0) % p * inv % p;                      // first offset j with q(k0+j) = 0 mod p
        for (; j < K; j += p) if (1 + (k0 + j) * step != (u64)p) bad[j] = 1;
      }
      for (u64 j = 0; j < K && k0 + j <= kmax; j++) {
        if (bad[j]) continue;
        u64 k = k0 + j, q = 1 + k * step, m8 = q & 7;
        bool qr = (m8 == 1 || m8 == 7), even = ((q - 1) / e) % 2 == 0;
        if (qr != even) continue;
        tested++;
        u64 r;
        if (q < (1ULL << 20)) r = exact(q);
        else {
          double inv = 1.0 / (double)q; i64 rr = 0;
          for (u64 c : ch) {
            u64 x = ((u64)rr << 24) | c;
            u64 t = (u64)(i64)((double)(i64)x * inv);
            rr = (i64)(x - t * q);
            if (rr < 0) rr += (i64)q; else if (rr >= (i64)q) rr -= (i64)q;
          }
          r = (u64)rr;
          if ((tested & 1023) == 0) { selft++; if (exact(q) != r) { fprintf(stderr, "SELFTEST FAIL q=%llu\n", q); return 2; } }
        }
        if (r == 0) { printf("%s %llu\n", label, q); found++; }
      }
    }
    fprintf(stderr, "%s: e=%llu, %llu candidates q <= %llu tried, %llu divide, %llu exact self-tests passed\n", label, e, tested, B, found, selft);
    fflush(stdout);
  }
  return 0;
}
