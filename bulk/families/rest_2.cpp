// Slice rest_2: transfer-matrix models for many small templates. Arrays are scanned line by line: a line is a row (shape n X k) or a
// column (shape k X n). In the column case horizontal and vertical swap, diagonal (nw-se) and antidiagonal (ne-sw) stay what they are.
#include "../tm.hpp"
typedef vector<vector<char>> Rel;
struct Shape{ int k=0; bool tr=false; int a=1,b=0; };           // k cells per line, tr = lines are columns, number of lines = a*n+b
static bool shape(const string&s,Shape&S){ smatch m;
  if(regex_search(s,m,regex("\\((\\d*)n\\+(\\d+)\\) ?X ?\\((\\d+)\\+(\\d+)\\)"))){ S.a=m[1].length()?stoi(m[1]):1; S.b=stoi(m[2]); S.k=stoi(m[3])+stoi(m[4]); return true; }
  if(regex_search(s,m,regex("\\((\\d+)\\+(\\d+)\\) ?X ?\\(n\\+(\\d+)\\)"))){ S.tr=true; S.b=stoi(m[3]); S.k=stoi(m[1])+stoi(m[2]); return true; }
  if(regex_search(s,m,regex("\\bn ?X ?(\\d+)\\b"))){ S.k=stoi(m[1]); return true; }
  if(regex_search(s,m,regex("\\b(\\d+) ?X ?n\\b"))){ S.k=stoi(m[1]); S.tr=true; return true; } return false; }
static bool has(const string&s,const char*r){ return regex_search(s,regex(r)); }
static const int B=5; static inline int cell(u64 x,int j){ return x>>(B*j)&31; }
// all graph automorphisms of a small graph (backtracking)
static vector<vector<int>> automorphisms(const Rel&g){ int q=g.size(); vector<vector<int>> R; vector<int> p(q,-1); vector<char> used(q,0);
  function<void(int)> go=[&](int i){ if(i==q){R.push_back(p);return;} for(int v=0;v<q;v++) if(!used[v]){ bool ok=true; for(int j=0;j<i&&ok;j++) if(g[i][j]!=g[v][p[j]]) ok=false; if(!ok) continue; used[v]=1;p[i]=v;go(i+1);used[v]=0;p[i]=-1; } }; go(0); return R; }
// PAIR MODEL. All rules concern two neighbouring cells. State = the last line. in(x,y): x before y in the same line; st: old line -> new line, same
// position; dg: old position j-1 -> new position j; ad: old position j+1 -> new position j. If G (a group of value permutations that respects all
// relations) is given, a state is a line up to G: the number of ways to go on is the same for all lines of an orbit.
static Automaton pairModel(int k,int q,const Rel&in,const Rel&st,const Rel&dg,const Rel&ad,int first,long n0,const vector<vector<int>>&G,bool look=false){
  unordered_map<u64,u64,U128Hash> memo; auto canon=[&](u64 x){ if(G.empty()) return x; auto it=memo.find(x); if(it!=memo.end()) return it->second; u64 best=~0ull; for(auto&p:G){ u64 y=0; for(int j=k-1;j>=0;j--){ y=y<<B|p[cell(x,j)]; if(y>(best>>(B*j))) { y=~0ull; break; } } best=min(best,y); } memo.emplace(x,best); return best; };
  // look (used for column scans of the rolling arrays): a line without any possible next line is not made a state; the last line is counted by fin (= number of
  // possible next lines, dead ones included), so zero steps mean two lines. can[a][b]: some value fits next to a (same position) and b (old position j+1).
  Rel can(q,vector<char>(q,1)),cad(q,vector<char>(q,1)); if(look) for(int a=0;a<q;a++) for(int b=0;b<q;b++){ can[a][b]=0; cad[a][b]=0; for(int v=0;v<q;v++){ if(st[a][v]&&ad[b][v]) can[a][b]=1; if(dg[a][v]&&st[b][v]) cad[a][b]=1; } }
  vector<pair<u64,i64>> s; function<void(int,u64)> f0=[&](int j,u64 x){ if(j==k){ s.push_back({canon(x),1}); return; } for(int v=0;v<q;v++){ if(j==0&&first>=0&&v!=first) continue; if(j&&!in[cell(x,j-1)][v]) continue; if(j&&look&&!(can[cell(x,j-1)][v]&&cad[cell(x,j-1)][v])) continue; f0(j+1,x|(u64)v<<(B*j)); } }; f0(0,0);
  return build<u64,U128Hash>(look?n0+1:n0,s,[&](u64 o,auto emit){ function<void(int,u64)> f=[&](int j,u64 x){ if(j==k){ emit(canon(x),1); return; } for(int v=0;v<q;v++){ if(!st[cell(o,j)][v]) continue; if(j&&!in[cell(x,j-1)][v]) continue; if(j&&!dg[cell(o,j-1)][v]) continue; if(j+1<k&&!ad[cell(o,j+1)][v]) continue; if(j&&look&&!(can[cell(x,j-1)][v]&&cad[cell(x,j-1)][v])) continue; f(j+1,x|(u64)v<<(B*j)); } }; f(0,0); },
    [&](u64 o)->i64{ if(!look) return 1; vector<i64> c(q,0); for(int j=0;j<k;j++){ vector<i64> c2(q,0); for(int v=0;v<q;v++){ if(!st[cell(o,j)][v]||(j&&!dg[cell(o,j-1)][v])||(j+1<k&&!ad[cell(o,j+1)][v])) continue; if(!j) c2[v]=1; else for(int u=0;u<q;u++) if(in[u][v]) c2[v]+=c[u]; } c=c2; } i64 t=0; for(auto z:c) t+=z; return t; }); }
