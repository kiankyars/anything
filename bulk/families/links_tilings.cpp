// links_tilings.cpp - models for the slice "links_tilings". Every model is read off the NAME; see the comment before each template.
// usage: links_tilings SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers]
//        links_tilings --triangle-knights SLICE.txt SLICE.names OUT.jsonl     (template 13, cluster expansion, proof in METHOD.md)
//        links_tilings --residue SLICE.txt SLICE.names OUT.jsonl              (template 14, the residue-class formulas of A253417 and A253420)
// Templates: 1 graph colourings, 2 reciprocal links, 3 step tours, 4 rook tours, 5 king domination, 6 connected arrays, 7 no top-bottom path, 8 grid graph counts, 9 cyclic strips,
//            10 knight distance arrays, 11 bishop tours, 12 queen tours, 13 knights on a triangle, 14 residue classes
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
  // an automorphism of G applied to the whole array keeps the number of ways to go on, so a state may be replaced by its least image under (some) automorphisms
  vector<vector<int>> aut; { vector<int> im(q,-1); u64 used=0; long tries=0; function<void(int)> rec=[&](int v){ if(aut.size()>=48||++tries>200000) return; if(v==q){ aut.push_back(im); return; } for(int w=0;w<q;w++) if(!(used>>w&1)&&__builtin_popcountll(adj[v])==__builtin_popcountll(adj[w])){ bool ok=(adj[v]>>v&1)==(adj[w]>>w&1); for(int x=0;x<v&&ok;x++) if((adj[v]>>x&1)!=(adj[w]>>im[x]&1)) ok=false; if(!ok) continue; im[v]=w; used|=1ull<<w; rec(v+1); used&=~(1ull<<w); } }; rec(0); }
  auto canon=[&](u64 s){ u64 b=s; for(auto&f:aut){ u64 t=0; for(int j=0;j<k;j++) t|=(u64)f[get(s,j)]<<(5*j); b=min(b,t); } return b; };
  vector<pair<u64,i64>> st; function<void(int,u64)> go=[&](int j,u64 s){ if(j==k){ st.push_back({canon(s),1}); return; } u64 c=full; if(j==0&&at0) c=1; if(j&&H) c&=adj[get(s,j-1)]; for(;c;c&=c-1) go(j+1,s|(u64)__builtin_ctzll(c)<<(5*j)); }; go(0,0);
  A=build<u64,hash<u64>>(1,st,[&](u64 p,auto emit){ function<void(int,u64)> g2=[&](int j,u64 s){ if(j==k){ emit(canon(s),1); return; } u64 c=full; if(j&&H) c&=adj[get(s,j-1)]; if(V) c&=adj[get(p,j)]; if(D&&j) c&=adj[get(p,j-1)]; if(X&&j+1<k) c&=adj[get(p,j+1)]; for(;c;c&=c-1) g2(j+1,s|(u64)__builtin_ctzll(c)<<(5*j)); }; g2(0,0); },[](u64){return 1;},400000);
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
  if(dim==2&&T>=3){ // the same enumeration, written out for two dimensions
    struct Fast{ int nm; int dr[32],dc[32],of[32]; char vis[4096]; i64 t[4096]; void go(int left,int pos,int r,int c,int r0,int r1,int c0,int c1){ if(left==1){ for(int i=0;i<nm;i++){ if(vis[pos+of[i]]) continue; int a=r+dr[i],b=c+dc[i]; t[(max(r1,a)-min(r0,a))*64+max(c1,b)-min(c0,b)]++; } return; } vis[pos]=1; for(int i=0;i<nm;i++){ if(vis[pos+of[i]]) continue; int a=r+dr[i],b=c+dc[i]; go(left-1,pos+of[i],a,b,min(r0,a),max(r1,a),min(c0,b),max(c1,b)); } vis[pos]=0; } };
    static Fast F; memset(&F,0,sizeof F); F.nm=nm; for(int i=0;i<nm;i++){ F.dr[i]=mv[i][0]; F.dc[i]=mv[i][1]; F.of[i]=64*mv[i][0]+mv[i][1]; } int ctr=32*64+32; F.vis[ctr]=1; for(auto&f:first){ memset(F.t,0,sizeof F.t); int a=f.first[0],b=f.first[1]; F.go(T-2,ctr+64*a+b,a,b,min(0,a),max(0,a),min(0,b),max(0,b)); for(int i=0;i<4096;i++) if(F.t[i]){ int x=i/64,y=i%64; if(x>y) swap(x,y); tab[x*maxe+y]+=F.t[i]*f.second; } } }
  else {
  struct Ext{ signed char lo[4],hi[4],at[4]; };
  function<void(int,int,const Ext&)> go=[&](int left,int pos,const Ext&e){ if(left==0){ size_t i=0; int ex[4]; for(int d=0;d<dim;d++) ex[d]=e.hi[d]-e.lo[d]; sort(ex,ex+dim); for(int d=0;d<dim;d++) i=i*maxe+ex[d]; tab[i]+=W; return; }
    vis[pos]=1; for(int i=0;i<nm;i++){ int q=pos+off[i]; if(vis[q]) continue; Ext f=e; for(int d=0;d<dim;d++){ f.at[d]+=mv[i][d]; if(f.at[d]<f.lo[d]) f.lo[d]=f.at[d]; if(f.at[d]>f.hi[d]) f.hi[d]=f.at[d]; } go(left-1,q,f); } vis[pos]=0; };
  Ext e0; memset(&e0,0,sizeof e0); if(T==1){ W=1; go(0,c0,e0);} else { vis[c0]=1; for(auto&f:first){ W=f.second; Ext e=e0; int q=c0; for(int d=0;d<dim;d++){ e.at[d]=f.first[d]; e.lo[d]=min(0,f.first[d]); e.hi[d]=max(0,f.first[d]); q+=f.first[d]*str[d]; } go(T-2,q,e); } } }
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

