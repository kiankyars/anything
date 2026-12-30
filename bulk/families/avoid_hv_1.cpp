// Slice avoid_hv_1: arrays that avoid given patterns of THREE CONSECUTIVE cells along rows, columns and (sometimes) diagonals.
//
// ONE automaton serves all templates of the slice. Input of the automaton: four sets of forbidden triples of values
//   H  read left to right in a row,  V  read top to bottom in a column,
//   D  read from nw to se: (i,j),(i+1,j+1),(i+2,j+2),   A  read from ne to sw: (i,j),(i+1,j-1),(i+2,j-2),
// an alphabet 0..q-1, a fixed width k, and "rows = n + shift". The array is built row by row.
//
// STATE after some rows: for every column j a pair (b_j, F_j), where
//   F_j = set of the values that the NEXT row must not have in column j, because they would complete a forbidden triple in V, D or A
//         whose first two cells lie in the last two rows;
//   b_j = the value of the last row in column j, replaced by the smallest value b' that has the same effect later on, i.e. b' and b_j have
//         the same set {d : (b',c,d) in V} for each c not in F_j, the same set {d : (b',c,d) in D} for each c not in F_{j+1} (if column j+2
//         exists), and the same set {d : (b',c,d) in A} for each c not in F_{j-1} (if column j-2 exists).
// A new row c is allowed iff no three consecutive cells of c are in H and c_j is not in F_j for every j. The new sets are
//   F'_j = {d : (b_j,c_j,d) in V} + {d : (b_{j-2},c_{j-1},d) in D} + {d : (b_{j+2},c_{j+1},d) in A}.
// So the set of possible continuations depends on the state only, and every array corresponds to exactly one path: each triple of consecutive
// cells in a column or diagonal is tested exactly when its third cell is written, each horizontal triple when its row is written.
// Start: one row (F empty), i.e. n0 = 1 - shift. Every state may stop (fin = 1), since no rule asks for a continuation.
// Shape "K X n" (K rows, n columns): transpose the array. Then H and V change places, the nw-se direction keeps its reading direction, and
// a triple read from ne to sw is read in the opposite direction, so A is reversed.
//
// TEMPLATES (names must match completely, otherwise no model is given):
//  T1 "(n+c)XK binary arrays avoiding patterns abc and def in rows, columns [and nw-to-se diagonals]"   rows = n+c; H=V[=D]={abc,def}
//  T2 "nXK / KXn 0..m arrays avoiding a b c [and d e f] horizontally and g h i [and j k l] vertically"   H, V as listed
//  T3 "nXK / KXn 0..m arrays avoiding the pattern(s) P [or Q] in any row, column[, diagonal, antidiagonal]"  P may contain z, z+1, z-2, ...:
//     all triples obtained by letting z run through the integers with all three entries in 0..m
//  T4 "nXK 0..m arrays avoiding the pattern P horizontally and Q vertically"
//
// OTHER FILES in this directory (not needed for the proofs of the 343 recurrences / polynomials of the slice):
//  verify.cpp       independent program (no shared code, states = last two full lines): terms and recurrences modulo two other numbers
//  exact_sample.py  exact big-integer certificates on the unmerged automaton; all 343 were run
//  extra.py         the other published statements (g.f.s, closed forms), deduced exactly from the proved recurrences -> extra.jsonl
#include "../tm.hpp"
typedef array<int,3> Tri;
// parse "0 1 0", "001", "z z+1 z", joined by "and"/"or", into the set of forbidden triples over 0..q-1
static bool parsePatterns(const string&txt,int q,set<Tri>&out){
  static const regex sep("\\s+(?:and|or)\\s+"); vector<string> parts(sregex_token_iterator(txt.begin(),txt.end(),sep,-1),sregex_token_iterator());
  for(auto p:parts){ smatch m; static const regex d3("^\\s*(\\d)\\s*(\\d)\\s*(\\d)\\s*$"), z3("^\\s*(z(?:[+-]\\d)?)\\s+(z(?:[+-]\\d)?)\\s+(z(?:[+-]\\d)?)\\s*$");
    if(regex_match(p,m,d3)){ Tri t={stoi(m[1]),stoi(m[2]),stoi(m[3])}; for(int x:t) if(x>=q) return false; out.insert(t); }
    else if(regex_match(p,m,z3)){ int off[3]; for(int i=0;i<3;i++){ string s=m[i+1]; off[i]=s.size()==1?0:stoi(s.substr(1)); } for(int z=-9;z<20;z++){ Tri t={z+off[0],z+off[1],z+off[2]}; bool ok=true; for(int x:t) ok&=x>=0&&x<q; if(ok) out.insert(t); } }
    else return false; }
  return !parts.empty(); }
