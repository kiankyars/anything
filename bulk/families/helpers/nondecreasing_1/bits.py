# trivial bound a(n) <= (q+1)^(k n) for the initial values beyond the DATA section that report2 compares modulo six 61-bit primes (product > 2^365)
import re,math
nm=dict(l.rstrip('\n').split('\t') for l in open('../../slices/nondecreasing_1.names'))
for l in open('../../slices/nondecreasing_1.txt'):
    p=l.rstrip('\n').split('|'); off=int(p[1]); last=off+len(p[2].split(','))-1; mx=0
    for q in p[3].split(';'):
        if '@' in q: mx=max([mx]+[int(t.split('=')[0]) for t in q.split('@')[1].split(',')])
    if mx>last:
        n=nm[p[0]]; k=int(re.search(r'(\d+) ?X ?n|n ?X ?(\d+)|\) ?X ?(\d+)',n).group(1) or re.search(r'n ?X ?(\d+)|\) ?X ?(\d+)',n).group(1)); q=re.search(r'0\.\.(\d+)',n)
        print(p[0],'initial values up to n =',mx,'data to',last,'k',k,'bits', round(k*mx*math.log2(int(q[1])+1)) if q else 'steps '+n[40:120])
