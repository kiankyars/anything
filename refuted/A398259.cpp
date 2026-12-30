// A398259: a(1)=0; for n>=2, let s = digit sum of a(n-1); if s=a(m) for some m < n-1, let m be the greatest
// such index and set a(n)=n-1-m; otherwise set a(n) = 0.
// Conjecture (Bence Bernath, Jul 24 2026, verbatim): "Among the first 10^6 terms there are 26 zeros, see A398307.
// No further zero was found through n=10^6. It is conjectured that these are all the zeros."
// (A398307: "There are no further terms between 541 and 10^6. It is conjectured this list is complete.")
//
// Result: DISPROVED. a(700000441) = 699999999 has digit sum 78, and 78 is not a term before that, so
// a(700000442) = 0 is a 27th zero.  This program recomputes the sequence from the definition; it needs to
// remember only the last position of the values 0..199, because a digit sum of a number below 10^10 is <= 90.
// Compile: g++ -O2 A398259.cpp ; run time about 10-40 seconds.
#include <cstdio>
#include <cstdint>
int main() {
    static const int known[26] = {1,2,4,6,11,13,18,21,25,33,46,170,187,196,288,320,334,424,433,437,455,505,514,523,530,541};
    static const int data[79] = {0,0,1,0,2,0,2,2,1,6,0,5,0,2,6,5,4,0,5,3,0,3,2,9,0,4,9,3,6,14,11,8,0,8,2,12,8,3,10,30,2,6,13,17,
        7,0,13,21,10,40,24,9,25,8,17,1,47,26,4,33,18,9,10,7,19,2,25,3,30,1,14,52,8,19,11,9,14,58,31};
    uint32_t lastpos[200] = {0};          // lastpos[v] = greatest index m with a(m) = v among the indices < n-1; 0 = none
    uint32_t a = 0;                       // a(n-1)
    int zeros = 1;                        // a(1) = 0
    for (uint32_t n = 2; n <= 700000442u; ++n) {
        uint32_t x = a, s = 0;
        do { uint32_t q = x / 10; s += x - 10 * q; x = q; } while (x);
        uint32_t m = lastpos[s];
        uint32_t next = m ? (n - 1) - m : 0;
        if (n <= 79 && (int)next != data[n - 1]) { printf("data mismatch at n=%u\n", n); return 1; }
        if (next == 0) {
            ++zeros;
            if (zeros <= 26) { if ((int)n != known[zeros - 1]) { printf("zero list mismatch at n=%u\n", n); return 1; } }
            else { printf("a(%u) = %u has digit sum %u, which is not an earlier term; a(%u) = 0 is zero number %d\n", n - 1, a, s, n, zeros);
                   return 0; }
        }
        if (a < 200) lastpos[a] = n - 1;
        a = next;
    }
    printf("no further zero found\n");
    return 1;
}
