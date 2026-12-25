import json,re,sys
sys.path.insert(0,'/tmp/claude-0/s/009328173979/scratchpad/tm/fam/hardin_polynomials')
import runA,runB,collections
un=collections.defaultdict(list)
for d in runA.R:
    if runA.tmpl(d['name']): continue
    try:
        if runB.build(d['name']): continue
    except Exception as e: print(d['id'],e)
    un[re.sub(r'\d+','#',d['name'])].append(d['id'])
for t,v in sorted(un.items(),key=lambda x:-len(x[1])):
    if re.search(r'permutation|of n\+# elements|n\+#\)|#\.\.# arrays|i=#\.\.n|x\(#\.\.n\)|Xn |X n ',t): continue
    print(len(v),v[0],t[:200])
