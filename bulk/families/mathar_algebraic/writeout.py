import json,re,sys,glob
P0='/workdir/'
d=json.load(open('data.json')); D=d['D']; pool=d['pool']
CONJ=re.compile(r'[Cc]onjectur|[Ee]mpiric|[Aa]pparently|[Gg]uess|[Ii]t seems|[Hh]euristic|[Ss]uperseeker|GFUN|gfun|[Pp]louffe')
def inblock(r,tag,line):
    """is the line inside a (Start)..(End) block whose header is a conjecture?"""
    L=r.get(tag,[]); st=None
    for x in L:
        if '(Start)' in x: st=x
        if x==line: return bool(st and CONJ.search(st))
        if '(End)' in x: st=None
    return False
PR=re.compile(r"((conjecture|recurrence)[^.]{0,160}(is true|are true|proved|proven|follows|is correct|confirmed|easily obtained|can be proved))|((proof|proved|proven|confirmed|confirms|follows)[^.]{0,120}(Mathar|conjecture|recurrence))|sumrecursion|MulZeil",re.I)
SKIP=set('''A002104 A002627 A032123 A045406 A108704 A162477 A176677 A228197 A228404 A348410 A001711 A001712 A007526 A007857 A014484 A025166 A025244 A026019 A037958 A047098 A051960 A066534 A080958 A081672 A081673 A081923 A087214 A102879 A105696 A106271 A106272 A112700 A112701 A114121 A127275 A127628 A128740 A128743 A136304 A155587 A160906 A174171 A177113 A177115 A177117 A177118 A177122 A185089 A208425 A220902 A226316 A242566 A337499 A383700 A386566 A003435 A051397 A105750 A000276 A001722 A002691 A008544 A010845 A025270 A025273 A025275 A025755 A032357 A049425 A051292 A056541 A061639 A063019 A066223 A071719 A081920 A081921 A087208 A105695 A108524 A126674 A155867 A156849 A166587 A268543 A026243 A014495 A087809 A090826 A000781 A091540 A091593 A094294 A094822 A094856 A097814 A098662 A099576 A103137 A105872 A107231 A111053 A111883 A112243 A116421 A118650 A122648 A125189 A126324 A127361 A135339 A138289 A139262 A152225 A165968 A176678 A177111 A177265 A182959 A183204 A185010 A192989 A200312 A210474 A215448 A217596 A219314 A240688 A258902 A263986 A268447 A268553 A351933 A380962 A383701 A396722'''.split())
def provedtext(a):
    r=D[a]; out=[]
    for t in('F','C','o'):
        for x in r.get(t,[]):
            if PR.search(x) and 'Mathar' in ' '.join(r.get('F',[])+r.get('C',[])): out.append(x)
    return out
def basis(q):
    i=q['info']; return {'N':'NAME: ','F':'FORMULA line: ','C':'COMMENT line: '}[i['tag']]+i['line'][:400]
import os
DER=json.load(open('deriv.json'))
FIXED=json.load(open('fixed.json')) if os.path.exists('fixed.json') else {}
if __name__=='__main__':
    best={}
    for f in sorted(glob.glob('raw_*.jsonl')):
        for l in open(f):
            r=json.loads(l)
            for q in r.get('res') or []:
                i=q['info']
                if CONJ.search(i['line']) or inblock(D[r['id']],i['tag'],i['line']): q['st']='COND:'+q['st']
                k=(r['id'],q['txt']); rk={'PROVED':0,'FALSE':(1 if 'SHIFT' in q['x'] else 1.5),'COND:PROVED':2,'OPEN':3}.get(q['st'],4)
                if k not in best or rk<best[k][0]: best[k]=(rk,q)
    for f in sorted(glob.glob('raw_rec*.json')):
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
    for (a,t),(rk,q) in best.items(): ent.setdefault(a,[]).append((rk,q))
    ent={a:[z for z in L if not re.search(r'[Pp]roved|[Cc]onfirmed|[Vv]erified',z[1]['txt'])] for a,L in ent.items()}; ent={a:L for a,L in ent.items() if L}
    out=[]; cnt={}
    for a in sorted(ent):
        L=sorted(ent[a],key=lambda z:z[0]); rk,q=L[0]; i=q['info']
        if a in SKIP: cnt['skipped']=cnt.get('skipped',0)+1; continue
        st={0:'PROVED',1:'FALSE',1.5:'FALSE'}.get(rk,'OPEN')
        o=int(re.match(r'-?\d+',D[a]['O'][0]).group())
        note=[]
        if st=='PROVED':
            note.append('recurrence holds for all n >= %d'%q['n0'])
            if q['x']!='[]': note.append('fails exactly at n = %s among n >= offset+order'%q['x'][:120])
        elif st=='FALSE':
            m=re.match(r'SHIFT (-?\d+) \(n>=(\d+)\) (.*)',q['x'])
            note.append('fails already for the published terms, at n = %s'%(m.group(3) if m else q['x'])[:60])
            if m: note.append('index shift: it is true, and proved here for all n >= %s, if every coefficient p_k(n) is replaced by p_k(n%+d), i.e. it was written for another offset'%(m.group(2),-int(m.group(1))))
            if a in FIXED: note.append(FIXED[a])
        else: note.append('no conclusion: '+q['st']+' '+q['x'][:80])
        if i['shift']: note.append('the formula line gives a(n) as the coefficient of x^(n%+d)'%i['shift'])
        if i['bad'] and i['kind']=='r': note.append('the quoted recurrence itself fails for the published terms at n = %s; it was used only beyond'%i['bad'])
        elif i['bad']: note.append('the formula line differs from the published terms at n = %s; those terms were taken from the data'%i['bad'])
        elif i['cor']: note.append('low terms of the formula below the offset removed: '+str(i['cor']))
        if DER.get(a): note.append('derivation of the g.f.: '+DER[a])
        if 'recurrence formula a(n+1)' in i['line'] and i['tag']=='N': note.append('equation for the g.f. derived from the NAME, see METHOD.md')
        for rk2,q2 in L[1:]:
            note.append({0:'also PROVED (n >= %s): '%q2['n0'],1:'also examined, FALSE: ',1.5:'also examined, FALSE: ',2:'also (conditional): '}.get(rk2,'also examined, open: ')+q2['txt'][:600])
        out.append({'id':a,'family':'mathar_algebraic','status':st,'claim':q['txt'],'basis':basis(q),'basis_expression':i['used'],'method':('consequence of the recurrence in the basis line: exact elimination over Q(n) (Ore algebra)'+(', auxiliary recurrence of order %d for the defect and vanishing initial values'%i['deg'] if i.get('deg') else ', the defect is identically 0')) if i['kind']=='r' else 'exact differential-operator identity L(y) = polynomial in the function field Q(x)[radicals/algebraic]%s (%s)'%(' with %d transcendental generators'%i['gens'] if i['gens'] else '',{'o':'o.g.f.','e':'e.g.f.','r':''}[i['kind']]),'terms_checked':i['nt'],'terms_matched':i['ok'],'note':'; '.join(note)})
        cnt[st]=cnt.get(st,0)+1
    open(P0+'out/mass/mathar_algebraic.jsonl','w').write(''.join(json.dumps(x)+'\n' for x in out))
    print(cnt)
    if len(sys.argv)>1:
        for x in out:
            pt=provedtext(x['id'])
            if pt: print(x['id'],x['status'],'||',' ## '.join(p[:200] for p in pt[:2]))
        for (a,t),(rk,q) in best.items():
            if q['st'].startswith('COND'): print('COND',a,q['info']['line'][:160])
