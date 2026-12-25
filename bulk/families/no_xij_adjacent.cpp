// Slice no_xij_adjacent: arrays with a rule on every element and its neighbours.   See METHOD.md for the fixed-size arrays with entries 0..n.
#include "../tm.hpp"
typedef vector<pair<u128,i64>> Vec;
// ------------------------------------------------------------------ GRID ENGINE
// The array is scanned cell by cell; "time" is the growing dimension, "space" the fixed one of width W.
// state after a complete time-row: for every cell of the last row a code (value v, status s) where s is what the rule must remember about the
// neighbours of the cell seen so far, plus a few global bits. As soon as the last neighbour of a cell has been placed, the rule for that cell is
// checked and its code is replaced by 0. So two pasts with the same state have exactly the same continuations, and every array is counted once.
struct Rule{
  int q=2,W=1,nS=1; vector<array<int,3>> nb; // neighbour offsets (dt,dx,dir); dir = index of the offset in array coordinates (see DIRS), 8 = dummy (keeps the cell alive only)
  function<int(int)> init=[](int){return 0;}; function<int(int,int,int,int)> upd; // new status of a cell (value v,status s) that sees a neighbour with value w in direction dir; -1 = forbidden
  function<int(int,int)> settle; // optional: called when all earlier (in scan order) neighbours of a new cell have been seen
  function<bool(int,int)> ok=[](int,int){return true;}; // rule for a cell all of whose neighbours have been seen
  function<bool(int,int)> okLast; // same, for cells of the last time-row (default ok)
  function<bool(bool,int,int)> allow; // (is first time-row, column, value) allowed
  int par=-1; bool top0=false; vector<pair<int,int>> before; bool lex=false; bool transposed=false; };
static const int DI[8]={0,0,1,-1,1,-1,1,-1}, DJ[8]={1,-1,0,0,1,-1,-1,1}; // 0,1 horizontal; 2,3 vertical; 4,5 diagonal; 6,7 antidiagonal
struct Grid{ Rule R; int C,B,W; vector<int> T; vector<char> okT,okL; vector<int> setT,initT; vector<vector<int>> finOld,finNew; int gshift; int parBit,rowEqBit,colEqBit;
  int code(int v,int s)const{return 1+v*R.nS+s;} int val(int c)const{return (c-1)/R.nS;} int st(int c)const{return (c-1)%R.nS;}
  Grid(const Rule&r):R(r){ W=R.W; C=1+R.q*R.nS; B=1; while((1<<B)<C) B++; gshift=B*(W+1); if(gshift+8+1+1+W>128) throw 1;
    T.assign(9*C*R.q,0); for(int d=0;d<9;d++) for(int c=1;c<C;c++) for(int w=0;w<R.q;w++){ int s=d==8?st(c):R.upd(val(c),st(c),w,d); T[(d*C+c)*R.q+w]=s<0?-1:code(val(c),s); }
    okT.assign(C,1); okL.assign(C,1); setT.assign(C,0); initT.assign(R.q,0); for(int c=1;c<C;c++){ okT[c]=R.ok(val(c),st(c)); okL[c]=R.okLast?R.okLast(val(c),st(c)):R.ok(val(c),st(c)); int s=R.settle?R.settle(val(c),st(c)):st(c); setT[c]=s<0?-1:code(val(c),s); } for(int v=0;v<R.q;v++) initT[v]=R.init(v);
    finOld.assign(W,{}); finNew.assign(W,{}); for(int j=0;j<W;j++){ int lo=-1; for(auto&n:R.nb) if(n[0]==1&&j+n[1]>=0&&j+n[1]<W) lo=max(lo,j+n[1]); if(lo>=0) finOld[lo].push_back(j); else { int l=j; for(auto&n:R.nb) if(n[0]==0&&n[1]>0&&j+n[1]<W) l=max(l,j+n[1]); finNew[l].push_back(j); } }
    parBit=8; rowEqBit=9; colEqBit=10; }
  struct S{ int a[14]; int x; unsigned g; };
  u128 pack(const S&s)const{ u128 k=0; for(int j=0;j<W;j++) k|=(u128)s.a[j]<<(B*j); k|=(u128)s.x<<(B*W); k|=(u128)s.g<<gshift; return k; }
  S unpack(u128 k)const{ S s; int m=(1<<B)-1; for(int j=0;j<W;j++) s.a[j]=(int)(k>>(B*j))&m; s.x=(int)(k>>(B*W))&m; s.g=(unsigned)(k>>gshift); return s; }
  static void norm(Vec&v){ sort(v.begin(),v.end(),[](auto&a,auto&b){return a.first<b.first;}); size_t m=0; for(size_t i=0;i<v.size();i++){ if(m&&v[m-1].first==v[i].first) v[m-1].second+=v[i].second; else v[m++]=v[i]; } v.resize(m); }
  // finOld/finNew: a cell is closed after its last neighbour. For cells of the previous row "all neighbours seen" uses okT.
  void place(int c,bool first,const S&s0,i64 w,Vec&out,int onlyV=-1)const{
    bool parity=(s0.g>>parBit)&1; // parity of the time-row being filled
    bool absent=R.par>=0&&(((parity?1:0)+c)&1)!=R.par;
    if(absent){ S s=s0; int oldc=s.a[c]; s.a[c]=0; int prevx=s.x; s.x=oldc; if(!close(s,c,first,prevx)) return; out.push_back({pack(s),w}); return; }
    for(int v=0;v<R.q;v++){ if(onlyV>=0&&v!=onlyV) continue; if(R.top0&&first&&c==firstCol()&&v!=0) continue; if(R.allow&&!R.allow(first,c,v)) continue;
      unsigned g=s0.g; bool bad=false; for(auto&b:R.before) if(b.second==v&&!(g>>b.first&1)) bad=true; if(bad) continue; for(auto&b:R.before) if(b.first==v) g|=1u<<v;
      if(R.lex){ if(c>=1){ int u=val(s0.a[c-1]); if(g>>(colEqBit+c-1)&1){ if(v<u) continue; if(v>u) g&=~(1u<<(colEqBit+c-1)); } } if(!first&&(g>>rowEqBit&1)){ int o=val(s0.a[c]); if(v<o) continue; if(v>o) g&=~(1u<<rowEqBit); } }
      S s=s0; s.g=g; int cur=code(v,initT[v]);
      for(auto&n:R.nb){ if(!(n[0]<0||(n[0]==0&&n[1]<0))) continue; int j=c+n[1]; if(j<0||j>=W) continue; if(n[0]<0&&first) continue; int*z; if(n[0]==0) z=&s.a[j]; else if(n[1]==-1) z=&s.x; else z=&s.a[j]; if(*z==0) continue;
        int wv=val(*z); int op=n[2]==8?8:(n[2]^1); int z2=T[(op*C+*z)*R.q+v]; if(z2<0){bad=true;break;} int c2=T[(n[2]*C+cur)*R.q+wv]; if(c2<0){bad=true;break;} *z=z2; cur=c2; }
      if(bad) continue; cur=setT[cur]; if(cur<0) continue; int prevx=s.x; s.x=s.a[c]; s.a[c]=cur; if(!close(s,c,first,prevx)) continue; out.push_back({pack(s),w}); } }
  int firstCol()const{ return R.par==1?1:0; }
  bool close(S&s,int c,bool first,int prevx)const{ // after placing column c: s.x = old cell c, prevx = old cell c-1 (its last possible neighbour is column c)
    if(!first){ if(prevx&&!okT[prevx]) return false; for(int j:finOld[c]){ if(j==c){ if(s.x){ if(!okT[s.x]) return false; s.x=0; } } else if(j>c){ if(s.a[j]){ if(!okT[s.a[j]]) return false; s.a[j]=0; } } } if(c==W-1){ if(s.x&&!okT[s.x]) return false; s.x=0; } } else s.x=0;
    for(int j:finNew[c]) if(s.a[j]){ if(!okT[s.a[j]]) return false; s.a[j]=0; }
    return true; }
  void row(u128 key,bool first,Vec&cur)const{ S s=unpack(key); s.x=0; if(R.lex) { s.g|=1u<<rowEqBit; } cur.clear(); cur.push_back({pack(s),1}); Vec nx; for(int c=0;c<W;c++){ nx.clear(); for(auto&e:cur) place(c,first,unpack(e.first),e.second,nx); norm(nx); cur.swap(nx); }
    for(auto&e:cur){ S t=unpack(e.first); if(R.par>=0) t.g^=1u<<parBit; t.g&=~(1u<<rowEqBit); e.first=pack(t);} norm(cur); }
  Automaton make(long n0,size_t cap=400000)const{ S s{}; for(int j=0;j<W;j++) s.a[j]=0; if(R.lex) for(int j=0;j+1<W;j++) s.g|=1u<<(colEqBit+j); Vec st; row(pack(s),true,st); vector<pair<u128,i64>> starts(st.begin(),st.end()); Vec tmp;
    return build<u128,U128Hash>(n0,starts,[&](u128 k,auto emit){ row(k,false,tmp); for(auto&e:tmp) emit(e.first,e.second); },[&](u128 k)->i64{ S t=unpack(k); for(int j=0;j<W;j++) if(t.a[j]&&!okL[t.a[j]]) return 0; return 1; },cap); }
};
// ------------------------------------------------------------------ PARSING HELPERS
struct Shape{ bool transposed; int W; long a; bool good=false; }; // time dimension = n+a
static Shape shape(const string&s){ Shape r; smatch m; static const regex r1("(?:\\(n\\+(\\d+)\\)|\\bn) ?X ?(?:\\((\\d+)\\+(\\d+)\\)|(\\d+))"),r2("(?:\\((\\d+)\\+(\\d+)\\)|(\\d+)) ?X ?(?:\\(n\\+(\\d+)\\)|n\\b)");
  if(regex_search(s,m,r1)){ r.transposed=false; r.a=m[1].matched?stoi(m[1]):0; r.W=m[4].matched?stoi(m[4]):stoi(m[2])+stoi(m[3]); r.good=true; }
  else if(regex_search(s,m,r2)){ r.transposed=true; r.a=m[4].matched?stoi(m[4]):0; r.W=m[3].matched?stoi(m[3]):stoi(m[1])+stoi(m[2]); r.good=true; } return r; }
