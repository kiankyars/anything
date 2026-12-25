// min_max_images.cpp - sequences that count the DISTINCT IMAGES y=F(x) of a local map F over all arrays x (possibly x restricted by a rule).
// Method for all templates: a nondeterministic automaton reads x cell by cell and writes y; a state of the automaton used here is the SET of all
// its states that are compatible with the part of y written so far (subset construction). Different y give different paths, so the number of
// paths to a nonempty set is the number of distinct arrays y, exactly what the names ask for.
#include "../tm.hpp"
typedef vector<u64> Set; typedef unsigned int u32;
static void uniq(Set&v){ sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end()); }
enum Kind{MINV,MAXV,HILL,UNMATCH,UNCHANGE,EQ1,EQ2,SUMMOD,MAJOR};
struct LocalMap{ // y(c)=out(x(c), x at the neighbours of c)
  Kind kind; int q,mod=0,k; bool H,V,D,X; int rowOrd=0,colOrd=0; // rowOrd: +1 rows nondecreasing, -1 nonincreasing, 0 free (after transposition: "row" = the k cells of one step)
  int vb,ab,cb;
  void init(){ vb=q<=1?1:q<=3?2:q<=7?3:4; switch(kind){case MINV:case MAXV:ab=vb;break; case HILL:case UNMATCH:case UNCHANGE:ab=1;break; case EQ1:case EQ2:ab=2;break; case SUMMOD:ab=3;break; case MAJOR:ab=5;break;} cb=vb+ab; }
  int ini(int v)const{ switch(kind){case MINV:case MAXV:return v; case MAJOR:return 8; default:return 0;} }
  int upd(int v,int a,int w)const{ switch(kind){ case MINV:return min(a,w); case MAXV:return max(a,w); case HILL:return a|(w>v); case UNMATCH:return a|(w==v); case UNCHANGE:return a|(w!=v);
    case EQ1:return min(2,a+(w==v)); case EQ2:return min(3,a+(w==v)); case SUMMOD:return (a+w)%mod; case MAJOR:return w==v?a+1:a-1; } return 0; }
  int out(int v,int a)const{ switch(kind){ case MINV:case MAXV:return a; case HILL:case UNMATCH:case UNCHANGE:return !a; case EQ1:return a==1; case EQ2:return a==2; case SUMMOD:return a==v%mod; case MAJOR:return a>=8; } return 0; }
  // packed state: cell p (p<k) at bits p*cb: value + accumulator<<vb ; extra old cell at k*cb ; row flag at (k+1)*cb ; column flags above it
  u64 get(u64 s,int p)const{ return s>>(p*cb)&((1ull<<cb)-1); } u64 put(u64 s,int p,u64 c)const{ return (s&~(((1ull<<cb)-1)<<(p*cb)))|(c<<(p*cb)); }
  int val(u64 c)const{ return c&((1<<vb)-1); } int acc(u64 c)const{ return c>>vb; } u64 mk(int v,int a)const{ return v|((u64)a<<vb); }
  // read x(i+1,j)=w ; returns false if an order rule is violated ; o = output of the old cell j-1 (complete now), -1 if j=0
  // colour symmetry: for the maps that only ask "equal or not" every set of states is invariant under permutations of the q+1 values (the start set is, and every step commutes
  // with them), so only one representative per orbit is kept: values renamed in the order of first appearance (cells 0..k-1, then the extra old cell).
  bool sym()const{ return kind==UNMATCH||kind==UNCHANGE||kind==EQ1||kind==EQ2||kind==MAJOR; }
  u64 canon(u64 s,bool extra)const{ int mp[16]; for(int i=0;i<=q;i++) mp[i]=-1; int nx=0; for(int p=0;p<k+(extra?1:0);p++){ u64 c=get(s,p); int v=val(c); if(mp[v]<0) mp[v]=nx++; s=put(s,p,mk(mp[v],acc(c))); } return s; }
  bool step(u64 s,int j,int w,bool firstRow,u64&t,int&o)const{ int rf=(k+1)*cb,cf=rf+1; int v=w,a=ini(w); o=-1; t=s;
    if(colOrd&&j>0){ int l=val(get(t,j-1)); if(!(t>>(cf+j-1)&1)){ if(colOrd>0?l>w:l<w) return false; if(l!=w) t|=1ull<<(cf+j-1); } }
    if(H&&j>0){ u64 c=get(t,j-1); int cv=val(c),ca=acc(c); a=upd(v,a,cv); t=put(t,j-1,mk(cv,upd(cv,ca,w))); }
    if(!firstRow){ u64 old=get(t,j); int ov=val(old),oa=acc(old);
      if(rowOrd&&!(t>>rf&1)){ if(rowOrd>0?ov>w:ov<w) return false; if(ov!=w) t|=1ull<<rf; }
      if(V){ a=upd(v,a,ov); oa=upd(ov,oa,w); }
      if(j>0){ u64 e=get(t,k); int ev=val(e),ea=acc(e); if(D){ a=upd(v,a,ev); ea=upd(ev,ea,w); } o=out(ev,ea); }
      if(X&&j+1<k){ u64 r=get(t,j+1); int rv=val(r),ra=acc(r); a=upd(v,a,rv); t=put(t,j+1,mk(rv,upd(rv,ra,w))); }
      t=put(t,k,mk(ov,oa)); }
    t=put(t,j,mk(v,a)); return true; }
  // end of a row: output of old cell k-1; clears the extra cell and the row flag
  u64 endrow(u64 s,int&o)const{ u64 e=get(s,k); o=out(val(e),acc(e)); s=put(s,k,0); s&=~(1ull<<((k+1)*cb)); return s; }
  Automaton make(size_t maxSets=60000){ init(); if((k+1)*cb+1+(colOrd?k-1:0)>64) throw 1; Set S0{0}; for(int j=0;j<k;j++){ Set T; for(u64 s:S0) for(int w=0;w<=q;w++){ u64 t;int o; if(step(s,j,w,true,t,o)) T.push_back(t);} uniq(T); S0.swap(T);} if(sym()){ for(auto&x:S0) x=canon(x,false); uniq(S0); }
    vector<pair<Set,i64>> st{{S0,1}};
    return build<Set,VecHash>(1,st,[&](const Set&S,auto emit){ map<Set,i64> cur; cur[S]=1; const int M=q+2;
        for(int j=0;j<k;j++){ map<Set,i64> nx; for(auto&kv:cur){ vector<Set> by(M+1); for(u64 s:kv.first) for(int w=0;w<=q;w++){ u64 t;int o; if(step(s,j,w,false,t,o)) by[o+1].push_back(sym()?canon(t,true):t);} for(auto&b:by) if(!b.empty()){ uniq(b); nx[move(b)]+=kv.second; } } cur.swap(nx); }
        map<Set,i64> nx; for(auto&kv:cur){ vector<Set> by(M+1); for(u64 s:kv.first){ int o; u64 t=endrow(s,o); by[o].push_back(sym()?canon(t,false):t);} for(auto&b:by) if(!b.empty()){ uniq(b); nx[move(b)]+=kv.second; } }
        for(auto&kv:nx) emit(kv.first,kv.second); },
      [&](const Set&S)->i64{ Set o; for(u64 s:S){ u64 y=0; for(int j=0;j<k;j++){ u64 c=get(s,j); y=y*8+out(val(c),acc(c)); } o.push_back(y);} uniq(o); return (i64)o.size(); },maxSets); }
};
static bool shape(const string&n,int&k,bool&tr){ static const regex rn("\\bn ?X ?(\\d+)\\b"),rk("\\b(\\d+) ?X ?n\\b"); smatch m; if(regex_search(n,m,rn)){k=stoi(m[1]);tr=false;return true;} if(regex_search(n,m,rk)){k=stoi(m[1]);tr=true;return true;} return false; }
static bool nbs(const string&n,bool&H,bool&V,bool&D,bool&X,string*phrase=nullptr){ static const regex r("(king-move|(?:horizontal|vertical|diagonal|antidiagonal)(?:(?:, | and | or )(?:horizontal|vertical|diagonal|antidiagonal))*) neighbors?"); smatch m; if(!regex_search(n,m,r)) return false; string p=m[1]; if(phrase)*phrase=p;
  if(p=="king-move"){H=V=D=X=true;return true;} H=p.find("horizontal")!=string::npos; V=p.find("vertical")!=string::npos; X=p.find("antidiagonal")!=string::npos; D=regex_search(p,regex("(^|[ ,])diagonal")); return true; }
