from ep import *
def fitc(c,w):
    d=w//2+1; bas=[th3(1)**(2*w-4*j)*(th2(1)**4*Fr(1,16))**j for j in range(d)]; S=[]
    for j,x in enumerate(bas):
        v0,cc_=series(x,d+1); S.append([Fr(0)]*int(v0)+cc_)
    rem=[Fr(x) for x in c[:d]]; F=EP({})
    for j in range(d):
        k=rem[j]/S[j][j]; F=F+k*bas[j]; rem=[rem[i]-k*S[j][i] for i in range(d)]
    return F
b='formula lines (Irvine) of the sequence, A002609 and A002611: V = theta_3^2*(eta(2t)*eta(4t))^8, U(n) = V(2n)+16*V(n), J(n) = 64*V(n)-V(4n)/4'
EXTRA={a:(fitc([0]+entry(a)[1],9),b) for a in ('A002612','A002613')}
