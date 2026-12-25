#!/usr/bin/env python3
"""burnside.py TMAX : number of different (free) smallest islands from the fixed counts and the exact symmetric counts"""
import json,subprocess,sys,os
D=os.path.dirname(os.path.abspath(__file__))+'/..'
CF=D+'/sym.jsonl'; cache={}
if os.path.exists(CF):
    for line in open(CF): r=json.loads(line); cache[tuple(r['key'])]={int(k):v for k,v in r['res'].items()}
def sym(m,w,l,om):
    k=(m,w,l,om)
    if k not in cache:
        if m=='Q': # quarter turn: by SAT, for the single sea size om
            out=subprocess.run(['nice','-n','5',sys.executable,D+'/src/sat_sym.py',str(w),str(l),str(om),'q'],capture_output=True,text=True,check=True).stdout.split()
            cache[k]={om:int(out[out.index('count')+1])}
        else:
            out=subprocess.run(['nice','-n','5',D+'/swan_sym',m,str(w),str(l),str(om)],capture_output=True,text=True,check=True).stdout
            cache[k]={int(s.split()[4]):int(s.split()[6]) for s in out.split('\n') if s.strip()}
        open(CF,'a').write(json.dumps(dict(key=k,res=cache[k]))+'\n')
    return cache[k]
t={int(k):v for k,v in json.load(open(D+'/table.json')).items()}
tmax=int(sys.argv[1])
om={}
for h,e in t.items():
    for w,l,k,o,c in e['boxes']:
        assert k==0
        om[(w,l)]=max(om.get((w,l),0),o)
free=json.load(open(D+'/free.json')); out={}
for h in sorted(t):
    e=t[h]
    if e['T']>tmax: break
    tot=0; det=[]
    for w,l,k,o,c in e['boxes']:
        M=om[(w,l)]
        V=sym('V',w,l,M).get(o,0); R=sym('R',w,l,M).get(o,0)
        if w==l:
            DD=sym('D',w,l,M).get(o,0); Q=sym('Q',w,l,o)[o] if o%4==0 and w%2 else 0 # the centre of a quarter-turn island is a square
            s=c+2*V+R+2*DD+2*Q; assert s%8==0,(h,w,l,s); f=s//8; det.append([w,l,o,c,f,V,V,R,DD,Q])
        else:
            H=sym('V',l,w,M).get(o,0); s=c+V+H+R; assert s%4==0,(h,w,l,s); f=s//4; det.append([w,l,o,c,f,V,H,R,0,0])
        tot+=f
    out[h]=dict(h=h,n=e['n'],T=e['T'],fixed=e['fixed'],free=tot,boxes=det)
    chk=''
    if str(h) in free: assert free[str(h)]['free']==tot,(h,free[str(h)]['free'],tot); chk='= explicit list'
    print(h,e['n'],'fixed',e['fixed'],'free',tot,chk,flush=True)
json.dump(out,open(D+'/final.json','w'))