// TEMPLATE 1: "arrays of the minimum value of corresponding elements and their ... neighbors in a random[, but sorted with lexicographically nondecreasing rows and nondecreasing/nonincreasing columns,] 0..q n X k array"
//   "sorted": row i <= row i+1 for all i and column j <= column j+1 (or >=) for all j, in lexicographic order. For the shape k X n the array is transposed, so rules for rows and columns and horizontal/vertical change places.
//   State: set of possible (for every cell of the last row: its value and the minimum over the part of its neighbourhood read so far; for the sorted case one bit per pair of neighbouring columns: already strictly ordered).
//   One step reads a new row of x cell by cell and writes the row of y above it; the last row of y is written by fin. So a(n) = number of different y with n rows.
// TEMPLATE 2: Hilltop / Unmatched value / Unchanging value / Equals one / Equals two/ Sum of neighbor / Majority value maps.
//   State: the same set, with instead of the minimum: "exceeded" / "an equal neighbour seen" / "an unequal neighbour seen" / number of equal neighbours (cut off) / sum of the neighbours mod m / equal minus unequal neighbours (the test "at least half" is >= 0).
static bool localMaps(const Spec&s,const string&name,Automaton&A){
  LocalMap L; bool tr; if(!shape(name,L.k,tr)||!nbs(name,L.H,L.V,L.D,L.X)) return false; smatch m; static const regex rq("0\\.\\.(\\d+) (?:n ?X ?\\d+|\\d+ ?X ?n) array\\.?$"); if(!regex_search(name,m,rq)) return false; L.q=stoi(m[1]);
  if(name.find("minimum value of corr")!=string::npos) L.kind=MINV; else if(name.rfind("Hilltop maps",0)==0) L.kind=HILL; else if(name.rfind("Unmatched value maps",0)==0) L.kind=UNMATCH; else if(name.rfind("Unchanging value maps",0)==0) L.kind=UNCHANGE;
  else if(name.rfind("Equals one maps",0)==0) L.kind=EQ1; else if(name.rfind("Equals two maps",0)==0) L.kind=EQ2; else if(name.rfind("Sum of neighbor maps",0)==0){ L.kind=SUMMOD; static const regex r("sum mod (\\d+)"); if(!regex_search(name,m,r)) return false; L.mod=stoi(m[1]); if(L.mod>8) return false; } else if(name.rfind("Majority value maps",0)==0) L.kind=MAJOR; else return false;
  if(name.find("sorted")!=string::npos){ int r=1,c; if(name.find("lexicographically nondecreasing rows and columns")!=string::npos) c=1; else if(name.find("lexicographically nondecreasing rows and nonincreasing columns")!=string::npos) c=-1; else return false; L.rowOrd=tr?c:r; L.colOrd=tr?r:c; }
  if(tr) swap(L.H,L.V); A=L.make(); return true; }
