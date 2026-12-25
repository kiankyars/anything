#!/usr/bin/env python3
"""build_data.py OUT : collect the results (final.json) and the complete picture lists into data.json for the web page.
build_data.py OUT hexonly : refresh only the hexagon section"""
import json,subprocess,sys,os
D=os.path.dirname(os.path.abspath(__file__))+'/..'
FIN={int(k):v for k,v in json.load(open(D+'/final.json')).items()}
def gen(w,l,o,k=0): # all islands of one box, or k uniformly random ones
    a=[D+'/swan_gen',str(w),str(l),str(o),'0']+([str(k),'7'] if k else [])
    return subprocess.run(a,capture_output=True,text=True,check=True).stdout.split()
def copies(t):
    g=t.split('/')
    for _ in range(4):
        g=[''.join(x) for x in zip(*g[::-1])]; yield '/'.join(g); yield '/'.join(r[::-1] for r in g)
std=lambda t:min(copies(t))
def expand(g):
    n=2*len(g)-1
    return [''.join(g[r//2][c//2] if r%2==c%2==0 else 'o' if r%2 and c%2 else '#' for c in range(n)) for r in range(n)]
def hexrows(cells): # rows of a slanted grid, lakes marked
    A=set(map(tuple,cells)); Q=max(q for q,_ in A); R=max(r for _,r in A); N6=[(1,0),(-1,0),(0,1),(0,-1),(1,-1),(-1,1)]
    seen={(-1,-1)}; todo=[(-1,-1)]
    while todo:
        q,r=todo.pop()
        for a,b in N6:
            p=(q+a,r+b)
            if -1<=p[0]<=Q+1 and -1<=p[1]<=R+1 and p not in A and p not in seen: seen.add(p); todo.append(p)
    return '/'.join(''.join('#' if (q,r) in A else '.' if (q,r) in seen else 'o' for q in range(Q+1)) for r in range(R+1))
def hexagons():
    H=json.load(open(D+'/hex_free.json'))
    return dict(note='the same question with hexagon tiles; rows of a slanted grid: (column q, row r) touches (q+1,r),(q-1,r),(q,r+1),(q,r-1),(q+1,r-1),(q-1,r+1); draw at x = q + r/2, y = r*0.866',
        table=[dict(lakes=int(n),hexagons=e['cells'],islands=e['islands'],fixed=e['fixed']) for n,e in H.items()],
        islands={n:[hexrows(f) for f in e['shapes']] for n,e in H.items()})
if len(sys.argv)>2 and sys.argv[2]=='hexonly': # refresh only the hexagon section of an existing file
    out=json.load(open(sys.argv[1])); out['hexagons']=hexagons(); json.dump(out,open(sys.argv[1],'w'),separators=(',',':'))
    print('hexagon section refreshed',[ (r['lakes'],r['islands']) for r in out['hexagons']['table']]); sys.exit()
islands={}; samples={}
for n in sorted(FIN):
    e=FIN[n]
    if e['free']<=120 and n<=55 and (n<=26 or e['free']<=30):
        s=set()
        for b in e['boxes']: s|={std(x) for x in gen(b[0],b[1],b[2])}
        assert len(s)==e['free'],(n,len(s),e['free'])
        islands[n]=sorted(s,key=lambda t:(-t.count('/'),t))
    elif n<=43: # a few uniformly random ones from the most productive box
        b=max(e['boxes'],key=lambda b:b[3]); samples[n]=sorted({std(x) for x in gen(b[0],b[1],b[2],6)})
known=set(range(1,9))|{21,85}
table=[]
for n in sorted(FIN):
    e=FIN[n]
    table.append(dict(lakes=n,squares=e['n'],islands=e['free'],fixed=e['fixed'],new=n not in known,boxes=[[b[0],b[1],b[2],b[3],b[5],b[6],b[7],b[8],b[9]] for b in e['boxes']]))
seed='###./#o##/##o#/.##.'
fam=[seed.split('/')]
for _ in range(3): fam.append(expand(fam[-1]))
kr=['###/#o#/##.'.split('/')]
for _ in range(3): kr.append(expand(kr[-1]))
def corners(t): # square box in which the sea is exactly three separate corner squares
    g=t.split('/'); m=len(g)-1; s=[(r,c) for r,x in enumerate(g) for c,ch in enumerate(x) if ch=='.']
    return len(g[0])==m+1 and len(s)==3 and all(r in (0,m) and c in (0,m) for r,c in s)
third=[t for t in islands.get(26,[]) if corners(t)]
out=dict(
 title='Seven swans a-swimming: smallest islands with n lakes',
 grid='square', symbols={'#':'land','o':'lake','.':'sea'},
 rules='Land squares must be joined edge to edge into one piece. A lake is water that cannot reach the open sea through edges; lakes may touch at corners. Islands that are turned or mirrored copies count once.',
 standard_form='rows joined with "/"; of the 8 turned and mirrored copies the one that comes first in ASCII order (# before . before / before o)',
 table_columns=dict(lakes='n',squares='smallest possible number of land squares',islands='number of different smallest islands',fixed='number when turned and mirrored copies are counted separately',new='true if the count was not in the literature we found',boxes='[width, length, sea squares in the box, islands in this box, unchanged by left-right mirror, by top-bottom mirror, by half turn, by one diagonal mirror, by a quarter turn]'),
 table=table, unique=[n for n in sorted(FIN) if FIN[n]['free']==1],
 islands={str(k):v for k,v in islands.items()}, samples={str(k):v for k,v in samples.items()},
 family=dict(seed=seed,note='doubling (rows and columns counted from 0): square (a,b) moves to (2a,2b); squares with both coordinates odd become lakes; the rest is land. Lakes 2 -> 11 -> 47 -> 191 -> 767 ...',lakes=[3*4**k-1 for k in range(4)],pictures=['/'.join(g) for g in fam],older_family=dict(lakes=[(4**k-1)//3 for k in range(1,5)],pictures=['/'.join(g) for g in kr])))
if third: out['family']['third_family']=dict(seed=third[0],lakes=[107,431,1727],pictures=['/'.join(expand(third[0].split('/')))],
  note='of the three smallest islands with 26 lakes only this one has its sea in three separate corners; doubling it gives the only smallest island with 107, 431, 1727, ... = 27*4^k-1 lakes')
if os.path.exists(D+'/hex_free.json'): out['hexagons']=hexagons()
json.dump(out,open(sys.argv[1],'w'),separators=(',',':'))
print('islands lists',{k:len(v) for k,v in islands.items()}); print('samples',{k:len(v) for k,v in samples.items()}); print('bytes',os.path.getsize(sys.argv[1]),'unique',out['unique'])
