# re-derives D with exact ranks and checks that every D used in a proof dominates it
import sys,json,re,ast,time
F='/workdir/tm/fam/hardin_polynomials'; sys.path.insert(0,F); a=sys.argv; sys.argv=['x','x']
from runB import *; import runB
from runE import problem,divs
from math import gcd,ceil
part,np,lim=int(a[1]),int(a[2]),float(a[3])
def call3(t,l):
    try: return subprocess.run([F+'/engB3'],input=t,capture_output=True,text=True,timeout=l).stdout.split()
    except subprocess.TimeoutExpired: return ['','TIMEOUT']
used={}
for f in(S+'/out/mass/hardin_polynomials.jsonl',F+'/final_raw.jsonl'):
    for l in open(f):
        e=json.loads(l); m=re.search(r'(?:exponents |e_j\)=)(\{[^}]*\})',e['method'])
        if m:
            n=re.search(r'nu (\d+)|deg D\+(\d+)',e['method']); used[e['id'],f[-9:]]=(ast.literal_eval(m[1]),int(n[1] or n[2]) if n else 0)
names={d['id']:d['name'] for d in R}; ok={}; T=time.time()
try: ok=json.load(open(F+f'/checked_{part}.json'))
except Exception: pass
ids=sorted({k[0] for k in used})[part::np]
for id in ids:
    if id in ok and ok[id] is True: continue
    if time.time()-T>lim: print('time'); break
    ps=problem(names[id]); D={}; nu=0; bad=None
    for w,p in ps:
        if p.D: E=dict(p.D)
        else:
            o=call3(p.text(id,'rays'),20)
            if o[1:2]!=['OK']: bad=' '.join(o[1:3]); break
            i=o.index('e'); E={int(x.split(':')[0]):int(x.split(':')[1]) for x in o[i+1:]}; nu=max(nu,ceil(Fraction(int(o[5]),int(o[6]))))
        M=getattr(p,'mod',1)
        if M>1: js={x*b for x in E for b in divs(M*M*max(E)) if x*b<=M*max(E)}; E={j:E.get(j//gcd(j,M),0) for j in js}; E={j:e for j,e in E.items() if e}
        for j,e in E.items(): D[j]=max(D.get(j,0),e)
    if bad: ok[id]=bad; print(id,bad,flush=True); continue
    r=True
    for (i,f),(U,n) in used.items():
        if i==id and not(n>=nu and all(U.get(j,0)>=e for j,e in D.items())): r=f'needs {D} nu {nu}, used {U} nu {n}'
    ok[id]=r
    if r is not True: print(id,r,flush=True)
    json.dump(ok,open(F+f'/checked_{part}.json','w'))
print(sum(v is True for v in ok.values()),'confirmed of',len(ids))
