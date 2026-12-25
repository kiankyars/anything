# run the engine on all short cuts and compare with every published term
import subprocess,re,sys
O=[1,7,42,234,1264,6776,36094,190560,997774,5199588,27025854,140092710,723510594,3720320512,19044051770,97051434120,492383872912,2486705768206]
C=[1,7,18,50,120,418,2114,10140,41544,164022,730136,3770982,20541820,110476618,580834748,3013771544,15539996378,79715421726]
exe=sys.argv[1]; seenO={}; seenC={}
for l in ("1,2,3","3,4,5","5,6,7","7,8,9"):
    out=subprocess.run([exe,"path",l,"0","63"],capture_output=True,text=True).stdout
    t=[x for x in out.splitlines() if x.startswith("TOTAL")][0]
    for a,b,v in re.findall(r"(\d+)\+(\d+)=(\d+)",t):
        k=int(a)+int(b); assert seenO.setdefault(k,int(v))==int(v); 
    out=subprocess.run([exe,"loops",l,"0","44"],capture_output=True,text=True).stdout; tot={}
    for x in out.splitlines():
        m=re.match(r"X (\d+) (\d+) (.*)",x)
        for a,b,v in re.findall(r"(\d+)\+(\d+)=(\d+)",m[3]): tot[a,b]=tot.get((a,b),0)+int(m[2])*int(v)
    for (a,b),v in tot.items(): k=int(a)+int(b); assert seenC.setdefault(k,v)==v,(k,a,b,v,seenC[k])
print("open  rows",[k+1 for k in seenO if k+1<=18 and seenO[k]==O[k]],"wrong",[k+1 for k in seenO if k+1<=18 and seenO[k]!=O[k]])
print("closed rows",[k for k in seenC if k<=18 and seenC[k]==C[k-1]],"wrong",[k for k in seenC if k<=18 and seenC[k]!=C[k-1]])
