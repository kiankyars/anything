// Slice new_values_1: arrays counted up to renaming of the values ("new values 0..q-1 introduced in row major order").
//
// COMMON IDEA.  "New values introduced in row major order" picks exactly one array from every class of arrays that differ only by a
// renaming of the values.  So the count is the number of SET PARTITIONS of the cells into at most q blocks (block = cells with equal value)
// that satisfy the rule; every rule in this slice speaks only about equality of values.  That number does not depend on the order in which
// the cells are looked at, therefore the array may be scanned along its growing side (k X n arrays are scanned column by column).
//
// STATE between two scan rows = (partition induced on the last L cells that a later cell can still be compared with, small counters of those
// cells whose rule is not yet decided, number m of blocks used so far, number of "mistakes" so far; for arrays circular in the growing
// direction also the blocks of the first scan row).  A new cell joins one of the d blocks visible in the window (weight 1 each), or one of the
// m-d used blocks that are not visible (weight m-d, they all behave alike), or starts a new block (weight 1, only if m<q).
#include "../tm.hpp"
typedef pair<int,int> Off;
static Automaton shifted(Automaton A,long to){ while(A.n0<to){ vector<i64> s(A.size(),0); for(size_t i=0;i<A.size();i++) if(A.start[i]) for(auto&e:A.M[i]) s[e.first]+=A.start[i]*e.second; A.start.swap(s); A.n0++; } return A; }
struct Grid {
  int W=1,q=1,rowsPerStep=1; bool circW=false,circN=false;
  int stat=0; vector<Off> D; unsigned allowed=0;   // stat 1: number of EQUAL neighbours at offsets D must be in the bit set allowed; stat 2: number of UNEQUAL ones
  vector<Off> P;                                    // cells at these offsets must differ
  vector<Off> E; int mistakes=0;                    // pairs at these offsets that are equal are "mistakes"; exactly this many in total
  vector<Off> T;                                    // no three equal in a row in these directions
  bool straight=false;                              // no cell has both a horizontal and a vertical equal neighbour
  bool pairRule=false;                              // W=1 only: never x(i)=x(i-2) and x(i+1)=x(i-1) together, i.e. pair (i,i+1) is not equal to the pair (i-2,i-1) just before it
  void transpose(){ for(auto*v:{&D,&P,&E,&T}) for(auto&o:*v) swap(o.first,o.second); }
  static Off back(Off o){ if(o.first<0||(o.first==0&&o.second<0)) return {-o.first,-o.second}; return o; }
  // x in column c; neighbour at offset -o (o already normalised to point backwards): distance in scan order, or 0 if outside the array
  vector<int> dist(int c,Off o){ vector<int> r; int cc=c-o.second; if(circW){ if(o.first==0){ if(cc>=0) r.push_back(o.second); int d=c+o.second; if(d>=W&&d-W<c&&c-(d-W)!=o.second) r.push_back(c-(d-W)); } else { cc=((cc%W)+W)%W; r.push_back(o.first*W+c-cc);} }
    else if(cc>=0&&cc<W) r.push_back(o.first*W+o.second); return r; }
  Automaton make(long n0,size_t maxStates){
    for(auto&o:P)o=back(o); for(auto&o:E)o=back(o); for(auto&o:T)o=back(o); if(straight){ T.clear(); T.push_back({0,1}); T.push_back({1,0}); }
    vector<vector<int>> pB(W),eB(W),laterOf(W); vector<vector<vector<int>>> tB(W); vector<vector<int>> dEarl(W); // laterOf[c]: distances of earlier cells y that count x
    set<int> dummy; int L=0; for(int c=0;c<W;c++){ for(auto&o:P) for(int d:dist(c,o)) pB[c].push_back(d); for(auto&o:E) for(int d:dist(c,o)) eB[c].push_back(d); for(auto&o:T) tB[c].push_back(dist(c,o));
      for(auto&o:D){ int cc=c+o.second; if(cc<0||cc>=W) {} else { int diff=o.first*W+o.second; if(diff<0) dEarl[c].push_back(-diff); } int cy=c-o.second; if(cy>=0&&cy<W){ int diff=o.first*W+o.second; if(diff>0) laterOf[c].push_back(diff); } } }
    auto all=[&](int c){ vector<int> v=pB[c]; v.insert(v.end(),eB[c].begin(),eB[c].end()); for(auto&t:tB[c]) v.insert(v.end(),t.begin(),t.end()); v.insert(v.end(),dEarl[c].begin(),dEarl[c].end()); v.insert(v.end(),laterOf[c].begin(),laterOf[c].end()); return v; };
    for(int c=0;c<W;c++) for(int d:all(c)) L=max(L,d); if(circN) L=max(L,W); if(pairRule) L=2;
    // tables for "next cell to be placed has column cn", window entry i = the cell i steps back (1..L)
    vector<vector<char>> need(W,vector<char>(L+1,0)),rem(W,vector<char>(L+1,0)),needT(W,vector<char>(L+1,0));
    for(int cn=0;cn<W;cn++) for(int i=1;i<=L;i++) for(int x=0;x+i<=L;x++){ int cx=(cn+x)%W,d=x+i; for(int e:all(cx)) if(e==d) need[cn][i]=1; for(int e:laterOf[cx]) if(e==d) rem[cn][i]++; for(size_t t=0;t<T.size();t++) for(int e:tB[cx][t]) if(e==d) needT[cn][i]|=1<<t; }
    if(pairRule) need[0][1]=need[0][2]=1;
    if(circN) for(int i=1;i<=W;i++) need[0][i]=1; // the last row is compared with the first one at the end
    const char NO=127; int F=circN?W:0,S=2*L+F+2; string z(S,0); for(int i=0;i<L;i++) z[i]=NO; for(int i=0;i<F;i++) z[2*L+i]=NO;
    auto okTail=[&](int c,int r){ for(int j=0;j<=r;j++) if(allowed>>(c+j)&1) return true; return false; };
    auto norm=[&](int c,int r){ for(int e=0;e<c;e++){ bool same=true; for(int j=0;j<=r&&same;j++) same=((allowed>>(c+j))&1)==((allowed>>(e+j))&1); if(same) return e; } return c; };
    auto place=[&](const string&s,int c,bool firstRow,auto emit){ int m=s[S-2],mist=s[S-1]; int d=0; for(int i=0;i<L;i++) if(s[i]!=NO) d=max(d,s[i]+1); for(int i=0;i<F;i++) if(s[2*L+i]!=NO) d=max(d,s[2*L+i]+1);
      for(int v=0;v<=d+1;v++){ i64 w=1; int mm=m,lab=v; if(v==d){ w=m-d; if(w<=0) continue; } if(v==d+1){ if(m>=q) continue; mm=m+1; lab=d; }
        auto L_=[&](int b)->int{ return s[b-1]; }; bool ok=true; for(int b:pB[c]) if(L_(b)==lab){ok=false;break;} if(!ok) continue;
        int mi=mist; for(int b:eB[c]) if(L_(b)==lab) mi++; if(mi>mistakes) continue;
        string t=s; int auxx=0; // t still unshifted: aux of cell at distance b is t[L+b-1]
        if(straight){ bool h=false,ve=false; for(int b:tB[c][0]) if(L_(b)==lab) h=true; for(int b:tB[c][1]) if(L_(b)==lab) ve=true; if(h&&ve) continue; if(h){ int b=tB[c][0][0]; if(t[L+b-1]&2) continue; t[L+b-1]|=1; auxx|=1; } if(ve){ int b=tB[c][1][0]; if(t[L+b-1]&1) continue; t[L+b-1]|=2; auxx|=2; } }
        else if(!T.empty()){ for(size_t a=0;a<T.size()&&ok;a++) for(int b:tB[c][a]) if(L_(b)==lab){ if(t[L+b-1]>>a&1) ok=false; auxx|=1<<a; } if(!ok) continue; }
        if(stat){ for(int b:dEarl[c]) if(L_(b)!=NO) auxx+=(L_(b)==lab)==(stat==1); for(int b:laterOf[c]) if(L_(b)!=NO) t[L+b-1]+=(L_(b)==lab)==(stat==1); }
        if(stat&&L&&t[L-1]!=NO&&rem[c][L]&&!(allowed>>t[2*L-1]&1)) continue; // the oldest window cell has just got its last neighbour: decide it now
        if(pairRule){ bool e=L_(2)==lab; if(e&&t[L]) continue; auxx=e; }
        // shift the window
        string u=z; u[0]=lab; u[L]=auxx; for(int i=1;i<L;i++){ u[i]=t[i-1]; u[L+i]=t[L+i-1]; } if(L==0) { u=z; } for(int i=0;i<F;i++) u[2*L+i]=t[2*L+i]; if(F&&firstRow) u[2*L+c]=lab; u[S-2]=mm; u[S-1]=mi;
        int cn=(c+1)%W;
        for(int i=1;i<=L&&ok;i++){ if(u[i-1]==NO){ u[L+i-1]=0; continue; }
          if(stat){ int r=rem[cn][i]; int cc=u[L+i-1]; if(!okTail(cc,r)){ ok=false; break; } u[L+i-1]=r==0?0:norm(cc,r); }
          else if(straight){ // H flag matters while the cell below is open, V flag while the right one is open
            int f=0; if(needT[cn][i]&2) f|=u[L+i-1]&1; if(needT[cn][i]&1) f|=u[L+i-1]&2; u[L+i-1]=f; }
          else if(pairRule){ if(i>1) u[L+i-1]=0; } else u[L+i-1]&=needT[cn][i];
          if(!need[cn][i]) { u[i-1]=NO; if(!(stat&&rem[cn][i])) u[L+i-1]=0; } }
        if(!ok) continue;
        signed char mp[128]; memset(mp,-1,sizeof mp); int nx=0; auto ren=[&](char&ch){ if(ch==NO) return; if(mp[(int)ch]<0) mp[(int)ch]=nx++; ch=mp[(int)ch]; }; for(int i=0;i<L;i++) ren(u[i]); for(int i=0;i<F;i++) ren(u[2*L+i]);
        emit(u,w); } };
    auto rows=[&](const string&s,int R,bool first,auto emit){ unordered_map<string,i64> cur,nxt; cur[s]=1; for(int r=0;r<R;r++) for(int c=0;c<W;c++){ nxt.clear(); for(auto&kv:cur) place(kv.first,c,first&&r==0,[&](const string&u,i64 w){ nxt[u]+=w*kv.second; }); cur.swap(nxt); } for(auto&kv:cur) emit(kv.first,kv.second); };
    vector<pair<string,i64>> st; if(circN) rows(z,1,true,[&](const string&u,i64 w){ st.push_back({u,w}); }); else st.push_back({z,1});
    return build<string,hash<string>>(n0,st,[&](const string&k,auto emit){ rows(k,rowsPerStep,false,emit); },[&](const string&k)->i64{ if(k[S-1]!=mistakes&&!E.empty()) return 0;
      if(circN) for(int c=0;c<W;c++) if(k[W-1-c]==k[2*L+c]) return 0; // last row, column c is W-c steps back
      if(stat) for(int i=1;i<=L;i++) if(k[i-1]!=NO&&rem[0][i]&&!(allowed>>k[L+i-1]&1)) return 0; return 1; },maxStates); }
};
static bool has(const string&s,const char*r){ return regex_search(s,regex(r)); }
static bool dirs(const string&s,vector<Off>&v){ if(has(s,"horizontal")) v.push_back({0,1}); if(has(s,"vertical")) v.push_back({1,0}); if(has(s,"(^|[ ,])(nw-to-se )?diagonal")) v.push_back({1,1}); if(has(s,"antidiagonal")) v.push_back({1,-1}); return !v.empty(); }
static bool modelGrid(const Spec&s,const string&name,Automaton&A,size_t maxStates){
  Grid g; smatch m; bool transp=false; long n0=0; 
  static const regex rq("0\\.\\.(\\d+)"); if(!regex_search(name,m,rq)) return false; g.q=stoi(m[1])+1;
  static const regex s1("(\\d*)n ?[xX] ?(\\d+)(?![0-9n])"),s2("(^|[^0-9])(\\d+) ?[xX] ?n(?![0-9a-z])"),s3("(\\d+) ?[xX] ?\\(n\\+(\\d+)\\)"),s4("of length n[ ,]"),s5("arrays of n 0");
  if(has(name,"triang|\\(n\\+\\d+\\) ?[xX]|n ?[xX] ?n|nonnegative")) return false;
  if(regex_search(name,m,s3)){ g.W=stoi(m[1]); transp=true; n0=1-stol(m[2]); }
  else if(regex_search(name,m,s2)){ g.W=stoi(m[2]); transp=true; }
  else if(regex_search(name,m,s1)){ g.W=stoi(m[2]); if(m[1].length()) g.rowsPerStep=stoi(m[1]); }
  else if(has(name,"of length n[ ,]|arrays of n 0")) { g.W=1; } else return false;
  auto cnt=[&](const string&t,unsigned&al)->bool{ if(t=="at least one") al=~1u; else if(t=="no more than two") al=7; else if(t=="one or two") al=6; else if(t=="exactly two") al=4; else if(t=="exactly one") al=2; else if(t=="an even number of") al=0x55555555u; else if(t=="an odd number of") al=0xAAAAAAAAu; else return false; return true; };
  static const regex a1("no element equal to more than (one|two) of its immediate (.*) neighbors\\.?$"),a2("each element (equal|unequal) to (at least one|no more than two|one or two|exactly two|exactly one|an even number of|an odd number of) horizontal (?:and|or) vertical neighbors?\\.?$"),
    a3("^Number of defective (\\d+)-colorings of an? .* array connected (.*) with exactly (one|two) mistakes?,? and colors introduced in row-major 0\\.\\.\\d+ order\\.?$"),a4("no (?:occurrence of )?three equal (?:elements|values) in a row (.*), and new values"),a5("colorings (?:of|on) an? .* array circular in the (n\\+\\d+|\\d+) direction with new values 0\\.\\.\\d+ introduced in row major order\\.?$");
  if(regex_search(name,m,a1)){ g.stat=1; g.allowed=m[1]=="one"?3:7; string t=m[2]; if(has(t,"leftward")) g.D.push_back({0,-1}); if(has(t,"(^|or )upward")) g.D.push_back({-1,0}); if(has(t,"right-upward antidiagonal")) g.D.push_back({-1,1}); if(has(t,"left-upward diagonal")) g.D.push_back({-1,-1}); }
  else if(regex_search(name,m,a2)){ g.stat=m[1]=="equal"?1:2; if(!cnt(m[2],g.allowed)) return false; g.D={{0,1},{0,-1},{1,0},{-1,0}}; }
  else if(regex_search(name,m,a3)){ if(stoi(m[1])!=g.q) return false; g.mistakes=m[3]=="one"?1:2; dirs(m[2],g.E); }
  else if(regex_search(name,m,a4)) dirs(m[1],g.T);
  else if(regex_search(name,m,a5)){ g.P={{0,1},{1,0}}; string t=m[1]; if(t[0]=='n') g.circN=true; else { g.circW=true; if(stoi(t)!=g.W) return false; } }
  else if(has(name,"and no element equal to any horizontal or vertical neighbor\\.?$")) g.P={{0,1},{1,0}};
  else if(has(name,"with no element equal to another at a city block distance of exactly two, and new values 0\\.\\.\\d+ introduced in row major order\\.?$")) g.P={{0,2},{2,0},{1,1},{1,-1}};
  else if(has(name,"with no element equal to another within a city block distance of two, and new values 0\\.\\.\\d+ introduced in row major order\\.?$")) g.P={{0,1},{1,0},{0,2},{2,0},{1,1},{1,-1}};
  else if(has(name,"with no element equal to another within two positions in the same row or column, and new values 0\\.\\.\\d+ introduced in row major order\\.?$")) g.P={{0,1},{1,0},{0,2},{2,0}};
  else if(has(name,"with all horizontally or vertically connected equal values in a straight line, and new values 0\\.\\.\\d+ introduced in row major order\\.?$")) g.straight=true;
  else if(has(name,"arrays of length n with each element unequal to at least one neighbor, with new values introduced in 0\\.\\.\\d+ order\\.?$")){ g.stat=2; g.allowed=~1u; g.D={{1,0},{-1,0}}; }
  else if(has(name,"^Number of arrays of n 0\\.\\.\\d+ integers with new values introduced in order 0\\.\\.\\d+ but otherwise unconstrained\\.?$")){ }
  else if(has(name,"arrays of length n with no adjacent pair equal to its immediately preceding adjacent pair, and new values introduced in 0\\.\\.\\d+ order\\.?$")) g.pairRule=true;
  else return false;
  if(transp) g.transpose();
  A=g.make(n0,maxStates); if(!A.overflow) A=shifted(A,s.offset); return true; }
