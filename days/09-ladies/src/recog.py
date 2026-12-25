#!/usr/bin/env python3
"""Reads the output of `flips n 1` (one line "D row0 row1 ..." in hexadecimal per normal dance) and checks that every
normal dance is legal and belongs to the recipe of ../verify.py, up to turning and flipping the board.
Usage:  ./flips 30 1 | python3 src/recog.py"""
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import verify as V


def in_recipe(Q,n):
    m=n-1; k=(n-3)//2
    for g in range(8):
        T=set()
        for i,j in Q:
            if g&1:i=m-i
            if g&2:j=m-j
            if g&4:i,j=j,i
            T.add((i,j))
        if n%2==0:
            if T==set(V.even_extra(n)): return 'extra'
            bits=[0 if (0,j) in T else 1 for j in range(4,(m-1)//2+1)]
            if T==set(V.even_main(n,bits)): return 'main'
        else:
            top=sum(1 for i,j in T if i==0); right=sum(1 for i,j in T if j==m); left=sum(1 for i,j in T if j==0)
            row_m={j for i,j in T if i==m}
            if 1<=top<=right<=k:
                q=right; bits=[1 if j in row_m else 0 for j in range(q+1,k+1)]       # type I: row m holds the complement of A
                if T==set(V.odd_type1(n,top,q,bits)): return 'type I'
            if 1<=top<left<=k:
                q=left; bits=[0 if m-j in row_m else 1 for j in range(q+1,k+1)]      # type II: row m holds m-A
                if T==set(V.odd_type2(n,top,q,bits)): return 'type II'
    return None
if __name__=='__main__':
    cnt={}; bad=0; cur=None
    for line in sys.stdin:
        if line.startswith('D '):
            rows=[int(x,16) for x in line.split()[1:]]; n=len(rows)
            Q=[(i,j) for i in range(n) for j in range(n) if rows[i]>>j&1]
            assert V.is_dance(Q,n)
            r=in_recipe(Q,n); cnt[r]=cnt.get(r,0)+1
            if r is None: bad+=1
        elif 'in all' in line:
            print(line.strip(),'|',', '.join('%s: %d'%(a,b) for a,b in sorted(cnt.items(),key=str)),'|','ALL IN THE RECIPE' if not bad else '%d NOT IN THE RECIPE'%bad,flush=True); cnt={}; bad=0
