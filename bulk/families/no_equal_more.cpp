// Slice no_equal_more. One model per template of names; see the comment in front of every model.
#include "../tm.hpp"
typedef unsigned char uc; typedef hash<string> HS;
static const map<string,int> NUM={{"zero",0},{"one",1},{"two",2},{"three",3},{"four",4},{"five",5},{"six",6},{"seven",7},{"eight",8},{"nine",9}};
static string timesSmall(const string&a,int c){ bool neg=a[0]=='-'; string t=neg?a.substr(1):a,r; int car=0; for(int i=(int)t.size()-1;i>=0;i--){ int x=(t[i]-'0')*c+car; r+=char('0'+x%10); car=x/10; } while(car){ r+=char('0'+car%10); car/=10; } reverse(r.begin(),r.end()); return neg?"-"+r:r; }
// "Half the number of ...": the model counts all arrays, and the published terms and initial values are doubled (the recurrence is homogeneous).
static void scaleSpec(const Spec&s0,int c){ Spec&s=const_cast<Spec&>(s0); for(auto&t:s.terms) t=timesSmall(t,c); for(auto&cl:s.claims) for(auto&v:cl.vals) v.second=timesSmall(v.second,c); }
#define SHAPE "(?:(\\d+) ?X ?n|n(?: ?X ?|_X_)(\\d+))"

// ---- T1. "Number of n X k 0..q arrays with some element plus some <directions> adjacent neighbor totalling S exactly once / no more than once."
// Counted event: an unordered pair of cells, adjacent in one of the named directions, whose values add up to S. exactly once: 1 such pair; no more than once: 0 or 1.
// State = (last row up to renaming of values, number of such pairs so far, 0 or 1). A value v only matters through its partner S-v: values without a partner in 0..q
// are one class "inert", v=S/2 is its own partner, the other values form pairs {v,S-v}. Permuting these pairs and swapping both members of a pair is a symmetry of the
// rule, so a row is stored with its pairs numbered in order of first appearance and the first member seen called "+". Columns of the last row that have no neighbour in the next row are erased.
// k X n arrays are scanned column by column: horizontal and vertical change roles, the two diagonals keep theirs.
static bool famTot(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of " SHAPE " (?:0\\.\\.(\\d+)|(binary)) arrays with some element plus some ([a-z, ]+) adjacent neighbor totall?ing (\\w+) (exactly once|not more than once|no more than once)\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool tr=m[1].matched; int k=stoi(tr?m[1]:m[2]), q=m[4].matched?1:stoi(m[3]); int S=NUM.at(m[6]); bool exact=m[7]=="exactly once";
  bool H=false,V=false,Dg=false,An=false; { string t=m[5]; static const regex w("[a-z]+"); for(sregex_iterator i(t.begin(),t.end(),w),e;i!=e;++i){ string x=i->str(); if(x=="horizontally") H=true; else if(x=="vertically") V=true; else if(x=="diagonally") Dg=true; else if(x=="antidiagonally") An=true; else if(x!="or") return false; } }
  if(tr) swap(H,V);
  int inert=0,self=0,P=0; for(int v=0;v<=q;v++){ int w=S-v; if(w<0||w>q) inert++; else if(w==v) self=1; else if(v<w) P++; }
  auto match=[](uc a,uc b){ return (a==2&&b==2)||(a>=3&&b>=3&&a!=b&&(a-3)/2==(b-3)/2); }; // codes: 0 absent, 1 inert, 2 self-partner, 3+2p / 4+2p the two members of pair p
  vector<char> need(k); for(int j=0;j<k;j++) need[j]=V||(Dg&&j+1<k)||(An&&j>0);
  string st(k+1,'\0'); vector<pair<string,i64>> starts={{st,1}};
  A=build<string,HS>(0,starts,[&](const string&key,auto emit){ int used=0; for(int j=0;j<k;j++) if((uc)key[j]>=3) used=max(used,((uc)key[j]-3)/2+1); string nw(k+1,'\0');
      function<void(int,int,int,i64)> go=[&](int j,int cnt,int us,i64 w){
        if(j==k){ string t(k+1,'\0'); int mp[8],sg[8],nn=0; fill(mp,mp+8,-1); for(int i=0;i<k;i++){ uc c=nw[i]; if(!need[i]){t[i]=0;continue;} if(c<3){t[i]=c;continue;} int p=(c-3)/2,s=(c-3)&1; if(mp[p]<0){mp[p]=nn++;sg[p]=s;} t[i]=char(3+2*mp[p]+(s^sg[p])); } t[k]=char(cnt); emit(t,w); return; }
        auto put=[&](uc c,i64 ww,int us2){ int cc=cnt; if(H&&j>0) cc+=match(nw[j-1],c); if(V) cc+=match(key[j],c); if(Dg&&j>0) cc+=match(key[j-1],c); if(An&&j+1<k) cc+=match(key[j+1],c); if(cc>1) return; nw[j]=char(c); go(j+1,cc,us2,w*ww); };
        if(inert) put(1,inert,us); if(self) put(2,1,us); for(int p=0;p<us;p++){ put(3+2*p,1,us); put(4+2*p,1,us); } if(us<P) put(3+2*us,2*(P-us),us+1); };
      go(0,key[k],used,1); },
    [&](const string&key)->i64{ return exact?key[k]==1:1; },400000);
  return true; }