// ---------------------------------------------------------------------------------------------------------------------------------------
// B. "nonnegative integer arrays of length N with new values 0 upwards introduced in order [, no three adjacent elements equal | all unequal],
//    and containing the value V": set partitions of 1..N with at least V+1 blocks.
//    A block that no longer contains one of the last two elements is either finished for ever or RESERVED (it will be joined again later); the
//    choice is made at the moment when it leaves the last two elements, so every partition is counted exactly once if o=0 reserved blocks remain
//    at the end.  State = (are the last two elements equal, o, excess).  Joining a reserved block has weight o.
//    kind 0,1: N=n+s, excess = position - number of blocks <= d (d = s, resp. s-2); it never decreases and every reserved block costs one more.
//    kind 2: N=2n+s, at least n+2 blocks, excess e = position - 2*blocks <= s-4 at the end.  From position 3 on, an element that is new or joins
//    a block outside the last two elements needs x(i-1)=x(i-2), and after it x(i)<>x(i-1); so such elements are never adjacent, among t further
//    elements there are at most (t+1)/2 of them, F>=o of them joining; hence e(end) >= e - 1 + 2o, and states with e-1+2o > s-4 can be dropped.
static Automaton partitions1D(int kind,int s,int d){ // key: eq + 2*o + 64*(e+20)
  auto step=[&](int key,auto emit){ int eq=key&1,o=key>>1&31,e=(key>>6)-20; auto put=[&](int eq2,int o2,int e2,i64 w){ if(w<=0) return; if(kind<2? e2+o2>d : e2-1+2*o2>s-4) return; emit(eq2+2*o2+64*(e2+20),w); };
    int old=1,neu=kind<2?0:-1; // change of the excess
    // window (a,b); x = b: a leaves if a<>b
    if(!(kind==1&&eq)){ put(1,o,e+old,1); if(!eq) put(1,o+1,e+old,1); }
    if(!eq) put(0,o,e+old,1);                                     // x = a <> b: nothing leaves
    if(kind==2&&!eq) return;                                      // three different values are forbidden
    for(int lv=0;lv<=(eq?0:1);lv++){ put(0,o+lv,e+neu,1); put(0,o-1+lv,e+old,o); } }; // new block / reserved block; if a<>b the block of a leaves: finished or reserved
  map<int,i64> cur; // positions 1 and 2 by hand: x2=x1 or x2<>x1
  if(kind<2){ if(1<=d) cur[1+64*(1+20)]=1; cur[0+64*(0+20)]=1; } else { cur[1+64*(0+20)]=1; cur[0+64*(-2+20)]=1; }
  for(int i=3;i<=s;i++){ map<int,i64> nx; for(auto&kv:cur) step(kv.first,[&](int k,i64 w){ nx[k]+=w*kv.second; }); cur.swap(nx); }
  vector<pair<int,i64>> st(cur.begin(),cur.end());
  return build<int,hash<int>>(0,st,[&](int k,auto emit){ if(kind<2) step(k,emit); else step(k,[&](int k1,i64 w1){ step(k1,[&](int k2,i64 w2){ emit(k2,w1*w2); }); }); },[&](int k)->i64{ int o=k>>1&31,e=(k>>6)-20; return o==0&&(kind<2?e<=d:e<=s-4); }); }
