// Independent symbolic search ("for all n at once").  Engine: convex polyhedra in the space of the quantities themselves, kept by their generators
// (points, rays) and by their constraints; conversions by the Parma Polyhedra Library (exact integers).  Rules: rules.h.
// Coordinates are absolute class numbers: 0: x (last class done); lines: their class c; balls in U: the class s where they started; balls in V: the class l where they land.
#include "rules.h"
#include <ppl.hh>
#include <bits/stdc++.h>
namespace PPL=Parma_Polyhedra_Library; using PPL::C_Polyhedron; using PPL::Variable; using PPL::Linear_Expression;
using namespace std; typedef long long ll; typedef __int128 LL;
struct Gen{ vector<ll> v; ll d; int kind; };      // kind 0 point v/d, 1 ray, 2 line
struct Con{ vector<ll> a; ll b; bool eq; };       // a.q + b >= 0 or == 0
static ll toll(const PPL::Coefficient&c){ if(!c.fits_slong_p()) die("overflow"); ll r=c.get_si(); if(r>(1LL<<45)||r<-(1LL<<45)) die("overflow2"); return r; }
static vector<Gen> gensOf(const C_Polyhedron&P){ vector<Gen> R; int n=P.space_dimension(); if(P.is_empty()) return R; const auto&gs=P.minimized_generators();
  for(auto it=gs.begin();it!=gs.end();++it){ Gen g; g.v.resize(n); for(int i=0;i<n;i++) g.v[i]= i<(int)it->space_dimension()?toll(it->coefficient(Variable(i))):0; 
    if(it->is_point()){ g.kind=0; g.d=toll(it->divisor()); } else { g.kind=it->is_ray()?1:2; g.d=0; } R.push_back(g); } return R; }
static vector<Con> consOf(const C_Polyhedron&P){ vector<Con> R; int n=P.space_dimension(); const auto&cs=P.minimized_constraints();
  for(auto it=cs.begin();it!=cs.end();++it){ Con c; c.a.resize(n); for(int i=0;i<n;i++) c.a[i]= i<(int)it->space_dimension()?toll(it->coefficient(Variable(i))):0; c.b=toll(it->inhomogeneous_term()); c.eq=it->is_equality(); R.push_back(c);} return R; }
static C_Polyhedron fromGens(const vector<Gen>&G,int n){ PPL::Generator_System gs; for(auto&g:G){ Linear_Expression e; e.set_space_dimension(n); for(int i=0;i<n;i++) if(g.v[i]) e+=PPL::Coefficient((long)g.v[i])*Variable(i);
    if(g.kind==0) gs.insert(PPL::point(e,PPL::Coefficient((long)g.d))); else { bool z=true; for(ll a:g.v) if(a) z=false; if(z) continue; if(g.kind==1) gs.insert(PPL::ray(e)); else gs.insert(PPL::line(e)); } }
  C_Polyhedron P(n,PPL::EMPTY); P.add_generators(gs); return P; }
static bool inside(const vector<Con>&C,const vector<Gen>&G){ // every INTEGER point of the set of G satisfies every constraint: an integer form f that is > -1 on the whole set is >= 0 at its integer points
  for(auto&c:C) for(auto&g:G){ LL s=(LL)c.b*g.d; for(size_t i=0;i<c.a.size();i++) s+=(LL)c.a[i]*g.v[i]; if(c.eq||g.kind==2){ if(s!=0) return false; } else if(g.kind==0? s<=-(LL)g.d : s<0) return false; } return true; }