// ---------------------------------------------------------------- 6. connected binary arrays
// "Number of n X k binary arrays with all 1s connected and a path of 1s from P to Q": all ones form one component (4-neighbours) that meets both P and Q.
// State = component labels of the ones of the last row, plus: started?, finished (component closed)?, left/right column met?. Only one component may survive.
static bool mConn(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of n ?X ?(\\d+) binary arrays with all 1s connected and a path of 1s from (.*?) to (.*?)\\.?$"); if(!regex_search(name,m,rx)) return false; int k=stoi(m[1]); string p=m[2],q=m[3]; if(k>6) return false;
  int st=p=="upper left corner"?0:p=="top row"?1:p=="left column"?2:-1, en=q=="lower right corner"?0:q=="bottom row"?1:q=="right column"?2:-1; if(st<0||en<0) return false; const u64 START=1ull<<60,L=1ull<<50,Rr=1ull<<51,DONE=1ull<<52,NONE=1ull<<53;
  auto next=[&](u64 s,auto emit){ bool first=s==START; for(u64 r=0;r<(1ull<<k);r++){ if(first&&st==0&&!(r&1)) continue; if(first&&st==1&&!r) continue; bool none=first||(s&NONE),done=!first&&(s&DONE); if(done){ if(!r) emit(s,1); continue; } if(none){ if(!r){ if(st!=2) continue; emit(NONE,1); continue; } }
      int lab[16],u[16]; for(int i=0;i<16;i++) u[i]=i; function<int(int)> f=[&](int x){ return u[x]==x?x:u[x]=f(u[x]); }; // nodes 0..k-1 new cells, 8.. old labels
      if(!none) for(int j=0;j<k;j++){ lab[j]=s>>(4*j)&15; } else for(int j=0;j<k;j++) lab[j]=0; for(int j=0;j<k;j++) if(r>>j&1){ if(j&&(r>>(j-1)&1)) u[f(j)]=f(j-1); if(lab[j]) u[f(j)]=f(8+lab[j]-1); }
      bool ok=true; int olds=0; for(int j=0;j<k;j++) if(lab[j]){ olds=max(olds,lab[j]); } u64 flags=none?0:(s&(L|Rr)); if(!none&&r==0){ if(olds==1) emit(DONE|flags,1); continue; }
      for(int o=1;o<=olds&&ok;o++){ bool sv=false; for(int j=0;j<k;j++) if((r>>j&1)&&f(j)==f(8+o-1)) sv=true; if(!sv) ok=false; } if(!ok) continue; // an old component that does not go on would stay separate
      if(r&1) flags|=L; if(r>>(k-1)&1) flags|=Rr; int nl=0; map<int,int> id; u64 t=flags; for(int j=0;j<k;j++) if(r>>j&1){ int x=f(j); if(!id.count(x)) id[x]=++nl; t|=(u64)id[x]<<(4*j); } emit(t,1); } };
  A=build<u64,hash<u64>>(0,{{START,1}},next,[&](u64 s)->i64{ if(s==START||(s&NONE)) return 0; if(st==2&&!(s&L)) return 0; if(en==2&&!(s&Rr)) return 0; if(en!=2&&(s&DONE)) return 0; if(en==0&&!(s>>(4*(k-1))&15)) return 0; if(s&DONE) return 1; int c=0; for(int j=0;j<k;j++) c=max(c,(int)(s>>(4*j)&15)); return c==1; },400000); A.n0=0; return true; }

// ---------------------------------------------------------------- 7. "Half the number of 4 X n binary arrays with no path of adjacent 1's or adjacent 0's from top row to bottom row."
// State (last column) = colours, component labels of both colours, and which components touch the top / the bottom row. Swapping 0 and 1 halves the count: the first cell is 0.
static bool mNoPath(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Half the number of (\\d+) X n binary arrays with no path of adjacent 1's or adjacent 0's from top row to bottom row\\.?$"); if(!regex_search(name,m,rx)) return false; int k=stoi(m[1]); if(k>6) return false; const u64 START=1ull<<60; // 7 bits per cell: colour, label(4), top, bottom
  A=build<u64,hash<u64>>(0,{{START,1}},[&](u64 s,auto emit){ for(u64 r=0;r<(1ull<<k);r++){ bool first=s==START; if(first&&(r&1)) continue; int u[32]; bool top[32]={0},bot[32]={0}; for(int i=0;i<32;i++) u[i]=i; function<int(int)> f=[&](int x){ return u[x]==x?x:u[x]=f(u[x]); };
      if(!first) for(int j=0;j<k;j++){ int c=s>>(7*j)&127; int o=8+(c>>1&15); if(c>>5&1) top[o]=true; if(c>>6&1) bot[o]=true; if((c&1)==(int)(r>>j&1)) u[f(j)]=f(o); } for(int j=1;j<k;j++) if((r>>j&1)==(r>>(j-1)&1)) u[f(j)]=f(j-1);
      bool T[32]={0},B[32]={0}; for(int i=0;i<32;i++){ if(top[i]||i==0) T[f(i)]=true; if(bot[i]||i==k-1) B[f(i)]=true; } bool ok=true; for(int j=0;j<k;j++) if(T[f(j)]&&B[f(j)]) ok=false; if(!ok) continue; map<int,int> id; u64 t=0; for(int j=0;j<k;j++){ int x=f(j); if(!id.count(x)){ int z=id.size(); id[x]=z; } u64 c=(r>>j&1)|(u64)id[x]<<1|(u64)T[x]<<5|(u64)B[x]<<6; t|=c<<(7*j); } emit(t,1); } },[](u64 s)->i64{return s!=START;},400000); return true; }

