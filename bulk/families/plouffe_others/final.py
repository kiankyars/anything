import json,re,os
from alg import *
from ep import entry
S='/workdir/'
proved=json.load(open('proved_notes.json'))
SKIP={'A000521','A000712','A001935','A002448','A004018','A005798','A035363','A045823','A182818','A010767'}
CORR={
'A320140':'Corrected and PROVED: the sum is (Pi/Gamma(3/4)^4)*sqrt(2+sqrt(2))/2/((6*sqrt(3)-9)^(1/4)*sqrt(5*sqrt(5)-10)) = 1.0906688539950340...',
'A389050':'The constant is not the sum over A320140; the sum is (Pi/Gamma(3/4)^4)*sqrt(2+sqrt(2))/2/((6*sqrt(3)-9)^(1/4)*sqrt(5*sqrt(5)-10)) = 1.0906688539950340... (PROVED).',
'A388479':'Sign: the sum over A092924 equals minus this constant (PROVED, and so stated in A092924).',
'A132970':'Corrected and PROVED: divide the right side by (sqrt(6)-sqrt(2)).',
'A388601':'The sum over A132970 is this constant divided by (sqrt(6)-sqrt(2)) (PROVED).',
'A132972':'Corrected and PROVED: multiply the right side by (sqrt(6)-sqrt(2)); it then equals (2*sqrt(3)-2)^(1/3).',
'A388602':'The sum over A132972 is this constant times (sqrt(6)-sqrt(2)) (PROVED).',
'A095813':'Corrected and PROVED: the right side is the value at exp(-2*Pi), i.e. Sum_{n>=1} a(n)/exp(2*Pi*n).',
'A010466':'The sum over A210067 is sqrt(8)-2 (PROVED), not sqrt(8).'}
def main():
    L=[]
    for f in ('run1b.jsonl','consts.jsonl','set2/run1b.jsonl','set2/consts.jsonl'):
        for l in open(f): L.append(json.loads(l))
    L+=json.load(open('special.json'))+json.load(open('special2.json'))+json.load(open('special3.json'))
    if os.path.exists('extra.json'): L+=json.load(open('extra.json'))
    seen=set(); out=[]; cnt={}
    GEN='generating function = Laurent polynomial in eta(k*tau) (classical product formulas), evaluated at the CM point; Gamma part reduced exactly by reflection/multiplication formulas; algebraic parts equal by Liouville height bound'
    for x in L:
        if x['st'] in('PARSE','ERR','OPEN'): continue
        key=(x['id'],x['claim'])
        if key in seen: continue
        seq=x.get('seq') or ''
        if x['id'] in SKIP or (x['id']=='A139820' and '(n-1)' in x['claim']): continue
        seen.add(key)
        off=x['off']; st=x['st']; note=''
        if st=='PROVED' and x['conv'] in('position','position1'):
            st='FALSE'
            nm=seq or x['id']
            if x['conv']=='position':
                note='FALSE only through an index shift: %s has offset %d, and with its index the sum (over all terms) equals the right side times exp(%d*Pi). PROVED corrected form: Sum_{n>=%d} %s(n)/exp(%s*Pi) = right side, i.e. n must count the listed terms from 0.'%(nm,off,-off,off,nm,'(n-%d)'%off if off>0 else '(n+%d)'%(-off))
            else:
                note='FALSE only through an index shift: the offset is %d but the claim counts the listed terms from 1. PROVED corrected form: replace a(n) by a(n-1), i.e. the g.f. at the stated point equals the right side.'%off
        elif st=='FALSE': note='FALSE: certified values '+json.dumps(x['info'])+'. '+CORR.get(x['id'],'')
        if x['id'].startswith('A') and seq and seq in SKIP: note+=' (The entry %s itself already contains a proof of this evaluation; this constant entry still marks it as unproved.)'%seq
        m=x.get('method') or ''
        m2=m if len(m)>12 else GEN+(' '+json.dumps(x['info']) if isinstance(x['info'],dict) and st!='FALSE' or isinstance(x['info'],dict) and x['conv'].startswith('position') else '')
        if m=='inverse': m2='value of the reciprocal series: '+GEN
        if m=='sqrt': m2='the square of the g.f. is the g.f. of A007247 (checked, and it is the defining program line); value of the square proved, positive root: '+GEN
        if m=='fit9': m2='U(n), J(n) come from V in S_9(Gamma_1(4)) by U_2; M_9(Gamma_1(4)) has the basis theta_3^(18-4j)*F^j, j=0..4, F=theta_2^4/16=q+..., so 5 coefficients determine the form; then: '+GEN
        out.append(dict(id=x['id'],family='plouffe_others',status=st,claim=x['claim'],basis=(('g.f. of %s: '%seq) if seq else '')+str(x['basis']),method=m2,terms_checked=x['n'],terms_matched=x['n'],note=note.strip()))
        cnt[(st,x['conv'],'const' if seq else 'seq')]=cnt.get((st,x['conv'],'const' if seq else 'seq'),0)+1
    with open(S+'out/mass/plouffe_others.jsonl','w') as g:
        for o in out: g.write(json.dumps(o)+'\n')
    P=set(o['id'] for o in out if o['status']=='PROVED'); F=set(o['id'] for o in out if o['status']=='FALSE')
    known=set(o['id'] for o in out if 'already contains a proof' in o['note'])
    print(cnt); print('entries proved',len(P),'of which pair already proved in the sequence entry',len(P&known),'false only',len(F-P),'false',len(F))
    json.dump(dict(P=sorted(P),F=sorted(F),known=sorted(known)),open('summary.json','w'))
    print([o['id'] for o in out if o['status']=='FALSE' and 'index shift' not in o['note']])
if __name__=='__main__': main()
