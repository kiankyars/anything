# Collect everything the web page needs into data.json.  Every snake is re-checked here, cell by cell.
# Run in a folder that holds best_<n>_0.txt / best_<n>_1.txt = output of snake_dp for open snakes / rings.
import json, os, re, sys
OUT=sys.argv[1] if len(sys.argv)>1 else "data.json"
PUB_OPEN={3:5,4:8,5:14,6:21,7:28,8:39,9:50}                                      # OEIS A357359 on 25 Dec 2026
PUB_RING=dict(zip(range(3,15),[6,8,15,20,28,40,48,58,73,88,104,126]))            # OEIS A357358 on 25 Dec 2026
def nb(n,c): i,j=c; return [((i+1)%n,j),((i-1)%n,j),(i,(j+1)%n),(i,(j-1)%n)]
def order(n,S,ring):
    N={c:[x for x in nb(n,c) if x in S] for c in S}; ends=sorted(c for c in S if len(N[c])==1)
    assert all(len(v)==2 for c,v in N.items() if c not in ends) and len(ends)==(0 if ring else 2)
    c=min(S) if ring else ends[0]; path=[c]; prev=None
    while True:
        nx=[x for x in N[c] if x!=prev and not(ring and len(path)>1 and x==path[0])]
        if not nx: break
        prev,c=c,nx[0]; path.append(c); assert len(path)<=len(S)
    assert len(path)==len(S)==len(set(path)); return path
def rule(n): return {(i,j) for i in range(n) for j in range(n) if ((j-2*i)%n)%3}
def dance(n,ch,x="R",y="D"):
    opp={"R":"L","L":"R","U":"D","D":"U"}; w=(x+y)*(n-2)+x
    for c in ch:
        if c=="S": w+=x*3+(y+x)*(n-2)
        else: x,y,w=opp[y],opp[x],w+x+opp[y]*2+(opp[x]+opp[y])*(n-2)
    p=[(0,0)]
    for c in w: a,b={"R":(0,1),"L":(0,-1),"D":(1,0),"U":(-1,0)}[c]; p.append(((p[-1][0]+a)%n,(p[-1][1]+b)%n))
    return p,w
table=[]; snakes={"open":{},"closed":{}}
for n in range(3,24):
    row={"n":n}
    for name,ring in (("open",False),("closed",True)):
        f=f"best_{n}_{int(ring)}.txt"; S=None; cnt=None; searched=False
        if os.path.exists(f):
            t=open(f).read(); g=[l.strip() for l in t.splitlines() if re.fullmatch(r"\s*[X.]+",l)]
            if len(g)==n: S={(i,j) for i in range(n) for j in range(n) if g[i][j]=="X"}; searched=True
            m=re.search(r"total number of snakes ([\d.]+)",t)
            if m: assert float(m.group(1)).is_integer(); cnt=int(float(m.group(1)))
        theorem=n%3==2 and n>=5; formula=n*(2*n-1)//3-(0 if ring else 1); status=None
        if theorem:
            p=order(n,rule(n),True); p=p if ring else p[:-1]; assert S is None or len(S)==len(p); status="proved for every such n"
        elif not ring and n%3==0 and n>=6:                       # n = 3 is an exception: 5 cells fit there
            p,_=dance(n,"S"*(n//3-1)); assert S is None or len(S)==len(p)==formula; status="complete search" if searched else "at least"
        elif S: p=order(n,S,ring); status="complete search"
        else: row[name]=None; continue
        assert len(set(p))==len(p); at={c:k for k,c in enumerate(p)}; L=len(p)
        for k,c in enumerate(p):
            want={(k-1)%L,(k+1)%L} if ring else {q for q in (k-1,k+1) if 0<=q<L}
            assert {at[x] for x in nb(n,c) if x in at}==want
        W=sum(1 for i in range(n) for j in range(n) for q in (((i+1)%n,j),(i,(j+1)%n)) if (i,j) not in at and q not in at)
        assert 3*L==2*n*n-(0 if ring else 1)-W
        row.update({name:L,name+"Waste":W,name+"Count":cnt,name+"CountUpToShifts":cnt//(n*n) if cnt and not ring and cnt%(n*n)==0 else None,
                    name+"Published":(PUB_RING if ring else PUB_OPEN).get(n),name+"Status":status,name+"Searched":searched})
        snakes[name][str(n)]=[list(c) for c in p]
    if row["open"] or row["closed"]: table.append(row)
d={"slug":"11-pipers",
 "board":"n x n board with opposite edges glued (torus, doughnut, wreath). Cells are [row,column], 0-based. Row 0 is next to row n-1, column 0 next to column n-1. Lists are in snake order.",
 "words":{"open":"longest snake with a head and a tail (induced path)","closed":"longest ring: snake biting its own tail (induced cycle)","Waste":"touching pairs of empty cells","Count":"number of longest snakes on the board, shifts / turns / mirror images counted separately","CountUpToShifts":"Count / n^2","Status":"'proved for every such n', 'complete search', or 'at least' (only a lower bound)"},
 "headline":{"n":11,"ring":77,"ringPublishedBefore":73,"open":76},
 "rule":{"empty":"row i, column j is empty when (j - 2*i) mod n is a multiple of 3; all other cells are snake","plain":"every row is the row above moved two squares to the right","works":"n = 5, 8, 11, 14, ... gives the longest ring, n(2n-1)/3 cells, unique up to shifts, turns and mirror images","elsewhere":"for other n the same rule does not give a snake"},
 "dance":{"sizes":[6,9,12,15,18],"cells":"n(2n-1)/3 - 1","start":"moves (R D) repeated n-2 times, then R: one staircase of 2n-3 moves","choices":"n/3 - 1 crossings, each S or T",
   "S":"straight on: if the last move was x and the other staircase direction is y, add x x x and then (y x) repeated n-2 times",
   "T":"turn: add x Y Y and then (X Y) repeated n-2 times (capitals = opposite directions); from now on the last move is Y and the other direction is X",
   "examples":{str(n):{c:dance(n,(c*n)[:n//3-1])[1] for c in ("S","T","ST")} for n in (6,9,12)},
   "longestSnakesNotCountingShifts":{"6":8,"9":16,"12":32,"15":64,"18":128},"note":"complete search: for these sizes the dances are ALL the longest open snakes; any longer list is a guess"},
 "table":table,"snakes":snakes}
for n,v in d["dance"]["longestSnakesNotCountingShifts"].items(): assert [r for r in table if r["n"]==int(n)][0]["openCountUpToShifts"]==v
s=json.dumps(d,separators=(",",":")); open(OUT,"w").write(s); print(len(s)/1024,"KB")
for r in table: print(r["n"],r["open"],r.get("openStatus"),r.get("openCountUpToShifts"),"|",r["closed"],r.get("closedStatus"),r.get("closedCount"))
