s=open('ev.py').read()
s=s.replace("""    if t=='neg': return -ratconst(ast[1])""","""    if t=='neg': return -ratconst(ast[1])
    if t=='fact':
        import math
        q=ratconst(ast[1]); return Fr(math.factorial(int(q)))""",1)
s=s.replace("""    if t=='neg': a=E(ast[1]); return V(-a.s,-a.k)""","""    if t=='neg': a=E(ast[1]); return V(-a.s,-a.k)
    if t=='fact': return vc(ratconst(ast))""",1)
open('ev.py','w').write(s)
s=open('main.py').read()
s=s.replace("consts[mm.group(1)]=Fr(int(mm.group(2)))","consts[mm.group(1)]=Fr(int(mm.group(2)))\n        for q in consts: raw.pop(q,None)")
open('main.py','w').write(s)
