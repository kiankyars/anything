// Slice nondecreasing_2 (OEIS, R. H. Hardin and others): transfer matrix models, one per template of names.
// usage: nondecreasing_2 SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers or template tags ...]      transfer matrix templates
//        nondecreasing_2 supp.txt  SLICE.names OUT.jsonl LIMIT 1 exact [A-numbers]    same models; claims as rewritten by supp.py (formulas by residue class of n, 2^n+polynomial, long polynomials)
//        nondecreasing_2 SLICE.txt SLICE.names OUT.jsonl LIMIT 1 fixed                fixed shape, entries 0..n (METHOD.md section 1)
//        nondecreasing_2 SLICE.txt SLICE.names OUT.jsonl LIMIT 1 ehrhart [A-numbers]  lattice point counts (METHOD.md sections 2 and 3)
#include "../tm.hpp"
typedef function<bool(const Spec&,const string&,Automaton&)> Model;
struct Template { string tag; string rx; Model model; };
static vector<Template> TT;
static string nosp(const string&s){ string t; for(char c:s) if(c!=' ') t+=c; return t; }
static bool rxm(const string&name,smatch&m,const char*re){ return regex_match(name,m,regex(re)); }
struct Shape{ bool nrows; int k; int add; }; // nrows: the array has n+add rows and k columns; otherwise k rows and n+add columns
static bool shapeOf(const string&t0,Shape&S){ string t=nosp(t0); smatch m;
  if(regex_match(t,m,regex("\\(n\\+(\\d+)\\)X\\((\\d+)\\+(\\d+)\\)"))){ S={true,stoi(m[2])+stoi(m[3]),stoi(m[1])}; return true; }
  if(regex_match(t,m,regex("\\((\\d+)\\+(\\d+)\\)X\\(n\\+(\\d+)\\)"))){ S={false,stoi(m[1])+stoi(m[2]),stoi(m[3])}; return true; }
  if(regex_match(t,m,regex("nX(\\d+)"))){ S={true,stoi(m[1]),0}; return true; }
  if(regex_match(t,m,regex("(\\d+)Xn"))){ S={false,stoi(m[1]),0}; return true; } return false; }
#define SH "(\\([n0-9]\\+\\d+\\) ?X ?\\([n0-9]\\+\\d+\\)|n ?X ?\\d+|\\d+ ?X ?n)"