// ---------------------------------------------------------------------------------------------------------------------------------------
// C. "lower triangles of an NXN 0..q-1 array ... no element unequal to more than one horizontal or vertical neighbor".
//    In a 2X2 block the number of unequal sides is never 1, and two unequal sides that share a cell are forbidden, so unequal sides come in opposite
//    pairs: a wall goes straight through every 2X2 block.  In the triangle this makes every wall a full line: V(c) between columns c,c+1 (rows c+1..N-1)
//    or H(r) between rows r,r+1 (columns 0..r), 0<=r,c<=N-2.  No cell may touch two walls: V(c),V(c+1) exclude each other, H(r),H(r+1) too, and V(c),H(r)
//    exclude each other exactly if r>=c (cell (r+1,c)).  So all H-walls come before all V-walls in the index 0..N-2 and equal kinds are not consecutive.
//    The regions then form a path (bands between H-walls, then the columns between V-walls), neighbours in the path differ, nothing else is required.
//    State = (last index had: no wall / H / V, a V-wall has been seen, number m of values used).  A wall is followed by one of m-1 other used values or a new one.
static Automaton wallsTriangle(int q,int a){ return build<int,hash<int>>(1-a,{{0+8*1,1}},[&](int k,auto emit){ int last=k&3,v=k>>2&1,m=k>>3; emit(0+4*v+8*m,1);
    for(int t=1;t<=2;t++){ if(t==1&&(v||last==1)) continue; if(t==2&&last==2) continue; int v2=v||t==2; if(m>1) emit(t+4*v2+8*m,m-1); if(m<q) emit(t+4*v2+8*(m+1),1); } },[&](int)->i64{return 1;}); }
