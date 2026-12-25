// Slice sub22_sums: arrays with a rule on the 2X2 subblocks [[a,b],[c,d]] (a=nw, b=ne, c=sw, d=se).
// usage: sub22_sums SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
#include "../tm.hpp"
typedef vector<int> VI;
static string mulstr(const string&s,int m){ bool neg=!s.empty()&&s[0]=='-'; string r; int c=0; for(int i=(int)s.size()-1;i>=(neg?1:0);i--){ int v=(s[i]-'0')*m+c; r.push_back('0'+v%10); c=v/10; } while(c){ r.push_back('0'+c%10); c/=10; } if(neg) r.push_back('-'); reverse(r.begin(),r.end()); return r; }
// "1/m the number of ...": the automaton counts all arrays; the published terms (and initial values of the claims) are multiplied by m. The claims are homogeneous linear recurrences, so they are equivalent.
static void scaleSpec(const Spec&s,int m){ if(m==1) return; Spec&t=const_cast<Spec&>(s); for(auto&x:t.terms) x=mulstr(x,m); for(auto&c:t.claims) for(auto&v:c.vals) v.second=mulstr(v.second,m); }
static bool isPrime(int x){ if(x<2) return false; for(int i=2;i*i<=x;i++) if(x%i==0) return false; return true; }

// Exact terms a(n0), a(n0+1), ... of an automaton in 128-bit integers (nonnegative weights; throws if a sum could reach 2^126).
static vector<u128> exactTerms(const Automaton&A,int count){ size_t d=A.size(); vector<u128> v(d),w(d),r; for(size_t i=0;i<d;i++) v[i]=(u128)(u64)A.fin[i]; const long double LIM=ldexpl(1.0L,126);
  for(int n=0;n<count;n++){ u128 s=0; long double e=0; for(size_t i=0;i<d;i++) if(A.start[i]){ s+=(u128)(u64)A.start[i]*v[i]; e+=(long double)A.start[i]*(long double)v[i]; } if(e>LIM) throw 1; r.push_back(s); for(size_t i=0;i<d;i++){ u128 q=0; long double f=0; for(auto&x:A.M[i]){ q+=(u128)(u64)x.second*v[x.first]; f+=(long double)x.second*(long double)v[x.first]; } if(f>LIM) throw 1; w[i]=q; } v.swap(w); } return r; }
static string str(u128 x){ if(!x) return "0"; string r; while(x){ r.push_back('0'+(int)(x%10)); x/=10; } reverse(r.begin(),r.end()); return r; }
// A polynomial claim of degree g lists g+1 initial values; those beyond the published terms are compared here with the exact values of the automaton. An equal value is settled and taken off the list, an unequal one stays (the claim is then not reported as proved).
static void settleFar(const Spec&s,const Automaton&A0){ Spec&t=const_cast<Spec&>(s); long last=s.offset+(long)s.terms.size()-1,need=0; for(auto&c:t.claims) for(auto&v:c.vals) if(v.first>last) need=max(need,v.first); if(!need) return; Automaton A=reduced(A0); auto x=exactTerms(A,(int)(need-A.n0+1)); for(auto&c:t.claims){ vector<pair<long,string>> k; for(auto&v:c.vals) if(v.first<=last||str(x[v.first-A.n0])!=v.second) k.push_back(v); c.vals=k; } }
// The same sequence started one step later.
static Automaton advanced(const Automaton&A){ Automaton B=A; B.n0=A.n0+1; B.start.assign(A.size(),0); for(size_t i=0;i<A.size();i++) if(A.start[i]) for(auto&e:A.M[i]) B.start[e.first]+=A.start[i]*e.second; return B; }

