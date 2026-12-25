# A242396: rows of unit equilateral triangles (row height sqrt(3)/2) meeting the circle of radius n:
# rows between heights k*sqrt3/2 and (k+1)*sqrt3/2 meeting (-n,n): 2*ceil(2n/sqrt3) = 2*min{c: 3c^2>=4n^2}
# (identical to the entry's Small Basic program). Conjectured g.f. (R. Stephan, May 18 2014):
# (-2x^14+4x^13+2x^12+2x^11+2x^10+2x^9+2x^8+4x^7+2x^6+2x^5+2x^4+2x^3+2x^2+4x)/(x^14-x^13-x+1)
from math import isqrt
def a(n):
    c=isqrt(4*n*n//3)
    while 3*c*c<4*n*n: c+=1
    return 2*c
data=[4,6,8,10,12,14,18,20,22,24,26,28,32,34,36,38,40,42,44,48,50,52,54,56,58,62,64,66,68,70,72,74,78,80,82,84,86,88,92,94,96,98,100,102,104,108,110,112,114,116,118,122,124,126,128,130,132,134,138,140,142]
assert [a(n) for n in range(1,62)]==data
num={14:-2,13:4,12:2,11:2,10:2,9:2,8:2,7:4,6:2,5:2,4:2,3:2,2:2,1:4}
g=[0]*200   # series of num/(1-x-x^13+x^14)
for n in range(200):
    g[n]=num.get(n,0)+(g[n-1] if n>=1 else 0)+(g[n-13] if n>=13 else 0)-(g[n-14] if n>=14 else 0)
first=min(n for n in range(1,200) if g[n]!=a(n))
print("first n where g.f. coefficient differs:",first,"gf:",g[first],"true:",a(first))
