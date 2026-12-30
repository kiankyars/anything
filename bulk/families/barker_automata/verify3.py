import itertools
from cones import *
st=collections.Counter()
def emit(out,e,seq,D,b,cert):
    terms=[int(t) for t in e['terms'] if t]; off=e['off']
    if b+5>len(seq): st['short']+=1; print('short',e['id'],b,len(seq)); return
    N=trim(pmul(seq[:b+1],D)[:b+1]); full=series(N,D,max(len(seq),len(terms)))
    if full[:len(seq)]!=seq: print('!!! inconsistent',e['id']); st['incons']+=1; return
    mt=0
    while mt<len(terms) and full[mt]==terms[mt]: mt+=1
    if off or mt<len(terms): print('mismatch',e['id'],mt,e['name'][:60],terms[:8],full[:8],off); st['mismatch']+=1; return
    res=[]
    for x in e['lines']:
        for cl in parse_claims(x):
            if cl[0]=='?': res.append({'text':x,'status':'NOT CHECKED','note':cl[1]}); continue
            s,note=check(cl,N,D,off,b); res.append({'text':x,'status':s if s!='?' else 'NOT CHECKED','note':note})
    pr=[r for r in res if r['status']=='PROVED']; fl=[r for r in res if r['status']=='FALSE']; s='PROVED' if pr else ('FALSE' if fl else 'OPEN'); st[s]+=1
    if fl: print('FALSE',e['id'],e['name'][:60],[(r['text'],r['note']) for r in fl])
    out.write(json.dumps({'id':e['id'],'family':'barker_automata','status':s,'claim':' || '.join(r['text'] for r in (pr or fl)),'basis':'NAME (cellular automaton simulated from the definition)','method':cert,'terms_checked':len(terms),'terms_matched':mt,'note':'; '.join(f"{r['status']}: {r['text']} [{r['note']}]" for r in res if r['status']!='PROVED'),'claims':res})+'\n'); out.flush()
def fan2(A,rays,get,box,Pmax):
    P,K=1,0
    for g,h in zip(rays,rays[1:]):
        r=cone_period(A,(g,h),get,box,Pmax)
        if not r: return None
        P=lcm(P,r[0]); K=max(K,r[1])
    return P,K
def fanseq(rays,P,K,weight):
    K1=max(K,1); D=[1]
    for g in rays: D=pmul(D,fac(weight(g)**P,P*g[0]))
    return D,len(D)-1+(K1-1)*max(g[0]+h[0] for g,h in zip(rays,rays[1:]))