// ---- MODEL 1 "stress": |a+d-b-c|=s for every block, no other rule.  Rows of width W, entries 0..q-1.
// With h_j=x_{j+1}-x_j the rule is |h'_j-h_j|=s for consecutive rows, so it does not see a shift of a whole row by a constant.
// State = last row up to shift, mirror image and complement (all three preserve the rule); weight of a shift class = number q-(max-min) of its members with entries in 0..q-1.
// Zero steps = 1 row, and fin = (weighted) number of possible next rows, i.e. n0=1 for (n+1) rows. Rows without a next row are left out, they never occur before the last row.
static bool stress(int q,int W,int s,int rowsMinusN,Automaton&A){
  auto canon=[&](const int*x)->u64{ int lo=x[0],hi=x[0]; for(int j=1;j<W;j++){ lo=min(lo,x[j]); hi=max(hi,x[j]); } u64 a=0,b=0,c=0,d=0; for(int j=0;j<W;j++){ a=a<<4|(x[j]-lo); b=b<<4|(hi-x[j]); c=c<<4|(x[W-1-j]-lo); d=d<<4|(hi-x[W-1-j]); } return min(min(a,b),min(c,d)); };
  auto each=[&](const int*x,auto f){ int y[16]; auto rec=[&](auto&self,int j,int lo,int hi)->bool{ if(j==W) return f((const int*)y,q-(hi-lo)); for(int e=-s;;e=s){ int v=y[j-1]+x[j]-x[j-1]+e; int l=min(lo,v),h=max(hi,v); if(h-l<q){ y[j]=v; if(self(self,j+1,l,h)) return true; } if(e==s||s==0) break; } return false; }; y[0]=0; rec(rec,1,0,0); };
  auto total=[&](const int*x){ i64 t=0; each(x,[&](const int*,int w){ t+=w; return false; }); return t; };
  auto alive=[&](const int*x){ bool r=false; each(x,[&](const int*,int){ r=true; return true; }); return r; };
  auto dec=[&](u64 k,int*x){ for(int j=W-1;j>=0;j--){ x[j]=k&15; k>>=4; } };
  vector<pair<u64,i64>> st; { int x[16]; auto rec=[&](auto&self,int j,int lo,int hi)->void{ if(j==W){ if(lo==0&&alive(x)) st.push_back({canon(x),q-hi}); return; } for(int v=0;v<q;v++){ x[j]=v; self(self,j+1,min(lo,v),max(hi,v)); } }; rec(rec,0,99,0); }
  sort(st.begin(),st.end()); { size_t m=0; for(size_t i=0;i<st.size();i++){ if(m&&st[m-1].first==st[i].first) st[m-1].second+=st[i].second; else st[m++]=st[i]; } st.resize(m); }
  A=build<u64,hash<u64>>(2-rowsMinusN,st,[&](u64 k,auto emit){ int x[16]; dec(k,x); each(x,[&](const int*y,int w){ if(alive(y)) emit(canon(y),w); return false; }); },[&](u64 k)->i64{ int x[16]; dec(k,x); return total(x); },3000000);
  return true; }

// ---- MODEL 1b "square stress": (n+1)X(n+1) arrays with entries 0..q-1 and |D_ij|=s for all blocks, D=a+d-b-c, in the case s>=q.
// D_ij+D_i(j+1) is a difference of two numbers in -(q-1)..q-1, hence |D_ij+D_i(j+1)|<=2(q-1)<2s, so horizontally (and likewise vertically) neighbouring blocks have opposite signs: D_ij=e(-1)^(i+j)s with e=1 or -1.
// Summing up, x_ij=u_i+v_j+e*s*[i odd][j odd] with v_0=0, u_i=x_i0. The complement x->q-1-x exchanges e=1 and e=-1, so count e=1 and double it.
// Let le,he / lo,ho be the least and greatest v_j over even / odd j. An even row has max(0,q-(max(he,ho)-min(le,lo))) possible u_i, an odd row max(0,q-(max(he,ho+s)-min(le,lo+s))).
// State = (le,he,lo,ho guessed at the start, which of the four bounds have been attained, parity of n). Step n -> n+1 adds one row and one column of index n+1. fin=1 if all bounds are attained. Valid from n=1 on (an odd column is needed).
static bool squareStress(int q,int s,Automaton&A){ if(s<q) return false; typedef array<int,6> K; struct KH{ size_t operator()(const K&k)const{ u64 h=0; for(int x:k) h=h*1000003+(u64)(x+100); h^=h>>31; return h; } };
  auto cntU=[&](const K&k,int odd){ int hi=odd?max(k[1],k[3]+s):max(k[1],k[3]),lo=odd?min(k[0],k[2]+s):min(k[0],k[2]); return max(0,q-(hi-lo)); };
  auto flags=[&](const K&k,int odd,int v){ int f=0; if(!odd){ if(v==k[0]) f|=1; if(v==k[1]) f|=2; } else { if(v==k[2]) f|=4; if(v==k[3]) f|=8; } return f; };
  vector<pair<K,i64>> st; int L=2*q+s; for(int le=-L;le<=0;le++)for(int he=0;he<=L;he++)for(int lo=-L;lo<=L;lo++)for(int ho=lo;ho<=L;ho++){ K k={le,he,lo,ho,0,0}; if(!cntU(k,0)||!cntU(k,1)) continue; k[4]=flags(k,0,0); st.push_back({k,2*cntU(k,0)}); }
  A=build<K,KH>(0,st,[&](const K&k,auto emit){ int odd=1-k[5]; i64 w=cntU(k,odd); int a=odd?k[2]:k[0],b=odd?k[3]:k[1]; for(int v=a;v<=b;v++){ K t=k; t[5]=odd; t[4]|=flags(k,odd,v); emit(t,w); } },[](const K&k)->i64{ return k[4]==15; });
  A=advanced(A); return true; }