// ---------------------------------------------------------------- 8. edge covers, minimal edge covers, maximal matchings, dominating sets, paths and cycles in narrow grid graphs P_r X P_n, C_3 X P_n
static bool mGrid(const Spec&,const string&name,Automaton&A){ smatch m; const u64 START=1ull<<60;
  if(regex_search(name,m,regex("^Number of edge covers in the grid graph P_(\\d+) X P_n\\.?$"))){ int k=stoi(m[1]); u64 F=(1ull<<k)-1; // state: vertices of the last column that already have an edge (START: no column yet)
    A=build<u64,hash<u64>>(0,{{START,1}},[&](u64 s,auto emit){ for(u64 h=0;h<=(s==START?0:F);h++){ if(s!=START&&((s|h)!=F)) continue; for(u64 v=0;v<(1ull<<(k-1));v++) emit(h|v|v<<1,1); } },[&](u64 s)->i64{return s==START||s==F;}); return true; }
  if(regex_search(name,m,regex("^Number of minimal edge covers in the grid graph P_(\\d+) X P_n\\.?$"))){ int k=stoi(m[1]); // minimal: every vertex has degree >=1 and no edge has two ends of degree >=2. State: per vertex degree so far (0,1,2=more) or 3 = "degree 1 and must stay so", and the vertical edges of the last column
    A=build<u64,hash<u64>>(0,{{START,1}},[&](u64 s,auto emit){ for(u64 h=0;h<=(s==START?0:(1ull<<k)-1);h++){ int fin[8]={0}; bool ok=true; if(s!=START){ u64 v=s>>16; for(int j=0;j<k;j++){ int d=s>>(2*j)&3,r=h>>j&1; if(d==3&&r) ok=false; fin[j]=d==3?1:min(2,d+r); if(!fin[j]) ok=false; } for(int j=0;j+1<k;j++) if((v>>j&1)&&fin[j]>=2&&fin[j+1]>=2) ok=false; } if(!ok) continue;
        for(u64 v=0;v<(1ull<<(k-1));v++){ u64 t=v<<16; bool g=true; for(int j=0;j<k&&g;j++){ int d=(j+1<k&&(v>>j&1))+(j&&(v>>(j-1)&1)); if(h>>j&1){ if(fin[j]>=2){ if(d) g=false; d=3; } else d=min(2,d+1); } t|=(u64)d<<(2*j); } if(g) emit(t,1); } } },
      [&](u64 s)->i64{ if(s==START) return 1; int fin[8]; for(int j=0;j<k;j++){ int d=s>>(2*j)&3; fin[j]=d==3?1:d; if(!d) return 0; } for(int j=0;j+1<k;j++) if((s>>(16+j)&1)&&fin[j]>=2&&fin[j+1]>=2) return 0; return 1; }); return true; }
  if(regex_search(name,m,regex("^Number of maximal matchings in the grid graph P_(\\d+) X P_n\\.?$"))){ int k=stoi(m[1]); // state per vertex of the last column: 0 unmatched, 1 matched, 2 unmatched but its left neighbour stayed unmatched, so it must be matched
    A=build<u64,hash<u64>>(0,{{START,1}},[&](u64 s,auto emit){ for(u64 h=0;h<=(s==START?0:(1ull<<k)-1);h++){ bool ok=true,un[9]={0}; if(s!=START) for(int j=0;j<k;j++){ int d=s>>(2*j)&3,r=h>>j&1; if(d==1&&r) ok=false; un[j]=d!=1&&!r; if(un[j]&&d==2) ok=false; if(j&&un[j]&&un[j-1]) ok=false; } if(!ok) continue;
        for(u64 v=0;v<(1ull<<(k-1));v++){ if(v&(v<<1)) continue; u64 c=v|v<<1; if(c&h) continue; c|=h; u64 t=0; for(int j=0;j<k;j++) t|=(u64)((c>>j&1)?1:un[j]?2:0)<<(2*j); emit(t,1); } } },
      [&](u64 s)->i64{ if(s==START) return 1; bool p=false; for(int j=0;j<k;j++){ int d=s>>(2*j)&3; if(d==2) return 0; if(d==0&&p) return 0; p=d==0; } return 1; }); return true; }
  if(regex_search(name,m,regex("^Number of dominating sets in the stacked prism graph C_3 X P_n\\.?$"))){ // state: set in the last column (a triangle) and its undominated vertices
    A=build<u64,hash<u64>>(0,{{0,1}},[&](u64 s,auto emit){ u64 r=s&7,need=s>>3; for(u64 t=0;t<8;t++){ if(need&~t) continue; u64 un=t?0:(7&~r); emit(t|un<<3,1); } },[&](u64 s)->i64{return (s>>3)==0;}); return true; }
  bool cyc=regex_search(name,m,regex("^Number of cycles in the grid graph P_(\\d+) X P_\\{n\\+1\\}\\.?$")); bool pat=!cyc&&regex_search(name,m,regex("^Number of \\(undirected\\) paths in the grid graph P_(\\d+) X P_n\\.?$"));
  if(cyc||pat){ int k=stoi(m[1]); if(k>5) return false; const u64 DONE=1ull<<59; // state: the edges that go on to the right, labelled by the path piece they belong to (a label seen once: its other end is an end of the path); nothing yet (0); DONE
    auto next=[&](u64 s,auto emit){ if(s==DONE){ emit(DONE,1); return; } int in[8]; for(int j=0;j<k;j++) in[j]=s>>(4*j)&15; for(u64 v=0;v<(1ull<<(k-1));v++) for(u64 h=0;h<(1ull<<k);h++){ int u[32]; for(int i=0;i<32;i++) u[i]=i; function<int(int)> f=[&](int x){ return u[x]==x?x:u[x]=f(u[x]); }; int cycles=0; bool ok=true; auto uni=[&](int a,int b){ a=f(a);b=f(b); if(a==b) cycles++; else u[a]=b; }; int ends[32]={0},open[32]={0}; bool used[32]={0}; int seen[16]={0};
        for(int j=0;j<k;j++){ int d=(in[j]!=0)+(h>>j&1)+(j+1<k&&(v>>j&1))+(j&&(v>>(j-1)&1)); if(d>2||(cyc&&d==1)) ok=false; if(d==1) ends[j]++; if(d) used[j]=true; } if(!ok) continue; for(int j=0;j<k;j++) if(in[j]){ seen[in[j]]++; uni(j,16+in[j]); } for(int j=0;j+1<k;j++) if(v>>j&1) uni(j,j+1);
        for(int l=1;l<16;l++) if(seen[l]==1) ends[16+l]++; // the other end was fixed before
        int E[32]={0},O[32]={0}; bool U[32]={0}; for(int i=0;i<32;i++) E[f(i)]+=ends[i]; for(int j=0;j<k;j++){ if(h>>j&1) O[f(j)]++; if(used[j]) U[f(j)]=true; } int comps=0,closed=0,singles=0; for(int i=0;i<32;i++) if(U[i]){ comps++; if(!O[i]) closed++; singles+=E[i]; } if(pat&&(cycles||singles>2)) continue; if(cyc&&cycles>1) continue;
        if(cyc&&cycles==1){ if(comps==1&&!h) emit(DONE,1); continue; } if(cyc&&closed) continue; if(pat&&closed){ if(comps==1&&!h) emit(DONE,1); continue; } map<int,int> id; u64 t=0; for(int j=0;j<k;j++) if(h>>j&1){ int x=f(j); if(!id.count(x)){ int z=id.size()+1; id[x]=z; } t|=(u64)id[x]<<(4*j); } emit(t,1); } };
    A=build<u64,hash<u64>>(cyc?-1:0,{{0,1}},next,[&](u64 s)->i64{return s==DONE;}); return true; }
  return false; }

