import sys,json,re,subprocess,time
F='/workdir/tm/fam/hardin_polynomials'; sys.path.insert(0,F)
from runB import *; from claims import claims,decide,record
tot=float(sys.argv[1]); lim=float(sys.argv[2]); T=time.time(); done={json.loads(l)['id'] for l in open(F+'/final_raw.jsonl')}
def spec(nm):
    g=re.search; m=g(r'lower triangles of a (\d+) ?X ?\d+ 0\.\.n array with (.*?)\.$',nm)
    if m:
        N=int(m[1]); t=m[2]
        k={'each element differing from all of its diagonal, vertical, antidiagonal and horizontal neighbors by one or less':('king',0,1),'each element differing from all of its diagonal, vertical, antidiagonal and horizontal neighbors by two or less':('king',0,2),'no element differing from any of its horizontal or vertical neighbors by more than one':('rook',0,1),'each element differing from all of its horizontal and vertical neighbors by one':('rook',1,1)}.get(t)
        if not k: return None
        S_=(N-1)*k[2] if k[0]=='king' else 2*(N-1); return (k[0],N,k[1],k[2],1,S_-1,f'connected array: range <= {S_}, so a(n) is linear for n >= {S_-1}')
    nn=nm.replace(' X ','X'); m=g(r'(\d+)X\d+X\d+ triangular 0\.\.n arrays with no element lying outside the \(possibly reversed\) range delimited by its sw and se neighbors(, and no element equal to its horizontal neighbors)?\.$',nn)
    if m: N=int(m[1]); return ('range',N,1 if m[2] else 0,0,N*(N+1)//2,-1,'order rule')
    m=g(r'(\d+)X\d+X\d+ triangular 0\.\.n arrays with some element less than a w, nw or ne neighbor exactly once',nn)
    if m: N=int(m[1]); return ('tless',N,1,0,N*(N+1)//2,-1,'order rule')
    m=g(r'(\d+)X(\d+) 0\.\.n arrays with rows (?:and columns in lexicographically nondecreasing order|in lexicographically nondecreasing order and columns in (nonincreasing) order)',nn)
    if m: return ('lex',int(m[1]),int(m[2]),1 if m[3] else 0,int(m[1])*int(m[2]),-1,'order rule')
L=[]
for d in R:
    if d['id'] in done: continue
    s=spec(d['name'])
    if s: L.append((d,s))
L.sort(key=lambda x:(x[1][4]+x[1][5]+2,x[1][1])); print(len(L))
for d,s in L:
    if time.time()-T>tot: print('time'); break
    k,a,b,c,deg,n0,why=s; q=sp[d['id']]; off=int(q[1]); terms=list(map(int,q[2].split(','))); hi=max(n0,0)+deg+1
    def cnt(b): 
        try: return list(map(int,subprocess.run([F+'/engT'],input=f"x {k} {a} {b} {c} 0 {hi if n0>=0 else deg-1}\n",capture_output=True,text=True,timeout=lim).stdout.split()[1:]))
        except subprocess.TimeoutExpired: return None
    res=None
    for bb in ([b] if k!='tless' else [0,1]):
        A=cnt(bb)
        if not A or len(A)!=(hi+1 if n0>=0 else deg): print(d['id'],k,a,'TIMEOUT'); res=None; break
        if n0<0: # polynomial of degree <= deg through (-1,0),(0,a0),...,(deg-1,..): extend by differences
            z=[0]+A
            while len(z)<deg+4: z.append(-sum((-1)**i*comb(deg+1,i)*z[-i] for i in range(1,deg+2)))
            A=z[1:]
        cl=claims(d['id'],off); res=decide(cl,{1:deg+1},max(n0,0),A,0,off,terms) if cl else []
        if not res or res[0][0]!='MODEL_MISMATCH': break
    if not res: print(d['id'],'no claims'); continue
    if res[0][0]!='MODEL_MISMATCH': record(d,res,why+f'; polynomial of degree <= {deg} from n = {n0} on, determined by exact counts')
    print(d['id'],s[:4],[x[0] for x in res],res[0][3],res[0][4],[x[2] for x in res if x[2]],A[:6] if res[0][0]!='PROVED' else '',round(time.time()-T,1),flush=True)