// ---- MODEL 2 "local": a predicate P(a,b,c,d) on every 2X2 block, and optionally no two horizontally or vertically adjacent equal elements.
// State = last row (3 bits per entry), up to mirror image / complement if P has that symmetry (tested on all q^4 blocks). fin = number of possible next rows, n0=1 for (n+1) rows.
static bool localModel(int q,int W,function<bool(int,int,int,int)> P,bool adj,int rowsMinusN,Automaton&A){
  if(q>8||W>20) return false; static unsigned ok[8][8][8]; bool mir=true,com=true; int Q=q-1;
  for(int a=0;a<q;a++)for(int b=0;b<q;b++)for(int c=0;c<q;c++){ ok[a][b][c]=0; for(int d=0;d<q;d++){ bool p=P(a,b,c,d); if(p&&!(adj&&(b==d||c==d))) ok[a][b][c]|=1u<<d; mir&=p==P(b,a,d,c); com&=p==P(Q-a,Q-b,Q-c,Q-d); } }
  auto canon=[&](const int*x)->u64{ u64 a=0,b=0,c=0,d=0; for(int j=0;j<W;j++){ a=a<<3|x[j]; b=b<<3|(Q-x[j]); c=c<<3|x[W-1-j]; d=d<<3|(Q-x[W-1-j]); } u64 r=a; if(mir) r=min(r,c); if(com) r=min(r,b); if(mir&&com) r=min(r,d); return r; };
  auto each=[&](const int*x,auto f){ int y[24]; auto rec=[&](auto&self,int j)->bool{ if(j==W) return f((const int*)y); unsigned m=ok[x[j-1]][x[j]][y[j-1]]; while(m){ int d=__builtin_ctz(m); m&=m-1; y[j]=d; if(self(self,j+1)) return true; } return false; }; for(int v=0;v<q;v++){ if(adj&&v==x[0]) continue; y[0]=v; if(rec(rec,1)) return; } };
  auto alive=[&](const int*x){ bool r=false; each(x,[&](const int*){ r=true; return true; }); return r; };
  auto dec=[&](u64 k,int*x){ for(int j=W-1;j>=0;j--){ x[j]=k&7; k>>=3; } };
  vector<pair<u64,i64>> st; { int x[24]; auto rec=[&](auto&self,int j)->void{ if(j==W){ if(alive(x)) st.push_back({canon(x),1}); return; } for(int v=0;v<q;v++){ if(adj&&j&&x[j-1]==v) continue; x[j]=v; self(self,j+1); } }; rec(rec,0); }
  sort(st.begin(),st.end()); { size_t m=0; for(size_t i=0;i<st.size();i++){ if(m&&st[m-1].first==st[i].first) st[m-1].second+=st[i].second; else st[m++]=st[i]; } st.resize(m); }
  A=build<u64,hash<u64>>(2-rowsMinusN,st,[&](u64 k,auto emit){ int x[24]; dec(k,x); each(x,[&](const int*y){ if(alive(y)) emit(canon(y),1); return false; }); },[&](u64 k)->i64{ int x[24]; dec(k,x); i64 t=0; each(x,[&](const int*){ t++; return false; }); return t; },3000000);
  return true; }