if __name__=='__main__':
    ent={}
    for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
    byr=collections.defaultdict(list); 
    for a,r,t in json.load(open(W+'open.json')):
        if r!='other': byr[(2 if 'dimensional' in ent[a]['name'] else 1,r)].append(ent[a])
    out=open(W+'part3.jsonl','w')
    for (dim,rule),es in sorted(byr.items()):
        if dim==1:
            f=W+f'aut1/{rule}.json'
            if not os.path.exists(f): st['noaut']+=len(es); continue
            A=json.load(open(f)); rows=C1[rule]['rows']; get=lambda p:int(rows[p[0]][p[0]+p[1]]); fr=None
            for m in(2,3,4):
                F=farey(m); rays=[(q,-p,0) for p,q in reversed(F)]+[(q,p,0) for p,q in F if p]
                fr=fan2(A,rays,get,30,8)
                if fr: break
            print('1D rule',rule,'fan order',m,'period',fr)
            if not fr: st['nofan']+=len(es); continue
            P,K=fr; K1=max(K,1); cert=f'digit automaton ({A["Q"]} states) proved for the whole pattern; eventually periodic on the cones of the Farey fan of order {m} with P={P}, K={K}, proved from the automaton'
            for e in es:
                name=e['name']; w=2 if name.startswith('Decimal') else 10
                if 'iddle column' in name:
                    mid=[int(r[len(r)//2]) for r in rows]; 
                    if name.startswith('Middle'): emit(out,e,mid,fac(1,P),K1+P-1,cert); continue
                    s=0; seq=[]
                    for v in mid: s=s*w+v; seq.append(s)
                    emit(out,e,seq,pmul(fac(1,P),[1,-w]),K1+P-1,cert); continue
                if 'representation of' in name: D,b=fanseq(rays,P,K,lambda g:w**(g[0]-g[1])); emit(out,e,[int(r,w) for r in rows],D,b,cert); continue
                x=[r.count('0' if 'OFF' in name else '1') for r in rows]; D,b=fanseq(rays,P,K,lambda g:1)
                if name.startswith('Total'): x=list(itertools.accumulate(x)); D=pmul(D,[1,-1])
                emit(out,e,x,D,b,cert)
        else:
            f=W+f'aut/{rule}.json'
            if not os.path.exists(f): st['noaut2']+=len(es); continue
            A=json.load(open(f)); c=C2[rule]; axe=[e for e in es if 'x-axis' in e['name']]
            cn=[e for e in es if re.match(r'(Number of active|Partial sums|First diff)',e['name']) and 'stage 2^n-1' not in e['name']]
            if axe:
                fr=None
                for m in(2,3,4):
                    rays=[(q,p,0) for p,q in farey(m)]; fr=fan2(A,rays,lambda p:int(c['ax'][p[0]][p[1]]),30,8)
                    if fr: break
                print('2D axis',rule,'fan',m,fr)
                if fr:
                    P,K=fr; cert=f'digit automaton ({A["Q"]} states) proved for the whole pattern; axis eventually periodic on the cones of the Farey fan of order {m} with P={P}, K={K}, proved from the automaton'
                    for e in axe:
                        w=2 if e['name'].startswith('Decimal') else 10
                        if 'from the left edge' in e['name']: D,b=fanseq(rays,P,K,lambda g:w**g[1]); seq=[int(s[::-1],w) for s in c['ax']]
                        else: D,b=fanseq(rays,P,K,lambda g:w**(g[0]-g[1])); seq=[int(s,w) for s in c['ax']]
                        emit(out,e,seq,D,b,cert)
                else: st['nofan-axis']+=len(axe)
            if cn: # counts: fans of the octant
                O,E,G,M=(1,0,0),(1,1,0),(2,1,1),(2,1,0); G2=(3,1,1) # O+G
                def get(p): return ev(A,0,*p)
                fans={'one':[(O,E,G)],'x=n/2':[(O,M,G),(M,E,G)],'OG':[(O,E,G2),(G2,E,G)],'x=n/2,O+G':[(O,M,G2),(G2,M,G),(M,E,G)]}
                fr=None
                for nm,cones in fans.items():
                    P,K=1,0; ok=True
                    for cc in cones:
                        r=cone_period(A,cc,get,16,6)
                        if not r: ok=False; break
                        P=lcm(P,r[0]); K=max(K,r[1])
                    if ok: fr=(P,K); break
                print('2D count',rule,nm,fr)
                if not fr: st['nofan-count']+=len(cn); continue
                P,K=fr; K1=max(K,1); L=1
                for cc in cones:
                    for g in cc: L=lcm(L,g[0])
                D=ppow(fac(1,L*P),3); mx=max(sum(g[0] for g in cc) for cc in cones); b=len(D)-1+(K1-1)*mx
                if any(c['bg']): D=pmul(D,ppow([1,0,-1],3)); b+=6
                cert=f'digit automaton ({A["Q"]} states) proved for the whole pattern; eventually periodic on unimodular cones (fan "{nm}") with P={P}, K={K}, proved from the automaton'
                cnt=c['cnt']
                for e in cn:
                    if e['name'].startswith('Number'): emit(out,e,cnt,D,b,cert)
                    elif e['name'].startswith('Partial'): emit(out,e,list(itertools.accumulate(cnt)),pmul(D,[1,-1]),b,cert)
                    else: emit(out,e,[cnt[i+1]-cnt[i] for i in range(len(cnt)-1)],D,max(b,len(D)-1),cert)
    print(st)
