import json,re,sys,collections,os
from alg import *; from claims import *; from verify import load,W,C1,C2
def ev(A,q,n,x,y):
    dl=A['delta']
    while n!=0 or x not in(0,-1) or y not in(0,-1): q=dl[q][(n&1)|((x&1)<<1)|((y&1)<<2)]; n>>=1; x>>=1; y>>=1
    return A['tau'][q][(1 if x else 0)|(2 if y else 0)]
def prove_equal(A,F1,F2,nv,limit=400000):
    """prove Y(F1(u))=Y(F2(u)) for all u in N^nv; F=((coefs,const) for n,x,y). Exhaustive exploration of reachable (state,carries) pairs."""
    dl=A['delta']; cf=[f[0] for f in F1]+[f[0] for f in F2]
    st=(0,)+tuple(f[1] for f in F1)+(0,)+tuple(f[1] for f in F2); seen={st}; todo=[st]
    digs=[[(i>>j)&1 for j in range(nv)] for i in range(1<<nv)]
    add=[[sum(c*d for c,d in zip(cc,dd)) for cc in cf] for dd in digs]
    while todo:
        s=todo.pop()
        if ev(A,s[0],s[1],s[2],s[3])!=ev(A,s[4],s[5],s[6],s[7]): return False
        for ad in add:
            a=s[1]+ad[0];b=s[2]+ad[1];c=s[3]+ad[2];a2=s[5]+ad[3];b2=s[6]+ad[4];c2=s[7]+ad[5]
            t=(dl[s[0]][(a&1)|((b&1)<<1)|((c&1)<<2)],a>>1,b>>1,c>>1,dl[s[4]][(a2&1)|((b2&1)<<1)|((c2&1)<<2)],a2>>1,b2>>1,c2>>1)
            if t not in seen:
                seen.add(t); todo.append(t)
                if len(seen)>limit: return None
    return True
def find_period(Z,B,Pmax=24):
    """smallest P, then K, with Z periodic on box [0,B)^2 in both coordinates"""
    for P in range(1,Pmax+1):
        k=0
        for v in range(B-P-1,-1,-1):
            if any(Z[v][c]!=Z[v+P][c] or Z[c][v]!=Z[c][v+P] for c in range(B)): k=v+1; break
        if k+2*P<=B: return P,k
    return None
def axis_cert(A,c):
    B=100; Z=[[int(c['ax'][b+C][b]) for C in range(B)] for b in range(B)]
    r=find_period(Z,B)
    if not r: return None
    P,K=r
    # n=B+C, x=B, y=0
    a=prove_equal(A,(((1,1),K+P),((1,0),K+P),((0,0),0)),(((1,1),K),((1,0),K),((0,0),0)),2)
    b=prove_equal(A,(((1,1),K+P),((1,0),0),((0,0),0)),(((1,1),K),((1,0),0),((0,0),0)),2)
    return (P,K) if a and b else None
def diag_cert(A,c):
    B=80; Z=[[int(c['dg'][2*a+C][a]) for C in range(B)] for a in range(B)]
    r=find_period(Z,B)
    if not r: return None
    P,K=r
    a=prove_equal(A,(((2,1),2*(K+P)),((1,0),K+P),((1,0),K+P)),(((2,1),2*K),((1,0),K),((1,0),K)),2)
    b=prove_equal(A,(((2,1),K+P),((1,0),0),((1,0),0)),(((2,1),K),((1,0),0),((1,0),0)),2)
    return (P,K) if a and b else None