static bool insideReal(const vector<Con>&C,const vector<Gen>&G){ for(auto&c:C) for(auto&g:G){ LL s=(LL)c.b*g.d; for(size_t i=0;i<c.a.size();i++) s+=(LL)c.a[i]*g.v[i]; if(c.eq||g.kind==2){ if(s!=0) return false; } else if(s<0) return false; } return true; }
// cut off non-integer corners: a.q+b>=0 with g=gcd(a) becomes (a/g).q+floor(b/g)>=0. returns false if there is no integer point for a simple reason
static bool tighten(C_Polyhedron&P){ for(int round=0;round<4;round++){ bool ch=false; vector<Con> C=consOf(P); for(auto&c:C){ ll g=0; for(ll a:c.a) g=std::__gcd(g,a<0?-a:a); if(g<=1) continue; ll r=((c.b%g)+g)%g; if(r==0) continue; if(c.eq) return false; ll f=(c.b-r)/g; Linear_Expression e(PPL::Coefficient((long)f)); for(size_t i=0;i<c.a.size();i++) if(c.a[i]) e+=PPL::Coefficient((long)(c.a[i]/g))*Variable(i); P.add_constraint(e>=0); ch=true; } if(!ch) return true; if(P.is_empty()) return false; } return true; }
struct PD{ C_Polyhedron P; mutable vector<Gen> G; mutable bool have=false;
  explicit PD(const C_Polyhedron&p):P(p){}
  const vector<Gen>& gens()const{ if(!have){ G=gensOf(P); have=true; } return G; }
  bool add(const LC&c){ // range of the linear form over the polyhedron, read off from the generators: exact answer to "empty after adding?"
    const auto&g=gens(); bool neg=false,pos=false,zero=false,anyP=false; bool allZero=true; bool minusInf=false,plusInf=false;
    for(auto&x:g){ LL s=(LL)c.k*x.d; for(auto&t:c.t) s+=(LL)t.second*x.v[t.first]; if(s!=0) allZero=false;
      if(x.kind==0){ anyP=true; if(s<0) neg=true; else if(s>0) pos=true; else zero=true; } else if(x.kind==1){ if(s<0) minusInf=true; if(s>0) plusInf=true; } else if(s!=0) minusInf=plusInf=true; }
    if(!anyP) return false; bool canPos=pos||zero||plusInf, canNeg=neg||zero||minusInf;
    if(c.eq){ if(!canPos||!canNeg) return false; if(allZero) return true; }
    else { if(!canPos) return false; if(!neg&&!minusInf) return true; }
    Linear_Expression e(PPL::Coefficient((long)c.k)); for(auto&t:c.t) e+=PPL::Coefficient((long)t.second)*Variable(t.first);
    if(c.eq) P.add_constraint(e==0); else P.add_constraint(e>=0); have=false; return true; }
};
// ---- canonical labels under the 8 symmetries
struct Img{ vector<int> src; };
static void canon(const Lab&L,const vector<int>&src,string&key,Lab&LC_,vector<vector<int>>&imgs){
  int nl=L.ln.size(),nu=L.U.size(),nv=L.V.size(); key.clear(); imgs.clear(); vector<vector<int>> sel; vector<string> tie;
  for(int g=0;g<8;g++){ Lab N; N.ed=L.ed; N.X=L.X; N.deep=L.deep; for(int k=0;k<4;k++) if(L.wild>>k&1) N.wild|=1<<gKind[g][k]; auto st=[&](int k,int s){ if((s==F||s==S)&&gSide[g][k][0]==1) return s==F?(int)S:(int)F; return s; };
    for(int k=0;k<4;k++) N.edge[gKind[g][k]]=st(k,L.edge[k]);
    vector<array<int,3>> a,b,c; for(int i=0;i<nl;i++) a.push_back({gKind[g][L.ln[i].first],st(L.ln[i].first,L.ln[i].second),1+i}); for(int j=0;j<nu;j++) b.push_back({gType[g][L.U[j].first],L.U[j].second,1+nl+j}); for(int k=0;k<nv;k++) c.push_back({gCorner[g][L.V[k].first],L.V[k].second,1+nl+nu+k});
    sort(a.begin(),a.end()); sort(b.begin(),b.end()); sort(c.begin(),c.end());
    string s; s+=char('0'+L.ed); s+=char('0'+L.X); s+=char('0'+L.deep); for(int k=0;k<4;k++) s+="EFSBZ"[N.edge[k]]; s+='|'; if(N.wild){ s+='w'; s+=char('a'+N.wild); s+='|'; } for(auto&z:a){ s+=char('0'+z[0]); s+="EFSBZ"[z[1]]; } s+='|'; for(auto&z:b){ s+=char('0'+z[0]); s+=char('0'+z[1]); } s+='|'; for(auto&z:c){ s+=char('0'+z[0]); s+=char('0'+z[1]); }
    if(!key.empty()&&s>key) continue; if(key.empty()||s<key){ key=s; imgs.clear(); for(auto&z:a) N.ln.push_back({z[0],z[1]}); for(auto&z:b) N.U.push_back({z[0],z[1]}); for(auto&z:c) N.V.push_back({z[0],z[1]}); LC_=N; }
    // all permutations of equal labels
    vector<array<int,3>> all; all.push_back({-1,-1,0}); for(auto&z:a) all.push_back(z); int e1=all.size(); for(auto&z:b) all.push_back(z); int e2=all.size(); for(auto&z:c) all.push_back(z);
    function<void(size_t)> rec=[&](size_t i){ if(i==all.size()){ vector<int> r; for(auto&z:all) r.push_back(src[z[2]]); imgs.push_back(r); return; }
      size_t end=i<(size_t)e1?e1:i<(size_t)e2?e2:all.size(); if(i==0) end=1; for(size_t j=i;j<end&&all[j][0]==all[i][0]&&all[j][1]==all[i][1];j++){ swap(all[i],all[j]); rec(i+1); swap(all[i],all[j]); } };
    rec(0); }
  sort(imgs.begin(),imgs.end()); imgs.erase(unique(imgs.begin(),imgs.end()),imgs.end());
}
static vector<Gen> image(const vector<Gen>&G,const vector<int>&src){ vector<Gen> R; R.reserve(G.size()); for(auto&g:G){ Gen h; h.d=g.d; h.kind=g.kind; h.v.resize(src.size()); for(size_t i=0;i<src.size();i++){ int s=src[i]; h.v[i]= s>=3000?2*g.v[0]-g.v[s-3000]: s==2000?2*g.v[0]: s>=1000? g.v[0]+g.v[s-1000]: g.v[s]; }
    if(h.kind){ bool z=true; for(ll a:h.v) if(a) z=false; if(z) continue; } R.push_back(h); } return R; }