// TEMPLATE 2a: Hilltop maps, deterministic. y(c)=1 iff x(c) is not exceeded by any neighbour. LEMMA: a binary array y is a hilltop map of some x with values 0..q iff every cell has distance <=q (in the neighbour graph) to a cell with y=1.
// Proof: from a cell with y=0 go to a strictly larger neighbour until y=1; values rise at least by 1 each time, so at most q steps. Conversely x(c)=q-distance(c, ones) works: the ones have the maximum q, every other cell has a larger neighbour.
// So we count the distance functions l: cells -> 0..q; these are exactly the arrays with: l(c)>0 implies min of l over the neighbours of c = l(c)-1 (such an l is 1-Lipschitz and has a descending path to a zero, hence is the distance to its zero set).
// State: for the last row the pairs (l, "a neighbour l-1 has been seen"). One path per y.
static bool hillLabels(const Spec&s,const string&name,Automaton&A){ if(name.rfind("Hilltop maps",0)) return false; int k; bool tr,H,V,D,X; if(!shape(name,k,tr)||!nbs(name,H,V,D,X)) return false; smatch m; static const regex rq("0\\.\\.(\\d+) (?:n ?X ?\\d+|\\d+ ?X ?n) array\\.?$"); if(!regex_search(name,m,rq)) return false; int q=stoi(m[1]); if(tr) swap(H,V);
  const int B=5; auto G=[&](u64 st,int p){ return (int)(st>>(B*p)&31); }; auto P=[&](u64 st,int p,int v){ return (st&~(31ull<<(B*p)))|((u64)v<<(B*p)); }; // cell = l*2+ok ; slot k = old cell j-1
  auto meet=[&](int&a,int&b)->bool{ int la=a>>1,lb=b>>1; if(la>lb+1||lb>la+1) return false; if(la==lb+1) a|=1; if(lb==la+1) b|=1; return true; };
  auto step=[&](u64 st,int j,int l,bool first,u64&t)->bool{ int c=l*2+(l==0); t=st; if(H&&j){ int e=G(t,j-1); if(!meet(c,e)) return false; t=P(t,j-1,e); } if(!first){ int o=G(t,j); if(V&&!meet(c,o)) return false; if(j){ int e=G(t,k); if(D&&!meet(c,e)) return false; if(!(e&1)) return false; } if(X&&j+1<k){ int e=G(t,j+1); if(!meet(c,e)) return false; t=P(t,j+1,e); } t=P(t,k,o); } t=P(t,j,c); return true; };
  map<u64,i64> S0; S0[0]=1; for(int j=0;j<k;j++){ map<u64,i64> T; for(auto&x:S0) for(int l=0;l<=q;l++){ u64 t; if(step(x.first,j,l,true,t)) T[t]+=x.second; } S0.swap(T); } vector<pair<u64,i64>> st(S0.begin(),S0.end());
  A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ unordered_map<u64,i64> cur; cur[key]=1; for(int j=0;j<k;j++){ unordered_map<u64,i64> nx; for(auto&x:cur) for(int l=0;l<=q;l++){ u64 t; if(step(x.first,j,l,false,t)) nx[t]+=x.second; } cur.swap(nx); } for(auto&x:cur){ if(!(G(x.first,k)&1)) continue; emit(P(x.first,k,0),x.second); } },
    [&](u64 key)->i64{ for(int j=0;j<k;j++) if(!(G(key,j)&1)) return 0; return 1; },400000); return true; }
