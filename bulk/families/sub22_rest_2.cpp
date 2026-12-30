// Slice sub22_rest_2: arrays with a rule on the 2X2 subblocks.   Compile: g++ -O2 -march=native -std=c++20 -I<tm> sub22_rest_2.cpp
// usage: prog SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
//
// COMMON MACHINE (families local, relation, equal, lex, distinct). An array has K columns and is filled cell by cell, row by row
// (for the shape "(k+1)X(n+1)" the roles of rows and columns are exchanged, and the rule is exchanged with them). One step of the
// automaton C places one cell; K steps are one row; M = C^K is the row step that the engine needs. a(n) for n+1 rows = start*C^(K(n+1))*fin,
// so zero row steps belong to n = -1 (the empty array).
// STATE after placing the cells of the current row left of column j:
//   j, st = number of complete rows (capped), w[x] = the last cell placed in column x, z = the cell above the last placed cell,
//   g[x] = the value f of the last complete block in block column x (kept only if the rule compares blocks vertically, diagonally or lexicographically),
//   gz = value of the block above the last block (only for the diagonal rule), hl = value of the last block for the horizontal rule,
//   c = the common value of all blocks (family equal), tie/rt = which pairs of neighbouring columns of f are still equal, is the current row of f
//   still equal to the row before (family lex), mx = number of different entries used so far (names with "new values introduced in row major order").
// When a cell is placed at column j>=1 in row >=1, the block with this cell as its lower right corner becomes complete; exactly then the local
// rule and all comparisons with the neighbours left, above, above-left, above-right are tested. Every block and every pair of neighbouring blocks is
// tested exactly once, so paths from start to fin = arrays allowed by the name.
//   "colored with f"  = neighbouring blocks (horizontally and vertically) have different values f (proper coloring).
//   "f lexicographically nondecreasing rowwise and columnwise" = the matrix of block values f has rows and columns in lexicographically nondecreasing order.
// IMAGE FAMILY ("arrays of determinants of 2X2 subblocks of some (n+1)X(k+1) binary array ..."): counts different matrices f, not arrays.
//   State = the set of all pairs (last row, column ties) of binary arrays that give the f-rows seen so far (subset construction): each f-matrix is
//   exactly one path of this deterministic automaton, and it is counted iff the set is not empty.
#include "../tm.hpp"
struct S{ int8_t j,st,mx,c,z,gz,hl,rt; int8_t w[8],g[8]; uint8_t tie; int8_t pad[7]; bool operator==(const S&o)const{return !memcmp(this,&o,sizeof(S));} };
struct SH{ size_t operator()(const S&s)const{ const u64*p=(const u64*)&s; u64 h=0x9E3779B97F4A7C15ull; for(size_t i=0;i<sizeof(S)/8;i++){ h^=p[i]; h*=0xBF58476D1CE4E5B9ull; h^=h>>31; } return h; } };
typedef function<int(int,int,int,int)> F4;           // f(x00,x01,x10,x11)
typedef function<bool(int,int)> Rel;                 // rel(first,second): first = left / upper / upper left / upper right block
struct Rule{ int K=0,q=0; bool transp=false; F4 ok,fh,fv; Rel rh,rv,rd,ra; bool equal=false,lex=false,intro=false,all=false; long shift=1; };
// exact partition refinement as lumpRight in tm.hpp, but the layers (cell position modulo K) are swept in the order last..first, so that one round carries the information through a whole row
static Automaton lumpSweep(const Automaton&A,int K,const vector<int>&layer,vector<int>&newLayer){
  size_t d=A.size(); vector<int> c(d); vector<vector<int>> by(K); { map<pair<i64,int>,int> m; for(size_t i=0;i<d;i++){ by[layer[i]].push_back(i); c[i]=m.emplace(make_pair(A.fin[i],layer[i]),(int)m.size()).first->second; } }
  size_t nc=0; vector<pair<int,i64>> t; vector<i64> sig;
  while(true){ int next=0; for(int L=K-1;L>=0;L--){ unordered_map<vector<i64>,int,VecHash> m; m.reserve(by[L].size()); for(int i:by[L]){ t.clear(); for(auto&e:A.M[i]) t.push_back({L==K-1?c[e.first]:c[e.first],e.second}); sort(t.begin(),t.end()); sig.clear(); sig.push_back(c[i]); for(size_t j=0;j<t.size();){ size_t k=j; i64 w=0; while(k<t.size()&&t[k].first==t[j].first) w+=t[k++].second; sig.push_back(t[j].first); sig.push_back(w); j=k; }
        auto it=m.find(sig); if(it==m.end()) it=m.emplace(sig,next++).first; t.clear(); c[i]=-1-it->second; } for(int i:by[L]) c[i]=-1-c[i]; }
    if((size_t)next==nc) break; nc=next; }
  Automaton B; B.n0=A.n0; B.start.assign(nc,0); B.fin.assign(nc,0); B.M.resize(nc); newLayer.assign(nc,0); vector<char> done(nc,0);
  for(size_t i=0;i<d;i++){ B.start[c[i]]+=A.start[i]; if(!done[c[i]]){ done[c[i]]=1; newLayer[c[i]]=layer[i]; B.fin[c[i]]=A.fin[i]; map<int,i64> r; for(auto&e:A.M[i]) r[c[e.first]]+=e.second; for(auto&x:r) B.M[c[i]].push_back({x.first,x.second}); } } return B; }
