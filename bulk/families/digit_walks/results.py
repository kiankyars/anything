# writes out/mass/digit_walks.jsonl for the recursion in the base (Hardin's [Empirical] lines)
import json,re,sys
from check import fam,lin,circ,F
info=json.load(open('terms.json'))
seq={}
for l in open('/tmp/claude-0/s/009328173979/scratchpad/oeis/all.jsonl'):
    if l[2:9] in ('A002426','A005191','A025012','A025014'):
        a,t=json.loads(l); seq[a]=([int(x) for x in ''.join(t['S']+t.get('T',[])+t.get('U',[])).split(',') if x],int(t['O'][0].split(',')[0]))
OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/digit_walks.jsonl'
WIK='The entry links to a 2026 note by R. Wiktorowicz; its propositions concern recurrences in n for a fixed base and it does not prove this recursion in the base.'
out=[]; st={}
def norm(s): return re.sub(r'\s+','',s).rstrip('.')
for a,(b,d,ci,t) in sorted(fam.items()):
    lines=[l for tag in 'CF' for l in t.get(tag,[]) if 'a(base,n)' in norm(l)]
    if not lines: print('no line',a); continue
    assert len(lines)==1 or a=='A126393',(a,lines)
    L=' / '.join(lines); s=';'.join(norm(l) for l in lines)
    s=s.replace('base=2*(n-1)','base=2n-2')
    nt,mt,o=info[a]
    marked=bool(re.search('mpirical',L))
    rec=dict(id=a,family='digit_walks',status='',claim=L,basis='NAME',method='',terms_checked=nt,terms_matched=mt,note='')
    N=nt if ci else nt
    # exact numerical cross-check of the theorem for this entry's base and all n covered by the published terms
    if ci:
        m1=re.search(r'a\(base,n\)=a\(base-1,n\)\+(A\d+\(n\+1\)|F\((\d+)\))forbase(>=(\d+)[.*](?:int|floor)\(n/2\)\+1|=(\d+)\.\.floor\(n/2\)\+1)',s)
        assert m1,(a,s)
        f=F(d,min(nt,30))
        thr=m1.group(4)
        c1=circ(b,d,min(nt,30)); c0=circ(b-1,d,min(nt,30))
        for n in range(1,len(c1)+1): assert (c1[n-1]-c0[n-1]==f[n])==(b>=d*(n//2)+1)
        if m1.group(2):
            assert int(m1.group(2))==d and int(thr)==d and 'F(d)isthelargestcoefficientin(1+x+...+x^(2d))^n' in s,(a,s)
            rec['status']='PROVED'; rec['method']='general theorem on closed walks (translation count; range of a closed walk is at most d*floor(n/2)); Lean 4: DigitWalks.circular_recursion'
            rec['note']='True for every n>=1, and the stated range of bases is exactly the range of validity (equality fails for every smaller base). n=0 (conventional term a(0)=1) is not covered: there the formula would read 1=1+1. '+WIK
        else:
            A=m1.group(1)[:7]; data,off=seq[A]; assert off==0
            for n in range(1,min(len(data),len(f))): assert data[n]==f[n]
            rec['status']='FALSE'
            rng=''
            if m1.group(5): rng=' Also the range is garbled: the original "base>=1.int(n/2)+1" (a product) was turned into "base = 1..floor(n/2)+1"; the formula holds exactly for base >= floor(n/2)+1.'
            rec['method']='counterexample plus proof of the corrected formula by the general theorem (Lean 4: DigitWalks.circular_recursion)'
            rec['note']=f'Index slip only: {A} has offset 0, so the summand must be {A}(n), not {A}(n+1). Counterexample to the printed form: n=2, base={d+1}: a({d+1},2)-a({d},2)={f[2]}={A}(2), while {A}(3)={data[3]}. Corrected formula a(base,n)=a(base-1,n)+{A}(n) PROVED for n>=1, valid exactly for base>={d}*floor(n/2)+1.'+rng+' '+WIK
    else:
        m1=re.search(r'a\(base,n\)=a\(base-1,n\)\+(\d+)\^\(n-1\)forbase>=(\d*)\*?n(?:-(\d+))?;a\(base,n\)=a\(base-1,n\)\+(\d+)\^\(n-1\)-2whenbase=(\d*)\*?n-(\d+)$',s)
        assert m1,(a,s)
        B1,k1,c,B2,k2,e=m1.groups(); k1=int(k1 or 1); k2=int(k2 or 1); c=int(c or 0)
        assert int(B1)==int(B2)==2*d+1 and k1==k2==d and c==d-1 and int(e)==d,(a,s)
        l1=lin(b,d,nt); l0=lin(b-1,d,nt)
        for n in range(1,nt+1):
            D=l1[n-1]-l0[n-1]; G=(2*d+1)**(n-1)
            assert (D==G)==(b>=d*(n-1)+1)
            if n>=2 and b==d*(n-1): assert D==G-2
        rec['status']='PROVED'
        rec['method']='general theorem on walks (translation count; range of an (n-1)-step walk is at most d*(n-1), attained by exactly 2 step sequences); Lean 4: DigitWalks.linear_recursion, linear_recursion_edge'
        rec['note']='True for every number n>=1 of digits (first part) and n>=2 (second part); the stated range is exactly the range of validity. '+('' if marked else 'The line stands in the entry without the word Empirical. ')+WIK
        if a=='A126404': rec['note']+=' Entry defect: with its offset 1 the data a(1)=1, a(2)=17, ... are shifted by one; n here is the number of digits (offset 0).'
    if not marked: rec['note']='[line not marked as empirical] '+rec['note']
    st[(ci,rec['status'],marked)]=st.get((ci,rec['status'],marked),0)+1
    out.append(rec)
open(OUT,'w').write(''.join(json.dumps(r,ensure_ascii=False)+'\n' for r in out))
print(len(out),st)
