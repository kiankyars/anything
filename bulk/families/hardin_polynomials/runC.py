# families that need a sum of several arrangements (necklaces, prescribed signs), residue conditions, and second-difference images
import json,re,sys,os,time
from math import gcd,factorial,ceil,comb
from fractions import Fraction
F='/tmp/claude-0/s/009328173979/scratchpad/tm/fam/hardin_polynomials'; sys.path.insert(0,F)
from runB import *
def divs(n): return [d for d in range(1,n+1) if n%d==0]
def parts(nm):
    g=re.search
    m=g(r'(\d+)-bead necklaces labeled with numbers -n\.\.n (not )?allowing reversal, with sum zero(.*?)\.$',nm)
    if m:
        L=int(m[1]); t=re.sub(r'^\s*(,|and|with)*\s*','',m[3]).strip(); t=re.sub(r'^(and|with)\s+','',t); G=[]
        for k in range(L): G.append([(i+k)%L for i in range(L)])
        if not m[2]:
            for k in range(L): G.append([(k-i)%L for i in range(L)])
        cnt={}
        for g_ in G:
            rep=[-1]*L; c=0
            for i in range(L):
                if rep[i]<0:
                    j=i
                    while rep[j]<0: rep[j]=c; j=g_[j]
                    c+=1
            cnt[tuple(rep)]=cnt.get(tuple(rep),0)+1
        out=[]
        for rep,w in cnt.items():
            p=P(max(rep)+1,-1); X=lambda i:rep[i%L]; p.eq([(X(i),1) for i in range(L)])
            def ad(*l):
                l=[x for x in l]; 
                if any(all(v==0 for v in p.F[f][:-2]) and ((k&(1 if p.F[f][-1]<0 else 2 if p.F[f][-1]==0 else 4))) and p.F[f][-2]==0 for f,k in l): return # always true
                l=[(f,k) for f,k in l if not(all(v==0 for v in p.F[f][:-2]) and p.F[f][-2]==0)]
                if l not in p.C: p.C.append(l)
            d1=lambda i:[(X(i+1),1),(X(i),-1)]; d2=lambda i:[(X(i+2),1),(X(i+1),-2),(X(i),1)]
            for i in range(L):
                if t=='': pass
                elif t=='no three beads in a row equal': ad(p.lit(d1(i),NE),p.lit(d1(i+1),NE))
                elif t in('first differences in -n..n','first and second differences in -n..n'):
                    p.C.append([p.lit(d1(i),LE,-1)]); p.C.append([p.lit(d1(i),GE,1)])
                    if 'second' in t: p.C.append([p.lit(d2(i),LE,-1)]); p.C.append([p.lit(d2(i),GE,1)])
                elif t in('avoiding the pattern z z+1 z+2','avoiding the patterns z z+1 z+2 and z z-1 z-2'):
                    ad(p.lit(d1(i),NE,0,-1),p.lit(d1(i+1),NE,0,-1))
                    if 'patterns' in t: ad(p.lit(d1(i),NE,0,1),p.lit(d1(i+1),NE,0,1))
                else: return None
            if [] in p.C: continue # no admissible fixed point
            out.append((Fraction(w,len(G)),p))
        return out
    m=g(r'arrays of (\d+) integers in -n\.\.n with sum zero and equal numbers of elements greater than zero and less than zero',nm)
    if m:
        L=int(m[1]); out=[]
        for j in range(L//2+1):
            if j==0: p=P(1,-1); p.eq([(0,1)])
            else:
                p=P(2*j,-1); p.eq([(i,1) for i in range(2*j)])
                for i in range(j): p.clause(p.lit([(i,1)],GT)); p.clause(p.lit([(i+j,1)],LT))
            out.append((Fraction(factorial(L),factorial(j)**2*factorial(L-2*j)),p))
        return out
    m=g(r'arrays of (\d+) integers in -n\.\.n with sum zero and the sum of every adjacent pair being odd|-n\.\.n arrays x\(0\.\.\d+\) of (\d+) elements with zero sum, and adjacent elements not equal modulo three',nm)
    if m:
        L=int(m[1] or m[2]); p=P(L,-1); p.eq([(i,1) for i in range(L)]); p.mod=2 if m[1] else 3; return [(Fraction(1),p)]
    m=g(r'second differences of arrays of length (\d+) of numbers in 0\.\.n',nm)
    if m: # one representative per class x ~ x+a+b*i : min x = 0 and x+(i) no longer fits after any shift
        L=int(m[1]); p=P(L,0); p.clause(*[p.lit([(i,1)],EQ) for i in range(L)]); p.clause(*[p.lit([(i,1),(j,-1)],GT,-1,i-j) for i in range(L) for j in range(L) if i!=j]); return [(Fraction(1),p)]
    m=g(r'nondecreasing arrangements of (\d+) numbers in 0\.\.n with the last equal to n and each after the second equal to the sum of one or two of the preceding (three|four)',nm)
    if m:
        L=int(m[1]); w=W[m[2]]; p=P(L,0); p.eq([(L-1,1)],-1)
        for i in range(L-1): p.clause(p.lit([(i,1),(i+1,-1)],LE))
        for i in range(2,L):
            pr=range(max(0,i-w),i); p.clause(*([p.lit([(a,1),(i,-1)],EQ) for a in pr]+[p.lit([(a,1),(b,1),(i,-1)],EQ) for a in pr for b in pr if a<b]))
        return [(Fraction(1),p)]
    m=g(r'(\d+)X\d+X\d+ triangular 0\.\.n arrays with some element plus some adjacent element total+ing (.*) exactly once',nm.replace(' X ','X'))
    if m:
        N=int(m[1]); 
        if N>3: return None
        ix={(i,j):i*(i+1)//2+j for i in range(N) for j in range(i+1)}; E=[]
        for (i,j),k in ix.items():
            for q in((i,j+1),(i+1,j),(i+1,j+1)):
                if q in ix: E.append((k,ix[q]))
        cs={'n':[0],'n+1':[1],'n+1 or n-1':[1,-1],'n+1, n or n-1':[1,0,-1]}.get(m[2]); out=[]
        if cs is None: return None
        for e in E:
            for c in cs:
                p=P(len(ix),0); p.eq([(e[0],1),(e[1],1)],-1,-c)
                for f in E:
                    for c2 in cs:
                        if (f,c2)!=(e,c) and f!=e: p.clause(p.lit([(f[0],1),(f[1],1)],NE,-1,-c2))
                out.append((Fraction(1),p))
        return out
    return None
def modcount(p,L,nmax):
    out=[]
    for n in range(nmax+1):
        f={}
        for x in range(-n,n+1): f[(x%p.mod,x)]=f.get((x%p.mod,x),0)+1
        for k in range(1,L):
            h={}; rem=(L-1-k)*n
            for (r,s),c in f.items():
                for x in range(-n,n+1):
                    if ((x+r)%2==1 if p.mod==2 else x%3!=r) and abs(s+x)<=rem: q=(x%p.mod,s+x); h[q]=h.get(q,0)+c
            f=h
        out.append(sum(c for (r,s),c in f.items() if s==0))
    return out
def proc(d,ps,limR,limC):
    s=sp[d['id']]; off=int(s[1]); terms=list(map(int,s[2].split(','))); cl=parseclaims(d,off,terms); D={}; nu=0; T0=time.time()
    for w,p in ps:
        o=call(p.text(d['id'],'rays'),limR)
        if o[1:2]!=['OK']: return [('OPEN',c,'rays '+' '.join(o[1:3]),0,0,'') for c in cl]
        i=o.index('e'); E={int(x.split(':')[0]):int(x.split(':')[1]) for x in o[i+1:]}; nu=max(nu,ceil(Fraction(int(o[5]),int(o[6]))))
        M=getattr(p,'mod',1)
        if M>1: js={a*b for a in E for b in divs(M*M*max(E)) if a*b<=M*max(E)}; E={j:E.get(j//gcd(j,M),0) for j in js}; E={j:e for j,e in E.items() if e}
        for j,e in E.items(): D[j]=max(D.get(j,0),e)
    degD=sum(e*(len(phi(j))-1) for j,e in D.items()); plan=[]; nmax=0
    for c in cl:
        if c[0]=='rec': r=max(c[1]); Q=[1]+[-c[1].get(i,0) for i in range(1,r+1)]; N=c[2]
        else: r=max(c[1])+1; Q=[(-1)**i*comb(r,i) for i in range(r+1)]; N=c[2]+r
        dg=sum((len(phi(j))-1)*min(e,multQ(Q,j)) for j,e in D.items()); top=max(r+nu+degD-dg,N+degD-dg-1,N); plan.append((c,Q,r,N,top)); nmax=max(nmax,top)
    nmax=max(nmax,min(off+len(terms)-1,off+7)); A=[Fraction(0)]*(nmax+1)
    for w,p in ps:
        if hasattr(p,'mod'): v=modcount(p,p.m,nmax)
        else:
            o=call(p.text(d['id'],'count',nmax),limC)
            if len(o)!=nmax+2: return [('OPEN',c,f'deg D={degD}, needs n up to {nmax}: TIMEOUT',0,0,'') for c in cl]
            v=list(map(int,o[1:]))
        A=[a+w*x for a,x in zip(A,v)]
    chk=[(off+i,x) for i,x in enumerate(terms) if off+i<len(A)]; mat=sum(A[n]==x for n,x in chk); res=[]
    for c,Q,r,N,top in plan:
        bad=[L for L in range(N,top+1) if sum(Q[i]*A[L-i] for i in range(r+1) if L>=i)!=0]
        if c[0]=='poly': bad+=[n for n in range(c[2],c[2]+r) if n<len(A) and polyval(c[1],n)!=A[n]]
        st='MODEL_MISMATCH' if mat!=len(chk) or mat<4 else 'FALSE' if bad else 'PROVED'
        res.append((st,c,f'sum of {len(ps)} arrangement counts (nu {nu}); generating function has denominator of degree {degD} (cyclotomic exponents {D}); exact counts a(0..{top})',len(chk),mat,f'first failure at n={min(bad)}' if bad else '' if st!='MODEL_MISMATCH' else str([str(x) for x in A[:8]])))
    return res
if __name__=='__main__':
    tot=float(sys.argv[1]); limR=float(sys.argv[2]); limC=float(sys.argv[3]); part=int(sys.argv[4]); np=int(sys.argv[5]); rx=sys.argv[6] if len(sys.argv)>6 else '.'
    out=S+'/out/mass/hardin_polynomials.jsonl'; done={json.loads(l)['id'] for l in open(out)}; todo=[]
    for d in R:
        if d['id'] in done or not re.search(rx,d['name']): continue
        ps=parts(d['name'])
        if ps: todo.append((d,ps))
    todo.sort(key=lambda x:max(p.m for w,p in x[1])); todo=todo[part::np]; print(len(todo),'to do',flush=True); T=time.time()
    for d,ps in todo:
        if time.time()-T>tot: print('out of time'); break
        t0=time.time()
        for st,c,me,nc,ma,note in proc(d,ps,limR,limC):
            print(d['id'],st,max(p.m for w,p in ps),me[:130],note[:90],round(time.time()-t0,1),flush=True)
            if st in('PROVED','FALSE'): open(out,'a').write(json.dumps(dict(id=d['id'],family='hardin_polynomials',status=st,claim=c[3],basis='NAME: '+d['name'],method=me,terms_checked=nc,terms_matched=ma,note=note))+'\n')