static vector<int> layersOf(const Automaton&A,int K){ vector<int> l(A.size(),-1),q; for(size_t i=0;i<A.size();i++) if(A.start[i]){ l[i]=0; q.push_back(i); } for(size_t h=0;h<q.size();h++) for(auto&e:A.M[q[h]]) if(l[e.first]<0){ l[e.first]=(l[q[h]]+1)%K; q.push_back(e.first); } return l; }
static Automaton reducedLayered(Automaton A,int K){ A=trimmed(A); if(!A.size()) return A; vector<int> l=layersOf(A,K),l2; for(int x:l) if(x<0) return reduced(A);
  for(int round=0;round<6&&A.size();round++){ size_t d=A.size(); A=lumpSweep(A,K,l,l2); for(int&x:l2) x=(K-x)%K; A=lumpSweep(transposed(A),K,l2,l); A=transposed(A); for(int&x:l) x=(K-x)%K; if(A.size()==d) break; } return A; }
static Automaton rowAutomaton(const Rule&R,size_t maxStates){
  int K=R.K,q=R.q; int N=q*q*q*q; vector<char> ok(N,1); vector<int> fhv(N,0),fvv(N,0); vector<int> vals;
  bool useV=R.rv||R.rd||R.ra||R.lex, useH=(bool)R.rh, sameF=!R.fh; F4 fh=R.fh?R.fh:R.fv;
  // scanning block (prev b, prev b+1, cur b, cur b+1) = (x00,x01,x10,x11), or (x00,x10,x01,x11) when columns grow
  for(int a=0;a<q;a++)for(int b=0;b<q;b++)for(int c=0;c<q;c++)for(int d=0;d<q;d++){ int id=((a*q+b)*q+c)*q+d; int x00=a,x01=b,x10=c,x11=d; if(R.transp) swap(x01,x10);
    if(R.ok) ok[id]=R.ok(x00,x01,x10,x11); if(R.fv) fvv[id]=R.fv(x00,x01,x10,x11); if(fh) fhv[id]=fh(x00,x01,x10,x11); vals.push_back(fvv[id]); vals.push_back(fhv[id]); }
  sort(vals.begin(),vals.end()); vals.erase(unique(vals.begin(),vals.end()),vals.end()); int m=vals.size(); auto ix=[&](int v){ return int(lower_bound(vals.begin(),vals.end(),v)-vals.begin())+1; };
  for(int i=0;i<N;i++){ fvv[i]=ix(fvv[i]); fhv[i]=ix(fhv[i]); }
  Rel rh=R.rh,rv=R.rv,ra=R.ra; if(R.transp){ swap(rh,rv); if(R.ra) ra=[r=R.ra](int up,int dn){ return r(dn,up); }; } // transposition exchanges horizontal/vertical and the two ends of an antidiagonal
  if(R.transp&&!sameF) throw 1; useH=(bool)rh; useV=rv||R.rd||ra||R.lex;
  auto tab=[&](const Rel&r){ vector<vector<char>> t(m+1,vector<char>(m+1,1)); if(r) for(int i=0;i<m;i++)for(int j=0;j<m;j++) t[i+1][j+1]=r(vals[i],vals[j]); return t; };
  auto TH=tab(rh),TV=tab(rv),TD=tab(R.rd),TA=tab(ra); bool hasV=(bool)rv,hasD=(bool)R.rd,hasA=(bool)ra; int cap=useV?2:1;
  S s0; memset(&s0,0,sizeof s0); if(R.lex) s0.tie=(1<<max(0,K-2))-1; vector<pair<S,i64>> st{{s0,1}};
  // MERGING: a stored value (g, hl, gz) matters only through the set of values that the next block touching it may still take, given the cells that are
  // already known; it is replaced by the smallest value with the same set. If the set is empty, the row cannot be completed (dropped) or no further row
  // is possible (all such row ends become one state "last", st = 3, which counts once in fin and has no successor).
  auto msk=[&](const vector<vector<char>>&t){ vector<int> r(m+1,0); for(int i=1;i<=m;i++)for(int x=1;x<=m;x++) if(t[i][x]) r[i]|=1<<x; return r; }; auto MH=msk(TH),MV=msk(TV),MD=msk(TD),MA=msk(TA); bool merge=!R.lex&&!R.equal&&m<=24&&(useV||useH);
  vector<int> att2(q*q,0),attf(q*q*q,0),atth(q*q*q,0); if(merge) for(int i=0;i<N;i++) if(ok[i]){ att2[i/(q*q)]|=1<<fvv[i]; attf[i/q]|=1<<fvv[i]; atth[i/q]|=1<<fhv[i]; }
  // settle(t,b): block b of the current row is complete and all cells that the blocks below it need are known: replace g[b]; rt = 1 (used for this only when merging) means
  // "no further row is possible": then the values g and the cells of the current row that are left of the last one are not needed any more and are set to 0.
  auto settle=[&](S&t,int b){ if(t.rt) return; int g=t.g[b]; int V=att2[t.w[b]*q+t.w[b+1]],D=(hasD&&b+2<K)?att2[t.w[b+1]*q+t.w[b+2]]:0,E=(hasA&&b>=1)?att2[t.w[b-1]*q+t.w[b]]:0;
    if((hasV&&!(MV[g]&V))||(D&&!(MD[g]&D))||(E&&!(MA[g]&E))){ t.rt=1; return; } int x=1; while((hasV&&(MV[x]&V)!=(MV[g]&V))||(MD[x]&D)!=(MD[g]&D)||(MA[x]&E)!=(MA[g]&E)) x++; t.g[b]=x; };
  auto settleAll=[&](S&t){ if(!merge||!useV||t.st<1||t.j<2) return; int b=t.j-2; if(hasD){ if(b>=1) settle(t,b-1); if(t.j==K) settle(t,b); } else settle(t,b); if(t.rt){ for(int x=0;x<=b;x++){ t.g[x]=0; t.w[x]=0; } } };
  auto canon=[&](S&t)->bool{ if(!merge) return true; if(t.j==0) return true;
    if(t.st>=1){ int c3=(t.z*q+t.w[t.j])*q+t.w[t.j-1]; int b=t.j-1; int av=attf[c3],ah=atth[c3]; if(useH&&b>=1){ if(!(MH[t.hl]&ah)) return false; int x=1; while((MH[x]&ah)!=(MH[t.hl]&ah)) x++; t.hl=x; }
      if(t.st>=2){ int a=av; if(hasD&&b>=1){ a&=MD[t.gz]; int x=1; while((MD[x]&av)!=(MD[t.gz]&av)) x++; t.gz=x; } if(hasV) a&=MV[t.g[b]]; if(hasA&&b+1<=K-2) a&=MA[t.g[b+1]]; if(!a) return false; } else if(!av) return false; }
    return true; };
  Automaton C=build<S,SH>(0,st,[&](const S&k,auto emit){ int j=k.j; if(k.st==3) return; for(int v=0;v<q;v++){ S t=k; if(R.intro){ if(v>k.mx) break; if(v==k.mx) t.mx++; }
      if(k.st>=1&&j>=1){ int b=j-1; int id=((k.z*q+k.w[j])*q+k.w[j-1])*q+v; if(!ok[id]) continue; int f=fvv[id],h=fhv[id];
        if(R.equal){ if(!k.c) t.c=f; else if(k.c!=f) continue; }
        if(useH&&b>=1&&!TH[k.hl][h]) continue;
        if(k.st>=2){ if(hasV&&!TV[k.g[b]][f]) continue; if(hasD&&b>=1&&!TD[k.gz][f]) continue; if(hasA&&b+1<=K-2&&!TA[k.g[b+1]][f]) continue; }
        if(R.lex){ if(k.st>=2&&k.rt){ if(f<k.g[b]) continue; if(f>k.g[b]) t.rt=0; } if(b>=1&&(k.tie>>(b-1)&1)){ if(k.g[b-1]>f) continue; if(k.g[b-1]<f) t.tie&=~(1<<(b-1)); } }
        if(hasD) t.gz=k.g[b]; if(useV) t.g[b]=(merge&&k.rt)?0:f; if(useH) t.hl=h; }
      t.z=k.st>=1?k.w[j]:0; t.w[j]=v; t.j=j+1; settleAll(t); if(t.j==K&&merge&&t.rt){ int8_t mx=t.mx; memset(&t,0,sizeof(S)); t.st=3; t.mx=mx; emit(t,1); continue; } if(t.j==K){ t.j=0; t.st=min<int>(k.st+1,cap); t.z=t.gz=t.hl=0; t.rt=(R.lex&&t.st>=2)?1:0; if(!hasD&&!hasV&&!R.lex&&K>=2) t.g[0]=0; /* leftmost block value is not used by the antidiagonal rule alone */ }
      if(canon(t)) emit(t,1); } },
    [&](const S&k)->i64{ return k.j==0&&(!R.all||k.mx==q); },maxStates);
  if(getenv("DEBUGSTATES")) cerr<<"cell states "<<C.size()<<" cpu "<<clock()/1e6<<endl; if(C.overflow) return C; C=reducedLayered(C,K); if(getenv("DEBUGSTATES")) cerr<<"reduced "<<C.size()<<" cpu "<<clock()/1e6<<endl;
  // M = C^K on the states met at row ends
  Automaton A; A.n0=-R.shift; vector<int> id(C.size(),-1),q2; auto get=[&](int x){ if(id[x]<0){ id[x]=q2.size(); q2.push_back(x);} return id[x]; };
  for(size_t i=0;i<C.size();i++) if(C.start[i]) get(i);
  for(size_t i=0;i<q2.size();i++){ map<int,i64> v{{q2[i],1}}; for(int t=0;t<K;t++){ map<int,i64> u; for(auto&e:v) for(auto&f:C.M[e.first]){ __int128 w=(__int128)e.second*f.second+u[f.first]; if(w>(__int128)4e18) throw 2; u[f.first]=(i64)w; } v.swap(u);} vector<pair<int,i64>> row; for(auto&e:v) row.push_back({get(e.first),e.second}); A.M.push_back(row); }
  for(int x:q2){ A.start.push_back(C.start[x]); A.fin.push_back(C.fin[x]); } return A; }
