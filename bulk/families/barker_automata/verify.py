import json,re,sys,collections
from alg import *; from claims import *
W='/tmp/claude-0/s/009328173979/scratchpad/tm/fam/barker_automata/'; OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/barker_automata.jsonl'
def load(f):
    d={}
    for l in open(W+f):
        j=json.loads(l); d[j['rule']]=j
    return d
C1=load('c1.jsonl'); C2=load('c2.jsonl')
def z1(c,k): return fac(c,k)
def model(name,rule):
    """returns (sequence generator list, D, degree bound, basis, certificate text) or None"""
    if 'dimensional' in name:
        c=C2.get(rule); 
        if not c or not c['P']: return None
        P,K=c['P'],c['K']; K1=max(K,1); cnt=c['cnt']; bg=any(c['bg']); cert=f'2D box certificate P={P}, K={K} on [0,{c["B"]})^3'
        if 'x-axis' in name:
            w=2 if name.startswith('Decimal') else 10
            if 'from the left edge' in name: seq=[int(s[::-1],w) for s in c['ax']]
            else: seq=[int(s,w) for s in c['ax']]
            D=pmul(fac(1,P),fac(w**P,P)); b=2*(K1+P-1)
            if 'or from the origin' in name and any(int(s,w)!=int(s[::-1],w) for s in c['ax']): return None
        elif 'diagonal' in name:
            w=2 if name.startswith('Decimal') else 10
            if 'from the corner to the origin' in name: seq=[int(s[::-1],w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(1,P)); DB=pmul(fac(w*w,2),fac(w,2))
            else: seq=[int(s,w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(w**P,P)); DB=pmul(fac(1,2),fac(w,2))
            if 'or of the corner' in name and any(int(s,w)!=int(s[::-1],w) for s in c['dg']): return None
            b=3*(K1+P-1)
            if bg: b=max(b+len(DB)-1,len(D)-1+len(DB)-2); D=pmul(D,DB)
        else:
            D=prod(fac(1,2*P),fac(1,P),fac(1,P)); b=4*(K1+P-1)
            if bg: b=max(b+6,len(D)-1+5); D=pmul(D,ppow([1,0,-1],3))
            if name.startswith('Number of active'):
                if 'stage 2^n-1' in name: seq=('pow',cnt)
                else: seq=cnt
            elif name.startswith('Partial sums'):
                s=0; seq=[]
                for v in cnt: s+=v; seq.append(s)
                D=pmul(D,[1,-1])
            elif name.startswith('First differences'): seq=[cnt[i+1]-cnt[i] for i in range(len(cnt)-1)]; b=max(b,len(D)-1)
            else: return None
        return seq,D,b,cert
    c=C1.get(rule)
    if not c or not c['P']: return None
    P,K=c['P'],c['K']; K1=max(K,1); rows=c['rows']; cert=f'1D box certificate P={P}, K={K} on [0,{c["B"]})^2'
    w=2 if name.startswith('Decimal') else 10
    if 'iddle column' in name:
        mid=[int(r[len(r)//2]) for r in rows]
        if name.startswith('Middle'): return mid,fac(1,P),K1+P-1,cert
        s=0; seq=[]
        for v in mid: s=s*w+v; seq.append(s)
        return seq,pmul(fac(1,P),[1,-w]),K1+P-1,cert
    if 'representation of' in name: 
        return [int(r,w) for r in rows],prod(fac(1,P),fac(w**P,P),fac(w**(2*P),P)),3*P+2*(K1-1)-0,cert
    on=[r.count('1') for r in rows]; off=[r.count('0') for r in rows]
    x=off if 'OFF' in name else on; D=pmul(fac(1,P),fac(1,P)); b=2*(K1+P-1)
    if name.startswith('Total number'):
        s=0; seq=[]
        for v in x: s+=v; seq.append(s)
        return seq,pmul(D,[1,-1]),b,cert
    if name.startswith('Number of O'): return x,D,b,cert
    return None
def powmodel(cnt,D,b):
    """c(m) for m=2^n-1: exact rational g.f. of s(n)=c(2^n-1)"""
    N=trim(pmul(cnt[:b+1],D)[:b+1]); a=series(N,D,len(cnt)); assert a==cnt
    # period of the quasi polynomial: smallest q with (1-z^q)^3 clearing
    for q in range(1,61):
        Q=pdivmod_low(pmul(N,ppow(fac(1,q),3)),D)
        if Q is not None: break
    else: return None
    m0=max(len(Q)-3*q,0) # for m>=m0 c(m) is a polynomial of degree<=2 on every class mod q
    aa=series(N,D,m0+3*q+q+5); poly={}
    for r in range(q):
        m=m0+((r-m0)%q); p=[(m+i*q,Fr(aa[m+i*q])) for i in range(3)]; poly[r]=p
    def c(m):
        if m<len(aa): return Fr(aa[m])
        p=poly[m%q]; s=Fr(0)
        for i in range(3):
            t=p[i][1]
            for j in range(3):
                if i!=j: t=t*Fr(m-p[j][0],p[i][0]-p[j][0])
            s+=t
        return s
    n0=0
    while 2**n0-1<m0: n0+=1
    # 2^n mod q is periodic with period T for n>=e, q=2^e*odd
    e=0; o=q
    while o%2==0: o//=2; e+=1
    T=1
    while pow(2,T,o)!=1%o: T+=1
    n1=max(n0,e); DD=prod(fac(1,T),fac(2**T,T),fac(4**T,T)); bb=n1+3*T
    seq=[c(2**n-1) for n in range(bb+40)]; seq=[int(v) if v.denominator==1 else v for v in seq]
    return seq,DD,bb
if __name__=='__main__':
    st=collections.Counter(); out=open(OUT,'w'); openl=[]; cs=collections.Counter(); unp=collections.Counter()
    for l in open(W+'entries.jsonl'):
        e=json.loads(l); m=re.search(r'Rule (\d+)',e['name'],re.I)
        if not m or 'Eventual' in e['name']: openl.append((e['id'],'other',e['name'][:80])); st['OTHER']+=1; continue
        rule=int(m.group(1)); mod=model(e['name'],rule); 
        if mod is None: openl.append((e['id'],rule,e['name'][:60])); st['NOCERT']+=1; continue
        seq,D,b,cert=mod
        if seq[0]=='pow':
            pm=powmodel(seq[1],D,b)
            if pm is None: st['NOPOW']+=1; continue
            seq,D,b=pm; cert+='; quasi-polynomial evaluated at 2^n-1'
        if b+5>len(seq): st['SHORT']+=1; openl.append((e['id'],rule,'short')); continue
        off=e['off']; terms=[int(t) for t in e['terms'] if t]
        N=trim(pmul(seq[:b+1],D)[:b+1]); full=series(N,D,max(len(seq),len(terms)))
        if full[:len(seq)]!=seq: st['INCONSISTENT']+=1; print('!!! inconsistent',e['id'],rule); continue
        mt=0
        if off!=0: print('offset',off,e['id'],e['name'][:70])
        sq=full if off==0 else full
        while mt<len(terms) and sq[mt]==terms[mt]: mt+=1
        if mt<len(terms): st['MISMATCH']+=1; print('mismatch',e['id'],rule,mt,len(terms),e['name'][:80],terms[:8],sq[:8]); continue
        if off: N=[0]*off+N; b+=off
        res=[]
        for x in e['lines']:
            for cl in parse_claims(x):
                if cl[0]=='?': unp[cl[1]]+=1; res.append({'text':x,'status':'NOT CHECKED','note':cl[1]}); continue
                s,note=check(cl,N,D,off,b); res.append({'text':x,'status':s if s!='?' else 'NOT CHECKED','note':note}); cs[(cl[0],s)]+=1
        pr=[r for r in res if r['status']=='PROVED']; fl=[r for r in res if r['status']=='FALSE']
        s='PROVED' if pr else ('FALSE' if fl else 'OPEN'); st[s]+=1
        if fl: print('FALSE',e['id'],e['name'][:60],[(r['text'],r['note']) for r in fl])
        out.write(json.dumps({'id':e['id'],'family':'barker_automata','status':s,'claim':' || '.join(r['text'] for r in (pr or fl)),'basis':'NAME (cellular automaton simulated from the definition)','method':cert,'terms_checked':len(terms),'terms_matched':mt,'note':'; '.join(f"{r['status']}: {r['text']} [{r['note']}]" for r in res if r['status']!='PROVED'),'claims':res})+'\n')
    print(st); print(cs); print(unp.most_common(40)); json.dump(openl,open(W+'open.json','w'))