// ---------------------------------------------------------------- 9. minimal dominating / irredundant sets in cyclic strips
// S is irredundant if every v in S has a private vertex w in N[v]: N[w] cap S = {v}; minimal dominating = dominating and irredundant. One block of the strip has b vertices, neighbours lie in the same or
// the next blocks, so both rules at block i depend on blocks i-2..i+2: a(n) = number of cyclic words of n blocks whose windows of 5 are all allowed = trace(M^n), M on windows of 4 blocks (n>=1).
// States with equal rows (or equal columns) are merged: M=RS -> SR keeps trace(M^n) for all n>=1. Then state = (start, current) and a(n)=sum over s of (M^n)[s][s].
static bool mCyclic(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of (minimal dominating|irredundant) sets in the (n-antiprism|n-web|n-prism|\\(2 n\\)-crossed prism) graph\\.?$"); if(!regex_search(name,m,rx)) return false; bool dom=m[1]=="minimal dominating"; string g=m[2]; int b; vector<array<int,3>> E; // vertex x of block i - vertex y of block i+z
  if(g=="n-prism"){ b=2; E={{0,1,0},{0,0,1},{1,1,1}}; } else if(g=="n-antiprism"){ b=2; E={{0,1,0},{1,0,1},{0,0,1},{1,1,1}}; } else if(g=="n-web"){ b=3; E={{0,1,0},{1,2,0},{0,0,1},{1,1,1}}; } // inner cycle, outer cycle, pendant vertices
  else { b=4; E={{0,1,0},{2,3,0},{1,0,1},{3,2,1},{0,3,0},{1,2,0}}; } // block = two columns; cycle one: 0,1; cycle two: 2,3; crossed rungs 0-3, 1-2
  int V=5*b; vector<u64> N(V,0); for(int i=0;i<5;i++) for(auto&e:E){ if(i+e[2]<5){ int x=i*b+e[0],y=(i+e[2])*b+e[1]; N[x]|=1ull<<y; N[y]|=1ull<<x; } } for(int x=0;x<V;x++) N[x]|=1ull<<x;
  auto okw=[&](u64 s){ for(int x=2*b;x<3*b;x++){ if(dom&&!(N[x]&s)) return false; if(s>>x&1){ bool pr=false; for(u64 c=N[x];c;c&=c-1){ int w=__builtin_ctzll(c); if((N[w]&s)==(1ull<<x)) pr=true; } if(!pr) return false; } } return true; };
  int S=1<<(4*b); vector<vector<pair<int,i64>>> M(S); for(int s=0;s<S;s++) for(int c=0;c<1<<b;c++){ u64 w=(u64)s|(u64)c<<(4*b); if(okw(w)) M[s].push_back({(int)(w>>b),1}); }
  auto merge=[&](vector<vector<pair<int,i64>>>&M){ int d=M.size(); unordered_map<vector<i64>,int,VecHash> id; vector<int> c(d); vector<int> rep; for(int i=0;i<d;i++){ if(M[i].empty()){ c[i]=-1; continue; } vector<i64> k; for(auto&e:M[i]){k.push_back(e.first);k.push_back(e.second);} auto it=id.emplace(k,(int)rep.size()); if(it.second) rep.push_back(i); c[i]=it.first->second; }
    vector<vector<pair<int,i64>>> R(rep.size()); for(size_t r=0;r<rep.size();r++){ map<int,i64> t; for(auto&e:M[rep[r]]) if(c[e.first]>=0) t[c[e.first]]+=e.second; R[r].assign(t.begin(),t.end()); } bool ch=(int)rep.size()<d; M=R; return ch; }; // a state without successors is on no closed walk
  auto transp=[&](vector<vector<pair<int,i64>>>&M){ vector<vector<pair<int,i64>>> T(M.size()); for(size_t i=0;i<M.size();i++) for(auto&e:M[i]) T[e.first].push_back({(int)i,e.second}); M=T; };
  bool ch=true; while(ch){ ch=false; while(merge(M)) ch=true; transp(M); while(merge(M)) ch=true; transp(M); } int d=M.size(); if((long)d*d>400000) return false; vector<pair<int,i64>> st; for(int s=0;s<d;s++) for(auto&e:M[s]) st.push_back({s*d+e.first,e.second});
  A=build<int,hash<int>>(1,st,[&](int x,auto emit){ for(auto&e:M[x%d]) emit(x/d*d+e.first,e.second); },[&](int x)->i64{return x/d==x%d;}); return true; }