// TEMPLATE 3: "arrays of the median|sum of the corresponding element, the element to the east and the element to the south in a larger (n+1) X (k+1) 0..q array [without adjacent equal elements in the latter]"
// x has k+1 columns; row i+1 is read cell by cell and y(i,j)=f(x(i,j),x(i,j+1),x(i+1,j)) is written as soon as x(i+1,j) is known. A state is the set of possible last rows of x.
static bool eastSouth(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of n ?X ?(\\d+) 0\\.\\.(\\d+) arrays of the (median|sum) of the corresponding element, the element to the east and the element to the south in a larger \\(n\\+1\\) ?X ?(\\d+) 0\\.\\.(\\d+) array( without adjacent equal elements in the latter)?\\.?$");
  smatch m; if(!regex_search(name,m,r)) return false; int k=stoi(m[1]),K=stoi(m[4]),q=stoi(m[5]); if(K!=k+1) return false; bool sum=m[3]=="sum",ne=m[6].matched; const int B=3;
  auto f=[&](int a,int b,int c){ return sum?a+b+c:max(min(a,b),min(max(a,b),c)); }; auto at=[&](u64 x,int j){ return (int)(x>>(B*j)&7); };
  Set S0{0}; for(int j=0;j<K;j++){ Set T; for(u64 x:S0) for(int w=0;w<=q;w++){ if(ne&&j&&at(x,j-1)==w) continue; T.push_back(x|((u64)w<<(B*j))); } uniq(T); S0.swap(T); }
  A=build<Set,VecHash>(0,{{S0,1}},[&](const Set&S,auto emit){ map<Set,i64> cur; cur[S]=1; // mid-row state: cells <j new, cells >=j old
      for(int j=0;j<K;j++){ map<Set,i64> nx; for(auto&kv:cur){ vector<Set> by(3*q+1); for(u64 x:kv.first){ int o=at(x,j),e=j+1<K?at(x,j+1):0; for(int w=0;w<=q;w++){ if(ne&&(w==o||(j&&at(x,j-1)==w))) continue; int y=j<k?f(o,e,w):0; by[y].push_back((x&~(7ull<<(B*j)))|((u64)w<<(B*j))); } }
          for(auto&b:by) if(!b.empty()){ uniq(b); nx[move(b)]+=kv.second; } } cur.swap(nx); }
      for(auto&kv:cur) emit(kv.first,kv.second); },[&](const Set&)->i64{return 1;},60000);
  return true; }
// TEMPLATE 4: "arrays of [the] median of three adjacent elements of some length n+2 0..q array[, with no adjacent equal elements in the latter]". State: set of possible last two elements of x.
static bool median1D(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of arrays of (?:the )?median of three adjacent elements of some length ?-?\\(?n\\+2\\)? 0\\.\\.(\\d+) array(, with no adjacent equal elements in the latter)?\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; int q=stoi(m[1]); bool ne=m[2].matched;
  Set S0; for(int a=0;a<=q;a++) for(int b=0;b<=q;b++) if(!ne||a!=b) S0.push_back(a*16+b); uniq(S0);
  A=build<Set,VecHash>(0,{{S0,1}},[&](const Set&S,auto emit){ vector<Set> by(q+1); for(u64 x:S){ int a=x/16,b=x%16; for(int c=0;c<=q;c++) if(!ne||b!=c) by[max(min(a,b),min(max(a,b),c))].push_back(b*16+c); } for(auto&b:by) if(!b.empty()){ uniq(b); emit(b,1);} },[&](const Set&)->i64{return 1;}); return true; }
// TEMPLATE 5: "arrays of the minimum or maximum value of corresponding elements and their horizontal and vertical neighbors in a random 0..q n X 1 array": every element of y is the minimum or the maximum (free choice) over the closed
// neighbourhood. State: set of possible (x(n), min, max over the part of the neighbourhood of n read so far).
static bool minOrMax(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of n ?X ?1 arrays of the minimum or maximum value of corresponding elements and their horizontal and vertical neighbors in a random 0\\.\\.(\\d+) n ?X ?1 array\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; int q=stoi(m[1]);
  Set S0; for(int a=0;a<=q;a++) S0.push_back(a*256+a*16+a); A=build<Set,VecHash>(1,{{S0,1}},[&](const Set&S,auto emit){ vector<Set> by(q+1); for(u64 x:S){ int a=x/256,lo=x/16%16,hi=x%16; for(int c=0;c<=q;c++){ u64 t=c*256+min(a,c)*16+max(a,c); by[min(lo,c)].push_back(t); by[max(hi,c)].push_back(t);} } for(auto&b:by) if(!b.empty()){ uniq(b); emit(b,1);} },
    [&](const Set&S)->i64{ set<int> o; for(u64 x:S){o.insert(x/16%16);o.insert(x%16);} return (i64)o.size(); }); return true; }
// TEMPLATE 6: "binary arrays indicating the locations of trailing edge maxima of a random length-n 0..q array extended with zeros and convolved with c1,...,cL".
// z(i)=sum c_j x(i+1-j) for i>=0 (x=0 outside 1..n). Mark(i)=1 iff z(i)>z(i+1) and z(i) is the end of a local maximum plateau; positions 0..n+L-1 ("one extended zero followed by filtered positions").
// State: set of possible (last L values of x, last direction in which z changed); the last L values give z(i), one more gives z(i+1).
static bool trailing(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of binary arrays indicating the locations of trailing edge maxima of a random length-n 0\\.\\.(\\d+) array extended with zeros and convolved with ([-0-9,]+)\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; int q=stoi(m[1]); vector<int> c; for(auto&t:splits(m[2],',')) c.push_back(stoi(t)); int L=c.size();
  int b=1; while((1<<b)<=q) b++; u64 mask=(1ull<<(b*L))-1; // x-window: lowest digit = newest
  auto z=[&](u64 w){ int v=0; for(int j=0;j<L;j++) v+=c[j]*(int)(w>>(b*j)&((1<<b)-1)); return v; };
  auto step=[&](u64 st,int x,int&o){ u64 w=st&mask; int up=st>>(b*L)&1; u64 w2=((w<<b)|x)&mask; int z1=z(w),z2=z(w2); o=(z1>z2&&up); int up2=z2>z1?1:z2<z1?0:up; return w2|((u64)up2<<(b*L)); };
  Set S0{1ull<<(b*L)}; A=build<Set,VecHash>(0,{{S0,1}},[&](const Set&S,auto emit){ vector<Set> by(2); for(u64 st:S) for(int x=0;x<=q;x++){ int o; u64 t=step(st,x,o); by[o].push_back(t);} for(auto&v:by) if(!v.empty()){ uniq(v); emit(v,1);} },
    [&](const Set&S)->i64{ set<u64> o; for(u64 st:S){ u64 y=0,t=st; for(int i=0;i<=L;i++){ int e; t=step(t,0,e); y=y*2+e; } o.insert(y);} return (i64)o.size(); },60000); return true; }
