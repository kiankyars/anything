# independent straightforward re-simulation (sets of cells / dictionaries, no shared code) for the counterexamples
import sys
def two(code,N):
    """full plane simulation on a (2N+3)^2 array written independently; yields arrays"""
    S=2*N+5; o=N+2; g=[bytearray(S) for _ in range(S)]; g[o][o]=1; bg=0
    yield g,o
    for n in range(1,N+1):
        nb=(code>>(9*bg))&1; h=[bytearray([nb])*S for _ in range(S)]
        lo,hi=o-n-1,o+n+2
        for i in range(max(lo,1),min(hi,S-1)):
            a,b,c=g[i-1],g[i],g[i+1]; r=h[i]
            for j in range(max(lo,1),min(hi,S-1)): r[j]=(code>>(2*(a[j]+c[j]+b[j-1]+b[j+1])+b[j]))&1
        g=h; bg=nb; yield g,o
def diag(code,N):
    return [[g[o+j][o+j] for j in range(n+1)] for n,(g,o) in enumerate(two(code,N))]
d51=diag(51,37); d115=diag(115,29); d123=diag(123,29)
num=lambda b,w:int(''.join(map(str,b)),w)
print('A285563 rule 51 origin->corner decimal n=34..37',[num(d51[n],2) for n in range(34,38)],[bin(num(d51[n],2)) for n in (34,36)])
print('A285842 rule 115 n=26,28',num(d115[26],10),num(d115[28],10))
print('A285945 rule 123 corner->origin n=26,28',num(d123[26][::-1],10),num(d123[28][::-1],10))
print('A285946 rule 123 origin->corner n=26,28',num(d123[26],10),num(d123[28],10))
row={0:1}; mid=[1]; bg=0
for n in range(1,70):
    new={}
    for i in range(-n-1,n+2):
        t=(row.get(i-1,bg)<<2)|(row.get(i,bg)<<1)|row.get(i+1,bg); new[i]=(137>>t)&1
    bg=(137>>(7*bg))&1; row=new; mid.append(row[0])
print('A267514 rule 137 middle column bits',''.join(map(str,mid)))
print('period-7 prediction for k=56..69:',[(k,mid[k],mid[k-7]) for k in range(56,70)])