struct Node{ Lab L; int key; int par; int dim; vector<Con> C; vector<Gen> G; };
struct Search{
  Mode md; vector<Node> st; unordered_map<string,int> kid; vector<string> kname; vector<vector<int>> byKey; int DEEP=3; bool stopDeep=false;
  set<pair<int,int>> dummy; priority_queue<pair<int,int>> pq; // (dim, -index)
  int BM=1000,WT=1000000,BMR=1000,SH=0,LS=0,AN=1000; long nWid2=0,nPar=0; long nOut=0,nCov=0,nEnd=0,nSkip=0,nWid=0,nK=0,cShallow=0,cDeep=0,cFrac=0,nExp=0; int cur=-1; double tmax=600; long smax=1000000; 
  vector<pair<string,vector<ll>>> Kpts; // excluded beginnings: canonical key and point
  map<string,pair<Lab,vector<ll>>> Kst;
  map<string,long> closeKeys; bool quiet=false;
  void close(const Lab&L,const C_Polyhedron&P0,int par,const string&key){
    { // quick test on the labels: at the end every line F, S needs a queen of the middle cross (at most |U|/2 of them), and so does every line E beyond the 4-ed empty ones
      int fs=0,em=0; for(auto&p:L.ln){ if(p.second==F||p.second==S) fs++; else if(p.second==E) em++; } int pr=L.U.size()/2; if(fs>pr||fs+em>pr+4-L.ed) return; }
    PD d(P0); if(coinPossible(L)) d.P.add_generator(PPL::ray(Variable(0))); if(!d.add(LC{{{0,1}},-2,false})) return; // n>=6
    auto rep=[&](int deep,const PD&e,const vector<pair<int,int>>&,int odd){ if(!e.P.contains_integer_point()){ cFrac++; return; } if(deep){ cDeep++; if(cDeep<=5&&!quiet){ printf("DEEP closing (%s) of %s, parent %d\n",odd?"odd n":"even n",key.c_str(),par); trace(par); fflush(stdout);} } else { cShallow++; closeKeys[key+(odd?" odd":" even")]++; } };
    closeEven(L,md,d,[&](int dp,const PD&e,const vector<pair<int,int>>&q){ rep(dp,e,q,0); });
    closeOdd(L,md,d,DEEP,[&](int dp,const PD&e,const vector<pair<int,int>>&q){ rep(dp,e,q,1); });
  }
  void trace(int i,int mx=1000){ while(i>=0&&mx-->0){ printf("   #%d %s :",i,kname[st[i].key].c_str()); for(auto&g:st[i].G){ printf(" %c(",g.kind==0?'p':g.kind==1?'r':'l'); for(ll a:g.v) printf("%lld ",a); printf(")/%lld",g.d);} printf("\n"); i=st[i].par; } }
  // is w inside v + cone(dir)?  exact, with the constraints of v
  static bool insideShift(const vector<Con>&C,const vector<Gen>&W,const vector<ll>&dir){
    for(auto&g:W){ // exists t>=0 (for lines: any sign needs both directions; refuse lines) with g - t*dir satisfying all constraints (homogeneous for rays)
      if(g.kind==2) return false; LL ln=0,ld=1, un=0,ud=0; // t>=ln/ld, t<=un/ud (ud=0: none)
      ll D=g.kind==0?g.d:1; for(auto&c:C){ LL s=g.kind==0?(LL)c.b*g.d:0,k=0; for(size_t i=0;i<dir.size();i++){ s+=(LL)c.a[i]*g.v[i]; k+=(LL)c.a[i]*dir[i]; } k*=D; // s - t*k >= 0
        auto up=[&](LL a,LL b){ if(ud==0||a*ud<un*b){ un=a; ud=b; } }; auto lo=[&](LL a,LL b){ if(a*ld>ln*b){ ln=a; ld=b; } };
        if(k==0){ if(c.eq? s!=0 : s<0) return false; } else { if(k>0){ up(s,k); if(c.eq) lo(s,k); } else { lo(-s,-k); if(c.eq) up(-s,-k); } } }
      if(ud!=0&&ln*ud>un*ld) return false; }
    return true; }
  bool widen(const Lab&L,int key,vector<Gen>&G,int par){ int seen=0,nl=L.ln.size(),nu=L.U.size(),nv=L.V.size(),n=1+nl+nu+nv;
    for(int a=par;a>=0&&seen<AN;a=st[a].par) if(st[a].key==key){ seen++; 
        int free=0; vector<int> idx; for(int j=0;j<nu;j++) if(L.U[j].first<4) idx.push_back(1+nl+j); for(int k=0;k<nv;k++) idx.push_back(1+nl+nu+k); for(int i=0;i<nl;i++) idx.push_back(1+i);
        int base=nu+nv; (void)base; int tot=idx.size(); int nb=tot-nl;
        // lines: shift exactly those whose class can lie outside its range in the ancestor
        int lm=0; for(int i=0;i<nl;i++){ auto rng=[&](const vector<Gen>&Q,bool&up,double&hi,double&lo){ up=false; hi=-1e18; lo=1e18; for(auto&g:Q){ if(g.kind==0){ double v=(double)g.v[1+i]/g.d; hi=max(hi,v); lo=min(lo,v); } else if(g.v[1+i]!=0) up=true; } };
          bool u1,u2; double h1,h2,l1,l2; rng(st[a].G,u1,h1,l1); rng(G,u2,h2,l2); if((u2&&!u1)||(!u1&&h2>h1+1e-9)) lm|=1<<i; }
        if(lm&&!LS) continue;   // a line at a new class: no widening (variant LS=0)
        for(int mk=(1<<nb)-1;mk>=0;mk--){ vector<ll> dir(n,0); dir[0]=1; for(int i=0;i<nb;i++) if(mk>>i&1) dir[idx[i]]=1; for(int i=0;i<nl;i++) if(lm>>i&1) dir[1+i]=1;
          if(!insideShift(st[a].C,G,dir)) continue;
          vector<Gen> H=st[a].G; Gen r; r.v=dir; r.d=0; r.kind=1; H.push_back(r); PD W(fromGens(H,n)); bool ok=true; for(int k=0;k<nv;k++) ok=ok&&W.add(LC{{{1+nl+nu+k,1},{0,-1}},-1,false}); if(!ok) die("widen");
          G=W.gens(); nWid++; return true; } }
    // general widening (Bagnara-Hill-Ricci-Zaffanella) with the nearest ancestor of the same kind, once there are WT of them; the result contains both
    if(seen>=WT){ for(int a=par;a>=0;a=st[a].par) if(st[a].key==key){ C_Polyhedron V(fromGens(st[a].G,n)),W(V); W.poly_hull_assign(fromGens(G,n)); W.BHRZ03_widening_assign(V); PD Q(W); bool ok=true;
          for(int k=0;k<nv;k++) ok=ok&&Q.add(LC{{{1+nl+nu+k,1},{0,-1}},-1,false}); for(int j=0;j<nu;j++){ ok=ok&&Q.add(LC{{{1+nl+j,-1},{0,1}},0,false}); if(L.U[j].first>=4) ok=ok&&Q.add(LC{{{1+nl+j,1}},0,true}); else ok=ok&&Q.add(LC{{{1+nl+j,1}},-1,false}); } for(int i=0;i<nl;i++){ ok=ok&&Q.add(LC{{{1+i,-1},{0,1}},0,false}); ok=ok&&Q.add(LC{{{1+i,1}},-1,false}); }
          if(!ok) die("widen2"); if(!insideReal(consOf(Q.P),G)) die("widen3"); G=Q.gens(); nWid2++; return true; } }
    return false; }
  void take(const Lab&L0,const vector<int>&src,const vector<Gen>&base,int par){
    nOut++; string key; Lab L; vector<vector<int>> im;
    { int c[4]={0,0,0,0}; bool any=L0.wild!=0; bool reg=L0.ed==4; for(int s:L0.edge) if(s!=B) reg=false; int BM=reg?BMR:this->BM; for(auto&p:L0.ln) if(p.second==B&&++c[p.first]>BM) any=true;
      if(any){ Lab M=L0; vector<int> s2; for(int k=0;k<4;k++) if(c[k]>BM) M.wild|=1<<k; M.ln.clear(); s2.push_back(src[0]); size_t i=1; for(auto&p:L0.ln){ if(!(p.second==B&&(M.wild>>p.first&1))){ M.ln.push_back(p); s2.push_back(src[i]); } i++; } for(;i<src.size();i++) s2.push_back(src[i]); canon(M,s2,key,L,im); }
      else canon(L0,src,key,L,im); }
     auto it=kid.find(key); 
    vector<Gen> G0;
    for(size_t a=0;a<im.size();a++){ vector<Gen> G=image(base,im[a]); if(a==0) G0=G; if(it!=kid.end()) for(int j:byKey[it->second]) if(inside(st[j].C,G)){ nCov++; return; }
      if(!Kpts.empty()) for(auto&kp:Kpts) if(kp.first==key){ bool all=true; for(auto&g:G){ if(g.kind){all=false;break;} for(size_t i=0;i<g.v.size();i++) if(g.v[i]!=kp.second[i]*g.d) all=false; } if(all){ nK++; return; } } }
    bool edgesDone=true; for(int s:L.edge) if(s!=B&&s!=Z) edgesDone=false; bool last=L.ed==4&&L.V.empty()&&edgesDone;
    int n=im[0].size();
    if(last){ close(L,fromGens(G0,n),par,key); nEnd++; return; }
    int k; if(it==kid.end()){ k=kname.size(); kid[key]=k; kname.push_back(key); byKey.push_back({}); } else k=it->second;
    // late regime (no empty line to come, all border lines occupied on both sides): forget the absolute time, keep ages, rests and classes (a bigger set)
    if(SH&&L.ed==4&&L.edge==array<int,4>{{B,B,B,B}}&&(SH>1||(L.U.size()==1&&L.V.size()==1))){ Gen r; r.kind=1; r.d=0; r.v.assign(n,0); r.v[0]=1; int nl=L.ln.size(),nu=L.U.size(); for(int j=0;j<nu;j++) if(L.U[j].first<4) r.v[1+nl+j]=1; for(size_t q=0;q<L.V.size();q++) r.v[1+nl+nu+q]=1; G0.push_back(r); }
    widen(L,k,G0,par);
    C_Polyhedron P=fromGens(G0,n); if(!tighten(P)){ nPar++; return; } Node N; N.L=L; N.key=k; N.par=par; N.C=consOf(P); N.G=gensOf(P); N.dim=P.affine_dimension();
    close(L,P,par,key);
    int id=st.size(); st.push_back(N); byKey[k].push_back(id); pq.push({N.dim,-id});
  }
  struct Out{ Search*S; int par; struct Ctx{ const PD&d; Ctx(const PD&x):d(x){} }; void emit(const Outcome&o,Ctx&c){ S->take(o.L,o.src,c.d.gens(),par); } };
  void expand(int i){ nExp++; Lab L=st[i].L; int n=1+L.ln.size()+L.U.size()+L.V.size(); C_Polyhedron P=fromGens(st[i].G,n); bool coin=coinPossible(L); if(coin) P.add_generator(PPL::ray(Variable(0))); P.affine_image(Variable(0),Variable(0)+1);
    Out o{this,i}; PD d(P); Stepper<PD,Out>::DEEPAT=DEEP; Stepper<PD,Out> s(L,md,coin,o); s.run(d); }
  bool run(){ auto T0=chrono::steady_clock::now(); double lastp=0; 
    while(!pq.empty()){ int i=-pq.top().second; pq.pop(); bool cov=false; { auto&v=byKey[st[i].key]; for(size_t a=v.size();a-->0&&v[a]>i;) if(inside(st[v[a]].C,st[i].G)){ cov=true; break; } } if(cov){ nSkip++; continue; }
      expand(i); double t=chrono::duration<double>(chrono::steady_clock::now()-T0).count(); if(t-lastp>10&&!quiet){ lastp=t; printf("  %.0fs stored %zu waiting %zu expanded %ld out %ld covered %ld widened %ld+%ld ends %ld K %ld shallow %ld deep %ld frac %ld\n",t,st.size(),pq.size(),nExp,nOut,nCov,nWid,nWid2,nEnd,nK,cShallow,cDeep,cFrac); fflush(stdout); static int kk=0; if(++kk%6==0) diag(8); } if(t>tmax||(long)st.size()>smax||(stopDeep&&cDeep)) { report("STOPPED",t); return false; } }
    report("FINISHED",chrono::duration<double>(chrono::steady_clock::now()-T0).count()); return true; }
  void diag(int cnt){ map<int,int> h; auto q=pq; int shown=0; vector<int> w; while(!q.empty()){ w.push_back(-q.top().second); q.pop(); } for(int i:w) h[st[i].key]++; vector<pair<int,int>> v; for(auto&p:h) v.push_back({p.second,p.first}); sort(v.rbegin(),v.rend());
    printf("  waiting %zu states of %zu kinds;",w.size(),v.size()); for(int i=0;i<cnt&&i<(int)v.size();i++) printf(" %s x%d (stored %zu)",kname[v[i].second].c_str(),v[i].first,byKey[v[i].second].size()); printf("\n");
    if(!w.empty()){ sort(w.begin(),w.end()); int i=w.back(); printf("  newest waiting, dim %d:\n",st[i].dim); trace(i,12); } fflush(stdout); }
  void report(const char*s,double t){ if(quiet) return; printf("%s %.1fs stored %zu waiting %zu expanded %ld skipped %ld out %ld covered %ld widened %ld+%ld ends %ld Khits %ld | closings shallow %ld DEEP %ld (fractional only %ld), label kinds %zu, invariant bad %ld\n",s,t,st.size(),pq.size(),nExp,nSkip,nOut,nCov,nWid,nWid2,nEnd,nK,cShallow,cDeep,cFrac,kname.size(),invariantBad); for(auto&p:closeKeys) printf("   closing %s x%ld\n",p.first.c_str(),p.second); fflush(stdout); }
  int start(int C){ int c=0; initialStates(C,md,[&](const Lab&L){ int n=1+L.U.size(); vector<Gen> G(1); G[0].kind=0; G[0].d=1; G[0].v.assign(n,0); vector<int> src(n); for(int i=0;i<n;i++) src[i]=i; c++; take(L,src,G,-1); }); return c; }
};
// ---- the beginning K: all states after class 3 whose 13 queens in the corner blocks are those of K (integers, big board)
struct ID{ vector<int> q; bool add(const LC&c){ int v=c.k; for(auto&t:c.t) v+=t.second*q[t.first]; return c.eq? v==0 : v>=0; } };
static void findK(Search&S){ int m=60; Mode md; set<pair<int,int>> K={{0,0},{0,1},{1,m},{m,m-1},{m-1,0},{1,m-1},{m,2},{m-2,m},{m,3},{0,m-3},{3,0},{m-3,m},{m-1,m-3}};
  struct O{ struct Ctx{ const ID&d; Ctx(const ID&x):d(x){} }; function<void(const Outcome&,const ID&)> f; void emit(const Outcome&o,Ctx&c){ f(o,c.d);} };
  auto sq=[&](int s,int y,int d){ int q=SQ[s].corner; bool pc=SQ[s].posKind>=2; int rd=pc?d:y,cd=pc?y:d; return pair<int,int>{(q>>1)?m-rd:rd,(q&1)?m-cd:cd}; };
  function<void(const Lab&,const ID&)> rec=[&](const Lab&L,const ID&d){ int x=d.q[0]; if(x==3){ string key; Lab N; vector<vector<int>> im; vector<int> src(d.q.size()); iota(src.begin(),src.end(),0); canon(L,src,key,N,im); { vector<ll> p; for(int s:im[0]) p.push_back(d.q[s]); S.Kst[key]={N,p}; } for(auto&r:im){ vector<ll> p; for(int s:r) p.push_back(d.q[s]); S.Kpts.push_back({key,p}); } return; }
    ID e(d); e.q[0]=x+1; int y=x+1; O o; o.f=[&](const Outcome&oc,const ID&f){ vector<pair<int,int>> add; for(int i=0;i<8;i++) if(oc.P>>i&1) add.push_back(sq(i,y,0)); for(auto&p:*oc.pl){ if(p.sq>=8){ int q=p.sq-8; add.push_back({(q>>1)?m-y:y,(q&1)?m-y:y}); } else add.push_back(sq(p.sq,y,f.q[1+p.line])); }
      for(auto&p:add) if(!K.count(p)) return; int c=0; for(auto&p:K){ int a=min(p.first,m-p.first),b=min(p.second,m-p.second); if(max(a,b)==y) c++; } if(c!=(int)add.size()) return; 
      ID g; for(int s:oc.src) g.q.push_back(s==0?f.q[0]:s==2000?2*f.q[0]:s>=1000?f.q[0]+f.q[s-1000]:f.q[s]); rec(oc.L,g); };
    Stepper<ID,O> st(L,md,false,o); st.run(e); };
  initialStates(1,md,[&](const Lab&L){ ID d; d.q.assign(1+L.U.size(),0); rec(L,d); });
  sort(S.Kpts.begin(),S.Kpts.end()); S.Kpts.erase(unique(S.Kpts.begin(),S.Kpts.end()),S.Kpts.end());
  for(auto&k:S.Kpts){ printf("K state %s :",k.first.c_str()); for(ll a:k.second) printf(" %lld",a); printf("\n"); } }
