import re
from parse import *
KNOWN={'A000108':'(1-sqrt(1-4*x))/(2*x)','A001006':'(1-x-sqrt(1-2*x-3*x^2))/(2*x^2)','A000984':'1/sqrt(1-4*x)','A006318':'(1-x-sqrt(1-6*x+x^2))/(2*x)',
'A001003':'(1+x-sqrt(1-6*x+x^2))/(4*x)','A002426':'1/sqrt(1-2*x-3*x^2)','A000045':'x/(1-x-x^2)','A001850':'1/sqrt(1-6*x+x^2)','A001405':'(1+2*x-sqrt(1-4*x^2))/(2*x*(2*x-1))*(-1)*sqrt(1-4*x^2)/sqrt(1-4*x^2)',
'A005043':'(1+x-sqrt(1-2*x-3*x^2))/(2*x*(1+x))','A000957':'(1-sqrt(1-4*x))/(3-sqrt(1-4*x))','A007317':'(1-sqrt((1-5*x)/(1-x)))/(2*x)','A001700':'(1/sqrt(1-4*x)-1)/(2*x)','A000079':'1/(1-2*x)',
'A002212':'(1-3*x-sqrt(1-6*x+5*x^2))/(2*x)+1-1','A097610':None}
KNOWN['A001405']='(sqrt((1+2*x)/(1-2*x))-1)/(2*x)'
KNOWN['A002212']='(1-x-sqrt(1-6*x+5*x^2))/(2*x)'
KNOWN={k:v for k,v in KNOWN.items() if v}
CONJ=re.compile(r'[Cc]onjectur|[Ee]mpiric|[Aa]pparently|[Ii]t seems|[Aa]ppears')
def norm(t):
    t=re.split(r'\s+-\s+_|(?<=[\s\[(.,])_[A-Z][a-z.]|\. - ',t)[0]
    t=re.sub(r'\b(?:BesselI|Bessel_I|I)_(\d+)\s*\(',r'BesselI(\1,',t); t=re.sub(r'\bBesselJ_(\d+)\s*\(',r'BesselJ(\1,',t)
    t=t.replace('{','(').replace('}',')').replace('−','-').replace('Sqrt','sqrt').replace('Exp[','exp[').replace('·','*').replace('√','sqrt')
    t=t.replace('E^','exp(1)^') if 'E^' in t and False else t
    return t
IMP={'A001764':'Y=1+x*Y^3','A002293':'Y=1+x*Y^4','A002294':'Y=1+x*Y^5','A002295':'Y=1+x*Y^6','A002296':'Y=1+x*Y^7','A007556':'Y=1+x*Y^8','A004148':'Y=1+x*Y+x^2*Y*(Y-1)'}
def imps_in(t,var):
    """implicitly defined auxiliary functions: list of (name, equation text)"""
    out=[]
    for m in re.finditer(r'(?:where|with|and|satisf(?:ies|y|ying)|given by|defined by|,)\s+(?=[-+(\dA-Za-z])',t):
        x=t[m.end():]
        if '=' not in x[:200]: continue
        x=re.sub(r'^([A-Za-z])\s*=\s*\1\(\w\)\s*(?:,\s*the g\.f\.[^,]*,)?\s*(?:satisfies|is given by|is defined by)\s*','',x)
        x=re.sub(r'^([A-Za-z])\(\w\)\s*(?:satisfies|is given by|is defined by)\s*','',x)
        for nm in dict.fromkeys(re.findall(r'(?<![A-Za-z])([A-Za-z])(?![A-Za-z])',x[:120])):
            if nm in (var,'e','i'): continue
            out.append((nm,x))
    return out
