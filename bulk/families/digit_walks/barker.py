# Exact proofs of the conjectured g.f.s / recurrences / closed forms in the family.
# a(n)=u^T M^(n-1) u (linear) or tr(M^n) (circular), n>=1, a(0)=1, M = b x b band matrix.
# For a candidate denominator Q (degree r) the residual e(n)=[x^n](A Q) is, for n>=r+1, a linear functional of
# M^(n-r-1) * (fixed matrix), so it satisfies the monic order-b recurrence of the characteristic polynomial of M:
# b consecutive zeros e(r+1..r+b) force e(n)=0 for all n>=r+1.  Everything below is integer arithmetic.
import json,re
from fractions import Fraction as Fr
from check import fam,lin,circ
class Pol:
    def __init__(s,c):
        c=list(c)
        while len(c)>1 and c[-1]==0: c.pop()
        s.c=c
    @staticmethod
    def of(o): return o if isinstance(o,Pol) else Pol([o])
    def __add__(s,o):
        o=Pol.of(o); n=max(len(s.c),len(o.c)); return Pol([(s.c[i] if i<len(s.c) else 0)+(o.c[i] if i<len(o.c) else 0) for i in range(n)])
    __radd__=__add__
    def __neg__(s): return Pol([-x for x in s.c])
    def __sub__(s,o): return s+(-Pol.of(o))
    def __rsub__(s,o): return Pol.of(o)-s
    def __mul__(s,o):
        o=Pol.of(o); r=[0]*(len(s.c)+len(o.c)-1)
        for i,x in enumerate(s.c):
            for j,y in enumerate(o.c): r[i+j]+=x*y
        return Pol(r)
    __rmul__=__mul__
    def __pow__(s,k):
        r=Pol([1])
        for _ in range(k): r=r*s
        return r
def ev(e):
    assert re.fullmatch(r'[0-9x^*+\-() ]+',e),e
    return Pol.of(eval(e.replace('^','**'),{'__builtins__':{}},{'x':Pol([0,1])}))
def split_frac(e):  # top-level '/'
    k=0
    for i,ch in enumerate(e):
        if ch=='(': k+=1
        elif ch==')': k-=1
        elif ch=='/' and k==0: return e[:i],e[i+1:]
    raise ValueError(e)
