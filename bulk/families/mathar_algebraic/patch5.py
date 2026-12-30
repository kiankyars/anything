s=open('parse.py').read()
s=s.replace("'erf','elliptick'","'erf','int','elliptick'")
open('parse.py','w').write(s)
s=open('ev.py').read()
s=s.replace("""        if f=='erf':""","""        if f=='int':  # int_0^x
            return prim('int',E(a[0]),E(a[0]))
        if f=='diff': return vder(E(a[0]))
        if f=='erf':""")
open('ev.py','w').write(s)