static bool stored(Search&S,const Lab&L0,const ID&d,bool&last){ last=false; bool ed=true; for(int s:L0.edge) if(s!=B&&s!=Z) ed=false; if(L0.ed==4&&L0.V.empty()&&ed){ last=true; return true; }
  int c[4]={0,0,0,0}; for(auto&p:L0.ln) if(p.second==B) c[p.first]++;
  for(int mask=0;mask<16;mask++){ bool ok=true; for(int k=0;k<4;k++) if(c[k]>max(S.BM,S.BMR)&&!(mask>>k&1)) ok=false; if(!ok) continue; if(mask&&S.BM>=1000&&S.BMR>=1000) break;
    Lab L=L0; L.wild=mask; L.ln.clear(); vector<int> src{0}; int i=1; for(auto&p:L0.ln){ if(!(p.second==B&&(mask>>p.first&1))){ L.ln.push_back(p); src.push_back(i); } i++; } for(;i<(int)d.q.size();i++) src.push_back(i);
    string key; Lab N; vector<vector<int>> im; canon(L,src,key,N,im);
    vector<Gen> G(1); G[0].kind=0; G[0].d=1; for(ll v:d.q) G[0].v.push_back(v); auto it=S.kid.find(key); for(auto&r:im){ auto H=image(G,r); if(it!=S.kid.end()) for(int j:S.byKey[it->second]) if(inside(S.st[j].C,H)) return true; if(!mask) for(auto&kp:S.Kpts) if(kp.first==key){ bool a=true; for(size_t i=0;i<r.size();i++) if(H[0].v[i]!=kp.second[i]) a=false; if(a){ last=true; return true; } } } }
  return false; }
