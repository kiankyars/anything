# Build certificates for a(n):
#  lower bound: a press pattern x; the lamp pattern y = A x is solvable and EVERY solution (x + kernel) needs
#               >= L presses (checked by enumerating the whole coset);
#  upper bound: a flag in column-type space (peeling) giving a(n) <= z + sum floor(M_i/2).
import sys, json, random
sys.path.insert(0,'.')
from base import kernel
from peel import load as load_types, run as peel_run
def press(n,x):
    y=0
    for r in range(n):
        for c in range(n):
            if x>>(r*n+c)&1:
                for dr,dc in ((0,0),(1,0),(-1,0),(0,1),(0,-1)):
                    a,b=r+dr,c+dc
                    if 0<=a<n and 0<=b<n: y^=1<<(a*n+b)
    return y
def coset_min(x,ker):
    k=len(ker); best=bin(x).count('1'); arg=x; cur=x
    for i in range(1,1<<k):
        low=(i&-i).bit_length()-1; cur^=ker[low]; w=bin(cur).count('1')
        if w<best: best=w; arg=cur
    return best,arg
def from_B(n,B,typesfile):
    f=open(typesfile); n_,k,N,z,T=map(int,f.readline().split()); x=0; zc=[]
    rows=[f.readline().split() for _ in range(T)]
    for j,row in enumerate(rows):
        m=int(row[1]); cells=list(map(int,row[2:2+m])); a=(B[j]+m)//2
        for c in cells[:a]: x|=1<<c
    # zero-type cells: all pressed
    allc=set(range(N)); typed=set()
    for row in rows: typed|=set(map(int,row[2:2+int(row[1])]))
    for c in allc-typed: x|=1<<c
    return x
if __name__=="__main__":
    n=int(sys.argv[1]); resfile=sys.argv[2]
    B=None
    for line in open(resfile):
        if line.startswith("B "): B=list(map(int,line.split()[1:]))
    ker=kernel(n)
    x=from_B(n,B,f"types{n}.txt")
    L,opt=coset_min(x,ker)
    y=press(n,x); assert press(n,opt)==y
    print(f"n={n} certified lower bound L={L}  (pattern lamps on: {bin(y).count('1')}, optimal press set size {bin(opt).count('1')})")
    json.dump({"n":n,"L":L,"lamps":hex(y),"press":hex(opt)},open(f"cert{n}.json","w"))
