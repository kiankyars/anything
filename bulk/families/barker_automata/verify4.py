from verify3 import *
import verify3
def run(files,outf,openids=None):
    ent={}
    for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
    axc={};dgc={}
    for f in files:
        if not os.path.exists(W+f): continue
        for l in open(W+f):
            try: d=json.loads(l)
            except: continue
            if d['axis'] and d['rule'] not in axc: axc[d['rule']]=d
            if d['diag'] and 'cones' not in d and d['rule'] not in dgc: dgc[d['rule']]=d
    out=open(W+outf,'w')
    for a,r,t in json.load(open(W+'open.json')):
        if r=='other': continue
        e=ent[a]; name=e['name']
        if 'dimensional' not in name: continue
        c=C2[r]; w=2 if name.startswith('Decimal') else 10
        if 'x-axis' in name and r in axc:
            d=axc[r]; P,K=d['P'],d['K']; K1=max(K,1)
            seq=[int(s[::-1],w) for s in c['ax']] if 'from the left edge' in name else [int(s,w) for s in c['ax']]; D=pmul(fac(1,P),fac(w**P,P)); b=2*(K1+P-1)
            what='x-axis'
        elif 'diagonal' in name and r in dgc:
            d=dgc[r]; P,K=d['P'],d['K']; K1=max(K,1)
            if 'from the corner to the origin' in name: seq=[int(s[::-1],w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(1,P)); DB=pmul(fac(w*w,2),fac(w,2))
            else: seq=[int(s,w) for s in c['dg']]; D=pmul(fac(w**P,2*P),fac(w**P,P)); DB=pmul(fac(1,2),fac(w,2))
            b=3*(K1+P-1)
            if any(c['bg']): b=max(b+len(DB)-1,len(D)-1+len(DB)-2); D=pmul(D,DB)
            what='diagonal'
        else: continue
        emit(out,e,seq,D,b,f'partial description with unknown cells (P={P}, K={K}, {d["known"]} of {d["of"]} classes determined, all classes of the {what} determined), proved by induction'+('; fan of 4 unimodular cones with the front x+4y=n, on the axis the coordinates are (x, n-x)' if 'cones' in d else ''))
    print(verify3.st)
def run5():
    ent={}
    for l in open(W+'entries.jsonl'): e=json.loads(l); ent[e['id']]=e
    axc={}
    for l in open(W+'abs3.jsonl'):
        d=json.loads(l)
        if d['axis'] and d['rule'] not in axc: axc[d['rule']]=d
    out=open(W+'part5.jsonl','w'); rays=[(1,0,0),(2,1,0),(1,1,0)]
    for a,r,t in json.load(open(W+'open.json')):
        if r not in axc: continue
        e=ent[a]; name=e['name']; c=C2.get(r)
        if 'x-axis' not in name: continue
        w=2 if name.startswith('Decimal') else 10; d=axc[r]; P,K=d['P'],d['K']
        if 'from the left edge' in name: D,b=fanseq(rays,P,K,lambda g:w**g[1]); seq=[int(s[::-1],w) for s in c['ax']]
        else: D,b=fanseq(rays,P,K,lambda g:w**(g[0]-g[1])); seq=[int(s,w) for s in c['ax']]
        emit(out,e,seq,D,b,f'partial description with unknown cells on the two cones split at x=n/2 (P={P}, K={K}, {d["known"]} of {d["of"]} classes determined, all classes of the x-axis determined), proved by induction')
if __name__=='__main__': run5(); run(['abs.jsonl','abs2.jsonl'],'part4.jsonl'); run(['abs4.jsonl'],'part6.jsonl')
