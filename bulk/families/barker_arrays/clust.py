import re,collections
S='/tmp/claude-0/s/009328173979/scratchpad'
c=collections.Counter(); ex={}
for l in open(S+'/pools/barker.tsv'):
    a,n,t=l.rstrip('\n').split('\t',2)
    if not re.match(r'(1/\d+ )?(the )?(number|half)',n,re.I): continue
    k=re.sub(r'\d+','#',n)[:110]
    c[k]+=1; ex.setdefault(k,(a,n))
print(sum(c.values()),len(c))
for k,v in c.most_common(75): print(v,ex[k][0],ex[k][1][:260])