// ---- MODEL 3 "stat": every 2X2 block has a statistic; neighbouring blocks must satisfy relations.
// fh = statistic compared inside a block row, fv = statistic compared with blocks of the previous block row (usually fh=fv).
// State = (last row, fv of the last block row, for the "equal to some neighbour" rules also the number of equal neighbours found so far, capped).
// Everything a new row can violate or complete involves only the last row (new blocks) and the last block row, so this state is sufficient. Zero steps = 1 row.
struct StatRule{ function<int(int,int,int,int)> fh,fv; function<bool(int)> good=[](int){return true;}; function<bool(int,int)> H,V,DG,AD; // H(left,right) V(up,down) DG(nw,se) AD(ne,sw)
  int cntHV=0,cntDiag=0; function<bool(int)> need; int cap=0;
  bool lower=false; }; // lower: V is "up<=down", AD is absent or "ne<=sw", nothing else looks at the old block row. Then only the lower bounds l_t for the new statistics matter:
  // l_t=max(fv_t, fv_(t+1) if AD, least value that the last row allows for block t). The state keeps l instead of fv, and all states whose bounds cannot be met are one dead state.
static bool statModel(int q,int W,const StatRule&R,int rowsMinusN,Automaton&A,size_t maxStates=1500000){
  int B=W-1; bool counting=R.cntHV||R.cntDiag; const int OFF=31; if(q>8||3*W+6*B+2*B>120) return false;
  auto enc=[&](const int*x,const int*g,const int*c,bool first)->u128{ u128 k=first?1:0; for(int j=0;j<W;j++) k=k<<3|(unsigned)x[j]; for(int j=0;j<B;j++) k=k<<6|(unsigned)(first?0:g[j]+OFF); if(counting) for(int j=0;j<B;j++) k=k<<2|(unsigned)(first?0:c[j]); return k; };
  static int mn[8][8],mx[8][8]; for(int a=0;a<q;a++)for(int b=0;b<q;b++){ mn[a][b]=99; mx[a][b]=-99; for(int c=0;c<q;c++)for(int d=0;d<q;d++){ int z=R.fv(a,b,c,d); mn[a][b]=min(mn[a][b],z); mx[a][b]=max(mx[a][b],z); } }
  const u128 DEAD=(u128)1<<125; auto lowerKey=[&](const int*x,const int*g)->u128{ int l[24]; for(int t=0;t<B;t++){ l[t]=g[t]; if(R.AD&&t+1<B) l[t]=max(l[t],g[t+1]); l[t]=max(l[t],mn[x[t]][x[t+1]]); if(l[t]>mx[x[t]][x[t+1]]) return DEAD; } return enc(x,l,nullptr,false); };
  auto dec=[&](u128 k,int*x,int*g,int*c)->bool{ if(counting) for(int j=B-1;j>=0;j--){ c[j]=(int)(k&3); k>>=2; } for(int j=B-1;j>=0;j--){ g[j]=(int)(k&63)-OFF; k>>=6; } for(int j=W-1;j>=0;j--){ x[j]=(int)(k&7); k>>=3; } return (int)k==1; };
  vector<pair<u128,i64>> st; { int x[24]; auto rec=[&](auto&self,int j)->void{ if(j==W){ st.push_back({enc(x,nullptr,nullptr,true),1}); return; } for(int v=0;v<q;v++){ x[j]=v; self(self,j+1); } }; rec(rec,0); }
  auto next=[&](u128 key,auto emit){ if(key==DEAD) return; int x[24],g[24],c[24]; bool first=dec(key,x,g,c); int y[24],nv[24],nh[24];
    auto rec=[&](auto&self,int j)->void{ if(j==W){ int nc[24]={0}; if(counting){ int oc[24]; for(int t=0;t<B;t++) oc[t]=first?0:c[t]; auto hit=[&](int&u){ if(u<R.cap) u++; };
            for(int t=0;t<B;t++){ if(R.cntHV){ if(t&&nv[t]==nv[t-1]){ hit(nc[t]); hit(nc[t-1]); } if(!first&&nv[t]==g[t]){ hit(nc[t]); hit(oc[t]); } } if(R.cntDiag&&!first){ if(t&&nv[t]==g[t-1]){ hit(nc[t]); hit(oc[t-1]); } if(t+1<B&&nv[t]==g[t+1]){ hit(nc[t]); hit(oc[t+1]); } } }
            if(!first) for(int t=0;t<B;t++) if(!R.need(oc[t])) return; }
          emit(R.lower?lowerKey(y,nv):enc(y,nv,nc,false),1); return; }
      for(int v=0;v<q;v++){ y[j]=v; if(j){ int t=j-1; nv[t]=R.fv(x[j-1],x[j],y[j-1],v); nh[t]=R.fh(x[j-1],x[j],y[j-1],v); if(!R.good(nv[t])) continue; if(t&&R.H&&!R.H(nh[t-1],nh[t])) continue; if(!first){ if(R.V&&!R.V(g[t],nv[t])) continue; if(R.DG&&t&&!R.DG(g[t-1],nv[t])) continue; if(R.AD&&!R.lower&&t+1<B&&!R.AD(g[t+1],nv[t])) continue; } } self(self,j+1); } }; rec(rec,0); };
  A=build<u128,U128Hash>(1-rowsMinusN,st,next,[&](u128 key)->i64{ if(key==DEAD) return 1; int x[24],g[24],c[24]; bool first=dec(key,x,g,c); if(counting&&!first) for(int t=0;t<B;t++) if(!R.need(c[t])) return 0; return 1; },maxStates);
  return true; }

