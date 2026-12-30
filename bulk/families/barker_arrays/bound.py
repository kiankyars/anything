# trivial bound: number of arrays <= q^(cells). If it is < 2^121 for all n below the start N of the claims, the congruence of the
# published terms with the automaton modulo two primes > 2^60.99 (product > 2^121.9) is an equality.
import json,glob,re,math,collections
T={}
for l in open('specs.txt'):
    p=l.rstrip('\n').split('|'); T[p[0]]=(int(p[1]),[int(x) for x in p[2].split(',')],p[3])
N=dict(l.rstrip('\n').split('\t',1) for l in open('names.txt'))
R={}
for f in glob.glob('r_*.jsonl')+glob.glob('x_*.jsonl'):
    for l in open(f):
        d=json.loads(l)
        if d['status'] in('PROVED','PARTIAL'):
            o=R.get(d['id'],{}); R[d['id']]={'x':o.get('x',False) or d.get('terms_exact') is True,'src':f}
def cells(nm):
    nm=re.sub(r'\s*[xX]\s*(?=[\dn(])',' X ',nm); fac=1
    m=re.search(r'(?:(\d+)n|n|\(n\+(\d+)\)) X (?:\((\d+)\+(\d+)\)|(\d+))',nm)
    if m: k=int(m[3])+int(m[4]) if m[3] else int(m[5]); mu=int(m[1] or 1); sh=int(m[2] or 0)
    else:
        m=re.search(r'(?:\((\d+)\+(\d+)\)|(\d+)) X (?:n|\(n\+(\d+)\))',nm)
        if m: k=int(m[1])+int(m[2]) if m[1] else int(m[3]); mu=1; sh=int(m[4] or 0)
        else:
            m=re.search(r'(?:length.n ?(?:\+ ?(\d+))?|of n(?:\+(\d+))? numbers|n-tuples|\^n|strings|sequences of length n)',nm)
            if not m: return None
            k=1; mu=1; sh=int((m[1] or m[2]) if m.lastindex else 0) if m.lastindex else 0
    qs=[int(x)+1 for x in re.findall(r'0\.\.(\d+)',nm)]+[int(x) for x in re.findall(r'1\.\.(\d+)',nm)]+[int(x) for x in re.findall(r'Z_(\d+)',nm)]+[int(x) for x in re.findall(r'(\d+)-ary',nm)]
    if not qs: qs=[2] if re.search('binary|0,1|with entries',nm) else [k+4]   # nonnegative arrays: at most k+4 values per cell up to translation of a line, see below
    return k,mu,sh,max(qs)
ok=0; ex=0; rest=[]
for a,d in R.items():
    if d['x']: ex+=1; continue
    c=cells(N[a])
    if c and re.search(r'(some|a) (larger )?.*binary array',N[a]) and 'subblock' in N[a]: c=(c[0]+1,c[1],c[2]+1,2)
    off,t,cl=T[a]; n0=max(int(x.split(':')[0]) for x in cl.split(';'))+3
    N1=n0-3; first=(1-c[2] if c else off) if 'X' in N[a] else off   # N1 = start of the last claim; first = first index with at least one line
    n0=N1-1+max(0,first-off); nm=N[a]; bits=None
    if c:
        K,mu,sh,q=c; L=mu*n0+sh; bits=K*L*math.log2(q)
        if 'increasing by 0 or 1 with every step' in nm: bits=K*L                     # each cell is a neighbour plus 0 or 1
        elif 'same four values' in nm or 'minimum plus the upper median equal' in nm: bits=(K+L)*math.log2(q)  # three cells of a block determine the fourth
        elif 'subgraphs of the' in nm: bits=2*K*n0                                      # at most 2K edges per column
        elif 'nondecreasing x(i,j)-x(i,j-1) in the i direction' in nm and re.search(r'\(\d+\+\d+\) X',nm): bits=min(bits,K*math.log2(q)+L*math.log2(math.comb(K+2*q-2,K)))  # K differences in a column step are nondecreasing
        elif 'sorted with lexicographically' in nm: bits=min(bits,math.log2(math.comb(q**K+L-1,L)))   # sorted lines form a multiset
    if bits is not None and bits+3<121: ok+=1
    else: rest.append((a,d['src'],c,n0,bits))
print('exact by run',ex,'exact by trivial bound',ok,'rest',len(rest)); print(collections.Counter(x[1] for x in rest)); print(rest)
json.dump([x[0] for x in rest],open('rest.json','w'))
