// new_values_3.cpp - models for the slice new_values_3 (R. H. Hardin arrays "... with new values introduced in order 0..q-1").
// Shapes: "n X k" (time = rows) and "k X n" (time = columns; then every offset (a,b) becomes (b,a)).
// ONE STEP of the automaton = one new line (row or column) of k cells; a state has seen t complete lines, n0 = 0 (empty array).
// "New values introduced in order 0..q-1": all rules of this slice are invariant under permuting the q values, so the arrays with
//   ordered first occurrences are exactly one representative per orbit of the symmetric group, for EVERY reading order (rows first or
//   columns first). Hence we may scan in the time direction: a cell may take a value v <= u, where u = number of values used so far
//   (v = u means: a new value). For the same reason states that differ by a permutation of the used values have the same number of
//   completions and are merged (canonical representative = smallest key).
#include "../tm.hpp"
static bool shape(const string&name,bool&trans,int&k,int&q){ static const regex rx("^Number of (?:(\\d+)[ _]?X[ _]?n|n[ _]?X[ _]?(\\d+)) +0\\.\\.(\\d) arrays with "); smatch m; if(!regex_search(name,m,rx)) return false; trans=m[1].matched; k=stoi(trans?m[1]:m[2]); q=stoi(m[3])+1; return q>=2&&q<=3&&k>=1&&k<=9; }
static vector<pair<int,int>> offsets(const string&name,bool trans){ static const regex rx("\\((-?\\d+),(-?\\d+)\\)"); vector<pair<int,int>> r; for(sregex_iterator i(name.begin(),name.end(),rx),e;i!=e;++i){ int a=stoi((*i)[1]),b=stoi((*i)[2]); if(trans) swap(a,b); r.push_back({a,b}); } return r; }
static vector<vector<int>> permsOf(int u,int q){ vector<int> p(q); iota(p.begin(),p.end(),0); vector<vector<int>> r; do{ bool ok=true; for(int i=u;i<q;i++) ok&=p[i]==i; if(ok) r.push_back(p); }while(next_permutation(p.begin(),p.end())); return r; }

// ---------------------------------------------------------------------------------------------------------------------------------
// TEMPLATE A: "no element equal to any value at offset (a,b) (c,d) or (e,f)":  x[i][j] != x[i+a][j+b] whenever both cells exist.
//   The relation is symmetric, so each offset is written with a<0, or a=0 and b<0 (|a|<=2).
//   State = (F1,F2,u): F1[c] = set of values forbidden for column c of the next line by the lines already seen, F2[c] = set of values
//   forbidden for column c of the line after the next one, u = number of values used. This is all the future needs to know.
static bool modelA(const Spec&s,const string&name,Automaton&A){ bool tr; int k,q; if(!shape(name,tr,k,q)) return false;
  static const regex rx("^Number of [0-9nX _]+ 0\\.\\.\\d arrays with no element equal to any value at offset (?:\\(-?\\d+,-?\\d+\\) )+or \\(-?\\d+,-?\\d+\\) and new values introduced in order 0\\.\\.(\\d)\\.?$"); smatch m; if(!regex_match(name,m,rx)||stoi(m[1])!=q-1) return false;
  auto of=offsets(name,tr); for(auto&o:of){ if(o.first>0||(o.first==0&&o.second>0)){ o.first=-o.first; o.second=-o.second; } if(o.first<-2||(o.first==0&&o.second==0)) return false; }
  // key: 3 bits per set, F1 in bits 0.., F2 in bits 3k.., u in the top
  if(6*k+2>64) return false; vector<vector<vector<int>>> P(q+1); for(int u=0;u<=q;u++) P[u]=permsOf(u,q);
  auto pset=[](int S,const vector<int>&p){ int t=0; for(size_t i=0;i<p.size();i++) if(S>>i&1) t|=1<<p[i]; return t; };
  auto canon=[&](const vector<int>&F1,const vector<int>&F2,int u){ u64 best=~0ull; for(auto&p:P[u]){ u64 key=0; for(int c=0;c<k;c++){ key|=(u64)pset(F1[c],p)<<(3*c); key|=(u64)pset(F2[c],p)<<(3*(k+c)); } best=min(best,key); } return best|((u64)u<<(6*k)); };
  vector<int> Z(k,0);
  A=build<u64,hash<u64>>(0,{{canon(Z,Z,0),1}},[&](u64 key,auto emit){ int u0=key>>(6*k); vector<int> f1(k),f2(k),row(k); for(int c=0;c<k;c++){ f1[c]=key>>(3*c)&7; f2[c]=key>>(3*(k+c))&7; }
      function<void(int,int)> rec=[&](int c,int u){ if(c==k){ vector<int> g1=f2,g2(k,0); for(auto&o:of) if(o.first<0) for(int d=0;d<k;d++){ int e=d+o.second; if(e>=0&&e<k) (o.first==-1?g1:g2)[d]|=1<<row[e]; } emit(canon(g1,g2,u),1); return; }
        for(int v=0;v<=min(u,q-1);v++){ if(f1[c]>>v&1) continue; bool ok=true; for(auto&o:of) if(o.first==0&&c+o.second>=0&&row[c+o.second]==v) ok=false; if(!ok) continue; row[c]=v; rec(c+1,max(u,v+1)); } };
      rec(0,u0); },[&](u64)->i64{ return 1; },1500000);
  return true; }