// image family: K = columns of the binary array, code(block) = value index 0..base-1
static Automaton imageAutomaton(int K,bool sorted,F4 f,int base,size_t maxStates){
  typedef vector<int> Set; int R=1<<K; auto bit=[&](int r,int j){ return r>>(K-1-j)&1; }; // bit of column j; numerical order of r = lexicographic order of the row
  int T=sorted?1<<(K-1):1; vector<Set> dummy; Set s0; for(int r=0;r<R;r++){ int tie=T-1; bool good=true; if(sorted) for(int j=0;j+1<K;j++){ if(bit(r,j)>bit(r,j+1)) good=false; if(bit(r,j)<bit(r,j+1)) tie&=~(1<<j); } if(good) s0.push_back(r*T+tie); }
  vector<vector<int>> code(R,vector<int>(R)); for(int r=0;r<R;r++)for(int s=0;s<R;s++){ int c=0; for(int j=0;j+1<K;j++) c=c*base+f(bit(r,j),bit(r,j+1),bit(s,j),bit(s,j+1)); code[r][s]=c; }
  vector<pair<Set,i64>> st{{s0,1}};
  return build<Set,VecHash>(0,st,[&](const Set&k,auto emit){ map<int,Set> out; for(int x:k){ int r=x/T,tie=x%T; for(int s=sorted?r:0;s<R;s++){ int t=tie; bool good=true; if(sorted) for(int j=0;j+1<K&&good;j++) if(tie>>j&1){ if(bit(s,j)>bit(s,j+1)) good=false; else if(bit(s,j)<bit(s,j+1)) t&=~(1<<j); } if(good) out[code[r][s]].push_back(s*T+t); } }
    for(auto&e:out){ sort(e.second.begin(),e.second.end()); e.second.erase(unique(e.second.begin(),e.second.end()),e.second.end()); emit(e.second,1); } },[&](const Set&)->i64{ return 1; },maxStates); }
