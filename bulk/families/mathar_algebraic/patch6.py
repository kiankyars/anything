s=open('writeout.py').read()
s=s.replace("""    ent={}
    for (a,t)""","""    for f in sorted(glob.glob('raw_rec*.json')):
        for l in open(f):
            r=json.loads(l)
            for q in r['res']:
                if q['st']!='PROVED': continue
                if CONJ.search(q['line']) or inblock(D[r['id']],q['tag'],q['line']): continue
                k=(r['id'],q['txt'])
                if k in best and best[k][0]<=0: continue
                bn=len(q['badn'])
                best[k]=(0,{'txt':q['txt'],'rec':q['rec'],'st':'PROVED','n0':q['n0'],'x':str(q['fails'] or []),'info':{'tag':q['tag'],'line':q['line'],'used':q['used'],'kind':'r','shift':0,'bad':q['badn'],'cor':{},'ok':q['nt']-bn,'nt':q['nt'],'gens':0,'lev':[],'deg':q['deg']}})
    ent={}
    for (a,t)""")
s=s.replace("""'method':'exact""","""'method':('consequence of the recurrence in the basis line: exact elimination over Q(n) (Ore algebra)'+(', auxiliary recurrence of order %d for the defect and vanishing initial values'%i['deg'] if i.get('deg') else ', the defect is identically 0')) if i['kind']=='r' else 'exact""")
s=s.replace("{'o':'o.g.f.','e':'e.g.f.'}[i['kind']]","{'o':'o.g.f.','e':'e.g.f.','r':''}[i['kind']]")
open('writeout.py','w').write(s)
