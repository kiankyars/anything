// perm_moves.cpp - slice "perm_moves": permutations of a grid (or of a line) whose elements may only make given moves,
// and a few smaller families about rows that are permutations, equal permanents, colourings and linear extensions.
// Compile: g++ -O2 -march=native -std=c++20 -I/workdir/tm perm_moves.cpp -o perm_moves
// Run: ./perm_moves SLICE.txt SLICE.names OUT.jsonl 15 2      (353 sequences)      and      ./perm_moves extras SLICE.txt OUT.jsonl
//      (tables A181196, A263693; hand proof A229718; corrected range for A179580, A179581, A179582; separate check of the small terms of A264075)
// check_gf.py then decides the generating functions quoted in the entries, METHOD.md holds the arguments that are not in the comments here.
#include "../tm.hpp"
typedef vector<pair<int,int>> Moves;                       // (row change, column change)
struct Shape{ bool nFirst=true; int k=0; int shift=0; int mult=1; };   // grid with mult*n+shift lines in the direction that grows, k cells per line
static string norm(string s){ s=regex_replace(s,regex("\\s*\\bX\\b\\s*"),"X"); s=regex_replace(s,regex("nX"),"nX"); s=regex_replace(s,regex("\\)\\s*X\\s*"),")X"); s=regex_replace(s,regex("\\s*X\\s*\\("),"X("); s=regex_replace(s,regex("(\\d|n)\\s*X\\s*(\\d|n)"),"$1X$2"); while(!s.empty()&&(s.back()=='.'||s.back()==' ')) s.pop_back(); return s; }
static bool shapeOf(const string&s,Shape&S){ smatch m;
  if(regex_search(s,m,regex("\\(n\\+(\\d+)\\)X\\((\\d+)\\+(\\d+)\\)"))){ S.nFirst=true; S.shift=stoi(m[1]); S.k=stoi(m[2])+stoi(m[3]); return true; }
  if(regex_search(s,m,regex("\\((\\d+)\\+(\\d+)\\)X\\(n\\+(\\d+)\\)"))){ S.nFirst=false; S.shift=stoi(m[3]); S.k=stoi(m[1])+stoi(m[2]); return true; }
  if(regex_search(s,m,regex("\\(2n\\)X\\((\\d+)\\+(\\d+)\\)"))){ S.nFirst=true; S.mult=2; S.k=stoi(m[1])+stoi(m[2]); return true; }
  if(regex_search(s,m,regex("\\(n\\+(\\d+)\\)X(\\d+)"))){ S.nFirst=true; S.shift=stoi(m[1]); S.k=stoi(m[2]); return true; }
  if(regex_search(s,m,regex("\\bnX(\\d+)"))){ S.nFirst=true; S.k=stoi(m[1]); return true; }
  if(regex_search(s,m,regex("\\b(\\d+)Xn\\b"))){ S.nFirst=false; S.k=stoi(m[1]); return true; }
  return false; }
// ---------------------------------------------------------------------------------------------------------------
// TEMPLATE 1. Permutations sigma of the cells of a grid with sigma(c)-c in a fixed set D for every cell c.
// (The arrays of the names are in bijection with these: the element that ends at place p comes from place q; replacing D by -D only
//  replaces sigma by its inverse, so it does not matter whether "index change" means new-old or old-new.)
// The lines (rows if n counts rows, else columns) are taken one after the other; every cell of the line chooses a target not used before.
// STATE after r lines: the set of used targets among the lines r-a+1..r+b (a = greatest backward, b = greatest forward move), all earlier
// targets being used. Lines before the first one count as used, so at the beginning the lower a lines of the window are full and the rest
// is empty; after the last line exactly the same must hold (everything used, nothing used beyond the end). Hence a(n)=(M^lines)[s,s].
// need[j] = targets for which cell j of the present line was the last chance: they must be used now (a necessary condition, only pruning).
// fixCap>=0: at most fixCap cells stay where they are (counter in the high bits of the state).
static bool gridPerm(Automaton&A,const Shape&S,Moves D,int fixCap=-1,size_t maxStates=600000){
  int k=S.k; if(!S.nFirst) for(auto&d:D) swap(d.first,d.second); sort(D.begin(),D.end()); D.erase(unique(D.begin(),D.end()),D.end());
  int a=0,b=0; for(auto&d:D){ a=max(a,-d.first); b=max(b,d.first); } if((a+b+1)*k>56) return false; if(D.empty()) return false;
  vector<u64> need(k,0); for(int c=0;c<k;c++){ pair<int,int> best={-99,-99}; for(auto&d:D){ int j=c-d.second; if(j<0||j>=k) continue; best=max(best,{-d.first,j}); } if(best.first>-99) need[best.second]|=1ull<<((-best.first+a)*k+c); }
  u64 s0=0; for(int i=0;i<a*k;i++) s0|=1ull<<i; const u64 CNT=1ull<<56,MSK=CNT-1; vector<pair<u64,i64>> cur,nx; vector<pair<u64,i64>> st={{s0,1}}; if(fixCap>=0) st={{s0,1}};
  A=build<u64,U128Hash>(-(long)S.shift/S.mult,st,[&](u64 key,auto emit){ cur.assign(1,{key,1}); for(int l=0;l<S.mult;l++){ for(int j=0;j<k;j++){ nx.clear(); for(auto&e:cur) for(auto&d:D){ int c=j+d.second; if(c<0||c>=k) continue; u64 bit=1ull<<((d.first+a)*k+c); if(e.first&bit) continue; u64 m2=e.first|bit; if((m2&need[j])!=need[j]) continue; if(fixCap>=0&&d.first==0&&d.second==0){ m2+=CNT; if((int)(m2>>56)>fixCap) continue; } nx.push_back({m2,e.second}); }
        sort(nx.begin(),nx.end()); size_t m=0; for(size_t i=0;i<nx.size();i++){ if(m&&nx[m-1].first==nx[i].first) nx[m-1].second+=nx[i].second; else nx[m++]=nx[i]; } nx.resize(m); cur.swap(nx); }
      size_t m=0; u64 low=(1ull<<k)-1; for(auto&e:cur){ u64 mk=e.first&MSK; if((mk&low)!=low&&a>0) continue; if(a==0&&(mk&low)!=low) continue; cur[m++]={(mk>>k)|(e.first&~MSK),e.second}; } cur.resize(m); sort(cur.begin(),cur.end()); }
      for(auto&e:cur) emit(e.first,e.second); },
    [&](u64 key)->i64{ return (key&MSK)==s0; },maxStates); return true; }
