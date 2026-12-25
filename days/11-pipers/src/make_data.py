# Collect everything the web page needs into data.json.  Every snake is re-checked here, cell by cell.
# Run in a folder that holds best_<n>_0.txt / best_<n>_1.txt = output of snake_dp for open snakes / rings.
import json, os, re, sys
OUT=sys.argv[1] if len(sys.argv)>1 else "data.json"
PUB={0:{3:5,4:8,5:14,6:21,7:28,8:39,9:50},                                       # OEIS A357359 on 25 Dec 2026
     1:dict(zip(range(3,15),[6,8,15,20,28,40,48,58,73,88,104,126]))}             # OEIS A357358 on 25 Dec 2026
# who confirmed which maximum ("search 1" = snake_dp.cpp, "search 2" = search2.cpp and the search in verify.py, "SAT" = snake_sat.py / count_sat.py,
# "cross-check by rows" = check_rows.cpp, "cross-check by diagonals" = check_diagonals.cpp)
CONFIRMED={"open":{"brute force":range(3,7),"search 1":range(3,19),"search 2":[*range(3,16),17,18],"SAT":[4,5,6,7,8,9,11,12,14],
                   "cross-check by rows":[*range(3,13),14,15,17,18,20],"cross-check by diagonals":[*range(3,16),17,18]},
           "closed":{"brute force":range(3,7),"search 1":range(3,19),"search 2":range(3,19),"SAT":[8,9,11],
                     "cross-check by rows":[*range(3,19),20],"cross-check by diagonals":[*range(3,16),17,18]}}
COUNTED={(20,0):49600,(20,1):80}        # numbers of longest snakes from "check_rows 20 open 22 enum" and "check_rows 20 ring 20 enum"
Z="https://doi.org/10.5281/zenodo."
PRIOR=[  # earlier publications, found on 25 Dec 2026 after the work was done
 {"who":"Samuel Kroger and Hamidreza Validi","date":"2026-12-02","what":"exact open snakes for n = 10, 20, 23: 59, 259, 344","url":"https://arxiv.org/abs/2612.04002"},
 {"who":"VerifyHash","date":"2026-12-15","what":"longest ring = n(2n-1)/3 for n = 5, 8, 11, ... (so 77 for n = 11, where the OEIS says 73), and 140 for n = 15","url":Z+"25235509"},
 {"who":"VerifyHash","date":"2026-12-15","what":"longest open snake = n(2n-1)/3 - 1 for n = 5, 8, 11, ...","url":Z+"25229279"},
 {"who":"VerifyHash","date":"2026-12-15","what":"an open snake of n(2n-1)/3 - 1 cells for n = 12, 15, 18, ...; quotes earlier exact values for n = 12, 15, 18, 21","url":Z+"25234907"},
 {"who":"VerifyHash","date":"2026-12-15","what":"an open snake of 2n(n-1)/3 - 1 cells for n = 10, 16, 22, ... (at least 159 for n = 16)","url":Z+"25234967"},
 {"who":"VerifyHash","date":"2026-12-15","what":"an upper bound for open snakes, n = 7, 10, 13, ...; quotes earlier exact values for n = 10 and 13","url":Z+"25235077"},
 {"who":"VerifyHash","date":"2026-12-15","what":"rings of 2n(n-1)/3 or 2n(n-1)/3 - 4 cells for the other sizes (at least 156 for n = 16, 204 for n = 18); exactly 228 for n = 19","url":Z+"25235681"},
 {"who":"Kristof Szabo","date":"2026-12-22","what":"both formulas for n = 5, 8, 11, ..., proved by computer (Lean); proposed edits to the OEIS with rings up to n = 20 and open snakes up to n = 18, still waiting for the editors on 25 December 2026","url":"https://github.com/gringobeast/torus-snake-lean"}]
NEW=["for n = 5, 8, 11, ... the longest ring is unique up to shifts, turns and mirror images (exactly 4n rings)",
 "the staircase dances for n = 6, 9, 12, ...; for n = 6, 9, 12, 15, 18 they are all the longest open snakes: 8, 16, 32, 64, 128 not counting shifts",
 "the numbers of longest snakes (openCount, closedCount); for n = 5, 8, 11, 14, 17, 20 openCount = 4n^2(5n-7)/3, a pattern without a proof"]
