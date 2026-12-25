# Assemble data.json from: kernel bases (base.kernel), peel flags (peel.run), and checked certificates cert<n>.json
import sys, json, random
sys.path.insert(0,'.')
from base import kernel
from peel import load as load_types, run as peel_run
OEIS={1:1,2:4,3:9,4:7,5:15,6:36,7:49,8:64,9:37,10:100,11:65,12:144,13:169,14:123,15:225,16:124,17:199,18:324,19:197,20:400,21:441,22:484}
def nullity(n):
    return len(kernel(n))
def best_peel(n,tries=300):
    k,N,z,m=load_types(n); rnd=random.Random(1); best=None
    for _ in range(tries):
        flag,Ms=peel_run(k,m,rnd); b=z+sum(M//2 for M in Ms)
        if best is None or b<best[0]: best=(b,flag,Ms)
    return best
def board(n,hard=True):
    ker=kernel(n); k=len(ker); N=n*n
    zero=[i for i in range(N) if not any(v>>i&1 for v in ker)]
    d={"n":n,"nullity":k,"kernel":[hex(v) for v in ker],"zero_cells":zero,
       "averaging_bound":len(zero)+(N-len(zero))//2}
    if k:
        b,flag,Ms=best_peel(n); d["peel"]={"flag":flag,"layer_sizes":Ms,"bound":b}
    if hard:
        try:
            c=json.load(open(f"cert{n}.json")); d["hard"]={"lamps":c["lamps"],"press":c["press"],"presses":c["L"]}
        except FileNotFoundError: pass
    return d
if __name__=="__main__":
    out={"about":"Lights Out on an n x n board: a(n) = most presses an optimal solver ever needs (OEIS A353071).",
         "encoding":"Each board is a hex string of an integer whose bit r*n+c is the cell in row r, column c (0-based, row-major).",
         "boards":{}, "table":[]}
    for n in (4,5,9,11,14,16,17,19,23,24,29,30,32,33,34,35,39,41):
        out["boards"][str(n)]=board(n)
        print("board",n,out["boards"][str(n)].get("peel",{}).get("bound"),out["boards"][str(n)].get("hard",{}).get("presses"),flush=True)
    status=json.load(open("status.json"))
    for n in range(1,42):
        k=nullity(n); row={"n":n,"nullity":k}
        if str(n) in status: row.update(status[str(n)])
        elif k==0: row.update({"lower":n*n,"upper":n*n,"how":"nullity 0: the only solution presses every light"})
        if n in OEIS: row["oeis"]=OEIS[n]
        out["table"].append(row)
    out["hamming_example"]={"generator_columns":[1,2,4,8,14,13,11],"doubled_column":3,
        "note":"the [7,4] Hamming code has covering radius 1; appending two copies of one column gives covering radius 3, not 2"}
    json.dump(out,open("data.json","w"),separators=(",",":"))
    print("bytes",len(json.dumps(out,separators=(",",":"))))
