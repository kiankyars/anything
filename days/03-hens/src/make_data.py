# Builds data.json from: the factorisations of 2^1092-1 and 2^3510-1 (factordb, verified here),
# the Pocklington certificates (pocklington.py), and the list of Poulet numbers below 10^12
# (OEIS b001567.txt = R. Pinch's list; reproduced exactly up to 10^11 by pspgen.cpp).
# usage: python3 make_data.py f1092.json f3510.json pocklington_1092.json psp1e12.txt out.json
import json, math, sys, sympy
from collections import defaultdict
f1092,f3510,fpock,fpsp,fout=sys.argv[1:6]
def fac(fn,n):
    F=[(int(p),e) for p,e in json.load(open(fn))['factors']]
    assert math.prod(p**e for p,e in F)==2**n-1
    return F
F1=fac(f1092,1092); F2=fac(f3510,3510)
def order(q,M):
    l=M
    for r in sympy.primefactors(M):
        while l%r==0 and pow(2,l//r,q)==1: l//=r
    return l
Q1=[p for p,e in F1 if p!=1093]; L1={q:order(q,1092) for q in Q1}
A1=sorted(q for q in Q1 if 364%q)          # 7 and 13 can never divide w
Q2=[p for p,e in F2 if p!=3511]; L2={q:order(q,3510) for q in Q2}
A2=sorted(q for q in Q2 if 1755%q)         # 3 can never divide w
def dp(A,L,M,base):
    st=defaultdict(int); st[(1,1,0)]=1
    for q in A:
        nd=defaultdict(int)
        for (r,l,s),c in st.items():
            nd[(r,l,s)]+=c; nd[(r*q%M,math.lcm(l,L[q]),s+1)]+=c
        st=nd
    byk=defaultdict(int)
    for (r,l,s),c in st.items():
        m=math.lcm(base,l)
        if s>=2 and r%m==1%m: byk[s]+=c
    return dict(sorted(byk.items()))
byk1=dp(A1,L1,1092,364); tot1=sum(byk1.values())
byk2=dp(A2,L2,3510,1755); tot2=sum(byk2.values())
print("ratio 1093 total",tot1,"ratio 3511 total (conditional)",tot2)
a=[int(x) for x in open(fpsp)]
def psp(n): return n>3 and n%2==1 and pow(2,n-1,n)==1 and not sympy.isprime(n)
W1=[w for w in a if w%1093 and psp(1093*w) and psp(1093*1093*w)]
W2=[w for w in a if w%3511 and psp(3511*w) and psp(3511*3511*w)]
# largest ratio-1093 trio: all allowed primes except 3, 5, 547
rem=[3,5,547]; wbig=math.prod(q for q in A1 if q not in rem)
assert wbig%math.lcm(364,*[L1[q] for q in A1 if q not in rem])==1
# consecutive triples
g=[a[i+1]-a[i] for i in range(len(a)-1)]
bal=[i for i in range(len(g)-1) if g[i]==g[i+1]]
near=sorted((abs(g[i+1]-g[i]),a[i],a[i+1],a[i+2]) for i in range(len(g)-1))[:8]
decades=[sum(1 for x in a if x<10**k) for k in range(3,13)]
big2=[str(q) for q in A2 if q>=3317044064679887385961981]
D={
 "title":"Three French hens: Poulet numbers in progression",
 "poulet_count_below_10^k":{"k":list(range(3,13)),"count":decades},
 "geometric":{
   "ratio1093":{"total":tot1,"by_number_of_prime_factors_of_w":{str(k):v for k,v in byk1.items()},
     "factorisation_2^1092-1":[[str(p),e] for p,e in F1],
     "allowed_primes":[str(q) for q in A1],"orders":{str(q):L1[q] for q in A1},
     "excluded_never_possible":[7,13],
     "smallest":[3277,3277*1093,3277*1093**2],
     "w_up_to_1e12":W1,
     "largest_w":str(wbig),"largest_w_omits":rem,"largest_w_digits":len(str(wbig)),"largest_c_digits":len(str(wbig*1093**2))},
   "ratio3511":{"total_conditional":tot2,"condition":"the %d factors of 2^3510-1 above 3.3e24 are prime (they are strong probable primes; not proven here)"%len(big2),
     "unproven_probable_primes":big2,
     "factorisation_2^3510-1":[[str(p),e] for p,e in F2],
     "allowed_primes":[str(q) for q in A2],"orders":{str(q):L2[q] for q in A2},
     "w_up_to_1e12":W2,"smallest":[W2[0],W2[0]*3511,W2[0]*3511**2]},
   "below_1e18":{"ratio1093":sum(1 for w in W1 if 1093**2*w<10**18),"ratio3511":sum(1 for w in W2 if 3511**2*w<10**18)},
   "pocklington_certificates":json.load(open(fpock))
 },
 "consecutive":{"checked_below":10**12,"poulet_numbers":len(a),"balanced_triples":len(bal),
   "closest_calls":[{"mismatch":m,"triple":[x,y,z],"gaps":[y-x,z-y]} for m,x,y,z in near]},
 "arithmetic_min_last_term":[
   {"k":3,"first":561,"diff":1904,"known":"Rotkiewicz (2000 survey)"},
   {"k":4,"first":1729,"diff":62244,"known":"Rotkiewicz (2000 survey)"},
   {"k":5,"first":172081,"diff":113460,"known":"Rotkiewicz (2000 survey)"},
   {"k":6,"first":958669921,"diff":4790023200,"known":"not found in OEIS or literature checked"},
   {"k":7,"first":16982128801,"diff":84851719200,"known":"not found in OEIS or literature checked"}],
 "first_8_term_progression":"last term > 10^12 (none found below)"
}
D["geometric"]["below_1e18"]["total"]=D["geometric"]["below_1e18"]["ratio1093"]+D["geometric"]["below_1e18"]["ratio3511"]
json.dump(D,open(fout,'w'),separators=(',',':'))
print("below 1e18:",D["geometric"]["below_1e18"], "balanced:",len(bal), "near:",near[:3])