// ---------------------------------------------------------------------------------------------------------------------------------------
// D. "(lower) triangular nXnXn arrays colored with integers 0 upwards introduced in row major order, with no element equal to any ... neighbor, and
//    containing the value n(n+1)/2-1-d", d=1,2: set partitions of the N=n(n+1)/2 cells into independent sets of the conflict graph G with at least N-d blocks:
//    1 + P (d=1),  1 + P + T + D (d=2), P = non-adjacent pairs, T = independent triples, D = pairs of disjoint non-adjacent pairs.
//    For n>=5 the numbers of edges, of vertices of each degree and of triangles of G are polynomials in n of degree <=2 (METHOD.md), so a(n) is a polynomial
//    of degree <=4d for n>=5; it is computed exactly from the graph at n=5..13 and written with forward differences: a(n)=sum c_j C(n-5,j).
static i64 trianglePartitions(int n,const vector<Off>&nb,int d){ i64 N=n*(n+1)/2; if(N-1-d<0) return 0; auto in=[&](int r,int c){return r>=0&&r<n&&c>=0&&c<=r;}; auto adj=[&](Off o){ for(auto&x:nb) if(o==x||(o.first==-x.first&&o.second==-x.second)) return true; return false; };
  i64 E2=0,S=0,SH=0,t6=0; vector<Off> all=nb; for(auto&x:nb) all.push_back({-x.first,-x.second});
  for(int r=0;r<n;r++) for(int c=0;c<=r;c++){ vector<Off> v; for(auto&x:all) if(in(r+x.first,c+x.second)) v.push_back(x); i64 g=v.size(); E2+=g; S+=g*(g-1)/2; SH+=(N-1-g)*(N-2-g)/2; for(auto&x:v) for(auto&y:v) if(x!=y&&adj({x.first-y.first,x.second-y.second})) t6++; }
  i64 E=E2/2,P=N*(N-1)/2-E,T=N*(N-1)*(N-2)/6-E*(N-2)+S-t6/6,D=P*(P-1)/2-SH; return d==1?1+P:1+P+T+D; }