// ---- MODEL 4 "symmetric zero-sum": (n+1)X(n+1) symmetric matrices with entries -q..q, every 2X2 block has sum 0 and its number of distinct values lies in a given set.
// Blocks (i,i),(i,i+1),... show that the matrix is determined by its diagonal d: x_ij=(-1)^(i+j)(d_i+d_j)/2, which is an integer matrix iff all d_i have the same parity, and |x_ij|<=q follows from |d_i|<=q.
// Up to a common sign the block (i,j) has the values d_i+d_j, -(d_(i+1)+d_j), -(d_i+d_(j+1)), d_(i+1)+d_(j+1) (all halved): it depends only on the two "edges" (d_i,d_(i+1)), (d_j,d_(j+1)).
// So a(n) = number of words d_0..d_n such that any two edges used (also an edge with itself) are compatible. State = (d_n, set of edges compatible with all edges used so far, restricted to those that can still be reached from d_n).
static bool symmModel(int q,unsigned allowed,Automaton&A){
  typedef vector<u64> K; vector<int> val; for(int v=-q;v<=q;v++) val.push_back(v); int m=val.size(); vector<int> eid(m*m,-1); vector<pair<int,int>> E; for(int i=0;i<m;i++)for(int j=0;j<m;j++) if((val[i]-val[j])%2==0){ eid[i*m+j]=E.size(); E.push_back({i,j}); }
  int ne=E.size(),wds=(ne+63)/64; auto comp=[&](int e,int f){ int p=val[E[e].first],r=val[E[e].second],s=val[E[f].first],t=val[E[f].second]; set<int> S={p+s,-(r+s),-(p+t),r+t}; return (allowed>>S.size()&1)!=0; };
  vector<K> C(ne,K(wds,0)); K self(wds,0); for(int e=0;e<ne;e++) if(comp(e,e)) self[e/64]|=1ull<<(e%64); for(int e=0;e<ne;e++) for(int f=0;f<ne;f++) if(comp(e,f)) C[e][f/64]|=1ull<<(f%64);
  auto norm=[&](int cur,const K&al)->K{ K r(wds+1,0); vector<char> seen(m,0); vector<int> st={cur}; seen[cur]=1; while(!st.empty()){ int i=st.back(); st.pop_back(); for(int j=0;j<m;j++){ int e=eid[i*m+j]; if(e<0||!(al[e/64]>>(e%64)&1)) continue; r[e/64]|=1ull<<(e%64); if(!seen[j]){ seen[j]=1; st.push_back(j); } } } r[wds]=cur; return r; };
  vector<pair<K,i64>> st; for(int i=0;i<m;i++) st.push_back({norm(i,self),1});
  A=build<K,VecHash>(0,st,[&](const K&k,auto emit){ int cur=k[wds]; for(int j=0;j<m;j++){ int e=eid[cur*m+j]; if(e<0||!(k[e/64]>>(e%64)&1)) continue; K al(wds); for(int w=0;w<wds;w++) al[w]=k[w]&C[e][w]; emit(norm(j,al),1); } },[](const K&)->i64{return 1;},1000000);
  return true; }