// ---------------------------------------------------------------------------------------------------------------------------------
// TEMPLATE B: "every element equal to some element at offset (..) .. both plus 1 mod 3 and minus 1 mod 3": every element x has, among the
//   cells at the listed offsets, at least one cell with value x+1 mod 3 and at least one with value x-1 mod 3, i.e. both other values.
//   State = (values of the last line, for each of its cells the set of values still missing after looking at the line before and at its
//   own line, u). A missing value must then be supplied by the next line; at the end nothing may be missing.
static bool modelB(const Spec&s,const string&name,Automaton&A){ bool tr; int k,q; if(!shape(name,tr,k,q)||q!=3) return false;
  static const regex rx("^Number of [0-9nX _]+ 0\\.\\.2 arrays with every element equal to some element at offset (?:\\(-?\\d+,-?\\d+\\) )+or \\(-?\\d+,-?\\d+\\) both plus 1 mod 3 and minus 1 mod 3, with new values introduced in order 0\\.\\.2\\.?$"); if(!regex_match(name,rx)) return false;
  auto of=offsets(name,tr); for(auto&o:of) if(abs(o.first)>1) return false; if(5*k+2>64) return false; vector<vector<vector<int>>> P(q+1); for(int u=0;u<=q;u++) P[u]=permsOf(u,q);
  auto pset=[](int S,const vector<int>&p){ int t=0; for(size_t i=0;i<p.size();i++) if(S>>i&1) t|=1<<p[i]; return t; };
  auto canon=[&](const vector<int>&row,const vector<int>&mis,int u){ u64 best=~0ull; for(auto&p:P[u]){ u64 key=0; for(int c=0;c<k;c++) key|=((u64)p[row[c]]|(u64)pset(mis[c],p)<<2)<<(5*c); best=min(best,key); } return best|((u64)u<<(5*k)); };
  auto go=[&](bool first,const vector<int>&old,const vector<int>&mo,int u0,auto emit){ vector<int> row(k);
    function<void(int,int)> rec=[&](int c,int u){ if(c==k){ if(!first) for(int d=0;d<k;d++){ int S=mo[d]; for(auto&o:of) if(o.first==1&&d+o.second>=0&&d+o.second<k) S&=~(1<<row[d+o.second]); if(S) return; }
        vector<int> mis(k); for(int d=0;d<k;d++){ int S=7&~(1<<row[d]); for(auto&o:of){ int e=d+o.second; if(e<0||e>=k) continue; if(o.first==0) S&=~(1<<row[e]); else if(o.first==-1&&!first) S&=~(1<<old[e]); } mis[d]=S; } emit(canon(row,mis,u),1); return; }
      for(int v=0;v<=min(u,q-1);v++){ row[c]=v; rec(c+1,max(u,v+1)); } }; rec(0,u0); };
  u64 E=~0ull; A=build<u64,hash<u64>>(0,{{E,1}},[&](u64 key,auto emit){ vector<int> old(k,0),mo(k,0); if(key==E){ go(true,old,mo,0,emit); return; } for(int c=0;c<k;c++){ old[c]=key>>(5*c)&3; mo[c]=key>>(5*c+2)&7; } go(false,old,mo,key>>(5*k),emit); },
    [&](u64 key)->i64{ if(key==E) return 1; for(int c=0;c<k;c++) if(key>>(5*c+2)&7) return 0; return 1; },1500000);
  return true; }