static bool triangleModel(const Spec&s,const vector<Off>&nb,int d,Automaton&A){ for(int n=1;n<5;n++) if(to_string(trianglePartitions(n,nb,d))!=s.terms[n-s.offset]){ cerr<<s.id<<" small n="<<n<<" "<<trianglePartitions(n,nb,d)<<"\n"; return false; }
  vector<i64> v; for(int n=5;n<=13;n++) v.push_back(trianglePartitions(n,nb,d)); A=Automaton(); A.n0=5; for(int j=0;j<9;j++){ if(v[0]<0) return false; A.fin.push_back(v[0]); A.start.push_back(j==0); for(size_t i=0;i+1<v.size();i++) v[i]=v[i+1]-v[i]; v.pop_back(); A.M.push_back({{j,1}}); if(j<8) A.M[j].push_back({j+1,1}); } return true; }
// ---------------------------------------------------------------------------------------------------------------------------------------
// E. A229571: 4-colorings of the nXn king graph with exactly one equal pair of neighbours ("mistake"), up to renaming of the colors.
//    The number with a vertical mistake equals the number with a horizontal one (transpose), so count 2*(horizontal)+(diagonal or antidiagonal).  Such a mistake lies
//    between two consecutive columns L,R; everything left of (and in) L and right of (and in) R is a proper coloring.  In a proper coloring every 2X2 block has all four
//    colors.  Let L' be the column left of L.  If L' alternates between two colors, every further column to the left has exactly 2 possibilities (and alternates again); if
//    not, exactly 1 (some three consecutive cells x,y,z of L' differ, this forces the next column, and the column L is a solution, so that it repeats L).  Same on the right.
//    So scan the n rows with explicit columns L',L,R,R' (L',R' may be missing) and at the same time the n columns with weight 2 or 1 for every further column.
//    Colors are explicit; one representative of every renaming class is taken: (L1,L2,R1,R2) is a restricted growth string (it has >=3 colors, so this fixes the renaming).
static Automaton kingOneMistake(){ struct St{ int pl,pr,gl,gr,s,bad,nl,nr,kind; int c1[4],c2[4]; }; // c1 = row before the last (only L',R' used), c2 = last row; order L',L,R,R'; 4 = missing
  auto enc=[](const St&x){ u64 k=0; auto a=[&](int v,int b){ k=k<<b|(u64)v; }; a(x.pl,1);a(x.pr,1);a(x.gl,1);a(x.gr,1);a(x.s,2);a(x.bad,1);a(x.nl,1);a(x.nr,1);a(x.kind,1); a(x.c1[0],3);a(x.c1[3],3); for(int i=0;i<4;i++) a(x.c2[i],3); return k; };
  auto dec=[](u64 k){ St x; auto g=[&](int b){ int v=k&((1<<b)-1); k>>=b; return v; }; for(int i=3;i>=0;i--) x.c2[i]=g(3); x.c1[3]=g(3); x.c1[0]=g(3); x.c1[1]=x.c1[2]=4; x.kind=g(1);x.nr=g(1);x.nl=g(1);x.bad=g(1);x.s=g(2);x.gr=g(1);x.gl=g(1);x.pr=g(1);x.pl=g(1); return x; };
  // mistakes between rows a (above, may be null) and b; returns -1 if a forbidden equality occurs, else number of allowed equalities (kind 0: horizontal L-R, kind 1: diagonal L-R)
  auto cnt=[](const int*a,const int*b,int kind){ int m=0; for(int i=0;i<4;i++){ if(b[i]==4) continue; if(a&&a[i]==b[i]) return -1; if(i<3&&b[i+1]!=4&&b[i]==b[i+1]){ if(i==1&&kind==0) m++; else return -1; } if(a) for(int j:{i-1,i+1}) if(j>=0&&j<4&&a[j]!=4&&a[j]==b[i]){ if(((i==1&&j==2)||(i==2&&j==1))&&kind==1) m++; else return -1; } } return m; };
  vector<pair<u64,i64>> st; for(int kind=0;kind<2;kind++) for(int pl=0;pl<2;pl++) for(int pr=0;pr<2;pr++) for(int gl=0;gl<=pl;gl++) for(int gr=0;gr<=pr;gr++) for(int code=0;code<65536;code++){ int v[8]; for(int i=0;i<8;i++) v[i]=code>>(2*i)&3; int r1[4]={v[0],v[1],v[2],v[3]},r2[4]={v[4],v[5],v[6],v[7]};
    if(!pl){ if(r1[0]||r2[0]) continue; r1[0]=r2[0]=4; } if(!pr){ if(r1[3]||r2[3]) continue; r1[3]=r2[3]=4; }
    int seq[4]={r1[1],r2[1],r1[2],r2[2]},mx=-1; bool ok=true; for(int x:seq){ if(x>mx+1) ok=false; mx=max(mx,x); } if(!ok) continue; int m1=cnt(nullptr,r1,kind),m2=cnt(r1,r2,kind); if(m1<0||m2<0||m1+m2>1) continue;
    St x; x.pl=pl;x.pr=pr;x.gl=gl;x.gr=gr;x.s=0;x.bad=m1+m2;x.nl=x.nr=0;x.kind=kind; for(int i=0;i<4;i++){x.c1[i]=r1[i];x.c2[i]=r2[i];} st.push_back({enc(x),kind==0?2:1}); }
  return build<u64,hash<u64>>(2,st,[&](u64 key,auto emit){ St x=dec(key); vector<pair<int,i64>> cs; // one more column: (new s, weight); g=1 means "L' (R') does not alternate"
      if(x.s==0){ if(x.pl) cs.push_back({1,1}); else if(x.pr) cs.push_back({2,1}); } else if(x.s==1){ cs.push_back({1,x.gl?1:2}); if(x.pr) cs.push_back({2,1}); } else cs.push_back({2,x.gr?1:2}); if(cs.empty()) return;
      for(int code=0;code<256;code++){ int r[4]={code&3,code>>2&3,code>>4&3,code>>6&3}; if(!x.pl){ if(r[0]) continue; r[0]=4; } if(!x.pr){ if(r[3]) continue; r[3]=4; } int m=cnt(x.c2,r,x.kind); if(m<0||m+x.bad>1) continue; St y=x; y.bad+=m;
        if(x.pl&&r[0]!=x.c1[0]){ if(!x.gl) continue; y.nl=1; } if(x.pr&&r[3]!=x.c1[3]){ if(!x.gr) continue; y.nr=1; } for(int i=0;i<4;i++){ y.c1[i]=x.c2[i]; y.c2[i]=r[i]; } for(auto&c:cs){ y.s=c.first; emit(enc(y),c.second); } } },
    [&](u64 key)->i64{ St x=dec(key); return x.bad==1&&x.s==(x.pr?2:x.pl?1:0)&&x.nl==x.gl&&x.nr==x.gr; }); }
