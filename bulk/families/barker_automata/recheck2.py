# independent python check of the partial descriptions (greatest fixed point, plain fan and the 4-cone fan) used for the axis / diagonal entries
import json,time
W='/workdir/tm/fam/barker_automata/'; t0=time.time()
C2={}
for l in open(W+'c2.jsonl'): d=json.loads(l); C2[d['rule']]=d
best={}
for f in ('abs.jsonl','abs2.jsonl'):
    for l in open(W+f):
        d=json.loads(l)
        for w in('axis','diag'):
            if d[w] and (d['rule'],w) not in best: best[(d['rule'],w)]=(d['P'],d['K'])
def sim(code,N):
    S=N+4; g=[bytearray(S) for _ in range(S)]; g[0][0]=1; b=0
    T=[(code>>s)&1 for s in range(10)]
    for n in range(N+1):
        yield n,g
        nb=(code>>(9*b))&1; h=[bytearray([nb])*S for _ in range(S)]
        for x in range(min(n+2,S-1)):
            a=g[x-1] if x else g[1]; c=g[x+1]; m=g[x]; r=h[x]
            for y in range(min(n+2-x,S-1)+1): r[y]=T[2*(a[y]+c[y]+m[y+1]+m[abs(y-1)])+m[y]]
        g=h;b=nb
def fix(code,P,K,limit):
    M=K+P; R=K+2*P; red=[v if v<M else K+(v-K)%P for v in range(R+4)]
    F={}
    for n,g in sim(code,4*(R-1)):
        for A in range(min(R,n//2+1)):
            for B in range(min(R,n-2*A+1)):
                C=n-2*A-B
                if C<R:
                    k=(red[A],red[B],red[C]); v=g[A+B][A]; o=F.get(k)
                    F[k]=v if o is None or o==v else 2
    bg=lambda n:0 if n==0 or not code&1 else (1 if code>>9&1 else n&1)
    ch=True
    while ch:
        ch=False
        for A in range(R):
            for B in range(R):
                for C in range(R):
                    n=2*A+B+C; k=(red[A],red[B],red[C]); f=F[k]
                    if n==0 or f==2: continue
                    m=n-1; cells={}
                    for x,y in ((A+B+1,A),(A+B-1,A),(A+B,A+1),(A+B,A-1)):
                        x,y=abs(x),abs(y); q=(max(x,y),min(x,y)); cells[q]=cells.get(q,0)+1
                    val=lambda q:bg(m) if m<q[0]+q[1] else F[(red[q[1]],red[q[0]-q[1]],red[m-q[0]-q[1]])]
                    sums={0}
                    for q,mu in cells.items():
                        u=val(q); sums={s+mu*t for s in sums for t in ((0,1) if u==2 else (u,))}
                    c=val((A+B,A))
                    if any(((code>>(2*s+cc))&1)!=f for s in sums for cc in ((0,1) if c==2 else (c,))): F[k]=2; ch=True
        if time.time()-t0>limit: return None
    ax=all(F[(0,i,j)]!=2 for i in range(M) for j in range(M)); dg=all(F[(i,0,j)]!=2 for i in range(M) for j in range(M)); return ax,dg
for (r,w),(P,K) in sorted(best.items(),key=lambda t:t[1][0]+t[1][1]):
    if P+K>24: print(r,w,P,K,'not rechecked (size)'); continue
    print(r,w,P,K,fix(r,P,K,95),round(time.time()-t0,1),flush=True)
    if time.time()-t0>90: break
