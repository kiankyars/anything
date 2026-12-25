from prove import *
a2=json.load(open('set2/auto.json'))
F=parse(a2['A095813'][0]); ok,n,sh=matches(F,'A095813'); print('A095813 at exp(-2 Pi n):',prove(F,2,parse_claim('-13/8 - (5/8)*sqrt(5) + (5/8)*sqrt(10 + 6*sqrt(5))'),sh), a2['A095813'][:2])
F=parse(a2['A210067'][0]); ok,n,sh=matches(F,'A210067'); print('A210067 at exp(-Pi n):',prove(F,1,parse_claim('sqrt(8)-2'),sh))
