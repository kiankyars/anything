from gf import *
ent=json.load(open('ent.json'))
for A in ['A272261','A001711','A111883']:
    e=ent[A]
    for tag,x,y in gcands(e):
        try: t=GP(y).add()
        except Fail as f: print(A,'parse',f,y[:60]); continue
        print(A,t)
        try: s=gs(t); print(s.v,s.c[:5],terms(e)[:5],offs(e)); print([s.c[n-s.v]*math.factorial(n) for n in range(6)])
        except Exception as f: print(repr(f))