// FLAG MODEL. Every cell collects flags from the cells at given offsets (line offset, position offset) and must have the flags need(value) at the end.
// State = values of the last line and the flags each of its cells has collected so far (flags that are not needed are dropped).
static Automaton flagModel(int k,int q,const vector<pair<int,int>>&off,function<int(int,int)> bit,function<int(int)> need,int first,long n0){
  typedef u64 K; auto val=[&](K x,int j){return (int)(x>>(4*j)&3);}; auto flg=[&](K x,int j){return (int)(x>>(4*j+2)&3);};
  vector<vector<int>> L; { vector<int> v(k,0); while(true){ L.push_back(v); int j=0; while(j<k&&++v[j]==q) v[j++]=0; if(j==k) break; } }
  auto inner=[&](const vector<int>&v,int j){ int f=0; for(auto&o:off) if(o.first==0&&j+o.second>=0&&j+o.second<k) f|=bit(v[j],v[j+o.second]); return f; };
  auto pack=[&](const vector<int>&v,const vector<int>&f){ K x=0; for(int j=0;j<k;j++) x|=(K)(v[j]|(f[j]&need(v[j]))<<2)<<(4*j); return x; };
  vector<vector<int>> I; for(auto&v:L){ vector<int> f(k); for(int j=0;j<k;j++) f[j]=inner(v,j); I.push_back(f); }
  vector<pair<K,i64>> s; for(size_t i=0;i<L.size();i++) if(first<0||L[i][0]==first) s.push_back({pack(L[i],I[i]),1});
  return build<K,U128Hash>(n0,s,[&](K o,auto emit){ vector<int> f(k); for(size_t i=0;i<L.size();i++){ auto&v=L[i]; bool ok=true; for(int j=0;j<k&&ok;j++){ int g=flg(o,j),w=val(o,j); if((g&need(w))==need(w)) continue; for(auto&d:off) if(d.first==1&&j+d.second>=0&&j+d.second<k) g|=bit(w,v[j+d.second]); if((g&need(w))!=need(w)) ok=false; } if(!ok) continue;
      f=I[i]; for(int j=0;j<k;j++) for(auto&d:off) if(d.first==-1&&j+d.second>=0&&j+d.second<k) f[j]|=bit(v[j],val(o,j+d.second)); emit(pack(v,f),1); } },
    [&](K o)->i64{ for(int j=0;j<k;j++){ int w=val(o,j); if((flg(o,j)&need(w))!=need(w)) return 0; } return 1; }); }
