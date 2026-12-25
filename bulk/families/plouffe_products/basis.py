import sys,json,re,collections
sys.path.insert(0,'.')
from qp import *
POOL='/tmp/claude-0/s/009328173979/scratchpad/pools/plouffe.tsv'
ALL='/tmp/claude-0/s/009328173979/scratchpad/oeis/all.jsonl'
def load():
    pool=collections.OrderedDict()
    for l in open(POOL):
        a,n,t=l.rstrip('\n').split('\t')[:3]
        pool.setdefault(a,[n,[]])[1].append(t)
    seqs=set()
    for a,(n,ts) in pool.items():
        for t in ts:
            m=re.search(r'Equals Sum_\{[^}]*\}\s*(A\d{6})\(',t)
            if m: seqs.add(m[1])
            elif re.search(r'a\([nk]\)',t): seqs.add(a)
    return pool,seqs
def terms(e):
    s=''.join(e.get('S',[])+e.get('T',[])+e.get('U',[]))
    return [int(x) for x in s.replace(' ','').split(',') if x not in('','-')]
def check(q,T,off):
    """q: QP. returns (matched, shift) shift = exponent of first listed term minus offset"""
    C,s,N,c=periodic(q)
    n=len(T)
    lead=next((i for i,t in enumerate(T) if t!=0),None)
    if lead is None or s.denominator!=1: return None
    s=int(s)
    # coefficient of x^(s+j)=ser[j]; listed term i has index off+i; want x^(off+i+shift)
    shift=(s-(off+lead)) if True else 0
    ser=series(C,N,c,n-lead)
    if ser[:n-lead]==T[lead:]:
        return shift
    return None
def find(e):
    T=terms(e); off=int(e.get('O',['0'])[0].split(',')[0])
    lines=[('N',l) for l in e.get('N',[])]+[('F',l) for l in e.get('F',[])]+[('C',l) for l in e.get('C',[])]
    best=None
    for tag,l in lines:
        if FLAG.search(l): continue
        L=re.sub(r'\s+',' ',l).strip()
        tries=[]
        for pat,fn in WORDS:
            m=re.match(pat,L)
            if m and fn and tag=='N':
                try: tries.append(fn(m))
                except Exception: pass
        if tag=='N':
            try:
                r=sqform(L)
                if r: tries.append(r)
            except Exception: pass
        eu=euler(L)
        if eu:
            N,c=eu; p={}
            for n in range(1,N+1):
                if c[n]: p[(F(n%N),F(N))]=c[n]
            lead=next((i for i,t in enumerate(T) if t!=0),0)
            tries.append(QP(T[lead],off+lead,p))
        for p,k in candidates(L):
            try:
                q=parse_expr(p)
                tries.append(scale(q,1/k))
                if k!=1: tries.append(q)
            except Exception as ex: pass
        for q in tries:
            try: sh=check(q,T,off)
            except Exception as ex: continue
            if sh is None: continue
            C,s,N,c=periodic(q); r=etaq(N,c)
            rec=dict(tag=tag,line=L,C=str(C),s=str(s),N=N,c=[str(x) for x in c],eta={str(d):str(v) for d,v in r.items()} if r is not None else None,shift=sh,off=off,nt=len(T))
            if sh==0 and r is not None: return rec
            if best is None or (best['eta'] is None and r is not None) or (best['shift']!=0 and sh==0 and r is not None): best=rec
    return best
if __name__=='__main__':
    pool,seqs=load()
    ents={}
    need=set(seqs)|set(pool)
    for l in open(ALL):
        a=l[2:9]
        if a in need:
            x=json.loads(l); ents[x[0]]=x[1]
    json.dump(ents,open('entries.json','w'))
    out={};miss=[]
    for a in sorted(seqs):
        if a not in ents: miss.append(a); continue
        try: r=find(ents[a])
        except Exception as ex: r=None
        if r: out[a]=r
        else: miss.append(a)
    json.dump(out,open('basis.json','w'))
    print(len(seqs),'sequences; basis found',len(out),'missing',len(miss))
    print('shift!=0:',sum(1 for r in out.values() if r['shift']!=0),'noneta:',sum(1 for r in out.values() if r['eta'] is None))
    for a in miss: print(a,(ents.get(a,{}).get('N',['?'])[0])[:150])