// ---- MODEL 5 "images": number of different nXk arrays f(block) that come from some (n+1)X(k+1) binary array with rows and columns in lexicographically nondecreasing order.
// Nondeterministic automaton: (last row of the binary array, which neighbouring columns are still equal); it reads the output row by row. Subset construction: state = set of all its states that are possible after the output rows read so far.
// Different outputs = different paths in the deterministic automaton, and every nonempty set accepts, so the number of paths of length n is a(n).
static bool imageModel(int W,function<int(int,int,int,int)> f,Automaton&A){
  int k=W-1; auto lexok=[&](unsigned r,unsigned tie,unsigned&tie2){ tie2=tie; for(int j=0;j<k;j++) if(tie>>j&1){ int a=r>>j&1,b=r>>(j+1)&1; if(a>b) return false; if(a<b) tie2&=~(1u<<j); } return true; }; // bit j = column j
  auto le=[&](unsigned r,unsigned s){ for(int j=0;j<W;j++){ int a=r>>j&1,b=s>>j&1; if(a!=b) return a<b; } return true; };
  VI s0; for(unsigned r=0;r<(1u<<W);r++){ unsigned t; if(lexok(r,(1u<<k)-1,t)) s0.push_back(r<<k|t); } sort(s0.begin(),s0.end());
  A=build<VI,VecHash>(0,{{s0,1}},[&](const VI&S,auto emit){ map<VI,set<int>> out; for(int z:S){ unsigned r=(unsigned)z>>k,t=z&((1u<<k)-1); for(unsigned u=0;u<(1u<<W);u++){ unsigned t2; if(!le(r,u)||!lexok(u,t,t2)) continue; VI o(k); for(int j=0;j<k;j++) o[j]=f(r>>j&1,r>>(j+1)&1,u>>j&1,u>>(j+1)&1); out[o].insert(u<<k|t2); } } for(auto&p:out) emit(VI(p.second.begin(),p.second.end()),1); },[](const VI&)->i64{return 1;},300000);
  return true; }