static unsigned dirsOf(const string&t){ unsigned m=0; if(t.find("king-move")!=string::npos) return 255; if(t.find("horizontal")!=string::npos) m|=3; if(t.find("vertical")!=string::npos) m|=12; if(regex_search(t,regex("(^|[^i])diagonal"))) m|=48; if(t.find("antidiagonal")!=string::npos) m|=192; return m; }
static void setNb(Rule&R,unsigned m,bool tr,bool upDummy=false){ R.nb.clear(); for(int d=0;d<8;d++) if(m>>d&1) R.nb.push_back(tr?array<int,3>{DJ[d],DI[d],d}:array<int,3>{DI[d],DJ[d],d});
  if(upDummy) for(int dt=0;dt<2;dt++) for(int sg=-1;sg<=1;sg+=2){ int a=dt?sg:0,b=dt?0:sg; bool have=false; for(auto&n:R.nb) if(n[0]==a&&n[1]==b) have=true; if(!have) R.nb.push_back({a,b,8}); } }
// "a appearing before b c and d, and b appearing before c in row major order"
static vector<pair<int,int>> beforeOf(const string&s){ vector<pair<int,int>> r; static const regex h("(\\d+) (?:appearing|introduced) before "),num("\\d+"); vector<array<size_t,3>> p; for(sregex_iterator i(s.begin(),s.end(),h),e;i!=e;++i) p.push_back({(size_t)i->position(),(size_t)(i->position()+i->length()),(size_t)stoi((*i)[1])});
  for(size_t k=0;k<p.size();k++){ size_t end=k+1<p.size()?p[k+1][0]:s.find(" in row major",p[k][1]); if(end==string::npos) end=s.size(); string t=s.substr(p[k][1],end-p[k][1]); for(sregex_iterator i(t.begin(),t.end(),num),e;i!=e;++i) r.push_back({(int)p[k][2],stoi(i->str())}); } return r; }
// For a k X n array the scan is column by column, but the name says "in row major order". The count is the same if the "appearing before" conditions
// choose exactly one array from every orbit of the group G of all permutations of the values that keep the rule (pair relation) and fix 0 if the upper left element is 0:
// which array of the orbit is chosen depends only on the order L of first appearances, and we check here that for every possible L exactly one image g(L) is allowed.
static bool canonicalForAnyScan(int q,bool top0,const vector<pair<int,int>>&bef,function<bool(int,int)> rel){ vector<int> p(q); iota(p.begin(),p.end(),0); vector<vector<int>> G; do{ if(top0&&p[0]!=0) continue; bool g=true; for(int a=0;a<q&&g;a++) for(int b=0;b<q&&g;b++) if(rel(a,b)!=rel(p[a],p[b])) g=false; if(g) G.push_back(p); }while(next_permutation(p.begin(),p.end()));
  vector<int> L; bool good=true; function<void(unsigned)> rec=[&](unsigned used){ if(!good) return; if(!L.empty()){ set<vector<int>> im; for(auto&g:G){ vector<int> t; for(int x:L) t.push_back(g[x]); unsigned seen=0; bool o=true; for(int x:t){ for(auto&b:bef) if(b.second==x&&!(seen>>b.first&1)) o=false; seen|=1u<<x; } if(o) im.insert(t); } if(im.size()!=1){ good=false; return; } } for(int x=0;x<q;x++) if(!(used>>x&1)){ if(L.empty()&&top0&&x) continue; L.push_back(x); rec(used|1u<<x); L.pop_back(); } }; rec(0); return good; }