// ---------------------------------------------------------------- 10. knight distance arrays
// "Number of (n+2)X(k+2) nonnegative integer arrays with all values the knight distance from the upper left minus as much as c, with successive minimum path knight move differences either 0 or +1":
// x = d - e, d = knight distance on the (n+2)X(k+2) board, 0<=e<=c, and for a knight move u->v with d(v)=d(u)+1: x(v)-x(u) in {0,1}, that is e(v)-e(u) in {0,1}; e=0 at the source (e<=d follows).
// d is the only function with |d(u)-d(v)|=1 on all knight moves (the graph is bipartite) in which every cell but the source has a neighbour one lower. Part D of the state = the last two rows of d up to a
// constant and which of these cells have already seen a lower neighbour; steps between D-states are collected from the real distance tables of boards with up to 70 rows. Every accepted run is a function d with
// the two properties, so each board has at most one accepted run; that it has exactly one for EVERY n is proved with the engine (number of runs = 1 for all n). Part E of the state = the e-values of the last two rows.
static bool mKnight(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of \\(n\\+2\\) ?X ?\\((\\d+)\\+2\\) nonnegative integer arrays with all values the knight distance from the upper left minus as much as (\\d+), with successive minimum path knight move differences either 0 or \\+1, and any unreachable value zero\\.?$"); if(!regex_search(name,m,rx)) return false; int w=stoi(m[1])+2,c=stoi(m[2]); int rmin=w==3?4:3; // 3 X 3: the centre cannot be reached
  static const int dr[8]={-2,-2,-1,-1,1,1,2,2},dc[8]={-1,1,-2,2,-2,2,-1,1}; map<vector<int>,int> id; vector<vector<int>> D; vector<set<int>> to; vector<int> isS,isF; auto get=[&](const vector<int>&k){ auto it=id.emplace(k,(int)D.size()); if(it.second){ D.push_back(k); to.push_back({}); isS.push_back(0); isF.push_back(0);} return it.first->second; };
  for(int R=rmin;R<=70;R++){ vector<vector<int>> d(R,vector<int>(w,-1)); deque<pair<int,int>> q{{0,0}}; d[0][0]=0; while(!q.empty()){ auto [r,j]=q.front(); q.pop_front(); for(int t=0;t<8;t++){ int a=r+dr[t],b=j+dc[t]; if(a<0||b<0||a>=R||b>=w||d[a][b]>=0) continue; d[a][b]=d[r][j]+1; q.push_back({a,b}); } } for(auto&r:d) for(int v:r) if(v<0) return false;
    int prev=-1; for(int i=0;i+1<R;i++){ int mn=1<<30; for(int a=i;a<i+2;a++) for(int j=0;j<w;j++) mn=min(mn,d[a][j]); vector<int> k; k.push_back(i==0); for(int a=i;a<i+2;a++) for(int j=0;j<w;j++){ bool par=a==0&&j==0; for(int t=0;t<8;t++){ int x=a+dr[t],y=j+dc[t]; if(x<0||y<0||x>i+1||y>=w) continue; if(d[x][y]==d[a][j]-1) par=true; } k.push_back((d[a][j]-mn)*2+par); } int s=get(k); if(i==0) isS[s]=1; else to[prev].insert(s); if(i==R-2) isF[s]=1; prev=s; } }
  // every collected step must be locally right for all boards: values of the common row agree up to the constant, all moves inside three rows change d by 1, the row that leaves has lower neighbours everywhere
  { vector<pair<int,i64>> st; for(size_t i=0;i<D.size();i++) if(isS[i]) st.push_back({(int)i,1}); Automaton B=build<int,hash<int>>(0,st,[&](int s,auto emit){ for(int t:to[s]) emit(t,1); },[&](int s)->i64{return isF[s];}); // n0=0 <-> 2 rows
    for(size_t s=0;s<D.size();s++){ if(isF[s]) for(int j=0;j<2*w;j++) if(!(D[s][1+j]&1)) return false; for(int t:to[s]){ for(int j=0;j<w;j++) if(!(D[s][1+j]&1)) { // must find its lower neighbour in the new row
            bool ok=false; int off=D[t][1]/2-D[s][1+w]/2; for(int y:{j-1,j+1}) if(y>=0&&y<w&&D[t][1+w+y]/2-off==D[s][1+j]/2-1) ok=true; if(!ok) return false; }
        int off=D[t][1]/2-D[s][1+w]/2; for(int j=0;j<w;j++){ if(D[t][1+j]/2-off!=D[s][1+w+j]/2) return false; int v=D[t][1+w+j]/2-off; for(int y:{j-1,j+1}) if(y>=0&&y<w&&abs(D[s][1+y]/2-v)!=1) return false; for(int y:{j-2,j+2}) if(y>=0&&y<w&&abs(D[s][1+w+y]/2-v)!=1) return false; } } }
    auto t=termsmod(B,rmin-2+1,primes(1)[0]); if(t[rmin-2]!=1) return false; Verdict v=proveRecurrence(B,{"1"},rmin-2+1); if(v.status!="PROVED") return false; }
  typedef pair<int,u64> K; struct H{ size_t operator()(const K&k)const{ return U128Hash()((u128)k.first<<64|k.second); } }; vector<pair<K,i64>> st; auto ge=[&](u64 e,int i){ return (int)(e>>(2*i)&3); }; if(c>3) return false;
  auto dv=[&](int s,int i){ return D[s][1+i]/2; };
  for(size_t s=0;s<D.size();s++) if(isS[s]){ int base=dv(s,0); function<void(int,u64)> go=[&](int i,u64 e){ if(i==2*w){ st.push_back({{(int)s,e},1}); return; } for(int x=0;x<=(i==0?0:min(c,dv(s,i)-base));x++){ bool ok=true; if(i>=w) for(int y:{i-w-2,i-w+2}) if(y>=0&&y<w){ int df=dv(s,i)-dv(s,y),de=x-ge(e,y); if(df==1?(de<0||de>1):(de<-1||de>0)) ok=false; } if(ok) go(i+1,e|(u64)x<<(2*i)); } }; go(0,0); }
  u64 mask=(1ull<<(2*w))-1; A=build<K,H>(0,st,[&](const K&k,auto emit){ for(int t:to[k.first]){ int off=dv(t,0)-dv(k.first,w); function<void(int,u64)> go=[&](int j,u64 e){ if(j==w){ emit(K{t,(k.second>>(2*w)&mask)|e<<(2*w)},1); return; } int lo=0,hi=c,v=dv(t,w+j)-off; auto con=[&](int i){ int x=ge(k.second,i); if(v==dv(k.first,i)+1){ lo=max(lo,x); hi=min(hi,x+1);} else { lo=max(lo,x-1); hi=min(hi,x);} }; for(int y:{j-1,j+1}) if(y>=0&&y<w) con(y); for(int y:{j-2,j+2}) if(y>=0&&y<w) con(w+y); for(int x=lo;x<=hi;x++) go(j+1,e|(u64)x<<(2*j)); }; go(0,0); } },[&](const K&k)->i64{return isF[k.first];},1500000);
  if(A.overflow) return true; // n = rows-2 = number of steps; rows >= rmin
  int skip=rmin-2; if(skip>0){ // start later: replace start by start*M^skip
    vector<i64> x=A.start; for(int i=0;i<skip;i++){ vector<i64> y(x.size(),0); for(size_t a=0;a<x.size();a++) if(x[a]) for(auto&e:A.M[a]) y[e.first]+=x[a]*e.second; x=y; } A.start=x; A.n0=skip; } return true; }