// ---------------------------------------------------------------------------------------------------------------------------------
// TEMPLATE C: "no element equal|unequal to {a strict majority of | more than K of} its {king-move | horizontal, vertical, ...} neighbors
//   [, with the exception of exactly one|two element(s),]": for a cell let N = number of its neighbours inside the array and
//   c = number of these with a value equal (unequal) to its own. The cell is BAD if 2c > N (strict majority), or c > K. The array is
//   counted if exactly E cells are bad (E = 0, 1, 2).
//   State = (values of the last line up to renaming, for each of its cells a class of the count c so far (line before and own line),
//   number of cells already known to be bad, u, "last line is the first line" flag). Two counts are in the same class if they give the
//   same answer to "bad?" for every possible number of further hits from the next line and also if there is no next line.
static bool modelC(const Spec&s,const string&name,Automaton&A){ bool tr; int k,q; if(!shape(name,tr,k,q)) return false;
  static const regex rx("^Number of [0-9nX _]+ 0\\.\\.\\d arrays with no element (equal|unequal) to (a strict majority|more than one|more than two|more than three|more than four) of its (king-move|horizontal and vertical|horizontal and antidiagonal|horizontal, vertical and antidiagonal|horizontal, diagonal and antidiagonal|horizontal, diagonal or antidiagonal) neighbors(?:, with the exception of exactly (one element|two elements))?,?(?: and)? with new values introduced in order 0 sequentially upwards\\.?$");
  smatch m; if(!regex_match(name,m,rx)) return false; bool eq=m[1]=="equal"; string t=m[2]; int K=t=="a strict majority"?-1:t=="more than one"?1:t=="more than two"?2:t=="more than three"?3:4; int E=!m[4].matched?0:m[4]=="one element"?1:2; string adj=m[3];
  vector<pair<int,int>> nb; auto add=[&](int a,int b){ if(tr) swap(a,b); nb.push_back({a,b}); nb.push_back({-a,-b}); }; bool king=adj=="king-move";
  if(king||adj.find("horizontal")!=string::npos) add(0,1); if(king||adj.find("vertical")!=string::npos) add(1,0); if(king||adj.find(" diagonal")!=string::npos) add(1,1); if(king||adj.find("antidiagonal")!=string::npos) add(1,-1);
  if(5*k+5>64) return false; const int DEAD=7;
  // for a line that is first or not: number of neighbours above+beside, below, and the class table
  vector<int> B(k,0),S[2]; S[0].assign(k,0); S[1].assign(k,0); for(int c=0;c<k;c++) for(auto&o:nb){ int e=c+o.second; if(e<0||e>=k) continue; if(o.first==1) B[c]++; else { S[0][c]++; if(o.first==0) S[1][c]++; } } // S[1]: first line, nothing above
  auto bad=[&](int c,int N){ return K<0?2*c>N:c>K; };
  // cls[f][c][x]: class of count x in column c (f = first line). DEAD = surely bad in every case: counted at once, then ignored.  SAFE = 6: never bad.
  const int SAFE=6; vector<array<int,8>> cls[2]; for(int f=0;f<2;f++){ cls[f].resize(k); for(int c=0;c<k;c++) for(int x=0;x<8;x++){ auto sig=[&](int y){ int g=bad(y,S[f][c]); for(int b=0;b<=B[c];b++) g=2*g+bad(y+b,S[f][c]+B[c]); return g; }; int g=sig(x); if(g==0) cls[f][c][x]=SAFE; else if(g==(1<<(B[c]+2))-1) cls[f][c][x]=DEAD; else { int y=0; while(sig(y)!=g) y++; if(y>5) throw 1; cls[f][c][x]=y; } } }
  // finalAt[c]: cells of the old line whose last lower neighbour is in column c (c=-1 -> index 0)
  vector<vector<int>> finalAt(k+1); for(int c=0;c<k;c++){ int l=-1; for(auto&o:nb) if(o.first==1&&c+o.second>=0&&c+o.second<k) l=max(l,c+o.second); finalAt[l+1].push_back(c); }
  auto go=[&](bool first,const vector<int>&old,const vector<int>&oc,bool oldFirst,int e0,int u0,auto emit){ vector<int> row(k);
    auto closeOld=[&](int idx)->int{ if(first) return 0; int r=0; for(int c:finalAt[idx]) if(oc[c]<SAFE){ int x=oc[c]; for(auto&o:nb) if(o.first==1&&c+o.second>=0&&c+o.second<k) x+=(row[c+o.second]==old[c])==eq; r+=bad(x,S[oldFirst][c]+B[c]); } return r; };
    function<void(int,int,int)> rec=[&](int c,int u,int e){ if(e>E) return; if(c==k){ u64 key=0; int lab[4]={-1,-1,-1,-1},nl=0;
        for(int d=0;d<k;d++){ int x=0; for(auto&o:nb){ int g=d+o.second; if(g<0||g>=k) continue; if(o.first==0) x+=(row[g]==row[d])==eq; else if(o.first==-1&&!first) x+=(old[g]==row[d])==eq; } int z=cls[first][d][x]; if(z==DEAD){ e++; z=SAFE; if(e>E) return; } if(lab[row[d]]<0) lab[row[d]]=nl++; key|=((u64)lab[row[d]]|(u64)z<<2)<<(5*d); }
        key|=((u64)e|(u64)u<<2|(u64)(first&&K<0)<<4)<<(5*k); emit(key,1); return; }
      for(int v=0;v<=min(u,q-1);v++){ row[c]=v; rec(c+1,max(u,v+1),e+closeOld(c+1)); } }; rec(0,u0,e0+closeOld(0)); };
  u64 EMPTY=~0ull; A=build<u64,hash<u64>>(0,{{EMPTY,1}},[&](u64 key,auto emit){ vector<int> old(k,0),oc(k,0); if(key==EMPTY){ go(true,old,oc,false,0,0,emit); return; } for(int c=0;c<k;c++){ old[c]=key>>(5*c)&3; oc[c]=key>>(5*c+2)&7; } int h=key>>(5*k); go(false,old,oc,h>>4&1,h&3,h>>2&3,emit); },
    [&](u64 key)->i64{ if(key==EMPTY) return E==0; int h=key>>(5*k),e=h&3; bool f=h>>4&1; for(int c=0;c<k;c++){ int z=key>>(5*c+2)&7; if(z<SAFE&&bad(z,S[f][c])) e++; } return e==E; },1500000);
  return true; }

int main(int argc,char**argv){ return runAll(argc,argv,"new_values_3",[](const Spec&s,const string&name,Automaton&A)->bool{ return modelA(s,name,A)||modelB(s,name,A)||modelC(s,name,A); }); }
