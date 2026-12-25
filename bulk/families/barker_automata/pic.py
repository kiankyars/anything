import sys
def sim(code,N,rows,ns):
    W=N+3; cur=[[0]*W for _ in range(W)]; cur[0][0]=1; bg=0; out={}
    for n in range(N+1):
        if n in ns: out[n]=[[cur[x][y] for x in range(y,n-y+1)] for y in range(rows)]
        nb=(code>>(9 if bg else 0))&1; nx=[[nb]*W for _ in range(W)]
        L=min(n+2,W-1)
        for x in range(L):
            for y in range(L): nx[x][y]=(code>>(2*(cur[x+1][y]+cur[abs(x-1)][y]+cur[x][y+1]+cur[x][abs(y-1)])+cur[x][y]))&1
        cur=nx; bg=nb
    return out
r=int(sys.argv[1]); o=sim(r,64,5,(60,61,62,63,64))
for n in sorted(o):
    print(r,'n',n)
    for y,row in enumerate(o[n]): print(' '*y+''.join('#' if v else '.' for v in row))
