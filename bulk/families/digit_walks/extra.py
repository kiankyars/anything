import json,re,itertools
from fractions import Fraction as Fr
from math import comb,factorial
OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/digit_walks.jsonl'
rows=[json.loads(l) for l in open('extra_raw.jsonl')]
# also neighbours with the same name pattern
def terms(t): return [int(x) for x in ''.join(t.get('S',[])+t.get('T',[])+t.get('U',[])).split(',') if x.strip()]
def emp(p,q,r):
    s=p+q+r-1; v=Fr(1)
    for i in range(r): v*=Fr(comb(s,p+i)*factorial(i),(s-i)**(r-i-1))
    return v
def mac(p,q,r):
    v=Fr(1)
    for i in range(r): v*=Fr(factorial(p+q+i)*factorial(i),factorial(p+i)*factorial(q+i))
    return v
# identity emp = mac = symmetric, small boxes; and mac = count from the definition (columns transfer)
for p,q,r in itertools.product(range(0,7),range(0,7),range(0,7)):
    assert emp(p,q,r)==mac(p,q,r)==mac(q,r,p)==mac(r,q,p) if p+q+r>=1 else True
def brute(a,b,n): # a x b matrices, entries 0..n, rows and columns nondecreasing
    cols=[c for c in itertools.combinations_with_replacement(range(n+1),a)]
    v={c:1 for c in cols}
    for _ in range(b-1): v={c:sum(v[e] for e in cols if all(x<=y for x,y in zip(e,c))) for c in cols}
    return sum(v.values())
for a,b,n in itertools.product(range(1,5),range(1,5),range(0,4)): assert brute(a,b,n)==mac(a,b,n),(a,b,n)
NM=130
# partitions of n with exactly t parts
q=[[0]*(NM+1) for _ in range(NM+1)]; q[0][0]=1
for n in range(1,NM+1):
    for t in range(1,n+1): q[n][t]=q[n-1][t-1]+(q[n-t][t] if n-t>=0 else 0)
pp=[sum(q[n]) for n in range(NM+1)]
two=[sum(pp[i]*pp[j-i] for i in range(j+1)) for j in range(NM+1)]
res=[]; bad=[]
for a,t in rows:
    S=terms(t); o=int(t['O'][0].split(',')[0]); name=t['N'][0]
    L=[l for l in t.get('C',[])+t.get('F',[]) if 'mpirical' in l and ('set p,q,r' in l or 'cumulative' in l)]; assert len(L)==1,(a,L)
    alltext=' '.join(sum((t.get(k,[]) for k in 'CFHDe'),[])+t.get('E',[]))
    flag=bool(re.search(r'\b(proof|proved|proven|MacMahon)\b',alltext,re.I))
    if flag: print('mentions proof/MacMahon:',a,[l[:200] for k in 'CFHDE' for l in t.get(k,[]) if re.search(r'\b(proof|proved|proven|MacMahon)\b',l,re.I)][:3])
    m=re.match(r'Number of (\d+) X (\d+) matrices with elements in 0\.\.n with each row and each column in nondecreasing order',name)
    if m:
        A,B=int(m.group(1)),int(m.group(2))
        mm=re.search(r'set p,q,r to n,(\d+),(\d+) \(in any order\)',L[0]); assert {int(mm.group(1)),int(mm.group(2))}=={A,B} and o==0,(a,)
        ok=[mac(A,B,o+i)==x for i,x in enumerate(S)]
        chk=all(emp(*w)==S[n] for n in range(min(len(S),12)) for w in itertools.permutations((n,A,B)))
        res.append(dict(id=a,family='digit_walks',status='PROVED' if all(ok) and chk else 'OPEN',claim=L[0],basis='NAME (these matrices are the plane partitions in an A x B x n box)',
          method='formula reduced to MacMahon box formula prod_{i<r} (p+q+i)! i!/((p+i)!(q+i)!) by an explicit product identity, valid for all p,q,r>=0 (p+q+r>=1), in every order',
          terms_checked=len(S),terms_matched=sum(ok),note='General theorem in METHOD.md, part 3. Uses the classical theorem of MacMahon (Stanley, EC2, section 7.21). The power (s-i)^(r-i-1) is an ordinary power.'))
    else:
        m=re.match(r'Number of nondecreasing integer sequences of length (\d+) with sum zero and sum of absolute values 2n',name); assert m,(a,name)
        k=int(m.group(1)); assert o==1
        assert 'a(n) = A000041(n)^2 - cumulative A000712(2*n-1-length), 0 <= 2*n-1-length <= floor(n/2) [empirical]' in L[0],(a,L)
        def val(n):
            c=[0]*(2*n+1)
            return sum(q[n][t1]*q[n][t2] for t1 in range(n+1) for t2 in range(0,min(n,k-t1)+1) if t1+t2<=k)
        n1=min(len(S),NM)
        ok=[val(n)==S[n-1] for n in range(1,n1+1)]
        inr=0; sharp=True
        for n in range(1,NM):
            j=2*n-1-k
            if j<0: continue
            f=pp[n]**2-sum(two[:j+1])
            if j<=n//2:
                inr+=1; assert f==val(n),(a,n)
            elif j<=n//2+3: sharp&=(f!=val(n))
        res.append(dict(id=a,family='digit_walks',status='PROVED' if all(ok) else 'OPEN',claim=L[0],basis='NAME',
          method='positive and negative parts are two partitions of n with at most length parts in total; pairs with 2n-j parts are counted by A000712(j) exactly for j<=floor(n/2) (remove one from every part)',
          terms_checked=n1,terms_matched=sum(ok),note=f'General theorem in METHOD.md, part 4; "cumulative A000712(m)" read as the sum of A000712(j) over 0<=j<=m. The stated range is exactly the range of validity. Formula compared with the definition for {inr} values of n in the range.'+('' if sharp else ' sharp?')))
    if not all(ok): bad.append((a,ok.count(False)))
print(len(res),'bad',bad)
base=[json.loads(x) for x in open(OUT)]; ids=set(r['id'] for r in res)
base=[r for r in base if r['id'] not in ids]
open(OUT,'w').write(''.join(json.dumps(r,ensure_ascii=False)+'\n' for r in base+res)); print('written',len(base)+len(res))