static bool gridPermShear(Automaton&A,const Shape&S,Moves D,int m,size_t maxStates=400000); // template 1c below
// TEMPLATE 1b. Splitting. In the direction of growth let gs = gcd of all line changes, gw = gcd of all changes inside a line. If gw>1 the cells whose place in the line is i mod gw
// never mix: the count is the product over i of the counts for the strips of width #{places = i mod gw} with the inner changes divided by gw. If gs>1 the lines i mod gs never mix:
// the count for m lines is the product over i<gs of the count b(#{lines = i mod gs}) with line changes divided by gs. STATE: tuple of states of the (reduced) automata of the
// factors; in the second case only the first factor makes a step and then goes to the end of the tuple (the factors are equal, so no phase is needed).
static bool gridPermAuto(Automaton&A,const Shape&S,Moves D,int fixCap=-1){ Moves E=D; if(!S.nFirst) for(auto&d:E) swap(d.first,d.second); int gs=0,gw=0,a=0,b=0; for(auto&d:E){ gs=__gcd(gs,abs(d.first)); gw=__gcd(gw,abs(d.second)); a=max(a,-d.first); b=max(b,d.first); }
  static const int force=getenv("SHEAR")?atoi(getenv("SHEAR")):0; if(force) return gridPermShear(A,S,D,force);
  if(fixCap<0&&S.mult==1&&(a+b)*S.k>=28&&gs<2&&gw<2) for(int m:{1,-1}){ int a2=0,b2=0; for(auto&d:E){ a2=max(a2,m*d.second-d.first); b2=max(b2,d.first-m*d.second); } if(a2+b2<a+b) return gridPermShear(A,S,D,m); }
  if(fixCap>=0||S.mult!=1||(a+b)*S.k<24||(gs<2&&gw<2)) return gridPerm(A,S,D,fixCap,3000000);
  Shape T; T.nFirst=true; T.shift=0; typedef vector<int> K; if(gw>=2){ vector<Automaton> B; for(int i=0;i<gw&&i<S.k;i++){ T.k=(S.k-i+gw-1)/gw; Moves F; for(auto&d:E) F.push_back({d.first,d.second/gw}); Automaton X; if(!gridPermAuto(X,T,F)) return false; if(X.overflow){A=X;return true;} B.push_back(reduced(X)); if(!B.back().size()) return false; }
    bool same=B.size()==2&&(S.k%gw)==0; vector<pair<K,i64>> st{{K{},1}}; for(auto&X:B){ vector<pair<K,i64>> n2; for(auto&e:st) for(size_t i=0;i<X.size();i++) if(X.start[i]){ K k2=e.first; k2.push_back(i); n2.push_back({k2,e.second*X.start[i]}); } st.swap(n2); }
    A=build<K,VecHash>(-(long)S.shift,st,[&](const K&key,auto emit){ function<void(size_t,K,i64)> rec=[&](size_t i,K t,i64 w){ if(i==B.size()){ if(same&&t[0]>t[1]) swap(t[0],t[1]); emit(t,w); return; } for(auto&e:B[i].M[key[i]]){ K u=t; u.push_back(e.first); rec(i+1,u,w*e.second); } }; rec(0,K{},1); },[&](const K&key)->i64{ i64 w=1; for(size_t i=0;i<B.size();i++) w*=B[i].fin[key[i]]; return w; },400000); return true; }
  Automaton X; { T.k=S.k; Moves F; for(auto&d:E) F.push_back({d.first/gs,d.second}); if(!gridPermAuto(X,T,F)) return false; if(X.overflow){A=X;return true;} X=reduced(X); if(!X.size()) return false; }
  vector<pair<K,i64>> st{{K{},1}}; for(int c=0;c<gs;c++){ vector<pair<K,i64>> n2; for(auto&e:st) for(size_t i=0;i<X.size();i++) if(X.start[i]){ K k2=e.first; k2.push_back(i); n2.push_back({k2,e.second*X.start[i]}); } st.swap(n2); }
  A=build<K,VecHash>(-(long)S.shift,st,[&](const K&key,auto emit){ for(auto&e:X.M[key[0]]){ K t(key.begin()+1,key.end()); t.push_back(e.first); emit(t,e.second); } },[&](const K&key)->i64{ i64 w=1; for(int x:key) w*=X.fin[x]; return w; },1500000); return true; }
// TEMPLATE 1c. The same count, scanned along slanted lines. Let s be the line (direction of growth), w the place in it (0..k-1), L the number of lines. Put s'=s-m*w (m>=1; m<0 is reduced to
// m>0 by reflecting w). A move (ds,dw) becomes (ds-m*dw,dw), which can make the window much smaller. In the new coordinates the grid is the slanted strip 0<=s'+m*w<=L-1:
// lines s'=-P..-1 (P=m(k-1)) are cut on one side, the lines 0..L-P-1 are complete, the lines L-P..L-1 are cut on the other side. Cells outside the grid are blocked: they are no
// sources, and as targets they count as used from the moment their line enters the window. STATE before line t: used or blocked cells of the lines t-a..t+b-1. The start vector is the
// distribution after the P cut lines at the beginning, fin = number of ways to do the P cut lines at the end (cells beyond the end must be unused when they become blocked). So
// a(n)=start*M^(L-P)*fin for all L>=P. For smaller L the formula does not apply (n0=P-shift).
static bool gridPermShear(Automaton&A,const Shape&S,Moves D,int m,size_t maxStates){ int k=S.k; if(!S.nFirst) for(auto&d:D) swap(d.first,d.second); if(m<0){ m=-m; for(auto&d:D) d.second=-d.second; } if(!m||S.mult!=1) return false; int a=0,b=0; for(auto&d:D){ d.first-=m*d.second; a=max(a,-d.first); b=max(b,d.first); } sort(D.begin(),D.end()); D.erase(unique(D.begin(),D.end()),D.end()); if((a+b+1)*k>60) return false; const int P=m*(k-1); const u64 low=(1ull<<k)-1;
  typedef vector<pair<u64,i64>> V; auto line=[&](const V&in,u64 src,u64 enter){ V cur,nx; for(auto&e:in) cur.push_back({e.first|enter<<((a+b)*k),e.second}); for(int w=0;w<k;w++) if(src>>w&1){ nx.clear(); for(auto&e:cur) for(auto&d:D){ int c=w+d.second; if(c<0||c>=k) continue; u64 bit=1ull<<((d.first+a)*k+c); if(!(e.first&bit)) nx.push_back({e.first|bit,e.second}); } sort(nx.begin(),nx.end()); size_t q=0; for(size_t i=0;i<nx.size();i++){ if(q&&nx[q-1].first==nx[i].first) nx[q-1].second+=nx[i].second; else nx[q++]=nx[i]; } nx.resize(q); cur.swap(nx); }
      V r; for(auto&e:cur) if((e.first&low)==low) r.push_back({e.first>>k,e.second}); return r; };
  auto left=[&](int t){ u64 x=0; for(int w=0;w<k;w++) if(t+m*w<0) x|=1ull<<w; return x; };       // blocked at the beginning in line t
  auto right=[&](int i){ u64 x=0; for(int w=0;w<k;w++) if(m*w>i) x|=1ull<<w; return x; };          // blocked at the end in line L-1-i (i may be negative: whole line)
  u64 s0=0; for(int i=0;i<a+b;i++) s0|=left(-P-a+i)<<(i*k); V st{{s0,1}}; for(int t=-P;t<0;t++) st=line(st,low&~left(t),left(t+b));
  A=build<u64,U128Hash>(P-(long)S.shift,st,[&](u64 key,auto emit){ for(auto&e:line(V{{key,1}},low,0)) emit(e.first,e.second); },
    [&](u64 key)->i64{ u64 z=key; for(int i=0;i<b;i++){ u64 r=right(P-1-i)<<((a+i)*k); if(z&r) return 0; z|=r; } V cur{{z,1}}; for(int t=0;t<P;t++) cur=line(cur,low&~right(P-1-t),right(P-1-t-b)); i64 w=0; for(auto&e:cur) if(e.first==(1ull<<((a+b)*k))-1) w+=e.second; return w; },maxStates); return true; }
