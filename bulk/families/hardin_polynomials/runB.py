import json,re,sys,subprocess,os,time
from fractions import Fraction
from math import comb,ceil
S='/tmp/claude-0/s/009328173979/scratchpad'; F=S+'/tm/fam/hardin_polynomials'
sys.path.insert(0,F); from runA import R,sp,W,polyval,parseclaims
LT,EQ,GT=1,2,4; NE=5; LE=3; GE=6
class P:
    def __init__(s,m,lo,strict=0): s.m=m; s.lo=lo; s.strict=strict; s.E=[]; s.F=[]; s.C=[]; s.ix={}; s.mult=Fraction(1); s.D=None
    def form(s,v,b=0,c=0):
        k=tuple(v)+(b,c)
        if k not in s.ix: s.ix[k]=len(s.F); s.F.append(k)
        return s.ix[k]
    def vec(s,d):
        v=[0]*s.m
        for i,c in d: v[i]+=c
        return v
    def lit(s,d,mask,b=0,c=0): return (s.form(s.vec(d),b,c),mask)
    def clause(s,*l): s.C.append(list(l))
    def eq(s,d,b=0,c=0): s.E.append(tuple(s.vec(d))+(b,c))
    def text(s,id,mode,nmax=0):
        t=[id,mode,s.lo,s.strict,s.m,len(s.E)]+[x for f in s.E for x in f]+[len(s.F)]+[x for f in s.F for x in f]+[len(s.C)]
        for c in s.C: t+=[len(c)]+[x for l in c for x in l]
        return ' '.join(map(str,t+[nmax]))+'\n'