// ---------------------------------------------------------------------------------------------------------------------
// block2x2: "(n+1)X(k+1) 0..q arrays with nondecreasing f(x(i,j),x(i,j-1)) in the i direction and nondecreasing (nonincreasing)
//   g(x(i,j),x(i-1,j)) in the j direction".  For the block a=x(i-1,j-1), b=x(i-1,j), c=x(i,j-1), d=x(i,j) this says exactly
//   f(d,c)>=f(b,a) and g(d,b)>=g(c,a) (<= for nonincreasing), for every 2x2 block of adjacent rows and columns.
//   State = the last line (row if n counts rows, column if n counts columns); a step adds one line, cell by cell.  n0=1-add: one line.
static bool block2x2(const Spec&,const string&name,Automaton&A){ smatch m;
  if(!rxm(name,m,"^Number of " SH " 0\\.\\.(\\d+) arrays with (nondecreasing|nonincreasing) (.*) in the i direction and (nondecreasing|nonincreasing) (.*) in the j direction\\.?$")) return false;
  Shape S; if(!shapeOf(m[1],S)) return false; int q=stoi(m[2])+1,k=S.k; bool up1=m[3]=="nondecreasing",up2=m[5]=="nondecreasing"; string f=nosp(m[4]),g=nosp(m[6]);
  auto fn=[&](const string&f,const string&other)->function<int(int,int)>{ string a="x(i,j)",b=other;
    if(f==a+"-"+b) return [](int u,int v){return u-v;}; if(f==a+"+"+b) return [](int u,int v){return u+v;}; if(f=="min("+a+","+b+")") return [](int u,int v){return min(u,v);}; if(f=="max("+a+","+b+")") return [](int u,int v){return max(u,v);};
    if(f=="absolutevalueof"+a+"-"+b) return [](int u,int v){return abs(u-v);}; return nullptr; };
  auto F=fn(f,"x(i,j-1)"),G=fn(g,"x(i-1,j)"); if(!F||!G) return false; if(q>8||k>16) return false;
  vector<char> ok(4096); auto ix=[](int a,int b,int c,int d){return a|b<<3|c<<6|d<<9;};
  for(int a=0;a<q;a++)for(int b=0;b<q;b++)for(int c=0;c<q;c++)for(int d=0;d<q;d++){ bool o1=up1?F(d,c)>=F(b,a):F(d,c)<=F(b,a), o2=up2?G(d,b)>=G(c,a):G(d,b)<=G(c,a); ok[ix(a,b,c,d)]=o1&&o2; }
  vector<pair<u64,i64>> st; function<void(int,u64)> all=[&](int j,u64 r){ if(j==k){st.push_back({r,1});return;} for(int v=0;v<q;v++) all(j+1,r|(u64)v<<(3*j)); }; all(0,0);
  bool rows=S.nrows; A=build<u64,hash<u64>>(1-S.add,st,[&](u64 r,auto emit){ int o[16],w[16]; for(int j=0;j<k;j++) o[j]=r>>(3*j)&7;
      auto rec=[&](auto&self,int j,u64 t)->void{ if(j==k){ emit(t,1); return; } for(int v=0;v<q;v++){ if(j&&!(rows?ok[ix(o[j-1],o[j],w[j-1],v)]:ok[ix(o[j-1],w[j-1],o[j],v)])) continue; w[j]=v; self(self,j+1,t|(u64)v<<(3*j)); } }; rec(rec,0,0); },
    [&](u64)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// consec: "(n+c-1)X(k+c-1) 0..q arrays with nondecreasing STAT of every c consecutive values in every row and column", STAT = sum, maximum, medians, maximum minus minimum.
//   State = the last c-1 lines and, for every position, the last value of STAT along the direction of growth (absent if fewer than c lines).
static int stat(const string&s,const int*v,int c){ int mx=*max_element(v,v+c),mn=*min_element(v,v+c),su=accumulate(v,v+c,0); if(s=="sum")return su; if(s=="maximum")return mx; if(s=="minimum") return mn; if(s=="maximum minus minimum")return mx-mn; if(s=="medians"||s=="median")return c==3?su-mx-mn:-1000; return -1000; }
static bool consec(const Spec&,const string&name,Automaton&A){ smatch m;
  if(!rxm(name,m,"^Number of " SH " 0\\.\\.(\\d+) arrays with nondecreasing (sum|maximum|minimum|medians|maximum minus minimum) of every (two|three) consecutive values in every row and column\\.?$")) return false;
  Shape S; if(!shapeOf(m[1],S)) return false; int q=stoi(m[2])+1,k=S.k,c=m[4]=="two"?2:3; string s=m[3]; if(k<c) return false;
  typedef vector<int> K; // key = lines[0..c-2] (oldest first, -1 = not there yet), then STAT per position (-1 = none)
  vector<vector<int>> lines; vector<int> cur(k); function<void(int,int)> gen=[&](int j,int last){ if(j==k){lines.push_back(cur);return;} for(int v=0;v<q;v++){ cur[j]=v; int t=last; if(j>=c-1){ t=stat(s,&cur[j-c+1],c); if(t<last) continue; } gen(j+1,t);} }; gen(0,-1);
  K z((c-1)*k+k,-1); vector<pair<K,i64>> st{{z,1}};
  A=build<K,VecHash>(-S.add,st,[&](const K&key,auto emit){ for(auto&l:lines){ K t(key.size()); bool ok=true; for(int j=0;j<k&&ok;j++){ int v[3]; for(int i=0;i<c-1;i++) v[i]=key[i*k+j]; v[c-1]=l[j]; int o=key[(c-1)*k+j],nw=-1; if(v[0]>=0){ nw=stat(s,v,c); if(nw<o) ok=false; } t[(c-1)*k+j]=nw; for(int i=0;i<c-1;i++) t[i*k+j]=v[i+1]; } if(ok) emit(t,1); } },
    [&](const K&)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// medseq: "length n+2 0..q arrays with the medians of every three consecutive terms nondecreasing". State = last two terms and last median.
static bool medseq(const Spec&,const string&name,Automaton&A){ smatch m; if(!rxm(name,m,"^Number of length n\\+2 0\\.\\.(\\d+) arrays with the medians of every three consecutive terms nondecreasing\\.?$")) return false; int q=stoi(m[1])+1;
  typedef vector<int> K; vector<pair<K,i64>> st; for(int a=0;a<q;a++)for(int b=0;b<q;b++) st.push_back({{a,b,-1},1});
  A=build<K,VecHash>(0,st,[&](const K&key,auto emit){ for(int v=0;v<q;v++){ int t[3]={key[0],key[1],v}; int md=stat("medians",t,3); if(md>=key[2]) emit(K{key[1],v,md},1); } },[&](const K&)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// noinc: "(n+2)X(k+2) 0..q arrays with no increasing sequence of length 3 <directions>": no three consecutive cells x<y<z along a direction
//   (horizontally = to the right, vertically = down, diagonally downwards = down right, antidiagonally downwards = down left).
//   State = last line, and for every cell and every direction with a component along the growth: is the step into this cell an increase?
static bool noinc(const Spec&,const string&name,Automaton&A){ smatch m; if(!rxm(name,m,"^Number of " SH " 0\\.\\.(\\d+) arrays with no increasing sequence of length 3 (.*)\\.?$")) return false;
  Shape S; if(!shapeOf(m[1],S)) return false; int q=stoi(m[2])+1,k=S.k; string d=m[3]; if(d.back()=='.') d.pop_back(); vector<array<int,2>> dir; // (down,right)
  if(d.find("horizontally")!=string::npos) dir.push_back({0,1}); if(d.find("vertically")!=string::npos) dir.push_back({1,0}); if(regex_search(d,regex("(^|[ ,])diagonally downwards"))) dir.push_back({1,1}); if(d.find("antidiagonally downwards")!=string::npos) dir.push_back({1,-1});
  { string t=regex_replace(d,regex("horizontally|vertically|antidiagonally downwards|diagonally downwards|, | or |,"),""); if(!nosp(t).empty()) return false; }
  // along the growth: e=(grow,side). For n columns the growth is to the right. The antidiagonal (1,-1) becomes growth +1, side -1 with REVERSED order.
  struct D{int g,s;bool rev;}; vector<D> D3; bool along=false; bool alongRev=false; for(auto&x:dir){ int g=S.nrows?x[0]:x[1],s=S.nrows?x[1]:x[0]; bool rev=false; if(g<0){g=-g;s=-s;rev=true;} if(g==0){along=true;} else D3.push_back({g,s,rev}); } (void)alongRev;
  int nd=D3.size(),bits=3+nd; if(bits*k>63||q>8) return false;
  vector<pair<u64,i64>> st; auto rec0=[&](auto&self,int j,u64 r,int*w)->void{ if(j==k){st.push_back({r,1});return;} for(int v=0;v<q;v++){ if(along&&j>=2&&w[j-2]<w[j-1]&&w[j-1]<v) continue; w[j]=v; self(self,j+1,r|(u64)v<<(bits*j),w);} }; int w0[20]; rec0(rec0,0,0,w0);
  A=build<u64,hash<u64>>(1-S.add,st,[&](u64 r,auto emit){ int o[20],fl[20],w[20]; for(int j=0;j<k;j++){ o[j]=r>>(bits*j)&7; fl[j]=r>>(bits*j+3)&((1<<nd)-1);} 
     auto rec=[&](auto&self,int j,u64 t)->void{ if(j==k){emit(t,1);return;} for(int v=0;v<q;v++){ if(along&&j>=2&&w[j-2]<w[j-1]&&w[j-1]<v) continue; int f=0; bool ok=true; for(int e=0;e<nd&&ok;e++){ int p=j-D3[e].s; if(p<0||p>=k) continue; bool inc=D3[e].rev?v<o[p]:v>o[p]; if(inc&&(fl[p]>>e&1)) ok=false; 
          int nx=j+D3[e].s; if(inc&&nx>=0&&nx<k) f|=1<<e; } if(!ok) continue; w[j]=v; self(self,j+1,t|(u64)(v|f<<3)<<(bits*j)); } }; rec(rec,0,0); },[&](u64)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// lex: arrays whose rows / columns are in lexicographic order, with extra local rules.  Lines = rows if n counts rows, else columns.
//   Order between consecutive lines is a condition on (last line, new line).  Order between two adjacent positions p,p+1 (the columns, if lines are rows)
//   is lexicographic along the growth, so it is decided at the first line where they differ: per adjacent pair we keep 0 = still equal, 1 = decided in the
//   required order, 2 = decided in the wrong order (a "mistake", allowed only for the names "with exactly m mistakes").
//   "mistake" = an adjacent pair of rows or an adjacent pair of columns in the wrong order; the state counts the wrong pairs of lines so far, the final
//   weight asks that both kinds together give exactly m.
//   Extra data in the state when the name needs it: residues mod 3 of the positions read as binary numbers (top/left = most significant), last line sum.
struct Lex{ int k=0,q=2; bool nrows=true; int lineOrd=0,crossOrd=0; int mistakes=0; int alongBad=-1,acrossBad=-1,mod=3; bool div3=false; int lineSum=0; };
static bool lexBuild(const Lex&L,Automaton&A,long n0lines /* value of n for zero lines */){ typedef vector<int> K; int k=L.k,q=L.q; if(k>12) return false;
  // key: [0]=line code (-1 none), [1]=last line sum, [2]=wrong line pairs, [3..k+1]=pair states, [k+2..]=residues
  bool needLine=L.lineOrd||L.acrossBad>=0; K z(3+(k-1)+(L.div3?k:0),0); z[0]=-1; z[1]=-1; vector<pair<K,i64>> st{{z,1}};
  A=build<K,VecHash>(n0lines,st,[&](const K&key,auto emit){ int o[12],w[12]; bool has=key[0]>=0; if(has&&needLine){ int c=key[0]; for(int j=k-1;j>=0;j--){o[j]=c%q;c/=q;} } K t=key;
     // cmp: -1 new<old, 0 equal so far, 1 new>old
     auto rec=[&](auto&self,int j,int code,int sum,int cmp,int res)->void{
        if(j==k){ if(L.div3&&res) return; if(L.lineSum&&has&&((L.lineSum>0&&sum<key[1])||(L.lineSum<0&&sum>key[1]))) return; int wr=key[2]; if(has&&L.lineOrd&&cmp*L.lineOrd<0) wr++; if(wr>L.mistakes) return; int tot=wr; for(int p=0;p<k-1;p++) tot+=t[3+p]==2; if(tot>L.mistakes) return;
          K u=t; u[0]=needLine?code:0; u[1]=L.lineSum?sum:0; u[2]=wr; emit(u,1); return; }
        for(int v=0;v<q;v++){ if(j&&L.alongBad>=0&&((v-w[j-1])%L.mod+L.mod)%L.mod==L.alongBad) continue; if(has&&L.acrossBad>=0&&((v-o[j])%L.mod+L.mod)%L.mod==L.acrossBad) continue;
          int c2=cmp; if(has&&L.lineOrd&&!cmp&&v!=o[j]) c2=v>o[j]?1:-1; if(c2*L.lineOrd<0&&L.mistakes==0) continue; int sv=j?t[2+j]:0;
          if(j&&L.crossOrd&&key[2+j]==0){ int d=v-w[j-1]; if(d){ bool good=d*L.crossOrd>0; if(!good&&L.mistakes==0) continue; t[2+j]=good?1:2; } else t[2+j]=0; }
          int sr=0; if(L.div3){ sr=t[2+k+j]; t[2+k+j]=(2*key[2+k+j]+v)%3; }
          w[j]=v; self(self,j+1,code*q+v,sum+v,c2,(2*res+v)%3); if(j) t[2+j]=sv; if(L.div3) t[2+k+j]=sr; } };
     rec(rec,0,0,0,0,0); },
    [&](const K&key)->i64{ int tot=key[2]; for(int p=0;p<k-1;p++) tot+=key[3+p]==2; if(tot!=L.mistakes) return 0; if(L.div3) for(int j=0;j<k;j++) if(key[2+k+j]) return 0; return 1; }); return true; }
static int ordOf(const string&s){ return s.find("nonincreasing")!=string::npos?-1:1; }
static bool lexOrders(Lex&L,int rows,int cols){ if(L.nrows){L.lineOrd=rows;L.crossOrd=cols;}else{L.lineOrd=cols;L.crossOrd=rows;} return true; }
static bool lexmodel(const Spec&,const string&name,Automaton&A){ smatch m; Lex L; Shape S;
  // horizontal differences x(i,j)-x(i,j-1) mod 3 never 1, vertical differences x(i,j)-x(i-1,j) mod 3 never -1, rows / columns in the stated order
  if(rxm(name,m,"^Number of " SH " 0\\.\\.2 arrays with horizontal differences mod 3 never 1, vertical differences mod 3 never -1, (?:and rows and columns lexicographically (nondecreasing)|rows lexicographically (nondecreasing|nonincreasing), and columns lexicographically (nondecreasing|nonincreasing))\\.?$")){
    if(!shapeOf(m[1],S)) return false; L.k=S.k; L.nrows=S.nrows; L.q=3; int r=1,c=1; if(!m[2].matched){r=ordOf(m[3]);c=ordOf(m[4]);} lexOrders(L,r,c); L.alongBad=S.nrows?1:2; L.acrossBad=S.nrows?2:1; return lexBuild(L,A,-S.add); }
  // exactly one / two / three mistakes; zero mistakes
  if(rxm(name,m,"^Number of " SH " 0\\.\\.(\\d+) arrays with (?:rows and columns in lexicographic (nondecreasing) order|rows in (nondecreasing|nonincreasing) lexicographic order and columns in (nondecreasing|nonincreasing) lexicographic order)(?:,? but with exactly (one|two|three) mistakes?)?\\.?$")){
    if(!shapeOf(m[1],S)) return false; L.k=S.k; L.nrows=S.nrows; L.q=stoi(m[2])+1; int r=1,c=1; if(!m[3].matched){r=ordOf(m[4]);c=ordOf(m[5]);} lexOrders(L,r,c); string e=m[6]; L.mistakes=e=="one"?1:e=="two"?2:e=="three"?3:0; return lexBuild(L,A,-S.add); }
  if(rxm(name,m,"^Number of " SH " 0\\.\\.1 arrays with each row and column divisible by 3, read as a binary number with top and left being the most significant bits, and rows and columns lexicographically (nondecreasing|nonincreasing)\\.?$")){
    if(!shapeOf(m[1],S)) return false; L.k=S.k; L.nrows=S.nrows; L.q=2; int r=ordOf(m[2]); lexOrders(L,r,r); L.div3=true; return lexBuild(L,A,-S.add); }
  if(rxm(name,m,"^Number of (n ?X ?\\d+) binary arrays with row sums (nondecreasing) and columns lexicographically (nondecreasing)\\.?$")){
    if(!shapeOf(m[1],S)) return false; L.k=S.k; L.nrows=true; L.q=2; L.lineSum=1; L.crossOrd=1; return lexBuild(L,A,-S.add); }
  // k X n: the lines are the columns, so "column sums nondecreasing / nonincreasing" only compares the sum of the new line with the last one
  if(rxm(name,m,"^Number of (\\d+ ?X ?n) binary arrays with rows and columns lexicographically (nondecreasing) and column sums (nondecreasing|nonincreasing)\\.?$")){
    if(!shapeOf(m[1],S)) return false; L.k=S.k; L.nrows=false; L.q=2; lexOrders(L,1,1); L.lineSum=ordOf(m[3]); return lexBuild(L,A,-S.add); }
  return false; }

// ---------------------------------------------------------------------------------------------------------------------
// unimodal: 0..1 arrays with rows unimodal (0..0 1..1 0..0) and columns nondecreasing (downwards) or antidiagonals nondecreasing (going down left, as in the examples).
//   n rows: state = last row.  n columns: state = phase of every row: 0 no 1 yet, 1 the last entry is 1, 2 the 1s are over.
static bool unimodal(const Spec&,const string&name,Automaton&A){ smatch m; if(!rxm(name,m,"^Number of " SH " 0\\.\\.1 arrays with rows unimodal and (columns|antidiagonals) nondecreasing\\.?$")) return false; Shape S; if(!shapeOf(m[1],S)) return false; int k=S.k; bool anti=m[2]=="antidiagonals"; if(k>16) return false;
  if(S.nrows){ if(anti) return false; vector<u64> R; for(u64 r=0;r<(1ull<<k);r++){ u64 t=r; while(t&&!(t&1)) t>>=1; if((t&(t+1))==0) R.push_back(r); } vector<pair<u64,i64>> st; for(u64 r:R) st.push_back({r,1});
    A=build<u64,hash<u64>>(1,st,[&](u64 r,auto emit){ for(u64 t:R) if((r&t)==r) emit(t,1); },[&](u64)->i64{return 1;}); return true; }
  // phases packed 2 bits per row, row 0 on top
  auto step=[k](u64 p,u64 col,u64&out){ out=0; for(int i=0;i<k;i++){ int f=p>>(2*i)&3,v=col>>i&1; int g=v?(f==2?-1:1):(f==0?0:2); if(g<0) return false; out|=(u64)g<<(2*i); } return true; };
  A=build<u64,hash<u64>>(0,{{(u64)1<<40,1}},[&](u64 key,auto emit){ bool first=key>>40&1; u64 p=key&((1ull<<40)-1); for(u64 c=0;c<(1ull<<k);c++){ bool ok=true; if(!anti){ for(int i=0;i+1<k&&ok;i++) if((c>>i&1)>(c>>(i+1)&1)) ok=false; } else if(!first){ for(int i=0;i+1<k&&ok;i++) if((c>>i&1)&&((p>>(2*(i+1))&3)!=1)) ok=false; } u64 o; if(ok&&step(p,c,o)) emit(o,1); } },
    [&](u64)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// steps01: n X k integer arrays x, x(1,1)=0, every step right or down (and diagonally down right for the king-move names) adds 0 or 1.
//   City block: D(i,j)=(i-1)+(j-1)-x(i,j) >= 0 also grows by 0 or 1 with every step right or down.  "lower right n+k-c" says D=c-2 there; "within w" says D<=w.
//   King move: D(i,j)=max(i-1,j-1)-x(i,j)>=0. State = D-row and min(i,k) (from row k on max(i-1,j-1)=i-1). In the last column D cannot decrease from row k on, so rows with
//   D(i,k)>required final value are dead for i>=k and are dropped.
static bool steps01(const Spec&,const string&name,Automaton&A){ smatch m; int k=0,w=-1,fin=-1; bool king;
  const char*pre="^Number of n ?X ?(\\d+) nonnegative integer arrays with upper left 0 and ";
  if(rxm(name,m,(string(pre)+"lower right n\\+(\\d+)-(\\d+) and value increasing by 0 or 1 with every step right or down\\.?$").c_str())){ if(m[1]!=m[2]) return false; k=stoi(m[1]); fin=stoi(m[3])-2; king=false; }
  else if(rxm(name,m,(string(pre)+"every value within (\\d+) of its city block distance from the upper left and every value increasing by 0 or 1 with every step right or down\\.?$").c_str())){ k=stoi(m[1]); w=stoi(m[2]); king=false; }
  else if(rxm(name,m,(string(pre)+"every value within (\\d+) of its king move distance from the upper left and every value increasing by 0 or 1 with every step right, diagonally se or down\\.?$").c_str())){ k=stoi(m[1]); w=stoi(m[2]); king=true; }
  else if(rxm(name,m,(string(pre)+"lower right its king-move distance away minus (\\d+) and every value increasing by 0 or 1 with every step right, diagonally se or down\\.?$").c_str())){ k=stoi(m[1]); fin=stoi(m[2]); king=true; }
  else if(rxm(name,m,(string(pre)+"lower right its king-move distance away minus (\\d+) and every value within (\\d+) of its king move distance from the upper left and every value increasing by 0 or 1 with every step right, diagonally se or down\\.?$").c_str())){ k=stoi(m[1]); fin=stoi(m[2]); w=stoi(m[3]); king=true; }
  else return false;
  typedef vector<int> K; // key: [0]=row index i (0-based, capped at k-1; always k-1 for the city block case), [1..k]=D
  auto dist=[&](int i,int j){ return king?max(i,j):i+j; }; int cap=w>=0?w:1000; if(!king&&fin>=0) cap=min(cap,fin);
  auto gen=[&](int i,const vector<int>*px,int pi,auto emit){ // i = true index used for the distance of the new row, x values
    // x is known only up to a common shift once the row index is capped, so there is no lower clamp at 0 after the first row
    vector<int> x(k); auto rec=[&](auto&self,int j)->void{ if(j==k){ if(king&&fin>=0&&i>=k-1&&dist(i,k-1)-x[k-1]>fin) return; K t(k+1); t[0]=king?min(i,k-1):k-1; for(int c=0;c<k;c++) t[c+1]=dist(i,c)-x[c]; emit(t,1); return; }
      int lo=px?-(1<<20):0,hi=1<<20; if(!px&&!j) hi=0; if(j){lo=max(lo,x[j-1]);hi=min(hi,x[j-1]+1);} if(px){lo=max(lo,(*px)[j]);hi=min(hi,(*px)[j]+1); if(king&&j){lo=max(lo,(*px)[j-1]);hi=min(hi,(*px)[j-1]+1);} }
      for(int v=lo;v<=hi;v++){ if(abs(dist(i,j)-v)>cap) continue; x[j]=v; self(self,j+1); } }; rec(rec,0); (void)pi; };
  vector<pair<K,i64>> st; gen(0,nullptr,0,[&](const K&t,i64 v){ K u=t; if(!king) u[0]=k-1; st.push_back({u,v}); });
  A=build<K,VecHash>(1,st,[&](const K&key,auto emit){ int i=king?key[0]:0; vector<int> x(k); for(int j=0;j<k;j++) x[j]=dist(i,j)-key[j+1]; gen(i+1,&x,i,emit); },
    [&](const K&key)->i64{ return fin<0||key[k]==fin; }); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// addones: "n X k binary arrays whose sum with another n X k binary array containing no more than m 1s has rows and columns in lexicographically nondecreasing order".
//   The array A is counted if SOME B works, so the nondeterministic automaton (last row of A+B, decided column pairs, 1s used in B) is determinised: state = set of its states.
static bool addones(const Spec&,const string&name,Automaton&A){ smatch m; if(!rxm(name,m,"^Number of n ?X ?(\\d+) binary arrays whose sum with another n ?X ?\\d+ binary array containing no more than (a single 1|two 1s) has rows and columns in lexicographically nondecreasing order\\.?$")) return false;
  int k=stoi(m[1]),mx=m[2]=="two 1s"?2:1; typedef vector<int> K; const int Q=3; int P=1; for(int i=0;i<k;i++) P*=Q; // code = row + P*(tie mask) + P*2^(k-1)*(used); row -> base 3, first entry most significant
  auto trans=[&](int code,int a,vector<int>&out){ int row=code%P,rest=code/P,tie=rest&((1<<(k-1))-1),used=rest>>(k-1); for(int b=0;b<(1<<k);b++){ int u=used+__builtin_popcount(b); if(u>mx) continue; int r=0,t=tie,prev=0; bool ok=true; for(int j=0;j<k&&ok;j++){ int v=(a>>j&1)+(b>>j&1); r=r*Q+v; if(j&&!(t>>(j-1)&1)){ if(v<prev) ok=false; else if(v>prev) t|=1<<(j-1); } prev=v; } if(!ok||r<row) continue; out.push_back(r+P*(t|u<<(k-1))); } };
  vector<pair<K,i64>> st{{K{0},1}}; // before the first row: row 0..0 is below everything, nothing decided, no 1 used
  A=build<K,VecHash>(0,st,[&](const K&key,auto emit){ for(int a=0;a<(1<<k);a++){ K o; for(int c:key) trans(c,a,o); sort(o.begin(),o.end()); o.erase(unique(o.begin(),o.end()),o.end()); if(!o.empty()) emit(o,1); } },[&](const K&)->i64{return 1;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// sumsadj: "(n+1)X(1+1) 0..2 arrays with row and column sums nondecreasing, and no adjacent elements equal". State = last row and (sum of column 2) - (sum of column 1).
//   The set of states is finite: with equal row sums the row (a,b) must be followed by (b,a), so the difference only alternates, and the row sum can grow at most 4 times.
static bool sumsadj(const Spec&,const string&name,Automaton&A){ smatch m; if(!rxm(name,m,"^Number of \\(n\\+1\\) X \\(1\\+1\\) 0\\.\\.2 arrays with row and column sums nondecreasing, and no adjacent elements equal\\.?$")) return false; typedef vector<int> K; vector<pair<K,i64>> st; for(int a=0;a<3;a++)for(int b=0;b<3;b++) if(a!=b) st.push_back({{a,b,b-a},1});
  A=build<K,VecHash>(0,st,[&](const K&key,auto emit){ for(int a=0;a<3;a++)for(int b=0;b<3;b++) if(a!=b&&a!=key[0]&&b!=key[1]&&a+b>=key[0]+key[1]) emit(K{a,b,key[2]+b-a},1); },[&](const K&key)->i64{return key[2]>=0;}); return true; }

// ---------------------------------------------------------------------------------------------------------------------
// exact mode: like runAll, but initial values in a claim that lie beyond the published terms are compared with exact values computed from the automaton
//   (after the automaton has reproduced every published term).  Used for polynomial formulas with more coefficients than there are published terms, and for supp.txt.
struct BigN{ vector<u64> v; void add(const BigN&b,u64 m){ u128 c=0; size_t n=max(v.size(),b.v.size()); v.resize(n,0); for(size_t i=0;i<n;i++){ c+=(u128)v[i]; if(i<b.v.size()) c+=(u128)b.v[i]*m; v[i]=(u64)(c%BASE); c/=BASE; } while(c){ v.push_back((u64)(c%BASE)); c/=BASE; } } static constexpr u64 BASE=1000000000ull; // m < 2^31
  string str()const{ int i=(int)v.size()-1; while(i>=0&&!v[i]) i--; if(i<0) return "0"; string s=to_string(v[i]); for(i--;i>=0;i--){ string t=to_string(v[i]); s+=string(9-t.size(),'0')+t; } return s; } };
static vector<string> exactTerms(const Automaton&A,int count){ size_t d=A.size(); vector<BigN> x(d),y; vector<string> R; for(size_t i=0;i<d;i++){ BigN o; o.v={1}; x[i].add(o,A.fin[i]); } for(int n=0;n<count;n++){ BigN s; for(size_t i=0;i<d;i++) if(A.start[i]) s.add(x[i],A.start[i]); R.push_back(s.str()); y.assign(d,BigN()); for(size_t i=0;i<d;i++) for(auto&e:A.M[i]) y[i].add(x[e.first],e.second); x.swap(y); } return R; }
static int runExact(int argc,char**argv,const vector<Template>&T,const string&note){ // args as runAll
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } } int lim=atoi(argv[4]); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]); int ok=0,no=0;
  for(auto&nm:names){ if(!specs.count(nm.first)||(!only.empty()&&!only.count(nm.first))) continue; for(auto&t:T) if(regex_search(nm.second,regex(t.rx))){ cout.flush(); pid_t p=fork(); if(p==0){ alarm(lim); Automaton A; Spec s=specs[nm.first]; if(!t.model(s,nm.second,A)) _exit(2); Automaton R=reduced(A); size_t pub=s.terms.size(); long need=s.offset+(long)pub; for(auto&c:s.claims) for(auto&q:c.vals) need=max(need,q.first+1); auto X=exactTerms(R,max(0L,need-A.n0));
        for(size_t i=0;i<pub;i++){ long n=s.offset+i; if(n>=A.n0&&X[n-A.n0]!=s.terms[i]){ cerr<<nm.first<<" mismatch at "<<n<<"\n"; _exit(1);} } for(long n=s.offset+pub;n<need;n++) s.terms.push_back(X[n-A.n0]);
        ostringstream os; bool good=report(s,A,t.tag,os); string o=os.str(); { string a="\"terms_checked\":"+to_string(s.terms.size()),b="\"terms_matched\":"+to_string(s.terms.size()); auto i=o.find(a); if(i!=string::npos) o.replace(i,a.size(),"\"terms_checked\":"+to_string(pub)); i=o.find(b); if(i!=string::npos) o.replace(i,b.size(),"\"terms_matched\":"+to_string(pub)); }
        auto e=o.rfind(",\"status\":"); o.insert(e,",\"note\":\""+note+"\""); ofstream f(argv[3],ios::app); f<<o; f.flush(); _exit(good?0:1); } int st; waitpid(p,&st,0); if(WIFEXITED(st)&&WEXITSTATUS(st)==0) ok++; else { no++; cerr<<nm.first<<" not proved (exit "<<(WIFEXITED(st)?WEXITSTATUS(st):-WTERMSIG(st))<<")\n"; } break; } }
  cerr<<"exact mode: proved "<<ok<<", not proved "<<no<<"\n"; return 0; }

// ---------------------------------------------------------------------------------------------------------------------
// fixed mode: arrays of a fixed shape with entries 0..n and a rule that only compares entries with each other (proof of the degree bound in METHOD.md, section 1):
//   a(n) = sum_j c_j binomial(n+1,j) with c_j = number of valid arrays that use exactly the values 1..j, so a(n) is for all n>=0 a polynomial of degree <= number of cells.
//   A published polynomial P of degree <= cells is therefore proved by a(n)=P(n) for cells+1 values of n.  a(n) is computed exactly here (n = offset .. offset+cells+some).
static string u128s(u128 x){ if(!x) return "0"; string s; while(x){ s+=char('0'+(int)(x%10)); x/=10; } reverse(s.begin(),s.end()); return s; }
static u128 medFixed(int L,int n){ int q=n+1; map<array<int,3>,u128> f; for(int a=0;a<q;a++)for(int b=0;b<q;b++) f[{a,b,-1}]=1; for(int i=2;i<L;i++){ map<array<int,3>,u128> g; for(auto&x:f) for(int v=0;v<q;v++){ int t[3]={x.first[0],x.first[1],v}; int md=stat("medians",t,3); if(md>=x.first[2]) g[{t[1],v,md}]+=x.second; } f.swap(g);} u128 s=0; for(auto&x:f) s+=x.second; return s; }
// R X C arrays over 0..n, rows lexicographically nondecreasing (rows compared from the left), columns lexicographically nondecreasing (cdir=1) or nonincreasing (cdir=-1), compared from the top.
//   Column by column; state = last column (code, top entry most significant) and which adjacent row pairs are already decided; prefix sums over the codes.
static u128 lexFixed(int R,int C,int n,int cdir){ int q=n+1; size_t P=1; for(int i=0;i<R;i++) P*=q; int T=1<<(R-1); auto apply=[&](size_t code,int S)->int{ int x[8]; for(int i=R-1;i>=0;i--){x[i]=code%q;code/=q;} for(int i=0;i+1<R;i++) if(!(S>>i&1)){ if(x[i]>x[i+1]) return -1; if(x[i]<x[i+1]) S|=1<<i; } return S; };
  vector<vector<u128>> f(T,vector<u128>(P,0)); for(size_t c=0;c<P;c++){ int s=apply(c,0); if(s>=0) f[s][c]=1; }
  for(int j=1;j<C;j++){ vector<vector<u128>> g(T,vector<u128>(P,0)); for(int S=0;S<T;S++){ u128 acc=0; if(cdir>0) for(size_t c=0;c<P;c++){ acc+=f[S][c]; int s=apply(c,S); if(s>=0) g[s][c]+=acc; } else for(size_t c=P;c-->0;){ acc+=f[S][c]; int s=apply(c,S); if(s>=0) g[s][c]+=acc; } } f.swap(g); }
  u128 s=0; for(auto&v:f) for(auto x:v) s+=x; return s; }
static int runFixed(char**argv){ auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } } ofstream out(argv[3],ios::app);
  for(auto&nm:names){ smatch m; int cells=0; function<u128(int)> val; string fam; if(rxm(nm.second,m,"^Number of length (\\d+)\\+2 0\\.\\.n arrays with the medians of every three consecutive terms nondecreasing\\.?$")){ int L=stoi(m[1])+2; cells=L; val=[L](int n){return medFixed(L,n);}; fam="medians_fixed_length_0..n"; }
    else if(rxm(nm.second,m,"^Number of (\\d) ?X ?(\\d) 0\\.\\.n arrays with (?:rows and columns in lexicographically nondecreasing order|rows in lexicographically nondecreasing order and columns in (nonincreasing) order)\\.?$")){ int R=stoi(m[1]),C=stoi(m[2]),d=m[3].matched?-1:1; cells=R*C; val=[=](int n){return lexFixed(R,C,n,d);}; fam="lex_fixed_shape_0..n"; } else continue;
    const Spec&s=specs.at(nm.first); long hi=s.offset+max<long>(s.terms.size(),cells+1); vector<string> v; bool ok=true; long matched=0,done=0; map<long,string> a; for(long n=s.offset;n<hi;n++){ if(n>s.offset+cells+1&&n>=(cells==16?18:14)) break; /* more than enough for the proof */ a[n]=u128s(val(n)); long i=n-s.offset; if(i<(long)s.terms.size()){ done++; if(a[n]==s.terms[i]) matched++; else ok=false; } }
    ostringstream os; os<<"{\"id\":\""<<nm.first<<"\",\"family\":\""<<fam<<"\",\"terms_checked\":"<<done<<",\"terms_matched\":"<<matched<<",\"method\":\"a(n) is a polynomial in n of degree <= "<<cells<<" for all n>=0 (order types, METHOD.md section 1); the claim is a polynomial of degree at most that and agrees with exactly computed a(n) at "<<cells+1<<" or more consecutive n\",\"claims\":["; bool all=true;
    for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; int r=c.c.size(); bool good=true; string how; // the claim must be a polynomial claim: coefficients of (E-1)^r with r<=cells+1
      { vector<i64> b(1,1); for(int i=0;i<r;i++){ b.push_back(0); for(int j=(int)b.size()-1;j>0;j--) b[j]-=b[j-1]; } for(int i=0;i<r;i++) if(c.c[i]!=to_string(-b[i+1])) good=false; } if(!good||r>cells+1) { good=false; how="not a polynomial claim of small degree"; }
      if(good){ // a satisfies (E-1)^(cells+1) a = 0; the defect of (E-1)^r satisfies (E-1)^(cells+1-?): test cells+1 consecutive defects or, with r=cells+1, nothing is left
        long from=c.N; for(long n=from;n<from+cells+1-r+0;n++){ (void)n; }
        // defect e(n)=((E-1)^r a)(n) is a polynomial of degree <= cells-r, so cells-r+1 zeros prove it (none needed for r=cells+1)
        vector<__int128> A2; long lo=c.N-r; long need=cells-r+1; for(long n=lo;n<c.N+need;n++){ if(!a.count(n)) a[n]=u128s(val(n)); } for(long n=c.N;n<c.N+need&&good;n++){ __int128 e=0; auto P=[&](const string&t){ __int128 x=0; for(char ch:t) if(ch!='-') x=x*10+(ch-'0'); return t[0]=='-'?-x:x; }; e=P(a[n]); for(int i=0;i<r;i++) e-=P(c.c[i])*P(a[n-1-i]); if(e!=0){ good=false; how="fails at "+to_string(n); } }
        for(auto&q:c.vals) if(good){ if(!a.count(q.first)) a[q.first]=u128s(val(q.first)); if(a[q.first]!=q.second){ good=false; how="initial value at "+to_string(q.first)+": a="+a[q.first]+" claim="+q.second; } } if(good) how="polynomial of degree "+to_string(r-1)+", "+to_string(max<long>(need,0))+" zero defects and "+to_string(c.vals.size())+" values"; }
      all&=good; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<(good?"PROVED":"FALSE")<<"\",\"how\":\""<<how<<"\"}"; }
    os<<"],\"status\":\""<<(!ok||matched<4?"MODEL_MISMATCH":all?"PROVED":"PARTIAL")<<"\"}\n"; out<<os.str(); cerr<<os.str(); }
  return 0; }

// ---------------------------------------------------------------------------------------------------------------------
// ehrhart mode: families where a(n) counts lattice points of dilated rational polytopes (proofs in METHOD.md, sections 2 and 3).
//   a(n) is a quasi-polynomial annihilated by prod_e Phi_e(E)^mu(e), mu(e) = 1+dim(affine span of the vertices whose denominator is divisible by e); D = its degree.
//   A claimed recurrence of order r holds for all n in the range of validity if its defect vanishes at D consecutive n there (all in the range).
typedef __int128 I; typedef vector<I> VI;
static I igcd(I a,I b){ if(a<0)a=-a; if(b<0)b=-b; while(b){ I t=a%b;a=b;b=t; } return a; }
struct ExactRank{ vector<pair<int,VI>> rows; void add(VI v){ const I lim=(I)1<<60; for(auto&pr:rows){ int p=pr.first; const VI&r=pr.second; if(v[p]!=0){ I a=r[p],b=v[p],g=0; for(size_t i=0;i<v.size();i++){ v[i]=a*v[i]-b*r[i]; g=igcd(g,v[i]); } if(g>1) for(auto&x:v) x/=g; for(auto&x:v) if(x>lim||x<-lim){ cerr<<"overflow in exact rank\n"; exit(3);} } } for(size_t i=0;i<v.size();i++) if(v[i]!=0){ rows.push_back({(int)i,v}); return; } } };
static int degreeBound(const set<pair<int,vector<int>>>&pts,int full,string&muText){ set<int> E; map<int,vector<const vector<int>*>> by; for(auto&p:pts){ by[p.first].push_back(&p.second); for(int e=1;e<=p.first;e++) if(p.first%e==0) E.insert(e); } int D=0; muText=""; for(int e:E){ ExactRank R; for(auto&b:by) if(b.first%e==0) for(auto*v:b.second){ if((int)R.rows.size()>=full) break; R.add(VI(v->begin(),v->end())); } int ph=0; for(int i=1;i<=e;i++) ph+=__gcd(i,e)==1; D+=ph*(int)R.rows.size(); muText+=(muText.empty()?"":",")+to_string(e)+":"+to_string(R.rows.size()); } return D; }
static I toI(const string&t){ I x=0; for(char c:t) if(isdigit(c)) x=x*10+(c-'0'); return t[0]=='-'?-x:x; }
// L[n] for consecutive n; quasi-polynomial for all n>=lo contained in L
static bool finishQuasi(const Spec&s,const string&fam,const map<long,I>&L,long lo,int D,const string&method,ostream&out){ int chk=0,ok=0; for(size_t i=0;i<s.terms.size();i++){ auto it=L.find(s.offset+(long)i); if(it==L.end()) continue; chk++; ok+=it->second==toI(s.terms[i]); } bool all=true; ostringstream os; os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<fam<<"\",\"terms_checked\":"<<chk<<",\"terms_matched\":"<<ok<<",\"method\":\""<<method<<"\",\"claims\":[";
  for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; int r=c.c.size(); vector<I> cc; for(auto&x:c.c) cc.push_back(toI(x)); long cnt=0,bad=LONG_MAX,first=LONG_MAX,last=0; for(auto&x:L){ long n=x.first; if(n-r<lo||!L.count(n-r)) continue; I e=x.second; for(int i=0;i<r;i++) if(cc[i]!=0) e-=cc[i]*L.at(n-1-i); cnt++; first=min(first,n); last=n; if(e!=0&&bad==LONG_MAX) bad=n; } string st="PROVED",how=to_string(cnt)+" zero defects in a row (n="+to_string(first)+".."+to_string(last)+"), needed "+to_string(D); if(bad!=LONG_MAX){st="FALSE";how="defect not 0 at "+to_string(bad);} else if(cnt<D||c.N-r<lo){st="UNDECIDED";how="too few defects computed";} else for(auto&q:c.vals){ auto it=L.find(q.first); if(it==L.end()||it->second!=toI(q.second)){st="FALSE";how="initial value at "+to_string(q.first);break;} }
    all&=st=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<st<<"\",\"how\":\""<<how<<"\"}"; }
  string st=ok<chk||chk<4?"MODEL_MISMATCH":all?"PROVED":"PARTIAL"; os<<"],\"status\":\""<<st<<"\"}\n"; out<<os.str()<<flush; cerr<<s.id<<" "<<st<<"\n"; return st=="PROVED"; }
// galley: "m X n -1,1 arrays, sum i*x(i,j)=0 [and sum x(i,j)=0], rows nondecreasing".  Row i is -1..-1 1..1 with p_i entries 1, 0<=p_i<=n, and row sum 2p_i-n:
//   a(n)=#{p in [0,n]^m : sum i*p_i = n*m(m+1)/4 [, sum p_i = n*m/2]}.
static u128 galley(int m,int c,int n){ if(((long)n*m*(m+1))%4) return 0; if(c==2&&(n*m)%2) return 0; long T=(long)n*m*(m+1)/4;
  if(c==1){ vector<u128> f(T+1,0),g,h; f[0]=1; for(int i=1;i<=m;i++){ g=f; for(long t=i;t<=T;t++) g[t]+=g[t-i]; h.assign(T+1,0); for(long t=0;t<=T;t++) h[t]=g[t]-(t>=(long)i*(n+1)?g[t-(long)i*(n+1)]:0); f.swap(h); } return f[T]; }
  int hh=(m+1)/2; long S=(long)n*m/2,target=T-hh*S; // use sum (i-hh)*p_i; two halves of at most 6 rows each, counts <= (n+1)^6 < 2^64
  auto half=[&](const vector<int>&w,long&lo,long&W,long&Smax){ lo=0; long hi=0; for(int x:w){ if(x<0) lo+=(long)x*n; else hi+=(long)x*n; } W=hi-lo+1; Smax=(long)w.size()*n; vector<u64> f((Smax+1)*W,0),g; f[0-lo]=1; long top=0; for(int x:w){ g.assign((Smax+1)*W,0); top+=n; for(long s=0;s<=top;s++){ u64*G=&g[s*W]; const u64*F=&f[s*W]; for(long t=0;t<W;t++) G[t]=F[t]; if(s>=1){ const u64*G1=&g[(s-1)*W]; for(long t=max(0L,(long)x),b=min(W,W+x);t<b;t++) G[t]+=G1[t-x]; } if(s>=n+1){ const u64*F1=&f[(s-n-1)*W]; long sh=(long)x*(n+1); for(long t=max(0L,sh),b=min(W,W+sh);t<b;t++) G[t]-=F1[t-sh]; } } f.swap(g); } return f; };
  vector<int> A,B; for(int i=1;i<=m;i++) ((i-1)%4==0||(i-1)%4==3?A:B).push_back(i-hh); long la,Wa,Sa,lb,Wb,Sb; auto F=half(A,la,Wa,Sa),G=half(B,lb,Wb,Sb); u128 r=0; for(long s=max(0L,S-Sb);s<=min(S,Sa);s++) for(long t=0;t<Wa;t++){ u64 x=F[s*Wa+t]; if(!x) continue; long o=target-(t+la)-lb; if(o<0||o>=Wb) continue; r+=(u128)x*G[(S-s)*Wb+o]; } return r; }
static bool galleyProof(const Spec&s,int m,int c,ostream&out){ // vertices: all but c coordinates 0 or 1, the c free ones solve the linear system
  set<pair<int,vector<int>>> pts; int T4=m*(m+1),H2=m; for(int a=1;a<=m;a++) for(int b=(c==2?a+1:a);b<=(c==2?m:a);b++) for(int mask=0;mask<(1<<m);mask++){ if((mask>>(a-1)&1)||(mask>>(b-1)&1)) continue; int sm=0,cn=0; for(int i=1;i<=m;i++) if(mask>>(i-1)&1){ sm+=i; cn++; } long na,da,nb=0,db=1; if(c==1){ na=T4-4*sm; da=4*a; } else { nb=(T4-4*sm)-2*a*(H2-2*cn); db=4*(b-a); /* q_b = nb/db */ na=(long)(H2-2*cn)*2*(b-a)-nb; da=db; } if(na<0||na>da||nb<0||nb>db) continue; long g=__gcd(na,da); na/=g; da/=g; g=__gcd(nb,db); nb/=g; db/=g; int d=da/__gcd(da,db)*db; vector<int> v(m+1,0); v[m]=d; for(int i=1;i<=m;i++) if(mask>>(i-1)&1) v[i-1]=d; v[a-1]=na*(d/da); if(c==2) v[b-1]=nb*(d/db); pts.insert({d,v}); }
  string mu; int D=degreeBound(pts,m-c+1,mu),r=0; for(auto&x:s.claims) r=max(r,(int)x.c.size()); int K=(D+r)/2+2; cerr<<s.id<<" vertices "<<pts.size()<<" mu "<<mu<<" D "<<D<<" r "<<r<<" K "<<K<<"\n"; map<long,I> L; for(int n=0;n<=K;n++) L[n]=(I)galley(m,c,n); L[-1]=0; int dim=m-c; for(int n=2;n<=K+2;n++) L[-n]=dim%2?-L[n-2]:L[n-2];
  return finishQuasi(s,"galley_ehrhart",L,-1000000000L,D,"a(n) = lattice points of nP, P = {p in [0,1]^"+to_string(m)+": sum i p_i = "+to_string(m*(m+1))+"/4"+(c==2?", sum p_i = "+to_string(m)+"/2":"")+"}: quasi-polynomial for all integers n (Ehrhart; a(-n)=(-1)^"+to_string(dim)+" a(n-2) by reciprocity), annihilated by a polynomial of degree "+to_string(D)+" read off the vertices (METHOD.md section 2)",out); }
// cone: t sorted 0/1 lines of length k with unbounded cross sums; m_v = number of lines equal to v (position 1 = most significant bit).  See METHOD.md section 3.
//   pop = direction of the line sums (0: no condition), lex = cross positions lexicographically nondecreasing, g = direction of the cross sums.
static int bitOf(int v,int j,int k){ return v>>(k-1-j)&1; }
static bool coneProof(const Spec&s,int pop,bool lex,int g,int shift,ostream&out){ const int k=3,V=8; auto de=[&](int v,int j){ return bitOf(v,j+1,k)-bitOf(v,j,k); }; set<pair<int,vector<int>>> pts;
  auto put=[&](vector<int> u){ int gg=0,d=0; for(int x:u) gg=__gcd(gg,x); if(!gg) return; for(int&x:u){ if(x<0) return; x/=gg; d+=x; } for(int j=0;j<2;j++){ int t=0; for(int v=0;v<V;v++) t+=g*de(v,j)*u[v]; if(t<0) return; } pts.insert({d,u}); };
  for(int a=0;a<V;a++){ vector<int> u(V,0); u[a]=1; put(u); for(int b=a+1;b<V;b++){ for(int j=0;j<2;j++){ int x=de(a,j),y=de(b,j); if(x*y<0){ vector<int> u(V,0); u[a]=1; u[b]=1; put(u); } } // one cross sum equality, x*m_a+y*m_b=0 with x,y=+-1
      for(int c=b+1;c<V;c++){ int A[2][3]={{de(a,0),de(b,0),de(c,0)},{de(a,1),de(b,1),de(c,1)}}; int n[3]={A[0][1]*A[1][2]-A[0][2]*A[1][1],A[0][2]*A[1][0]-A[0][0]*A[1][2],A[0][0]*A[1][1]-A[0][1]*A[1][0]}; if(n[0]<0||n[1]<0||n[2]<0) for(int&x:n) x=-x; if(n[0]>0&&n[1]>0&&n[2]>0){ vector<int> u(V,0); u[a]=n[0]; u[b]=n[1]; u[c]=n[2]; put(u); } } } }
  string mu; int D=degreeBound(pts,V,mu),r=0; long mxN=0; for(auto&x:s.claims){ r=max(r,(int)x.c.size()); mxN=max(mxN,x.N); } int N=max<long>(D+r+2,mxN+D+1)+shift,W=2*N+1; cerr<<s.id<<" rays "<<pts.size()<<" mu "<<mu<<" D "<<D<<" r "<<r<<" N "<<N<<"\n";
  typedef vector<i64> Arr; auto at=[&](int t,int x,int y){ return ((size_t)t*W+x)*W+y; }; map<pair<int,int>,Arr> st; { Arr z((size_t)(N+1)*W*W,0); z[at(0,N,N)]=1; st[{0,-1}]=z; } // totals <= binomial(N+8,8) < 2^63 for N<=60
  if(N>60) return false; for(int v=0;v<V;v++){ int pc=__builtin_popcount(v),d0=de(v,0),d1=de(v,1); map<pair<int,int>,Arr> add; for(auto&x:st){ int tie=x.first.first,last=x.first.second; if(pop&&last>=0&&(pc-last)*pop<0) continue; int t2=tie; bool ok=true; if(lex) for(int j=0;j<2;j++) if(!(tie>>j&1)&&de(v,j)){ if(de(v,j)<0) ok=false; t2|=1<<j; } if(!ok) continue; auto&y=add[{t2,pop?pc:0}]; if(y.empty()) y=x.second; else for(size_t i=0;i<y.size();i++) y[i]+=x.second[i]; }
    for(auto&x:add){ Arr h(x.second.size(),0); for(int t=1;t<=N;t++) for(int p=0;p<W;p++) for(int q=0;q<W;q++){ int p0=p-d0,q0=q-d1; if(p0<0||p0>=W||q0<0||q0>=W) continue; h[at(t,p,q)]=x.second[at(t-1,p0,q0)]+h[at(t-1,p0,q0)]; } auto&y=st[x.first]; if(y.empty()) y=h; else for(size_t i=0;i<y.size();i++) y[i]+=h[i]; } }
  map<long,I> L; for(int t=1;t<=N;t++){ I sum=0; for(auto&x:st) for(int p=0;p<W;p++) for(int q=0;q<W;q++) if((p-N)*g>=0&&(q-N)*g>=0) sum+=x.second[at(t,p,q)]; L[t-shift]=sum; }
  return finishQuasi(s,"sorted_lines_cone",L,1-shift,D,"multiplicities m_v of the 8 possible lines; signed sum of Ehrhart functions of faces of the cone m>=0, cross sum inequalities; quasi-polynomial for t>=1 lines, annihilated by a polynomial of degree "+to_string(D)+" read off the extreme rays (METHOD.md section 3)",out); }
static int runEhrhart(int argc,char**argv){ auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } } ofstream out(argv[3],ios::app); set<string> only; for(int i=7;i<argc;i++) only.insert(argv[i]);
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; smatch m; const string&t=nm.second; auto it=specs.find(nm.first); if(it==specs.end()) continue; const Spec&s=it->second;
    if(rxm(t,m,"^Number of (\\d+) ?X ?n -1,1 arrays such that the sum over i=1\\.\\.(\\d+),j=1\\.\\.n of i\\*x\\(i,j\\) is zero(, the sum of x\\(i,j\\) is zero,)? and rows are nondecreasing .*$")){ if(m[1]==m[2]) galleyProof(s,stoi(m[1]),m[3].matched?2:1,out); continue; }
    if(rxm(t,m,"^Number of n ?X ?3 binary arrays with rows and columns lexicographically nondecreasing and (row and )?column sums (nondecreasing|nonincreasing)\\.?$")){ int g=ordOf(m[2]); coneProof(s,m[1].matched?g:0,true,g,0,out); continue; }
    if(rxm(t,m,"^Number of (n ?X ?3|3 ?X ?n) binary arrays with rows lexicographically nondecreasing and columns lexicographically nondecreasing and row sums nondecreasing and column sums nonincreasing\\.?$")){ bool rows=m[1].str()[0]=='n'; coneProof(s,rows?1:-1,true,rows?-1:1,0,out); continue; } // lines = rows, or lines = columns
    // columns sorted by the weighted sum 1*x1+4*x2+9*x3 (all 8 values differ), so a matrix is a multiset of n+1 columns; row sums nondecreasing are the cross sums
    if(rxm(t,m,"^Number of \\(2\\+1\\) X \\(n\\+1\\) 0\\.\\.1 arrays x\\(i,j\\) with row sums sum\\{x\\(i,j\\), j=1\\.\\.n\\+1\\} nondecreasing, and column sums sum\\{i\\^2\\*x\\(i,j\\), i=1\\.\\.2\\+1\\} nondecreasing\\.?$")){ coneProof(s,0,false,1,1,out); continue; } }
  return 0; }

int main(int argc,char**argv){
  TT={ {"block2x2","in the i direction and",block2x2}, {"consec","consecutive values in every row and column",consec}, {"medseq","length n\\+2 .*medians of every three consecutive terms",medseq}, {"noinc","no increasing sequence of length 3",noinc},
    {"lex","lexicographic.*mistake|horizontal differences mod 3|divisible by 3|arrays with row sums nondecreasing and columns lex|rows in nondecreasing lexicographic order and columns in nonincreasing|\\d+ ?X ?n binary arrays with rows and columns lex",lexmodel}, {"unimodal","unimodal",unimodal}, {"steps01","increasing by 0 or 1",steps01}, {"addones","whose sum with another",addones}, {"sumsadj","no adjacent elements equal",sumsadj} };
  if(argc>=7&&string(argv[6])=="fixed") return runFixed(argv);
  if(argc>=7&&string(argv[6])=="ehrhart") return runEhrhart(argc,argv);
  if(argc>=7&&string(argv[6])=="exact"){ vector<char*> av(argv,argv+6); for(int i=7;i<argc;i++) av.push_back(argv[i]); return runExact(av.size(),av.data(),TT,"initial values beyond the published terms were compared with exact values computed from the automaton"); }
  if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids or template tags]\n"; return 1; }
  vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  set<string> ids,tags; for(int i=6;i<argc;i++){ string s=argv[i]; bool tag=false; for(auto&t:TT) if(t.tag==s) tag=true; (tag?tags:ids).insert(s); }
  for(auto&t:TT){ if(!tags.empty()&&!tags.count(t.tag)) continue; regex rx(t.rx); vector<string> a; for(auto&n:names) if((ids.empty()||ids.count(n.first))&&regex_search(n.second,rx)) a.push_back(n.first); if(a.empty()) continue;
    vector<char*> av; for(int i=0;i<6;i++) av.push_back(argv[i]); for(auto&s:a) av.push_back((char*)s.c_str()); cerr<<"== "<<t.tag<<" "<<a.size()<<"\n"; runAll(av.size(),av.data(),t.tag,t.model); }
  return 0; }