// TEMPLATE 2. As template 1, with "rows and columns in increasing lexicographic order". The entries are distinct, so two rows compare as their
// first entries do, and two columns as their top entries do: the first column and the first row of the array must increase. The entry at place p is
// the number (row major) of the place p+d. STATE: window of used places as above, plus the move d chosen by the first cell of the last line
// (its value relative to that line); -1 before the first line. The order inside the first line is checked while that line is made.
static bool gridPermLex(Automaton&A,const Shape&S,Moves D){ int k=S.k; if(!S.nFirst) for(auto&d:D) swap(d.first,d.second); int a=0,b=0; for(auto&d:D){ a=max(a,-d.first); b=max(b,d.first); } if((a+b+1)*k>50) return false;
  u64 s0=0; for(int i=0;i<a*k;i++) s0|=1ull<<i; auto val=[&](int s,int w,const pair<int,int>&d){ int x=s+d.first+50,y=w+d.second+50; return S.nFirst?x*1000+y:y*1000+x; }; typedef pair<u64,int> K; struct H{ size_t operator()(const K&k)const{ return U128Hash()((u128)k.first<<8|(unsigned)(k.second+1)); } };
  vector<pair<K,i64>> st={{{s0,-1},1}};
  A=build<K,H>(-(long)S.shift,st,[&](K key,auto emit){ function<void(int,u64,int,int)> rec=[&](int j,u64 m,int d0,int last){ if(j==k){ u64 low=(1ull<<k)-1; if((m&low)!=low) return; emit(K{m>>k,d0},1); return; }
      for(int i=0;i<(int)D.size();i++){ int c=j+D[i].second; if(c<0||c>=k) continue; u64 bit=1ull<<((D[i].first+a)*k+c); if(m&bit) continue; if(j==0&&key.second>=0&&!(val(0,0,D[key.second])<val(1,0,D[i]))) continue; if(key.second<0&&j>0&&!(val(0,j-1,D[last])<val(0,j,D[i]))) continue; rec(j+1,m|bit,j==0?i:d0,i); } }; rec(0,key.first,-1,-1); },
    [&](K key)->i64{ return key.first==s0; },600000); return true; }
// TEMPLATE 3. Every element moves exactly one step horizontally or vertically, no 2-loops: every cell has one arrow in and one arrow out along grid
// edges, and no edge carries both directions. STATE: for each column the edge to the next row (0 no arrow, 1 down, 2 up); all 0 at both ends.
static bool noTwoLoops(Automaton&A,const Shape&S){ int k=S.k; vector<int> p3(k+1,1); for(int i=0;i<k;i++) p3[i+1]=p3[i]*3;
  A=build<u64,U128Hash>(-(long)S.shift,vector<pair<u64,i64>>{{0,1}},[&](u64 key,auto emit){ map<pair<u64,int>,i64> cur,nx; cur[{key,0}]=1; for(int j=0;j<k;j++){ nx.clear(); for(auto&e:cur){ u64 v=e.first.first; int up=v/p3[j]%3,h=e.first.second; int in=(up==1)+(h==1),out=(up==2)+(h==2); for(int h2=0;h2<(j+1<k?3:1);h2++) for(int v2=0;v2<3;v2++) if(in+(h2==2)+(v2==2)==1&&out+(h2==1)+(v2==1)==1) nx[{v-(u64)up*p3[j]+(u64)v2*p3[j],h2}]+=e.second; } cur.swap(nx); } for(auto&e:cur) emit(e.first.first,e.second); },
    [&](u64 key)->i64{ return key==0; },600000); return true; }
