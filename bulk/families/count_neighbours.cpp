// count_neighbours.cpp - slice "count_neighbours" (303 sequences of R. H. Hardin).
// Every name has the form
//   "Number of n X k (or k X n)  0..4 (or integer) arrays with each element x equal to the number of its <directions> neighbors y with R(x,y)".
// ONE MODEL FOR ALL TEMPLATES. What changes from template to template is only the relation R(x,y) = "neighbour y is counted by element x":
//   T1  "each element x equal to the number [of] its horizontal and vertical neighbors equal to a0,a1,a2,a3,a4 for x=0,1,2,3,4":  R(x,y) = (y == a_x)
//       (OEIS comment in the entries: "Every 0 is next to 0 a0's, every 1 is next to 1 a1's, ...")
//   T2  "... neighbors equal to c" : y == c            T3  "... zero neighbors" : y == 0
//   T4  "... neighbors equal to itself" : y == x       T5  "... unequal to itself", "... not equal to itself" : y != x
//   T6  "... less than itself" : y < x                 T7  "... less than or equal to itself" : y <= x
//   T8  "... within one of itself" : |y-x| <= 1        T9  "... differing from itself by exactly one" : |y-x| == 1
//   T10 "... exactly one smaller than itself" : y == x-1
// and the set of directions. A direction is a pair of opposite steps: horizontal +-(0,1), vertical +-(1,0), diagonal +-(1,1), antidiagonal +-(1,-1)
// (row, column). For "k X n" (k rows, n columns) the array is transposed, i.e. the two coordinates of each step are exchanged; n is always the number of steps.
// VALUES. An element is a number of neighbours, so it lies in 0..2*(number of directions). Hence "integer arrays" are finite in number, and "0..4" is no
// restriction for the two directions horizontal and vertical. The code uses the values 0..min(bound in the name, 2*#directions).
// STATE after n rows: for each of the k cells of the last row the pair (x, r): x = its value, r = how many counted neighbours it still needs, i.e.
// x minus the number of its neighbours y in the rows so far with R(x,y). All steps of the allowed directions go at most one row down, so
//   * a cell above the last row has all its neighbours: its condition was tested (r = 0) in the step that placed the row below it;
//   * the future sees a cell of the last row only by the numbers R(x,y), R(y,x) for the new neighbours y, and by r.
// So the arrays with n rows which satisfy the condition in the rows 1..n-1 and are in state s correspond one to one to the paths of length n from the
// state "no row yet" to s (before merging). a(n) counts the paths which end with r = 0 in all cells. The state "no row yet" belongs to n = 0 (a(0) = 1, the empty array).
// MERGING. (x,r) and (x',r) are exchanged for one representative if for each y that is still possible below (R(x,y)=1 needs r >= 1; R(x,y)=0 needs r <= f-1,
// f = number of neighbours of this cell in the next row) the same y are possible and R(x,y) = R(x',y) and R(y,x) = R(y,x'); if f = 0, r must be 0 and the cell is forgotten.
// This keeps, for every future, the number of completions: a y that is impossible for (r,f) stays impossible while the f neighbours are placed one by one
// (r = 0 stays 0; r = f means that every one of them must be counted), so only y with equal R-values for x and x' ever occur. Numbers r > f or r < 0 are dead and are cut at once.
// RESULT: 303 of 303 names understood, all published terms (13 to 42 per sequence) reproduced, 302 claims proved from the first index where they can be applied
// (or from the printed "for n>..."). The exception is A196726 (n X 5, map 2,1,4,0,3): the printed recurrence of order 80 has no range, so it starts at n = 81, where
// it gives a(81) + 1344; it is proved for all n > 81 (minimal order is 81 with last coefficient 0). The published b-file (n = 1..200) shows the same single failure.
// CHECKS in check/: exact_check.py (all recurrences and the 93 published g.f. again, exact integers, Cayley-Hamilton; the g.f. of A197274 lacks a factor x),
// closed_forms.py (A265987, A265989, A196700), independent_dp.py (second implementation without merging, own name parser: 12573 terms agree), reparse.py (claims re-read from the entries).
#include "../tm.hpp"
struct Rule { int k=0,q=0; bool H=false; vector<int> F; bool R[10][10]={}; bool ok=false; bool transposedShape=false; };
// F: column shifts dj of the neighbours in the next row, (i,j) ~ (i+1,j+dj). H: left and right neighbours in the same row.
static Rule parseName(const string&name){ Rule u;
  static const regex rx("^Number of (?:(\\d+) ?X ?n|n ?X ?(\\d+)) (0\\.\\.(\\d)|integer) arrays with each element (x )?equal to the number (?:of )?(?:its )?((?:horizontal|vertical|diagonal|antidiagonal)(?:(?:, | and )(?:horizontal|vertical|diagonal|antidiagonal))*) (.*?)\\.?$");
  smatch m; if(!regex_match(name,m,rx)) return u; u.transposedShape=m[1].matched; u.k=stoi(u.transposedShape?m[1]:m[2]); if(u.k<1||u.k>9) return u;
  string adj=m[6],rel=m[7]; bool hasx=m[5].matched; set<string> dirs; { static const regex w("[a-z]+"); for(sregex_iterator i(adj.begin(),adj.end(),w),e;i!=e;++i){ string s=i->str(); if(s=="and") continue; if(!dirs.insert(s).second) return u; } }
  auto addStep=[&](int a,int b){ if(u.transposedShape) swap(a,b); if(a<0||(a==0&&b<0)){a=-a;b=-b;} if(a==0) u.H=true; else u.F.push_back(b); };
  if(dirs.count("horizontal")) addStep(0,1); if(dirs.count("vertical")) addStep(1,0); if(dirs.count("diagonal")) addStep(1,1); if(dirs.count("antidiagonal")) addStep(1,-1);
  sort(u.F.begin(),u.F.end()); u.q=2*(int)dirs.size(); if(m[4].matched) u.q=min(u.q,stoi(m[4]));
  function<bool(int,int)> f; vector<int> a; smatch t; static const regex rmap("^neighbors equal to ([0-9,]+) for x=([0-9,]+)$"), rconst("^neighbors equal to (\\d+)$");
  if(regex_match(rel,t,rmap)){ if(!hasx) return u; auto A=splits(t[1],','),X=splits(t[2],','); if(A.size()!=X.size()||(int)A.size()<=u.q) return u; for(size_t i=0;i<X.size();i++) if(stoi(X[i])!=(int)i) return u; for(auto&s:A) a.push_back(stoi(s)); f=[a](int x,int y){ return y==a[x]; }; }
  else if(hasx) return u;
  else if(regex_match(rel,t,rconst)){ int c=stoi(t[1]); f=[c](int,int y){ return y==c; }; }
  else if(rel=="zero neighbors") f=[](int,int y){ return y==0; };
  else if(rel=="neighbors equal to itself") f=[](int x,int y){ return y==x; };
  else if(rel=="neighbors unequal to itself"||rel=="neighbors not equal to itself") f=[](int x,int y){ return y!=x; };
  else if(rel=="neighbors less than itself") f=[](int x,int y){ return y<x; };
  else if(rel=="neighbors less than or equal to itself") f=[](int x,int y){ return y<=x; };
  else if(rel=="neighbors within one of itself") f=[](int x,int y){ return abs(y-x)<=1; };
  else if(rel=="neighbors differing from itself by exactly one") f=[](int x,int y){ return abs(y-x)==1; };
  else if(rel=="neighbors exactly one smaller than itself") f=[](int x,int y){ return y==x-1; };
  else return u;
  for(int x=0;x<=u.q;x++) for(int y=0;y<=u.q;y++) u.R[x][y]=f(x,y); u.ok=true; return u; }
