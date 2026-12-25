s=open('parse.py').read()
s=s.replace("'binomial','2f1'","'erf','elliptick','elliptice','binomial','2f1'")
open('parse.py','w').write(s)
s=open('ev.py').read()
s=s.replace("""        if f in('asinh','arcsinh'):""","""        if f=='erf':      # convention: Pi is replaced by 1 (only for formulas homogeneous of degree 0 in Pi)
            u=E(a[0]); u2=mul(u,u); g=vexp(V(-u2.s,-u2.k)); p=prim('erf',u,mul(g,vder(u))); return mul(vc(2),p)
        if f in('elliptick','elliptice'):   # K(k)=Pi/2 2F1(1/2,1/2;1;k^2), E(k)=Pi/2 2F1(-1/2,1/2;1;k^2), Pi->1 as above
            u=E(a[0]); return mul(vc(Fr(1,2)),vhyper([Fr(1,2) if f[-1]=='k' else Fr(-1,2),Fr(1,2)],[1],mul(u,u)))
        if f in('asinh','arcsinh'):""")
s=s.replace("""        if ast[1] in env: return env[ast[1]]""","""        if ast[1] in env: return env[ast[1]]
        if ast[1]=='Pi': return vc(1)""")
open('ev.py','w').write(s)
s=open('main.py').read()
s=s.replace("ast,pos,p=parse_prefix(x,[var]+[k for k in consts","ast,pos,p=parse_prefix(x,[var]+(['Pi'] if re.search(r'erf|Elliptic',x) else [])+[k for k in consts")
s=s.replace("""    if fails and fails[-1]>=top-3 and len(fails)>5: return 'FALSE',fails[0],fails""","""    if fails and fails[-1]>=top-3 and len(fails)>5:
        alt=''
        if not sh:
            for q in (1,-1,2,-2,3,-3,4,-4):
                rec2={k:p(fmpq_poly([-q,1])) for k,p in rec.items()}
                r2=test(rec2,kind,y,s,o,t,True)
                if r2[0]=='PROVED': alt='SHIFT %d (n>=%s) '%(q,r2[1]); break
        return 'FALSE',fails[0],alt+str(fails)""")
s=s.replace("def test(rec,kind,y,s,o,t):","def test(rec,kind,y,s,o,t,sh=False):")
open('main.py','w').write(s)