// TEMPLATE 4. Permutations p of 0..n-1 with |p(i)-i|<=k and a rule on neighbouring entries. Places i=0,1,2,... are filled one after the other.
// STATE before place i: which of the values i-k..i+k-1 are used (smaller ones all are, larger ones none) and what the rule needs of the last entries,
// always relative to i:  R = the last w-1 entries (max-min<=d in every w consecutive entries); I = last entry and the direction of the last step;
// M = last two entries and the last median; V = last entries as needed; T = min(2, sum of (2-|p(i)-i|)).
// Values below 0 count as used; at the end exactly the values below n are used.
struct LKey{ unsigned m; signed char x[7]; bool operator==(const LKey&o)const{ return m==o.m&&!memcmp(x,o.x,7);} }; struct LHash{ size_t operator()(const LKey&k)const{ u64 h=k.m; for(int i=0;i<7;i++) h=h*131+(unsigned char)k.x[i]; h^=h>>31; h*=0x9E3779B97F4A7C15ull; return h^(h>>30);} };
static const int NO=100; static inline int med3(int a,int b,int c){ return max(min(a,b),min(max(a,b),c)); }
static bool linePerm(Automaton&A,int k,char type,int w,int d,int variant=0){ if(2*k+1>30) return false; unsigned s0=(1u<<k)-1; LKey st; memset(&st,0,sizeof st); st.m=s0; if(type=='R'||type=='M'||type=='V'||type=='I') for(int i=0;i<7;i++) st.x[i]=NO; if(type=='I') st.x[1]=0; 
  A=build<LKey,LHash>(0,vector<pair<LKey,i64>>{{st,1}},[&](const LKey&key,auto emit){ for(int v=0;v<=2*k;v++){ if(key.m>>v&1) continue; unsigned m2=key.m|1u<<v; if(!(m2&1)) { continue; } int p=v-k; // value relative to place i
      LKey t=key; t.m=m2>>1; if(type=='R'){ int lo=p,hi=p; bool full=true; for(int i=0;i<w-1;i++){ if(key.x[i]==NO){ full=false; break; } lo=min(lo,(int)key.x[i]); hi=max(hi,(int)key.x[i]); } if(full&&hi-lo>d) continue; for(int i=w-2;i>0;i--) t.x[i]=key.x[i-1]==NO?NO:key.x[i-1]-1; t.x[0]=p-1; }
      else if(type=='I'){ int dir=0; if(key.x[0]!=NO) dir=p>key.x[0]?1:2; if(dir&&dir==key.x[1]&&(d>>(dir-1)&1)) continue; t.x[0]=p-1; t.x[1]=dir; }
      else if(type=='M'){ int nm=NO; if(key.x[1]!=NO){ nm=med3(p,key.x[0],key.x[1]); if(key.x[2]!=NO&&nm<key.x[2]) continue; } t.x[0]=p-1; t.x[1]=key.x[0]==NO?NO:key.x[0]-1; t.x[2]=nm==NO?NO:nm-1; }
      else if(type=='V'){ // average of the last three <= median of the three before (variant 0: overlapping window shifted by one; variant 1: the three elements before those)
        if(variant==0){ if(key.x[2]!=NO&&p+key.x[0]+key.x[1]>3*med3(key.x[0],key.x[1],key.x[2])) continue; for(int i=2;i>0;i--) t.x[i]=key.x[i-1]==NO?NO:key.x[i-1]-1; t.x[0]=p-1; }
        else { if(key.x[4]!=NO&&p+key.x[0]+key.x[1]>3*med3(key.x[2],key.x[3],key.x[4])) continue; for(int i=4;i>0;i--) t.x[i]=key.x[i-1]==NO?NO:key.x[i-1]-1; t.x[0]=p-1; } }
      else if(type=='T'){ t.x[0]=min(2,key.x[0]+(2-abs(p))); }
      emit(t,1); } },
    [&](const LKey&key)->i64{ return key.m==s0&&(type!='T'||key.x[0]>=2); },1500000); return true; }
// TEMPLATE 4b. Permutations of 0..n-1 without bound on the displacement, every three consecutive entries having max-min<=d. The values v=0,1,2,... are inserted one after the other.
// The values <v stand in blocks of consecutive places. When v comes, its left neighbour is: nothing (v is the first entry), a larger value (left end stays open), or the right end
// of a block; the same on the right; two different blocks may be joined. STATE: the set of blocks; for every open end its value and that of its inner neighbour relative to v; closed ends are marked.
// Every triple is checked when its largest entry comes. An open end e (or its inner neighbour) with v-e>d is dead, because the next neighbour w>=v will be in a triple with it (n>=3; for n=2 this
// does not occur when d>=1). Blocks are told apart by the values at their ends, so every permutation belongs to exactly one path. At the end there is one block with both ends closed (or nothing, n=0).
static bool freeRange(Automaton&A,int d){ typedef vector<signed char> K; // blocks of 6: Lclosed,l1,l2,Rclosed,r1,r2 ; NO = no such entry
  A=build<K,VecHash>(0,vector<pair<K,i64>>{{K{},1}},[&](const K&key,auto emit){ int B=key.size()/6; auto at=[&](int b,int i)->int{ return key[6*b+i]; }; bool hasL=false,hasR=false; for(int b=0;b<B;b++){ hasL|=at(b,0); hasR|=at(b,3); if(at(b,0)&&at(b,3)) return; }
      // the new value is 0 relative to itself; l: -2 = first entry, -1 = open, b>=0 = right end of block b;  r likewise
      for(int l=-2;l<B;l++) for(int r=-2;r<B;r++){ if(l==-2&&hasL) continue; if(r==-2&&hasR) continue; if(l>=0&&(l==r||at(l,3))) continue; if(r>=0&&at(r,0)) continue; bool ok=true; auto chk=[&](int x,int y){ if(x!=NO&&y!=NO&&0-min(x,y)>d) ok=false; };
        if(l>=0) chk(at(l,5),at(l,4)); if(r>=0) chk(at(r,1),at(r,2)); if(l>=0&&r>=0) chk(at(l,4),at(r,1)); if(!ok) continue;
        int Lc,l1=NO,l2=NO,Rc,r1=NO,r2=NO; if(l==-2) Lc=1; else if(l==-1){ Lc=0; l1=0; l2=r>=0?at(r,1):NO; } else { Lc=at(l,0); if(!Lc){ l1=at(l,1); l2=at(l,2)==NO?0:at(l,2); } }
        if(r==-2) Rc=1; else if(r==-1){ Rc=0; r1=0; r2=l>=0?at(l,4):NO; } else { Rc=at(r,3); if(!Rc){ r1=at(r,4); r2=at(r,5)==NO?0:at(r,5); } }
        vector<array<signed char,6>> bl; for(int b=0;b<B;b++) if(b!=l&&b!=r){ array<signed char,6> x; for(int i=0;i<6;i++) x[i]=at(b,i); bl.push_back(x); } bl.push_back({(signed char)Lc,(signed char)l1,(signed char)l2,(signed char)Rc,(signed char)r1,(signed char)r2});
        for(auto&x:bl) for(int i:{1,2,4,5}) if(x[i]!=NO){ x[i]--; if(-x[i]>d) ok=false; } if(!ok) continue; if(bl.size()>1) for(auto&x:bl) if(x[0]&&x[3]) ok=false; if(!ok) continue; sort(bl.begin(),bl.end()); K t; for(auto&x:bl) t.insert(t.end(),x.begin(),x.end()); emit(t,1); } },
    [&](const K&key)->i64{ return key.empty()||(key.size()==6&&key[0]&&key[3]); },400000); return true; }