// ---- T2. "Number of n X k 0..q arrays with no element equal to c1 plus the sum of elements to its left or c2 plus the sum of elements above it [or c3 plus the sum of the
// elements diagonally to its northwest] [or c4 plus the sum of the elements antidiagonally to its northeast], modulo m."  Empty sums are 0.
// n X k, row by row: state = for every column the sum above, and for every cell of the coming row the sum along its northwest diagonal and along its northeast antidiagonal (mod m).
// k X n, column by column: state = for every row the sum to the left and the northwest diagonal sum for the coming column; the northeast sum F(i,j)=x(i-1,j+1)+F(i-1,j+1) lies in
// later columns, so the state holds for every row i the set of values that F(i,j) must not have; F(0,j)=0 is tested at once and at the right edge all F are 0.
static bool famSum(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of " SHAPE " 0\\.\\.(\\d+) arrays with no element equal to (.*)$"); smatch m; if(!regex_search(name,m,rx)) return false; bool tr=m[1].matched; int k=stoi(tr?m[1]:m[2]),q=stoi(m[3]); string body=m[4];
  static const regex rm("modulo (\\d+)"); smatch mm; if(!regex_search(body,mm,rm)) return false; int M=stoi(mm[1]);
  static const regex part("(?:(zero|one|two|three|four) plus )?(?:the sum (?:modulo \\d+ )?of )?(?:the )?(?:sum of )?elements (to its left|above it|diagonally to its northwest|antidiagonally to its northeast)");
  int cL=-1,cA=-1,cD=-1,cE=-1; for(sregex_iterator i(body.begin(),body.end(),part),e;i!=e;++i){ int c=(*i)[1].matched?NUM.at((*i)[1]):0; string d=(*i)[2]; int&t=d=="to its left"?cL:d=="above it"?cA:d=="diagonally to its northwest"?cD:cE; if(t>=0) return false; t=c%M; }
  static const regex rest("^@( or @)*(, modulo \\d+)?\\.?$"); if(!regex_match(regex_replace(body,part,string("@")),rest)) return false;
  bool uD=cD>=0,uE=cE>=0; auto md=[&](int x){ x%=M; return x<0?x+M:x; };
  if(!tr){ // key: C[0..k-1] D[..] E[..]
    A=build<string,HS>(0,vector<pair<string,i64>>{{string(3*k,'\0'),1}},[&](const string&key,auto emit){ string t(3*k,'\0'); vector<int> x(k);
      function<void(int,int)> go=[&](int j,int L){ if(j==k){ for(int i=0;i<k;i++){ t[i]=char(cA>=0?md(key[i]+x[i]):0); t[k+i]=char(uD&&i>0?md(key[k+i-1]+x[i-1]):0); t[2*k+i]=char(uE&&i+1<k?md(key[2*k+i+1]+x[i+1]):0); } emit(t,1); return; }
        for(int v=0;v<=q;v++){ if(cL>=0&&v==md(cL+L)) continue; if(cA>=0&&v==md(cA+key[j])) continue; if(uD&&v==md(cD+key[k+j])) continue; if(uE&&v==md(cE+key[2*k+j])) continue; x[j]=v; go(j+1,md(L+v)); } }; go(0,0); },
      [](const string&)->i64{ return 1; },600000); return true; }
  // key: L[0..k-1] D[..] G[..] (G = set of forbidden values of F as a bit mask)
  A=build<string,HS>(0,vector<pair<string,i64>>{{string(3*k,'\0'),1}},[&](const string&key,auto emit){ string t(3*k,'\0'); vector<int> x(k);
    function<void(int,int)> go=[&](int i,int up){ if(i==k){ for(int r=0;r<k;r++){ t[r]=char(cL>=0?md(key[r]+x[r]):0); t[k+r]=char(uD&&r>0?md(key[k+r-1]+x[r-1]):0); int g=0; if(uE){ if(r+1<k) for(int f=0;f<M;f++) if((uc)key[2*k+r+1]>>f&1) g|=1<<md(f-x[r]); if(x[r]<M) g|=1<<md(x[r]-cE); if(r==0){ if(g&1) return; g=0; } } t[2*k+r]=char(g); } emit(t,1); return; }
      for(int v=0;v<=q;v++){ if(cL>=0&&v==md(cL+key[i])) continue; if(cA>=0&&v==md(cA+up)) continue; if(uD&&v==md(cD+key[k+i])) continue; x[i]=v; go(i+1,md(up+v)); } }; go(0,0); },
    [&](const string&key)->i64{ for(int r=0;r<k;r++) if((uc)key[2*k+r]&1) return 0; return 1; },600000); return true; }