// UNIMODAL MODEL (first nondecreasing, then nonincreasing). State = last line and for every cell and every direction that leaves the line one bit
// "this sequence has already gone down". A sequence at the largest value is treated as gone down (the same continuations); directions that leave the array are dropped.
static Automaton unimodalModel(int k,int q,bool in,bool st,bool dg,bool ad,long n0){
  auto val=[&](u64 x,int j){return (int)(x>>(B*j)&3);}; auto fl=[&](u64 x,int j,int d){return (int)(x>>(B*j+2+d)&1);};
  auto rec=[&](bool hasOld,u64 o,auto&&out){ function<void(int,u64,int,bool)> f=[&](int j,u64 x,int last,bool down){ if(j==k){ out(x); return; }
      for(int v=0;v<q;v++){ bool nd=down; if(in&&j){ if(v>last&&down) break; if(v<last) nd=true; } int F=0; bool ok=true; 
        auto dir=[&](int d,bool on,int jo,bool leaves){ if(!on) return; bool g=v==q-1; if(hasOld&&jo>=0&&jo<k){ int u=val(o,jo); bool od=fl(o,jo,d); if(v>u&&od){ok=false;return;} if(od||v<u) g=true; } if(leaves&&g) F|=1<<d; };
        dir(0,st,j,true); dir(1,dg,j-1,j+1<k); dir(2,ad,j+1,j>0); if(ok) f(j+1,x|(u64)(v|F<<2)<<(B*j),v,nd); } }; f(0,0,0,false); };
  vector<pair<u64,i64>> s; rec(false,0,[&](u64 x){s.push_back({x,1});});
  return build<u64,U128Hash>(n0,s,[&](u64 o,auto emit){ rec(true,o,[&](u64 x){emit(x,1);}); },[](u64)->i64{return 1;}); }
// A claim made from a closed formula is a recurrence plus r initial values; some of these lie beyond the published terms, where report() cannot look them up.
// They are compared here with the a(n) of the automaton, modulo so many primes that their product exceeds twice both numbers; the equal ones need no further check.
static void extraValues(const Spec&s,Automaton&A){ long last=s.offset+(long)s.terms.size()-1; bool any=false; for(auto&c:s.claims) for(auto&v:c.vals) if(v.first>last) any=true; if(!any||A.overflow) return; A=reduced(A); size_t d=A.size(); if(!d) return;
  long top=0; for(auto&c:s.claims) for(auto&v:c.vals) top=max(top,v.first); vector<long double> x(d),y(d),lg; for(size_t i=0;i<d;i++) x[i]=(long double)A.fin[i]; for(long t=0;t<=top-A.n0;t++){ long double a=0; for(size_t i=0;i<d;i++) a+=(long double)A.start[i]*x[i]; lg.push_back(log2l(max(a,1.0L))); for(size_t i=0;i<d;i++){ y[i]=0; for(auto&e:A.M[i]) y[i]+=(long double)e.second*x[e.first]; } x.swap(y); }
  long double mb=0; for(auto l:lg) mb=max(mb,l); for(auto&c:s.claims) for(auto&v:c.vals) mb=max(mb,strlog2(v.second)); int K=max(2,(int)ceill((mb+4)/60.99L)+1); vector<u64> P=primes(K); vector<vector<u64>> T; for(int k=0;k<K;k++) T.push_back(termsmod(A,top-A.n0+1,P[k]));
  for(auto&c:const_cast<Spec&>(s).claims){ vector<pair<long,string>> w; for(auto&v:c.vals){ bool ok=v.first>last&&v.first>=A.n0; if(ok) for(int k=0;k<K;k++) if(T[k][v.first-A.n0]!=strmod(v.second,P[k])) { ok=false; cerr<<s.id<<" formula value differs at n="<<v.first<<"\n"; break; } if(!ok) w.push_back(v); } c.vals=w; } }
