s=open('writeout.py').read()
s=s.replace("SKIP=set('''","SKIP=set('''A000276 A001722 A002691 A008544 A010845 A025270 A025273 A025275 A025755 A032357 A049425 A051292 A056541 A061639 A063019 A066223 A071719 A081920 A081921 A087208 A105695 A108524 A126674 A155867 A156849 A166587 A268543 A026243 A014495 A087809 A090826 ")
s=s.replace("    out=[]; cnt={}\n","    ent={a:[z for z in L if not re.search(r'[Pp]roved|[Cc]onfirmed',z[1]['txt'])] for a,L in ent.items()}; ent={a:L for a,L in ent.items() if L}\n    out=[]; cnt={}\n",1)
open('writeout.py','w').write(s)