def nb(n,c): i,j=c; return [((i+1)%n,j),((i-1)%n,j),(i,(j+1)%n),(i,(j-1)%n)]
def order(n,S):
    "cells in snake order: from an end if there is one, otherwise once around"
    ends=sorted(c for c in S if sum(x in S for x in nb(n,c))==1); c=(ends or [min(S)])[0]; path=[c]; prev=None
    while True:
        nx=[x for x in nb(n,c) if x in S and x!=prev]
        if not nx: break
        prev,c=c,nx[0]
        if c==path[0]: break
        path.append(c); assert len(path)<=len(S)
    assert len(path)==len(S)==len(set(path)); return path
def walk(n,w):
    p=[(0,0)]
    for c in w: a,b={"R":(0,1),"L":(0,-1),"D":(1,0),"U":(-1,0)}[c]; p.append(((p[-1][0]+a)%n,(p[-1][1]+b)%n))
    return p
def dance(n,ch,x="R",y="D"):
    opp={"R":"L","L":"R","U":"D","D":"U"}; w=(x+y)*(n-2)+x
    for c in ch:
        if c=="S": w+=x*3+(y+x)*(n-2)
        else: x,y,w=opp[y],opp[x],w+x+opp[y]*2+(opp[x]+opp[y])*(n-2)
    return w
