# Test every inequality used in the proof on exhaustive (small n) and random (larger n) induced paths / cycles of the torus.
import random, sys
def stats(n,S):
    S=set(S); N=range(n); X=lambda i,j: ((i%n),(j%n)) in S
    k=len(S); deg={c:sum(X(c[0]+a,c[1]+b) for a,b in((1,0),(-1,0),(0,1),(0,-1))) for c in S}
    ends=[c for c in S if deg[c]==1]; closed=not ends
    Wh=sum(1 for i in N for j in N if not X(i,j) and not X(i,j+1)); Wv=sum(1 for i in N for j in N if not X(i,j) and not X(i+1,j))
    def lines(get):
        L=[];r1=[];h=[]
        for i in N:
            row=[get(i,j) for j in N]
            if all(row): return None
            hh=sum(1 for j in N if not row[j] and not row[(j+1)%n]); runs=[]
            for j in N:
                if row[j] and not row[j-1]:
                    l=0
                    while row[(j+l)%n]: l+=1
                    runs.append(l)
            L.append(sum(l-2 for l in runs if l>=2)); r1.append(sum(1 for l in runs if l==1)); h.append(hh)
        return L,r1,h
    A=lines(lambda i,j:X(i,j)); C=lines(lambda i,j:X(j,i))
    if A is None or C is None: return None
    eh=sum(1 for c in ends if X(c[0],c[1]+1) or X(c[0],c[1]-1)); ev=len(ends)-eh
    Lh,R1,H=A; Lv,C1,V=C
    assert 4*(n*n-k)==2*(Wh+Wv)+(4*k-2*(k-(0 if closed else 1))),"waste identity"
    assert sum(H)==Wh and sum(V)==Wv
    for i in N:
        assert (n-(Lh[i]+H[i]-R1[i]))%3==0 and (n-(Lv[i]+V[i]-C1[i]))%3==0,"row/column congruence"
        if n%3==2: assert 2*R1[i]+Lh[i]+H[i]>=2 and 2*C1[i]+Lv[i]+V[i]>=2
    if k==4 and closed: return None   # the 2x2 block
    assert sum(R1)==sum(Lv)+ev and sum(C1)==sum(Lh)+eh,"isolated cells = middles of runs in the other direction"
    assert 2*Wh>=2*sum(Lh)+eh and 2*Wv>=2*sum(Lv)+ev,"long runs cost waste"
    if n%3==2: assert Wh+Wv>=n,"W>=n"
    return k,Wh+Wv,closed
def rand_snake(n,rng,want_len):
    nbs=lambda c:[((c[0]+a)%n,(c[1]+b)%n) for a,b in((1,0),(-1,0),(0,1),(0,-1))]
    P=[(0,0)]; S={(0,0)}
    while len(P)<want_len:
        opts=[]
        for x in nbs(P[-1]):
            if x in S: continue
            t=[y for y in nbs(x) if y in S]
            if t==[P[-1]]: opts.append((x,False))
            elif len(P)>4 and len(t)==2 and P[0] in t and P[-1] in t: opts.append((x,True))
        if not opts: break
        w=[1+3*sum(1 for y in nbs(x[0]) if y not in S and any(z in S for z in nbs(y))) for x in opts]
        x,cl=rng.choices(opts,w)[0]; P.append(x); S.add(x)
        if cl: break
    return S
def allsnakes(n):  # exhaustive: every induced path/cycle through a DFS
    nbs={(i,j):[((i+a)%n,(j+b)%n) for a,b in((1,0),(-1,0),(0,1),(0,-1))] for i in range(n) for j in range(n)}
    sys.setrecursionlimit(10000); cnt=[0,0]; best=[0,0]
    def go(P,S):
        if len(P)>=2:
            r=stats(n,S); cnt[0]+=1; best[0]=max(best[0],len(P))
        for x in nbs[P[-1]]:
            if x in S: continue
            t=[y for y in nbs[x] if y in S]
            if t==[P[-1]]: P.append(x);S.add(x);go(P,S);P.pop();S.remove(x)
            elif len(P)>=3 and len(t)==2 and P[0] in t and P[-1] in t:
                S.add(x); stats(n,S); cnt[1]+=1; best[1]=max(best[1],len(S)); S.remove(x)
    go([(0,0)],{(0,0)}); return cnt,best
for n in (3,4,5): print("exhaustive n",n,"(paths,cycles checked), longest (open,closed):",allsnakes(n),flush=True)
rng=random.Random(11)
for n in (5,7,8,9,10,11,12,14,17):
    o=c=0
    for _ in range(3000):
        r=stats(n,rand_snake(n,rng,rng.randint(2,n*n)))
        if r: o+=not r[2]; c+=r[2]
    print("random n",n,"open",o,"closed",c,"all lemmas hold",flush=True)