static void addMore(vector<Model>&v){ v.push_back(mConn); v.push_back(mNoPath); v.push_back(mGrid); v.push_back(mCyclic); v.push_back(mKnight); }

// ---------------------------------------------------------------- 11. bishop tours with moves of any length
// "T-turn bishop's tours": T different cells, each next one on a common diagonal or antidiagonal (cells between do not matter). With s=row+col and v=row-col a move keeps s or keeps v.
// Pattern of a tour: which cells share s and which share v = a connected bipartite graph between the used s-values and v-values. Rows and columns 1..n means |v| <= h(s), h(s)=min(s-2,2n-s), and v = s mod 2.
// For h<n-1 two values s have this h, for h=n-1 one; |v|=g has two values v for g>0, one for g=0. All s and v of a connected pattern have the same parity.
// Scan the level t=0..n-1: at level t (of the right parity) first at most 2 (1 if t=0) of the v's get |v|=t, then at most 2 (1 if t=n-1) of the s's get h=t; all v's joined to such an s must have been placed.
// State = (pattern, levels of the parity in use now?, set of placed s- and v-values, first level?). a(n) = runs through n levels.
static bool mBishopTurn(const Spec&,const string&name,Automaton&A){ smatch m; static const regex rx("^Number of (\\d+)-turn bishop's tours on an n X n board summed over all starting positions\\.?$"); if(!regex_search(name,m,rx)) return false; int T=stoi(m[1]); if(T>8) return false;
  map<vector<int>,i64> pats; vector<pair<int,int>> seq{{0,0}}; function<void(int,int)> go=[&](int r,int c){ if((int)seq.size()==T){ // canonical form of the bipartite graph: least over permutations of the s-values, v-columns sorted
        vector<int> col(c,0); for(auto&p:seq) col[p.second]|=1<<p.first; vector<int> pm(r),best; iota(pm.begin(),pm.end(),0); do{ vector<int> cc; for(int x:col){ int y=0; for(int i=0;i<r;i++) if(x>>i&1) y|=1<<pm[i]; cc.push_back(y);} sort(cc.begin(),cc.end()); cc.push_back(-r); if(best.empty()||cc<best) best=cc; }while(next_permutation(pm.begin(),pm.end())); pats[best]++; return; }
      auto [a,b]=seq.back(); auto tr=[&](int x,int y,int r2,int c2){ for(auto&s:seq) if(s.first==x&&s.second==y) return; seq.push_back({x,y}); go(r2,c2); seq.pop_back(); }; for(int y=0;y<=c;y++) if(y!=b) tr(a,y,r,max(c,y+1)); for(int x=0;x<=r;x++) if(x!=a) tr(x,b,max(r,x+1),c); }; go(1,1);
  vector<vector<int>> P; vector<i64> W; for(auto&p:pats){ P.push_back(p.first); W.push_back(p.second); }
  auto level=[&](int pt,u64 S,bool first,bool last,auto out){ auto&pp=P[pt]; int r=-pp.back(),c=pp.size()-1; // S: bits 0..r-1 s-values, r.. v-values
    auto places=[&](u64 S0,int from,int cnt,int cap,auto allowed,auto f){ f(S0,(i64)1); for(int i=0;i<cnt;i++){ if((S0>>(from+i)&1)||!allowed(i,S0)) continue; f(S0|1ull<<(from+i),(i64)cap); if(cap==2) for(int j=i+1;j<cnt;j++) if(!(S0>>(from+j)&1)&&allowed(j,S0)) f(S0|1ull<<(from+i)|1ull<<(from+j),(i64)2); } };
    places(S,r,c,first?1:2,[](int,u64){return true;},[&](u64 S1,i64 w1){ places(S1,0,r,last?1:2,[&](int i,u64 Sx){ for(int y=0;y<c;y++) if((pp[y]>>i&1)&&!(Sx>>(r+y)&1)) return false; return true; },[&](u64 S2,i64 w2){ out(S2,w1*w2); }); }); };
  // key: pattern<<20 | first<<17 | use<<16 | S
  vector<pair<u64,i64>> st; for(size_t p=0;p<P.size();p++) for(int use=0;use<2;use++) st.push_back({(u64)p<<20|1ull<<17|(u64)use<<16,W[p]});
  A=build<u64,hash<u64>>(1,st,[&](u64 k,auto emit){ int p=k>>20; bool f=k>>17&1,use=k>>16&1; u64 S=k&65535,b=(u64)p<<20|(u64)!use<<16; if(!use) emit(b|S,1); else level(p,S,f,false,[&](u64 S2,i64 w){ emit(b|S2,w); }); },
    [&](u64 k)->i64{ int p=k>>20; bool f=k>>17&1,use=k>>16&1; u64 S=k&65535; int tot=-P[p].back()+P[p].size()-1; u64 F=(1ull<<tot)-1; if(!use) return S==F; i64 r=0; level(p,S,f,true,[&](u64 S2,i64 w){ if(S2==F) r+=w; }); return r; },3000000); return true; }