// ---- T3. "Number of n X k 0..q arrays with every repeated value in every row and column <relation> the previous repeated value [, and upper left element zero]."
// In a line, a repeated value is an element equal to the element just before it; the relation is asked between consecutive repeated values of the line.
// State = for every column (last value, last repeated value or none); inside a row the same pair is carried from cell to cell.
static bool relArr(int rule,int M,int r,int prev){ int d=r-prev; switch(rule){ case 0: return d>0; case 1: return d>=0; case 2: return ((d-1)%M+M)%M==0; case 3: return ((d-1)%M+M)%M!=0; } return false; }
static bool famRep(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of " SHAPE " 0\\.\\.(\\d+) arrays with every repeated value in every (.*)$"); smatch m; if(!regex_search(name,m,rx)) return false; bool tr=m[1].matched; int k=stoi(tr?m[1]:m[2]),q=stoi(m[3]); string b=m[4]; int rr,rc,M=1; bool zero=false; smatch mm;
  if(b=="row and column greater than the previous repeated value.") rr=rc=0; else if(b=="row and column greater than or equal to the previous repeated value.") rr=rc=1;
  else if(regex_match(b,mm,regex("row and column one larger mod (\\d+) than the previous repeated value, and upper left element zero\\."))){ rr=rc=2; M=stoi(mm[1]); zero=true; }
  else if(b=="row greater than or equal to, and in every column greater than, the previous repeated value."){ rr=1; rc=0; }
  else if(regex_match(b,mm,regex("row not one larger and in every column one larger mod (\\d+) than the previous repeated value, and upper left element zero\\."))){ rr=3; rc=2; M=stoi(mm[1]); zero=true; }
  else return false; if(tr) swap(rr,rc);
  A=build<string,HS>(0,vector<pair<string,i64>>{{string(2*k,'\0'),1}},[&](const string&key,auto emit){ string t(2*k,'\0'); // last+1, rep+1 (0 = none)
    function<void(int,int,int)> go=[&](int j,int last,int rep){ if(j==k){ emit(t,1); return; } int cl=(uc)key[2*j]-1,cr=(uc)key[2*j+1]-1;
      for(int v=0;v<=q;v++){ if(zero&&j==0&&cl<0&&v) break; int nr=rep,nc=cr; if(v==last){ if(rep>=0&&!relArr(rr,M,v,rep)) continue; nr=v; } if(v==cl){ if(cr>=0&&!relArr(rc,M,v,cr)) continue; nc=v; } t[2*j]=char(v+1); t[2*j+1]=char(nc+1); go(j+1,v,nr); } }; go(0,-1,-1); },
    [](const string&)->i64{ return 1; },600000); return true; }