// TEMPLATE 5. Every 2X2 permanent equal, entries 0..q. STATE: last row and the common value of the permanent (-1 while there is only one row).
static bool permanents(Automaton&A,const Shape&S,int q){ int k=S.k; long R=1; for(int i=0;i<k;i++) R*=q+1; if(R>5000||k<2) return false; vector<vector<int>> rows(R,vector<int>(k)); for(long r=0;r<R;r++){ long t=r; for(int i=0;i<k;i++){ rows[r][i]=t%(q+1); t/=q+1; } } vector<pair<u64,i64>> st; for(long r=0;r<R;r++) st.push_back({(u64)r*1000,1});
  A=build<u64,U128Hash>(1-(long)S.shift,st,[&](u64 key,auto emit){ long r=key/1000; int P=(int)(key%1000)-1; auto&x=rows[r]; for(long s=0;s<R;s++){ auto&y=rows[s]; int Q=P; bool ok=true; for(int i=0;i+1<k&&ok;i++){ int v=x[i]*y[i+1]+x[i+1]*y[i]; if(Q<0) Q=v; else if(Q!=v) ok=false; } if(ok) emit((u64)s*1000+Q+1,1); } },[&](u64){ return (i64)1; },600000); return true; }
// TEMPLATE 6. Colourings with colours 0..q-1 introduced in row major order, no element equal to a neighbour in one of the given directions.
// STATE: the last h rows (h = greatest row distance of a neighbour) and the number u of colours used so far. A new colour has only one name (u).
// Colours that are used may be renamed among themselves without changing the number of continuations, so the window is relabelled by first occurrence.
static bool colourings(Automaton&A,const Shape&S,int q,Moves nb){ if(!S.nFirst) return false; int k=S.k,h=0; for(auto&d:nb){ if(d.first>0||(d.first==0&&d.second>0)) d={-d.first,-d.second}; h=max(h,-d.first); } sort(nb.begin(),nb.end()); nb.erase(unique(nb.begin(),nb.end()),nb.end()); if((h+1)*k*3>60) return false;
  // key: 3 bits per cell, row 0 of the window = oldest; value 7 = row does not exist; u in bits 60..63
  auto canon=[&](u64 w,int u){ int mp[8]; for(int i=0;i<8;i++) mp[i]=-1; mp[7]=7; int c=0; u64 r=0; for(int i=0;i<h*k;i++){ int v=w>>(3*i)&7; if(mp[v]<0) mp[v]=c++; r|=(u64)mp[v]<<(3*i); } return r|(u64)u<<60; };
  u64 s=0; for(int i=0;i<h*k;i++) s|=7ull<<(3*i);
  A=build<u64,U128Hash>(-(long)S.shift,vector<pair<u64,i64>>{{s,1}},[&](u64 key,auto emit){ int u0=key>>60; u64 w0=key&((1ull<<60)-1); function<void(int,u64,int)> rec=[&](int j,u64 w,int u){ if(j==k){ emit(canon(w>>(3*k),u),1); return; } for(int v=0;v<=u&&v<q;v++){ bool ok=true; for(auto&d:nb){ int c=j+d.second; if(c<0||c>=k) continue; int x=w>>(3*((h+d.first)*k+c))&7; if(x==v){ ok=false; break; } } if(ok) rec(j+1,w|(u64)v<<(3*(h*k+j)),max(u,v+1)); } }; rec(0,w0,u0); },
    [&](u64){ return (i64)1; },600000); return true; }
// TEMPLATE 7. Linear extensions: 1,2,3,... are put into the cells of an nXk board (cls: 0 all cells, 1 only cells with (row+col) even, 2 only odd) such that rows, columns,
// diagonals and antidiagonals of these cells increase. The filled cells form an order ideal: in every row a left segment. STATE after as many numbers as the first n rows hold:
// the ideal relative to its first unfinished row f: parity of f and the numbers of filled cells in rows f,f+1,.... n-f follows from the sum. The board of n rows is full exactly
// when the ideal is "all rows before n, nothing else"; ideals only grow, so nothing was put below row n before. One step n -> n+1 adds the number of cells of row n.
static bool linext(Automaton&A,const Shape&S,int cls){ if(!S.nFirst) return false; int k=S.k; auto in=[&](int r,int c){ return cls==0||((r+c)&1)==(cls==1?0:1); }; auto cnt=[&](int par){ int t=0; for(int c=0;c<k;c++) t+=in(par,c); return t; }; int N[2]={cnt(0),cnt(1)}; if(!N[0]||!N[1]) return false;
  vector<vector<int>> cells(2); for(int p=0;p<2;p++) for(int c=0;c<k;c++) if(in(p,c)) cells[p].push_back(c);
  typedef vector<signed char> K; // [parity of f, counts...]
  auto addAll=[&](const K&x,auto put){ int f=x[0]; int R=x.size()-1; auto filled=[&](int r,int c)->bool{ if(r<0) return true; if(r>=R) return false; int p=(f+r)&1; int i=lower_bound(cells[p].begin(),cells[p].end(),c)-cells[p].begin(); return i<x[1+r]; };
    for(int r=0;r<=R;r++){ int p=(f+r)&1; int m=r<R?x[1+r]:0; if(m>=N[p]) continue; int c=cells[p][m]; bool ok=true; // all cells above it in the poset order must be filled: nearest ones of the class in the column, diagonal, antidiagonal
      for(int dc=-1;dc<=1&&ok;dc++) for(int dr=1;dr<=2;dr++){ int cc=c-dc*dr; if(cc<0||cc>=k) break; if(!in((f+r-dr+4)&1,cc)) continue; if(!filled(r-dr,cc)) ok=false; break; }
      if(!ok) continue; K y=x; if(r==R) y.push_back(0); y[1+r]++; while(y.size()>1&&y[1]==N[(int)y[0]]){ y.erase(y.begin()+1); y[0]^=1; } put(y); } };
  A=build<K,VecHash>(0,vector<pair<K,i64>>{{K{0},1}},[&](const K&key,auto emit){ int sum=0; for(size_t i=1;i<key.size();i++) sum+=key[i]; int f=key[0]; int par=f; while(sum>0){ sum-=N[par]; par^=1; } if(sum<0) return; map<K,i64> cur,nx; cur[key]=1; for(int t=0;t<N[par];t++){ nx.clear(); for(auto&e:cur) addAll(e.first,[&](const K&y){ nx[y]+=e.second; }); cur.swap(nx); } for(auto&e:cur) emit(e.first,e.second); },
    [&](const K&key)->i64{ return key.size()==1; },400000); return true; }
