# Writes supp.txt: specs (same format as the slice file) with the published "Empirical" formula lines that prep.py misread or dropped:
#  (1) "Empirical for n mod m = r: a(n) = P_r(n) [for n>s]" for r=0..m-1: one claim, b(n)=P_{n mod m}(n) satisfies (E^m-1)^(deg+1); recurrence + initial values.
#  (2) "a(n) = c*2^(n+s) + polynomial": characteristic polynomial (E-2)(E-1)^(deg+1); recurrence + initial values.
import re,sys
from fractions import Fraction
from math import comb
S='/workdir'
ids=[l.split('\t')[0] for l in open(S+'/tm/slices/nondecreasing_2.names')]
spec={l.split('|')[0]:l.rstrip('\n').split('|') for l in open(S+'/tm/slices/nondecreasing_2.txt')}
def poly(t):
    t=t.replace(' ',''); out={}; pos=0
    rx=re.compile(r'([+-]?)(?:\(?(\d+)(?:/(\d+))?\)?)?\*?(n(?:\^(\d+))?)?')
    while pos<len(t):
        m=rx.match(t,pos); assert m and m.end()>pos and (m.group(2) or m.group(4)) and (pos==0 or m.group(1)),(t,pos)
        c=Fraction(int(m.group(2) or 1),int(m.group(3) or 1)); e=0 if not m.group(4) else int(m.group(5) or 1)
        out[e]=out.get(e,0)+(-c if m.group(1)=='-' else c); pos=m.end()
    return out
def ev(p,n): return sum(c*n**e for e,c in p.items())
def polymul(a,b):
    r=[0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        for j,y in enumerate(b): r[i+j]+=x*y
    return r
def claim(ch,N0,f): # ch: characteristic polynomial, highest power first, monic
    r=len(ch)-1; vals=[f(n) for n in range(N0,N0+r)]; assert all(Fraction(v).denominator==1 for v in vals),'nonint'
    return f"{N0+r}:"+','.join(str(-c) for c in ch[1:])+'@'+','.join(f'{N0+i}={int(v)}' for i,v in enumerate(vals))
out=open('supp.txt','w'); log=open('supp.log','w')
for a in ids:
    F=[l[11:].rstrip('\n') for l in open(f'{S}/oeis/seq/{a[:4]}/{a}.seq') if l.startswith('%F') or l.startswith('%C')]
    off=int(spec[a][1]); cl=[]; mods={}
    for l in F:
        m=re.match(r'\s*Empirical\s+for n mod (\d+) = (\d+): a\(n\) = (.*?)(?:\s*for\s+n\s*>\s*(\d+))?\.?\s*$',l)
        if m: mods[int(m[2])]=(int(m[1]),poly(m[3]),int(m[4])+1 if m[4] else off); continue
        for part in l.split(';'):
            m=re.search(r'a\(n\) = (\d+\*)?2\^\(n([+-]\d+)?\)((?: ?[+-] ?[^=]*)?)$',part.strip().rstrip('.'))
            if m and 'mpirical' in l:
                c=int((m[1] or '1*')[:-1]); s=int(m[2] or 0); p=poly(m[3]) if m[3].strip() else {}; d=max(p) if p else -1
                ch=[1,-2]
                for _ in range(d+1): ch=polymul(ch,[1,-1])
                try: cl.append(claim(ch,off,lambda n:Fraction(c)*Fraction(2)**(n+s)+ev(p,n))); log.write(f'{a} EXP {part}\n')
                except AssertionError as e: log.write(f'{a} FAILED {e} {part}\n')
    if mods:
        M=next(iter(mods.values()))[0]; assert len(mods)==M,(a,mods.keys()); d=max(max(q[1]) for q in mods.values()); N0=max(q[2] for q in mods.values()); ch=[1]
        T=spec[a][2].split(','); bad=[n for n in range(N0,off+len(T)) if ev(mods[n%M][1],n)!=int(T[n-off])]
        if bad: log.write(f'{a} RANGE published from n={N0}, differs from the data at n='+' '.join(f'{n}: a={T[n-off]} formula={ev(mods[n%M][1],n)}' for n in bad[:12])+'\n'); N0=max(bad)+1 if len(bad)<len(T)//2 else N0
        for _ in range(d+1): ch=polymul(ch,[1]+[0]*(M-1)+[-1])
        try: cl.append(claim(ch,N0,lambda n:ev(mods[n%M][1],n))); log.write(f'{a} MOD {M} degree {d} from {N0}\n')
        except AssertionError as e: log.write(f'{a} FAILED {e} mod {M}\n')
    base=[c for c in spec[a][3].split(';')]
    if a in('A250726','A250727','A250728'): base=base[:1]  # claims 1 and 2 there are the two parity lines, read by prep.py as valid for all n
    if cl: out.write('|'.join([a,spec[a][1],spec[a][2],';'.join(base+cl)])+'\n')
    elif a in('A278320','A278628','A252827','A252927','A252928','A252975','A253010'): out.write('|'.join(spec[a])+'\n')