// ------------------------------------------------------------------ TEMPLATES ON GRIDS
static bool gridModel(const Spec&s,const string&nm,Automaton&A){ Shape sh=shape(nm); if(!sh.good||sh.W>12) return false; smatch m; Rule R; R.W=sh.W; R.transposed=sh.transposed; auto has=[&](const char*p){return nm.find(p)!=string::npos;};
  if(has("binary arrays")) R.q=2; else { static const regex q("0\\.\\.(\\d+) (?:arrays|white|black)"); if(!regex_search(nm,m,q)) return false; R.q=stoi(m[1])+1; }
  if(has("white square subarrays")||has("white-square subarrays")) R.par=0; if(has("black square subarrays")||has("black-square subarrays")) R.par=1;
  R.top0=has("upper left element zero")||has("top left element zero"); R.before=beforeOf(nm); long fac=1; { static const regex h("^Half the number"),h2("^1/(\\d+) the number"); if(regex_search(nm,h)) fac=2; else if(regex_search(nm,m,h2)) fac=stoi(m[1]); }
  bool half=fac==2&&R.q!=2&&R.q%2==0&&has("either the maximum or the minimum"); // x -> q-1-x keeps the max/min rule and has no fixed array for even q: half of the arrays have a small upper left element
  if(half){ int h=R.q/2; R.allow=[=](bool first,int c,int v){ return !first||c||v<h; }; } else if(fac!=1){ if(fac!=R.q||R.top0) return false; R.top0=true; } // only used for rules invariant under all permutations of the values (checked per template): 1/q of the arrays have upper left element 0
  if(has("connected")) return false;
  static const string D="((?:horizontal|vertical|diagonal|antidiagonal)(?:ly)?(?:,? (?:and |or )?(?:horizontal|vertical|diagonal|antidiagonal)(?:ly)?)*)";
  static const regex t1("arrays with no element x\\(i,j\\) adjacent to (itself or )?value (\\d+)-x\\(i,j\\) "+D);
  static const regex t3("x\\(i,j\\) with each element "+D+" next to at least (one element|two elements) with value (?:\\(x\\(i,j\\)\\+1\\) mod (\\d+)|(\\d+)-x\\(i,j\\))( and at least one element with value \\(x\\(i,j\\)-1\\) mod (\\d+))?(, no adjacent elements equal)?(?:,? and upper left element zero)?\\.?$");
  static const regex t4("arrays with no element (less than|having|unequal to) a strict majority of its (.*?) neighbors( equal to one| equal to itself plus one mod (\\d+), with upper left element zero.*)?\\.?$");
  static const regex t5("arrays with every element next to itself plus and minus one within the range 0\\.\\.(\\d+) "+D+"(, with no adjacent elements equal)?\\.?$");
  static const regex t6("arrays with (every|each) element equal to (some|at least one|at least two|exactly one or two of its) ?"+D+"? ?neighbors?(, with top left element zero)?\\.?$");
  static const regex t8("arrays with no element (greater than|less than|equal to) all horizontal neighbors or (greater than|less than|equal to) all vertical neighbors\\.?$");
  static const regex t9("arrays with every element both >= and <= some "+D+" neighbor\\.?$");
  static const regex t10("arrays with no element equal the average of immediate neighbors vertically above(, diagonally above and left)?,? and horizontally left of it\\.?$");
  static const regex t11("arrays with every element neighboring "+D+" both a (\\d) and a (\\d)(, and \\d introduced before \\d in row major order)?\\.?$");
  static const regex t12("arrays with (?:every|each) element equal to either the sum mod (\\d+) of its "+D+" neighbors or the sum mod (\\d+) of its "+D+" neighbors\\.?$");
  static const regex t13("arrays with each element equal to either the maximum or the minimum of its "+D+" neighbors\\.?$");
  static const regex t14("arrays with rows and columns lexicographically nondecreasing and every element equal to at least one "+D+" neighbor\\.?$");
  int q=R.q; const int O=8; // offset for signed statuses
  if(regex_search(nm,m,t1)){ // T1: pair relation; status empty
    bool self=m[1].matched; int K=stoi(m[2]); unsigned d=dirsOf(m[3]); auto rel=[=](int v,int w){ return v+w!=K&&!(self&&v==w); }; R.upd=[=](int v,int,int w,int){ return rel(v,w)?0:-1; }; setNb(R,d,sh.transposed); if(fac!=1) return false;
    if(!R.before.empty()&&sh.transposed&&!canonicalForAnyScan(q,R.top0,R.before,rel)) return false; }
  else if(regex_search(nm,m,t3)){ // T3: status = min(number of neighbours x+1 (or K-x) seen, needed) + 4*(a neighbour x-1 has been seen)
    unsigned d=dirsOf(m[1]); int need=m[2]=="two elements"?2:1; bool mod=m[3].matched; int md=mod?stoi(m[3]):0,K=mod?0:stoi(m[4]); bool minus=m[5].matched; if(minus&&stoi(m[6])!=md) return false; bool ne=m[7].matched; if(mod&&md!=q) return false; if(fac!=1||!R.before.empty()) return false;
    R.nS=8; R.upd=[=](int v,int s,int w,int)->int{ if(ne&&v==w) return -1; int a=s&3,b=s>>2; if(mod?w==(v+1)%md:w==K-v) a=min(a+1,need); if(minus&&w==(v+md-1)%md) b=1; return a+4*b; }; R.ok=[=](int,int s){ return (s&3)>=need&&(!minus||(s>>2)); }; setNb(R,d,sh.transposed); }
  else if(regex_search(nm,m,t4)){ // T4: status = (number of neighbours in the bad relation) - (number of the others)
    string k=m[1]; unsigned d=dirsOf(m[2]); int kind; if(k=="less than"&&!m[3].matched) kind=0; else if(k=="unequal to"&&!m[3].matched) kind=1; else if(k=="having"&&m[4].matched) kind=2; else if(k=="having"&&m[3].matched) kind=3; else return false; int md=kind==2?stoi(m[4]):0; if(kind==2&&md!=q) return false; if(fac!=1&&kind!=1) return false; if(!R.before.empty()) return false;
    R.nS=17; R.init=[=](int){return O;}; R.upd=[=](int v,int s,int w,int){ bool b=kind==0?w>v:kind==1?w!=v:kind==2?w==(v+1)%md:w==1; return s+(b?1:-1); }; R.ok=[=](int,int s){return s<=O;}; setNb(R,d,sh.transposed); }
  else if(regex_search(nm,m,t5)){ // T5: status bits: x+1 seen (or not needed), x-1 seen (or not needed)
    int mx=stoi(m[1]); if(mx!=q-1) return false; unsigned d=dirsOf(m[2]); bool ne=m[3].matched; R.nS=4; R.init=[=](int v){ return (v+1>mx?1:0)|(v-1<0?2:0); }; R.upd=[=](int v,int s,int w,int){ if(ne&&v==w) return -1; if(w==v+1) s|=1; if(w==v-1) s|=2; return s; }; R.ok=[](int,int s){return s==3;}; setNb(R,d,sh.transposed); }
  else if(regex_search(nm,m,t6)){ // T6: status = number of equal neighbours (capped)
    string k=m[2]; unsigned d=m[3].matched?dirsOf(m[3]):15; int lo=k=="at least two"?2:1,hi=k=="exactly one or two of its"?2:99; int cap=hi==99?lo:3; R.nS=4; R.upd=[=](int v,int s,int w,int){ if(v==w) s=min(s+1,cap); return s>hi?-1:s; }; R.ok=[=](int,int s){return s>=lo;}; setNb(R,d,sh.transposed); }
  else if(regex_search(nm,m,t8)){ // T8: status bits: a horizontal neighbour breaks "x R all horizontal", a vertical one breaks "x R all vertical"
    auto kind=[](string t){return t=="greater than"?0:t=="less than"?1:2;}; int kh=kind(m[1]),kv=kind(m[2]); if(fac!=1) return false; auto r=[](int k,int v,int w){return k==0?v>w:k==1?v<w:v==w;}; R.nS=4; R.upd=[=](int v,int s,int w,int d){ if(d<2){ if(!r(kh,v,w)) s|=1; } else if(!r(kv,v,w)) s|=2; return s; }; R.ok=[](int,int s){return s==3;}; setNb(R,15,sh.transposed); }
  else if(regex_search(nm,m,t9)){ // T9: status bits: neighbour <= x seen, neighbour >= x seen
    if(fac!=1) return false; R.nS=4; R.upd=[=](int v,int s,int w,int){ if(w<=v) s|=1; if(w>=v) s|=2; return s; }; R.ok=[](int,int s){return s==3;}; setNb(R,dirsOf(m[1]),sh.transposed); }
  else if(regex_search(nm,m,t10)){ // T10: only the neighbours above, left (and above-left) count; they are all seen before the cell in both scan orders, so the rule is checked at once (settle)
    if(fac!=1) return false; bool dg=m[1].matched; int mx=3*(q-1)+1; R.nS=4*mx; R.upd=[=](int,int s,int w,int d){ if(d==1||d==3||(dg&&d==5)) return s+4*w+1; return s; }; R.settle=[=](int v,int s){ int c=s&3,su=s>>2; return c&&v*c==su?-1:0; }; setNb(R,dg?63:15,sh.transposed); }
  else if(regex_search(nm,m,t11)){ // T11: status bits: a neighbour with value a, one with value b seen
    int a=stoi(m[2]),b=stoi(m[3]); if(fac!=1) return false; if(sh.transposed&&!R.before.empty()) return false; R.nS=4; R.upd=[=](int,int s,int w,int){ if(w==a) s|=1; if(w==b) s|=2; return s; }; R.ok=[](int,int s){return s==3;}; setNb(R,dirsOf(m[1]),sh.transposed); }
  else if(regex_search(nm,m,t12)){ // T12: status = (sum over the first kind of neighbours, sum over the second kind) mod q
    int md=stoi(m[1]); if(md!=stoi(m[3])||md!=q||fac!=1) return false; unsigned d1=dirsOf(m[2]),d2=dirsOf(m[4]); if(d1&d2) return false; R.nS=q*q; R.upd=[=](int,int s,int w,int d){ int a=s%q,b=s/q; if(d1>>d&1) a=(a+w)%q; else b=(b+w)%q; return a+q*b; }; R.ok=[=](int v,int s){return s%q==v||s/q==v;}; setNb(R,d1|d2,sh.transposed); }
  else if(regex_search(nm,m,t13)){ // T13: status bits: larger, smaller, equal neighbour seen
    R.nS=8; R.upd=[=](int v,int s,int w,int){ return s|(w>v?1:w<v?2:4); }; R.ok=[](int,int s){return (s&4)&&(s&3)!=3;}; setNb(R,dirsOf(m[1]),sh.transposed); }
  else if(regex_search(nm,m,t14)){ // T14: T6 plus: for neighbouring columns "equal so far" bits, and inside a row the bit "equal to the previous row so far"
    if(fac!=1) return false; R.lex=true; R.nS=2; R.upd=[=](int v,int s,int w,int){ return s|(v==w); }; R.ok=[](int,int s){return s==1;}; setNb(R,dirsOf(m[1]),sh.transposed,true); }
  else return false;
  if(sh.a<0) return false; Grid G(R); A=G.make(1-sh.a); return true; }

