// Slice avoid_hv_2 of the OEIS "Empirical" sequences.  All models are read off the NAME only.
// usage: avoid_hv_2 SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
#include "../tm.hpp"
typedef unsigned int u32;

// ---------------------------------------------------------------------------------------------------------------------
// TEMPLATE 1: "Number of nXk 0..1 arrays avoiding abc and def horizontally and ghi and jkl vertically."  (also "kXn")
//   nXk = n rows, k columns; a horizontal pattern sits in three consecutive cells of a row (read left to right), a
//   vertical one in three consecutive cells of a column (read downwards).  The array grows line by line in the direction n:
//   for nXk a line is a row, for kXn a line is a column.  A line is admissible if it has none of the patterns that lie
//   inside a line.  In the direction of growth every one of the W = k cells of the line runs its own small word automaton
//   (Aho-Corasick for two words of length 3: the last two letters, or fewer at the beginning), and that automaton is
//   minimised: two histories are the same if every continuation is allowed after both or after none.
//   STATE = the W-tuple of these minimal automaton states.  Paths from the empty array (n=0) <-> arrays without a pattern,
//   one to one, so a(n) = start*M^n*1 for all n>=0, with a(0)=1 for the empty array.
struct WordDfa{ int q; vector<int> cls; vector<array<int,4>> d; int start; }; // d[c][letter] = next class or -1 (pattern completed)
static WordDfa wordDfa(const vector<string>&pats,int q){ // histories: words of length 0,1,2
  vector<string> S={""}; for(int a=0;a<q;a++) S.push_back(string(1,'0'+a)); for(int a=0;a<q;a++) for(int b=0;b<q;b++) S.push_back(string(1,'0'+a)+char('0'+b));
  map<string,int> id; for(size_t i=0;i<S.size();i++) id[S[i]]=i; int m=S.size(); vector<array<int,4>> nx(m);
  for(int i=0;i<m;i++) for(int a=0;a<4;a++){ nx[i][a]=-1; if(a>=q) continue; string t=S[i]+char('0'+a); bool bad=false; for(auto&p:pats) if(t.size()>=p.size()&&t.compare(t.size()-p.size(),p.size(),p)==0) bad=true; if(bad) continue; if(t.size()>2) t=t.substr(t.size()-2); nx[i][a]=id[t]; }
  vector<int> c(m,0); int nc=1; while(true){ map<vector<int>,int> M; vector<int> c2(m); for(int i=0;i<m;i++){ vector<int> s={c[i]}; for(int a=0;a<q;a++) s.push_back(nx[i][a]<0?-1:c[nx[i][a]]); c2[i]=M.emplace(s,(int)M.size()).first->second; } c=c2; if((int)M.size()==nc) break; nc=M.size(); }
  WordDfa D; D.q=q; D.cls=c; D.d.assign(nc,{-1,-1,-1,-1}); for(int i=0;i<m;i++) for(int a=0;a<q;a++) D.d[c[i]][a]=nx[i][a]<0?-1:c[nx[i][a]]; D.start=c[0]; return D; }
