# basic tools: kernel of the n x n lights-out board over GF(2), column types, matroid components
import sys
from collections import Counter, defaultdict

def kernel(n):
    """basis (list of int bitmasks, bit r*n+c) of ker(I+Adj) on the n x n grid, by 'light chasing'"""
    # first row free: propagate; condition: row n = 0
    full=(1<<n)-1
    def chase(first):
        rows=[0,first]
        for i in range(n):
            a=rows[-1]; b=rows[-2]
            rows.append((a ^ (a<<1) ^ (a>>1) ^ b)&full)
        return rows[1:n+1], rows[n+1]
    # linear map first -> last ; find kernel
    imgs=[]
    for j in range(n):
        r,l=chase(1<<j); imgs.append((l,1<<j))
    piv={}; ker=[]
    for l,t in imgs:
        while l:
            h=l.bit_length()-1
            if h in piv:
                l^=piv[h][0]; t^=piv[h][1]
            else:
                piv[h]=(l,t); break
        if l==0: ker.append(t)
    out=[]
    for f in ker:
        r,l=chase(f); assert l==0
        v=0
        for i,x in enumerate(r): v|=x<<(i*n)
        out.append(v)
    return out

def types(n,ker=None):
    if ker is None: ker=kernel(n)
    N=n*n
    t=defaultdict(list)
    for i in range(N):
        c=0
        for b,v in enumerate(ker):
            if v>>i&1: c|=1<<b
        t[c].append(i)
    return ker,t

def components(cols):
    """connected components of the binary matroid whose elements are the given distinct nonzero vectors"""
    cols=list(cols)
    # find a basis greedily; express each in basis; connect via bipartite graph basis-element
    piv={}; basis=[]; 
    expr=[]
    for idx,c in enumerate(cols):
        v=c; e=0
        while v:
            h=v.bit_length()-1
            if h in piv:
                v^=piv[h][0]; e^=piv[h][1]
            else:
                k=len(basis); basis.append(idx); piv[h]=(v,e|(1<<k)); e=(1<<k); v=0; break
        expr.append(e)
    k=len(basis)
    par=list(range(k))
    def f(x):
        while par[x]!=x:
            par[x]=par[par[x]]; x=par[x]
        return x
    for e in expr:
        s=[i for i in range(k) if e>>i&1]
        for a in s[1:]: par[f(a)]=f(s[0])
    comp=defaultdict(list)
    for idx,e in enumerate(expr):
        s=(e&-e).bit_length()-1
        comp[f(s)].append(idx)
    res=[]
    for r,l in comp.items():
        d=sum(1 for i in range(k) if f(i)==r)
        res.append((d,l))
    return k,res

if __name__=="__main__":
    ns=[int(a) for a in sys.argv[1:]] or range(1,48)
    for n in ns:
        ker,t=types(n)
        k=len(ker); N=n*n
        z=len(t.get(0,[]))
        odd=[c for c,l in t.items() if c and len(l)&1]
        r=len(odd)
        base=z+(N-z-r)//2
        if r:
            kk,comp=components(odd)
            cs=sorted(((len(l),d) for d,l in comp),reverse=True)
        else: kk=0;cs=[]
        mult=Counter(len(l) for c,l in t.items() if c)
        print(f"n={n} null={k} z={z} types={len(t)-(z>0)} mult={dict(sorted(mult.items()))} r={r} rank={kk} base={base} comps={cs}",flush=True)
