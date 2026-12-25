import sys,json,re,signal,time
sys.path.insert(0,'.')
from fractions import Fraction as F
import prove as P
from basis import load
OUT='/tmp/claude-0/s/009328173979/scratchpad/out/mass/plouffe_products.jsonl'
pool,seqs=load(); ents=json.load(open('entries.json')); B=json.load(open('basis.json'))
PROVEDTXT=re.compile(r'(conjecture|empirical|observation)[^.]{0,60}\b(is|are) (true|correct)|may be verified|\bproved\b|\bproof\b',re.I)
def already(e):
    for t,ls in e.items():
        for l in ls:
            if PROVEDTXT.search(l) and 'Plouffe' in ' '.join(ls) or re.search(r'(Plouffe.s|empirical).{0,40}(is|are) (true|correct)|may be verified',l,re.I): return True
    return False
class TO(Exception): pass
def h(s,f): raise TO()
signal.signal(signal.SIGALRM,h)
def parse_claim(t,a):
    """sequence-side claim -> (n0,kappa,extra_pow,rhs)"""
    m=re.match(r'^(?:Empirical|Conjecture)\s*:\s*Sum_\{\s*([nk])\s*>=\s*(-?\d+)\s*\}\s*a\(\1\)\s*/\s*exp\(\s*(?:\1\s*\*\s*Pi|Pi\s*\*\s*\1|(\d+)\s*\*\s*Pi\s*\*\s*\1)\s*\)\s*=\s*(.*)$',t)
    if not m: return None
    n0=int(m[2]); kap=int(m[3] or 1); r=m[4]
    r=re.split(r'\s*=\s*A\d{6}|\s*-\s*_|,\s*(?:validated|verified)|\.\s*-\s*Simon',r)[0].strip().rstrip('.').strip()
    return n0,kap,r
res=[]
def emit(d):
    res.append(d)
    with open(OUT,'a') as f: f.write(json.dumps(d)+'\n')
PART=int(sys.argv[1]); NP=int(sys.argv[2])
DONE=set()
for l in open(OUT):
    x=json.loads(l); DONE.add((x['id'],x['claim']))
def lhs_for(sid,kap):
    b=B[sid]; e=ents[sid]
    T=[int(x) for x in ''.join(e.get('S',[])+e.get('T',[])+e.get('U',[])).replace(' ','').split(',') if x]
    off=int(e.get('O',['0'])[0].split(',')[0]); lead=next(i for i,t in enumerate(T) if t!=0)
    s=F(off+lead)
    eta={F(d):F(v) for d,v in b['eta'].items()}
    return P.lhs(F(b['C']),s,eta,kap),off+lead,len(T)
def check_digits(Rm,e):
    try:
        S=[int(x) for x in ''.join(e.get('S',[])+e.get('T',[])+e.get('U',[])).replace(' ','').split(',') if x]
        o=int(e.get('O',['0'])[0].split(',')[0])
        P.ctx.prec=int(len(S)*3.5)+80
        v=P.evm(P.reduce_gamma(Rm)); sg=1
        if v<0: v=-v
        n=0
        for k,d in enumerate(S,1):
            z=(v*P.arb(10)**(k-o)).floor().unique_fmpz()
            if z is None: break
            if int(z)%10!=d: return n,False
            n+=1
        return n,n>=len(S)-2
    except Exception as ex: return 0,False
cnt={}
t0=time.time()
for ii,(a,(name,ts)) in enumerate(pool.items()):
    if ii%NP!=PART: continue
    if time.time()-t0>75: break
    e=ents.get(a,{})
    for t in ts:
        rec=None
        m=re.search(r'Equals Sum_\{\s*k\s*>=\s*(-?\d+)\s*\}\s*(A\d{6})\(k\)\s*/\s*exp\(\s*(?:k\s*\*\s*Pi|(\d+)\s*\*\s*Pi\s*\*\s*k)\s*\)',t)
        if m and name.startswith('Decimal expansion of '):
            sid=m[2]; n0=int(m[1]); kap=int(m[3] or 1)
            rhs=re.sub(r'\.$','',name[len('Decimal expansion of '):].strip())
            kind='const'
        else:
            pc=parse_claim(t,a)
            if not pc: continue
            n0,kap,rhs=pc; sid=a; kind='seq'
        if sid not in B or B[sid]['eta'] is None: continue
        if (a,t) in DONE: continue
        if already(e) or already(ents.get(sid,{})): continue
        d=dict(id=a,family='plouffe_products',status='OPEN',claim=t,basis='',method='',terms_checked=0,terms_matched=0,note='')
        b=B[sid]
        d['basis']=('%s %s line of %s: "%s" (checked against all %d published terms)'%('NAME' if b['tag']=='N' else 'formula',b['tag'],sid,b['line'][:300],b['nt']))
        try:
            signal.alarm(6)
            Rm=P.parse_rhs(rhs)
            L,start,nt=lhs_for(sid,kap)
            if n0>start:
                d['note']='sum starts after first nonzero term; not handled'; signal.alarm(0); emit(d); continue
            v,info=P.decide(L,Rm)
            if v is False and start>0:
                try:
                    v2,info2=P.decide(L.mul(P.M(1,{('exp',):F(start*kap)})),Rm)
                    if v2 is True: d['note']+='As written (first term index %d) LHS/RHS = exp(-%d*Pi) exactly; the identity with the terms re-indexed from 0, Sum_{j>=0} a(j+%d)/exp(j*Pi%s) = RHS, is PROVED (%s). '%(start,start*kap,start,'' if kap==1 else '*%d'%kap,info2)
                except Exception as ex: pass
            if v is False:
                import math
                T=[int(x) for x in ''.join(ents[sid].get('S',[])+ents[sid].get('T',[])+ents[sid].get('U',[])).replace(' ','').split(',') if x]
                ps=sum(t*math.exp(-math.pi*kap*(start+j)) for j,t in enumerate(T[next(i for i,t in enumerate(T) if t!=0):]) if (start+j)>=n0)
                d['note']+='cross-check: partial sum of published terms = %.12g. '%ps
            signal.alarm(0)
            if kind=='const':
                nd,ok=check_digits(Rm,e); d['note']+='constant digits: %d published digits checked against NAME, %s. '%(len(''.join(e.get('S',[])+e.get('T',[])+e.get('U',[])).split(',')),'all match' if ok else 'MISMATCH after %d'%nd)
                d['basis']='NAME of %s: "%s"; sequence %s from %s'%(a,name,sid,d['basis'])
            d['terms_checked']=b['nt']; d['terms_matched']=b['nt']
            if v is True:
                d['status']='PROVED'; d['method']='q=exp(-%d*Pi): g.f. = eta quotient at tau=i*%d/2; exact CM values of eta(r*i) (integer class polynomials of a^12*Delta(r i)/Delta(i)), Gamma reduction by reflection/multiplication, equality of algebraic parts by Liouville bound. %s'%(kap,kap,info)
            elif v is False:
                d['status']='FALSE'; d['method']='exact evaluation as above; certified interval arithmetic shows LHS != RHS: '+info
            else:
                d['note']+=str(v)+' '+info; d['method']='exact evaluation; equality test too heavy within limits'
        except P.TO if hasattr(P,'TO') else TO:
            d['note']+='timeout'
        except Exception as ex:
            signal.alarm(0); d['note']+='not handled: %s'%(str(ex)[:120])
        signal.alarm(0)
        emit(d); cnt[d['status']]=cnt.get(d['status'],0)+1
print(cnt,time.time()-t0)