static bool model_avoid2(const Spec&s,const string&name,Automaton&A){
  static const regex rx("^Number of (?:(\\d+) ?X ?n|n ?X ?(\\d+)) 0\\.\\.1 arrays avoiding ([01]) ([01]) ([01]) and ([01]) ([01]) ([01]) horizontally and ([01]) ([01]) ([01]) and ([01]) ([01]) ([01]) vertically\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool rowsFixed=m[1].matched; int W=stoi(rowsFixed?m[1]:m[2]); if(W>9) return false;
  auto w=[&](int i){ return m[i].str()+m[i+1].str()+m[i+2].str(); }; vector<string> H={w(3),w(6)},V={w(9),w(12)};
  const vector<string>&inside=rowsFixed?V:H,&along=rowsFixed?H:V; // rowsFixed: lines are columns
  WordDfa D=wordDfa(along,2); vector<u32> lines; for(u32 x=0;x<(1u<<W);x++){ bool ok=true; for(int j=0;j+2<W&&ok;j++) for(auto&p:inside) if((x>>j&1)==u32(p[0]-'0')&&(x>>(j+1)&1)==u32(p[1]-'0')&&(x>>(j+2)&1)==u32(p[2]-'0')) ok=false; if(ok) lines.push_back(x); }
  u64 k0=0; for(int j=0;j<W;j++) k0|=(u64)D.start<<(3*j);
  A=build<u64,hash<u64>>(0,{{k0,1}},[&](u64 key,auto emit){ for(u32 x:lines){ u64 t=0; bool ok=true; for(int j=0;j<W;j++){ int c=D.d[key>>(3*j)&7][x>>j&1]; if(c<0){ok=false;break;} t|=(u64)c<<(3*j); } if(ok) emit(t,1); } },[&](u64)->i64{ return 1; },400000);
  return true; }

// ---------------------------------------------------------------------------------------------------------------------
// TEMPLATE 2: "Number of nXk 0..q arrays avoiding 11 horizontally, 22 vertically and 00 antidiagonally" and the variants
//   "... 00 diagonally or antidiagonally", "... 33 antidiagonally and 00 diagonally".  aa horizontally: a cell a with a right
//   neighbour a; vertically: with a lower neighbour a; diagonally: with a lower right neighbour a; antidiagonally: with a
//   lower left neighbour a.  All rules concern two adjacent rows, so STATE = the last row (base q+1), start: the empty array.
static bool model_pairs(const Spec&s,const string&name,Automaton&A){
  static const regex rx("^Number of n ?X ?(\\d+) 0\\.\\.(\\d) arrays avoiding (.*)\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int W=stoi(m[1]),q=stoi(m[2])+1; string t=m[3]; while(!t.empty()&&t.back()=='.') t.pop_back();
  // grammar: item (", "|" and ") item ... ; item = "aa direction" or "aa diagonally or antidiagonally"
  vector<pair<int,int>> rules; // (letter, direction) direction 0 = right, 1 = down, 2 = down right, 3 = down left
  static const regex item("^(\\d)(\\d) (horizontally|vertically|antidiagonally|diagonally)( or antidiagonally)?(, | and |$)"); string u=t; while(!u.empty()){ smatch k; if(!regex_search(u,k,item)) return false; if(k[1]!=k[2]) return false; int a=k[1].str()[0]-'0'; string d=k[3]; rules.push_back({a,d=="horizontally"?0:d=="vertically"?1:d=="diagonally"?2:3}); if(k[4].matched&&k[4].length()){ if(d!="diagonally") return false; rules.push_back({a,3}); } u=k.suffix(); }
  if(rules.empty()) return false; u64 R=1; for(int i=0;i<W;i++) R*=q; auto dig=[&](u64 r){ vector<int> v(W); for(int i=0;i<W;i++){ v[i]=r%q; r/=q; } return v; }; vector<vector<int>> rows; for(u64 r=0;r<R;r++){ auto v=dig(r); bool ok=true; for(auto&g:rules) if(g.second==0) for(int j=0;j+1<W;j++) if(v[j]==g.first&&v[j+1]==g.first) ok=false; if(ok) rows.push_back(v); }
  int N=rows.size(); A=build<int,hash<int>>(0,{{-1,1}},[&](int key,auto emit){ for(int b=0;b<N;b++){ bool ok=true; if(key>=0) for(auto&g:rules) if(g.second) for(int j=0;j<W&&ok;j++){ int jj=j+(g.second==1?0:g.second==2?1:-1); if(jj>=0&&jj<W&&rows[key][j]==g.first&&rows[b][jj]==g.first) ok=false; } if(ok) emit(b,1); } },[&](int)->i64{ return 1; },400000);
  return true; }

// ---------------------------------------------------------------------------------------------------------------------
// TEMPLATE 3: "Number of nXk 0..q arrays avoiding the pattern z z+1 z horizontally and z z-1 z vertically."
//   STATE = the last two rows (or fewer); a new row must have no z,z+1,z in three consecutive cells and must not complete
//   z,z-1,z in a column.
static bool model_zpat(const Spec&s,const string&name,Automaton&A){
  static const regex rx("^Number of n ?X ?(\\d+) 0\\.\\.(\\d) arrays avoiding the pattern z z\\+1 z horizontally and z z-1 z vertically\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int W=stoi(m[1]),q=stoi(m[2])+1; u64 R=1; for(int i=0;i<W;i++) R*=q; vector<vector<int>> rows; for(u64 r=0;r<R;r++){ vector<int> v(W); u64 x=r; for(int i=0;i<W;i++){ v[i]=x%q; x/=q; } bool ok=true; for(int j=0;j+2<W;j++) if(v[j+1]==v[j]+1&&v[j+2]==v[j]) ok=false; if(ok) rows.push_back(v); }
  long N=rows.size(); A=build<long,hash<long>>(0,{{0,1}},[&](long key,auto emit){ long a=key/(N+1),b=key%(N+1); /* a = second last, b = last row, 0 = none */ for(long c=1;c<=N;c++){ bool ok=true; if(a) for(int j=0;j<W&&ok;j++) if(rows[b-1][j]==rows[a-1][j]-1&&rows[c-1][j]==rows[a-1][j]) ok=false; if(ok) emit(b*(N+1)+c,1); } },[&](long)->i64{ return 1; },400000);
  return true; }

// ---------------------------------------------------------------------------------------------------------------------
// TEMPLATE 4 (not an automaton in n; full proof in METHOD.md): "Number of k-bead necklaces labeled with numbers -n..n [not]
//   allowing reversal, with sum zero and avoiding the pattern(s) z z+1 z+2 [and z z-1 z-2]."
//   = orbits of the cyclic group C_k (not allowing reversal) or the dihedral group D_k (allowing reversal) on the words
//   x_0..x_{k-1} over -n..n with sum 0 in which no three cyclically consecutive letters are z,z+1,z+2 (nor z,z-1,z-2).
//   Burnside: |G| a(n) = sum_g #(good words fixed by g); inclusion-exclusion over the set S of places where the pattern is
//   forced:  = sum_g sum_S (-1)^|S| #{x: x_{g(i)}=x_i, pattern at every place of S, sum 0, -n<=x_i<=n}.  The equations tie the
//   positions into blocks j = 1..m with L_j positions, offsets 0..w_j (sum of all offsets: s), one free number each:
//     f(n) = #{ v : 0<=v_j<=2n-w_j, sum L_j v_j = kn-s },   sum L_j = k.
//   For n >= n1(f), explicit below, f is annihilated by prod_j (E^(L_j)-1), hence by Q_k = prod_{i=1..k}(E^i-1), order
//   D = k(k+1)/2 (E = shift n->n+1).  So the defect of a claimed recurrence of order r is annihilated by Q_k from n1+r on:
//   D zero defects in a row from max(N,n1+r) on, together with the zero defects from N up to there, prove the claim.
struct NeckSig{ vector<pair<int,int>> b; int s; bool operator<(const NeckSig&o)const{ return tie(b,s)<tie(o.b,o.s); } };
static bool neckName(const string&name,int&k,bool&dihedral,vector<int>&sg){
  static const regex rx("^Number of (\\d+)-bead necklaces labeled with numbers -n\\.\\.n (not )?allowing reversal, with sum zero and avoiding the patterns? z z\\+1 z\\+2( and z z-1 z-2)?\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; k=stoi(m[1]); dihedral=!m[2].matched; sg={1}; if(m[3].matched) sg.push_back(-1); return k>=3&&k<=9&&(!dihedral||sg.size()==2); }
static map<NeckSig,i64> neckTerms(int k,bool dihedral,const vector<int>&sg){ // signature -> signed multiplicity in |G|*a(n)
  map<NeckSig,i64> R; vector<vector<int>> G; for(int j=0;j<k;j++){ vector<int> g(k),h(k); for(int i=0;i<k;i++){ g[i]=(i+j)%k; h[i]=((j-i)%k+k)%k; } G.push_back(g); if(dihedral) G.push_back(h); }
  int E=k*sg.size(); for(auto&g:G) for(u32 S=0;S<(1u<<E);S++){ vector<vector<pair<int,int>>> ad(k); auto eq=[&](int a,int b,int d){ ad[a].push_back({b,d}); ad[b].push_back({a,-d}); }; /* x_b=x_a+d */
    for(int i=0;i<k;i++) eq(i,g[i],0); for(int e=0;e<E;e++) if(S>>e&1){ int i=e%k,t=sg[e/k]; eq(i,(i+1)%k,t); eq(i,(i+2)%k,2*t); }
    vector<int> o(k),seen(k,0); bool ok=true; NeckSig q; q.s=0; for(int i=0;i<k&&ok;i++) if(!seen[i]){ vector<int> C={i}; seen[i]=1; o[i]=0; for(size_t z=0;z<C.size()&&ok;z++) for(auto&a:ad[C[z]]){ if(!seen[a.first]){ seen[a.first]=1; o[a.first]=o[C[z]]+a.second; C.push_back(a.first); } else if(o[a.first]!=o[C[z]]+a.second) ok=false; } if(!ok) break; int lo=1000,hi=-1000; for(int c:C){ lo=min(lo,o[c]); hi=max(hi,o[c]); } for(int c:C) q.s+=o[c]-lo; q.b.push_back({(int)C.size(),hi-lo}); }
    if(!ok) continue; sort(q.b.begin(),q.b.end()); R[q]+=__builtin_popcount(S)&1?-1:1; }
  for(auto it=R.begin();it!=R.end();) if(it->second==0) it=R.erase(it); else ++it; return R; }
static i64 neckCount(const NeckSig&q,int k,int n){ long T=(long)k*n-q.s; if(T<0) return 0; vector<i64> f(T+1,0); f[0]=1; for(auto&b:q.b){ vector<i64> h(T+1,0); for(long v=0;v<=2*n-b.second;v++) for(long t=0;t+v*b.first<=T;t++) h[t+v*b.first]+=f[t]; f.swap(h); } return f[T]; }
static long neckStart(const NeckSig&q,int k){ // least n such that from there on every term of the expansion is in its final regime
  long n1=0; int m=q.b.size(); for(auto&b:q.b) while(2*n1+1-b.second<0) n1++;
  for(u32 J=0;J<(1u<<m);J++){ long al=k,be=-q.s; for(int j=0;j<m;j++) if(J>>j&1){ al-=2*q.b[j].first; be+=(long)q.b[j].first*(q.b[j].second-1); } if(al>0) while(al*n1+be<0) n1++; if(al<0) while(al*n1+be>=0) n1++; }
  return n1; }
static i64 neckBrute(int k,bool dihedral,const vector<int>&sg,int n){ // straight from the name: list all words, keep the least one of every orbit
  vector<int> x(k,-n); i64 c=0; while(true){ int s=0; for(int v:x) s+=v; if(s==0){ bool ok=true; for(int i=0;i<k&&ok;i++) for(int t:sg) if(x[(i+1)%k]==x[i]+t&&x[(i+2)%k]==x[i]+2*t) ok=false; if(ok){ bool least=true; vector<int> y(k); for(int j=0;j<k&&least;j++) for(int r=0;r<=(dihedral?1:0);r++){ for(int i=0;i<k;i++) y[i]=x[(((r?-i:i)+j)%k+k)%k]; if(y<x) least=false; } c+=least; } }
    int i=k-1; while(i>=0&&x[i]==n) x[i--]=-n; if(i<0) break; x[i]++; } return c; }
static void necklaces(int argc,char**argv){ if(argc<6) return; auto specs=loadSpecs(argv[1]); set<string> only,done; for(int i=6;i<argc;i++) only.insert(argv[i]); { ifstream f(argv[3]); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos) done.insert(l.substr(l.find("\"id\":\"")+6,7)); }
  ifstream f(argv[2]); string l; ofstream out(argv[3],ios::app); while(getline(f,l)){ auto t=l.find('\t'); string id=l.substr(0,t),name=l.substr(t+1); int k; bool dih; vector<int> sg; if((!only.empty()&&!only.count(id))||done.count(id)||!specs.count(id)||!neckName(name,k,dih,sg)) continue; const Spec&s=specs[id];
    auto R=neckTerms(k,dih,sg); long n1=0; for(auto&e:R) n1=max(n1,neckStart(e.first,k)); int D=k*(k+1)/2,ord=dih?2*k:k; vector<__int128> a; auto need=[&](long n){ while((long)a.size()<=n){ __int128 v=0; for(auto&e:R) v+=(__int128)e.second*neckCount(e.first,k,a.size()); if(v%ord!=0){ cerr<<id<<": Burnside sum not divisible\n"; exit(5);} a.push_back(v/ord); } return a[n]; };
    auto str=[&](__int128 v){ string r; bool neg=v<0; if(neg) v=-v; do{ r+=char('0'+(int)(v%10)); v/=10; }while(v); if(neg) r+='-'; reverse(r.begin(),r.end()); return r; };
    int bmax=k<=4?12:k==5?8:k==6?5:4; bool brute=true; for(int n=0;n<=bmax;n++) if(need(n)!=neckBrute(k,dih,sg,n)) brute=false;
    int cnt=0,mat=0; long bad=-1; for(size_t i=0;i<s.terms.size();i++){ cnt++; if(str(need(s.offset+i))==s.terms[i]) mat++; else if(bad<0) bad=s.offset+i; }
    ostringstream os; os<<"{\"id\":\""<<id<<"\",\"family\":\"avoid_hv_necklaces\",\"method\":\"Burnside and inclusion-exclusion; a(n) is annihilated by prod_{i=1..k}(E^i-1), order "<<D<<", for n>="<<n1<<" (proof: fam/avoid_hv_2/METHOD.md)\",\"signatures\":"<<R.size()<<",\"brute_force_n_up_to\":"<<bmax<<",\"brute_force_agrees\":"<<(brute?"true":"false")<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<mat; if(bad>=0) os<<",\"first_mismatch\":"<<bad;
    if(mat!=cnt||cnt<4||!brute){ os<<",\"status\":\"MODEL_MISMATCH\"}\n"; out<<os.str(); out.flush(); continue; }
    bool all=true; os<<",\"claims\":["; for(size_t c=0;c<s.claims.size();c++){ auto&C=s.claims[c]; long r=C.c.size(),last=max(C.N,n1+r)+D-1,fail=-1; string how; vector<i64> co; for(auto&z:C.c) co.push_back(stoll(z)); if(C.N-r<0){ fail=C.N; how="needs a(n) for negative n"; }
      for(long n=C.N;n<=last&&fail<0;n++){ __int128 x=need(n); for(int i=0;i<r;i++) x-=(__int128)co[i]*need(n-1-i); if(x!=0){ fail=n; how="defect is not 0"; } } for(auto&v:C.vals) if(fail<0&&str(need(v.first))!=v.second){ fail=v.first; how="initial value"; }
      if(fail<0) how="defects 0 for n="+to_string(C.N)+".."+to_string(last)+", which contain "+to_string(D)+" in a row from n1+r on"; all&=fail<0; os<<(c?",":"")<<"{\"claim\":"<<c<<",\"order\":"<<r<<",\"from\":"<<C.N<<",\"status\":\""<<(fail<0?"PROVED":"FALSE")<<"\",\"how\":\""<<how<<"\""; if(fail>=0) os<<",\"fails_at\":"<<fail; os<<"}"; }
    os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}\n"; out<<os.str(); out.flush(); } }

int main(int argc,char**argv){ necklaces(argc,argv); return runAll(argc,argv,"avoid_hv",[](const Spec&s,const string&name,Automaton&A)->bool{ return model_avoid2(s,name,A)||model_zpat(s,name,A)||model_pairs(s,name,A); }); }