def defs_in(t):
    """definitions like C(x)=..., C = ... , c(x) is the g.f. of A000108"""
    D={}
    for m in re.finditer(r"([A-Za-z]\w*)\s*(?:\((\w)\))?\s*(?::=|=|is|being|denotes)\s*(?:the\s+)?(?:(?:o\.)?\s?g\.?\s?f\.?|generating function|g\.f)\s*(?:\w+\s*\(\w\)\s*)?(?:of|for)[^A]*?(?:Catalan numbers|Motzkin numbers|A\d{6})[^A]{0,3}(A\d{6})?",t):
        seg=t[m.start():m.end()+12]
        a=re.search(r'A\d{6}',seg); k=None
        if a: k=a.group(0)
        elif 'Catalan' in seg: k='A000108'
        elif 'Motzkin' in seg: k='A001006'
        if k in KNOWN: D[m.group(1)]=('x',KNOWN[k])
    for m in re.finditer(r"(?<![\w)])([A-Za-z]\w*)\s*(?:\((\w)\))?\s*(?::=|=|is)\s*(?=[-+(\[\dA-Za-z])",t):
        nm=m.group(1)
        if nm in D or nm.lower() in FUN or nm in('f','F') and t[max(0,m.start()-2):m.start()].endswith('.'): continue
        D.setdefault(nm,(m.group(2),t[m.end():]))
    if 'C' not in D and re.search(r'Catalan|A000108',t) : D['C']=('x',KNOWN['A000108'])
    if 'c' not in D and re.search(r'Catalan|A000108',t) : D['c']=('x',KNOWN['A000108'])
    if 'M' not in D and re.search(r'Motzkin|A001006',t) : D['M']=('x',KNOWN['A001006'])
    return D
def candidates(r):
    """yields (tag,line,kind,text) ; kind 'expr' : explicit expression, 'eq': equation for A"""
    L=[('N',x) for x in r.get('N',[])]+[('F',x) for x in r.get('F',[])]+[('C',x) for x in r.get('C',[])]
    seen=set()
    for tag,line in L:
        if CONJ.search(line): continue
        t=norm(line)
        starts=[]
        for m in re.finditer(r'(?:[Ee]xpansion|[Ss]eries expansion|[Cc]oefficients in the expansion) of\s+(?:the\s+)?(?:(?:[EeOo]\.\s?)?[Gg]\.\s?f\.:?|exponential generating function|generating function)?\s*:?',t): starts.append(m.end())
        for m in re.finditer(r'(?:[Gg]\.\s?[Ff]\.?|[Gg]enerating function|G\.f)\s*(?:\([^)]*\))?\s*(?:is|are|for this sequence is|for offset \d+|\(offset \d+\)|with offset \d+|with interpolated zeros)?\s*(?::|=|,|;)*\s*',t): starts.append(m.end())
        for m in re.finditer(r'(?:[Gg]\.\s?[Ff]\.?|[Gg]enerating function)\s*:?=?\s*(?=\()',t): starts.append(m.end())
        for m in re.finditer(r'[Ss]atisf(?:ies|y|ying)\s*(?:the (?:functional |algebraic |quadratic |cubic )?(?:equation|identity|relation))?\s*:?\s*',t): starts.append(m.end())
        for m in re.finditer(r'(?:^|[\s,;:(])(?:[A-Za-z](?:\([xztqyu]\))?)\s*(?::=|=)\s*',t): starts.append(m.end())
        for m in re.finditer(r'(?:^|[\s,;:(])(?=[A-Za-z]\([xztqyu]\)\s*=)',t): starts.append(m.end())
        for m in re.finditer(r'(?<=[^=<>])=\s*(?=[-(\[\dsceE])',t): starts.append(m.end())
        if re.search(r'[Rr]ever[st]',t):
            for m in re.finditer(r'(?:[Rr]eversion of|REVERT transform of)\s*(?:g\.f\.)?:?\s*',t): starts.append(('rev',m.end()))
        for st in starts:
            rev=False
            if isinstance(st,tuple): rev=True; st=st[1]
            x=t[st:]
            if len(x)<1: continue
            key=(tag,x,rev)
            if key in seen: continue
            seen.add(key)
            yield tag,line,('rev' if rev else 'expr'),x,t