// TEMPLATE 8. Rows are permutations of k things. (a) rows with at least as many downsteps as the row before; optionally rows lexicographically nonincreasing/nondecreasing.
// STATE: last row (all k! of them if the lexicographic order matters, otherwise only its number of downsteps).
static bool downsteps(Automaton&A,int k,int lex){ vector<int> p(k); iota(p.begin(),p.end(),0); vector<int> des; do{ int d=0; for(int i=0;i+1<k;i++) d+=p[i]>p[i+1]; des.push_back(d); }while(next_permutation(p.begin(),p.end())); int F=des.size(); if(lex&&F>800) return false;
  if(lex){ vector<pair<int,i64>> st; for(int i=0;i<F;i++) st.push_back({i,1}); A=build<int,hash<int>>(1,st,[&](int x,auto emit){ for(int y=0;y<F;y++) if(des[y]>=des[x]&&(lex==1?y<=x:y>=x)) emit(y,1); },[&](int){return (i64)1;}); }
  else { vector<i64> E(k,0); for(int d:des) E[d]++; vector<pair<int,i64>> st; for(int i=0;i<k;i++) st.push_back({i,E[i]}); A=build<int,hash<int>>(1,st,[&](int x,auto emit){ for(int y=x;y<k;y++) emit(y,E[y]); },[&](int){return (i64)1;}); } return true; }
// (b) no column j greater than column j-1 in all rows. STATE: the set of j such that column j was greater than column j-1 in all rows so far; it must be empty at the end.
static bool noColumnGreater(Automaton&A,int k){ vector<int> p(k); iota(p.begin(),p.end(),0); map<int,i64> asc; do{ int a=0; for(int i=0;i+1<k;i++) if(p[i+1]>p[i]) a|=1<<i; asc[a]++; }while(next_permutation(p.begin(),p.end()));
  A=build<int,hash<int>>(0,vector<pair<int,i64>>{{(1<<(k-1))-1,1}},[&](int x,auto emit){ for(auto&e:asc) emit(x&e.first,e.second); },[&](int x){ return (i64)(x==0); }); return true; }
