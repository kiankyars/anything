// links_tilings.cpp - models for the slice "links_tilings". Every model is read off the NAME; see the comment before each template.
// usage: links_tilings SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers]
#include "../tm.hpp"
typedef function<bool(const Spec&,const string&,Automaton&)> Model;
// shape "n X k", "nXk", "k X n", "kXn" -> (k, transposed)
static bool shape(const string&s,int&k,bool&tr){ smatch m; static const regex r("(?:(\\d+) ?X ?n\\b|\\bn ?X ?(\\d+))"); if(!regex_search(s,m,r)) return false; tr=m[1].matched; k=stoi(tr?m[1]:m[2]); return true; }

// ---------------------------------------------------------------- 1. graph colourings
// "G coloring a rectangular array: number of nXk 0..q-1 arrays where 0..q-1 label nodes of a graph with edges E and every array movement to
//  a <directions> neighbor moves along an edge of this graph [, with the array starting at 0]" = homomorphisms from the array graph to G.
// State = the last complete layer (row, or column for kXn). All neighbours lie in the same or in the next layer, so the layer is enough.
static bool mGraph(const Spec&,const string&name,Automaton&A){
  if(name.find("coloring a rectangular array")==string::npos) return false; smatch m; static const regex rx("number of ((?:\\d+ ?X ?n)|(?:n ?X ?\\d+)) 0\\.\\.(\\d+) arrays where 0\\.\\.(\\d+) label nodes of (.*?),? and every array movement to a (.*?) neighbor moves along an edge of this graph(, with the array starting at 0)?\\.?$");
  if(!regex_search(name,m,rx)) return false; int k; bool tr; if(!shape(m[1],k,tr)) return false; int q=stoi(m[2])+1; if(stoi(m[3])+1!=q||q>32||k>12) return false; string g=m[4],dir=m[5]; bool at0=m[6].matched;
  vector<u64> adj(q,0); auto edge=[&](int a,int b){ if(a>=q||b>=q) throw 1; adj[a]|=1ull<<b; adj[b]|=1ull<<a; }; smatch t;
  if(g.find("edges")!=string::npos){ static const regex e("(\\d+),(\\d+)"); string h=g.substr(g.find("edges")); int cnt=0; for(sregex_iterator i(h.begin(),h.end(),e),z;i!=z;++i){ edge(stoi((*i)[1]),stoi((*i)[2])); cnt++; } if(!cnt) return false; }
  else if(g.find("square grid graph")!=string::npos){ static const regex e("^(\\d+) ?X ?(\\d+) square grid graph coloring"); if(!regex_search(name,t,e)) return false; int a=stoi(t[1]),b=stoi(t[2]); if(a*b!=q) return false; for(int i=0;i<a;i++) for(int j=0;j<b;j++){ if(j+1<b) edge(i*b+j,i*b+j+1); if(i+1<a) edge(i*b+j,i*b+b+j); } }
  else if(g.find("fully triangulated")!=string::npos){ static const regex e("^(\\d+) ?X ?(\\d+) ?X ?(\\d+) triangular graph coloring"); if(!regex_search(name,t,e)) return false; int s=stoi(t[1]); if(s*(s+1)/2!=q) return false; auto id=[](int r,int c){return r*(r+1)/2+c;}; for(int r=0;r<s;r++) for(int c=0;c<=r;c++){ if(c<r) edge(id(r,c),id(r,c+1)); if(r+1<s){ edge(id(r,c),id(r+1,c)); edge(id(r,c),id(r+1,c+1)); } } }
  else return false;
  bool H,V,D,X; static const map<string,array<int,4>> dirs={{"horizontal or vertical",{1,1,0,0}},{"horizontal, diagonal or antidiagonal",{1,0,1,1}},{"horizontal or antidiagonal",{1,0,0,1}},{"horizontal or diagonal",{1,0,1,0}},{"horizontal, vertical or antidiagonal",{1,1,0,1}},{"horizontal, vertical or diagonal",{1,1,1,0}},{"king-move",{1,1,1,1}}};
  auto it=dirs.find(dir); if(it==dirs.end()) return false; H=it->second[0];V=it->second[1];D=it->second[2];X=it->second[3]; if(tr) swap(H,V);
  u64 full=q==64?~0ull:(1ull<<q)-1; auto get=[&](u64 s,int j){ return (int)(s>>(5*j)&31); };
  vector<pair<u64,i64>> st; function<void(int,u64)> go=[&](int j,u64 s){ if(j==k){ st.push_back({s,1}); return; } u64 c=full; if(j==0&&at0) c=1; if(j&&H) c&=adj[get(s,j-1)]; for(;c;c&=c-1) go(j+1,s|(u64)__builtin_ctzll(c)<<(5*j)); }; go(0,0);
  A=build<u64,hash<u64>>(1,st,[&](u64 p,auto emit){ function<void(int,u64)> g2=[&](int j,u64 s){ if(j==k){ emit(s,1); return; } u64 c=full; if(j&&H) c&=adj[get(s,j-1)]; if(V) c&=adj[get(p,j)]; if(D&&j) c&=adj[get(p,j-1)]; if(X&&j+1<k) c&=adj[get(p,j+1)]; for(;c;c&=c-1) g2(j+1,s|(u64)__builtin_ctzll(c)<<(5*j)); }; g2(0,0); },[](u64){return 1;},400000);
  return true; }