static VI ints(const string&t){ VI r; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i) r.push_back(stoi(i->str())); return r; }
static bool model(const Spec&s,const string&name0,Automaton&A){
  string name=regex_replace(name0,regex("\\s*X\\s*"),"X"); smatch m; auto is=[&](const string&t,const string&rx){ return regex_match(t,m,regex(rx)); };
  { smatch g; // symmetric matrices with zero-sum blocks
    if(regex_match(name,g,regex("Number of \\(n\\+1\\)X\\(n\\+1\\) -(\\d+)\\.\\.(\\d+) symmetric matrices with every 2X2 subblock having sum zero(?: and ([a-z, ]+) distinct values)?\\."))){ if(g[1]!=g[2]) return false; unsigned al=0; string t=g[3]; if(t.empty()) al=30; else { if(t.find("one")!=string::npos) al|=2; if(t.find("two")!=string::npos) al|=4; if(t.find("three")!=string::npos) al|=8; if(t.find("four")!=string::npos) al|=16; } return symmModel(stoi(g[1]),al,A); }
    if(regex_match(name,g,regex("Number of nX(\\d+) 0,1 arrays indicating 2X2 subblocks of some larger \\(n\\+1\\)X(\\d+) binary array having a sum of (zero|one|two|one or less|two or less|three or less), with rows and columns of the latter in lexicographically nondecreasing order\\."))){ int k=stoi(g[1]),W=stoi(g[2]); if(W!=k+1) return false; string t=g[3]; int v=t.substr(0,3)=="zer"?0:t.substr(0,3)=="one"?1:t.substr(0,3)=="two"?2:3; bool less=t.find("less")!=string::npos; imageModel(W,[=](int a,int b,int c,int d){ int S=a+b+c+d; return less?S<=v:S==v; },A); settleFar(s,A); return true; }
    if(regex_match(name,g,regex("Number of nX(\\d+) -2\\.\\.2 arrays of 2X2 subblock diagonal sums minus antidiagonal sums for some \\(n\\+1\\)X(\\d+) binary array with rows and columns of the latter in lexicographically nondecreasing order\\."))){ int k=stoi(g[1]),W=stoi(g[2]); if(W!=k+1) return false; return imageModel(W,[=](int a,int b,int c,int d){ return a+d-b-c; },A); } }
  if(is(name,"Number of \\(n\\+1\\)X\\(n\\+1\\) 0\\.\\.(\\d+) arrays with every 2X2 subblock having its diagonal sum differing from its antidiagonal sum by (\\d+) \\(constant-stress 1X1 tilings\\)\\.")) return squareStress(stoi(m[1])+1,stoi(m[2]),A);
  smatch g; if(!regex_match(name,g,regex("(Number|Half the number|1/(\\d+) the number) of (?:\\(n\\+(\\d+)\\)X(?:\\((\\d+)\\+(\\d+)\\)|(\\d+))|\\((\\d+)\\+(\\d+)\\)X\\(n\\+(\\d+)\\)) (?:0\\.\\.(\\d+)|(binary)) arrays with (.*?)\\.?"))) return false;
  int mul=g[1]=="Number"?1:g[1]=="Half the number"?2:stoi(g[2]); bool tr=g[7].matched; int rn=stoi(tr?g[9]:g[3]); int W=tr?stoi(g[7])+stoi(g[8]):g[6].matched?stoi(g[6]):stoi(g[4])+stoi(g[5]); int q=g[11].matched?2:stoi(g[10])+1; string r=g[12]; scaleSpec(s,mul);
  // --- constant stress
  if(is(r,"every 2X2 subblock having its diagonal sum differing from its antidiagonal sum by (\\d+) \\(constant-stress 1X1 tilings\\)")) return stress(q,W,stoi(m[1]),rn,A);
  // --- local predicates
  function<bool(int,int,int,int)> P; bool adj=false;
  if(is(r,"every 2X2 subblock having its diagonal sum differing from its antidiagonal sum by (\\d+), with no adjacent elements equal \\(constant-stress tilted 1X1 tilings\\)")){ int S=stoi(m[1]); adj=true; P=[=](int a,int b,int c,int d){ return abs(a+d-b-c)==S; }; }
  else if(is(r,"every 2X2 subblock diagonal sum differing from its antidiagonal sum by more than (\\d+)")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ return abs(a+d-b-c)>S; }; }
  else if(is(r,"no 2X2 subblock having the sum of its diagonal elements (greater|less) than the (maximum|minimum|absolute difference) of its antidiagonal elements")){ bool gr=m[1]=="greater"; int w=m[2]=="maximum"?0:m[2]=="minimum"?1:2; P=[=](int a,int b,int c,int d){ int z=w==0?max(b,c):w==1?min(b,c):abs(b-c); return gr?!(a+d>z):!(a+d<z); }; }
  else if(is(r,"every 2X2 subblock summing to (\\d+) and no 2X2 subblock having exactly two nonzero entries")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ return a+b+c+d==S&&(a>0)+(b>0)+(c>0)+(d>0)!=2; }; }
  else if(is(r,"every 2X2 subblock having the sum of the (absolute values|squares) of (all six edge and diagonal|the edge) differences equal to (\\d+)(,? and no (?:two )?adjacent (?:values|elements) equal)?")){ bool sq=m[1]=="squares",six=m[2]!="the edge"; int S=stoi(m[3]); adj=m[4].matched; P=[=](int a,int b,int c,int d){ auto t=[&](int u,int v){ return sq?(u-v)*(u-v):abs(u-v); }; int z=t(a,b)+t(c,d)+t(a,c)+t(b,d); if(six) z+=t(a,d)+t(b,c); return z==S; }; }
  else if(is(r,"every 2X2 subblock summing to a prime")) P=[](int a,int b,int c,int d){ return isPrime(a+b+c+d); };
  else if(is(r,"every 2X2 subblock summing to a nonzero multiple of (\\d+)")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ int z=a+b+c+d; return z>0&&z%S==0; }; }
  else if(is(r,"every 2X2 subblock summing to ([0-9, or]+)")){ set<int> S; for(int v:ints(m[1])) S.insert(v); P=[=](int a,int b,int c,int d){ return S.count(a+b+c+d)>0; }; }
  else if(is(r,"every 2X2 subblock sum greater than (\\d+)")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ return a+b+c+d>S; }; }
  else if(is(r,"no 2X2 subblock summing to less than (\\d+)")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ return a+b+c+d>=S; }; }
  else if(is(r,"no 2X2 subblock having sum (\\d+)")){ int S=stoi(m[1]); P=[=](int a,int b,int c,int d){ return a+b+c+d!=S; }; }
  else if(is(r,"each element of every 2X2 subblock being the sum mod (\\d+) of two others")){ int M=stoi(m[1]); P=[=](int a,int b,int c,int d){ int e[4]={a,b,c,d}; for(int i=0;i<4;i++){ bool ok=false; for(int j=0;j<4;j++)for(int l=j+1;l<4;l++) if(j!=i&&l!=i&&(e[j]+e[l])%M==e[i]) ok=true; if(!ok) return false; } return true; }; }
  if(P){ if(tr){ auto P0=P; P=[=](int a,int b,int c,int d){ return P0(a,c,b,d); }; } return localModel(q,W,P,adj,rn,A); }
  // --- relations between neighbouring blocks. For the shape kX(n+1) the array is transposed: blocks [[a,b],[c,d]] become [[a,c],[b,d]], horizontal and vertical neighbours change places, "ne to sw" is read from the sw end.
  StatRule R; auto LE=[](int u,int v){ return u<=v; }; auto GE=[](int u,int v){ return u>=v; }; auto NE=[](int u,int v){ return u!=v; }; auto sum=[](int a,int b,int c,int d){ return a+b+c+d; }; auto dif=[](int a,int b,int c,int d){ return a+d-b-c; };
  if(is(r,"every 2X2 subblock diagonal minus antidiagonal sum nondecreasing horizontally(?: and vertically|(, vertically and ne-to-sw antidiagonally))")){ R.fh=R.fv=dif; R.H=LE; R.V=LE; R.lower=true; if(m[1].matched){ if(tr) R.AD=GE, R.lower=false; else R.AD=LE; } }
  else if(is(r,"every 2X2 subblock sum nondecreasing horizontally, vertically and antidiagonally ne-to-sw")){ R.fh=R.fv=sum; R.H=LE; R.V=LE; R.lower=!tr; if(tr) R.AD=GE; else R.AD=LE; }
  else if(is(r,"every 2X2 subblock ne-sw antidiagonal difference (nondecreasing|unequal to its neighbors) horizontally and nw\\+se diagonal sum (nondecreasing|unequal to its neighbors) vertically")){ if(m[1]!=m[2]) return false; if(!tr){ R.fh=[](int,int b,int c,int){ return b-c; }; R.fv=[](int a,int,int,int d){ return a+d; }; } else { R.fh=[](int a,int,int,int d){ return a+d; }; R.fv=[](int,int b,int c,int){ return c-b; }; } if(m[1]=="nondecreasing"){ R.H=LE; R.V=LE; R.lower=true; } else { R.H=NE; R.V=NE; } }
  else if(is(r,"every 2X2 subblock summing to a prime and those sums nondecreasing in every row and column")){ R.fh=R.fv=sum; R.good=isPrime; R.H=LE; R.V=LE; }
  else if(is(r,"2X2 subblock sum of squares lexicographically nondecreasing rowwise and nonincreasing columnwise")){ if(W!=2||tr||q>3+1) return false; R.fh=R.fv=[](int a,int b,int c,int d){ return a*a+b*b+c*c+d*d-5; }; R.V=LE; }
  else if(is(r,"no 2X2 subblock (sum|diagonal sum less antidiagonal sum) equal to any (horizontal or vertical|diagonal or antidiagonal) neighbor 2X2 subblock (?:sum|diagonal sum less antidiagonal sum)")){ if(m[1]=="sum") R.fh=R.fv=sum; else R.fh=R.fv=dif; if(m[2]=="horizontal or vertical"){ R.H=NE; R.V=NE; } else { R.DG=NE; R.AD=NE; } }
  else if(is(r,"every 2X2 subblock (sum|diagonal sum less antidiagonal sum) equal to some (horizontal or vertical|diagonal or antidiagonal) neighbor 2X2 subblock (?:sum|diagonal sum less antidiagonal sum)")){ if(m[1]=="sum") R.fh=R.fv=sum; else R.fh=R.fv=dif; if(m[2]=="horizontal or vertical") R.cntHV=1; else R.cntDiag=1; R.cap=1; R.need=[](int c){ return c>=1; }; }
  else if(is(r,"every 2X2 subblock sum equal to exactly one or two horizontal and vertical neighbor 2X2 subblock sums")){ R.fh=R.fv=sum; R.cntHV=1; R.cap=3; R.need=[](int c){ return c==1||c==2; }; }
  else if(is(r,"no 2X2 subblock sum differing from a horizontal or vertical neighbor subblock sum by more than one")){ R.fh=R.fv=sum; auto N=[](int u,int v){ return abs(u-v)<=1; }; R.H=N; R.V=N; }
  else if(is(r,"every 2X2 subblock sum differing from its neighbors horizontally, vertically, diagonally and antidiagonally")){ R.fh=R.fv=sum; R.H=R.V=R.DG=R.AD=NE; }
  else return false;
  return statModel(q,W,R,rn,A);
}
int main(int argc,char**argv){ return runAll(argc,argv,"sub22_sums",model); }