// ------------------------------------------------------------------ OTHER TEMPLATES
// T20 city-block movements: value of a cell = direction index of the neighbour it moves to (0 right,1 left,2 down,3 up); status = number of neighbours moving into it (at most 2).
static bool cityModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of city-block distance 1, pressure limit 2 movements in an n ?X ?(\\d+) array with each element moving exactly one horizontally or vertically(,| and) no element acquiring more than two neighbors(, and without 2-loops)?\\.?$"); if(!regex_search(nm,m,rx)) return false; bool noloop=m[3].matched; int W=stoi(m[1]);
  Rule R; R.W=W; R.q=4; R.nS=3; R.upd=[=](int v,int s,int w,int d){ if(w==(d^1)){ if(noloop&&v==d) return -1; return s==2?-1:s+1; } return s; }; R.allow=[=](bool first,int c,int v){ return !(v==3&&first)&&!(v==1&&c==0)&&!(v==0&&c==W-1); }; R.okLast=[](int v,int){ return v!=2; }; setNb(R,15,false); Grid G(R); A=G.make(1); return true; }
// T21 arrays of length n, entries 0..q: grid of width 1, status = the element already has a suitable neighbour.
static bool pred(const string&nm,function<bool(int)>&P,int&d,bool&start0){ smatch m; static const regex rx("with each element (?:(unequal) to at least one neighbor|differing from at least one neighbor by (?:(\\d+) or more|(\\d+) or less|something other than (\\d+)))(, starting with 0)?\\.?$"); if(!regex_search(nm,m,rx)) return false; start0=m[5].matched;
  if(m[1].matched){ d=0; P=[](int x){return x!=0;}; } else if(m[2].matched){ int D=stoi(m[2]); d=D; P=[=](int x){return x>=D;}; } else if(m[3].matched){ int D=stoi(m[3]); d=D; P=[=](int x){return x<=D;}; } else { int D=stoi(m[4]); d=D; P=[=](int x){return x!=D;}; } return true; }
static bool lineModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of 0\\.\\.(\\d+) arrays of length n "); if(!regex_search(nm,m,rx)) return false; function<bool(int)> P; int d; bool z; if(!pred(nm,P,d,z)) return false; Rule R; R.W=1; R.q=stoi(m[1])+1; R.nS=2; R.top0=z; R.upd=[=](int v,int s,int w,int){ return s|(P(abs(v-w))?1:0); }; R.ok=[](int,int s){return s==1;}; setNb(R,12,false); Grid G(R); A=G.make(1); return true; }
// T22 arrays of fixed length k, entries 0..n: read the values v=0,1,...,n one after the other and choose the set of positions with value v.
// state: for every position: unassigned, or (age = v - value, capped at d, where all larger differences behave alike; already has a suitable neighbour or not).
static bool sweepModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of 0\\.\\.n arrays of length (\\d+) "); if(!regex_search(nm,m,rx)) return false; int k=stoi(m[1]); function<bool(int)> P; int d; bool z; if(!pred(nm,P,d,z)) return false; if(k>9||d>3) return false;
  // P must be constant for differences > d (true for all four rules)
  typedef array<signed char,10> K; auto pk=[&](const K&a){ u64 r=0; for(int i=0;i<k;i++) r|=(u64)a[i]<<(4*i); return r; }; auto un=[&](u64 r){ K a{}; for(int i=0;i<k;i++) a[i]=(r>>(4*i))&15; return a; };
  // code 0 = unassigned, 1+age+(d+1)*sat with age 0..d
  auto step=[&](u64 key,bool firstStep,function<void(u64,i64)> emit){ K a=un(key); vector<int> fr; for(int i=0;i<k;i++) if(!a[i]) fr.push_back(i); if(!firstStep) for(int i=0;i<k;i++) if(a[i]){ int g=(a[i]-1)%(d+1),s=(a[i]-1)/(d+1); g=min(g+1,d+1); a[i]=100+2*g+s; } // temporarily 100+2*age+sat with age up to d+1 (= more than d)
    for(int S=0;S<(1<<fr.size());S++){ K b=a; for(size_t t=0;t<fr.size();t++) if(S>>t&1) b[fr[t]]=100; if(firstStep&&z&&b[0]!=100) continue; for(int i=0;i<k;i++) if(b[i]>=100&&(b[i]-100)/2==0) for(int j=i-1;j<=i+1;j+=2) if(j>=0&&j<k&&b[j]>=100){ int g=(b[j]-100)/2; if(P(g)){ b[i]|=1; b[j]|=1; } }
      bool bad=false; for(int i=0;i<k&&!bad;i++) if(b[i]>=100){ bool open=(i>0&&!b[i-1])||(i<k-1&&!b[i+1]); int s=b[i]&1; if(!open&&!s) bad=true; }
      if(bad) continue; K c{}; for(int i=0;i<k;i++) if(b[i]>=100){ bool open=(i>0&&!b[i-1])||(i<k-1&&!b[i+1]); int s=b[i]&1,g=min((b[i]-100)/2,d); if(!open) g=d; c[i]=1+g+(d+1)*s; } emit(pk(c),1); } };
  vector<pair<u64,i64>> st; step(0,true,[&](u64 x,i64 w){ st.push_back({x,w}); }); A=build<u64,hash<u64>>(0,st,[&](u64 x,auto emit){ step(x,false,[&](u64 y,i64 w){ emit(y,w); }); },[&](u64 x)->i64{ K a=un(x); for(int i=0;i<k;i++) if(!a[i]) return 0; return 1; }); return true; }
// a(n) = sum_i c[i]*C(n-n0,i) as an automaton: path with loops
static Automaton binomialAutomaton(long n0,const vector<i64>&c){ Automaton A; A.n0=n0; size_t d=c.size(); A.start.assign(d,0); A.start[0]=1; A.fin=c; A.M.resize(d); for(size_t i=0;i<d;i++){ A.M[i].push_back({(int)i,1}); if(i+1<d) A.M[i].push_back({(int)i+1,1}); } return A; }
// a(n0..n0+R) given, a(n) linear with slope D from n0+R on
static Automaton linearTail(long n0,const vector<i64>&v,i64 D){ Automaton A; A.n0=n0; size_t R=v.size(); A.start.assign(R+1,0); A.start[0]=1; A.fin=v; A.fin.push_back(D); A.M.resize(R+1); for(size_t i=0;i+1<R;i++) A.M[i].push_back({(int)i+1,1}); A.M[R-1].push_back({(int)R-1,1}); A.M[R-1].push_back({(int)R,1}); A.M[R].push_back({(int)R,1}); return A; }
// Lower triangle (cells (i,j), 0<=j<=i<k) scanned row by row. allowed(diff) for neighbouring cells. If rel, values are integers modulo a common constant, else 0..n.
static i64 triangleCount(int k,bool diag,int lo,int hi,bool rel,int n){ // |difference| in lo..hi
  typedef vector<pair<u128,i64>> V; auto get=[](u128 key,int i){ return (int)(signed char)(unsigned char)(key>>(8*i)); }; auto put=[](u128 key,int i,int v){ return (key&~((u128)255<<(8*i)))|((u128)(unsigned char)(signed char)v<<(8*i)); };
  // slots 0..k-1 = current profile (new row for columns < j, old row for columns >= j), slot k = old cell (i-1,j-1)
  V cur; if(rel) cur.push_back({0,1}); else for(int v=0;v<=n;v++) cur.push_back({put(0,0,v),1}); auto okd=[&](int a,int b){ int d=abs(a-b); return d>=lo&&d<=hi; };
  for(int i=1;i<k;i++) for(int j=0;j<=i;j++){ V nx; nx.reserve(cur.size()*3); bool lastRow=i==k-1; for(auto&e:cur){ int ref=j<i?get(e.first,j):get(e.first,j-1); // a neighbour already placed: above, or left for the last cell of the row
        for(int v=ref-hi;v<=ref+hi;v++){ if(!rel&&(v<0||v>n)) continue; if(!okd(v,ref)) continue; if(j>0&&!okd(v,get(e.first,j-1))) continue; if(diag){ if(j>0&&!okd(v,get(e.first,k))) continue; if(j+1<i&&!okd(v,get(e.first,j+1))) continue; }
          u128 t=e.first; t=put(t,k,j<i&&diag?get(t,j):0); t=put(t,j,v); if(lastRow&&j>0) t=put(t,j-1,0); // in the last row old cells are not needed any more
          if(j==i) t=put(t,k,0); if(rel){ // normalize: subtract the newest value from all live slots
            u128 r=0; for(int x=0;x<=k;x++){ bool live=x==k?(j<i&&diag):(x==j||(x<j&&!lastRow)||(x>j&&x<i)); if(live) r=put(r,x,get(t,x)-v); } t=r; }
          nx.push_back({t,e.second}); } }
      sort(nx.begin(),nx.end(),[](auto&a,auto&b){return a.first<b.first;}); size_t m=0; for(size_t x=0;x<nx.size();x++){ if(m&&nx[m-1].first==nx[x].first) nx[m-1].second+=nx[x].second; else nx[m++]=nx[x]; } nx.resize(m); cur.swap(nx); }
  i64 s=0; for(auto&e:cur) s+=e.second; return s; }