// ---------------------------------------------------------------- 2. reciprocal links
// "Number of ways to reciprocally link elements of an nXk array either to themselves or to exactly T <directions> neighbors [, without 3-loops | without
//  consecutive collinear links]" = subgraphs of the neighbour graph in which every vertex has degree 0 or T (T=1: matchings; T=2: disjoint cycles).
// State = for each cell of the next layer the links that arrive from the layer above (0; one link and its direction if collinearity matters; or 2),
// and, for "without 3-loops", for each adjacent pair whether both hang on the same cell above (then linking them would close a 3-loop).
static bool mLinks(const Spec&,const string&name,Automaton&A){
  smatch m; static const regex rx("^Number of ways to reciprocally link elements of an? (.*?) array either to themselves or to exactly (one|two) (.*?) neighbors?(, without 3-loops|, without consecutive collinear links)?\\.?$"); if(!regex_search(name,m,rx)) return false;
  int k; bool tr; if(!shape(m[1],k,tr)||k>9) return false; int T=m[2]=="one"?1:2; string d=m[3],w=m[4]; bool no3=w.find("3-loops")!=string::npos,nocol=w.find("collinear")!=string::npos; bool H,V,D,X; bool king=d=="king-move";
  H=king||d.find("horizontal")!=string::npos; V=king||d.find("vertical")!=string::npos; D=king||regex_search(d,regex("(^|[ ,])diagonal")); X=king||d.find("antidiagonal")!=string::npos; if(tr) swap(H,V);
  // per cell 3 bits: 0 none, 1 vertical, 2 diagonal (from upper left), 3 antidiagonal (from upper right), 4 two links, 5 one link (direction not needed); pair flags from bit 32
  auto next=[&](u64 s,auto emit){ int in[10]; bool cp[10]={0}; for(int j=0;j<k;j++){ in[j]=s>>(3*j)&7; cp[j]=s>>(32+j)&1; } bool h[11]={0},v[10]={0},g[10]={0},x[10]={0}; int deg[11];
    function<void(int)> go=[&](int j){ if(j==k){ // links of this layer are complete: arrivals below
        u64 t=0; int from[10][3],nf[10]; for(int c=0;c<k;c++){ nf[c]=0; int ty=0; if(v[c]){from[c][nf[c]++]=c;ty=1;} if(c&&g[c-1]){from[c][nf[c]++]=c-1;ty=2;} if(c+1<k&&x[c+1]){from[c][nf[c]++]=c+1;ty=3;} if(nf[c]>T) return; u64 e=nf[c]==0?0:nf[c]==2?4:(nocol?ty:5); t|=e<<(3*c); }
        if(no3) for(int c=0;c+1<k;c++){ bool same=false; for(int a=0;a<nf[c];a++) for(int b=0;b<nf[c+1];b++) if(from[c][a]==from[c+1][b]) same=true; if(same) t|=1ull<<(32+c); }
        emit(t,1); return; }
      int base=(in[j]==0?0:in[j]==4?2:1)+(j&&h[j-1]?1:0); if(base>T) return;
      for(int r=0;r<=(H&&j+1<k&&!cp[j]);r++) for(int a=0;a<=(int)V;a++) for(int b=0;b<=(D&&j+1<k);b++) for(int c=0;c<=(X&&j>0);c++){ int e=base+r+a+b+c; if(e!=0&&e!=T) continue;
        if(nocol){ if((in[j]==1&&a)||(in[j]==2&&b)||(in[j]==3&&c)||(j&&h[j-1]&&r)) continue; }
        h[j]=r;v[j]=a;g[j]=b;x[j]=c;
        if(no3&&j&&h[j-1]){ // cells j-1,j linked in this layer: a common neighbour below closes a 3-loop
          if((v[j-1]&&x[j])||(g[j-1]&&v[j])) continue; }
        go(j+1); } h[j]=v[j]=g[j]=x[j]=0; }; go(0); };
  A=build<u64,hash<u64>>(0,{{0ull,1}},next,[](u64 s)->i64{return s==0;},400000); return true; }

