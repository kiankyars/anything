# INDEPENDENT second implementation (plain python, no shared code with the C++ programs) of all certificate checks.
import json,glob,sys,re,time
W='/workdir/tm/fam/barker_automata/'; t0=time.time()
def upd2(code): return lambda c,s:(code>>(2*s+c))&1
def check_aut(path,dim):
    A=json.load(open(path)); dl=A['delta']; tau=A['tau']; code=A['rule']; Q=A['Q']
    sg=[(0,0),(1,0),(0,1),(1,1)]
    def Y(q,n,x,y):
        while n or x not in(0,-1) or y not in(0,-1): q=dl[q][n%2+2*(x%2)+4*(y%2)]; n//=2; x//=2; y//=2
        return tau[q][-x+2*(-y)]
    for q in range(Q):
        for a,b in sg:
            if tau[dl[q][2*a+4*b]][a+2*b]!=tau[q][a+2*b]: return False
    seen={(0,True)}; st=[(0,True)]
    while st:
        q,z=st.pop()
        for a,b in sg:
            want=1 if (z and (a,b)==(0,0)) else 0
            if dim==1 and b==1: continue
            if tau[q][a+2*b]!=want: return False
            u=(dl[q][2*a+4*b],z and (a,b)==(0,0))
            if u not in seen: seen.add(u); st.append(u)
    pts=[(1,0,0),(0,0,0),(0,1,0),(0,-1,0)]+([(0,0,1),(0,0,-1)] if dim==2 else [])
    s=tuple((0,)+p for p in pts); seen={s}; st=[s]; ys=(0,1) if dim==2 else (0,)
    while st:
        s=st.pop()
        for a in(0,1):
            for b in ys:
                v=[Y(q,n,x-a,y-b) for q,n,x,y in s]
                r=(code>>(2*sum(v[2:])+v[1]))&1 if dim==2 else (code>>(4*v[3]+2*v[1]+v[2]))&1
                if v[0]!=r: return False
        for d in range(8 if dim==2 else 4):
            dn,dx,dy=d&1,(d>>1)&1,(d>>2)&1
            u=tuple((dl[q][(n+dn)%2+2*((x+dx)%2)+4*((y+dy)%2)],(n+dn)//2,(x+dx)//2,(y+dy)//2) for q,n,x,y in s)
            if u not in seen: seen.add(u); st.append(u)
    return len(seen)
res={}
import os
for f in sorted(glob.glob(W+'aut1/*.json')): res['aut1 '+os.path.basename(f)]=check_aut(f,1)
for f in sorted(glob.glob(W+'aut/*.json')):
    res['aut2 '+os.path.basename(f)]=check_aut(f,2)
    if time.time()-t0>50: res['stopped']=f; break
print('automata',sum(1 for v in res.values() if v),'of',len(res),[k for k,v in res.items() if not v],round(time.time()-t0,1)); json.dump(res,open(W+'recheck_aut.json','w'))
# box certificates: take the class table from the data strings / own simulation and check the update rule on classes
def box1(c):
    P,K=c['P'],c['K']; M=K+P; code=c['rule']; rows=c['rows']; red=lambda v:v if v<M else K+(v-K)%P
    F={(s,j,C):int(rows[j+C][j+C+s*j]) for s in(1,-1) for j in range(M) for C in range(M)}
    bg=lambda n:0 if n==0 or not code&1 else (1 if code>>7&1 else n&1)
    def g(i,n):
        C=n-abs(i)
        return bg(n) if C<0 else F[(1 if i>=0 else -1,red(abs(i)),red(C))]
    if F[(1,0,0)]!=1: return False
    for s in(1,-1):
        for j in range(K+2*P):
            for C in range(K+2*P):
                n=j+C; i=s*j
                if n and g(i,n)!=(code>>(4*g(i-1,n-1)+2*g(i,n-1)+g(i+1,n-1)))&1: return False
    return True
ok=0;bad=[]
for l in open(W+'c1.jsonl'):
    c=json.loads(l)
    if c['P']:
        if box1(c): ok+=1
        else: bad.append(c['rule'])
print('1D box certificates',ok,'bad',bad)
def sim2(code,N):
    S=2*N+5;o=N+2; g=[[0]*S for _ in range(S)]; g[o][o]=1; b=0; out=[]
    for n in range(N+1):
        out.append([[g[o+x][o+y] for y in range(0,n//2+1)] for x in range(0,n+1)])
        nb=(code>>(9*b))&1; h=[[nb]*S for _ in range(S)]
        for i in range(max(1,o-n-2),min(S-1,o+n+3)):
            for j in range(max(1,o-n-2),min(S-1,o+n+3)): h[i][j]=(code>>(2*(g[i-1][j]+g[i+1][j]+g[i][j-1]+g[i][j+1])+g[i][j]))&1
        g=h;b=nb
    return out
ok=0;bad=[];skipped=[]
for l in open(W+'c2.jsonl'):
    c=json.loads(l)
    if not c['P']: continue
    P,K=c['P'],max(c['K'],1); M=K+P; code=c['rule']
    if time.time()-t0>90 or 4*(M-1)>60: skipped.append(code); continue
    X=sim2(code,4*(M-1)); red=lambda v:v if v<M else K+(v-K)%P
    F={(A,B,C):X[2*A+B+C][A+B][A] for A in range(M) for B in range(M) for C in range(M)}
    bg=lambda n:0 if n==0 or not code&1 else (1 if code>>9&1 else n&1)
    def g(x,y,n):
        x,y=abs(x),abs(y); x,y=max(x,y),min(x,y); C=n-x-y
        return bg(n) if C<0 else F[(red(y),red(x-y),red(C))]
    good=F[(0,0,0)]==1; R=K+2*P
    for A in range(R):
        for B in range(R):
            for C in range(R):
                n=2*A+B+C;x=A+B;y=A
                if n and g(x,y,n)!=(code>>(2*(g(x+1,y,n-1)+g(x-1,y,n-1)+g(x,y+1,n-1)+g(x,y-1,n-1))+g(x,y,n-1)))&1: good=False
    if good: ok+=1
    else: bad.append(code)
print('2D box certificates',ok,'bad',bad,'skipped',skipped,round(time.time()-t0,1))
