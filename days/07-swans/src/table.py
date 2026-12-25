#!/usr/bin/env python3
"""table.py TMIN TMAX : for each total T = n+1-2h, list every box and count the smallest islands. Results cached in boxes.jsonl"""
import subprocess,sys,json,os
D=os.path.dirname(os.path.abspath(__file__))+'/..'
CACHE=D+'/boxes.jsonl'
cache={}
if os.path.exists(CACHE):
    for line in open(CACHE):
        r=json.loads(line); cache[tuple(r['key'])]=r['rows']
def box(w,l,om,x):
    k=(w,l,om,x)
    if k not in cache:
        out=subprocess.run(['nice','-n','5',D+'/swan_dp',*map(str,k)],capture_output=True,text=True,check=True).stdout.split('\n')
        rows=[]
        for s in out:
            t=s.split()
            if t and t[0]=='box': rows.append([int(t[4]),int(t[6]),int(t[8]),int(t[10]),int(t[12])])  # kind sea h n count
            if t and t[0]=='done': peak=int(t[-1])
        cache[k]=rows
        open(CACHE,'a').write(json.dumps(dict(key=k,rows=rows,peak=peak))+'\n')
    return cache[k]
def main(tmin,tmax):
    hprev=0; table={}
    for T in range(6,tmax+1):
        cnt={}; det={}
        for x in (0,1):
            S=T-x
            for w in range(3,S//2+1):
                l=S-w
                om=(w-1)*(l-1)-3*(hprev+1)-x
                if om<0: continue
                for kind,o,h,n,c in box(w,l,om,x):
                    if (kind>0)!=(x>0): continue
                    if h<=hprev: continue
                    assert n==T-1+2*h
                    m=c*(1 if w==l else 2)
                    cnt[h]=cnt.get(h,0)+m; det.setdefault(h,[]).append([w,l,kind,o,c])
        # excess >=2 impossible?
        S=T-2
        for w in range(3,S//2+1):
            l=S-w
            if (w-1)*(l-1)-3*(hprev+1)-2>=0: print('WARNING excess>=2 box possible',w,l,'T',T,'h',hprev+1)
        hs=sorted(cnt)
        if hs: assert hs==list(range(hprev+1,hs[-1]+1)),(T,hs)
        for h in hs:
            table[h]=dict(h=h,n=T-1+2*h,T=T,fixed=cnt[h],boxes=det[h])
            if T>=tmin: print('h',h,'n',T-1+2*h,'fixed',cnt[h],'boxes',' '.join(f'{w}x{l}{"" if k==0 else "k%d"%k}:{c}' for w,l,k,o,c in det[h]),flush=True)
        if hs: hprev=hs[-1]
    return table
if __name__=='__main__':
    t=main(int(sys.argv[1]),int(sys.argv[2]))
    json.dump(t,open(D+'/table.json','w'))
