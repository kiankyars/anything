import json
from verify import C2,W
from verify2 import find_period
op=json.load(open(W+'open.json'))
import collections
r2=collections.defaultdict(set)
for a,r,t in op:
    if r!='other' and r in C2 and not C2[r]['P']: r2[r].add('axis' if 'x-axis' in t else ('diag' if 'diagonal' in t else 'cnt'))
for r in [43,107,469,33,51,115,123,161,211,213,238,251,260,294,467,478,491,493,521,529,566,617,621,785,809,813,974]:
    c=C2[r]; B=100; Z=[[int(c['ax'][b+C][b]) for C in range(B)] for b in range(B)]; D=[[int(c['dg'][2*a+C][a]) for C in range(80)] for a in range(80)]
    print(r,sorted(r2[r]),'axis',find_period(Z,B) if 'axis' in r2[r] else '-','diag',find_period(D,80) if 'diag' in r2[r] else '-')
for r in (43,469,107):
    print(r)
    for n in range(12,34): print(C2[r]['ax'][n].replace('0','.'))