def powcounts(A,c):
    """S_k=sum_{-2^k<=x,y<2^k} Y(2^k-1,x,y)= u M^k v, lumped exactly"""
    dl=A['delta']; Q=A['Q']; tau=A['tau']; reach={0}; todo=[0]
    while todo:
        q=todo.pop()
        for d in(1,3,5,7):
            r=dl[q][d]
            if r not in reach: reach.add(r); todo.append(r)
    R=sorted(reach); cl={q:sum(tau[q]) for q in R}
    while True:
        sg={q:(cl[q],tuple(sorted(cl[dl[q][d]] for d in(1,3,5,7)))) for q in R}; ids={}
        for q in R: ids.setdefault(sg[q],len(ids))
        new={q:ids[sg[q]] for q in R}
        if len(ids)==len(set(cl.values())): break
        cl=new
    cl=new; m=len(set(cl.values())); rep={}
    for q in R: rep.setdefault(cl[q],q)
    T=[[cl[dl[rep[i]][d]] for d in(1,3,5,7)] for i in range(m)]; v=[sum(tau[rep[i]]) for i in range(m)]
    s0=cl[0]; bg=c['bg'][1]; dim=m+2; out=[]
    for k in range(2*dim+60):
        b=0 if k==0 else bg; out.append(v[s0]-(2**(k+2)-1)*b); v=[v[t[0]]+v[t[1]]+v[t[2]]+v[t[3]] for t in T]
    return out,dim
def check_reg(cl,a,dim,off):
    """a[n] satisfies some linear recurrence of order<=dim for n>=1; finite exact checks"""
    kind,data,st,par=cl
    if kind=='multi':
        for q in data:
            r=check_reg(q,a,dim,off)
            if r[0]!='PROVED': return r
        return 'PROVED',''
    if kind=='gf':
        if not data.d or not data.d[0]: return 'FALSE','no series'
        d0=data.d[0]; Dc=data.d; Nc=data.n; hi=max(len(Nc),len(Dc)+1)+dim+2
        if hi>=len(a): return '?','too few terms'
        for n in range(hi+1):
            v=sum(Dc[k]*a[n-k] for k in range(min(n,len(Dc)-1)+1)); w=Nc[n] if n<len(Nc) else 0
            if v!=w: return 'FALSE',f'first difference at coefficient n={n}'
        return 'PROVED',''
    if kind=='rec':
        c,const=data; r=max(c); s=st if st is not None else off+r
        hi=max(s,r+1)+dim+3
        if hi>=len(a) : return '?','too few terms'
        bad=[n for n in range(max(s,r),hi+1) if a[n]!=sum(v*a[n-k] for k,v in c.items())+const]
        if s<r: return 'FALSE','range'
        return ('PROVED','') if not bad else ('FALSE',f'fails at n={bad[:6]}')
    if kind=='closed':
        s=max(st if st is not None else off,off); hi=max(s,1)+2*(dim+data.order())+4
        if hi>=len(a): return '?','too few terms'
        for n in range(s,hi+1):
            if par is not None and n%2!=par: continue
            if data.ev(n).rat()!=a[n]: return 'FALSE',f'first failure at n={n}: true {a[n]}, formula {data.ev(n).rat()}'
        return 'PROVED',''