// ---- reading the names
struct Sorted{ int mn,lm,um,mx; Sorted(int a,int b,int c,int d){ int v[4]={a,b,c,d}; sort(v,v+4); mn=v[0]; lm=v[1]; um=v[2]; mx=v[3]; } };
static bool linear(string e,array<int,4>&co){ // "the maximum plus the lower median minus the upper median minus the minimum" -> coefficients of (min, lower median, upper median, max)
  co={0,0,0,0}; int sg=1; static const regex tok("^(?: |the |of |all )*(maximum|minimum|upper median|lower median)(?: value)?(?: (plus|minus))?"); smatch m; bool any=false;
  while(regex_search(e,m,tok)){ string t=m[1]; co[t=="minimum"?0:t=="lower median"?1:t=="upper median"?2:3]+=sg; any=true; bool more=m[2].matched; if(more) sg=m[2]=="plus"?1:-1; e=m.suffix(); if(!more) break; } while(!e.empty()&&e[0]==' ') e=e.substr(1); return any&&e.empty(); }
static F4 lin(array<int,4> c){ return [c](int a,int b,int d,int e){ Sorted s(a,b,d,e); return c[0]*s.mn+c[1]*s.lm+c[2]*s.um+c[3]*s.mx; }; }
static int distinct(int a,int b,int c,int d){ return __builtin_popcount(1u<<a|1u<<b|1u<<c|1u<<d); }
struct Model{ string family; bool image=false; Rule R; int K=0,base=0; bool sorted=false; F4 f; };
static bool understand(const string&name0,Model&M){
  string name=regex_replace(name0,regex("(\\d|n|\\)) X (?=\\d|n|\\()"),"$1X"); while(!name.empty()&&(name.back()=='.'||name.back()==' ')) name.pop_back(); smatch m; Rule&R=M.R;
  static const regex im("^Number of nX(\\d+) (\\(-1,0,1\\)|\\(0,1,2\\)|0\\.\\.4|0,1|binary) arrays (.*)$");
  if(regex_match(name,m,im)){ M.image=true; M.family="image_of_2x2_blocks"; M.K=stoi(m[1])+1; string t=m[3]; smatch w; int kk; 
    static const regex s1("^of (determinants|permanents|sums) of 2X2 subblocks of some \\(n\\+1\\)X(\\d+) binary array( with rows and columns of the latter in lexicographically nondecreasing order)?$");
    static const regex s2("^indicating 2X2 subblocks of some larger \\(n\\+1\\)X(\\d+) binary array having (nonzero determinant|determinant equal to one|two adjacent 1's and two adjacent 0's|an odd sum)(, with rows and columns of the latter in (?:lexicographically nondecreasing|nondecreasing lexicographic) order)?$");
    static const regex s3("^indicating whether each 2X2 subblock of a larger binary array has lexicographically nondecreasing rows and columns, for some larger \\(n\\+1\\)X(\\d+) binary array with rows and columns of the latter in lexicographically nondecreasing order$");
    if(regex_match(t,w,s1)){ kk=stoi(w[2]); M.sorted=w[3].matched; if(w[1]=="determinants"){ M.base=3; M.f=[](int a,int b,int c,int d){ return a*d-b*c+1; }; } else if(w[1]=="permanents"){ M.base=3; M.f=[](int a,int b,int c,int d){ return a*d+b*c; }; } else { M.base=5; M.f=[](int a,int b,int c,int d){ return a+b+c+d; }; } }
    else if(regex_match(t,w,s2)){ kk=stoi(w[1]); M.sorted=w[3].matched; M.base=2; if(w[2]=="nonzero determinant") M.f=[](int a,int b,int c,int d){ return a*d-b*c!=0; }; else if(w[2]=="determinant equal to one") M.f=[](int a,int b,int c,int d){ return a*d-b*c==1; }; else if(w[2]=="an odd sum") M.f=[](int a,int b,int c,int d){ return (a+b+c+d)&1; }; else M.f=[](int a,int b,int c,int d){ return a+b+c+d==2&&a!=d; }; }
    else if(regex_match(t,w,s3)){ kk=stoi(w[1]); M.sorted=true; M.base=2; M.f=[](int a,int b,int c,int d){ return 2*a+b<=2*c+d&&2*a+c<=2*b+d; }; }
    else return false; return kk==M.K; }
  static const regex sh("^Number of (?:\\(n\\+1\\)X\\((\\d+)\\+1\\)|\\(n\\+1\\)X(\\d+)|\\((\\d+)\\+1\\)X\\(n\\+1\\)) 0\\.\\.(\\d+) (?:arrays|matrices) (.*)$");
  if(!regex_match(name,m,sh)) return false; R.K=m[1].matched?stoi(m[1])+1:m[2].matched?stoi(m[2]):stoi(m[3])+1; R.transp=m[3].matched; R.q=stoi(m[4])+1; if(R.K>8||R.q>4) return false; string t=m[5]; smatch w; Rel ne=[](int a,int b){return a!=b;},le=[](int a,int b){return a<=b;},d1=[](int a,int b){return abs(a-b)==1;}; array<int,4> c,c2;
  auto maxd=[](int a,int,int,int d){return max(a,d);}; auto mind=[](int a,int,int,int d){return min(a,d);}; auto maxa=[](int,int b,int c,int){return max(b,c);}; auto mina=[](int,int b,int c,int){return min(b,c);};
  // ---- family local: one condition for each block
  auto local=[&](F4 f){ M.family="local_rule_on_2x2_blocks"; R.ok=f; return true; };
  if(t=="with each 2X2 subblock idempotent") return local([](int a,int b,int c,int d){ return a*a+b*c==a&&a*b+b*d==b&&c*a+d*c==c&&c*b+d*d==d; });
  if(t=="with no 2X2 subblock having x11-x00 less than x10-x01") return local([](int x00,int x01,int x10,int x11){ return !(x11-x00<x10-x01); });
  if(t=="with no 2X2 subblock having its maximum diagonal element less than its minimum antidiagonal element") return local([=](int a,int b,int c,int d){ return !(maxd(a,b,c,d)<mina(a,b,c,d)); });
  if(t=="with no 2X2 subblock having its minimum diagonal element less than its minimum antidiagonal element") return local([=](int a,int b,int c,int d){ return !(mind(a,b,c,d)<mina(a,b,c,d)); });
  if(R.q==2&&regex_match(t,w,regex("with (no|every) 2X2 subblock having (zero|one) or two 1'?s"))){ int o=w[2]=="zero"?0:1; bool no=w[1]=="no"; return local([=](int a,int b,int c,int d){ int s=a+b+c+d; bool in=s==o||s==2; return no?!in:in; }); }
  if(regex_match(t,w,regex("with (.*) (equal|unequal) to (.*) in every 2X2 subblock"))&&linear(w[1],c)&&linear(w[3],c2)){ F4 x=lin(c),y=lin(c2); bool eq=w[2]=="equal"; return local([=](int a,int b,int c,int d){ return (x(a,b,c,d)==y(a,b,c,d))==eq; }); }
  // ---- family distinct: number of different entries in each block, entries renamed in order of first appearance
  if(regex_match(t,w,regex("(containing all values 0\\.\\.\\d+ )?with every 2X2 subblock having ([a-z, ]+) distinct values, and new values 0\\.\\.\\d+ introduced in row major order"))){ if(R.transp) return false; int mask=0; string l=w[2]; const char*nm[5]={"zero","one","two","three","four"}; for(int i=0;i<5;i++) if(l.find(nm[i])!=string::npos) mask|=1<<i; M.family="distinct_values_in_2x2_blocks"; R.all=w[1].matched; R.intro=true; R.ok=[=](int a,int b,int c,int d){ return mask>>distinct(a,b,c,d)&1; }; return true; }
  // ---- families with a block value f = combination of maximum, medians, minimum
  auto val=[&](string e)->bool{ smatch u; // several wordings of the same combinations
    if(e=="sum of all four elements"||e=="the sum of all four elements"){ c={1,1,1,1}; return true; }
    if(e=="two extreme terms minus its two median terms"){ c={1,-1,-1,1}; return true; } if(e=="two median terms"){ c={0,1,1,0}; return true; }
    if(regex_match(e,u,regex("(?:the )?(sum|difference) (?:of|between) (?:the )?(maximum|minimum|upper median|lower median|upper) and (?:the )?(maximum|minimum|upper median|lower median)(?: values?)?"))){ string a=u[2],b=u[3]; if(a=="upper"){ if(b!="lower median") return false; a="upper median"; } return linear("the "+a+(u[1]=="sum"?" plus the ":" minus the ")+b,c); }
    if(regex_match(e,u,regex("(.*) value"))) e=u[1]; return linear(e,c); };
  if(regex_match(t,w,regex("with (.*) of every 2X2 subblock (equal|differing from its horizontal and vertical neighbors by exactly one)"))&&val(w[1])){ R.fv=lin(c); if(w[2]=="equal"){ M.family="block_value_constant"; R.equal=true; } else { M.family="block_value_neighbours_differ_by_one"; R.rh=R.rv=d1; } return true; }
  if(regex_match(t,w,regex("colored with the sets of distinct values in every 2X2 subblock(, with new values 0\\.\\.\\d+ introduced row-major order)?"))){ if(R.transp) return false; M.family="blocks_colored"; R.intro=w[1].matched; R.fv=[](int a,int b,int c,int d){ return int(1u<<a|1u<<b|1u<<c|1u<<d); }; R.rh=R.rv=ne; return true; }
  if(regex_match(t,w,regex("colored with (.*) (?:of|in) (?:every|each) 2X2 subblock"))&&val(w[1])){ M.family="blocks_colored"; R.fv=lin(c); R.rh=R.rv=ne; return true; }
  // ---- family lex
  if(regex_match(t,w,regex("with (?:the )?(sum of|difference between) each 2X2 subblock (maximum and minimum|two extreme terms minus its two median terms|two median terms) lexicographically nondecreasing rowwise and columnwise"))){ string g=w[2]; bool sum=w[1]=="sum of"; if(g=="maximum and minimum") c=sum?array<int,4>{1,0,0,1}:array<int,4>{-1,0,0,1}; else { if(!sum) return false; c=g=="two median terms"?array<int,4>{0,1,1,0}:array<int,4>{1,-1,-1,1}; } M.family="block_values_lexicographic"; R.fv=lin(c); R.lex=true; return true; }
  if(regex_match(t,w,regex("with (.*) of each 2X2 subblock in lexicographically nondecreasing order rowwise and columnwise"))&&val(w[1])){ M.family="block_values_lexicographic"; R.fv=lin(c); R.lex=true; return true; }
  if(t=="with 2X2 subblock sums lexicographically nondecreasing columnwise and rowwise"){ M.family="block_values_lexicographic"; R.fv=lin({1,1,1,1}); R.lex=true; return true; }
  // ---- family relation with diagonal/antidiagonal extremes
  M.family="block_diagonal_extremes_relation";
  if(regex_match(t,w,regex("with every 2X2 subblock diagonal maximum (minus|plus) antidiagonal (maximum|minimum) (nondecreasing horizontally, vertically and ne-to-sw antidiagonally|unequal to its neighbors horizontally, vertically, diagonally and antidiagonally|unequal to its neighbors horizontally, vertically and ne\\+sw antidiagonally|unequal to its neighbors horizontally and vertically)"))){
    int sg=w[1]=="plus"?1:-1; bool mx=w[2]=="maximum"; R.fv=[=](int a,int b,int c,int d){ return max(a,d)+sg*(mx?max(b,c):min(b,c)); }; string r=w[3]; if(r[0]=='n'){ R.rh=R.rv=R.ra=le; } else { R.rh=R.rv=ne; if(r.find("antidiagonally")!=string::npos) R.ra=ne; if(r.find(" diagonally")!=string::npos) R.rd=ne; } return true; }
  if(regex_match(t,w,regex("with every 2X2 subblock (diagonal|antidiagonal) (maximum|minimum) minus (diagonal|antidiagonal) (maximum|minimum) nondecreasing horizontally and (diagonal|antidiagonal) (maximum|minimum) minus (diagonal|antidiagonal) (maximum|minimum) nondecreasing vertically"))){
    auto part=[](string di,string mm)->F4{ bool D=di=="diagonal",X=mm=="maximum"; return [=](int a,int b,int c,int d){ int p=D?a:b,q=D?d:c; return X?max(p,q):min(p,q); }; }; F4 p=part(w[1],w[2]),q=part(w[3],w[4]),r=part(w[5],w[6]),s=part(w[7],w[8]);
    R.fh=[=](int a,int b,int c,int d){ return p(a,b,c,d)-q(a,b,c,d); }; R.fv=[=](int a,int b,int c,int d){ return r(a,b,c,d)-s(a,b,c,d); }; R.rh=R.rv=le; return true; }
  return false; }
