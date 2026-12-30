# exact check of the theorem and of every published claim line of the family
import json,re,collections
W={'one':1,'two':2,'three':3,'four':4,'five':5,'six':6,'seven':7,'eight':8,'nine':9}
rows=[json.loads(l) for l in open('family_raw.jsonl')]
fam={}
for a,t in rows:
    name=' '.join(t['N'])
    m=re.match(r'Number of base[ -](\d+) (circular )?n-digit numbers with adjacent digits differing by (\w+) or less\.?$',name)
    if m: fam[a]=(int(m.group(1)),W.get(m.group(3)) or int(m.group(3)),bool(m.group(2)),t)
def lin(b,d,N):  # number of words of length 1..N
    v=[1]*b; out=[]
    for n in range(1,N+1):
        out.append(sum(v))
        pre=[0]
        for x in v: pre.append(pre[-1]+x)
        v=[pre[min(b,i+d+1)]-pre[max(0,i-d)] for i in range(b)]
    return out
def circ(b,d,N):
    tot=[0]*(N+1)
    for s in range(b):
        v=[0]*b; v[s]=1
        for n in range(1,N+1):
            pre=[0]
            for x in v: pre.append(pre[-1]+x)
            v=[pre[min(b,i+d+1)]-pre[max(0,i-d)] for i in range(b)]
            tot[n]+=v[s]
    return tot[1:]
def F(d,N): # central coefficient and maximal coefficient of (1+..+x^2d)^n, n=0..N
    p=[1]; c=[1]; mx=[1]
    for n in range(1,N+1):
        q=[0]*(len(p)+2*d)
        for i,x in enumerate(p):
            for j in range(2*d+1): q[i+j]+=x
        p=q; c.append(p[n*d]); mx.append(max(p))
    assert c==mx
    return c
if __name__=='__main__':
    bad=[]; info={}
    for a,(b,d,ci,t) in sorted(fam.items()):
        S=[int(x) for x in ''.join(t.get('S',[])+t.get('T',[])+t.get('U',[])).split(',') if x.strip()]
        o=int(t['O'][0].split(',')[0])
        calc=(circ if ci else lin)(b,d,len(S)+1)
        full=[1]+calc  # index n
        pub=S
        ok=all(full[o+i]==x for i,x in enumerate(pub))
        info[a]=(len(pub),sum(full[o+i]==x for i,x in enumerate(pub)),o)
        if not ok: bad.append((a,b,d,ci,o,pub[:5],full[:5]))
    print('entries',len(fam),'terms mismatch',bad)
    json.dump(info,open('terms.json','w'))
    # sharp thresholds
    err=0; tests=0
    for d in range(1,10):
        N=9; f=F(d,N)
        prev=[0]*N; prevl=[0]*N
        for b in range(1,d*N+3):
            c=circ(b,d,N); l=lin(b,d,N)
            for n in range(1,N+1):
                tests+=2
                if (c[n-1]-prev[n-1]==f[n]) != (b>=d*(n//2)+1): err+=1
                D=l[n-1]-prevl[n-1]; G=(2*d+1)**(n-1)
                if (D==G)!=(b>=d*(n-1)+1): err+=1
                if n>=2 and b==d*(n-1) and D!=G-2: err+=1
                if n>=2 and b<d*(n-1) and D==G-2: err+=1
            prev=c; prevl=l
    print('sharp threshold tests',tests,'errors',err)
