#!/usr/bin/env python3
"""free.py HMIN HMAX MAXFIXED : generate all smallest islands explicitly, check each one, count free shapes"""
import json,subprocess,sys,os
D=os.path.dirname(os.path.abspath(__file__))+'/..'
t=json.load(open(D+'/table.json')); F=D+'/free.json'
free=json.load(open(F)) if os.path.exists(F) else {}
lo,hi,mx=map(int,sys.argv[1:4])
for h in range(lo,hi+1):
    e=t.get(str(h)); 
    if not e or str(h) in free or e['fixed']>mx: continue
    tot=0;fx=0;det=[]
    for w,l,k,o,c in e['boxes']:
        p=subprocess.run(f"nice -n 5 ./swan_gen {w} {l} {o} {k} 2>/dev/null | nice -n 5 ./shape_check {w} {l} {h} {e['n']} dedup",shell=True,capture_output=True,text=True,cwd=D)
        s=p.stdout.split()
        if 'fixed' not in s: print('FAIL',h,w,l,p.stdout,p.stderr); sys.exit(1)
        f=int(s[s.index('fixed')+1]); assert f==c,(h,w,l,f,c)
        fr=int(s[s.index('free')+1]); tot+=fr; fx+=f*(1 if w==l else 2); det.append([w,l,o,f,fr,' '.join(s[s.index('sym')+1:])])
    assert fx==e['fixed']
    free[str(h)]=dict(h=h,n=e['n'],fixed=fx,free=tot,boxes=det); json.dump(free,open(F,'w'))
    print(h,e['n'],'fixed',fx,'free',tot,det,flush=True)
