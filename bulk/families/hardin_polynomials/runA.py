import json,re,sys,subprocess,os
from fractions import Fraction
from math import comb
S='/tmp/claude-0/s/009328173979/scratchpad'; F=S+'/tm/fam/hardin_polynomials'
sys.path.insert(0,S+'/tm'); from prep import parse_poly,claims_from,parse_rec
R=json.load(open(F+'/rows.json')); sp={l.split('|',1)[0]:l.rstrip('\n').split('|') for l in open(S+'/tm/specs.txt')}
W={'three':3,'four':4,'five':5,'six':6,'seven':7,'two':2}
def tmpl(nm):
    """name -> (template, p1, p2, m, degree bound, n0 = first n from which a(n) is one polynomial, basis text)"""
    g=re.search
    m=g(r'length (\d+)\+(\d+) 0\.\.n arrays with (no|every) (\w+) consecutive terms having the maximum of (?:any|some) (\w+) terms equal to the minimum of the remaining',nm)
    if m: L=int(m[1])+int(m[2]); return ('maxmin_no' if m[3]=='no' else 'maxmin_some',W[m[4]],W[m[5]],L,L,-1)
    m=g(r'length (\d+)\+(\d+) 0\.\.n arrays with the medians of every three consecutive terms nondecreasing',nm)
    if m: L=int(m[1])+int(m[2]); return ('medians',0,0,L,L,-1)
    m=g(r'0\.\.n arrays x\(0\.\.\d+\) of (\d+) elements without any (.*)\.$',nm)
    if m:
        k={'two consecutive increases':'no2inc','two consecutive increases or two consecutive decreases':'no2incdec','interior element greater than both neighbors or less than both neighbors':'nopeakvalley','interior element greater than both neighbors':'nopeak'}.get(m[2])
        if k: L=int(m[1]); return (k,0,0,L,L,-1)
    m=g(r'0\.\.n arrays of length (\d+) with 0 never adjacent to n',nm)
    if m: L=int(m[1]); return ('zeronadj',0,0,L,L,1)
    m=g(r'0\.\.n arrays of length (\d+) with each element (unequal to at least one neighbor|differing from at least one neighbor by (\d+) or more|differing from at least one neighbor by something other than (\d+)|differing from at least one neighbor by (\d+) or less)(, starting with 0)?\.?$',nm)
    if m:
        L=int(m[1]); st=1 if m[6] else 0
        if m[2].startswith('unequal'): k,p,K='nbr_ne',0,1
        elif m[3]: k,p,K='nbr_ge',int(m[3]),int(m[3])
        elif m[4]: k,p,K='nbr_other',int(m[4]),int(m[4])+1
        else: k,p,K='nbr_le',int(m[5]),int(m[5])+1
        return (k,p,st,L,L,(K-1)*(L-1)-(0 if st else 1))
    m=g(r'length-(\d+) 0\.\.n arrays with (.*?)\.?$',nm)
    if m:
        L=int(m[1]); t=m[2]
        D={'no repeated value greater than or equal to the previous repeated value':('rep_nge',1),'no repeated value greater than the previous repeated value':('rep_ngt',1),'no repeated value equal to the previous repeated value':('rep_neq',1),
        'no repeated value differing from the previous repeated value by one':('rep_ndiff1',2),'no repeated value differing from the previous repeated value by other than one':('rep_only1',2),'no repeated value differing from the previous repeated value by more than one':('rep_le1',2),'no repeated value differing from the previous repeated value by one or less':('rep_gt1',2),
        'no repeated value differing from the previous repeated value by other than plus two, zero or minus 1':('rep_p2_0_m1',3),'no repeated value differing from the previous repeated value by other than plus two or minus 1':('rep_p2_m1',3),
        'no following elements greater than or equal to the first repeated value':('first_nge',1),'no following elements larger than the first repeated value':('first_ngt',1),
        'no adjacent pair x,x+1 followed at any distance by x+1,x':('updown',2),'no adjacent pair x,x+1 repeated':('up_once',2)}
        if t in D: k,K=D[t]; return (k,0,0,L,L,(K-1)*(L-1)-1)
        C={'no repeated value unequal to the previous repeated value plus one mod n+1':'rep_p1mod','every repeated value unequal to the previous repeated value plus one mod n+1':'rep_np1mod','no repeated value differing from the previous repeated value by other than plus or minus one modulo n+1':'rep_pm1mod','no repeated value differing from the previous repeated value by plus or minus one modulo n+1':'rep_npm1mod'}
        if t in C: return (C[t],0,0,L,L,L)
    m=g(r'length-\((\d+)\+1\) 0\.\.n arrays with new repeated values introduced in sequential order starting with zero',nm)
    if m: L=int(m[1])+1; return ('intro',0,0,L,L,L//2-1)
    m=g(r'arrays of maxima of three adjacent elements of some length (\d+) 0\.\.n array\.$',nm)
    if m: L=int(m[1]); return ('maxima',0,0,L,L-2,-1)
    m=g(r'median of three adjacent elements of some length[- ](\d+) 0\.\.n array(, with no adjacent equal elements in the latter)?\.$',nm)
    if m: L=int(m[1]); return ('median_img_ne' if m[2] else 'median_img',0,0,L,L-2,L-2 if m[2] else -1)
    return None
def polyval(p,n): return sum(q*Fraction(n)**e for e,q in p.items())
def parseclaims(d,off,terms):
    out=[]
    for c in d['claims']:
        rhs=re.match(r'a\(n\)\s*=\s*(.*)$',c.strip())[1]; mm=re.search(r'\s*for\s+(?:all\s+)?n\s*(>=|>)\s*(\d+)\s*[.;,]?\s*$',rhs); st=None
        if mm: st=int(mm[2])+(1 if mm[1]=='>' else 0); rhs=rhs[:mm.start()]
        rhs=re.sub(r'[.;,]\s*$','',rhs.strip()); r=parse_rec(rhs)
        if r: out.append(('rec',r,max(st if st is not None else 0,off+max(r)),c)); continue
        p=parse_poly(rhs)
        if p: out.append(('poly',p,st if st is not None else off,c))
    return out
if __name__=='__main__':
    todo=[]
    for d in R:
        t=tmpl(d['name'])
        if not t: continue
        s=sp[d['id']]; off=int(s[1]); terms=list(map(int,s[2].split(',')))
        cl=parseclaims(d,off,terms); k,p1,p2,m,deg,n0=t
        need=n0+deg
        for c in cl:
            if c[0]=='poly': need=max(need,max(n0,c[2] if n0>=0 else -1)+max(deg,max(c[1])))
            else: need=max(need,max(n0+max(c[1]),c[2])+deg)
        ex=off+len(terms)-1 if not k.startswith(('maxmin','median_img','maxima','updown','up_once','intro')) else off+4
        need=max(need,min(ex,45 if k!='medians' else 22))
        todo.append((d,t,cl,off,terms,need))
    print(len(todo),'entries'); lim=int(sys.argv[1]) if len(sys.argv)>1 else 100
    only=set(sys.argv[2:])
    cost=lambda x:(x[5]+1)**(x[1][1] if x[1][0].startswith('maxmin') else 3)
    todo.sort(key=cost); done=set()
    out=S+'/out/mass/hardin_polynomials.jsonl'
    if os.path.exists(out): done={json.loads(l)['id'] for l in open(out)}
    P=subprocess.Popen([F+'/engA'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
    import time; T=time.time()
    for d,t,cl,off,terms,need in todo:
        if d['id'] in done or (only and d['id'] not in only): continue
        if time.time()-T>lim: print('time'); break
        k,p1,p2,m,deg,n0=t
        P.stdin.write(f"{d['id']} {k} {p1} {p2} {m} 0 {need}\n"); P.stdin.flush(); a=list(map(int,P.stdout.readline().split()[1:]))
        if len(a)!=need+1: print('ENGINE',d['id'],t,len(a),need); P=subprocess.Popen([F+'/engA'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True); continue
        chk=[(off+i,x) for i,x in enumerate(terms) if off+i<len(a)]; mat=sum(a[n]==x for n,x in chk)
        val=lambda n:a[n] if n>=0 else 0
        for c in cl:
            if c[0]=='poly':
                lo=c[2]
                # published formula for n>=lo; the theorem gives a polynomial from n0 on
                bad=[n for n in range(lo,need+1) if polyval(c[1],n)!=a[n]]
                pts=[n for n in range(n0,need+1)] if n0<0 else [n for n in range(max(n0,lo),need+1)]
                good=not bad and all(polyval(c[1],n)==val(n) for n in pts) and len(pts)>=max(deg,max(c[1]))+1
            else:
                r=c[1]; bad=[n for n in range(c[2],need+1) if a[n]!=sum(v*a[n-i] for i,v in r.items())]; good=not bad and need-max(n0+max(r),c[2])>=deg
            st='PROVED' if good and mat==len(chk) and mat>=4 else ('MODEL_MISMATCH' if mat!=len(chk) or mat<4 else ('FALSE' if bad else 'OPEN'))
            rec=dict(id=d['id'],family='hardin_polynomials',status=st,claim=c[3],basis='NAME: '+d['name'],method=f"finite pattern sum: a(n) is one polynomial of degree <= {deg} for all n >= {n0}; exact counts a(0..{need}) agree with the claim"+(" and both sides vanish at n=-1" if n0<0 else ""),terms_checked=len(chk),terms_matched=mat,note=('' if not bad else f'first failure at n={bad[0]}'))
            if st=='MODEL_MISMATCH': print(st,d['id'],k,m,a[:8],terms[:8]); continue
            print(d['id'],st,k,m,need,mat,round(time.time()-T,1)) if st!='PROVED' or only else None
            open(out,'a').write(json.dumps(rec)+'\n')
    print('elapsed',time.time()-T)
