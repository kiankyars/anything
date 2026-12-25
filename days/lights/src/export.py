# export kernel types of the n x n board: line1: n k N z ntypes ; then lines "t m cells..."
import sys
from base import kernel, types
n=int(sys.argv[1])
ker,t=types(n)
k=len(ker); N=n*n
z=len(t.get(0,[]))
items=[(c,l) for c,l in t.items() if c]
with open(f"types{n}.txt","w") as f:
    f.write(f"{n} {k} {N} {z} {len(items)}\n")
    for c,l in sorted(items):
        f.write(f"{c} {len(l)} "+" ".join(map(str,l))+"\n")
    f.write("ker "+" ".join(str(v) for v in ker)+"\n")
print(n,k,N,z,len(items))
