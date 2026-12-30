import sys,json,os,time,re
F='/workdir/tm/fam/hardin_polynomials'; sys.path.insert(0,F)
import runB; from runB import *; import runC; from runC import parts,modcount,divs
from claims import claims,decide,record
from math import gcd,ceil
def call(txt,lim):
    try: r=subprocess.run(['nice','-n','10',F+'/engB2'],input=txt,capture_output=True,text=True,timeout=lim); return r.stdout.split()
    except subprocess.TimeoutExpired: return ['','TIMEOUT']
def problem(nm):
    p=build(nm)
    if p: return [(p.mult,p)]
    return parts(nm)
def run(d,ps,limR,limC):
    s=sp[d['id']]; off=int(s[1]); terms=list(map(int,s[2].split(','))); cl=claims(d['id'],off); D={}; nu=0; sh=ps[0][1].strict; print(d['id'],'start',time.strftime('%X'),flush=True)
    if not cl: return 'NOCLAIM'
    for w,p in ps:
        if p.D: E=dict(p.D)
        else:
            o=call(p.text(d['id'],'rays'),limR)
            if o[1:2]!=['OK']: return 'rays '+' '.join(o[1:3])
            i=o.index('e'); E={int(x.split(':')[0]):int(x.split(':')[1]) for x in o[i+1:]}; nu=max(nu,ceil(Fraction(int(o[5]),int(o[6]))))
        M=getattr(p,'mod',1)
        if M>1: js={a*b for a in E for b in divs(M*M*max(E)) if a*b<=M*max(E)}; E={j:E.get(j//gcd(j,M),0) for j in js}; E={j:e for j,e in E.items() if e}
        for j,e in E.items(): D[j]=max(D.get(j,0),e)
    degD=sum(e*(len(phi(j))-1) for j,e in D.items()); nmax=degD+nu+1; A=[Fraction(0)]*(nmax+1)
    for w,p in ps:
        if hasattr(p,'mod'): v=modcount(p,p.m,nmax)
        else:
            o=call(p.text(d['id'],'count',nmax),limC)
            if len(o)!=nmax+2: return f'deg D={degD}, needs a(0..{nmax}): count timeout'
            v=list(map(int,o[1:]))
        A=[a+w*x for a,x in zip(A,v)]
    res=decide(cl,D,nu,A,sh,off,terms); me=f'{len(ps)} arrangement count(s) in dimension {max(p.m for w,p in ps)}; generating function N/D, D=prod Phi_j^e_j with (j:e_j)={D}, deg N<=deg D+{nu}; exact counts for n<={nmax-sh} decide all claims'
    record(d,res,me); return res
if __name__=='__main__':
    tot=float(sys.argv[1]); limR=float(sys.argv[2]); limC=float(sys.argv[3]); part=int(sys.argv[4]); np=int(sys.argv[5]); rx=sys.argv[6] if len(sys.argv)>6 else '.'; first=sys.argv[7] if len(sys.argv)>7 else 'open'
    done=set(); prov=set()
    if os.path.exists(F+'/final_raw.jsonl'): done={json.loads(l)['id'] for l in open(F+'/final_raw.jsonl')}
    fl=set()
    for l in open(S+'/out/mass/hardin_polynomials.jsonl'):
        e=json.loads(l); (prov if e['status']=='PROVED' else fl).add(e['id'])
    todo=[]
    for d in R:
        if d['id'] in done or not re.search(rx,d['name']): continue
        if first=='open' and d['id'] in prov and d['id'] not in fl: continue
        try: ps=problem(d['name'])
        except Exception as ex: continue
        if ps: todo.append((d,ps))
    todo.sort(key=lambda x:(max(p.m for w,p in x[1]),max(len(p.F) for w,p in x[1]))); todo=todo[part::np]; print(len(todo),'to do',flush=True); T=time.time()
    for d,ps in todo:
        if time.time()-T>tot: print('out of time'); break
        t0=time.time(); res=run(d,ps,limR,limC)
        if isinstance(res,str): print(d['id'],'OPEN',max(p.m for w,p in ps),res,round(time.time()-t0,1),flush=True)
        else: print(d['id'],[x[0] for x in res],res[0][3],res[0][4],[x[2] for x in res if x[2]],round(time.time()-t0,1),flush=True)
