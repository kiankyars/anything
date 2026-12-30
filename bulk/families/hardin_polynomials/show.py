import json,re,sys
R=json.load(open('/workdir/tm/fam/hardin_polynomials/rows.json'))
sp={l.split('|',1)[0]:l.rstrip('\n').split('|') for l in open('/workdir/tm/specs.txt')}
rx=re.compile(sys.argv[1])
for d in R:
    if rx.search(d['name']):
        s=sp[d['id']]; print(d['id'],s[1],len(s[2].split(',')),d['name'][:150],'|',[c[:110] for c in d['claims']][:3])