// ---- T4. "Number of length-n 0..q arrays with ...", rules about repeated values as in T3 (one line). State = (last value, last repeated value or none).
//       For "no following elements ... the first repeated value" the state keeps the FIRST repeated value.
// ---- T5. "Number of length-k 0..n arrays with ..." (k fixed, alphabet grows). All these rules depend only on the order of the entries and on differences d up to |d|=2
// (and, "modulo n+1", on whether both 0 and n occur). Let the distinct entries be v1<...<vj; the TYPE is the array with every gap g replaced by min(g,3), v1 replaced by 0.
// A type with largest entry m and f gaps equal to 3 (meaning ">= 3") stands for the arrays with n-m = below+above+sum of f excesses, that is C(n-m+f+1,f+1) arrays (0 if n<m).
// modulo n+1 (n>=1): r'=r+1 also if r=n, r'=0; so the type is split by "v1=0 and vj=n": below=above=0 leaves f summands; the rest is below>=1 (f+2 summands of n-m-1) or below=0, above>=1 (f+1 summands).
// Automaton: B_b with b>=1 summands goes to every B_i, 1<=i<=b, and all have fin 1: this gives C(s+b-1,b-1) after s steps; W(w,b) waits w steps and then is B_b; B_0 (no summand) dies.
struct LRule{ int kind; bool mod; }; // kind: 0 following >= first forbidden, 1 following > first forbidden, 2.. relations
static bool parseL(const string&b,LRule&R,int&modN,bool&modn){ static const vector<pair<string,LRule>> T={
  {"no following elements greater than or equal to the first repeated value",{0,false}},{"no following elements larger than the first repeated value",{1,false}},
  {"no repeated value unequal to the previous repeated value plus one mod @",{2,true}},{"every repeated value unequal to the previous repeated value plus one mod @",{3,true}},
  {"no repeated value greater than or equal to the previous repeated value",{4,false}},{"no repeated value greater than the previous repeated value",{5,false}},{"no repeated value equal to the previous repeated value",{6,false}},
  {"no repeated value differing from the previous repeated value by one",{7,false}},{"no repeated value differing from the previous repeated value by other than one",{8,false}},
  {"no repeated value differing from the previous repeated value by more than one",{9,false}},{"no repeated value differing from the previous repeated value by one or less",{10,false}},
  {"no repeated value differing from the previous repeated value by other than plus two, zero or minus 1",{11,false}},{"no repeated value differing from the previous repeated value by other than plus two or minus 1",{12,false}},
  {"no repeated value differing from the previous repeated value by other than plus or minus one modulo @",{13,true}},{"no repeated value differing from the previous repeated value by plus or minus one modulo @",{14,true}} };
  string t=b; if(!t.empty()&&t.back()=='.') t.pop_back(); modN=0; modn=false; smatch m; if(regex_search(t,m,regex("mod(ulo)? (\\d+|n)\\+1$"))){ if(m[2]=="n") modn=true; else modN=stoi(m[2])+1; t=m.prefix().str()+"mod"+m[1].str()+" @"; }
  for(auto&x:T) if(x.first==t){ R=x.second; return true; } return false; }
static bool relL(int kind,int d,bool plus1,bool minus1){ // d = value - previous repeated value; plus1/minus1: difference is +1/-1 modulo the alphabet size
  switch(kind){ case 2: return plus1; case 3: return !plus1; case 4: return d<0; case 5: return d<=0; case 6: return d!=0; case 7: return abs(d)!=1; case 8: return abs(d)==1; case 9: return abs(d)<=1; case 10: return abs(d)>=2; case 11: return d==2||d==0||d==-1; case 12: return d==2||d==-1; case 13: return plus1||minus1; case 14: return !(plus1||minus1); } return false; }