static void walks(Search&S,int C,double secs){ // random walks with integers, no limit for the depth
  struct O{ struct Ctx{ const ID&d; Ctx(const ID&x):d(x){} }; function<void(const Outcome&,const ID&)> f; void emit(const Outcome&o,Ctx&c){ f(o,c.d);} };
  mt19937 rng(99); Mode md; vector<Lab> st0; initialStates(C,md,[&](const Lab&L){ st0.push_back(L); }); if(st0.empty()) return; long nw=0,ns=0,miss=0,deep=0; int maxx=0,maxd=0; auto T0=chrono::steady_clock::now();
  unordered_map<string,vector<pair<Lab,ID>>> memo; 
  while(chrono::duration<double>(chrono::steady_clock::now()-T0).count()<secs){ nw++; Lab L=st0[rng()%st0.size()]; ID d; d.q.assign(1+L.U.size(),0); for(int step=0;step<60;step++){ 
      if(coinPossible(L)&&rng()%2) { int g=rng()%6; int lim=1000; int nl=L.ln.size(),nu=L.U.size(); for(size_t k=0;k<L.V.size();k++) lim=min(lim,d.q[1+nl+nu+k]-d.q[0]-1); d.q[0]+=min(g,lim); }
      ID e(d); e.q[0]++; vector<pair<Lab,ID>> nx; vector<pair<Lab,ID>> land; O o; bool coin=coinPossible(L); int V0=L.V.size(); o.f=[&](const Outcome&oc,const ID&f){ ID g; for(int s:oc.src) g.q.push_back(s==0?f.q[0]:s==2000?2*f.q[0]:s>=1000?f.q[0]+f.q[s-1000]:f.q[s]); if(!oc.pl->empty()) land.push_back({oc.L,g}); else nx.push_back({oc.L,g}); };
      Stepper<ID,O>::DEEPAT=S.DEEP; Stepper<ID,O> t(L,md,true,o); t.run(e); if(nx.empty()&&land.empty()) { if(coin){ bool can=true; int nl=L.ln.size(),nu=L.U.size(); for(size_t k=0;k<L.V.size();k++) if(d.q[1+nl+nu+k]==e.q[0]) can=false; if(can){ d.q[0]++; continue; } } break; }
      bool useL=!land.empty()&&(nx.empty()||rng()%3); auto&w=useL?land:nx; auto pick=w[rng()%w.size()]; L=pick.first; d=pick.second; ns++; if(L.deep) deep++; maxx=max(maxx,d.q[0]); bool last; if(!stored(S,L,d,last)){ miss++; if(miss<4) printf("MISSING a state at class %d\n",d.q[0]); } if(last) break; } }
  printf("random integer walks: %ld walks, %ld states checked (%ld of them with a queen of depth >= %d), greatest class %d, missing %ld\n",nw,ns,deep,S.DEEP,maxx,miss); }