// TEMPLATE 9. Permutations of 1..n+c with (deficiencies - exceedances) >= n. As deficiencies+exceedances+fixed points = n+c this says 2*exc+fix <= c. Places i=1,2,.. in order.
// STATE: h = number of places j<=i with p(j)>i (= number of values <=i that are taken by places >i), exc, fix. Step i: p(i)>i & value i taken later: h+1, 1 way; p(i)<i & value i taken earlier: h-1, h*h ways;
// p(i)>i & value i taken by an earlier place: h ways, exceedance; p(i)<i & value i taken later: h ways; fixed point: 1 way.
static bool deficiencies(Automaton&A,int c){ auto code=[](int h,int e,int f){ return h*10000+e*100+f; }; A=build<int,hash<int>>(-c,vector<pair<int,i64>>{{0,1}},[&](int x,auto emit){ int h=x/10000,e=x/100%100,f=x%100; auto go=[&](int h2,int e2,int f2,i64 w){ if(w&&2*e2+f2<=c) emit(code(h2,e2,f2),w); }; go(h+1,e+1,f,1); if(h) go(h-1,e,f,(i64)h*h); go(h,e+1,f,h); go(h,e,f,h); go(h,e,f+1,1); },[&](int x)->i64{ return x/10000==0; }); return true; }
// ---------------------------------------------------------------------------------------------------------------
static Moves cityBlock(int lo,int hi){ Moves D; for(int i=-hi;i<=hi;i++) for(int j=-hi;j<=hi;j++){ int s=abs(i)+abs(j); if(s>=lo&&s<=hi) D.push_back({i,j}); } return D; }
static bool model(const Spec&s,const string&raw,Automaton&A){ string name=norm(raw); smatch m; Shape S; Moves D; auto has=[&](const char*t){ return name.find(t)!=string::npos; };
  // index changes
  if(regex_search(name,m,regex("^Number of (\\S+) arrays of permutations of \\S+ with each element having (index change \\+-\\(\\.,\\.\\)|index change \\(\\+-,\\+-\\)|directed index change) ([-0-9, or]+)$"))){ if(!shapeOf(name,S)) return false; string kind=m[2],t=m[3]; static const regex d("(-?\\d+),(-?\\d+)"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i){ int x=stoi((*i)[1]),y=stoi((*i)[2]); if(kind[0]=='d') D.push_back({x,y}); else if(kind=="index change +-(.,.)"){ D.push_back({x,y}); D.push_back({-x,-y}); } else for(int a:{-1,1}) for(int b:{-1,1}) D.push_back({a*x,b*y}); } return gridPermAuto(A,S,D); }
  if(regex_search(name,m,regex("^Number of permutations of 1\\.\\.n with displacements restricted to \\{([-0-9,]+)\\}$"))){ for(auto&q:splits(m[1],',')) D.push_back({stoi(q),0}); S.k=1; return gridPermAuto(A,S,D); }
  // "array permutations with each element ..."
  if(regex_search(name,m,regex("^Number of (nX\\d+|\\d+Xn) array permutations with (?:each|every) element (.*)$"))){ if(!shapeOf(name,S)) return false; string t=m[2]; Moves king=cityBlock(1,1); for(int a:{-1,1}) for(int b:{-1,1}) king.push_back({a,b}); auto add=[&](Moves E,bool both){ for(auto&d:E){ D.push_back(d); if(both) D.push_back({-d.first,-d.second}); } };
    if(t=="moved no more than a city block distance of two") D=cityBlock(0,2);
    else if(t=="moved by a city block distance of no more than three") D=cityBlock(0,3);
    else if(t=="moved but moved no more than a city block distance of two") D=cityBlock(1,2);
    else if(t=="making zero or one knight moves"){ add({{0,0}},false); add({{1,2},{2,1},{1,-2},{2,-1}},true); }
    else if(t=="making a single king move") D=king;
    else if(t=="making zero or one king moves"){ D=king; D.push_back({0,0}); }
    else if(t=="not moved or moved diagonally or antidiagonally by one"){ add({{0,0},{1,1},{1,-1}},true); }
    else if(t=="moving zero or one space diagonally, horizontally or vertically"){ add({{0,0},{1,1},{0,1},{1,0}},true); }
    else if(t=="moving one space diagonally, horizontally or vertically"){ add({{1,1},{0,1},{1,0}},true); }
    else if(t=="moving zero or one space horizontally or diagonally"){ add({{0,0},{0,1},{1,1}},true); }
    else if(t=="moving zero or one space horizontally, diagonally or antidiagonally"){ add({{0,0},{0,1},{1,1},{1,-1}},true); }
    else if(t=="not moving, or moving one space N, SW or SE"){ add({{0,0},{-1,0},{1,-1},{1,1}},false); }
    else if(t=="not moving, or moving one space E, S or NW"){ add({{0,0},{0,1},{1,0},{-1,-1}},false); }
    else if(t=="making zero or one right-handed knight moves (out 2, right 1)"){ add({{0,0},{-2,1},{1,2},{2,-1},{-1,-2}},false); }
    else return false; return gridPermAuto(A,S,D); }
  if(regex_search(name,m,regex("^Number of permutations of an nX(\\d+) array with each element moving exactly one horizontally or vertically and without 2-loops$"))){ S.k=stoi(m[1]); return noTwoLoops(A,S); }
  if(regex_search(name,m,regex("^Number of (\\S+) arrays of permutations of \\S+ with each element moved a city block distance of (exactly 2|0 or 2)$"))){ if(!shapeOf(name,S)) return false; for(auto&d:cityBlock(0,2)) if(abs(d.first)+abs(d.second)==2||(m[2]=="0 or 2"&&d.first==0&&d.second==0)) D.push_back(d); return gridPermAuto(A,S,D); }
  if(regex_search(name,m,regex("^Number of (\\S+) arrays of permutations of \\S+ with each element moved 0 or 1 knight moves and no more than (\\d+) element left unmoved$"))){ if(!shapeOf(name,S)) return false; D={{0,0}}; for(int a:{-1,1}) for(int b:{-1,1}){ D.push_back({a,2*b}); D.push_back({2*a,b}); } return gridPermAuto(A,S,D,stoi(m[2])); }
  if(regex_search(name,m,regex("^Number of (\\S+) arrays of permutations of \\S+ filled by rows with each element moved a city block distance of ([0-9 or]+), and rows and columns in increasing lexicographic order$"))){ if(!shapeOf(name,S)) return false; string t=m[2]; set<int> ok; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i) ok.insert(stoi(i->str())); for(auto&x:cityBlock(0,*ok.rbegin())) if(ok.count(abs(x.first)+abs(x.second))) D.push_back(x); return gridPermLex(A,S,D); }
  if(regex_search(name,m,regex("^Number of length n arrays of permutations of 0\\.\\.n-1 with each element moved by -n to n places and every three consecutive elements having its maximum within (\\d+) of its minimum$"))) return freeRange(A,stoi(m[1]));
  // permutations on a line
  if(regex_search(name,m,regex("^Number of length n arrays of permutations of 0\\.\\.n-1 with each element moved by -(\\d+) to (\\d+) places and (.*)$"))){ int k=stoi(m[1]); if(k!=stoi(m[2])) return false; string t=m[3]; smatch q;
    if(regex_match(t,q,regex("every (three|four) consecutive elements having its maximum within (\\d+) of its minimum"))) return linePerm(A,k,'R',q[1]=="three"?3:4,stoi(q[2]));
    if(t=="with no two consecutive increases") return linePerm(A,k,'I',0,1); if(t=="with no two consecutive decreases") return linePerm(A,k,'I',0,2); if(t=="with no two consecutive increases or two consecutive decreases") return linePerm(A,k,'I',0,3);
    if(t=="the median of every three consecutive elements nondecreasing") return linePerm(A,k,'M',0,0);
    if(t=="the average of every three consecutive elements is never greater than the median of the previous three elements") return linePerm(A,k,'V',0,0,getenv("VARIANT")?atoi(getenv("VARIANT")):0);
    if(t=="the total absolute value of displacements not greater than 2*(n-1)"&&k==2) return linePerm(A,k,'T',0,0); return false; }
  if(regex_search(name,m,regex("^Number of (\\S+) 0\\.\\.(\\d+) matrices with each 2X2 permanent equal$"))){ if(!shapeOf(name,S)||!S.nFirst) return false; return permanents(A,S,stoi(m[2])); }
  if(regex_search(name,m,regex("^Number of (\\S+) 0\\.\\.(\\d+) arrays with new values 0\\.\\.(\\d+) introduced in row major order and no element equal to any (.*) neighbor \\(colorings ignoring permutations of colors\\)$"))){ if(!shapeOf(name,S)||m[2]!=m[3]) return false; Moves nb; if(m[4]=="knight-move") nb={{-1,-2},{-1,2},{-2,-1},{-2,1}}; else if(m[4]=="horizontal, vertical or antidiagonal") nb={{0,-1},{-1,0},{-1,1}}; else return false; return colourings(A,S,stoi(m[2])+1,nb); }
  if(regex_search(name,m,regex("^Number of nX(\\d+) matrices containing a permutation of 1\\.\\.n\\*(\\d+) in increasing order rowwise, columnwise, diagonally and \\(downwards\\) antidiagonally$"))){ S.k=stoi(m[1]); return linext(A,S,0); }
  if(regex_search(name,m,regex("^Number of permutations of \\S+ on (even|odd) squares of an nX(\\d+) array such that each row, column, diagonal and \\(downwards\\) antidiagonal of (even|odd) squares is increasing$"))){ S.k=stoi(m[2]); return linext(A,S,m[1]=="even"?1:2); }
  if(regex_search(name,m,regex("^Number of nX(\\d+) arrays with each row a permutation of 1\\.\\.(\\d+) having at least as many downsteps as the preceding row(, with rows in lexicographically (nonincreasing|nondecreasing) order)?$"))) return downsteps(A,stoi(m[1]),!m[3].matched?0:m[4]=="nonincreasing"?1:2);
  if(regex_search(name,m,regex("^Number of nX(\\d+) arrays with rows being permutations of 0\\.\\.(\\d+) and no column j greater than column j-1 in all rows$"))) return noColumnGreater(A,stoi(m[1]));
  if(regex_search(name,m,regex("^Number of permutations of (?:\\{1, \\.\\.\\., n\\+(\\d+)\\}|1\\.\\.n\\+(\\d+)) with deficiencies .* exceeding (?:the )?exceedances .* by n or more$"))) return deficiencies(A,stoi(m[1].matched?m[1]:m[2]));
  return false; }