// ---------------------------------------------------------------- 12. "Number of 3-turn queen's tours on an n X n board summed over all starting positions."
// Middle cell in ring r (distance r from the border), m=n-1-2r>=0: it sees D=3(n-1)+2r=3m+8r cells; the two other cells are any two different ones: D(D-1). Ring r has 4m cells (1 if m=0).
// D(D-1) = 18 C(m,2)+6 m+48 m r+128 C(r,2)+56 r has nonnegative coefficients; the automaton makes r double steps, then m single steps, with C(r,b)C(m,a) runs for every pair (a,b).
static bool mQueen3(const Spec&,const string&name,Automaton&A){ if(!regex_search(name,regex("^Number of 3-turn queen's tours on an n X n board summed over all starting positions\\.?$"))) return false; map<pair<int,int>,i64> c; // (a,b)
  auto addm=[&](int a,int b,i64 w){ c[{a,b}]+=4*w*a; c[{a+1,b}]+=4*w*(a+1); }; // m*C(m,a) = a C(m,a) + (a+1) C(m,a+1)
  addm(2,0,18); addm(1,0,6); addm(1,1,48); addm(0,2,128); addm(0,1,56); c[{-1,2}]=128; c[{-1,1}]=56; // a=-1: no single step (m=0)
  // key = phase*1000 + half*100 + (a+1)*10 + b ; phase 0: double steps, 1: single steps
  vector<pair<int,i64>> st; for(auto&x:c) if(x.second) st.push_back({(x.first.first+1)*10+x.first.second,x.second});
  A=build<int,hash<int>>(1,st,[&](int k,auto emit){ int ph=k/1000,h=k/100%10,a=k/10%10-1,b=k%10; auto single=[&](int a){ if(a<0) return; emit(1000+(a+1)*10,1); if(a>0) emit(1000+a*10,1); }; if(ph==0){ if(h==0){ emit(100+(a+1)*10+b,1); if(b==0) single(a); } else { emit((a+1)*10+b,1); if(b>0) emit((a+1)*10+b-1,1); } } else single(a); },
    [&](int k)->i64{ int ph=k/1000,h=k/100%10,a=k/10%10-1,b=k%10; if(ph==0) return h==0&&b==0&&a<=0; return a==0; }); return true; }

// ---------------------------------------------------------------- 13. "Number of ways to arrange k nonattacking knights on the lower triangle of an n X n board." (own method, see METHOD.md)
// log of the independence polynomial = sum over clusters (connected multisets of cells) of the Ursell function times the number of places of the cluster, which is C(n-e+1,2) with e=max row-min col-min(row-col).
static int triangleKnights(int argc,char**argv){ if(argc<5){ cerr<<"--triangle-knights slice.txt slice.names out.jsonl\n"; return 1; } const int K=7; typedef __int128 I; static const int dr[8]={-2,-2,-1,-1,1,1,2,2},dc[8]={-1,1,-2,2,-2,2,-1,1}; vector<map<int,I>> W(K+1); // W[m][e] = sum over clusters of size m of m!/prod mult! * phi
  auto fact=[](int n){ i64 r=1; for(int i=2;i<=n;i++) r*=i; return r; }; const int B=64; auto pos=[&](int r,int c){ return (r+30)*B+c+30; }; vector<array<int,2>> cells; vector<long> shapes(K+1,0);
  auto useShape=[&](){ int s=cells.size(); shapes[s]++; int mi=-99,mj=99,md=99; for(auto&c:cells){ mi=max(mi,c[0]); mj=min(mj,c[1]); md=min(md,c[0]-c[1]); } int e=mi-mj-md; bool ad[7][7]={{0}}; for(int i=0;i<s;i++) for(int j=0;j<s;j++){ int a=abs(cells[i][0]-cells[j][0]),b=abs(cells[i][1]-cells[j][1]); ad[i][j]=a*a+b*b==5||i==j; }
    vector<int> mult(s,1); function<void(int,int)> rec=[&](int i,int left){ if(i==s){ vector<int> v; i64 den=1; for(int x=0;x<s;x++){ den*=fact(mult[x]); for(int y=0;y<mult[x];y++) v.push_back(x); } int m=v.size(); static thread_local I phi[128]; static thread_local char ind[128]; ind[0]=1; for(int S=1;S<1<<m;S++){ int h=__builtin_ctz(S); bool ok=ind[S&(S-1)]; for(int j=h+1;j<m&&ok;j++) if((S>>j&1)&&ad[v[h]][v[j]]) ok=false; ind[S]=ok; }
          for(int S=1;S<1<<m;S++){ int low=S&-S; I x=ind[S]; for(int R=S&(S-1),Q=R;Q;Q=(Q-1)&R) if(ind[Q]) x-=phi[S^Q]; (void)low; phi[S]=x; } W[m][e]+=(I)(fact(m)/den)*phi[(1<<m)-1]; return; }
        for(int a=1;a<=1+left;a++){ mult[i]=a; rec(i+1,left-(a-1)); } mult[i]=1; }; rec(0,K-s); };
  // Redelmeier: connected sets whose least cell (row, then column) is the origin
  vector<char> seen(B*B,0); auto okc=[](int r,int c){ return r>0||(r==0&&c>=0); }; function<void(vector<array<int,2>>)> grow=[&](vector<array<int,2>> un){ while(!un.empty()){ auto c=un.back(); un.pop_back(); cells.push_back(c); useShape(); if((int)cells.size()<K){ vector<array<int,2>> un2=un,added; for(int t=0;t<8;t++){ int r=c[0]+dr[t],q=c[1]+dc[t]; if(!okc(r,q)||seen[pos(r,q)]) continue; seen[pos(r,q)]=1; un2.push_back({r,q}); added.push_back({r,q}); } grow(un2); for(auto&x:added) seen[pos(x[0],x[1])]=0; } cells.pop_back(); } };
  seen[pos(0,0)]=1; grow({{0,0}}); cerr<<"connected shapes:"; for(int i=1;i<=K;i++) cerr<<" "<<shapes[i]; cerr<<"\n";
  auto value=[&](long n,int k)->I{ vector<I> w(K+1,0),a(K+1,0); for(int m=1;m<=k;m++) for(auto&x:W[m]){ long t=n-x.first+1; if(t>=2) w[m]+=x.second*(I)(t*(t-1)/2); } a[0]=1; for(int j=1;j<=k;j++){ // j a_j = sum W_m/(m-1)! a_(j-m)
      I s=0; for(int m=1;m<=j;m++) s+=w[m]*(I)(fact(6)/fact(m-1))*a[j-m]; if(s%(I)(720*j)!=0) throw 1; a[j]=s/(720*j); } return a[k]; };
  auto str=[](I x){ bool neg=x<0; if(neg) x=-x; string s; do{ s+=char('0'+(int)(x%10)); x/=10; }while(x); if(neg) s+='-'; reverse(s.begin(),s.end()); return s; };
  auto specs=loadSpecs(argv[2]); ifstream f(argv[3]); ofstream out(argv[4],ios::app); string l; static const regex rx("^Number of ways to arrange (\\d+) nonattacking knights on the lower triangle of an n X n board\\.?$"); while(getline(f,l)){ auto tb=l.find('\t'); string id=l.substr(0,tb),nm=l.substr(tb+1); smatch m; if(!regex_search(nm,m,rx)) continue; int k=stoi(m[1]); if(k>K) continue; auto&s=specs[id]; int match=0,cnt=0; for(size_t i=0;i<s.terms.size();i++){ cnt++; if(str(value(s.offset+i,k))==s.terms[i]) match++; }
    ostringstream os; bool all=match==cnt&&cnt>=4; os<<"{\"id\":\""<<id<<"\",\"family\":\"links_tilings\",\"method\":\"cluster expansion: a(n) is a polynomial of degree <= "<<2*k<<" for n >= "<<3*k-4<<" (METHOD.md); all values computed exactly from the connected clusters\",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<match<<",\"claims\":["; bool first=true; int ci=0;
    for(auto&c:s.claims){ int r=c.c.size(); // a claim is true for all n>=N if it holds on N..N+span: the defect is a polynomial of degree <=2k as soon as n-r>=3k-4
      bool ok=true; long fail=-1; for(long n=c.N;n<=max(c.N,(long)3*k-4+r)+2*k+1&&ok;n++){ I d=value(n,k); for(int i=0;i<r;i++) d-=(I)stoll(c.c[i])*value(n-1-i,k); if(d!=0){ ok=false; fail=n; } } for(auto&q:c.vals) if(str(value(q.first,k))!=q.second){ ok=false; fail=q.first; } all&=ok; os<<(first?"":",")<<"{\"claim\":"<<ci++<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<(ok?"PROVED":"FALSE")<<"\",\"how\":\"defect is a polynomial of degree <= "<<2*k<<" from n="<<max(c.N,(long)3*k-4+r)<<" on and is 0 at "<<2*k+2<<" places in a row; earlier n one by one\""; if(fail>=0) os<<",\"fails_at\":"<<fail; os<<"}"; first=false; }
    os<<"],\"status\":\""<<(match!=cnt?"MODEL_MISMATCH":all?"PROVED":"PARTIAL")<<"\"}"; out<<os.str()<<endl; cout<<os.str()<<endl; } return 0; }
