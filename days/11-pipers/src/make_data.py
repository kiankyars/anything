# turn solver output (X/. grids) into data.json: ordered cell lists, re-checked here cell by cell
import json, os, re, sys
OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),"..","data.json")   # run in a folder holding best_<n>_<0 or 1>.txt = output of snake_dp
pub_open={3:5,4:8,5:14,6:21,7:28,8:39,9:50}
pub_closed=dict(zip(range(3,15),[6,8,15,20,28,40,48,58,73,88,104,126]))
def nb(n,c): i,j=c; return [((i+1)%n,j),((i-1)%n,j),(i,(j+1)%n),(i,(j-1)%n)]
def order(n,S,closed):
    N={c:[x for x in nb(n,c) if x in S] for c in S}
    ends=sorted(c for c in S if len(N[c])==1)
    assert all(len(v)==2 for c,v in N.items() if c not in ends) and len(ends)==(0 if closed else 2)
    c=min(S) if closed else ends[0]; path=[c]; prev=None
    while True:
        nx=[x for x in N[c] if x!=prev and not(closed and len(path)>1 and x==path[0])]
        if not nx: break
        prev,c=c,nx[0]
        path.append(c)
        if len(path)>len(S): raise SystemExit("loop")
    assert len(path)==len(S)==len(set(path)); return path
def rule(n): return {(i,j) for i in range(n) for j in range(n) if ((j-2*i)%n)%3}
table=[]; snakes={"open":{}, "closed":{}}
for n in range(3,24):
    row={"n":n}
    for name,cl in (("open",0),("closed",1)):
        f=f"best_{n}_{cl}.txt"; S=None; cnt=None
        if os.path.exists(f):
            t=open(f).read(); g=[l.strip() for l in t.splitlines() if re.fullmatch(r"\s*[X.]+",l)]
            if len(g)==n: S={(i,j) for i in range(n) for j in range(n) if g[i][j]=="X"}
            m=re.search(r"total number of snakes ([\d.]+)",t); cnt=int(float(m.group(1))) if m else None
            if m: assert float(m.group(1)).is_integer()
        proved=(n%3==2 and n>=5)
        if proved:                                    # use the simple rule; the open snake is the ring with one cell removed
            R=rule(n); p=order(n,R,True)
            if S is not None: assert len(S)==len(R)-(0 if cl else 1),(n,cl,len(S),len(R))
            S=R if cl else set(p[:-1])
        if S is None: row[name]=None; continue
        p=order(n,S,bool(cl)); W=2*n*n-(0 if cl else 1)-3*len(p)
        E=sum(1 for i in range(n) for j in range(n) for q in (((i+1)%n,j),(i,(j+1)%n)) if (i,j) not in S and q not in S)
        assert E==W,(n,cl,E,W)
        row[name]=len(p); row[name+"Waste"]=W; row[name+"Count"]=cnt; row[name+"Published"]=(pub_closed if cl else pub_open).get(n)
        row[name+"Theorem"]=proved; row[name+"Searched"]=os.path.exists(f)
        snakes[name][str(n)]=[list(c) for c in p]
    if row["open"] or row["closed"]: table.append(row)
d={"slug":"11-pipers","board":"n x n torus (both pairs of opposite edges glued: a doughnut or a wreath). cells are [row,column], 0-based; row 0 is next to row n-1, column 0 next to column n-1",
 "meaning":{"open":"longest snake with two ends (induced path)","closed":"longest snake biting its own tail (induced cycle)","waste":"number of touching pairs of empty cells","count":"number of different longest snakes on the labelled board (shifts, turns and mirror images counted separately)"},
 "headline":{"n":11,"closed":77,"closedPublishedBefore":73,"open":76},
 "rule":{"text":"row i, column j is left empty when (j - 2*i) mod n is a multiple of 3; every other cell is snake","worksFor":"n = 5, 8, 11, 14, 17, ... (remainder 2 when divided by 3)","ring":"n*(2n-1)/3","open":"n*(2n-1)/3 - 1"},
 "table":table,"snakes":snakes}
s=json.dumps(d,separators=(",",":")); open(OUT,"w").write(s); print(len(s)//1024,"KB")
for r in table: print({k:v for k,v in r.items() if not k.endswith("Searched")})
