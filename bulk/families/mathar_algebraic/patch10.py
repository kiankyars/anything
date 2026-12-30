s=open('ev.py').read()
s=s.replace("""    e=z.k.K(); m=max(len(a),len(b)+1)
    import math as _m""","""    e=z.k.K(); m=max(len(a),len(b)+1)
    import math as _m
    one_=False""")
s=s.replace("""    if key not in GKEY:
        B=[Fr(0),Fr(1)]
        for q in b0:""","""    # a parameter 1 cancels n!: prod(theta+b_j-1) F = z prod_{i}(theta+a_i) F + prod(b_j-1)  (one a_i=1 left out)
    if Fr(1) in a0 and max(len(a)-1,len(b))>=1:
        one_=True; m=max(len(a)-1,len(b)); key=key+('one',)
    if key not in GKEY:
        B=[Fr(1)] if one_ else [Fr(0),Fr(1)]
        for q in b0:""")
s=s.replace("""        A=[Fr(1)]
        for q in a0: A=[ (A[i-1] if i else 0)+(A[i]*q if i<len(A) else 0) for i in range(len(A)+1)]
        co_=[ec(B[i] if i<len(B) else 0)-e*ec(A[i] if i<len(A) else 0) for i in range(m+1)]
        g=""","""        A=[Fr(1)]; a1=list(a0)
        if one_: a1.remove(Fr(1))
        for q in a1: A=[ (A[i-1] if i else 0)+(A[i]*q if i<len(A) else 0) for i in range(len(A)+1)]
        co_=[ec(B[i] if i<len(B) else 0)-e*ec(A[i] if i<len(A) else 0) for i in range(m+1)]
        g=""",1)
s=s.replace("""        tpt=Tr({})
        for i in range(m): tpt=tpt-G[i]*tr(co_[i]*li)""","""        tpt=Tr({})
        if one_:
            c1=Fr(1)
            for q in b0: c1*=q-1
            tpt=tr(ec(c1)*li)
        for i in range(m): tpt=tpt-G[i]*tr(co_[i]*li)""",1)
open('ev.py','w').write(s)