static void addMore2(vector<Model>&v){ v.push_back(mBishopTurn); v.push_back(mQueen3); }

// ---------------------------------------------------------------- 14. A253417, A253420: besides the recurrence the entries give one polynomial for every residue class of n (OEIS lines "Empirical for n mod p = r: a(n) = ...").
// The proved recurrence (E-1)(E^p-1)^4 a(n)=0 for n>=n1 makes a(r+p*t) a polynomial of degree <=4 in t for n>=n1; so 5 equal values in the class prove the formula; 12 or more are compared (exact, modulo two 61-bit primes, all numbers < 2^100).
static int residueClaims(int argc,char**argv){ if(argc<5) return 1; auto specs=loadSpecs(argv[2]); map<string,string> nm; { ifstream f(argv[3]); string l; while(getline(f,l)){ auto t=l.find('\t'); nm[l.substr(0,t)]=l.substr(t+1); } } ofstream out(argv[4],ios::app); struct R{ const char*id; int p,r; long n1; i64 den; i64 c[5]; }; // a(n) = (c0 n^4+c1 n^3+c2 n^2+c3 n+c4)/den for n>=n1
  static const R L[]={ {"A253417",4,0,5,12,{7,108,563,-4470,8052}},{"A253417",4,1,5,12,{7,108,479,-3858,8412}},{"A253417",4,2,5,12,{7,80,365,-4232,14568}},{"A253417",4,3,5,12,{7,136,509,-3712,6180}},
    {"A253420",2,0,13,3,{343040,-7375104,75723376,-417790860,963256626}},{"A253420",2,1,13,3,{343040,-6002944,52054384,-253169804,515859186}} };
  for(string id:{"A253417","A253420"}){ Spec s=specs[id]; s.claims.resize(1); Automaton A; if(!mKnight(s,nm[id],A)) return 2; ostringstream os; bool ok=report(s,A,"links_tilings",os); string j=os.str(); if(!ok){ cerr<<j; return 3; } A=reduced(A); const int cnt=80; auto P=primes(2); vector<u64> t[2]={termsmod(A,cnt,P[0]),termsmod(A,cnt,P[1])}; string add; int ci=1; bool all=true;
    for(auto&l:L) if(id==l.id){ int same=0; long bad=-1; for(long n=A.n0;n<A.n0+cnt;n++) if(n>=l.n1&&(n%l.p)==l.r){ bool g=true; for(int z=0;z<2;z++){ u64 p=P[z]; auto md=[&](i64 x){ return x>=0?(u64)x%p:p-(u64)(-x)%p; }; u64 v=0; for(int i=0;i<5;i++) v=(u64)(((u128)mulm(v,n,p)+md(l.c[i]))%p); if(v!=mulm(t[z][n-A.n0],l.den,p)) g=false; } if(g) same++; else if(bad<0) bad=n; }
        bool pr=bad<0&&same>=5; all&=pr; add+=",{\"claim\":"+to_string(ci++)+",\"formula\":\"n mod "+to_string(l.p)+" = "+to_string(l.r)+", n>"+to_string(l.n1-1)+"\",\"status\":\""+(pr?"PROVED":"FALSE")+"\",\"how\":\"polynomial of degree <=4 on the class by claim 0, equal at "+to_string(same)+" places\""+(bad>=0?",\"fails_at\":"+to_string(bad):"")+"}"; }
    auto at=j.rfind("],\"status\""); j=j.substr(0,at)+add+(all?"],\"status\":\"PROVED\"}":"],\"status\":\"PARTIAL\"}"); out<<j<<endl; cout<<j<<endl; } return 0; }

int main(int argc,char**argv){ vector<Model> ms={mGraph,mLinks,mTours,mRookTurn,mKingDom}; addMore(ms); addMore2(ms); if(argc>1&&string(argv[1])=="--triangle-knights") return triangleKnights(argc,argv); if(argc>1&&string(argv[1])=="--residue") return residueClaims(argc,argv); return runAll(argc,argv,"links_tilings",[&](const Spec&s,const string&n,Automaton&A){ for(auto&f:ms) if(f(s,n,A)) return true; return false; }); }