static bool triangleModel(const string&nm,Automaton&A){ smatch m; static const regex r1("^Number of lower triangles of a (\\d+) ?X ?\\d+ 0\\.\\.n array with (?:(no) element differing from any of its (horizontal or vertical) neighbors by more than one|each element differing from all of its (.*) neighbors by (one or less|two or less|one))\\.?$"), r2("^Number of lower triangles of a (\\d+) ?X ?\\d+ integer array with each element differing from all of its (.*) neighbors by n or less and triangles differing by a constant counted only once\\.?$");
  if(regex_search(nm,m,r1)){ int k=stoi(m[1]); string dirs=m[2].matched?m[3]:m[4]; unsigned d=dirsOf(dirs); if(d!=15&&d!=255) return false; int hi=1,lo=0; if(!m[2].matched){ if(m[5]=="two or less") hi=2; if(m[5]=="one") lo=1; }
    // the range max-min of a triangle is at most hi*diameter =: Rm (METHOD.md); a(n) = sum_r (n+1-r) N_r (r<=n), so a is linear for n >= Rm, slope a(Rm+1)-a(Rm)
    int diam=d==15?2*(k-1):k-1; int Rm=hi*diam; vector<i64> v; for(int n=0;n<=Rm+1;n++) v.push_back(triangleCount(k,d==255,lo,hi,false,n)); i64 D=v[Rm+1]-v[Rm]; v.pop_back(); A=linearTail(0,v,D); return true; }
  if(regex_search(nm,m,r2)){ int k=stoi(m[1]); unsigned d=dirsOf(m[2]); if(d!=15&&d!=255) return false; int D=k*(k+1)/2-1; // Ehrhart polynomial of degree D; a(-t)=(-1)^D a(t-1) (METHOD.md)
    int mm=(D+1)/2; vector<__int128> a; for(int n=0;n<=mm;n++) a.push_back(triangleCount(k,d==255,0,n,true,0)); // values at n=-(mm+1)..mm : 2mm+2 >= D+1 of them
    vector<__int128> f; for(int t=mm+1;t>=1;t--) f.push_back((D&1?-1:1)*a[t-1]); for(auto x:a) f.push_back(x); int sz=f.size(); // f[i] = value at n = i-(mm+1)
    // finite differences: extend to n = 0..D by Newton interpolation; the surplus values must agree with degree D
    vector<__int128> diff=f; vector<__int128> lead; for(int o=0;o<sz;o++){ lead.push_back(diff[0]); for(int i=0;i+1<(int)diff.size();i++) diff[i]=diff[i+1]-diff[i]; diff.pop_back(); } for(int o=D+1;o<sz;o++) if(lead[o]!=0) return false;
    auto val=[&](int n){ __int128 s=0,b=1; int x=n+mm+1; for(int o=0;o<=D;o++){ s+=lead[o]*b; b=b*(x-o)/(o+1); } return s; }; vector<__int128> g; for(int n=0;n<=D;n++) g.push_back(val(n)); vector<i64> c; for(int o=0;o<=D;o++){ if(g[0]<0||g[0]>(__int128)4e18) return false; c.push_back((i64)g[0]); for(int i=0;i+1<(int)g.size();i++) g[i]=g[i+1]-g[i]; g.pop_back(); }
    A=binomialAutomaton(0,c); return true; }
  return false; }
// T24 k X k X k triangular arrays 0..n, no element outside the range of its two lower neighbours: only comparisons matter, so a(n) = sum_j C(n+1,j)*w_j, w_j = number of
// ways to write the set of cells as an ordered sequence of j nonempty levels obeying the rule. U = cells with smaller value than the current level, S = the level:
// x in S needs a lower neighbour in U+S and a lower neighbour not in U.
static bool triRangeModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of (\\d+) ?X ?\\d+ ?X ?\\d+ triangular 0\\.\\.n arrays with no element lying outside the \\(possibly reversed\\) range delimited by its sw and se neighbors(, and no element equal to its horizontal neighbors)?\\.?$"); if(!regex_search(nm,m,rx)) return false; int k=stoi(m[1]); bool ne=m[2].matched; if(k>5) return false; int N=k*(k+1)/2; auto id=[](int i,int j){return i*(i+1)/2+j;}; vector<int> lowN(N,0),hor(N,0); for(int i=0;i<k;i++) for(int j=0;j<=i;j++){ if(i+1<k) lowN[id(i,j)]=(1<<id(i+1,j))|(1<<id(i+1,j+1)); if(j<i) hor[id(i,j)]=1<<id(i,j+1); }
  int F=(1<<N)-1; vector<vector<i64>> w(F+1); w[0]={1}; vector<int> order(F+1); iota(order.begin(),order.end(),0); vector<i64> total(N+1,0);
  for(int U=0;U<=F;U++){ if(w[U].empty()) continue; if(U==F){ for(size_t j=0;j<w[U].size();j++) total[j]=w[U][j]; break; } int C=F&~U; // enumerate nonempty S subset of C, cell by cell from the bottom row upwards so that the lower neighbours are decided first
    function<void(int,int)> rec=[&](int x,int S){ if(x<0){ if(!S) return; auto&t=w[U|S]; if(t.size()<w[U].size()+1) t.resize(w[U].size()+1,0); for(size_t j=0;j<w[U].size();j++) t[j+1]+=w[U][j]; return; } rec(x-1,S); if(C>>x&1){ if(ne&&(hor[x]&S)) return; if(lowN[x]){ if(!((U|S)&lowN[x])) return; if(!(lowN[x]&~U)) return; } rec(x-1,S|1<<x); } }; rec(N-1,0); }
  A=binomialAutomaton(-1,total); return true; }
