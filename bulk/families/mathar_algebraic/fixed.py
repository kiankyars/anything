# corrected versions of false claims, proved with the same machinery
import extra, json
from extra import *
FIX={'A110508':('+2*n*(3*n-7) +(-45','+2*n*(3*n-7)*a(n-2) +(-45'),'A138175':('-2196*n^2','+2196*n^2'),'A279013':('(2*n7)','(2*n-7)')}
raw={}
import glob
for f in sorted(glob.glob('raw_*.jsonl')):
    for l in open(f):
        r=json.loads(l)
        for q in r.get('res') or []:
            if q['st']=='FALSE': raw[r['id']]=q
out={}
for a,(x,y) in FIX.items():
    q=raw[a]; old=pool[a]; new=[[n,t.replace(x,y)] for n,t in old if x in t]; print(a,len(new))
    pool[a]=new
    u=q['info']['used']; 
    if a=='A110508': u='1/(1-(x+x^2)*c(2*x)) , A000108'
    if a=='A138175': u='1/(1-2*v) where v*(1-v^2) = x'
    rec=one(a,[(q['info']['tag'],q['info']['line'],'expr',u)],8)
    print(a,rec['status'],[(z['st'],z['n0'],z['x'][:30]) for z in rec.get('res',[])])
    if rec.get('res') and rec['res'][0]['st']=='PROVED': out[a]='with the misprint corrected (%s instead of %s) it is proved for all n >= %d'%(y,x,rec['res'][0]['n0'])
json.dump(out,open('fixed.json','w'))
