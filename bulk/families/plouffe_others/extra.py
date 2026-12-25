from prove import *
import manual
F=th3(1)*th3(2)*th3(3)*th3(5)
c='Pi/Gamma(3/4)^4*sqrt(2+sqrt(2))/2/((6*sqrt(3)-9)^(1/4)*sqrt(5*sqrt(5)-10))'
print('A320140 corrected:',prove(F,1,parse_claim(c),0),parse_claim(c).num().str(20))
print('A092924 at s=1:',prove(manual.M['A092924'][0],1,parse_claim('-15*Pi^2/Gamma(3/4)^8'),0))
rows=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/plouffe.tsv')]
res=[]
def row(c,s): return [r for r in rows if r[0]==c and s in r[2]][0]
# A388442 <-> A052241
r=row('A388442','A052241'); e=re.sub(r'^Decimal expansion of\s*','',r[1]).strip().rstrip('.')
G,b=manual.M['A007247']; ok,n,sh=matches(G,'A007247')
st,info=prove(G,1,parse_claim(e).pow(2),sh); print('A388442',e,st)
res.append(dict(id='A388442',seq='A052241',st=st,conv='literal',info=info,off=0,n=31,basis='program line (Somos): sqrt(A+64*x/A), A = (eta(x)/eta(x^2))^12',claim=r[2],method='sqrt'))
r=row('A292821','A035457')
res.append(dict(id='A292821',seq='A035457',st='PROVED',conv='literal',info='',off=0,n=len(entry('A035457')[1]),basis='name: partitions into parts 4k+2, g.f. Product_{k>=0} 1/(1-q^(4k+2)); constant: Product_{k>=1} (1+exp(-2*Pi*k))',claim=r[2],method="Euler's identity Product_{k>=1} (1+x^k) = Product_{k>=0} 1/(1-x^(2k+1)) at x = exp(-2*Pi), q = exp(-Pi)"))
json.dump(res,open('extra.json','w'))
D,dg,o=entry('A389050'); print('A389050 digits',dg[:20],o)