// T25 minimum of k adjacent elements: b is such a sequence of minima iff every b_i is the maximum of some k consecutive places containing i (places outside 1..n do not count).
// (If b_i=min a over window i, the place where the minimum is attained lies only in windows with b <= b_i; conversely take a_j = max of b over the windows containing j.)
// state: suffix maxima of the last k-1 elements (for elements before the start: -1) and for every position whose element still needs more elements <= itself to its right: how many.
static bool minModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of n[- ]element 0\\.\\.(\\d+) arrays with each element the minimum of (\\d+) adjacent elements of a random 0\\.\\.(\\d+) array of n\\+(\\d+) elements\\.?$"); if(!regex_search(nm,m,rx)) return false; int q=stoi(m[1])+1,k=stoi(m[2]); if(m[1]!=m[3]||stoi(m[4])!=k-1) return false;
  typedef vector<signed char> K; K s0(2*(k-1)); for(int i=0;i<k-1;i++){ s0[i]=-1; s0[k-1+i]=0; } // s[0]=newest
  auto step=[&](const K&s,auto emit){ for(int x=0;x<q;x++){ bool bad=false; for(int i=0;i<k-1;i++) if(s[k-1+i]>0&&x>s[i]) bad=true; if(bad) continue; int L=0; while(L<k-1&&s[L]<=x) L++; K t(2*(k-1)); t[0]=x; t[k-1]=k-1-L; for(int i=0;i+1<k-1;i++){ t[i+1]=max<int>(s[i],x); t[k-1+i+1]=s[k-1+i]>0?s[k-1+i]-1:0; }
      // an element that is still pending after k-1 more elements would need > 0 with need <= k-1, impossible: need decreases by one each step
      emit(t,1); } };
  vector<pair<K,i64>> st; step(s0,[&](const K&t,i64 w){ st.push_back({t,w}); }); A=build<K,VecHash>(1,st,[&](const K&s,auto emit){ step(s,emit); },[&](const K&)->i64{return 1;}); return true; }
// T26 "no element equal to a plus the sum of elements to its left or b plus the sum of elements above it or c plus the sum of the elements diagonally to its northwest, modulo q"
// state: per column the sum of the elements above and the sum on the diagonal that arrives there.
static bool sumModel(const string&nm,Automaton&A){ smatch m; static const string N="(zero|one|two|three)"; static const regex rx("0\\.\\.(\\d+) arrays with no element equal to "+N+" plus the sum of elements to its left or "+N+" plus the sum of elements above it or "+N+" plus the sum of the elements diagonally to its northwest, modulo (\\d+)\\.?$"); if(!regex_search(nm,m,rx)) return false; Shape sh=shape(nm); int q=stoi(m[1])+1; if(!sh.good||stoi(m[5])!=q) return false; auto num=[](string s){return s=="zero"?0:s=="one"?1:s=="two"?2:3;}; int cl=num(m[2]),ca=num(m[3]),cd=num(m[4]); if(sh.transposed) swap(cl,ca); int W=sh.W;
  typedef vector<signed char> K; auto step=[&](const K&s,auto emit){ K t(2*W,0); function<void(int,int)> rec=[&](int c,int rs){ if(c==W){ emit(t,1); return; } for(int x=0;x<q;x++){ if(x==(cl+rs)%q||x==(ca+s[c])%q||x==(cd+s[W+c])%q) continue; t[c]=(s[c]+x)%q; if(c+1<W) t[W+c+1]=(s[W+c]+x)%q; rec(c+1,(rs+x)%q); } }; rec(0,0); };
  K z(2*W,0); vector<pair<K,i64>> st; step(z,[&](const K&t,i64 w){ st.push_back({t,w}); }); A=build<K,VecHash>(1-sh.a,st,[&](const K&s,auto emit){ step(s,emit); },[&](const K&)->i64{return 1;}); return true; }
// T27 1..4 arrays with all 1s, 2s, 3s, 4s connected, the four corners 1 2 / 3 4 and at most mx equal neighbours for every element; also the slanted shape.
// state: values of the last row, which of its cells are connected so far, equal neighbours so far, which colours are finished.
static bool connModel(const string&nm,Automaton&A){ smatch m; static const regex rx("^Number of (slanted )?(?:n ?X ?(\\d+)|(\\d+) ?X ?n) (?:\\(i=1\\.\\.\\w+\\) ?X ?\\(j=i\\.\\.\\w+\\+i-1\\) )?1\\.\\.4 arrays with all 1'?s connected, all 2'?s connected, all 3'?s connected, all 4'?s connected, 1 in the upper left corner, 2 in the upper right corner, 3 in the lower left corner, 4 in the lower right corner, and with no element having more than (\\d) neighbors with the same value\\.?$"); if(!regex_search(nm,m,rx)) return false;
  bool sl=m[1].matched,tr=m[3].matched; int W=stoi(tr?m[3]:m[2]),mx=stoi(m[4]); if(W>7) return false; int c00=0,c0W=tr?2:1,cn0=tr?1:2,cnW=3; // corners: (first,0),(first,W-1),(last,0),(last,W-1)
  // vertical neighbours of the new cell (t+1,x): straight shape (t,x). Slanted n X k: row i holds j=i..k+i-1, x=j-i: (i+1,x) is below (i,x+1). Slanted k X n: x=i, time=j-i: neighbours (t,x) in the same row, and the cell above (i-1,j) has time t+1: x-1 -> (t+2..) see below.
  vector<int> up; bool side=true; if(!sl) up={0}; else if(!tr) up={1}; else { up={0}; side=false; } // slanted k X n: (i,time c): same array row c-1 -> (t,x); same array column j=i+c: (i-1,c+1) and (i+1,c-1) -> new cell (t+1,x) touches (t,x+1)
  if(sl&&tr) up={0,1};
  typedef vector<signed char> K; // vals W, labels W, counts W, finished mask 1
  auto step=[&](const K&s,bool first,auto emit){ vector<int> v(W); int pc[16]={0}; if(!first) for(int x=0;x<W;x++) pc[x]=s[2*W+x]; // pc: equal neighbours so far of old cells (0..W-1) and new cells (W..), only to cut dead branches early; the full test follows below
    function<void(int)> rec=[&](int c){ if(c<W){ for(int x=0;x<4;x++){ if(!first&&(s[3*W]>>x&1)) continue; if(first&&((c==0&&x!=c00)||(c==W-1&&x!=c0W))) continue; int sv[16]; copy(pc,pc+16,sv); v[c]=x; pc[W+c]=0; if(side&&c>0&&v[c-1]==x){ pc[W+c]++; pc[W+c-1]++; } if(!first) for(int o:up) if(c+o<W&&s[c+o]==x){ pc[W+c]++; pc[c+o]++; } bool dead=false; for(int y=0;y<=W+c&&!dead;y++) if(pc[y]>mx) dead=true; if(!dead) rec(c+1); copy(sv,sv+16,pc); } return; }
      if(first&&(v[0]!=c00||v[W-1]!=c0W)) return; int fin=first?0:s[3*W]; for(int x=0;x<W;x++) if(fin>>v[x]&1) return; vector<int> cn(2*W,0),par(2*W); iota(par.begin(),par.end(),0); function<int(int)> fd=[&](int a){ while(par[a]!=a) a=par[a]; return a; }; auto join=[&](int a,int b){ cn[a]++; cn[b]++; par[fd(a)]=fd(b); };
      if(!first){ for(int x=0;x<W;x++){ cn[x]=s[2*W+x]; for(int y=0;y<x;y++) if(s[W+x]==s[W+y]) par[fd(x)]=fd(y); } for(int x=0;x<W;x++) for(int o:up) if(x+o<W&&s[x+o]==v[x]) join(W+x,x+o); }
      if(side) for(int x=0;x+1<W;x++) if(v[x]==v[x+1]) join(W+x,W+x+1); for(int x=0;x<2*W;x++) if(cn[x]>mx) return;
      if(!first) for(int x=0;x<W;x++){ bool cont=false; for(int y=0;y<W;y++) if(fd(W+y)==fd(x)) cont=true; if(!cont){ // component ends here: it must be the whole colour
            for(int y=0;y<W;y++) if(s[y]==s[x]&&fd(y)!=fd(x)) return; for(int y=0;y<W;y++) if(v[y]==s[x]) return; fin|=1<<s[x]; } }
      K t(3*W+1); map<int,int> lab; for(int x=0;x<W;x++){ t[x]=v[x]; int r=fd(W+x); auto it=lab.emplace(r,(int)lab.size()).first; t[W+x]=it->second; t[2*W+x]=cn[W+x]; } t[3*W]=fin; emit(t,1); }; rec(0); };
  K z(3*W+1,0); vector<pair<K,i64>> st; step(z,true,[&](const K&t,i64 w){ st.push_back({t,w}); }); A=build<K,VecHash>(1,st,[&](const K&s,auto emit){ step(s,false,emit); },[&](const K&s)->i64{ if(s[0]!=cn0||s[W-1]!=cnW) return 0; for(int x=0;x<W;x++) for(int y=0;y<x;y++) if(s[x]==s[y]&&s[W+x]!=s[W+y]) return 0; int have=s[3*W]; for(int x=0;x<W;x++) have|=1<<s[x]; return have==15; }); return true; }