// ---- SPECIAL CASES (mode --special): see METHOD.md. Exact values of an automaton are compared modulo 8 primes of 61 bits (product > 2^487, far above all values used).
static vector<vector<u64>> valuesMod(const Automaton&A,long upto,int np){ vector<vector<u64>> v; for(int i=0;i<np;i++) v.push_back(termsmod(A,upto-A.n0+1,primes(np)[i])); return v; } // v[prime][n-n0]
static string termsCheck(const Spec&s,const Automaton&A,bool&ok){ auto v=valuesMod(A,s.offset+(long)s.terms.size(),2); int c=0,m=0; for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<A.n0) continue; c++; bool e=true; for(int p=0;p<2;p++) e&=v[p][n-A.n0]==strmod(s.terms[i],primes(2)[p]); m+=e; } ok=c==m; return "\"terms_checked\":"+to_string(c)+",\"terms_matched\":"+to_string(m); }
static int special(char**argv){ auto specs=loadSpecs(argv[2]); map<string,string> names; { ifstream f(argv[3]); string l; while(getline(f,l)){ auto t=l.find('\t'); names[l.substr(0,t)]=l.substr(t+1); } } ofstream os(argv[4],ios::app);
  auto aut=[&](const string&id){ Model M; if(!understand(names[id],M)) throw 3; return reduced(M.image?imageAutomaton(M.K,M.sorted,M.f,M.base,4000000):rowAutomaton(M.R,4000000)); };
  // (1) polynomial claims whose support points lie beyond the published terms: the missing values are computed from the automaton
  for(string id:{"A226868","A227254","A227556","A227639"}){ const Spec&s=specs[id]; Automaton A=aut(id); bool tok; string tc=termsCheck(s,A,tok); string cl; bool all=tok; for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; Verdict v=proveRecurrence(A,c.c,c.N); auto val=valuesMod(A,c.N+50,8); bool good=true; for(auto&q:c.vals) for(int p=0;p<8;p++) good&=val[p][q.first-A.n0]==strmod(q.second,primes(8)[p]);
      string st=v.status=="PROVED"&&good&&!c.vals.empty()?"PROVED":"UNDECIDED"; all&=st=="PROVED"; cl+=string(k?",":"")+"{\"claim\":"+to_string(k)+",\"order\":"+to_string(c.c.size())+",\"from\":"+to_string(c.N)+",\"status\":\""+st+"\",\"how\":\""+v.how+"; polynomial fixed by "+to_string(c.vals.size())+" consecutive values n="+to_string(c.vals[0].first)+".."+to_string(c.vals.back().first)+" of the automaton, compared modulo 8 primes\"}"; }
    os<<"{\"id\":\""<<id<<"\",\"family\":\"image_of_2x2_blocks\",\"method\":\"transfer matrix; support points beyond the published terms computed from the automaton\",\"states\":"<<A.size()<<","<<tc<<",\"claims\":["<<cl<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; }
  // (2) A236647: the published recurrence stops after a(n-34); the true one has four more terms
  { string id="A236647"; Spec s=specs[id]; Automaton A=aut(id); bool tok; string tc=termsCheck(s,A,tok); Verdict v0=proveRecurrence(A,s.claims[0].c,s.claims[0].N); auto c=s.claims[0].c; for(const char*x:{"1733120","12956032","5889024","-243712"}) c.push_back(x); Verdict v=proveRecurrence(A,c,40); string l; for(auto&x:c) l+=(l.empty()?"":",")+x;
    os<<"{\"id\":\""<<id<<"\",\"family\":\"blocks_colored\",\"states\":"<<A.size()<<","<<tc<<",\"claims\":[{\"claim\":0,\"order\":34,\"from\":35,\"status\":\""<<v0.status<<"\",\"how\":\"published recurrence is cut off after a(n-34)\",\"fails_at\":"<<v0.failsAt<<"}],\"corrected_claim\":{\"recurrence\":["<<l<<"],\"from\":40,\"status\":\""<<v.status<<"\",\"how\":\""<<v.how<<"\"},\"status\":\"PARTIAL\"}"<<endl; }
  // (3) values of the idempotent rule for METHOD.md: NxN matrices with entries 0..q-1
  for(int q=2;q<=4;q++){ cerr<<"idempotent 0.."<<q-1<<" N=K:"; for(int K=2;K<=8;K++){ Rule R; R.K=K; R.q=q; R.ok=[](int a,int b,int c,int d){ return a*a+b*c==a&&a*b+b*d==b&&c*a+d*c==c&&c*b+d*d==d; }; Automaton A=reduced(rowAutomaton(R,4000000)); cerr<<" "<<valuesMod(A,K-1,1)[0][K-1-A.n0]; } cerr<<"\n"; }
  return 0; }
int main(int argc,char**argv){ if(argc>=5&&string(argv[1])=="--special") return special(argv); if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids]\n"; return 1; }
  set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]); map<string,vector<string>> fam; size_t cap=getenv("MAXSTATES")?stoul(getenv("MAXSTATES")):4000000;
  { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); string id=l.substr(0,t); if(!only.empty()&&!only.count(id)) continue; Model M; if(understand(l.substr(t+1),M)) fam[M.family].push_back(id); else cerr<<"not understood: "<<l<<"\n"; } }
  for(auto&f:fam){ vector<char*> av(argv,argv+6); for(auto&s:f.second) av.push_back((char*)s.c_str()); cerr<<f.first<<" ("<<f.second.size()<<")\n";
    runAll(av.size(),av.data(),f.first,[cap](const Spec&,const string&name,Automaton&A)->bool{ Model M; if(!understand(name,M)) return false; A=M.image?imageAutomaton(M.K,M.sorted,M.f,M.base,cap):rowAutomaton(M.R,cap); return true; }); }
  return 0; }
