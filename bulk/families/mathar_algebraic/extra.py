# entries whose NAME is turned into an equation for the g.f. by hand (derivation in METHOD.md)
import sys, re, json, time
import main as M
from main import *
def one(a,cands,limit=6,verbose=False):
    M.candidates=lambda r: [(tag,line,kind,x,x) for tag,line,kind,x in cands]
    t1=time.time(); st,b=M.run(a,limit,verbose)
    rec={'id':a,'status':st,'time':round(time.time()-t1,2)}
    if b: rec['res']=[{'txt':b[0][j][0],'rec':b[0][j][2],'st':q[0],'n0':q[1],'x':str(q[2])[:300],'info':q[3]} for j,q in sorted(b[1].items())]
    return rec
if __name__=='__main__':
    out=open('raw_fam176.jsonl','w'); n=0
    for a in sorted(D):
        nm=D[a]['N'][0]
        m=re.search(r'recurrence formula a\(n\+1\)\s*=\s*[Ss]um|a\(n\+1\) = Sum_\{p=0\.\.n\}',nm)
        if not m: continue
        g=lambda p: int(re.search(p,nm).group(1).replace(' ',''))
        try: a0,a1,k,l=g(r'a\(0\)\s*=\s*(-?\s*\d+)'),g(r'a\(1\)\s*=\s*(-?\s*\d+)'),g(r'\bk\s*=\s*(-?\s*\d+)'),g(r'\bl\s*=\s*(-?\s*\d+)')
        except AttributeError: print('?',a,nm); continue
        o=int(re.match(r'-?\d+',D[a]['O'][0]).group()); t=terms(D[a])
        # recompute the terms from the name
        b=[a0,a1]
        while len(b)<len(t): 
            q=len(b)-1; b.append(sum(b[p]*b[q-p]+k for p in range(q+1))+l)
        ok=b[:len(t)]==t and o==0
        eq='A(x) = x*A(x)^2 + (%d) + (%d)*x - (%d)*x + (%d)*x^2/(1-x) + (%d)*x^2/(1-x)^2'%(a0,a1,a0*a0,k+l,k)
        if not ok: print('terms differ',a,b[:6],t[:6]); continue
        r=one(a,[('N',nm,'expr','A(x) satisfies '+eq),('N',nm,'expr',eq)]); n+=1
        out.write(json.dumps(r)+'\n')
        print(a,r['status'],[(q['st'],q['n0']) for q in r.get('res',[])])
    print(n)