static bool model(const Spec&s,const string&name,Automaton&A);
int main(int argc,char**argv){ return runAll(argc,argv,"rest_2",[](const Spec&s,const string&name,Automaton&A)->bool{ if(!model(s,name,A)) return false; extraValues(s,A); return true; }); }
static bool model(const Spec&s,const string&name,Automaton&A){
  // --- A242525, A242526: Hamiltonian cycles (up to rotation and reflection) of the graph on 1..n with an edge between i and j when |i-j| <= w. Vertices are added in
  // increasing order. State after vertex n: for each of the last w vertices the degree still missing (0..2) and, for the ends of the open paths, the partner. A cycle
  // may only be closed by the last vertex, which is counted by fin; zero steps mean vertices 1 and 2 in the state and vertex 3 in fin, so n0 = 3 (for n < 3 there is no cycle in the graph; a(1)=a(2)=1 is a convention).
  { smatch h; if(regex_search(name,h,regex("^Number of cyclic arrangements of S=\\{1,2,\\.\\.\\.,n\\} such that the difference between any two neighbors is at most (\\d)"))){ int w=stoi(h[1]); if(w>5) return false;
    // key: slots 0..w-1 (slot 0 = oldest), each: 0 = finished (or not existing), 1 = untouched vertex (both edges missing), 2+p = end of a path whose other end is in slot p (p may not be the slot itself)
    typedef array<int,6> St; auto pk=[&](const St&a){ u64 x=0; for(int i=0;i<w;i++) x|=(u64)a[i]<<(4*i); return x; }; auto un=[&](u64 x){ St a{}; for(int i=0;i<w;i++) a[i]=x>>(4*i)&15; return a; };
    // all ways to connect the new vertex (slot w) to at most two earlier slots; close = allow the edge that closes the only path
    auto ways=[&](u64 key,auto&&f){ St a=un(key); a[w]=1; auto join=[&](St b,int i,int j,bool&closed)->St{ closed=false; int pi=b[i],pj=b[j]; if(pi>=2&&pj>=2&&pi-2==j){ closed=true; b[i]=b[j]=0; return b; } int ei=pi==1?i:pi-2,ej=pj==1?j:pj-2; if(pi>=2) b[i]=0; if(pj>=2) b[j]=0; b[ei]=2+ej; b[ej]=2+ei; return b; };
      f(a,false); for(int i=0;i<w;i++) if(a[i]){ bool c; St b=join(a,i,w,c); f(b,c); if(c) continue; for(int j=i+1;j<w;j++) if(b[j]&&a[j]){ bool c2; St d=join(b,j,w,c2); f(d,c2); } } };
    vector<pair<u64,i64>> st; { St a{}; a[w-1]=1; st.push_back({pk(a),1}); }
    auto next=[&](u64 key,auto&&emit){ ways(key,[&](const St&b,bool closed){ if(closed||b[0]) return; St d{}; for(int i=0;i<w;i++){ int v=b[i+1]; d[i]=v>=2?v-1:v; if(v>=2&&v-2==0) return; } emit(pk(d),1); }); };
    vector<pair<u64,i64>> st3; next(st[0].first,[&](u64 x,i64 c){ st3.push_back({x,c}); }); A=build<u64,U128Hash>(3,st3,next,
      [&](u64 key)->i64{ i64 t=0; ways(key,[&](const St&b,bool closed){ if(!closed) return; for(int i=0;i<=w;i++) if(b[i]) return; t++; }); return t; }); return true; } }
  // --- A220783: number of n X 2 arrays C such that some n X 2 array over 0..3 has C(i,j) = number of horizontal and vertical neighbours of (i,j) with an equal entry.
  // Subset construction: state = set of possible (last row, missing count of its two cells) given the rows of C fixed so far; a row of C is one letter.
  if(has(name,"^Agreement numbers: number of n X 2 arrays of the count of horizontal and vertical neighbors equal to the corresponding element in a random 0\\.\\.3 n X 2 array")){
    // element of the set: values a,b in 0..3 and the numbers ra,rb in 0..1 of equal neighbours the two cells still need below. Colours are only compared, but no symmetry is used.
    typedef u64 K; auto id=[](int a,int b,int ra,int rb){return a|b<<2|ra<<4|rb<<5;}; vector<pair<K,i64>> st; map<K,i64> s0;
    for(int c0=0;c0<4;c0++) for(int c1=0;c1<4;c1++){ K set=0; for(int a=0;a<4;a++) for(int b=0;b<4;b++){ int ra=c0-(a==b),rb=c1-(a==b); if(ra<0||rb<0||ra>1||rb>1) continue; set|=1ull<<id(a,b,ra,rb); } if(set) s0[set]++; } for(auto&x:s0) st.push_back(x);
    A=build<K,U128Hash>(1,st,[&](K S0,auto emit){ for(int c0=0;c0<4;c0++) for(int c1=0;c1<4;c1++){ K set=0; for(int e=0;e<64;e++) if(S0>>e&1){ int a=e&3,b=e>>2&3,qa=e>>4&1,qb=e>>5&1; for(int x=0;x<4;x++) if((x==a)==qa) for(int y=0;y<4;y++) if((y==b)==qb){ int ra=c0-(x==y)-(x==a),rb=c1-(x==y)-(y==b); if(ra<0||rb<0||ra>1||rb>1) continue; set|=1ull<<id(x,y,ra,rb); } } if(set) emit(set,1); } },
      [&](K S0)->i64{ for(int e=0;e<16;e++) if(S0>>e&1) return 1; return 0; }); return true; }
  // --- Moebius ladder: vertices (i,j), i mod n, j in {0,1}; rungs (i,0)-(i,1), rails (i,j)-(i+1,j), and between position n-1 and position 0 the rails cross.
  // Sets S given by columns s_i in 0..3. Irredundant: every v in S has a private neighbour (a vertex dominated by v only, v itself allowed). Minimal dominating = dominating and
  // irredundant. Whether the condition holds at the vertices of column i depends on columns i-2..i+2 only. State: first four columns and last four columns; the cyclic
  // conditions (with the crossing) are checked at the end. Zero steps: n = 5, so that all five columns of a window are different.
  if(has(name,"^Number of (minimal dominating|irredundant) sets in the n-Moebius ladder")){ bool dom=has(name,"minimal dominating"); auto sw=[](int c){return (c&1)<<1|c>>1;};
    auto good=[&](const int*c){ // window c[0..4], conditions at column 2 (all columns in the same frame)
      auto cnt=[&](int i,int j){ return (c[i]>>j&1)+(c[i]>>(1-j)&1)+(c[i-1]>>j&1)+(c[i+1]>>j&1); }; for(int j=0;j<2;j++){ if(dom&&cnt(2,j)==0) return false; if(c[2]>>j&1){ if(!(cnt(2,j)==1||cnt(2,1-j)==1||cnt(1,j)==1||cnt(3,j)==1)) return false; } } return true; };
    vector<pair<u64,i64>> st; for(int x=0;x<1024;x++){ int c[5]; for(int i=0;i<5;i++) c[i]=x>>(2*i)&3; if(!good(c)) continue; st.push_back({(u64)(c[0]|c[1]<<2|c[2]<<4|c[3]<<6)|(u64)(c[1]|c[2]<<2|c[3]<<4|c[4]<<6)<<8,1}); }
    A=build<u64,U128Hash>(5,st,[&](u64 o,auto emit){ int c[5]; for(int i=0;i<4;i++) c[i]=o>>(8+2*i)&3; for(int v=0;v<4;v++){ c[4]=v; if(good(c)) emit((o&255)|(u64)(c[1]|c[2]<<2|c[3]<<4|c[4]<<6)<<8,1); } },
      [&](u64 o)->i64{ int c[8]; for(int i=0;i<4;i++){ c[i]=o>>(8+2*i)&3; c[4+i]=sw(o>>(2*i)&3); } for(int i=0;i<4;i++) if(!good(c+i)) return 0; return 1; }); return true; }
  Shape S; smatch m; if(!shape(name,S)) return false; int k=S.k; long n0=1-S.b; bool tr=S.tr; int q=2; if(regex_search(name,m,regex("0\\.\\.(\\d+) arrays"))) q=stoi(m[1])+1;
  auto full=[&](int q){ return Rel(q,vector<char>(q,1)); }; bool H=has(name,"horizontal"),V=has(name,"vertical"),D=has(name,"[ ,]diagonal|nw-se"),AD=has(name,"antidiagonal"); if(tr) swap(H,V);
  // --- Rolling cube / icosahedron: neighbours in the named directions carry adjacent labels of the polyhedron graph; first element 0. State: the last line up to
  // automorphisms of the graph (they act transitively and preserve the rule).
  if(has(name,"^Rolling")){ Rel g(q,vector<char>(q,0)); auto e=[&](int a,initializer_list<int> l){ for(int b:l){ g[a][b]=1; g[b][a]=1; } };
    if(has(name,"faces of a cube")){ // faces a, b are neighbours iff they are not in the same pair of opposite faces {a,5-a}: count arrays of pairs (3 values, neighbours different); every cell but the first has 2 choices inside its pair
      if(q!=6) return false; Rel t=full(3); for(int a=0;a<3;a++) t[a][a]=0; Rel f=full(3); A=pairModel(k,3,H?t:f,V?t:f,D?t:f,AD?t:f,0,n0,automorphisms(t),tr); for(auto&x:A.start) x<<=k-1; for(auto&r:A.M) for(auto&e:r) e.second<<=k; if(tr) for(auto&x:A.fin) x<<=k; return true; }
    else if(has(name,"vertices of a cube")){ if(q!=8) return false; for(int a=0;a<8;a++) for(int i=0;i<3;i++) g[a][a^1<<i]=1; }
    else { bool face=has(name,"faces of an icosahedron"); if(q!=(face?20:12)) return false; // icosahedron: vertices 0 top, 1..5 upper ring, 6..10 lower ring, 11 bottom
      Rel h(12,vector<char>(12,0)); auto z=[&](int a,int b){h[a][b]=h[b][a]=1;}; for(int i=0;i<5;i++){ z(0,1+i); z(11,6+i); z(1+i,1+(i+1)%5); z(6+i,6+(i+1)%5); z(1+i,6+i); z(1+i,6+(i+1)%5); }
      if(!face) g=h; else { vector<array<int,3>> F; for(int a=0;a<12;a++) for(int b=a+1;b<12;b++) for(int c=b+1;c<12;c++) if(h[a][b]&&h[a][c]&&h[b][c]) F.push_back({a,b,c}); if(F.size()!=20) return false; for(int i=0;i<20;i++) for(int j=0;j<20;j++) if(i!=j){ int c=0; for(int x:F[i]) for(int y:F[j]) c+=x==y; g[i][j]=c==2; } } }
    Rel f=full(q); A=pairModel(k,q,H?g:f,V?g:f,D?g:f,AD?g:f,0,n0,automorphisms(g),tr); return true; }
  // --- no two ones adjacent in the named directions, perhaps top left element 1. State: the last line.
  if(has(name,"binary arrays with .*no two (ones|1's) adjacent")){ Rel g=full(2); g[1][1]=0; Rel f=full(2); int first=has(name,"top left (value|element equal to) 1")?1:-1; if(first<0&&!has(name,"binary arrays with no two")) return false; A=pairModel(k,2,H?g:f,V?g:f,D?g:f,AD?g:f,first,n0,{}); return true; }
  // --- A229397..: differences: horizontal x(i,j+1)-x(i,j) mod 3 <> 1, vertical x(i+1,j)-x(i,j) mod 3 <> -1, antidiagonal differences <> 0. State: the last row.
  if(has(name,"top left element 0, horizontal differences mod 3 never 1, vertical differences mod 3 never -1, and antidiagonal differences never 0")&&!tr){ Rel h=full(3),v=full(3),d=full(3); for(int a=0;a<3;a++){ h[a][(a+1)%3]=0; v[a][(a+2)%3]=0; d[a][a]=0; } A=pairModel(k,3,h,v,full(3),d,0,n0,{}); return true; }
  // --- every 0 has a neighbour 1 in the named directions. Flag: "has seen a 1".
  if(has(name,"binary arrays with every 0 a .* neighbor to some 1")){ vector<pair<int,int>> off; if(H){off.push_back({0,1});off.push_back({0,-1});} if(V){off.push_back({1,0});off.push_back({-1,0});} if(D){off.push_back({1,1});off.push_back({-1,-1});} if(AD){off.push_back({1,-1});off.push_back({-1,1});}
    A=flagModel(k,2,off,[](int,int w){return w;},[](int v){return v?0:1;},-1,n0); return true; }
  // --- every element plus 1 mod q equal to some element at the listed offsets / both equal and not equal to some elements at the listed offsets, upper left element 0.
  if(has(name,"at offset .*with upper left element zero")){ vector<pair<int,int>> off; static const regex r("\\((-?\\d),(-?\\d)\\)"); for(sregex_iterator i(name.begin(),name.end(),r),e;i!=e;++i){ int a=stoi((*i)[1]),b=stoi((*i)[2]); if(abs(a)>1||abs(b)>1) return false; if(tr) swap(a,b); off.push_back({a,b}); }
    if(regex_search(name,m,regex("every element plus 1 mod (\\d+) equal to some element at offset"))){ int M=stoi(m[1]); if(M!=q||q>4) return false; A=flagModel(k,q,off,[M](int v,int w){return (v+1)%M==w;},[](int){return 1;},0,n0); return true; }
    if(has(name,"every element both equal and not equal to some elements at offset")&&q==2){ A=flagModel(k,q,off,[](int v,int w){return v==w?1:2;},[](int){return 3;},0,n0); return true; } return false; }
  // --- unimodal rows / columns / diagonals / antidiagonals
  if(has(name,"arrays with (rows|columns|diagonals|antidiagonals|,| |and)+ unimodal\\.?$")){ if(q>4) return false; bool R=has(name,"rows"),C=has(name,"columns"),DD=has(name,"[ ,]diagonals"),AA=has(name,"antidiagonals"); if(tr) swap(R,C); A=unimodalModel(k,q,R,C,DD,AA,n0); return true; }
  // --- nX2, row sums unimodal; the column sums are a sequence of length 2, which is always unimodal and inverted unimodal. State: last row sum, "gone down".
  if(has(name,"row sums unimodal and column sums inverted unimodal|row sums and column sums unimodal")&&k==2&&!tr){ vector<i64> c(2*q-1,0); for(int a=0;a<q;a++) for(int b=0;b<q;b++) c[a+b]++; vector<pair<int,i64>> st; for(int x=0;x<2*q-1;x++) st.push_back({2*x,c[x]}); A=build<int,hash<int>>(n0,st,[&](int o,auto emit){ for(int x=0;x<2*q-1;x++){ if(x>o/2&&(o&1)) break; emit(2*x+((o&1)||x<o/2),c[x]); } },[](int)->i64{return 1;}); return true; }
  // --- 2X2 edge jumps: in every 2X2 block, going round clockwise all four steps are <= +1, or going round counterclockwise all four steps are <= +1
  // ("or both": at least one of the two, "but not both": exactly one). State: the last row.
  if(regex_search(name,m,regex("2 ?X ?2 edge jumps all no more than \\+(\\d) in one of the clockwise or counterclockwise directions (or both|but not both)"))&&!tr){ int J=stoi(m[1]); bool both=m[2]=="or both"; auto ok=[&](int a,int b,int c,int d){ bool cw=b-a<=J&&c-b<=J&&d-c<=J&&a-d<=J,cc=a-b<=J&&b-c<=J&&c-d<=J&&d-a<=J; return both?(cw||cc):(cw!=cc); };
    vector<pair<u64,i64>> st; u64 T=1; for(int j=0;j<k;j++) T*=q; for(u64 r=0;r<T;r++){ u64 x=0,t=r; for(int j=0;j<k;j++){ x|=(t%q)<<(B*j); t/=q; } st.push_back({x,1}); }
    A=build<u64,U128Hash>(n0,st,[&](u64 o,auto emit){ function<void(int,u64)> f=[&](int j,u64 x){ if(j==k){emit(x,1);return;} for(int v=0;v<q;v++) if(!j||ok(cell(o,j-1),cell(o,j),v,cell(x,j-1))) f(j+1,x|(u64)v<<(B*j)); }; f(0,0); },[](u64)->i64{return 1;}); return true; }
  // --- exactly one pair of horizontally or vertically adjacent ones in the whole array. State: last row, number of pairs so far (0 or 1).
  if(has(name,"binary arrays with some 1 horizontally or vertically adjacent to some other 1 exactly once")&&!tr){ int R=1<<k; vector<pair<int,i64>> st; for(int r=0;r<R;r++){ int c=__builtin_popcount(r&r>>1); if(c<2) st.push_back({r*2+c,1}); } A=build<int,hash<int>>(n0,st,[&](int o,auto emit){ for(int r=0;r<R;r++){ int c=(o&1)+__builtin_popcount(r&r>>1)+__builtin_popcount(r&o>>1); if(c<2) emit(r*2+c,1); } },[](int o)->i64{return o&1;}); return true; }
  // --- A238991..: x(i,j) <> 2 + sum of the elements to its left, <> 2 + sum of the elements above it, mod 4 (empty sums are 0). State: column sums mod 4.
  if(has(name,"no element equal to two plus the sum of elements to its left or two plus the sum of the sum of elements above it, modulo 4")&&!tr&&q==4){ vector<pair<u64,i64>> st{{0,1}}; A=build<u64,U128Hash>(n0-1,st,[&](u64 o,auto emit){ function<void(int,u64,int)> f=[&](int j,u64 x,int l){ if(j==k){emit(x,1);return;} int c=cell(o,j); for(int v=0;v<4;v++) if(v!=(2+l)%4&&v!=(2+c)%4) f(j+1,x|(u64)((c+v)%4)<<(B*j),(l+v)%4); }; f(0,0,0); },[](u64)->i64{return 1;}); return true; }
  // --- rows / columns read as binary numbers, top and left most significant, with conditions on the residues. Lines are read in the direction of decreasing
  // significance, so residue -> 2*residue + bit. State: the residue of each of the k perpendicular numbers.
  if(has(name,"read as a binary number with top and left being the most significant bits")){ int dr,dc; int rr=0,rc=0; bool nr=false,nc=false; // number = rr mod dr (nr: not), columns likewise
    if(regex_search(name,m,regex("each row and column divisible by (\\d+)"))) dr=dc=stoi(m[1]);
    else if(regex_search(name,m,regex("each row and column not divisible by (\\d+)"))){ dr=dc=stoi(m[1]); nr=nc=true; }
    else if(regex_search(name,m,regex("each row divisible by (\\d+) and column not divisible by (\\d+)"))){ dr=stoi(m[1]); dc=stoi(m[2]); nc=true; }
    else if(regex_search(name,m,regex("each row divisible by (\\d+) and each column divisible by (\\d+)"))){ dr=stoi(m[1]); dc=stoi(m[2]); }
    else if(regex_search(name,m,regex("each row and column modulo (\\d+) equal to (\\d+)"))){ dr=dc=stoi(m[1]); rr=rc=stoi(m[2]); } else return false;
    if(tr){ swap(dr,dc); swap(rr,rc); swap(nr,nc); } vector<vector<int>> L; for(int r=0;r<1<<k;r++) if((r%dr==rr)!=nr){ vector<int> b(k); for(int j=0;j<k;j++) b[j]=r>>(k-1-j)&1; L.push_back(b); }
    // Positions with the same weight 2^(k-1-j) mod dr can be exchanged without changing the condition on the line, and all perpendicular numbers obey the same
    // condition; so the residues are sorted inside every class of positions of equal weight.
    vector<vector<int>> cls; { map<int,vector<int>> mm; for(int j=0;j<k;j++){ int w=1%dr; for(int i=0;i<k-1-j;i++) w=w*2%dr; mm[w].push_back(j); } for(auto&x:mm) cls.push_back(x.second); }
    auto canon=[&](u64 x){ u64 y=0; for(auto&c:cls){ int t[16],n=0; for(int j:c) t[n++]=cell(x,j); sort(t,t+n); for(int i=0;i<n;i++) y|=(u64)t[i]<<(B*c[i]); } return y; };
    auto step=[&](u64 o,const vector<int>&b){ u64 x=0; for(int j=0;j<k;j++) x|=(u64)((2*cell(o,j)+b[j])%dc)<<(B*j); return canon(x); };
    // lines = a*n+b: zero steps belong to the largest n <= 0 with a*n+b >= 0
    long z=-(S.b/S.a); int pre=S.b+S.a*z; map<u64,i64> cur{{0,1}}; for(int i=0;i<pre;i++){ map<u64,i64> nx; for(auto&c:cur) for(auto&b:L) nx[step(c.first,b)]+=c.second; cur.swap(nx); }
    vector<pair<u64,i64>> st(cur.begin(),cur.end()); A=build<u64,U128Hash>(z,st,[&](u64 o,auto emit){ function<void(int,u64)> f=[&](int i,u64 x){ if(i==S.a){emit(x,1);return;} for(auto&b:L) f(i+1,step(x,b)); }; f(0,o); },[&](u64 o)->i64{ for(int j=0;j<k;j++) if((cell(o,j)==rc)==nc) return 0; return 1; }); return true; }
  // --- absolute differences of each element with its horizontal and antidiagonal (or vertical) neighbours are pairwise different. State: for every cell of the last
  // line that still has a neighbour in the next line, its value and the set of differences it has used; a cell without such a neighbour is dropped.
  if(has(name,"the absolute differences of each element with its with horizontal and (antidiagonal|vertical) neighbors unique")&&q<=5){ bool a=AD; bool in=H,st=V; // after the swap for column shape
    auto rec=[&](bool hasOld,u64 o,auto&&out){ function<void(int,array<int,8>,array<int,8>)> f=[&](int j,array<int,8> v,array<int,8> u){ if(j==k){ u64 x=0; for(int i=0;i<k;i++) if(st||(a&&i>0)) x|=(u64)(1+v[i]+8*u[i])<<(8*i); out(x); return; }
        for(int w=0;w<q;w++){ auto v2=v,u2=u; int use=0; bool ok=true; auto ad=[&](int d){ if(use>>d&1) ok=false; use|=1<<d; }; if(in&&j){ int d=abs(w-v[j-1]); if(u2[j-1]>>d&1) continue; u2[j-1]|=1<<d; ad(d); }
          if(hasOld) for(int jo:{st?j:-1,a?j+1:-1}) if(jo>=0&&jo<k){ int c=(o>>(8*jo)&255)-1; int d=abs(w-(c&7)); if(c>>(3+d)&1){ok=false;break;} ad(d); } if(!ok) continue; v2[j]=w; u2[j]=use; f(j+1,v2,u2); } }; f(0,{},{}); };
    if(k==1) a=false; if(st&&a) return false; vector<pair<u64,i64>> s0; rec(false,0,[&](u64 x){s0.push_back({x,1});}); A=build<u64,U128Hash>(n0,s0,[&](u64 o,auto emit){ rec(true,o,[&](u64 x){emit(x,1);}); },[](u64)->i64{return 1;}); return true; }
  return false; }
