#!/usr/bin/env python3
"""hex_table.py HMAX : smallest hexagon islands with 1..HMAX lakes: smallest size and number of placements, all boxes, nothing assumed.
Box rule (proof: first lines of second_opinion_hex.cpp): 4n = 8h - 2 + 2(triples) + (coast) + (lake edges - 6h), coast >= 2(w1+w2+w3)  =>  w1+w2+w3 <= 2n-4h+1."""
import json,math,os,subprocess,sys
D=os.path.dirname(os.path.abspath(__file__))+'/..'; CF=D+'/hexboxes.jsonl'; cache={}
if os.path.exists(CF):
    for x in open(CF): r=json.loads(x); cache[tuple(r['key'])]=r['rows']
cap=lambda h:2*h+1+math.isqrt(12*h-3-1)+1
def area(a,b,w3): # most cells in a region with extents a,b and w3 diagonals
    best=0
    for s0 in range(0,a+b-1):
        best=max(best,sum(1 for q in range(a) for r in range(b) if s0<=q+r<s0+w3))
    return best
def boxes(h):
    out=set()
    for n in range(1,cap(h)+1):
        W=2*n-4*h+1
        for a in range(3,W):
            for b in range(a,W-a):
                w3=min(W-a-b,a+b-1)
                if w3>=1 and area(a,b,w3)>=n+h: out.add((a,b))
    return out
def run(a,b,hm):
    for k,v in cache.items():
        if k[:2]==(a,b) and k[2]>=hm: return v
    o=subprocess.run(['nice','-n','5',D+'/hex_dp',str(a),str(b),str(hm)],capture_output=True,text=True,check=True).stdout.split('\n')
    rows=[[int(t[4]),int(t[6]),int(t[8])] for t in map(str.split,o) if t and t[0]=='hex']
    cache[(a,b,hm)]=rows; open(CF,'a').write(json.dumps(dict(key=[a,b,hm],rows=rows))+'\n'); return rows
if __name__=='__main__':
    H=int(sys.argv[1]); need={h:boxes(h) for h in range(1,H+1)}; hm={}
    for h in need:
        for x in need[h]: hm[x]=max(hm.get(x,0),h)
    print(len(hm),'boxes, largest',max(hm,key=lambda x:x[0]*x[1]),flush=True)
    tot={}
    for (a,b) in sorted(hm,key=lambda x:x[0]*x[1]):
        for h,n,c in run(a,b,hm[(a,b)]):
            if h<=H: tot.setdefault(h,{}); tot[h][n]=tot[h].get(n,0)+c*(1 if a==b else 2)
            if h<=H: assert (a,b) in need[h],(a,b,h,n)
    res={h:(min(tot[h]),tot[h][min(tot[h])]) for h in sorted(tot)}
    for h in res: print('lakes',h,'smallest',res[h][0],'formula',cap(h),'fixed',res[h][1],flush=True)
    json.dump(res,open(D+'/hex_table.json','w'))
