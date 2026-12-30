import json,re,itertools
from check import lin,circ,F as FF
OUT='/workdir/out/mass/digit_walks.jsonl'
def terms(t): return [int(x) for x in ''.join(t.get('S',[])+t.get('T',[])+t.get('U',[])).split(',') if x.strip()]
def norm(s): return re.sub(r'\s+','',s).rstrip('.')
G={}
for l in open('graph_raw.jsonl'): a,t=json.loads(l); G[a]=t
R={}
for l in open('/workdir/oeis/all.jsonl'):
    if l[2:9] in ('A063496','A068744','A068745','A068746','A068747','A008404','A005191'):
        a,t=json.loads(l); R[a]=(int(t['O'][0].split(',')[0]),terms(t))
def ref(a,n): o,d=R[a]; return d[n-o]
res=[]
def rec(a,st,claim,basis,method,S,m,note): res.append(dict(id=a,family='digit_walks',status=st,claim=claim,basis=basis,method=method,terms_checked=len(S) if m is None else m[0],terms_matched=m[1] if m else 0,note=note))
def cl(t): 
    c=[x for x in t.get('C',[])+t.get('F',[]) if 'a(base' in x or 'maximum difference sep' in x]; assert len(c)==1; return c[0]
# (a) same theorem, other wording
for a,b,d,ci in [('A002714',7,1,0),('A124805',4,2,1),('A124806',5,2,1),('A126473',5,3,0),('A126474',6,3,0),('A126501',6,4,0)]:
    t=G[a]; S=terms(t); o=int(t['O'][0].split(',')[0]); full=[1]+(circ if ci else lin)(b,d,len(S)+1)
    m=(len(S),sum(full[o+i]==x for i,x in enumerate(S))); assert m[0]==m[1],(a,m)
    L=cl(t); s=norm(L)
    if ci:
        assert 'a(base,n)=a(base-1,n)+A005191(n+1)forbase>=2*floor(n/2)+1' in s
        assert ref('A005191',2)==5 and circ(3,2,2)[1]-circ(2,2,2)[1]==5 and ref('A005191',3)==19
        rec(a,'FALSE',L,'NAME','counterexample plus proof of the corrected formula by the general theorem (Lean 4: DigitWalks.circular_recursion)',S,m,'Index slip only: A005191 has offset 0, so the summand must be A005191(n), not A005191(n+1). Counterexample to the printed form: n=2, base=3: a(3,2)-a(2,2)=5=A005191(2), while A005191(3)=19. Corrected formula PROVED for n>=1, valid exactly for base>=2*floor(n/2)+1.')
    else:
        k='' if d==1 else str(d); B=2*d+1
        w1=f'a(base,n)=a(base-1,n)+{B}^(n-1)forbase>={k}n'+('' if d==1 else f'-{d-1}'); w2=f'a(base,n)=a(base-1,n)+{B}^(n-1)-2whenbase={k}n-{d}'
        assert w1 in s and w2 in s,(a,s,w1,w2)
        rec(a,'PROVED',L,'NAME','general theorem on walks; Lean 4: DigitWalks.linear_recursion, linear_recursion_edge',S,m,'True for every number n>=1 of digits (first part) and n>=2 (second part); the stated range is exactly the range of validity.')
# (c) Costas
def cnt(n,m):
    c=0; p=[]; used=[0]*(n+1); D=[set() for _ in range(m+1)]
    def go():
        nonlocal c
        k=len(p)
        if k==n: c+=1; return
        for v in range(1,n+1):
            if used[v]: continue
            ad=[]; ok=True
            for h in range(1,min(m,k)+1):
                x=v-p[k-h]
                if x in D[h]: ok=False; break
                D[h].add(x); ad.append((h,x))
            if ok:
                used[v]=1; p.append(v); go(); p.pop(); used[v]=0
            for h,x in ad: D[h].discard(x)
    go(); return c