def diffvec(k,i): return [(i+j,(-1)**(k-j)*comb(k,j)) for j in range(k+1)]
def build(nm):
    from itertools import combinations,product
    g=re.search
    # ---- -n..n arrays
    m=g(r'-n\.\.n arrays x\(0\.\.\d+\) of (\d+) elements with (zero sum|sum zero|nonzero sum)?(.*?)\.?$',nm)
    if m:
        L=int(m[1]); p=P(L,-1); rest=m[3].strip(); rest=re.sub(r'^(,|and|with)+\s*','',rest).strip(); rest=re.sub(r'^(and|with)\s+','',rest).strip()
        if m[2] in('zero sum','sum zero'): p.eq([(i,1) for i in range(L)])
        if m[2]=='nonzero sum': p.clause(p.lit([(i,1) for i in range(L)],NE))
        d=lambda i:[(i+1,1),(i,-1)]
        def nz(k): 
            for i in range(L-k): p.clause(p.lit(diffvec(k,i),NE))
        def alt():
            for i in range(L-1): p.clause(p.lit(d(i),NE))
            for i in range(L-2): p.clause(p.lit(d(i),GT),p.lit(d(i+1),GT)); p.clause(p.lit(d(i),LT),p.lit(d(i+1),LT))
        if rest=='no two neighbors equal': nz(1)
        elif rest=='no two neighbors summing to zero':
            for i in range(L-1): p.clause(p.lit([(i,1),(i+1,1)],NE))
        elif rest=='no two consecutive zero elements':
            for i in range(L-1): p.clause(p.lit([(i,1)],NE),p.lit([(i+1,1)],NE))
        elif rest=='no element more than one greater than the previous':
            for i in range(L-1): p.clause(p.lit(d(i),LE,0,-1))
        elif rest=='adjacent elements not both strictly positive and not both strictly negative':
            for i in range(L-1): p.clause(p.lit([(i,1)],LE),p.lit([(i+1,1)],LE)); p.clause(p.lit([(i,1)],GE),p.lit([(i+1,1)],GE))
        elif rest=='elements alternately strictly increasing and strictly decreasing': alt()
        elif rest.startswith('no two consecutive declines, no adjacent equal elements, and no element more than one greater than the previous'):
            for i in range(L-1): p.clause(p.lit(d(i),NE)); p.clause(p.lit(d(i),LE,0,-1))
            for i in range(L-2): p.clause(p.lit(d(i),GE),p.lit(d(i+1),GE))
        elif rest=='adjacent elements differing by more than one, and elements alternately increasing and decreasing':
            alt()
            for i in range(L-1): p.clause(p.lit(d(i),GT,0,-1),p.lit(d(i),LT,0,1))
        elif rest=='nonzero first and second differences': nz(1); nz(2)
        elif rest=='nonzero second differences': nz(2)
        elif rest=='nonzero second and third differences': nz(2); nz(3)
        elif rest=='no two or three adjacent elements summing to zero':
            for i in range(L-1): p.clause(p.lit([(i,1),(i+1,1)],NE))
            for i in range(L-2): p.clause(p.lit([(i,1),(i+1,1),(i+2,1)],NE))
        else:
            q=g(r'^(?:zeroth|zero) through (\d+)(?:st|nd|rd|th)? differences all nonzero$',rest)
            if not q: return None
            for k in range(int(q[1])+1): nz(k)
        return p
    m=g(r'(zero-sum )?-n\.\.n arrays of (\d+) elements with (.*?) differences also in -n\.\.n',nm)
    if m:
        L=int(m[2]); p=P(L,-1); ks={'adjacent element':[1],'first and second':[1,2],'first, second and third':[1,2,3],'first through third':[1,2,3],'first through fourth':[1,2,3,4]}.get(m[3])
        if not ks: return None
        if m[1]: p.eq([(i,1) for i in range(L)])
        for k in ks:
            for i in range(L-k): p.clause(p.lit(diffvec(k,i),LE,-1)); p.clause(p.lit(diffvec(k,i),GE,1))
        return p
    m=g(r'arrays of (\d+) integers in -n\.\.n with sum zero and (.*?)\.$',nm)
    if m:
        L=int(m[1]); p=P(L,-1); p.eq([(i,1) for i in range(L)])
        if m[2]=='adjacent elements differing in absolute value':
            for i in range(L-1): p.clause(p.lit([(i,1),(i+1,-1)],NE)); p.clause(p.lit([(i,1),(i+1,1)],NE))
            return p
        return None
    m=g(r'arrays of (\d+) nondecreasing integers in -n\.\.n with sum zero and equal numbers greater than zero and less than zero',nm)
    if m:
        L=int(m[1]); p=P(L,-1); p.eq([(i,1) for i in range(L)])
        for i in range(L-1): p.clause(p.lit([(i,1),(i+1,-1)],LE))
        for i in range(L//2): j=L-1-i; p.clause(p.lit([(i,1)],GE),p.lit([(j,1)],GT)); p.clause(p.lit([(j,1)],LE),p.lit([(i,1)],LT))
        if L%2: p.clause(p.lit([(L//2,1)],EQ))
        return p
    m=g(r'-n\.\.n arrays of length (\d+) with the sum ahead of each element differing from the sum following that element by n or less',nm)
    if m:
        L=int(m[1]); p=P(L,-1)
        for i in range(L): v=[(j,1) for j in range(i)]+[(j,-1) for j in range(i+1,L)]; p.clause(p.lit(v,LE,-1)); p.clause(p.lit(v,GE,1))
        return p
    m=g(r'lower triangles of a (\d+) ?X ?\d+ -n\.\.n array with all row and column sums zero',nm)
    if m:
        N=int(m[1]); ix={}; 
        for i in range(N):
            for j in range(i+1): ix[i,j]=len(ix)
        p=P(len(ix),-1)
        for i in range(N): p.eq([(ix[i,j],1) for j in range(i+1)]); p.eq([(ix[j,i],1) for j in range(i,N)])
        return p
    # ---- 0..n arrays
    m=g(r'0\.\.n arrays x\(0\.\.\d+\) of (\d+) elements with (.*?)\.?$',nm)
    if m:
        L=int(m[1]); t=m[2]
        q=g(r'^zero (\d+)(?:st|nd|rd|th) differences?$',t)
        if q:
            p=P(L,0); k=int(q[1])
            for i in range(L-k): p.eq(diffvec(k,i))
            return p
        q=g(r'^each no smaller than the sum of its (?:(two|three|four) )?previous (?:elements|neighbors) modulo \(n\+1\)$',t)
        if q:
            p=P(L,0,1); w=W[q[1]] if q[1] else L
            for i in range(1,L):
                pr=list(range(max(0,i-w),i))
                for j in range(len(pr)): # block j: jL <= S < (j+1)L  implies x_i >= S-jL
                    s=[(a,1) for a in pr]; c=[p.lit(s+[(i,-1)],LE,-j)]
                    if j>0: c.append(p.lit(s,LT,-j))
                    if j<len(pr)-1: c.append(p.lit(s,GE,-(j+1)))
                    p.clause(*c)
            return p
        if t=='nondecreasing average value':
            p=P(L,0)
            for i in range(1,L): p.clause(p.lit([(i,i)]+[(a,-1) for a in range(i)],GE))
            return p
        return None
    m=g(r'length (\d+)\+(\d+) 0\.\.n arrays with (.*?)\.?$',nm)
    if m:
        L=int(m[1])+int(m[2]); t=m[3]; p=P(L,0)
        def win(w,fs,mode,b=0):
            for i in range(L-w+1):
                l=[p.lit([(i+a,c) for a,c in f],EQ if mode=='some' else NE,b) for f in fs]
                if mode=='some': p.clause(*l)
                else:
                    for x in l: p.clause(x)
        q=g(r'^no consecutive (\w+) elements summing to more than (\d*)\*?n$',t)
        if q:
            w=W[q[1]]; k=int(q[2] or 1)
            for i in range(L-w+1): p.clause(p.lit([(i+a,1) for a in range(w)],LE,-k))
            return p
        q=g(r'^(some|no) pair in (?:every|any) consecutive (\w+) terms total+ing exactly n$',t)
        if q:
            w=W[q[2]]; win(w,[[(a,1),(b,1)] for a,b in combinations(range(w),2)],q[1],-1); p.D={1:L+1,2:L+1}
            # keep each pair clause only once
            u=[]; [u.append(c) for c in p.C if c not in u]; p.C=u; return p
        q=g(r'^(some|no) (?:some )?(?:(three) )?disjoint (pairs|triples) in (?:each|every|any) consecutive (\w+) terms having the same sum$',t)
        if q:
            w=W[q[4]]; k=2 if q[3]=='pairs' else 3
            if q[2]:
                if q[1]=='some' or w!=6: return None
                return None
            fs=set()
            for a in combinations(range(w),k):
                for b in combinations([x for x in range(w) if x not in a],k):
                    if a<b: fs.add((a,b))
            win(w,[[(x,1) for x in a]+[(x,-1) for x in b] for a,b in sorted(fs)],q[1]); return p
        q=g(r'^(every|no) (\w+) consecutive terms having the sum of (?:some|any) (\w+) elements equal to (twice|three times) the (?:third|fourth)$',t)
        if q:
            w=W[q[2]]; k=W[q[3]]; c={'twice':2,'three times':3}[q[4]]
            if k!=w-1: return None
            win(w,[[(a,1) for a in range(w) if a!=b]+[(b,-c)] for b in range(w)],'some' if q[1]=='every' else 'no'); return p
        q=g(r'^(every|no) (\w+) consecutive terms having (four|five|six) times (?:some|any) element equal to the sum of the remaining (four|five|six)$',t)
        if q:
            w=W[q[2]]; c=W[q[3]]; win(w,[[(a,1) for a in range(w) if a!=b]+[(b,-c)] for b in range(w)],'some' if q[1]=='every' else 'no'); return p
        q=g(r'^(every|no) (\w+) consecutive terms having two times the sum of (?:some|any) (\w+) elements equal to (?:(three) times )?the sum of the remaining (\w+)$',t)
        if q:
            w=W[q[2]]; k=W[q[3]]; c=3 if q[4] else 1; win(w,[[(a,2 if a in A else -c) for a in range(w)] for A in combinations(range(w),k)],'some' if q[1]=='every' else 'no'); return p
        q=g(r'^the sum of (adjacent|second) differences multiplied by some arrangement of \+-1 equal to zero$',t)
        if q:
            k=1 if q[1]=='adjacent' else 2; ls=[]
            for e in product([1,-1],repeat=L-k-1):
                v=[0]*L
                for i,s in enumerate((1,)+e):
                    for a,c in diffvec(k,i): v[a]+=s*c
                if any(v): ls.append(p.lit(list(enumerate(v)),EQ))
                else: return None
            p.clause(*sorted(set(ls))); return p
        return None
    m=g(r'(Half the n|N)umber of 0\.\.n arrays of length (\d+) with second differences nonzero',nm)
    if m:
        L=int(m[2]); p=P(L,0); p.mult=Fraction(1,2) if m[1]!='N' else Fraction(1)
        for i in range(L-2): p.clause(p.lit(diffvec(2,i),NE))
        return p
    m=g(r'arrays of (\d+) 0\.\.n integers with no sum of consecutive elements equal to a disjoint adjacent sum of an equal number of elements',nm)
    if m:
        L=int(m[1]); p=P(L,0)
        for k in range(1,L//2+1):
            for i in range(L-2*k+1): p.clause(p.lit([(i+a,1) for a in range(k)]+[(i+k+a,-1) for a in range(k)],NE))
        return p
    m=g(r'length (\d+) 0\.\.n arrays least squares fitting to a zero slope straight line',nm)
    if m: L=int(m[1]); p=P(L,0); p.eq([(i,2*i-L+1) for i in range(L)]); return p
    m=g(r'(\d+) ?X ?(\d+) 0\.\.n (symmetric |zero-diagonal )?arrays with (.*?)\.?$',nm)
    if m and m[1]==m[2]:
        N=int(m[1]); t=m[4]; ix={}
        for i in range(N):
            for j in range(N):
                if m[3]=='symmetric ' and j<i: ix[i,j]=ix[j,i]; continue
                if m[3]=='zero-diagonal ' and i==j: continue
                ix[i,j]=len(set(ix.values()))
        p=P(len(set(ix.values())),0); row=lambda i,s=1:[(ix[i,j],s) for j in range(N) if (i,j) in ix]; col=lambda j,s=1:[(ix[i,j],s) for i in range(N) if (i,j) in ix]
        if t=='row and column sums equal' :
            for i in range(1,N): p.eq(row(i)+row(0,-1))
            for i in range(N): p.eq(col(i)+row(0,-1))
        elif t=='corresponding row and column sums equal':
            for i in range(N): p.eq(row(i)+col(i,-1))
        elif t=='row and column sums one greater than the previous row and column':
            for i in range(1,N): p.eq(row(i)+row(i-1,-1),0,-1); p.eq(col(i)+col(i-1,-1),0,-1)
        else:
            q=g(r'^all rows summing to (\d+)\*n$',t)
            if not q or m[3]!='symmetric ': return None
            for i in range(N): p.eq(row(i),-int(q[1]))
        return p
    m=g(r'strings of numbers x\(i=1\.\.(\d+)\) in 0\.\.n with [sS]um(?:_\{i=1\.\.\d+\})? i(\^\d+)?\*x\(i\) (?:equal to|=) n\*(\d+)|strings of numbers x\(i=1\.\.(\d+)\) in 0\.\.n with sum i(\^\d+)?\*x\(i\) equal to (\d+)\*n',nm)
    if m:
        L=int(m[1] or m[4]); e=int((m[2] or m[5] or '^1')[1:]); k=int(m[3] or m[6]); p=P(L,0); p.eq([(i,(i+1)**e) for i in range(L)],-k); return p
    m=g(r'(\d+)X(\d+)X\d+ triangular 0\.\.n arrays with every horizontal row (nondecreasing and )?having the same average value',nm.replace(' X ','X'))
    if m:
        N=int(m[1]); ix={(i,j):i*(i+1)//2+j for i in range(N) for j in range(i+1)}; p=P(len(ix),0)
        for i in range(1,N): p.eq([(ix[i,j],1) for j in range(i+1)]+[(0,-(i+1))])
        if m[3]:
            for i in range(1,N):
                for j in range(i): p.clause(p.lit([(ix[i,j],1),(ix[i,j+1],-1)],LE))
        return p
    m=g(r'(\d+)X(\d+) 0\.\.n matrices with row and column 1\.\.\d+ having sum <= i\*n',nm)
    return None
def pdiv(a,b):
    a=a[:]; q=[0]*(len(a)-len(b)+1)
    for i in range(len(a)-len(b),-1,-1):
        c=a[i+len(b)-1]
        if c%b[-1]: return None
        c//=b[-1]; q[i]=c
        for j,x in enumerate(b): a[i+j]-=c*x
    return q if not any(a) else None
_phi={}
def phi(j):
    if j not in _phi:
        a=[-1]+[0]*(j-1)+[1]
        for d in range(1,j):
            if j%d==0: a=pdiv(a,phi(d))
        _phi[j]=a
    return _phi[j]
def multQ(Q,j):
    k=0
    while len(Q)>=len(phi(j)):
        q=pdiv(Q,phi(j))
        if q is None: break
        Q=q; k+=1
    return k
def call(txt,lim):
    try: r=subprocess.run(['nice','-n','10',F+'/engB'],input=txt,capture_output=True,text=True,timeout=lim); return r.stdout.split()
    except subprocess.TimeoutExpired: return ['','TIMEOUT']
def process(d,p,limR,limC):
    s=sp[d['id']]; off=int(s[1]); terms=list(map(int,s[2].split(','))); cl=parseclaims(d,off,terms); sh=p.strict; nu=0
    if p.D: D=dict(p.D); dim=p.m+1; info='heights 1,2'
    else:
        o=call(p.text(d['id'],'rays'),limR)
        if o[1:2]!=['OK']: return [('OPEN',c,'ray enumeration: '+' '.join(o[1:3]),0,0,'') for c in cl]
        i=o.index('e'); D={int(x.split(':')[0]):int(x.split(':')[1]) for x in o[i+1:]}; dim=int(o[3]); nu=ceil(Fraction(int(o[5]),int(o[6]))); info=f'dim {dim}, nu {nu}'
    degD=sum(e*(len(phi(j))-1) for j,e in D.items()); plan=[]; nmax=0
    for c in cl:
        if c[0]=='rec': r=max(c[1]); Q=[1]+[-c[1].get(i,0) for i in range(1,r+1)]; N=c[2]
        else: g=max(c[1]); r=g+1; Q=[(-1)**i*comb(r,i) for i in range(r+1)]; N=c[2]+r
        dg=sum((len(phi(j))-1)*min(e,multQ(Q,j)) for j,e in D.items()); L1=r+nu+degD-dg; top=max(L1,N+sh+degD-dg-1,N+sh); plan.append((c,Q,r,N,top)); nmax=max(nmax,top)
    nmax=max(nmax,min(off+len(terms)-1,off+7)+sh)
    o=call(p.text(d['id'],'count',nmax),limC)
    if len(o)!=nmax+2: return [('OPEN',c,f'deg D={degD}, needs n up to {nmax-sh}: '+' '.join(o[1:2] if len(o)<4 and not o[-1].isdigit() else ['TIMEOUT']),0,0,'') for c in cl]
    A=[p.mult*int(x) for x in o[1:]]; a=lambda n:A[n+sh]; chk=[(off+i,x) for i,x in enumerate(terms) if off+i+sh<len(A)]; mat=sum(a(n)==x for n,x in chk); res=[]
    for c,Q,r,N,top in plan:
        bad=[L-sh for L in range(N+sh,top+1) if sum(Q[i]*A[L-i] for i in range(r+1) if L>=i)!=0]
        if c[0]=='poly': bad+=[n for n in range(c[2],c[2]+r) if n+sh<len(A) and polyval(c[1],n)!=a(n)]
        st='MODEL_MISMATCH' if mat!=len(chk) or mat<4 else 'FALSE' if bad else 'PROVED'
        res.append((st,c,f'arrangement of {len(p.F)} linear forms ({info}); generating function has denominator of degree {degD} (cyclotomic exponents {D}); exact counts a(0..{top-sh})',len(chk),mat,f'first failure at n={min(bad)}' if bad else '' if st!='MODEL_MISMATCH' else str([int(x) for x in A[:8]])))
    return res
if __name__=='__main__':
    tot=float(sys.argv[1]); limR=float(sys.argv[2]); limC=float(sys.argv[3]); part=int(sys.argv[4]); parts=int(sys.argv[5]); rx=sys.argv[6] if len(sys.argv)>6 else '.'
    out=S+'/out/mass/hardin_polynomials.jsonl'; done={}; 
    if os.path.exists(out):
        for l in open(out): e=json.loads(l); done[e['id']]=e['status']
    todo=[]
    for d in R:
        if done.get(d['id']) in('PROVED','FALSE') or not re.search(rx,d['name']): continue
        try: p=build(d['name'])
        except Exception as ex: print('BUILD',d['id'],ex); continue
        if p: todo.append((d,p))
    todo.sort(key=lambda x:(x[1].m,len(x[1].F))); todo=todo[part::parts]; print(len(todo),'to do',flush=True); T=time.time()
    for d,p in todo:
        if time.time()-T>tot: print('out of time'); break
        t0=time.time(); res=process(d,p,limR,limC)
        for st,c,me,nc,ma,note in res:
            print(d['id'],st,p.m,me[:150],note[:90],round(time.time()-t0,1),flush=True)
            if st in('PROVED','FALSE'): open(out,'a').write(json.dumps(dict(id=d['id'],family='hardin_polynomials',status=st,claim=c[3],basis='NAME: '+d['name'],method=me,terms_checked=nc,terms_matched=ma,note=note))+'\n')
