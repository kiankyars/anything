# second wave: tables T(n,k) (one claim per column or row) and "Empirical recurrence of order N (see link)"
import json,re,sys,collections
S=sys.argv[1]; sys.path.insert(0,S+'/tm')
import importlib.util; sp=importlib.util.spec_from_file_location('prep',S+'/tm/prep.py'); prep=importlib.util.module_from_spec(sp); sp.loader.exec_module(prep)
from slices_rules import R
idx={}; 
for l in open(S+'/tm/index.jsonl'): d=json.loads(l); idx[d['id']]=d
out=collections.defaultdict(list); st=collections.Counter()
def slot(n):
    for a,r in R:
        if re.search(r,n): return a
def norm(name,var,val):
    n=re.sub(r'^T\(n,k\)\s*(=|is|is the)?\s*(the\s+)?','',name).strip(); n=n[0].upper()+n[1:]
    if var=='k': n=re.sub(r'\bnXk\b',f'nX{val}',n); n=re.sub(r'\bk\b',str(val),n)
    else:
        n=re.sub(r'\bnXk\b',f'{val}Xn',n); n=re.sub(r'\bn\b','\x00',n); n=re.sub(r'\bk\b','n',n).replace('\x00',str(val))
    return n
for l in open(S+'/oeis/all.jsonl'):
    A=l[2:9]
    d=idx.get(A)
    if not d: continue
    if d['kind']=='link':
        t=json.loads(l)[1]; F=t.get('F',[])+t.get('C',[])
        m=re.search(r'recurrence of order (\d+)(?:[^.]*?for n\s*>\s*(\d+))?',' '.join(x for x in F if 'mpirical' in x))
        if not m: st['link?']+=1; continue
        terms=''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',')
        out[slot(d['name'])].append((A,d['name'],f"{A}|{d['offset']}|{terms}|ord:{m.group(1)}:{int(m.group(2))+1 if m.group(2) else ''}")); st['link']+=1; continue
    if d['kind']!='table': continue
    t=json.loads(l)[1]; F=t.get('F',[]); name=t['N'][0]
    if not name.startswith('T(n,k)'): st['name?']+=1; continue
    rows=[]; C=t.get('C',[])+t.get('e',[])
    for i,x in enumerate(C):
        if 'Table starts' in x:
            for y in C[i+1:]:
                if not re.fullmatch(r'[\s.\d-]+',y): break
                rows.append([int(v) for v in re.findall(r'\d+',y)])
            break
    data=[int(v) for v in ''.join(''.join(t.get(k,[])) for k in 'STU').replace(' ','').strip(',').split(',')]
    T={}
    s=2;i=0
    while i<len(data):
        for n in range(1,s):
            if i<len(data): T[(n,s-n)]=data[i]; i+=1
        s+=1
    bad=False
    for n,r in enumerate(rows,1):
        for k,v in enumerate(r,1):
            if T.setdefault((n,k),v)!=v: bad=True
    if bad: st['table layout?']+=1; continue
    var=None
    for x in F:
        if re.search(r'Empirical for column',x): var='k'; continue
        if re.search(r'Empirical for row',x): var='n'; continue
        m=re.match(r'\s*([kn])\s*=\s*(\d+)\s*:\s*(.*)$',x)
        if not m or not var or m.group(1)!=var: continue
        v=int(m.group(2)); body=m.group(3); terms=[]; j=1
        while ((j,v) if var=='k' else (v,j)) in T: terms.append(T[(j,v) if var=='k' else (v,j)]); j+=1
        if len(terms)<4: st['few terms']+=1; continue
        b=re.sub(r'\ba\(k\)','a(n)',body)
        if var=='n': b=re.sub(r'\ba\(k-','a(n-',b); b=re.sub(r'for k','for n',b); b=re.sub(r'\bk\b','n',b)
        o=re.match(r'\s*\[(?:linear recurrence of )?order (\d+)[^\]]*\](?:\s*for n\s*>\s*(\d+))?',b); cl=[]
        if o: cl=[f"ord:{o.group(1)}:{int(o.group(2))+1 if o.group(2) else ''}"]; st['order']+=1
        else:
            b=re.sub(r'\s*with g\.f\..*$','',b)
            try: g=[c for c in prep.claims_from(b,1,terms) if c[0]!='NONINT']
            except Exception: g=[]
            cl=[f"{c[0]}:{','.join(map(str,c[1]))}"+('@'+','.join(f'{n}={q}' for n,q in c[2]) if c[2] else '') for c in g]; st['explicit' if g else 'unparsed']+=1
        if cl:
            nm=norm(name,var,v); out[slot(nm)].append((f"{A}.{'c' if var=='k' else 'r'}{v}",nm,f"{A}.{'c' if var=='k' else 'r'}{v}|1|{','.join(map(str,terms))}|{';'.join(cl)}"))
print(st)
for s,v in out.items():
    with open(f'{S}/tm/slices2/{s}.txt','w') as f, open(f'{S}/tm/slices2/{s}.names','w') as g:
        for a,b,c in v: f.write(c+'\n'); g.write(f'{a}\t{b}\n')
    print(s,len(v),end='; ')