// T28 1/120 of the n X 3 arrays in 1..6 in which an element and its (horizontal and vertical) neighbours are all different: cells at distance 1 or 2 differ.
// The first row then has three different values; by symmetry 1/120 of the arrays have first row 0 1 2. state: last two rows.
static bool plusModel(const string&nm,Automaton&A){ if(nm.find("1/120 the number of n X 3 arrays of integers in 1..6 with no element or any of its neighbors having the same value")!=0) return false; vector<pair<int,i64>> st={{(0+6*1+36*2)+216*0+1000000,1}};
  A=build<int,hash<int>>(1,st,[&](int key,auto emit){ bool f=key>=1000000; if(f) key-=1000000; int c=key%216,p=key/216; int a[3]={c%6,c/6%6,c/36},b[3]={p%6,p/6%6,p/36}; for(int r=0;r<216;r++){ int x[3]={r%6,r/6%6,r/36}; bool ok=x[0]!=x[1]&&x[1]!=x[2]&&x[0]!=x[2]; for(int i=0;i<3&&ok;i++){ for(int j=max(0,i-1);j<=min(2,i+1);j++) if(x[i]==a[j]) ok=false; if(!f&&x[i]==b[i]) ok=false; } if(ok) emit(r+216*c,1); } },[&](int){return (i64)1;}); return true; }
// ------------------------------------------------------------------ BIG COLOURING PROBLEMS: one step = one cell, states up to symmetry
// a(n) = start*(F_0 F_1 ... F_{W-1})^(n-n0)*fin with one sparse matrix per column; same proof as tm.hpp (Cayley-Hamilton with d = number of states between two rows).
struct Fact{ long n0=1; int W=1; vector<vector<vector<pair<int,i64>>>> F; vector<i64> start,fin; size_t size()const{return start.size();} };
template<class T,class Mul> static void stepF(const Fact&A,vector<T>&x,Mul mul){ for(int c=A.W-1;c>=0;c--){ vector<T> y(A.F[c].size()); for(size_t i=0;i<y.size();i++) y[i]=mul(A.F[c][i],x); x.swap(y); } }
static Verdict proveF(const Fact&A,const vector<string>&c,long N,long maxSteps=1500){ Verdict V; size_t d=A.size(); V.states=d; int r=c.size(); long t0=max(0L,N-r-A.n0); if(!d){V.status="PROVED";V.how="no states: a(n)=0";return V;}
  long T=t0+(long)d; bool cut=false; if(T>maxSteps){T=max(t0+50,maxSteps);cut=true;}
  auto run=[&](u64 p,long upto,long&zeroAt,long&badAt){ vector<u64> f(d); for(size_t i=0;i<d;i++) f[i]=(u64)A.fin[i]%p; vector<u64> x=f; auto step=[&](){ stepF(A,x,[&](const vector<pair<int,i64>>&row,const vector<u64>&z){ u128 t=0; for(auto&e:row) t=(t+(u128)(u64)e.second*z[e.first])%p; return (u64)t; }); };
    for(int i=0;i<r;i++){ step(); u64 cm=strmod(c[i],p); if(cm) for(size_t j=0;j<d;j++) x[j]=(u64)(((u128)x[j]+(u128)(p-cm)*f[j])%p); }
    zeroAt=-1; badAt=-1; for(long t=0;t<=upto;t++){ bool z=true; for(size_t i=0;i<d&&z;i++) if(x[i]) z=false; if(z){zeroAt=t;return;} if(t>=t0){ u128 q=0; for(size_t i=0;i<d;i++) if(A.start[i]) q=(q+(u128)(u64)A.start[i]*x[i])%p; if(q){badAt=t;return;} } if(t<upto) step(); } };
  long z,b; run(primes(1)[0],T,z,b); if(b>=0){V.status="FALSE";V.failsAt=b+r+A.n0;V.how="defect is not 0";V.primesUsed=1;return V;} if(z<0&&cut){V.status="UNDECIDED";V.how="too many states for the Cayley-Hamilton test";return V;}
  long last=z>=0?max(z,t0):t0+(long)d-1; long double lg=0; { // |entries of X_t| <= (1+sum|c|)*max(fin)*rho^(r+last), rho = product of the largest row sums
    long double rho=1; for(auto&F:A.F){ long double m=1; for(auto&row:F){ long double q=0; for(auto&e:row) q+=e.second; m=max(m,q);} rho*=m; } long double sc=1,mf=1,ss=1; for(auto&k:c) sc+=strlog2(k)>-1e17L?exp2l(strlog2(k)):0; for(auto k:A.fin) mf=max(mf,(long double)k); for(auto k:A.start) ss+=k; lg=log2l(sc)+log2l(mf)+log2l(ss)+(r+last)*log2l(rho)+8; }
  int K=max(2,(int)ceill(lg/60.99L)+1); V.primesUsed=K; const vector<u64> P=primes(K); for(int k=1;k<K;k++){ long z2,b2; run(P[k],last,z2,b2); if(b2>=0){V.status="FALSE";V.failsAt=b2+r+A.n0;V.how="defect is not 0";return V;} if(z>=0&&(z2<0||z2>last)){V.status="UNDECIDED";V.how="vanishing modulo one prime only";return V;} }
  V.status="PROVED"; V.how=z>=0?("defect vector is 0 after "+to_string(z)+" steps"):("Cayley-Hamilton: "+to_string(d)+" zero defects in a row"); return V; }
static bool reportF(const Spec&s,const Fact&A,size_t raw,const string&family,ostream&os){ auto P=primes(2); int cnt=0,matched=0; long bad=-1; { vector<vector<u64>> t(2); for(int k=0;k<2;k++){ vector<u64> x(A.size()); for(size_t i=0;i<x.size();i++) x[i]=A.fin[i]; for(long n=A.n0;n<s.offset+(long)s.terms.size();n++){ u128 q=0; for(size_t i=0;i<x.size();i++) q=(q+(u128)(u64)A.start[i]*x[i])%P[k]; t[k].push_back((u64)q); u64 p=P[k]; stepF(A,x,[&](const vector<pair<int,i64>>&row,const vector<u64>&z){ u128 y=0; for(auto&e:row) y=(y+(u128)(u64)e.second*z[e.first])%p; return (u64)y; }); } }
    for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<A.n0) continue; cnt++; if(t[0][n-A.n0]==strmod(s.terms[i],P[0])&&t[1][n-A.n0]==strmod(s.terms[i],P[1])) matched++; else if(bad<0) bad=n; } }
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"states_raw\":"<<raw<<",\"states\":"<<A.size()<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<matched; if(bad>=0) os<<",\"first_mismatch\":"<<bad; if(matched!=cnt||cnt<4){ os<<",\"status\":\"MODEL_MISMATCH\"}\n"; return false; }
  bool all=true; os<<",\"claims\":["; for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; long r=c.c.size(); Verdict v; bool early=true; long failn=-1; for(long n=c.N;n<A.n0+r&&early;n++){ if(n-r<s.offset||n-s.offset>=(long)s.terms.size()){early=false;failn=n;break;} for(u64 p:P){ u64 x=strmod(s.terms[n-s.offset],p); for(long i=0;i<r;i++) x=(u64)(((u128)x+(u128)(p-strmod(c.c[i],p))*strmod(s.terms[n-1-i-s.offset],p))%p); if(x){early=false;failn=n;} } }
    if(!early){v.status="FALSE";v.how="early terms do not satisfy the claim";v.failsAt=failn;} else v=proveF(A,c.c,c.N); if(v.status=="PROVED"&&!c.vals.empty()) v.status="UNDECIDED";
    all&=v.status=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<v.status<<"\",\"how\":\""<<v.how<<"\",\"primes\":"<<v.primesUsed; if(v.failsAt>=0) os<<",\"fails_at\":"<<v.failsAt; os<<"}"; }
  os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}\n"; return all; }