// ---------------------------------------------------------------- 3. tours of T cells with a fixed finite set of moves
// "Number of T-step <piece> tours / self-avoiding walks on an n X n (X n (X n)) board summed over all starting positions": the examples number the cells
// 1..T, so a T-step tour visits T different cells with T-1 moves. A tour whose extents (max-min) are e1,..,ed fits in prod max(0,n-ei) places.
// All shapes are enumerated and counted by their extents. With m=max ei and t=n-m the product prod(t+m-ei) has nonnegative coefficients in the basis C(t,j).
// Automaton: D_0->D_1->... waits; from D_m one enters the chain Z_j (Z_j->Z_j, Z_j->Z_(j-1), stop at Z_0), which has exactly C(t,j) paths of t steps.
static void polyAutomaton(const map<int,vector<i64>>&P,long n0,Automaton&A){ // sum over m of sum_j P[m][j]*C(n-m,j) for n>=m (0 for n<m); here n = n0 + number of steps
  int M=0; size_t J=0; for(auto&p:P){ M=max(M,p.first); J=max(J,p.second.size()); } A=Automaton(); A.n0=n0; int nD=M-n0+1; int S=nD+J; A.start.assign(S,0); A.fin.assign(S,0); A.M.resize(S); A.start[0]=1; auto Z=[&](int j){return nD+j;}; A.fin[Z(0)]=1;
  for(size_t j=0;j<J;j++){ A.M[Z(j)].push_back({Z(j),1}); if(j) A.M[Z(j)].push_back({Z(j-1),1}); }
  for(int i=0;i<nD;i++){ if(i+1<nD) A.M[i].push_back({i+1,1}); auto it=P.find(n0+i); if(it==P.end()) continue; auto&b=it->second; vector<i64> to(J,0); for(size_t j=0;j<b.size();j++){ to[j]+=b[j]; if(j) to[j-1]+=b[j]; } A.fin[i]=b.empty()?0:b[0]; for(size_t j=0;j<J;j++) if(to[j]) A.M[i].push_back({Z(j),to[j]}); } }
static vector<i64> toBinomial(vector<i64> c){ // coefficients in t^i -> coefficients in C(t,j):  t^i = sum_j j! S(i,j) C(t,j)
  size_t n=c.size(); vector<vector<i64>> S(n,vector<i64>(n+1,0)); S[0][0]=1; for(size_t i=1;i<n;i++) for(size_t j=1;j<=i;j++) S[i][j]=(i64)j*(S[i-1][j]+S[i-1][j-1]); vector<i64> r(n,0); for(size_t i=0;i<n;i++) for(size_t j=0;j<=i;j++) r[j]+=c[i]*S[i][j]; return r; }