if __name__=='__main__':
    ent=[json.loads(l) for l in open(W+'entries.jsonl')]; todo=json.load(open(W+'open.json')); ids={a:r for a,r,t in todo if r not in('other',)}
    byr=collections.defaultdict(list)
    for e in ent:
        if e['id'] in ids and 'dimensional' in e['name']: byr[ids[e['id']]].append(e)
    st=collections.Counter(); out=open(W+'part2.jsonl','w'); left=[]
    for rule,es in sorted(byr.items()):
        f=W+f'aut/{rule}.json'
        if not os.path.exists(f): st['noaut']+=len(es); continue
        A=json.load(open(f)); c=C2[rule]; ax=dg=None; axd=dgd=False
        for e in es:
            name=e['name']; terms=[int(t) for t in e['terms'] if t]; off=e['off']; cert=f'digit automaton (base 2) with {A["Q"]} states proved for the whole pattern'
            if 'x-axis' in name:
                if not axd: ax=axis_cert(A,c); axd=True
                if not ax: st['noaxis']+=1; left.append((e['id'],rule,name[:50])); continue
                P,K=ax; K1=max(K,1); w=2 if name.startswith('Decimal') else 10
                seq=[int(s[::-1],w) for s in c['ax']] if 'from the left edge' in name else [int(s,w) for s in c['ax']]; D=pmul(fac(1,P),fac(w**P,P)); b=2*(K1+P-1); cert+=f'; axis periodic in (x, n-x) with P={P} from K={K} proved from the automaton'
            elif 'diagonal' in name:
                if not dgd: dg=diag_cert(A,c); dgd=True
                if not dg: st['nodiag']+=1; left.append((e['id'],rule,name[:50])); continue
                P,K=dg; K1=max(K,1); w=2 if name.startswith('Decimal') else 10
                if 'from the corner to the origin' in name: seq=[int(s[::-1],w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(1,P)); DB=pmul(fac(w*w,2),fac(w,2))
                else: seq=[int(s,w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(w**P,P)); DB=pmul(fac(1,2),fac(w,2))
                b=3*(K1+P-1)
                if any(c['bg']): b=max(b+len(DB)-1,len(D)-1+len(DB)-2); D=pmul(D,DB)
                cert+=f'; diagonal periodic in (x, n-2x) with P={P} from K={K} proved from the automaton'
            elif 'stage 2^n-1' in name:
                a,dim=powcounts(A,c); mt=0
                while mt<len(terms) and mt<len(a) and a[mt]==terms[mt]: mt+=1
                if off!=0 or mt<len(terms): print('pow mismatch',e['id'],rule,mt,a[:8],terms[:8]); st['mismatch']+=1; continue
                res=[]
                for x in e['lines']:
                    for cl in parse_claims(x):
                        if cl[0]=='?': res.append({'text':x,'status':'NOT CHECKED','note':cl[1]}); continue
                        s,note=check_reg(cl,a,dim,off); res.append({'text':x,'status':s if s!='?' else 'NOT CHECKED','note':note})
                cert+=f'; count at stage 2^n-1 = u M^n v (dimension {dim}), claims checked beyond the order bound'
                seq=None
            else: st['count']+=1; left.append((e['id'],rule,name[:60])); continue
            if seq is not None:
                if b+5>len(seq): st['short']+=1; left.append((e['id'],rule,'short')); continue
                N=trim(pmul(seq[:b+1],D)[:b+1]); full=series(N,D,max(len(seq),len(terms)))
                if full[:len(seq)]!=seq: print('!!! inconsistent',e['id'],rule); st['incons']+=1; continue
                mt=0
                while mt<len(terms) and full[mt]==terms[mt]: mt+=1
                if off or mt<len(terms): print('mismatch',e['id'],rule,mt); st['mismatch']+=1; continue
                res=[]
                for x in e['lines']:
                    for cl in parse_claims(x):
                        if cl[0]=='?': res.append({'text':x,'status':'NOT CHECKED','note':cl[1]}); continue
                        s,note=check(cl,N,D,off,b); res.append({'text':x,'status':s if s!='?' else 'NOT CHECKED','note':note})
            pr=[r for r in res if r['status']=='PROVED']; fl=[r for r in res if r['status']=='FALSE']; s='PROVED' if pr else ('FALSE' if fl else 'OPEN'); st[s]+=1
            if fl: print('FALSE',e['id'],name[:60],[(r['text'],r['note']) for r in fl])
            out.write(json.dumps({'id':e['id'],'family':'barker_automata','status':s,'claim':' || '.join(r['text'] for r in (pr or fl)),'basis':'NAME (cellular automaton simulated from the definition)','method':cert,'terms_checked':len(terms),'terms_matched':mt,'note':'; '.join(f"{r['status']}: {r['text']} [{r['note']}]" for r in res if r['status']!='PROVED'),'claims':res})+'\n'); out.flush()
    print(st); print(left)