SKIP={'A124828','A124843','A124851','A124852','A126360','A126362'} # confirmation stated in the entry
WIKDONE={'A125326','A125327','A125354','A126371','A126404','A126485'}
OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/digit_walks.jsonl'
info=json.load(open('terms.json')); res=[]; cnt={}
for a,(b,d,ci,t) in sorted(fam.items()):
    if a in SKIP or a in WIKDONE: continue
    allF=t.get('F',[])+t.get('C',[]); block=[]; on=False
    for l in allF:
        if 'a(base' in l.replace(' ',''): continue
        if re.match(r'Conjectures from',l): on=True; continue
        if on and l.strip()=='(End)': on=False; continue
        if on: block.append(l)
        elif re.match(r'(Empirical G\.f\.|Conjecture)',l): block.append(l)
    if not block: continue
    N=3*b+30
    A=[1]+(circ if ci else lin)(b,d,N)
    done=[]
    recs=None
    for l in block:
        ok=None; what=''
        if 'G.f.:' in l:
            e=l.split('G.f.:')[1].strip(); e=re.split(r'\s+-\s+_|\s*\[_',e)[0].strip().rstrip('.')
            p,q=split_frac(e); P=ev(p); Q=ev(q)
            r=len(Q.c)-1; top=max(len(P.c)-1,r+b)
            assert top<=N
            e_=[sum(Q.c[i]*A[n-i] for i in range(min(n,r)+1)) for n in range(top+1)]
            ok=all(e_[n]==(P.c[n] if n<len(P.c) else 0) for n in range(top+1)); what=f'G.f. checked to x^{top} (deg Q={r}, matrix size {b})'
        elif 'sqrt' in l:
            m=re.fullmatch(r'a\(n\) = 1 \+ (\(\(?(\d+)-sqrt\((\d+)\)\)?(?:/2\))?)\^n \+ (\(\(?(\d+)\+sqrt\((\d+)\)\)?(?:/2\))?)\^n for n>0\.',l.strip())
            assert m,(a,l)
            p,q=int(m.group(2)),int(m.group(3)); assert (p,q)==(int(m.group(5)),int(m.group(6)))
            h=2 if '/2' in m.group(1) else 1; assert ('/2' in m.group(4))==(h==2)
            s1=Fr(2*p,h); s0=Fr(p*p-q,h*h)     # sum and product of the two roots
            V=[Fr(2),s1]
            for n in range(2,N+1): V.append(s1*V[-1]-s0*V[-2])
            # both sides satisfy the recurrence with characteristic polynomial (x-1)(x^2-s1 x+s0):
            Q=Pol([1,-1])*Pol([1,-s1,s0]); r=3
            ok=all(sum(Q.c[i]*A[n-i] for i in range(4))==0 for n in range(r+1,r+b+1)) and all(A[n]==1+V[n] for n in range(1,r+1))
            what='closed form: same order-3 recurrence for n>=4, equal at n=1,2,3'
        elif re.match(r'(Conjecture: )?a\(n\) = ',l) and 'a(n-' in l and 'A0' not in l:
            m=re.fullmatch(r'(?:Conjecture: )?a\(n\) = (.*?) for n\s*>\s*(\d+)\.',l.strip()); assert m,(a,l)
            body=m.group(1).replace(' ',''); st=int(m.group(2))+1
            c={}
            pos=0
            for mm in re.finditer(r'([+-]?)(?:(\d+)\*)?a\(n-(\d+)\)',body):
                assert mm.start()==pos,(a,l); pos=mm.end()
                c[int(mm.group(3))]=c.get(int(mm.group(3)),0)+(-1 if mm.group(1)=='-' else 1)*int(mm.group(2) or 1)
            assert pos==len(body),(a,l)
            r=max(c); assert st>=r
            ok=all(A[n]==sum(v*A[n-k] for k,v in c.items()) for n in range(st,max(st,r)+b+2)); what=f'recurrence of order {r}, checked for n={st}..{max(st,r)+b+1}'
        elif a=='A126364':
            sq=[l2 for l2 in open('/tmp/claude-0/s/009328173979/scratchpad/oeis/all.jsonl') if l2.startswith('["A025565"')][0]
            t2=json.loads(sq)[1]; D=[int(x) for x in ''.join(t2['S']+t2.get('T',[])+t2.get('U',[])).split(',') if x]; o2=int(t2['O'][0].split(',')[0])
            fails=[n for n in range(2,o2+len(D)) if n<=N and A[n]!=3*A[n-1]-D[n-o2]]
            n=fails[0]; print('A126364 first failure n =',n,A[n],3*A[n-1]-D[n-o2],'offset A025565',o2, 'fails',fails[:5])
            res.append(dict(id=a,family='digit_walks',status='FALSE',claim=l,basis='NAME',method='exact counterexample (integer transfer matrix)',terms_checked=info[a][0],terms_matched=info[a][1],
              note=f'True for 2<=n<={n-1}, false at n={n}: a({n})={A[n]} but 3*a({n-1})-A025565({n})={3*A[n-1]-D[n-o2]}. Reason: 3*a(n-1)-a(n) is twice the number of (n-1)-digit words ending in the digit 0, which equals 2*A005773(n-1)=A025565(n) only while such a word cannot run past the digit 9.'))
            continue
        else: raise Exception((a,l))
        cnt[ok]=cnt.get(ok,0)+1
        res.append(dict(id=a,family='digit_walks',status='PROVED' if ok else 'FALSE',claim=l,basis='NAME (transfer matrix of the digit graph)',
            method='transfer matrix + Cayley-Hamilton: the residual satisfies the characteristic recurrence of the b x b band matrix, so finitely many exact zeros prove it',
            terms_checked=info[a][0],terms_matched=info[a][1],note=what+'. The linked 2026 note by R. Wiktorowicz gives the same general method but says that the finite check had not been run for this entry.'))
        if not ok: print('NOT OK',a,l)
print(cnt,len(res),len(set(r['id'] for r in res)))
base=[json.loads(x) for x in open(OUT)]
base=[r for r in base if 'a(base' in r['claim'].replace(' ','')]
for r in base:
    if r['id']=='A126404': r['terms_matched']=r['terms_checked']; r['note']=r['note'].replace('Entry defect: with its offset 1','All terms match after a shift of the index by one. Entry defect: with its offset 1')
    if 'Wiktorowicz' not in ' '.join(fam[r['id']][3].get('H',[])): r['note']=r['note'].split(' The entry links to a 2026 note')[0]; print('no link',r['id'])
open(OUT,'w').write(''.join(json.dumps(r,ensure_ascii=False)+'\n' for r in base+res))
print('written',len(base)+len(res))