// T1 with "1 appearing before ..." conditions, many colours. H = all permutations of the values that keep the pair relation. State = (window of cells that still have neighbours to come,
// set of values used so far) up to H. A new value v may be introduced iff it is the smallest in its orbit under the subgroup of H that fixes all used values pointwise; this picks exactly
// one array from every orbit, so the number of continuations is the number of orbits of continuations, which is the same for (window,set) and (g window,g set), g in H.
// We check that this rule and the conditions in the name allow the same values for every set of used values that can occur, hence both count the orbits (for any scan order).
static bool bigColouring(const string&nm,Fact&A,size_t&raw){ Shape sh=shape(nm); smatch m; static const regex rx("0\\.\\.(\\d+) arrays with no element x\\(i,j\\) adjacent to (itself or )?value (\\d+)-x\\(i,j\\) (.*?), top left element zero, and 1 appearing before"); if(!sh.good||!regex_search(nm,m,rx)) return false; Rule R; int q=R.q=stoi(m[1])+1; bool self=m[2].matched; int K=stoi(m[3]); R.W=sh.W; auto rel=[=](int v,int w){ return v+w!=K&&!(self&&v==w); }; R.upd=[=](int v,int,int w,int){return rel(v,w)?0:-1;}; setNb(R,dirsOf(m[4]),sh.transposed); auto bef=beforeOf(nm);
  vector<vector<int>> H; { vector<int> p(q); iota(p.begin(),p.end(),0); do{ bool g=true; for(int a=0;a<q&&g;a++) for(int b=0;b<q&&g;b++) if(rel(a,b)!=rel(p[a],p[b])) g=false; if(g) H.push_back(p); }while(next_permutation(p.begin(),p.end())); }
  vector<int> alw(1<<q),clo(1<<q); for(int S=0;S<(1<<q);S++){ int al=(1<<q)-1,cl=(1<<q)-1; for(auto&h:H){ bool fix=true; for(int v=0;v<q&&fix;v++) if(S>>v&1&&h[v]!=v) fix=false; if(!fix) continue; for(int v=0;v<q;v++){ if(h[v]<v) al&=~(1<<v); if(h[v]!=v) cl&=~(1<<v); } } alw[S]=al; clo[S]=cl; }
  { set<int> seen; vector<int> st={1}; while(!st.empty()){ int S=st.back(); st.pop_back(); if(!seen.insert(S).second) continue; int al=0; for(int v=0;v<q;v++){ bool ok=true; for(auto&b:bef) if(b.second==v&&!(S>>b.first&1)) ok=false; if(ok) al|=1<<v; } if(al!=alw[S]) return false; for(int v=0;v<q;v++) if(al>>v&1) st.push_back(S|1<<v); } }
  Grid G(R); int W=R.W,B=G.B; if(B*(W+1)+8>64) return false; u64 mk=(1ull<<B)-1; auto canon=[&](u64 k){ u64 best=~0ull; int S=k>>(B*(W+1)); for(auto&h:H){ u64 r=0; for(int j=0;j<=W;j++){ int c=(k>>(B*j))&mk; if(c) r|=(u64)(1+h[c-1])<<(B*j); } int t=0; for(int v=0;v<q;v++) if(S>>v&1) t|=1<<h[v]; r|=(u64)t<<(B*(W+1)); best=min(best,r); } return best; };
  Vec tmp; auto place=[&](u64 k,int c,bool first,auto emit){ int S=k>>(B*(W+1)); u64 w=k&((1ull<<(B*(W+1)))-1); for(int v=0;v<q;v++){ if(!(alw[S]>>v&1)||(first&&c==0&&v)) continue; tmp.clear(); G.place(c,first,G.unpack((u128)w),1,tmp,v); if(tmp.empty()) continue; u64 y=(u64)tmp[0].first; y|=(u64)clo[S|1<<v]<<(B*(W+1)); emit(canon(y),(i64)1); } };
  map<u64,i64> cur={{0,1}}; for(int c=0;c<W;c++){ map<u64,i64> nx; for(auto&e:cur) place(e.first,c,true,[&](u64 y,i64 w){ nx[y]+=e.second*w; }); cur.swap(nx); }
  vector<pair<u64,i64>> st; const u64 PH=1ull<<60; for(auto&e:cur) st.push_back({e.first,e.second}); // phase in the top 4 bits
  Automaton P=build<u64,hash<u64>>(1-sh.a,st,[&](u64 k,auto emit){ int c=k>>60; place(k&(PH-1),c,false,[&](u64 y,i64 w){ emit(y|((u64)((c+1)%W)<<60),w); }); },[&](u64 k)->i64{ return (k>>60)==0; },6000000); if(P.overflow) return false; raw=P.size(); P=reduced(P);
  size_t d=P.size(); vector<int> ph(d,-1),ix(d,-1),qu; for(size_t i=0;i<d;i++) if(P.start[i]){ ph[i]=0; qu.push_back(i);} for(size_t h=0;h<qu.size();h++) for(auto&e:P.M[qu[h]]) if(ph[e.first]<0){ ph[e.first]=(ph[qu[h]]+1)%W; qu.push_back(e.first); } vector<int> cn(W,0); for(size_t i=0;i<d;i++) ix[i]=cn[ph[i]]++;
  A.n0=P.n0; A.W=W; A.F.resize(W); for(int c=0;c<W;c++) A.F[c].resize(cn[c]); A.start.assign(cn[0],0); A.fin.assign(cn[0],0); for(size_t i=0;i<d;i++){ if(ph[i]==0){ A.start[ix[i]]=P.start[i]; A.fin[ix[i]]=P.fin[i]; } else if(P.fin[i]) throw 2; for(auto&e:P.M[i]){ if(ph[e.first]!=(ph[i]+1)%W) throw 3; A.F[ph[i]][ix[i]].push_back({ix[e.first],e.second}); } } return true; }
// Claims given by a polynomial whose first values lie beyond the published terms: compare these values exactly with the automaton (which must first reproduce all published terms, see report).
static void extraValues(Spec&s,const Automaton&A){ typedef unsigned __int128 U; long last=s.offset+(long)s.terms.size()-1; for(auto&c:s.claims){ vector<pair<long,string>> keep; for(auto&v:c.vals){ if(v.first<=last){ keep.push_back(v); continue; } size_t d=A.size(); vector<U> x(d),y(d); for(size_t i=0;i<d;i++) x[i]=(U)A.fin[i]; long double mx=0; for(long n=A.n0;n<v.first;n++){ for(size_t i=0;i<d;i++){ U t=0; for(auto&e:A.M[i]) t+=(U)e.second*x[e.first]; y[i]=t; mx=max(mx,(long double)t);} x.swap(y); } U t=0; for(size_t i=0;i<d;i++) t+=(U)A.start[i]*x[i]; U z=0; for(char ch:v.second) z=z*10+(ch-'0'); if(mx>1e30L||t!=z||v.second[0]=='-') keep.push_back(v); } c.vals=keep; } }
int main(int argc,char**argv){ string outfile=argc>3?argv[3]:""; return runAll(argc,argv,"no_xij_adjacent",[=](const Spec&s0,const string&name,Automaton&A)->bool{ Spec&s=const_cast<Spec&>(s0);
    if(s.id=="A180374") for(auto&c:s.claims) c.N=max(c.N,5L); // the entry says "Empirical (for n>=5)"; the parser lost this range
    { static const regex rb("0\\.\\.([5-9]) arrays with no element x\\(i,j\\) adjacent to "); smatch mb; Shape sh=shape(name); if(sh.good&&sh.W>=5&&name.find("1 appearing before")!=string::npos&&regex_search(name,mb,rb)){ Fact F; size_t raw=0; if(bigColouring(name,F,raw)){ ostringstream os; bool ok=reportF(s,F,raw,"no_xij_adjacent",os); int fd=open(outfile.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); string t=os.str(); if(write(fd,t.data(),t.size())<0) perror("write"); _exit(ok?0:1); } } }
    bool ok=gridModel(s,name,A)||cityModel(name,A)||lineModel(name,A)||sweepModel(name,A)||triangleModel(name,A)||triRangeModel(name,A)||minModel(name,A)||sumModel(name,A)||connModel(name,A)||plusModel(name,A); if(ok&&!A.overflow) extraValues(s,A); return ok; }); }
