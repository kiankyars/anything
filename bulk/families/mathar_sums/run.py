from drive import *
import os
ent=json.load(open('ent.json'))
pool=[l.rstrip('\n').split('\t') for l in open('/tmp/claude-0/s/009328173979/scratchpad/pools/mathar.tsv')]
def work(idx,maxJ,tl):
    A,name,txt=pool[idx]; e=ent[A]
    if re.search(r'proof|proved|proven',txt,re.I): return dict(id=A,idx=idx,st='SKIP',why='already proved')
    try: Pc,claim,rest,sh=parseP(txt)
    except Fail as x: return dict(id=A,idx=idx,st='NOP',why=str(x))
    T=terms(e); o=offs(e); N=max(i for i in Pc if i is not None)
    why=[]
    for t,tag,line,ok,fl,nt in getdef(e):
        try:
            R,m,nb,comps,plain,pl=prove(t,Pc,e,maxJ,tl)
            nb2=nb
            if R>0: nb2=max(nb,maxroot(m[R])+1)
            if nb2>3000: raise Fail('nb %d'%nb2)
            a,b,f=check(t,Pc,o,nb2,R,None,pub=T,bad=fl)
            # with R>0 need b(n)=0 for n=nb2..nb2+R-1; all failures must be below
            if any(n>=nb2 for n in f):
                return dict(id=A,idx=idx,st='FALSE?',claim=claim,why='fails at %s (nb %d)'%(f[:5],nb2),line=line,sh=sh,rest=rest)
            return dict(id=A,idx=idx,st='PROVED',claim=claim,line=line,tag=tag,R=R,nb=nb2,start=a,top=b,fails=f,J=[c['J'] for c in comps],inh=[len(c['inh']) for c in comps],plain=len(plain),matched=ok,nt=nt,deffail=fl,peel=pl,sh=sh,rest=rest)
        except TO: why.append('timeout: '+line[:60])
        except Fail as x: why.append('%s: %s'%(x,line[:60]))
        except Exception as x: why.append('EXC %r %s: %s'%(x,traceback.format_exc()[-200:],line[:60]))
        finally: signal.setitimer(signal.ITIMER_REAL,0)
    return dict(id=A,idx=idx,st='OPEN' if why else 'NODEF',claim=claim,why=why)
if __name__=='__main__':
    part,np,maxJ,tl,out=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),float(sys.argv[4]),sys.argv[5]
    only=None
    if len(sys.argv)>6: only=set(sys.argv[6].split(',')) if not os.path.exists(sys.argv[6]) else set(int(x) for x in open(sys.argv[6]).read().split())
    t0=time.time()
    with open(out,'a') as fo:
        for idx in range(len(pool)):
            if only is not None:
                if pool[idx][0] not in only and idx not in only: continue
            if idx%np!=part: continue
            if time.time()-t0>95: print('time',idx); break
            s=time.time()
            try: r=work(idx,maxJ,tl)
            except TO: r=dict(id=pool[idx][0],idx=idx,st='TO')
            r['t']=round(time.time()-s,2)
            fo.write(json.dumps(r)+'\n'); fo.flush()