for a in ['A17080%d'%i for i in (8,9)]+['A17081%d'%i for i in range(6)]:
    t=G[a]; S=terms(t); L=cl(t); o=int(t['O'][0].split(',')[0]); assert o==1
    M=int(re.search(r'separation (\d+)',L).group(1)); nm=t['N'][0]; assert re.search(r'distances 1 (or|through) %d being'%M,nm) and 'n<=2m+2' in L.replace(' ','')
    k=min(8,len(S)); ok=sum(cnt(n,M)==S[n-1] for n in range(1,k+1)); assert ok==k,(a,ok)
    top=min(2*M+2,len(S)); assert all(S[n-1]==ref('A008404',n) for n in range(1,top+1)),a
    diff='' if len(S)<2*M+3 else f' At n={2*M+3} the published terms differ ({S[2*M+2]} against {ref("A008404",2*M+3)}).' if S[2*M+2]!=ref('A008404',2*M+3) else f' At n={2*M+3} the published terms still agree.'
    rec(a,'PROVED',L,'NAME, and the NAME of A008404 (Costas arrays: all differences at every distance are distinct)','a repeated difference at a distance h>m gives a repeated difference at a distance h2<=n-1-h<=m when n<=2m+2',S,(k,ok),f'METHOD.md part 6 (classical observation on the difference triangle of Costas arrays). All published terms with n<={top} equal A008404(n); the definition was recounted directly for n<={k}.'+diff)
json.dump(res,open('extra3_part.json','w'))
# (b) grids
import numpy as np
def grid(n,b,d):
    band=np.abs(np.arange(b)[:,None]-np.arange(b)[None,:])<=d
    T=np.ones((b,)*n,dtype=object) if b**(n*n)>=2**62 else np.ones((b,)*n,dtype=np.int64)
    def mask(T,j):
        sh=[1]*n; sh[j-1]=b; sh[j]=b; return T*band.reshape(sh)
    for j in range(1,n): T=mask(T,j)
    for i in range(1,n):
        for j in range(n):
            T=np.moveaxis(np.tensordot(band.astype(T.dtype),T,axes=(1,j)),0,j)
            if j: T=mask(T,j)
    return int(T.sum())
for d in range(1,10):
    assert ref('A063496',d+1)==FF(d,4)[4]==(2*d+1)*(8*d*d+8*d+3)//3
g3={}
for d in (1,2,3):
    for b in range(4*d-1,4*d+2): g3[d,b]=grid(3,b+1,d)-grid(3,b,d)
    assert g3[d,4*d]==g3[d,4*d+1]==ref('A068744',d) and g3[d,4*d-1]!=ref('A068744',d)
print('grid slope ok',g3)
for i in range(18):
    a='A125%d'%(530+i); t=G[a]; S=terms(t); L=cl(t); s=norm(L); o=int(t['O'][0].split(',')[0]); assert o==0
    mm=re.match(r'Number of n X n arrays with entries in 1\.\.(\d+) in which adjacent entries differ by (\d+) or less',t['N'][0]); b,d=int(mm.group(1)),int(mm.group(2))
    assert 'a(base+1,n,diff)=a(base,n,diff)+F(n,diff)forbase>=2.diff.(n-1)' in s and 'F(n,diff)=(n=2,A063496(diff+1))(n=3,A068744(diff+1))(n=4,A068745(diff+1))(n=5,A068746(diff+1))(n=6,A068747(diff+1))' in s,(a,s)
    K=[n for n in range(1,4) if n<len(S)]; ok=sum(grid(n,b,d)==S[n] for n in K)+(S[0]==1); assert ok==len(K)+1,(a,)
    rec(a,'FALSE',L,'NAME','counterexample plus proof of the corrected formula by the general theorem for connected graphs (METHOD.md part 5)',S,(len(K)+1,ok),'Index slip for n=3..6: A068744-A068747 have offset 0, so F(n,diff) must be A068744(diff), A068745(diff), A068746(diff), A068747(diff). The n=2 case A063496(diff+1) (offset 1) is right as printed. Counterexample to the printed form: n=3, diff=1, base=4: the difference is 1665=A068744(1), while A068744(2)=87825. Corrected formula PROVED for all n>=1 with F(n,diff) = number of n X n integer arrays, up to an additive constant, whose adjacent entries differ by at most diff; it holds exactly for base>=2*diff*(n-1).')
base=[json.loads(x) for x in open(OUT)]; ids={r['id'] for r in res}
base=[r for r in base if r['id'] not in ids]
open(OUT,'w').write(''.join(json.dumps(x,ensure_ascii=False)+'\n' for x in base+res)); print('written',len(base)+len(res),len(res))