static bool mTours(const Spec&,const string&name,Automaton&A){
  smatch m; static const regex rx("^Number of (\\d+)-step (.*?) on an (.*?) summed over all starting positions\\.?$"); if(!regex_search(name,m,rx)) return false; int T=stoi(m[1]); string p=m[2],b=m[3]; int dim=2,shift=0; if(b=="n X n board"||b=="n X n square") dim=2; else if(b=="n X n X n cube") dim=3; else if(b=="n X n X n X n 4-cube") dim=4; else if(b=="(n+2) X (n+2) board") shift=2; else return false;
  vector<array<int,4>> mv; auto add=[&](int r,int c){ mv.push_back({r,c,0,0}); }; auto rook=[&](int s){ add(0,s);add(0,-s);add(s,0);add(-s,0); }; auto bish=[&](int s){ add(s,s);add(s,-s);add(-s,s);add(-s,-s); }; auto kn=[&](){ for(int a:{1,-1}) for(int c:{2,-2}){ add(a,c); add(c,a);} };
  if(p=="self-avoiding walks"){ for(int d=0;d<dim;d++) for(int s:{1,-1}){ array<int,4> v{0,0,0,0}; v[d]=s; mv.push_back(v);} }
  else if(dim!=2) return false;
  else if(p=="knight's tours") kn(); else if(p=="king's tours"){ rook(1);bish(1);} else if(p=="one or two collinear space at a time queen's tours"){ rook(1);bish(1);rook(2);bish(2);} else if(p=="one or two space at a time bishop's tours"){ bish(1);bish(2);} else if(p=="one space at a time bishop's tours") bish(1);
  else if(p=="one or two space at a time rook's tours"){ rook(1);rook(2);} else if(p=="king-knight's tours (piece capable of both kinds of moves)"){ rook(1);bish(1);kn(); }
  else if(p=="left-handed knight's tours (moves only out two, left one)"){ add(-2,-1); add(1,-2); add(2,1); add(-1,2); } // up2 left1, left2 down1, down2 right1, right2 up1
  else if(p=="S, E, and NW-moving king's tours"){ add(1,0);add(0,1);add(-1,-1);} else if(p=="S, NW and NE-moving king's tours"){ add(1,0);add(-1,-1);add(-1,1);} else if(p=="E, S, NW and NE-moving king's tours"){ add(0,1);add(1,0);add(-1,-1);add(-1,1);}
  else if(p=="one space leftwards or up, two space rightwards or down asymmetric rook's tours"){ add(0,-1);add(-1,0);add(0,2);add(2,0);}
  else if(p=="one space for components leftwards or up, two space for components rightwards or down asymmetric quasi-bishop's tours (antidiagonal moves become knight moves)"){ add(-1,-1);add(-1,2);add(2,-1);add(2,2);}
  else if(p=="one space for components leftwards or up, two space for components rightwards or down asymmetric quasi-queen's tours (antidiagonal moves become knight moves)"){ add(-1,-1);add(-1,2);add(2,-1);add(2,2);add(0,-1);add(-1,0);add(0,2);add(2,0);}
  else return false;
  // enumerate; first moves equivalent under a symmetry of the move set are done once (weight)
  int B=64; set<array<int,4>> ms(mv.begin(),mv.end()); vector<pair<array<int,4>,i64>> first; { set<array<int,4>> seen; vector<int> perm(dim); for(auto&v:mv){ if(seen.count(v)) continue; set<array<int,4>> orb; iota(perm.begin(),perm.end(),0); do{ for(int sg=0;sg<1<<dim;sg++){ auto f=[&](const array<int,4>&u){ array<int,4> r{0,0,0,0}; for(int d=0;d<dim;d++) r[d]=(sg>>d&1?-1:1)*u[perm[d]]; return r; }; bool ok=true; for(auto&u:mv) if(!ms.count(f(u))) ok=false; if(ok) orb.insert(f(v)); } }while(next_permutation(perm.begin(),perm.end())); for(auto&u:orb) seen.insert(u); first.push_back({v,(i64)orb.size()}); } }
  map<vector<int>,i64> cnt; size_t cells=1; vector<int> str(dim); for(int d=0;d<dim;d++){ str[d]=cells; cells*=B; } if(dim==4){ cells=1; for(int d=0;d<4;d++){ str[d]=cells; cells*=24; } B=24; } vector<char> vis(cells,0); int nm=mv.size(); vector<int> off(nm); for(int i=0;i<nm;i++){ off[i]=0; for(int d=0;d<dim;d++) off[i]+=mv[i][d]*str[d]; }
  int maxe=2*(T-1)+1; size_t tb=1; for(int d=0;d<dim;d++) tb*=maxe; vector<i64> tab(tb,0); i64 W=1; int c0=0; for(int d=0;d<dim;d++) c0+=(B/2)*str[d];
  struct Ext{ signed char lo[4],hi[4],at[4]; };
  function<void(int,int,const Ext&)> go=[&](int left,int pos,const Ext&e){ if(left==0){ size_t i=0; int ex[4]; for(int d=0;d<dim;d++) ex[d]=e.hi[d]-e.lo[d]; sort(ex,ex+dim); for(int d=0;d<dim;d++) i=i*maxe+ex[d]; tab[i]+=W; return; }
    vis[pos]=1; for(int i=0;i<nm;i++){ int q=pos+off[i]; if(vis[q]) continue; Ext f=e; for(int d=0;d<dim;d++){ f.at[d]+=mv[i][d]; if(f.at[d]<f.lo[d]) f.lo[d]=f.at[d]; if(f.at[d]>f.hi[d]) f.hi[d]=f.at[d]; } go(left-1,q,f); } vis[pos]=0; };
  Ext e0; memset(&e0,0,sizeof e0); if(T==1){ W=1; go(0,c0,e0);} else { vis[c0]=1; for(auto&f:first){ W=f.second; Ext e=e0; int q=c0; for(int d=0;d<dim;d++){ e.at[d]=f.first[d]; e.lo[d]=min(0,f.first[d]); e.hi[d]=max(0,f.first[d]); q+=f.first[d]*str[d]; } go(T-2,q,e); } }
  map<int,vector<i64>> P; for(size_t i=0;i<tb;i++) if(tab[i]){ size_t x=i; vector<int> ex(dim); for(int d=dim-1;d>=0;d--){ ex[d]=x%maxe; x/=maxe; } int mx=ex[dim-1]; vector<i64> c{tab[i]}; for(int d=0;d<dim;d++){ vector<i64> r(c.size()+1,0); for(size_t j=0;j<c.size();j++){ r[j+1]+=c[j]; r[j]+=c[j]*(mx-ex[d]); } c=r; } auto&q=P[mx-shift<0?0:mx]; if(q.size()<c.size()) q.resize(c.size(),0); for(size_t j=0;j<c.size();j++) q[j]+=c[j]; }
  if(shift){ int mn=P.begin()->first; if(mn<shift) return false; map<int,vector<i64>> Q; for(auto&x:P) Q[x.first-shift]=x.second; P=Q; } // board side is n+shift
  for(auto&x:P) x.second=toBinomial(x.second); polyAutomaton(P,0,A); return true; }