// ---- entries that are tables T(n,k) read by antidiagonals T(1,d),T(2,d-1),...,T(d,1): every column (and the diagonal) is a sequence with its own claim.
// ---- "fix": the same model with a corrected initial term / range (see METHOD.md).
static int extras(int argc,char**argv){ auto specs=loadSpecs(argv[2]); ofstream out(argv[3],ios::app); set<string> only; for(int i=4;i<argc;i++) only.insert(argv[i]);
  auto columns=[&](const string&id,vector<Claim> cl,auto mk){ if(!only.empty()&&!only.count(id)) return; const Spec&T=specs[id]; int chk=0,mat=0; bool all=true; string cs; for(size_t c=0;c<cl.size();c++){ int k=c+1; Spec s; s.id=id; s.offset=1; bool diag=cl[c].tag=="diagonal"; size_t p=0; for(int d=1;p<T.terms.size();d++) for(int n=1;n<=d&&p<T.terms.size();n++,p++) if(diag?n==d+1-n:d+1-n==k) s.terms.push_back(T.terms[p]); s.claims={cl[c]}; Automaton A; if(!mk(A,diag?-1:k)) { all=false; continue; } ostringstream os; bool ok=report(s,A,"perm_moves",os); all&=ok; string j=os.str(); smatch m; if(regex_search(j,m,regex("\"terms_checked\":(\\d+),\"terms_matched\":(\\d+)"))){ chk+=stoi(m[1]); mat+=stoi(m[2]); } if(regex_search(j,m,regex("\"claims\":\\[\\{\"claim\":0(.*)\\}\\],\"status\""))) cs+=(cs.empty()?"":",")+string("{\"claim\":\"")+(diag?string("diagonal"):"column "+to_string(k))+"\""+m[1].str()+"}"; else { all=false; cerr<<j; } }
    out<<"{\"id\":\""<<id<<"\",\"family\":\"perm_moves\",\"method\":\"table: every column claim proved by its own automaton\",\"terms_checked\":"<<chk<<",\"terms_matched\":"<<mat<<",\"claims\":["<<cs<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; cerr<<id<<" "<<all<<endl; };
  columns("A181196",specs["A181196"].claims,[&](Automaton&A,int k){ Shape S; S.k=k; return linext(A,S,0); });
  { vector<Claim> c; for(int k=1;k<=8;k++){ Claim x; x.N=k==1?5:k==7?14:13; x.c={"1","1","-1","1"}; if(k==8) x.tag="diagonal"; c.push_back(x); } columns("A263693",c,[&](Automaton&A,int k){ return k<0?freeRange(A,3):linePerm(A,k,'R',3,3); }); }
  for(auto&q:vector<pair<string,int>>{{"A179580",5},{"A179581",6},{"A179582",7}}){ if(!only.empty()&&!only.count(q.first)) continue; Spec s=specs[q.first]; string published=s.terms[0]; Automaton A; deficiencies(A,q.second); u64 truth=termsmod(A,q.second+1,primes(1)[0])[q.second]; s.terms.erase(s.terms.begin()); s.offset=1; long N=s.claims[0].N; s.claims[0].N=N+1; ostringstream os; bool ok=report(s,A,"perm_moves",os); string j=os.str(); smatch m; regex_search(j,m,regex("\"claims\":\\[\\{(.*)\\}\\],\"status\"")); string c1=m[1]; regex_search(j,m,regex("\"terms_checked\":(\\d+),\"terms_matched\":(\\d+)"));
    out<<"{\"id\":\""<<q.first<<"\",\"family\":\"perm_moves\",\"terms_checked\":"<<stoi(m[1])+1<<",\"terms_matched\":"<<m[2]<<",\"note\":\"published a(0)="<<published<<" but the definition gives a(0)="<<truth<<" (also by brute force); with the true a(0) the recurrence fails at n="<<N<<" and is proved for all n>="<<N+1<<"\",\"claims\":[{\"claim\":0,\"order\":"<<s.claims[0].c.size()<<",\"from\":"<<N<<",\"status\":\"FALSE\",\"how\":\"wrong published a(0)\",\"fails_at\":"<<N<<"},{"<<c1<<"}],\"status\":\""<<(ok?"PARTIAL":"MODEL_MISMATCH")<<"\"}"<<endl; cerr<<q.first<<" "<<ok<<" true a(0)="<<truth<<endl; }
  if(only.empty()||only.count("A229718")){ const Spec&s=specs["A229718"]; auto f=[](long n)->long{ return n==1?2:n*(n+1)-(n%2?4:2); }; int mat=0; for(size_t i=0;i<s.terms.size();i++) mat+=s.terms[i]==to_string(f(i+1)); // formula proved in METHOD.md; for n>=2 it is killed by (x-1)^3(x+1)
    bool ok=mat==(int)s.terms.size()&&s.claims[0].N>=6&&s.claims[0].c==vector<string>{"2","0","-2","1"}; for(long n=6;n<400;n++) ok&=f(n)==2*f(n-1)-2*f(n-3)+f(n-4);
    out<<"{\"id\":\"A229718\",\"family\":\"perm_moves\",\"method\":\"hand proof (METHOD.md): the arrays correspond to the pairs (first,last) of alternating permutations of 0..n; all pairs occur except 2 (n even) or 4 (n odd), so a(n)=n(n+1)-3+(-1)^n for n>=2, killed by (x-1)^3(x+1)\",\"terms_checked\":"<<s.terms.size()<<",\"terms_matched\":"<<mat<<",\"claims\":[{\"claim\":0,\"order\":4,\"from\":"<<s.claims[0].N<<",\"status\":\""<<(ok?"PROVED":"FALSE")<<"\",\"how\":\"explicit formula\"}],\"status\":\""<<(ok?"PROVED":"PARTIAL")<<"\"}"<<endl; cerr<<"A229718 "<<ok<<endl; }
  if(only.empty()||only.count("A264075")){ const Spec&s=specs["A264075"]; for(int n=1;n<=8;n++){ Shape T; T.k=n+1; Automaton A; gridPerm(A,T,Moves{{0,0},{1,1},{-1,-1},{1,2},{-1,-2}}); u64 p=primes(1)[0]; u64 x=termsmod(A,8,p)[7]; cerr<<"A264075 a("<<n<<") by 7 rows of width "<<n+1<<": "<<(x==strmod(s.terms[n-1],p)?"ok":"WRONG")<<endl; } }
  return 0; }
int main(int argc,char**argv){ if(argc>3&&string(argv[1])=="extras") return extras(argc,argv); return runAll(argc,argv,"perm_moves",model); }