// TEMPLATE 7: "arrays of occupancy after each element [stays put or] moves to some ... neighbor[, rule]". x(c)=direction of the move of the element in c (the target must be inside the array); y(c)=number of elements that arrive in c.
// Rules on a move d1 into a cell whose own element moves by d2: "2-loops" d2=-d1; "straight through"/"consecutive moves in the same direction" d2=d1; "left turns" d2 to the left of d1 (by any angle strictly between 0 and 180 degrees; rows go down, columns to the right). A stay is not a move. Rules on y: "no occupancy greater than m", "every occupancy equal to zero or two".
// State: set of possible (for the last row: arrivals so far and, if a rule needs it, the direction taken; for the next row: directions of the arrivals so far, or only their number if no rule needs directions).
struct U128VecHash{ size_t operator()(const vector<u128>&v)const{ U128Hash h; u64 r=1469598103934665603ull; for(auto x:v){ r^=h(x)+0x9E3779B97F4A7C15ull; r*=1099511628211ull; r^=r>>29;} return r; } };
struct Occupancy{ int k; vector<array<int,2>> d; // directions (row,column); d[0] may be (0,0)
  bool forb[9][9]={}; bool rule=false; int maxOcc=9; bool zeroTwo=false; bool half=false; // half: only elements in cells with even (row+column) move; row parity is kept in bit 127
  typedef vector<u128> S2;
  // layout: count of cell p of the "open" row array (p<k new/old mixed, p=k: old cell j-1): 4 bits; dir 4 bits ; pending arrivals: 4 bits per cell for row i+1 (k cells) and row i+2 (k cells)
  static u128 g(u128 s,int pos,int w){ return (s>>pos)&((((u128)1)<<w)-1); } static void p(u128&s,int pos,int w,u128 v){ s&=~(((((u128)1)<<w)-1)<<pos); s|=v<<pos; }
  int cP(int q)const{return q*4;} int dP(int q)const{return (k+1)*4+q*4;} int w0()const{return rule?(k+1)*8:(k+1)*4;} int nP(int q)const{return w0()+q*4;} int mP(int q)const{return w0()+(k+q)*4;}
  int dirIdx(int a,int b)const{ for(size_t i=0;i<d.size();i++) if(d[i][0]==a&&d[i][1]==b) return i; return -1; }
  bool okOut(int c)const{ return c<=maxOcc&&(!zeroTwo||c==0||c==2); }
  int pendCount(int v)const{ return rule?__builtin_popcount(v):v; }
  // arrival by direction (a,b) in a pending slot. codes: bit0 (0,1) from the left, bit1 (1,1), bit2 (1,0), bit3 (1,-1)
  bool pend(u128&s,int pos,int a,int b)const{ int v=(int)g(s,pos,4); if(pendCount(v)+1>maxOcc) return false; if(!rule) v++; else v|=a==0?1:b==1?2:b==0?4:8; p(s,pos,4,v); return true; }
  // read the move x of cell (row i+1, column j)
  template<class F> void step(u128 s,int j,bool first,F out)const{ int pv=(int)g(s,nP(j),4); u128 base=s; p(base,nP(j),4,0); int cnt=pendCount(pv);
    if(half&&(((int)g(s,127,1)+j)&1)){ int o=-1; u128 t=base; if(!first&&j>0){ o=(int)g(t,cP(k),4); if(!okOut(o)) return; } if(!first) p(t,cP(k),4,g(t,cP(j),4)); p(t,cP(j),4,cnt); out(o,t); return; }
    for(size_t x=0;x<d.size();x++){ int a=d[x][0],b=d[x][1]; if(j+b<0||j+b>=k) continue; if(first&&a<0) continue; if(rule){ bool bad=false; static const int ca[4]={0,1,1,1},cb[4]={1,1,0,-1}; for(int t=0;t<4;t++) if(pv>>t&1){ int e=dirIdx(ca[t],cb[t]); if(e>=0&&forb[e][x]) bad=true; } if(bad) continue; }
      u128 t=base; int c=cnt; int e=(int)g(t,cP(k),4); // e: arrivals in old cell j-1
      auto arrive=[&](int cp,int dp)->bool{ int q=(int)g(t,cp,4)+1; if(q>maxOcc) return false; if(rule){ int y=(int)g(t,dp,4); if(forb[x][y]) return false; } p(t,cp,4,q); return true; };
      if(a==0&&b==0) c++; else if(a==-1){ if(b==-1){ if(!arrive(cP(k),dP(k))) continue; } else if(b==0){ if(!arrive(cP(j),dP(j))) continue; } else if(!arrive(cP(j+1),dP(j+1))) continue; } else if(a==0){ if(b==-1){ if(!arrive(cP(j-1),dP(j-1))) continue; } else if(!pend(t,nP(j+1),0,1)) continue; } else if(!pend(t,mP(j+b),1,b)) continue;
      if(c>maxOcc) continue; int o=-1; if(!first&&j>0){ o=(int)g(t,cP(k),4); if(!okOut(o)) continue; } if(!first){ p(t,cP(k),4,g(t,cP(j),4)); if(rule) p(t,dP(k),4,g(t,dP(j),4)); } (void)e;
      p(t,cP(j),4,c); if(rule) p(t,dP(j),4,x); out(o,t); } }
  // after the last cell of a row: close old cell k-1, and shift the pending rows
  bool endrow(u128 s,bool first,int&o,u128&t)const{ o=(int)g(s,cP(k),4); if(!first&&!okOut(o)) return false; t=s; p(t,cP(k),4,0); if(rule) p(t,dP(k),4,0); for(int q=0;q<k;q++){ p(t,nP(q),4,g(s,mP(q),4)); p(t,mP(q),4,0);} if(half) t^=((u128)1)<<127; return true; }
  static void uq(S2&v){ sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end()); }
  Automaton make(){ if((rule?8:4)*(k+1)+8*k>128) throw 1; S2 S0{0}; for(int j=0;j<k;j++){ S2 T; for(u128 s:S0) step(s,j,true,[&](int,u128 t){T.push_back(t);}); uq(T); S0.swap(T);} { S2 T; for(u128 s:S0){ int o;u128 t; if(endrow(s,true,o,t)) T.push_back(t);} uq(T); S0.swap(T);} 
    vector<pair<S2,i64>> st; if(!S0.empty()) st.push_back({S0,1});
    return build<S2,U128VecHash>(1,st,[&](const S2&S,auto emit){ map<S2,i64> cur; cur[S]=1; for(int j=0;j<k;j++){ map<S2,i64> nx; for(auto&kv:cur){ vector<S2> by(11); for(u128 s:kv.first) step(s,j,false,[&](int o,u128 t){by[o+1].push_back(t);}); for(auto&b:by) if(!b.empty()){ uq(b); nx[move(b)]+=kv.second; } } cur.swap(nx);} 
        map<S2,i64> nx; for(auto&kv:cur){ vector<S2> by(11); for(u128 s:kv.first){ int o;u128 t; if(endrow(s,false,o,t)) by[o].push_back(t);} for(auto&b:by) if(!b.empty()){ uq(b); nx[move(b)]+=kv.second; } } for(auto&kv:nx) emit(kv.first,kv.second); },
      [&](const S2&S)->i64{ set<u64> o; for(u128 s:S){ bool ok=true; u64 y=0; for(int q=0;q<k&&ok;q++){ if(g(s,nP(q),4)) ok=false; int c=(int)g(s,cP(q),4); if(!okOut(c)) ok=false; y=y*16+c; } if(ok) o.insert(y);} return (i64)o.size(); },60000); }
};
static bool occupancy(const Spec&s,const string&name,Automaton&A){ static const regex r("^(?:Number of|Square root of number of) (?:n ?X ?\\d+|\\d+ ?X ?n) arrays of occupancy after each element (stays put or )?moves to some ([a-z, -]+?) neighbor(.*?)\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; Occupancy O; bool tr,H,V,D,X; if(!shape(name,O.k,tr)||!nbs(name,H,V,D,X)) return false; if(tr) swap(H,V);
  string rest=m[3]; if(m[1].matched) O.d.push_back({0,0}); auto add=[&](int a,int b){O.d.push_back({a,b});O.d.push_back({-a,-b});}; if(H)add(0,1); if(V)add(1,0); if(D)add(1,1); if(X)add(1,-1);
  bool loops=false,straight=false,left=false; smatch t; static const regex rm("^, with (?:no 2-loops and with )?no occupancy greater than (\\d+)$");
  if(rest.empty()){} else if(regex_search(rest,t,rm)){ O.maxOcc=stoi(t[1]); loops=rest.find("no 2-loops")!=string::npos; } else if(rest==", with every occupancy equal to zero or two"){ O.maxOcc=2; O.zeroTwo=true; } else if(rest==", without 2-loops"||rest==" but without 2-loops") loops=true; else if(rest==", without 2-loops or left turns") loops=left=true; else if(rest==", without consecutive moves in the same direction") straight=true; else if(rest==", without move-in move-out left turns") left=true; else if(rest==", without move-in move-out straight through or left turns") straight=left=true; else return false;
  // "Square root of number of nXk arrays ..." with horizontal or vertical moves, k even: moves go from one colour of the chessboard to the other, so the number is (patterns made by the even cells)*(patterns made by the odd cells),
  // and the reflection of the rows exchanges the colours: both factors are equal. The square root is the number of patterns made by the even cells alone.
  if(name.rfind("Square root",0)==0){ if(D||X||m[1].matched||tr||O.k%2) return false; O.half=true; }
  O.rule=loops||straight||left; for(size_t a=0;a<O.d.size();a++) for(size_t b=0;b<O.d.size();b++){ auto p=O.d[a],q=O.d[b]; if((!p[0]&&!p[1])||(!q[0]&&!q[1])) continue; bool f=false; if(loops&&p[0]==-q[0]&&p[1]==-q[1]) f=true; if(straight&&p==q) f=true;
    if(left){ int pr=p[0],pc=p[1],qr=q[0],qc=q[1]; if(tr){swap(pr,pc);swap(qr,qc);} int cr=pc*(-qr)-(-pr)*qc; /* x to the right, y up = -row; cross>0: left */ if(cr>0) f=true; } O.forb[a][b]=f; }
  A=O.make(); return true; }
// TEMPLATE 8: "(n+c) X 1 arrays of occupancy after each element moves up to +-m places but not 0 | including 0 [and without 2-loops]". N=n+c elements 1..N; y(p)=number of elements that move to p.
// Read y from left to right. NFA state after y(1..p): for the elements p-m+1..p+m which of them are already sent to a place <=p, and (only for the 2-loop rule) for the elements >p the place they were sent to.
// y(p)=c means: choose c elements within distance m of p that are not sent yet; element p-m must be sent now at the latest. Accept if exactly the elements <=p are sent (then N=p).
static bool lineMoves(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of \\(n\\+(\\d+)\\) ?X ?1 arrays of occupancy after each element moves up to \\+-(\\d+) places (but not|including) 0( and without 2-loops)?\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; int c=stoi(m[1]),w=stoi(m[2]); bool zero=m[3]=="including",loop=m[4].matched; if(w>5) return false;
  // slot e (0..2w-1) = element p-w+1+e ; 4 bits: 0 = not sent, 15 = sent (target irrelevant), 1..w = sent to place (element - value)
  auto G=[&](u64 x,int e){ return (int)(x>>(4*e)&15); }; u64 init=0; for(int e=0;e<w;e++) init|=15ull<<(4*e);
  A=build<Set,VecHash>(-c,{{Set{init},1}},[&](const Set&S,auto emit){ vector<Set> by(2*w+2); for(u64 x:S){ // new place p' = p+1 ; element slots of the old state: element p-w+1+e = p'-w+e ; new element p'+w has slot 2w
        function<void(int,u64,int)> go=[&](int e,u64 y,int cnt){ if(e==2*w+1){ if(G(y,0)==0) return; u64 t=y>>4; if(true){ // slot w-1 of the shifted state is element p': its target is no longer needed
                int g=G(t,w-1); if(g) t|=15ull<<(4*(w-1)); } by[cnt].push_back(t); return; }
            go(e+1,y,cnt); int d=e-w; /* element p'+d */ if((d==0&&!zero)||G(y,e)) return; if(loop&&d<0){ int me=G(x,w); /* where element p' was sent: value v means place p'-v */ if(me!=0&&me!=15&&me==-d) return; }
            u64 val=(loop&&d>0)?(u64)d:15ull; go(e+1,y|(val<<(4*e)),cnt+1); };
        go(0,x,0); } for(auto&b:by) if(!b.empty()){ uniq(b); emit(b,1); } },
    [&](const Set&S)->i64{ for(u64 x:S){ bool ok=true; for(int e=0;e<2*w&&ok;e++) ok=(G(x,e)!=0)==(e<w); if(ok) return 1; } return 0; },60000); return true; }
// TEMPLATE 9: "arrays of [the] median of three adjacent elements of some length L 0..n array[, with no adjacent equal elements in the latter]" - fixed length, n grows. Proof of the reduction in METHOD.md.
// y takes m values v1<...<vm in 0..n; whether y is an image depends only on the order type of y and on the gaps (numbers of unused values below v1, between v_i and v_(i+1), above vm) cut off at T, T=2 with the rule
// "no adjacent equal elements" and T=0 without it. Automaton over the values 0,1,...,n: each value is either used by y or lies in a gap; state = vector of cut gaps; fin = number of words y (order types) that are images for these gaps.
static bool medianFixed(const Spec&s,const string&name,Automaton&A){ static const regex r("^Number of arrays of (?:the )?median of three adjacent elements of some length[ -](\\d+) 0\\.\\.n array(, with no adjacent equal elements in the latter)?\\.?$"); smatch m; if(!regex_search(name,m,r)) return false; int L=stoi(m[1]),W=L-2; bool ne=m[2].matched; int T=ne?2:0; if(L>10) return false;
  auto count=[&](const vector<int>&g)->i64{ int mm=g.size()-1; if(mm==0) return 0; vector<int> yv; int N=0; for(int i=0;i<=mm;i++){ N+=g[i]; if(i<mm) yv.push_back(N++); } // alphabet 0..N-1, yv = values used by y
      typedef array<u32,32> St; St S{}; for(int b=0;b<N;b++){ S[b]=(1u<<N)-1; if(ne) S[b]&=~(1u<<b); } u32 all=(1u<<N)-1; i64 tot=0; // S[b]=set of a such that (a,b) can be the last two elements of x
      function<void(int,int,const St&)> go=[&](int len,int used,const St&P){ if(mm-__builtin_popcount(used)>W-len) return; if(len==W){ tot++; return; }
        for(int t=0;t<mm;t++){ int y=yv[t]; u32 lo=(1u<<y)-1,eq=1u<<y,hi=all&~(lo|eq); St Q{}; bool any=false; for(int b=0;b<N;b++){ u32 a=P[b]; if(!a) continue; u32 cs=0; if(b==y){ if(a&eq) cs=all; if(a&lo) cs|=hi|eq; if(a&hi) cs|=lo|eq; } else { u32 same=b<y?lo:hi,opp=b<y?hi:lo; (void)same; if(a&eq) cs|=opp|eq; if(a&opp) cs|=eq; } if(ne) cs&=~(1u<<b); while(cs){ int c=__builtin_ctz(cs); cs&=cs-1; Q[c]|=1u<<b; any=true; } }
          if(any) go(len+1,used|1<<t,Q); } }; go(0,0,S); return tot; };
  A=build<vector<int>,VecHash>(-1,{{vector<int>{0},1}},[&](const vector<int>&g,auto emit){ vector<int> h=g; h.back()=min(T,h.back()+1); emit(h,1); if((int)g.size()<=W){ h=g; h.push_back(0); emit(h,1); } },[&](const vector<int>&g)->i64{ return count(g); }); return true; }
// The claims for polynomials carry initial values a(n)=v also for n beyond the published terms. They are compared here with the automaton itself, exactly: modulo primes whose product exceeds twice a proved bound for both sides.
// A value that agrees is removed from the claim (it is proved); a value that does not agree stays, and is printed on stderr.
static void checkVals(Spec&s,const Automaton&A0){ if(A0.overflow) return; long mx=-1; long double lb=0; for(auto&c:s.claims) for(auto&v:c.vals){ if(v.first-s.offset>=(long)s.terms.size()) mx=max(mx,v.first); lb=max(lb,strlog2(v.second)); } if(mx<0) return; Automaton A=reduced(A0); if(!A.size()) return;
  long cnt=mx-A.n0+1; { size_t d=A.size(); vector<long double> x(d),y(d); for(size_t i=0;i<d;i++) x[i]=A.fin[i]; long double ss=0; for(auto t:A.start) ss+=t; for(long n=0;n<cnt;n++){ long double m=1; for(auto t:x) m=max(m,t); lb=max(lb,log2l(m)+log2l(max(1.0L,ss))); for(size_t i=0;i<d;i++){ long double t=0; for(auto&e:A.M[i]) t+=(long double)e.second*x[e.first]; y[i]=t; } x.swap(y); } }
  int K=(int)ceill((lb+10)/60.99L)+1; auto P=primes(K); vector<vector<u64>> T; for(auto p:P) T.push_back(termsmod(A,cnt,p));
  for(auto&c:s.claims){ vector<pair<long,string>> keep; for(auto&v:c.vals){ long i=v.first-s.offset; if(i>=0&&i<(long)s.terms.size()){ keep.push_back(v); continue; } bool ok=v.first>=A.n0; for(int t=0;t<K&&ok;t++) if(T[t][v.first-A.n0]!=strmod(v.second,P[t])) ok=false; if(!ok){ keep.push_back(v); cerr<<s.id<<": initial value of the claim at n="<<v.first<<" is wrong\n"; } } c.vals=keep; } }
// CORRECTED CLAIMS (environment variable FIX=1, output goes to a separate file): the published claims of A217632 and A220387 are false for the first n they cover and are proved here from a later n on;
// for A222434 the published formula is false; the recurrence of smallest order (Berlekamp-Massey modulo a prime, small signed coefficients) is proved instead.
static vector<string> minimalRecurrenceS(const Automaton&A0,long skip){ Automaton A=reduced(A0); u64 p=primes(1)[0]; int cnt=2*(int)A.size()+10+skip; auto t=termsmod(A,cnt,p); vector<u64> a(t.begin()+skip,t.end()),C{1},B{1}; int L=0,m=1; u64 b=1;
  for(size_t n=0;n<a.size();n++){ u64 d=a[n]; for(int i=1;i<=L;i++) if(i<(int)C.size()) d=(d+mulm(C[i],a[n-i],p))%p; if(!d){m++;continue;} vector<u64> T=C; u64 f=mulm(d,powm(b,p-2,p),p); if(C.size()<B.size()+m) C.resize(B.size()+m,0); for(size_t i=0;i<B.size();i++) C[i+m]=(C[i+m]+p-mulm(f,B[i],p))%p; if(2*L<=(int)n){ L=n+1-L; B=T; b=d; m=1; } else m++; }
  vector<string> r; for(int i=1;i<=L;i++){ u64 c=i<(int)C.size()?(p-C[i])%p:0; r.push_back(c>p/2?"-"+to_string(p-c):to_string(c)); } return r; }
static void fixClaims(Spec&s,const Automaton&A){ if(s.id=="A217632") s.claims[0].N=12; else if(s.id=="A220387") s.claims[0].N=24; else if(s.id=="A222434"){ Claim c; c.c=minimalRecurrenceS(A,1); c.N=1+(long)c.c.size(); s.claims={c}; cerr<<s.id<<" minimal recurrence of order "<<c.c.size()<<" for n>="<<c.N<<":"; for(auto&x:c.c) cerr<<" "<<x; cerr<<"\n"; } }
int main(int argc,char**argv){ 
  return runAll(argc,argv,"min_max_images",[](const Spec&s,const string&name,Automaton&A)->bool{
  bool ok=hillLabels(s,name,A)||localMaps(s,name,A)||eastSouth(s,name,A)||median1D(s,name,A)||minOrMax(s,name,A)||trailing(s,name,A)||occupancy(s,name,A)||lineMoves(s,name,A)||medianFixed(s,name,A);
  if(ok) checkVals(const_cast<Spec&>(s),A); if(ok&&getenv("FIX")) fixClaims(const_cast<Spec&>(s),A); return ok; }); }