static bool modelSpecial(const Spec&s,const string&name,Automaton&A){ smatch m;
  static const regex b0("^Number of nonnegative integer arrays of length n\\+(\\d+) with new values 0 upwards introduced in order, and containing the value n-1\\.?$"),b1("^Number of nonnegative integer arrays of length n\\+(\\d+) with new values 0 upwards introduced in order, no three adjacent elements equal, and containing the value n\\+1\\.?$"),
    b2("^Number of nonnegative integer arrays of length 2n\\+(\\d+) with new values 0 upwards introduced in order, no three adjacent elements all unequal, and containing the value n\\+1\\.?$"),
    c0("^Number of lower triangles of an \\(n\\+(\\d+)\\) X \\(n\\+\\1\\) 0\\.\\.(\\d+) array with new values introduced in row major order 0\\.\\.\\2 and no element unequal to more than one horizontal or vertical neighbor\\.?$"),
    d0("^Number of (lower triangular n X n|triangular n ?X ?n ?X ?n) arrays colored with integers 0 upwards introduced in row major order, with no element equal to any (.*), and containing the value n\\(n\\+1\\)/2-([23])\\.?$");
  if(regex_match(name,m,b0)){ int k=stoi(m[1]); A=shifted(partitions1D(0,k,k),s.offset); return true; }
  if(regex_match(name,m,b1)){ int k=stoi(m[1]); A=shifted(partitions1D(1,k,k-2),s.offset); return true; }
  if(regex_match(name,m,b2)){ int k=stoi(m[1]); A=shifted(partitions1D(2,k,0),s.offset); return true; }
  if(regex_match(name,m,c0)){ A=shifted(wallsTriangle(stoi(m[2])+1,stoi(m[1])),s.offset); return true; }
  if(regex_match(name,m,d0)){ string t=m[2]; int d=stoi(m[3])-1; vector<Off> nb; if(m[1].str()[0]=='t'){ if(t!="neighbor") return false; nb={{0,1},{1,0},{1,1}}; } else if(t=="element within a city block distance of two") nb={{0,1},{1,0},{0,2},{2,0},{1,1},{1,-1}}; else if(t=="element at a city block distance of two") nb={{0,2},{2,0},{1,1},{1,-1}};
    else if(has(t,"^(horizontal|vertical|diagonal|antidiagonal|,| |or)+ neighbor$")) dirs(t,nb); else return false; return triangleModel(s,nb,d,A); }
  if(s.id=="A229571"&&name.find("4-colorings of an n X n 0..3 array connected horizontally, vertically, diagonally and antidiagonally with exactly one mistake")!=string::npos){ const_cast<Spec&>(s).claims[0].N=9; /* the entry says "Empirical (for n>=9)"; the parser lost the range */ A=kingOneMistake(); return true; }
  return false; }
int main(int argc,char**argv){ size_t mx=getenv("MAXST")?atol(getenv("MAXST")):300000; return runAll(argc,argv,"new_values_1",[mx](const Spec&s,const string&name,Automaton&A)->bool{ return modelSpecial(s,name,A)||modelGrid(s,name,A,mx); }); }