static bool famLen(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of length-(n|\\d+) 0\\.\\.(n|\\d+) arrays with (.*)$"); smatch m; if(!regex_search(name,m,rx)) return false; LRule R; int modN; bool modn; if(!parseL(m[3],R,modN,modn)) return false;
  if(m[1]=="n"){ if(m[2]=="n") return false; int q=stoi(m[2]); if(R.mod&&modN!=q+1) return false; int N=q+1;
    A=build<int,hash<int>>(0,vector<pair<int,i64>>{{0,1}},[&](int key,auto emit){ int last=key%16-1,rep=key/16-1; for(int v=0;v<=q;v++){ int nr=rep;
        if(R.kind<=1){ if(rep>=0){ if(R.kind==0?v>=rep:v>rep) continue; } else if(v==last) nr=v; }
        else if(v==last){ int d=v-rep; if(rep>=0&&!relL(R.kind,d,((d-1)%N+N)%N==0,((d+1)%N+N)%N==0)) continue; nr=v; }
        emit((v+1)+16*(nr+1),1); } },[](int)->i64{ return 1; }); return true; }
  if(m[2]!="n") return false; int k=stoi(m[1]); if(R.mod&&!modn) return false; if(k>8) return false;
  map<pair<int,int>,i64> W; // (wait, summands) -> number of types
  auto good=[&](const vector<int>&x,bool wrap,int mx){ if(R.kind<=1){ int rep=-1; for(int i=0;i<k;i++){ if(rep>=0){ if(R.kind==0?x[i]>=rep:x[i]>rep) return false; } else if(i&&x[i]==x[i-1]) rep=x[i]; } return true; }
    int rep=-1; for(int i=1;i<k;i++) if(x[i]==x[i-1]){ if(rep>=0){ int d=x[i]-rep; bool p1=d==1||(wrap&&mx>0&&rep==mx&&x[i]==0),m1=d==-1||(wrap&&mx>0&&rep==0&&x[i]==mx); if(!relL(R.kind,d,p1,m1)) return false; } rep=x[i]; } return true; };
  int cap=R.kind>=7?3:(R.mod?3:1); // for pure order rules one kind of gap (">=1") is enough
  for(int j=1;j<=k;j++){ vector<int> f(k,0); while(true){ int mask=0; for(int v:f) mask|=1<<v; if(mask==(1<<j)-1){ vector<int> g(j-1,1); while(true){ vector<int> val(j,0); int free=0; for(int i=1;i<j;i++){ val[i]=val[i-1]+g[i-1]; free+=g[i-1]==cap; } vector<int> x(k); for(int i=0;i<k;i++) x[i]=val[f[i]]; int mx=val[j-1];
            if(!R.mod){ if(good(x,false,mx)) W[{mx,free+2}]++; } else { if(good(x,true,mx)) W[{mx,free}]++; if(good(x,false,mx)){ W[{mx+1,free+2}]++; W[{mx+1,free+1}]++; } }
            int i=0; while(i<j-1&&++g[i]>cap) g[i++]=1; if(i==j-1) break; } }
        int i=0; while(i<k&&++f[i]>=j) f[i++]=0; if(i==k) break; } }
  int mw=0,mb=0; for(auto&w:W){ mw=max(mw,w.first.first); mb=max(mb,w.first.second); } auto id=[&](int w,int b){ return w*(mb+1)+b; }; int d=(mw+1)*(mb+1); A.n0=0; A.start.assign(d,0); A.fin.assign(d,0); A.M.resize(d);
  for(auto&w:W) A.start[id(w.first.first,w.first.second)]+=w.second; for(int b=0;b<=mb;b++){ A.fin[id(0,b)]=1; for(int i=1;i<=b;i++) A.M[id(0,b)].push_back({id(0,i),1}); for(int w=1;w<=mw;w++) A.M[id(w,b)].push_back({id(w-1,b),1}); }
  if(R.mod){ vector<i64> s2(d,0); for(int i=0;i<d;i++) if(A.start[i]) for(auto&e:A.M[i]) s2[e.first]+=A.start[i]*e.second; A.start=s2; A.n0=1; } // alphabet size n+1 >= 2 is needed
  return true; }

