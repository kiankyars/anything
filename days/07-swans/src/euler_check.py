#!/usr/bin/env python3
"""euler_check.py T : second method. For all boxes with W+L <= T, count every one-piece set of squares by size and lakes (Euler's formula only)
and compare the smallest size and the number of placements with table.json"""
import subprocess,sys,json,os
D=os.path.dirname(os.path.abspath(__file__))+'/..'; T=int(sys.argv[1]); C=D+'/eulerboxes.jsonl'
t={int(k):v for k,v in json.load(open(D+'/table.json')).items()}; hm=max(h for h in t if t[h]['T']<=T); cache={}
if os.path.exists(C):
    for x in open(C): r=json.loads(x); cache[tuple(r['key'])]=r
tot={}
for S in range(6,T+1):
    for w in range(3,S//2+1):
        l=S-w; H=min(hm,(w-1)*(l-1)//3)
        if (w,l) not in cache:
            o=subprocess.run(['nice','-n','5',D+'/euler_dp',str(w),str(l),str(H)],capture_output=True,text=True,check=True).stdout.split('\n')
            rows=[[int(x[4]),int(x[6]),int(x[8])] for x in map(str.split,o) if x and x[0]=='box' and int(x[6])>=1 and int(x[4])<=S-1+2*int(x[6])+2]
            cache[(w,l)]=dict(key=[w,l],rows=rows); open(C,'a').write(json.dumps(cache[(w,l)])+'\n')
        for n,h,c in cache[(w,l)]['rows']: tot[(h,n)]=tot.get((h,n),0)+c*(1 if w==l else 2)
ok=True
for h in range(1,hm+1):
    small=min(n for (a,n) in tot if a==h); good=small==t[h]['n'] and tot[(h,small)]==t[h]['fixed']; ok&=good
    print('lakes',h,'smallest',small,'placements',tot[(h,small)],'agrees' if good else 'DISAGREES')
print('ALL AGREE' if ok else 'PROBLEM','for boxes with W+L <=',T)