static const u64 EMPTY=1ull<<62; // the state "no row yet"
struct Scan { const Rule&u; int k,q; int fut[10]; int canon[10][10][4]; // canon[f][x][r] = representative (x' + 16 r); f = number of neighbours in the next row
  Scan(const Rule&u_):u(u_),k(u_.k),q(u_.q){ for(int j=0;j<k;j++){ fut[j]=0; for(int d:u.F) if(j+d>=0&&j+d<k) fut[j]++; }
    for(int f=0;f<=3;f++) for(int r=0;r<=f;r++){ map<vector<int>,int> rep; for(int x=0;x<=q;x++){ vector<int> sig; if(f>0) for(int y=0;y<=q;y++){ bool can=u.R[x][y]?r>=1:r<=f-1; sig.push_back(can?1+2*u.R[x][y]+u.R[y][x]:0); } canon[f][x][r]=rep.emplace(sig,x+16*r).first->second; } } }
  // all rows that can follow the state "key"
  template<class Emit> void next(u64 key,Emit&&emit) const { int ox[10],orem[10],oleft[10],nx[10],nr[10]; bool first=key==EMPTY; for(int j=0;j<k&&!first;j++){ int c=key>>(6*j)&63; ox[j]=c&15; orem[j]=c>>4; oleft[j]=fut[j]; }
    auto rec=[&](auto&&self,int j)->void{ if(j==k){ u64 t=0; for(int i=0;i<k;i++) t|=(u64)canon[fut[i]][nx[i]][nr[i]]<<(6*i); emit(t,1); return; }
      for(int y=0;y<=q;y++){ int need=y; bool ok=true; int leftOld=0; if(u.H&&j>0){ need-=u.R[y][nx[j-1]]; leftOld=nr[j-1]; int v=nr[j-1]-u.R[nx[j-1]][y]; if(v<0||v>fut[j-1]) continue; }
        int touched=0; if(!first) for(int d:u.F){ int i=j-d; if(i<0||i>=k) continue; need-=u.R[y][ox[i]]; orem[i]-=u.R[ox[i]][y]; oleft[i]--; touched++; if(orem[i]<0||orem[i]>oleft[i]) ok=false; } // orem==0 is forced when oleft==0
        int more=fut[j]+(u.H&&j<k-1?1:0); if(ok&&need>=0&&need<=more){ if(u.H&&j>0) nr[j-1]-=u.R[nx[j-1]][y]; nx[j]=y; nr[j]=need; self(self,j+1); if(u.H&&j>0) nr[j-1]=leftOld; }
        if(touched) for(int d:u.F){ int i=j-d; if(i<0||i>=k) continue; orem[i]+=u.R[ox[i]][y]; oleft[i]++; } } };
    rec(rec,0); }
  i64 fin(u64 key) const { if(key==EMPTY) return 1; for(int j=0;j<k;j++) if((key>>(6*j)&63)>>4) return 0; return 1; } };
#ifndef CN_NO_MAIN
static Automaton automatonOf(const Rule&u){ Scan S(u); return build<u64,hash<u64>>(0,{{EMPTY,1}},[&](u64 key,auto emit){ S.next(key,emit); },[&](u64 key)->i64{ return S.fin(key); },1500000); }
// "count_neighbours dump slice.names" prints every reduced automaton (id, d, start, fin, rows j:w) for the exact integer check in check/exact_check.py
int main(int argc,char**argv){
  if(argc==3&&string(argv[1])=="dump"){ ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); Rule u=parseName(l.substr(t+1)); if(!u.ok) continue; Automaton A=reduced(automatonOf(u)); cout<<l.substr(0,t)<<' '<<A.size(); for(auto x:A.start) cout<<' '<<x; for(auto x:A.fin) cout<<' '<<x; for(auto&r:A.M){ cout<<' '<<r.size(); for(auto&e:r) cout<<' '<<e.first<<' '<<e.second; } cout<<'\n'; } return 0; }
  return runAll(argc,argv,"count_neighbours",[](const Spec&s,const string&name,Automaton&A)->bool{
  Rule u=parseName(name); if(!u.ok) return false; A=automatonOf(u); return true; }); }
#endif
