# Conjectured recurrence as a consequence of an unconditional recurrence of the entry (Ore algebra over Q(n))
import sys, re, json, time
from main import *
from cand import CONJ
def rfp(p):  # fmpq_poly -> RF in n
    if p==0: return RF(Z0,Z1)
    return mk(fmpz_poly([int(c) for c in p.numer().coeffs()]),fmpz_poly([int(p.denom())]))
def sh(r,k): # n -> n+k
    return mk(r.n(fmpz_poly([k,1])),r.d(fmpz_poly([k,1])))
class Mod:
    """a(n) = sum_{i=1..r} c_i(n) a(n-i) + g(n), basis a(n-1..n-r), 1"""
    def __init__(s,c,g): s.c=c; s.g=g; s.r=len(c)
    def shift(s,v):   # v(n) -> v(n+1): a(n-i) -> a(n-i+1)
        r=s.r; z=RF(Z0,Z1); w=[sh(x,1) for x in v]; out=[z]*(r+1)
        # a(n-1)->a(n) expressed; a(n-i)->a(n-i+1)
        for i in range(1,r): out[i-1]=rf_add(out[i-1],w[i])
        for i in range(r): out[i]=rf_add(out[i],rf_mul(w[0],s.c[i]))
        out[r]=rf_add(rf_add(out[r],w[r]),rf_mul(w[0],s.g))
        return out