// ---- pieces: every result of one step gets a search of its own; a search that does not end is replaced by the results of one step from its start
struct Variant{ int BM,WT,BMR,SH; const char*name; };
static int LSopt=0; static bool loud=false; static vector<Variant> VAR={{1000,1000000,1000,0,"plain"},{1000,1000000,1000,1,"shift11"}};
struct Pieces{ double T0lim[4]={12,20,20,20}; const vector<pair<string,vector<ll>>>*K; int DEEP=3; long nS=0,nFin=0,nOpen=0,stored=0,shallow=0,deep=0,kh=0,ends=0; map<string,long> byVar,ck; vector<string> openList; chrono::steady_clock::time_point t0=chrono::steady_clock::now(); double tEnd=1e9;
  double sec(){ return chrono::duration<double>(chrono::steady_clock::now()-t0).count(); }
  static string show(const Node&n,const string&key){ string s=key+" :"; char b[64]; for(auto&g:n.G){ s+=g.kind==0?" p(":" r("; for(ll a:g.v){ snprintf(b,64,"%lld ",a); s+=b; } s+=")"; if(g.kind==0&&g.d!=1){ snprintf(b,64,"/%lld",g.d); s+=b; } } return s; }
  void solve(const Lab&L,const vector<Gen>&G,int lev,const string&key){ nS++; vector<int> src(G[0].v.size()); iota(src.begin(),src.end(),0); bool fin=false; if(sec()<tEnd) for(size_t v=0;v<(lev?VAR.size():1)&&!fin;v++){ double t1=sec(); Search R; R.quiet=!loud; R.LS=LSopt; R.DEEP=DEEP; R.Kpts=*K; R.BM=VAR[v].BM; R.WT=VAR[v].WT; R.BMR=VAR[v].BMR; R.SH=VAR[v].SH; R.stopDeep=true; R.tmax=T0lim[lev]; R.smax=200000; R.take(L,src,G,-1); fin=R.run();
        if(fin&&R.cDeep==0){ nFin++; byVar[VAR[v].name]++; stored+=R.st.size(); shallow+=R.cShallow; kh+=R.nK; ends+=R.nEnd; for(auto&p:R.closeKeys) ck[p.first]+=p.second; } else fin=false; if(sec()-t1>3){ printf("%.0fs   level %d, %s: %s, %.1fs, stored %zu waiting %zu: %s\n",sec(),lev,VAR[v].name,fin?"finished":"NOT finished",sec()-t1,R.st.size(),R.pq.size(),key.c_str()); fflush(stdout); } if(sec()>tEnd) break; }
    if(fin) return; Search E; E.quiet=true; E.DEEP=DEEP; E.Kpts=*K; E.take(L,src,G,-1); if(E.st.empty()) { nFin++; return; } if(E.cDeep){ deep+=E.cDeep; printf("DEEP closing right at %s\n",key.c_str()); }
    if(lev>=maxLev||sec()>tEnd){ nOpen++; openList.push_back(show(E.st[0],E.kname[E.st[0].key])); printf("%.0fs OPEN level %d: %s\n",sec(),lev,openList.back().substr(0,260).c_str()); fflush(stdout); return; }
    E.expand(0); shallow+=E.cShallow; kh+=E.nK; ends+=E.nEnd; for(auto&p:E.closeKeys) ck[p.first]+=p.second; printf("%.0fs level %d: %s replaced by %zu results (K among them: %ld)\n",sec(),lev,show(E.st[0],E.kname[E.st[0].key]).substr(0,200).c_str(),E.st.size()-1,E.nK); fflush(stdout);
    for(size_t i=1;i<E.st.size();i++) solve(E.st[i].L,E.st[i].G,lev+1,E.kname[E.st[i].key]); }
  int maxLev=3;
};
int main(int argc,char**argv){ buildGeometry(); buildBudget(); if(argc>2&&string(argv[1])=="pieces"){ int C=atoi(argv[2]); Search S; S.quiet=true; if(C==1) findK(S); int c=S.start(C); int n0=S.st.size(); printf("corner set %d: %d start states, %d stored\n",C,c,n0); for(int i=0;i<n0;i++) S.expand(i); 
    Pieces P; P.K=&S.Kpts; if(argc>3) P.tEnd=atof(argv[3]); if(argc>5) P.maxLev=atoi(argv[5]); int upto=argc>6?atoi(argv[6]):1000000; if(argc>7) P.T0lim[0]=atof(argv[7]); if(argc>8) LSopt=atoi(argv[8]); if(argc>9) loud=atoi(argv[9]); P.shallow=S.cShallow; P.deep=S.cDeep; P.kh=S.nK; P.ends=S.nEnd; for(auto&p:S.closeKeys) P.ck[p.first]+=p.second; printf("after one step: %zu results to search\n",S.st.size()-n0); int from=argc>4?atoi(argv[4]):0; for(size_t i=n0;i<S.st.size();i++){ if((int)(i-n0)<from||(int)(i-n0)>=upto) continue; P.solve(S.st[i].L,S.st[i].G,0,S.kname[S.st[i].key]); if((i-n0)%50==49){ printf("%.0fs piece %zu: searches %ld finished %ld open %ld stored %ld shallow %ld deep %ld K %ld\n",P.sec(),i-n0+1,P.nS,P.nFin,P.nOpen,P.stored,P.shallow,P.deep,P.kh); fflush(stdout);} }
    printf("ALL PIECES %s in %.0fs: searches tried %ld, finished %ld, OPEN %ld, states stored %ld, closings shallow %ld, DEEP %ld, K hits %ld, ends %ld, invariant bad %ld\n",P.nOpen?"DONE, SOME OPEN":"FINISHED",P.sec(),P.nS,P.nFin,P.nOpen,P.stored,P.shallow,P.deep,P.kh,P.ends,invariantBad); for(auto&p:P.byVar) printf("   variant %s: %ld\n",p.first.c_str(),p.second); for(auto&p:P.ck) printf("   closing %s x%ld\n",p.first.c_str(),p.second); return 0; }
 if(argc<2){ printf("usage: symbolic corners(bitmask TL1 TR2 BL4 BR8) [deepAt] [seconds] [maxstates] [excludeK]\n"); return 1; }
  int C=atoi(argv[1]); Search S; if(argc>2) S.DEEP=atoi(argv[2]); if(argc>3) S.tmax=atof(argv[3]); if(argc>4) S.smax=atol(argv[4]); if(argc>5&&atoi(argv[5])) findK(S); if(argc>7) S.BM=atoi(argv[7]); if(argc>8) S.WT=atoi(argv[8]); if(argc>9) S.stopDeep=atoi(argv[9]); S.BMR=argc>10?atoi(argv[10]):S.BM; if(argc>11) S.SH=atoi(argv[11]); if(argc>11) S.SH=atoi(argv[11]);
  if(C<0){ // searches that start from each of the states with the 13 queens of K
    Search T; findK(T); if(argc>7) S.BM=atoi(argv[7]); if(argc>8) S.WT=atoi(argv[8]); S.BMR=argc>10?atoi(argv[10]):S.BM; if(argc>11) S.SH=atoi(argv[11]); for(auto&k:T.Kst){ Search R; R.DEEP=S.DEEP; R.tmax=S.tmax; R.smax=S.smax; R.BM=S.BM; R.WT=S.WT; R.BMR=S.BMR; R.SH=S.SH; Stepper<PD,Search::Out>::DEEPAT=S.DEEP; vector<Gen> G(1); G[0].kind=0; G[0].d=1; G[0].v=k.second.second; vector<int> src(G[0].v.size()); iota(src.begin(),src.end(),0); printf("--- from K state %s\n",k.first.c_str()); R.take(k.second.first,src,G,-1); if(!R.run()) R.diag(5); } return 0; }
  Stepper<PD,Search::Out>::DEEPAT=S.DEEP; int c=S.start(C); printf("corner set %d: %d start states, %zu stored\n",C,c,S.st.size()); fflush(stdout); bool done=S.run(); if(!done) S.diag(20); if(argc>6) walks(S,C,atof(argv[6])); }