struct Problem{ int q,k; long shift; set<Tri> H,V,D,A; };
static bool parseName(const string&name0,Problem&P){
  string name=name0; while(!name.empty()&&(name.back()=='.'||name.back()==' ')) name.pop_back();
  static const regex top("^Number of (?:\\(n\\+(\\d+)\\) ?X ?(\\d+)|n ?X ?(\\d+)|(\\d+) ?X ?n) (binary|0\\.\\.(\\d+)) arrays avoiding (.*)$"); smatch m; if(!regex_match(name,m,top)) return false;
  bool tr=m[4].matched; P.shift=m[1].matched?stol(m[1]):0; P.k=stoi(m[1].matched?m[2]:tr?m[4]:m[3]); P.q=m[5]=="binary"?2:stoi(m[6])+1; string r=m[7]; smatch w;
  static const string pat="((?:(?:\\d ?\\d ?\\d|z(?:[+-]\\d)? z(?:[+-]\\d)? z(?:[+-]\\d)?)(?: and | or )?)+)";
  static const regex hv("^(?:the patterns? )?"+pat+" horizontally and "+pat+" vertically$");
  static const regex lines("^(?:the )?patterns? "+pat+" in (?:any )?(rows and columns|rows, columns and nw-to-se diagonals|row or column|row, column or nw-to-se diagonal|row, column or nw-se diagonal|row, column, nw-to-se diagonal or ne-to-sw antidiagonal|row, column, diagonal or antidiagonal)$");
  if(regex_match(r,w,hv)){ if(!parsePatterns(w[1],P.q,P.H)||!parsePatterns(w[2],P.q,P.V)) return false; }
  else if(regex_match(r,w,lines)){ set<Tri> S; if(!parsePatterns(w[1],P.q,S)) return false; string d=w[2]; P.H=P.V=S;
    if(d.find("nw-")!=string::npos||d.find(", diagonal")!=string::npos) P.D=S; if(d.find("antidiagonal")!=string::npos) P.A=S;
    if(d=="row, column, diagonal or antidiagonal") for(auto t:S) if(!S.count({t[2],t[1],t[0]})) return false; } // reading direction of the diagonals is not stated: only accept sets that are symmetric
  else return false;
  if(tr){ swap(P.H,P.V); set<Tri> R; for(auto t:P.A) R.insert({t[2],t[1],t[0]}); P.A=R; }
  return P.q>=2&&P.q<=4&&P.k>=1; }
static bool makeAutomaton(const Problem&P,Automaton&A,size_t maxStates){
  const int q=P.q,k=P.k; const int full=(1<<q)-1; if(k*(q+2)>62) return false;
  vector<int> h(q*q,0),v(q*q,0),dd(q*q,0),aa(q*q,0); auto fillm=[&](const set<Tri>&S,vector<int>&t){ for(auto&x:S) t[x[0]*q+x[1]]|=1<<x[2]; }; fillm(P.H,h); fillm(P.V,v); fillm(P.D,dd); fillm(P.A,aa); // masks of forbidden third values
  const int B=q+2; // bits per column: q bits F_j, 2 bits b_j
  // eq?[F][b] = set of the values b2 with the same effect as b on every second value c outside F
  auto eqTable=[&](const vector<int>&t){ vector<int> e((1<<q)*q,0); for(int F=0;F<=full;F++) for(int b=0;b<q;b++) for(int b2=0;b2<q;b2++){ bool same=true; for(int c=0;c<q;c++) if(!(F>>c&1)) same&=t[b*q+c]==t[b2*q+c]; if(same) e[F*q+b]|=1<<b2; } return e; };
  const vector<int> eqV=eqTable(v),eqD=eqTable(dd),eqA=eqTable(aa);
  auto pack=[&](const int*b,const int*F){ u64 key=0; for(int j=0;j<k;j++){ int e=eqV[F[j]*q+b[j]]; if(j+2<k) e&=eqD[F[j+1]*q+b[j]]; if(j>=2) e&=eqA[F[j-1]*q+b[j]]; key|=(u64)(F[j]|(__builtin_ctz(e)<<q))<<(B*j); } return key; };
  vector<pair<u64,i64>> st; vector<int> c(k); int F0[64]={0}; 
  function<void(int,const int*,const function<void()>&)> rows=[&](int j,const int*F,const function<void()>&f){ if(j==k){ f(); return; } for(int x=0;x<q;x++){ if(F[j]>>x&1) continue; if(j>=2&&(h[c[j-2]*q+c[j-1]]>>x&1)) continue; c[j]=x; rows(j+1,F,f); } };
  rows(0,F0,[&](){ st.push_back({pack(c.data(),F0),1}); });
  A=build<u64,hash<u64>>(1-P.shift,st,[&](u64 key,auto emit){ int b[64],F[64],G[64]; for(int j=0;j<k;j++){ int x=key>>(B*j); F[j]=x&full; b[j]=(x>>q)&3; }
    rows(0,F,[&](){ for(int j=0;j<k;j++){ int g=v[b[j]*q+c[j]]; if(j>=2) g|=dd[b[j-2]*q+c[j-1]]; if(j+2<k) g|=aa[b[j+2]*q+c[j+1]]; G[j]=g; } emit(pack(c.data(),G),1); }); },
    [&](u64)->i64{ return 1; },maxStates);
  return true; }
#ifndef NO_MAIN
int main(int argc,char**argv){ return runAll(argc,argv,"avoid_hv",[](const Spec&s,const string&name,Automaton&A)->bool{ Problem P; if(!parseName(name,P)) return false; return makeAutomaton(P,A,3000000); }); }
#endif