def recipe(n,ring):
    "explicit snake for this size (src/proofs.txt), or None for the smallest boards"
    grid=[(i,j) for i in range(n) for j in range(n)]
    if n%3==2 and n>=5: p=order(n,{(i,j) for i,j in grid if (j-2*i)%n%3}); return p if ring else p[:-1]
    if n%3==0 and n>=6:
        if not ring: return walk(n,dance(n,"S"*(n//3-1)))
        k=(n-4)//2; return walk(n,("D"+"DL"*k+"DDRR"+"UR"*k+"R" if n%2==0 else "D"+"RD"*2+"D"+"LD"*(n-4))*(n//3))[:-1]
    if n%3==1 and n>=7:
        R={1,3}|{r for r in range(5,n) if (r-5)%3<2}; S={(i,j) for i,j in grid if (j-2*i)%n in R}
        if n%2: p=order(n,S); return p if ring else p[:-1]
        if not ring: return order(n,(S|{(0,2)})-{(1,1),(1,3)})
        if n>=16: return order(n,(S|{(2,1),(3,3),(4,2)})-{(1,0),(2,2),(3,1),(3,2),(4,3),(4,4),(5,3)})
def dial(n,a):
    S={(i,j) for i in range(n) for j in range(n) if (j-a*i)%n%3}; bad=sum(sum(x in S for x in nb(n,c))!=2 for c in S); left=set(S); k=0
    while left:
        k+=1; st=[left.pop()]
        while st:
            for x in nb(n,st.pop()):
                if x in left: left.discard(x); st.append(x)
    return [bad,k]
table=[]; snakes={"open":{},"closed":{}}
for n in range(3,24):
    row={"n":n}
    for name,ring in (("open",0),("closed",1)):
        f=f"best_{n}_{ring}.txt"; best=None; cnt=None; settled=False; p=recipe(n,ring)
        if os.path.exists(f):
            t=open(f).read(); g=[l.strip() for l in t.splitlines() if re.fullmatch(r"\s*[X.]+",l)]
            if len(g)==n:
                S={(i,j) for i in range(n) for j in range(n) if g[i][j]=="X"}; settled=True
                assert p is None or len(p)<=len(S)
                if p is None or len(p)<len(S): p=order(n,S)
            m=re.search(r"total number of snakes ([\d.]+)",t)
            if m: assert float(m.group(1)).is_integer(); cnt=int(float(m.group(1)))
            m=re.search(r"NO snake with waste <= (\d+)",t)
            if m and not settled:                   # nothing with that little waste: is that enough to rule out every longer snake?
                need=len(p)+(2 if ring and n%2==0 else 1)          # n even: the board is 2-coloured, so rings have even length
                settled=2*n*n-(0 if ring else 1)-3*need<=int(m.group(1))
        if (n,ring) in COUNTED: cnt=COUNTED[n,ring]; settled=True
        L=len(p); at={c:k for k,c in enumerate(p)}; assert len(at)==L
        for k,c in enumerate(p):
            want={(k-1)%L,(k+1)%L} if ring else {q for q in (k-1,k+1) if 0<=q<L}
            assert {at[x] for x in nb(n,c) if x in at}==want
        W=sum(1 for i in range(n) for j in range(n) for q in (((i+1)%n,j),(i,(j+1)%n)) if (i,j) not in at and q not in at)
        assert 3*L==2*n*n-(0 if ring else 1)-W
        if n%3==2 and n>=5: status="proved for every such n"; assert L==n*(2*n-1)//3-(1-ring)
        else: status="complete search" if settled else "at least"
        row.update({name:L,name+"Status":status,name+"Published":PUB[ring].get(n),name+"Waste":W,name+"Count":cnt,name+"ConfirmedBy":(["proof"] if n%3==2 and n>=5 else [])+[k for k,v in CONFIRMED[name].items() if n in v]})
        assert bool(row[name+"ConfirmedBy"])==(status!="at least") and (settled or not cnt)
        if not ring: row["openCountUpToShifts"]=cnt//(n*n) if cnt else None; assert not cnt or cnt%(n*n)==0
        snakes[name][str(n)]=[list(c) for c in p]
    table.append(row)
T={r["n"]:r for r in table}
d={"slug":"11-pipers",
 "board":"n x n board with opposite edges glued (torus, doughnut, wreath). Cells are [row,column], 0-based. Row 0 is next to row n-1, column 0 next to column n-1. Lists are in snake order.",
 "words":{"open":"longest snake with a head and a tail (induced path)","closed":"longest ring: snake biting its own tail (induced cycle)","Waste":"touching pairs of empty cells","Count":"number of longest snakes on the board; shifts, turns and mirror images counted separately","openCountUpToShifts":"openCount / n^2","Published":"value in the OEIS on 25 December 2026 (73 for the ring at n = 11 is wrong); null = not in the OEIS, but see priorWork","Status":"'proved for every such n' and 'complete search' mean exactly the maximum; 'at least' means only that this long snake exists","ConfirmedBy":"which independent checks agree that nothing longer exists"},
 "headline":{"n":11,"ring":77,"ringPublishedBefore":73,"open":76,"ringFirstPublished":"VerifyHash, 15 December 2026","new":"the ring of 77 is the only one, up to shifts, turns and mirror images"},
 "priorWork":PRIOR,"newHere":NEW,
 "rule":{"empty":"row i, column j is empty when (j - 2*i) mod n is a multiple of 3; all other cells are snake","plain":"every row is the row above moved two squares to the right","works":"n = 5, 8, 11, 14, ... gives the longest ring, n(2n-1)/3 cells, unique up to shifts, turns and mirror images"},
 "dial":{"idea":"fill row 0 with .XX.XX. ... .XX.X (empty at 0,3,6,...) and move every row a squares further right than the row above; the number of snake squares is always the same","read":"dial[n][a] = [squares that do not have exactly 2 snake neighbours, number of separate pieces]; [0,1] is a perfect ring",**{str(n):{str(a):dial(n,a) for a in range(n)} for n in (5,8,11,14)}},
 "dance":{"sizes":[6,9,12,15,18],"cells":"n(2n-1)/3 - 1","start":"moves (R D) repeated n-2 times, then R: one staircase of 2n-3 moves","choices":"n/3 - 1 crossings, each S or T",
   "S":"straight on: if the last move was x and the other staircase direction is y, add x x x and then (y x) repeated n-2 times",
   "T":"turn: add x Y Y and then (X Y) repeated n-2 times (capitals = opposite directions); from now on the last move is Y and the other direction is X",
   "examples":{str(n):{c:dance(n,(c*n)[:n//3-1]) for c in ("S","T","ST")} for n in (6,9,12)},
   "longestSnakesNotCountingShifts":{str(n):T[n]["openCountUpToShifts"] for n in (6,9,12,15,18)},"note":"complete search: for these sizes the dances are ALL the longest open snakes; any longer list is a guess"},
 "everySize":{"open":{"n = 0 or 2 (mod 3), n >= 5":"n(2n-1)/3 - 1","n = 1 (mod 3), n >= 7":"2n(n-1)/3 - 1"},
   "ring":{"n = 2 (mod 3), n >= 5":"n(2n-1)/3","n = 0 (mod 3), n >= 6, and n = 7, 13, 19, ...":"2n(n-1)/3","n = 16, 22, 28, ...":"2n(n-1)/3 - 4"},
   "meaning":"a snake this long exists for every such n (proved); exact for n = 2 (mod 3) (proved); for the rest see the Status fields"},
 "table":table,"snakes":snakes}
assert all([a for a in range(n) if d["dial"][str(n)][str(a)]==[0,1]]==[2,n-2] for n in (5,8,11,14))
assert [T[n]["openCountUpToShifts"] for n in (6,9,12,15,18)]==[8,16,32,64,128]
s=json.dumps(d,separators=(",",":")); open(OUT,"w").write(s); print("%.1f KB"%(len(s)/1024))
if __name__=="__main__":
    for r in table: print(r["n"],r["open"],r["openStatus"],r["openCount"],"|",r["closed"],r["closedStatus"],r["closedCount"])