// ---- T6. Local rules: "no element equal to a strict majority of / the sum mod m of / the average of its <kind> neighbors" on n X k, (n+1) X (k+1), and on the white (i+j even) or
// black (i+j odd) squares of (n+1) X (k+1), [upper left element zero = the first existing element in reading order is 0]. Missing neighbours are left out (empty sum 0; no average and no majority if there is no neighbour).
// State = the last 2r rows, r = largest vertical distance of a neighbour (1, knight 2), and the parity of the row number for coloured squares. A row is tested when the row r below it is known, or at the end.
static bool famLocal(const Spec&s,const string&name,Automaton&A){
  static const regex rx("^(Half the number|Number) of (?:(white|black) square subarrays of )?(?:n ?X ?(\\d+)|\\(n\\+1\\) ?X ?\\((\\d+)\\+1\\)) (?:0\\.\\.(\\d+)|(binary)) arrays with no element equal to (a strict majority|the average|the sum mod (\\d+)) of its (horizontal and vertical|diagonal and antidiagonal|king-move|knight-move) neighbors(, with upper left element zero)?\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool half=m[1]=="Half the number"; int color=m[2].matched?(m[2]=="white"?0:1):-1; int k=m[3].matched?stoi(m[3]):stoi(m[4])+1; int n0=m[3].matched?0:-1; int q=m[6].matched?1:stoi(m[5]); int rule=m[7]=="a strict majority"?0:m[7]=="the average"?1:2; int M=m[8].matched?stoi(m[8]):0; string nbk=m[9]; bool zero=m[10].matched;
  vector<pair<int,int>> nb; if(nbk!="diagonal and antidiagonal"&&nbk!="knight-move"){ nb.insert(nb.end(),{{0,1},{0,-1},{1,0},{-1,0}}); } if(nbk=="diagonal and antidiagonal"||nbk=="king-move") nb.insert(nb.end(),{{1,1},{-1,-1},{1,-1},{-1,1}}); if(nbk=="knight-move") nb={{1,2},{1,-2},{-1,2},{-1,-2},{2,1},{2,-1},{-2,1},{-2,-1}};
  int r=nbk=="knight-move"?2:1; if(half) scaleSpec(s,2);
  // rows are k characters: 0 = no such row, 1 = square of the other colour, v+2 = value v. window w: 2r+1 rows, test the middle one.
  auto okRow=[&](const string&w,int mid,int rows){ for(int j=0;j<k;j++){ int c=(uc)w[mid*k+j]; if(c<2) continue; int v=c-2,cnt=0,sum=0,eq=0; for(auto&d:nb){ int i=mid+d.first,jj=j+d.second; if(jj<0||jj>=k||i<0||i>=rows) continue; int e=(uc)w[i*k+jj]; if(e<2) continue; cnt++; sum+=e-2; eq+=e==c; }
      if(rule==0){ if(2*eq>cnt) return false; } else if(rule==1){ if(cnt&&v*cnt==sum) return false; } else if(v==sum%M) return false; } return true; };
  A=build<string,HS>(n0,vector<pair<string,i64>>{{string(2*r*k+1,'\0'),1}},[&](const string&key,auto emit){ int par=key[2*r*k]; bool first=(uc)key[(2*r-1)*k]==0; string w=key.substr(0,2*r*k)+string(k,'\0');
      function<void(int,bool)> go=[&](int j,bool z){ if(j==k){ if((uc)w[r*k]!=0&&!okRow(w,r,2*r+1)) return; emit(w.substr(k)+char(color>=0?par^1:0),1); return; } if(color>=0&&((par+j)&1)!=color){ w[2*r*k+j]=1; go(j+1,z); return; } for(int v=0;v<=q;v++){ if(z&&v) break; w[2*r*k+j]=char(v+2); go(j+1,false); } };
      go(0,zero&&first); },
    [&](const string&key)->i64{ for(int i=r;i<2*r;i++) if((uc)key[i*k]!=0&&!okRow(key,i,2*r)) return 0; return 1; },600000); return true; }

// ---- T7. "Number of n X k 0..q arrays with rows and columns lexicographically nondecreasing and no element equal to the number of horizontal and vertical neighbors equal to itself."
// State = (row above, last row, for every pair of neighbouring columns whether the left one is already strictly smaller).
static bool famLex(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of n ?X ?(\\d+) 0\\.\\.(\\d+) arrays with rows and columns lexicographically nondecreasing and no element equal to the number of horizontal and vertical neighbors equal to itself\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int k=stoi(m[1]),q=stoi(m[2]);
  auto ok=[&](const char*up,const char*cu,const char*dn){ for(int j=0;j<k;j++){ int c=0; if(up&&up[0]) c+=up[j]==cu[j]; if(dn) c+=dn[j]==cu[j]; if(j) c+=cu[j-1]==cu[j]; if(j+1<k) c+=cu[j+1]==cu[j]; if(cu[j]-1==c) return false; } return true; }; // stored as value+1, 0 = no row
  A=build<string,HS>(0,vector<pair<string,i64>>{{string(3*k,'\0'),1}},[&](const string&key,auto emit){ string t(3*k,'\0'); bool first=key[k]==0; for(int j=0;j<k;j++) t[j]=key[k+j];
      function<void(int,bool)> go=[&](int j,bool gt){ if(j==k){ if(!first&&!ok(&key[0],&key[k],&t[k])) return; emit(t,1); return; } for(int v=1;v<=q+1;v++){ if(!first&&!gt&&v<key[k+j]) continue; if(j&&!key[2*k+j]&&v<t[k+j-1]) continue; t[k+j]=char(v); if(j) t[2*k+j]=key[2*k+j]||v>t[k+j-1]; go(j+1,gt||first||v>key[k+j]); } }; go(0,false); },
    [&](const string&key)->i64{ return key[k]==0||ok(&key[0],&key[k],nullptr); },600000); return true; }

// ---- T8. "Number of k X k X k triangular 0..n arrays with some element plus some adjacent element totalling n+C exactly once", C a subset of {-1,0,1}.
// Cells (i,j), 0<=j<=i<k; neighbours (i,j+-1), (i+-1,j), (i+1,j+1), (i-1,j-1). Exactly one unordered pair of neighbours has a sum in n+C.
// The values are handed out from the outside: level u consists of the low value u and the high value n-u. A sum n joins low u and high u; a sum n+1 joins low u and high u-1; a sum n-1 joins low u and high u+1.
// State = for every cell: no value yet / value from an earlier level / low value of the last level / high value of the last level; and the number of pairs so far (0 or 1).
// n=2t: levels 0..t-1, then all remaining cells get the middle value t (t+t=n; t+high(t-1)=n+1; t+low(t-1)=n-1).  n=2t+1: levels 0..t, and at the end high t+high t=n+1, low t+low t=n-1.
// One step n -> n+1: a state (s,0) goes to (s,1), and (s,1) goes to (s',0) by one level, so after n steps floor(n/2) levels are done and the phase is n mod 2;
// fin(s,0) = finish with the middle value, fin(s,1) = sum over one more level, then finish as for odd n. States are stored up to the symmetries of the triangle (and low<->high if C=-C).
static bool famTri(const Spec&,const string&name,Automaton&A){
  static const regex rx("^Number of (\\d+) ?X ?(\\d+) ?X ?(\\d+) triangular 0\\.\\.n arrays with some element plus some adjacent element totall?ing (.*) exactly once\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int k=stoi(m[1]); if(stoi(m[2])!=k||stoi(m[3])!=k||k>5) return false;
  string c=m[4]; bool C0=false,Cp=false,Cm=false; if(c=="n") C0=true; else if(c=="n+1") Cp=true; else if(c=="n+1 or n-1") Cp=Cm=true; else if(c=="n+1, n or n-1") Cp=C0=Cm=true; else return false;
  vector<vector<int>> id(k,vector<int>(k,-1)); int nc=0; for(int i=0;i<k;i++) for(int j=0;j<=i;j++) id[i][j]=nc++; vector<vector<int>> nb(nc); vector<pair<int,int>> E; auto at=[&](int i,int j){ return i>=0&&i<k&&j>=0&&j<=i?id[i][j]:-1; };
  for(int i=0;i<k;i++) for(int j=0;j<=i;j++) for(auto d:vector<pair<int,int>>{{0,1},{1,0},{1,1}}){ int b=at(i+d.first,j+d.second); if(b>=0){ nb[id[i][j]].push_back(b); nb[b].push_back(id[i][j]); E.push_back({id[i][j],b}); } }
  // symmetries: barycentric coordinates (a,b,c)=(k-1-i, j, i-j)
  vector<vector<int>> G; { int pm[3]={0,1,2}; do{ vector<int> g(nc); for(int i=0;i<k;i++) for(int j=0;j<=i;j++){ int q[3]={k-1-i,j,i-j},r[3]; for(int x=0;x<3;x++) r[x]=q[pm[x]]; int ii=k-1-r[0],jj=r[1]; g[id[i][j]]=id[ii][jj]; } G.push_back(g); } while(next_permutation(pm,pm+3)); }
  enum{NONE=0,OLD=1,LOW=2,HIGH=3}; bool swapSym=(Cp==Cm);
  auto canon=[&](const string&s){ string best; for(auto&g:G) for(int sw=0;sw<(swapSym?2:1);sw++){ string t=s; for(int i=0;i<nc;i++){ char x=s[i]; if(sw&&x>=LOW) x=char(5-x); t[g[i]]=x; } if(best.empty()||t<best) best=t; } return best; };
  // key: cells, count, phase
  auto level=[&](const string&key,auto emit){ vector<int> U; for(int i=0;i<nc;i++) if(key[i]==NONE) U.push_back(i); string t=key; for(int i=0;i<nc;i++) if(key[i]!=NONE) t[i]=OLD; vector<char> now(nc,0);
    function<void(size_t,int)> go=[&](size_t a,int cnt){ if(a==U.size()){ t[nc]=char(cnt); emit(t,now); return; } int u=U[a]; now[u]=0; t[u]=NONE; go(a+1,cnt);
      for(int x:{LOW,HIGH}){ int cc=cnt; for(int v:nb[u]){ if(C0&&now[v]&&now[v]!=x) cc++; if(Cp&&x==LOW&&key[v]==HIGH) cc++; if(Cm&&x==HIGH&&key[v]==LOW) cc++; } if(cc>1) continue; now[u]=char(x); t[u]=(x==LOW?Cm:Cp)?char(x):char(OLD); go(a+1,cc); } now[u]=0; t[u]=NONE; }; go(0,key[nc]); };
  string s0(nc+2,'\0');
  A=build<string,HS>(0,vector<pair<string,i64>>{{s0,1}},[&](const string&key,auto emit){ if(key[nc+1]==0){ string t=key; t[nc+1]=1; emit(t,1); return; } level(key,[&](const string&t,const vector<char>&){ string r=canon(t); r[nc+1]=0; emit(r,1); }); },
    [&](const string&key)->i64{ if(key[nc+1]==0){ int c=key[nc]; for(auto&e:E){ int a=key[e.first],b=key[e.second]; if(a==NONE&&b==NONE) c+=C0; else if(a==NONE||b==NONE){ int o=a==NONE?b:a; if(o==HIGH) c+=Cp; if(o==LOW) c+=Cm; } } return c==1; }
      i64 r=0; level(key,[&](const string&t,const vector<char>&now){ for(int i=0;i<nc;i++) if(t[i]==NONE) return; int c=t[nc]; for(auto&e:E){ if(Cp&&now[e.first]==HIGH&&now[e.second]==HIGH) c++; if(Cm&&now[e.first]==LOW&&now[e.second]==LOW) c++; } r+=c==1; }); return r; },2000000);
  return true; }
// The parser of the claims dropped the words "for n mod 2 = 0" / "= 1" in front of the two polynomials of T8 (claim 1: even n, claim 2: odd n; looked up in the entries). They are restated here:
// "a(n)=p(n) for all n>=N0 with n mod 2 = e" holds if a satisfies (1-x^2)^(deg+1) from n=N0+2(deg+1) on and a(n)=p(n) at the n = e mod 2 among N0..N0+2deg+1, because that recurrence links only n of one parity and p satisfies it too.
static void splitParity(const Spec&s0){ Spec&s=const_cast<Spec&>(s0); if(s.claims.size()!=3) return; for(int e=0;e<2;e++){ Claim&c=s.claims[1+e]; int r=c.c.size(); if(c.vals.empty()) continue; long N0=c.vals[0].first; vector<__int128> v; for(auto&x:c.vals) v.push_back(stoll(x.second)); vector<i64> cc; for(auto&x:c.c) cc.push_back(stoll(x)); while((int)v.size()<2*r){ __int128 t=0; for(int i=0;i<r;i++) t+=(__int128)cc[i]*v[v.size()-1-i]; v.push_back(t); }
    vector<string> c2(2*r,"0"); for(int i=0;i<r;i++) c2[2*i+1]=c.c[i]; c.c=c2; c.N=N0+2*r; c.vals.clear(); for(int i=0;i<2*r;i++) if(((N0+i)&1)==e) c.vals.push_back({N0+i,to_string((long long)v[i])}); } }
// Claimed values a(n)=v at n beyond the published terms (they come from closed forms) are compared with the automaton itself: a(n)=start*M^(n-n0)*fin and v agree modulo so many 61-bit primes that
// their product exceeds 2*(upper bound of a(n) + |v|). A value that agrees is proved and is taken off the list; report() tests the values inside the published range.
static void farValues(const Spec&s0,const Automaton&A0){ Spec&s=const_cast<Spec&>(s0); long last=s.offset+(long)s.terms.size()-1,mx=last; for(auto&c:s.claims) for(auto&v:c.vals) mx=max(mx,v.first); if(mx<=last||A0.overflow) return; Automaton A=reduced(A0); size_t d=A.size(); int cnt=mx-A.n0+1;
  vector<long double> lg(cnt); { vector<long double> x(d),y(d); for(size_t i=0;i<d;i++) x[i]=A.fin[i]; long ex=0; for(int n=0;n<cnt;n++){ long double t=0; for(size_t i=0;i<d;i++) t+=(long double)A.start[i]*x[i]; lg[n]=(t>0?log2l(t):0)+(long double)ex+1; long double M=0; for(size_t i=0;i<d;i++){ long double z=0; for(auto&e:A.M[i]) z+=(long double)e.second*x[e.first]; y[i]=z; M=max(M,z); } x.swap(y); if(M>1e1000L){ for(auto&q:x) q=ldexpl(q,-3000); ex+=3000; } } }
  long double need=0; for(auto&c:s.claims) for(auto&v:c.vals) if(v.first>last) need=max(need,max(lg[v.first-A.n0],strlog2(v.second))); int K=max(2,(int)ceill((need+4)/60.99L)+1); auto P=primes(K); vector<vector<u64>> T; for(int k=0;k<K;k++) T.push_back(termsmod(A,cnt,P[k]));
  for(auto&c:s.claims){ vector<pair<long,string>> keep; for(auto&v:c.vals){ bool ok=v.first>last; for(int k=0;k<K&&ok;k++) ok=T[k][v.first-A.n0]==strmod(v.second,P[k]); if(!ok) keep.push_back(v); } c.vals=keep; } }

int main(int argc,char**argv){ return runAll(argc,argv,"no_equal_more",[](const Spec&s,const string&name,Automaton&A)->bool{ if(famTri(s,name,A)) splitParity(s); else if(!(famTot(s,name,A)||famSum(s,name,A)||famRep(s,name,A)||famLen(s,name,A)||famLocal(s,name,A)||famLex(s,name,A))) return false; farValues(s,A); return true; }); }