// ---------------------------------------------------------------- 4. rook tours with moves of any length
// "T-turn rook's tours on an n X n board": T different cells, each next one in the same row or column as the last (cells between do not matter).
// Classified by which cells share a row or a column (restricted growth labels): a class with r rows and c columns has n(n-1)..(n-r+1)*n(n-1)..(n-c+1) members, for every n>=0.
static bool mRookTurn(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of (\\d+)-turn rook's tours on an n X n board summed over all starting positions\\.?$"); if(!regex_search(name,m,rx)) return false; int T=stoi(m[1]);
  map<pair<int,int>,i64> N; vector<pair<int,int>> seq{{0,0}}; function<void(int,int)> go=[&](int r,int c){ if((int)seq.size()==T){ N[{r,c}]++; return; } auto [a,b]=seq.back(); auto tryc=[&](int x,int y,int r2,int c2){ for(auto&s:seq) if(s.first==x&&s.second==y) return; seq.push_back({x,y}); go(r2,c2); seq.pop_back(); }; for(int y=0;y<=c;y++) if(y!=b) tryc(a,y,r,max(c,y+1)); for(int x=0;x<=r;x++) if(x!=a) tryc(x,b,max(r,x+1),c); }; go(1,1);
  // (n)_r (n)_c = sum_i  C(r,i) C(c,i) i! (n)_(r+c-i),  (n)_j = j! C(n,j)
  vector<i64> b(2*T+3,0); auto C=[](int n,int k){ i64 r=1; for(int i=0;i<k;i++) r=r*(n-i)/(i+1); return r; }; auto F=[](int n){ i64 r=1; for(int i=2;i<=n;i++) r*=i; return r; }; for(auto&x:N){ auto [r,c]=x.first; for(int i=0;i<=min(r,c);i++) b[r+c-i]+=x.second*C(r,i)*C(c,i)*F(i)*F(r+c-i); }
  map<int,vector<i64>> P; P[0]=b; polyAutomaton(P,0,A); return true; }

// ---------------------------------------------------------------- 5. "Number of n X k binary arrays with every 0 a king-move neighbor to some 1."
// State = (last row, set of its cells that are 0 and have no 1 near them yet).
static bool mKingDom(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of n X (\\d+) binary arrays with every 0 a king-move neighbor to some 1\\.?$"); if(!regex_search(name,m,rx)) return false; int k=stoi(m[1]); u64 R=1ull<<k; auto sp=[&](u64 r){ return (r|r<<1|r>>1)&(R-1); };
  A=build<u64,hash<u64>>(0,{{0ull,1}},[&](u64 s,auto emit){ u64 r=s&(R-1),need=s>>k; for(u64 t=0;t<R;t++){ if(need&~sp(t)) continue; emit(t|((R-1)&~sp(t)&~sp(r))<<k,1); } },[&](u64 s)->i64{return (s>>k)==0;},400000); return true; }

#include "more.inc"
int main(int argc,char**argv){ vector<Model> ms={mGraph,mLinks,mTours,mRookTurn,mKingDom}; addMore(ms); return runAll(argc,argv,"links_tilings",[&](const Spec&s,const string&n,Automaton&A){ for(auto&f:ms) if(f(s,n,A)) return true; return false; }); }