def introots(p):
    p=p if isinstance(p,fmpz_poly) else p
    return [int(-f[0]//f[1]) for f,e in p.factor()[1] if f.degree()==1 and int(f[0])%int(f[1])==0]
def prove(R,L,t,o):
    """R: known recurrence {k:p}, L: conjecture. t: terms from offset o. returns (n0, text) or None"""
    ks=[k for k in R if k is not None]; k0=min(ks); R={ (k-k0 if k is not None else None):p(fmpq_poly([k0,1])) for k,p in R.items()}
    r=max(k for k in R if k is not None)
    if r==0: return None
    lead=rfp(R[0]); z=RF(Z0,Z1)
    c=[rf_neg(rf_mul(rfp(R.get(i,fmpq_poly([0]))),rf_inv(lead))) for i in range(1,r+1)]
    g=rf_neg(rf_mul(rfp(R.get(None,fmpq_poly([0]))),rf_inv(lead)))
    M=Mod(c,g); valid=max([o+r]+[x+1 for x in introots(lead.n)])   # R solves for a(n) for n>=valid
    ls=[k for k in L if k is not None]; l0=min(ls); L2={(k-l0 if k is not None else None):p(fmpq_poly([l0,1])) for k,p in L.items()}
    K=max(k for k in L2 if k is not None)
    # b(m)= sum_k L2_k(m+K) a(m+K-k), index by a(m+j), j=K-k ; vectors in basis at n=m: a(m-1..m-r),1
    e=[z]*(r+1); e[0]=RF(Z1,Z1)
    vecs=[]; v=e
    for j in range(K+1):
        v=M.shift(v); vecs.append(v)      # a(m+j)
    b=[z]*(r+1)
    for k,p in L2.items():
        if k is None: b[r]=rf_add(b[r],rfp(p(fmpq_poly([K,1])))); continue
        q=rfp(p(fmpq_poly([K,1])))
        for i in range(r+1): b[i]=rf_add(b[i],rf_mul(q,vecs[K-k][i]))
    def val(m):   # b(m) from the data; conj at n=m+K
        s=fmpq(0)
        for k,p in L2.items():
            if k is None: s+=p(fmpq(m+K)); continue
            i=m+K-k-o
            if i<0 or i>=len(t): return None
            s+=p(fmpq(m+K))*t[i]
        return s
    # poles of anything used: recurrence for a(m+j) used at n=m+j >= valid  => m>=valid suffices
    if all(x.n==0 for x in b): start=valid; deg=0
    else:
        # recurrence for b
        rows=[b]; w=b; rel=None
        for J in range(1,r+2):
            w=M.shift(w); rows.append(w)
            # solve sum_{j<J} x_j rows[j] = rows[J]
            A=[[rows[j][i] for j in range(J)]+[rows[J][i]] for i in range(r+1)]
            piv=[]; rr=0
            for col in range(J):
                p=next((q for q in range(rr,r+1) if A[q][col].n!=0),None)
                if p is None: break
                A[rr],A[p]=A[p],A[rr]; iv=rf_inv(A[rr][col]); A[rr]=[rf_mul(iv,x) for x in A[rr]]
                for q in range(r+1):
                    if q!=rr and A[q][col].n!=0:
                        f=rf_neg(A[q][col]); A[q]=[rf_add(x,rf_mul(f,y)) for x,y in zip(A[q],A[rr])]
                piv.append(col); rr+=1
            else:
                if all(A[q][J].n==0 for q in range(rr,r+1)): rel=[A[j][J] for j in range(J)]; break
        if rel is None: return None
        J=len(rel)       # b(m+J)=sum rel_j(m) b(m+j) for m>=valid and no pole of rel
        rt=[x for q in rel for x in introots(q.d)]
        # the relation is an identity in Q(n); it holds at m when all denominators met are nonzero: verified on the vectors below
        start=max([valid]+[x+1 for x in rt])
        # also the components b(m) themselves must have no poles at m>=start
        bad=[x for row in rows for q in row for x in introots(q.d)]
        start=max([start]+[x+1 for x in bad]); deg=J
        for m in range(start,start+J):
            v=val(m)
            if v is None: return None
            if v!=0: return ('no',m+K+l0)
    bad=[x for row in ([b] if deg==0 else []) for q in row for x in introots(q.d)]
    # check directly the small m
    fails=[]
    for m in range(o,start):
        v=val(m)
        if v is None: return None
        if v!=0: fails.append(m+K+l0)
    n0=max([o+K+l0]+[f+1 for f in fails])
    # cross-check with all data
    cnt=0
    for m in range(o,o+len(t)):
        v=val(m)
        if v is None: break
        cnt+=1
        if (v!=0)!=((m+K+l0) in fails): return ('inconsistent',m+K+l0)
    return ('PROVED',n0,fails,cnt,deg)
def recs_of(a):
    r=D[a]; out=[]
    from writeout import inblock, CONJ as C2
    for tag in ('N','F'):
        for line in r.get(tag,[]):
            if C2.search(line) or CONJ.search(line) or inblock(r,tag,line): continue
            if 'a(n' not in line: continue
            tx=re.split(r'\bwith\b|\bfor\b|\bif\b|, a\(|, n\s*>|; a\(|\. ',norm(line))[0]
            try: p=parse_rec(tx)
            except Exception: p=None
            if p and max((abs(k) for k in p[0] if k is not None),default=0)<=12: out.append((tag,line,p[0],p[1]))
    return out
if __name__=='__main__':
    ids=[l.strip() for l in open(sys.argv[1])]; out=open(sys.argv[2],'w'); t0=time.time()
    for a in ids:
        if time.time()-t0>float(sys.argv[3]): break
        o=int(re.match(r'-?\d+',D[a]['O'][0]).group()); t=terms(D[a]); ser.setcap(40); fresh()
        cs=[]
        for nm,txt in pool[a]:
            try: p=parse_rec(txt)
            except Exception: p=None
            if p: cs.append((txt,p[0],p[1]))
        res=[]
        for tag,line,R,rt in recs_of(a):
            # terms must satisfy R from some point on: check
            ks=[k for k in R if k is not None]; K=max(ks); k0=min(ks)
            f=lambda m: fmpq(t[m-o]) if 0<=m-o<len(t) else None
            chk=[]; 
            for n in range(o+K,o+len(t)+k0):
                s=sum((p(fmpq(n))*f(n-k) for k,p in R.items() if k is not None),fmpq(0))+(R[None](fmpq(n)) if None in R else 0)
                chk.append((n,s==0))
            if len(chk)<5: continue
            badn=[n for n,q in chk if not q]
            if badn and badn[-1]>o+K+3: continue
            for i,(txt,L,lt) in enumerate(cs):
                if any(q[0]==i and q[1][0]=='PROVED' for q in res): continue
                signal.setitimer(signal.ITIMER_REAL,4)
                try:
                    oo=o if not badn else badn[-1]-K+1
                    pr=prove(R,L,t[oo-o:],oo)
                except (TO,ZeroDivisionError,StopIteration,Fail) as e: pr=None
                finally: signal.setitimer(signal.ITIMER_REAL,0)
                if pr: res.append((i,pr,tag,line,rt,badn,oo))
        for i,pr,tag,line,rt,badn,oo in res:
            print(a,pr[:3],pr[4:] if len(pr)>4 else '',tag,rt[:80],'|',cs[i][2][:80])
        out.write(json.dumps({'id':a,'res':[{'txt':cs[i][0],'rec':cs[i][2],'st':pr[0],'n0':pr[1],'fails':pr[2] if len(pr)>2 else None,'deg':pr[4] if len(pr)>4 else None,'tag':tag,'line':line,'used':rt,'badn':badn,'oo':oo,'nt':len(t)} for i,pr,tag,line,rt,badn,oo in res]})+'\n'); out.flush()
