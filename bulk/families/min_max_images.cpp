// min_max_images.cpp - sequences that count the DISTINCT IMAGES y=F(x) of a local map F over all arrays x (possibly x restricted by a rule).
// Method for all templates: a nondeterministic automaton reads x cell by cell and writes y; a state of the automaton used here is the SET of all
// its states that are compatible with the part of y written so far (subset construction). Different y give different paths, so the number of
// paths to a nonempty set is the number of distinct arrays y, exactly what the names ask for.
#include "../tm.hpp"
typedef vector<u64> Set;
static void uniq(Set&v){ sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end()); }
enum Kind{MINV,MAXV,HILL,UNMATCH,UNCHANGE,EQ1,EQ2,SUMMOD,MAJOR};
struct LocalMap{ // y(c)=out(x(c), x at the neighbours of c)
  Kind kind; int q,mod=0,k; bool H,V,D,X; int rowOrd=0,colOrd=0; // rowOrd: +1 rows nondecreasing, -1 nonincreasing, 0 free (after transposition: "row" = the k cells of one step)
  int vb,ab,cb;
  void init(){ vb=q<=1?1:q<=3?2:q<=7?3:4; switch(kind){case MINV:case MAXV:ab=vb;break; case HILL:case UNMATCH:case UNCHANGE:ab=1;break; case EQ1:case EQ2:ab=2;break; case SUMMOD:ab=3;break; case MAJOR:ab=5;break;} cb=vb+ab; }
  int ini(int v)const{ switch(kind){case MINV:case MAXV:return v; case MAJOR:return 8; default:return 0;} }
  int upd(int v,int a,int w)const{ switch(kind){ case MINV:return min(a,w); case MAXV:return max(a,w); case HILL:return a|(w>v); case UNMATCH:return a|(w==v); case UNCHANGE:return a|(w!=v);
    case EQ1:return min(2,a+(w==v)); case EQ2:return min(3,a+(w==v)); case SUMMOD:return (a+w)%mod; case MAJOR:return w==v?a+1:a-1; } return 0; }
  int out(int v,int a)const{ switch(kind){ case MINV:case MAXV:return a; case HILL:case UNMATCH:case UNCHANGE:return !a; case EQ1:return a==1; case EQ2:return a==2; case SUMMOD:return a==v%mod; case MAJOR:return a>=8; } return 0; }
  // packed state: cell p (p<k) at bits p*cb: value + accumulator<<vb ; extra old cell at k*cb ; row flag at (k+1)*cb ; column flags above it
  u64 get(u64 s,int p)const{ return s>>(p*cb)&((1ull<<cb)-1); } u64 put(u64 s,int p,u64 c)const{ return (s&~(((1ull<<cb)-1)<<(p*cb)))|(c<<(p*cb)); }
  int val(u64 c)const{ return c&((1<<vb)-1); } int acc(u64 c)const{ return c>>vb; } u64 mk(int v,int a)const{ return v|((u64)a<<vb); }
  // read x(i+1,j)=w ; returns false if an order rule is violated ; o = output of the old cell j-1 (complete now), -1 if j=0
  bool step(u64 s,int j,int w,bool firstRow,u64&t,int&o)const{ int rf=(k+1)*cb,cf=rf+1; int v=w,a=ini(w); o=-1; t=s;
    if(colOrd&&j>0){ int l=val(get(t,j-1)); if(!(t>>(cf+j-1)&1)){ if(colOrd>0?l>w:l<w) return false; if(l!=w) t|=1ull<<(cf+j-1); } }
    if(H&&j>0){ u64 c=get(t,j-1); int cv=val(c),ca=acc(c); a=upd(v,a,cv); t=put(t,j-1,mk(cv,upd(cv,ca,w))); }
    if(!firstRow){ u64 old=get(t,j); int ov=val(old),oa=acc(old);
      if(rowOrd&&!(t>>rf&1)){ if(rowOrd>0?ov>w:ov<w) return false; if(ov!=w) t|=1ull<<rf; }
      if(V){ a=upd(v,a,ov); oa=upd(ov,oa,w); }
      if(j>0){ u64 e=get(t,k); int ev=val(e),ea=acc(e); if(D){ a=upd(v,a,ev); ea=upd(ev,ea,w); } o=out(ev,ea); }
      if(X&&j+1<k){ u64 r=get(t,j+1); int rv=val(r),ra=acc(r); a=upd(v,a,rv); t=put(t,j+1,mk(rv,upd(rv,ra,w))); }
      t=put(t,k,mk(ov,oa)); }
    t=put(t,j,mk(v,a)); return true; }
  // end of a row: output of old cell k-1; clears the extra cell and the row flag
  u64 endrow(u64 s,int&o)const{ u64 e=get(s,k); o=out(val(e),acc(e)); s=put(s,k,0); s&=~(1ull<<((k+1)*cb)); return s; }
  Automaton make(size_t maxSets=60000){ init(); if((k+1)*cb+1+(colOrd?k-1:0)>64) throw 1; Set S0{0}; for(int j=0;j<k;j++){ Set T; for(u64 s:S0) for(int w=0;w<=q;w++){ u64 t;int o; if(step(s,j,w,true,t,o)) T.push_back(t);} uniq(T); S0.swap(T);} 
    vector<pair<Set,i64>> st{{S0,1}};
    return build<Set,VecHash>(1,st,[&](const Set&S,auto emit){ map<Set,i64> cur; cur[S]=1; const int M=q+2;
        for(int j=0;j<k;j++){ map<Set,i64> nx; for(auto&kv:cur){ vector<Set> by(M+1); for(u64 s:kv.first) for(int w=0;w<=q;w++){ u64 t;int o; if(step(s,j,w,false,t,o)) by[o+1].push_back(t);} for(auto&b:by) if(!b.empty()){ uniq(b); nx[move(b)]+=kv.second; } } cur.swap(nx); }
        map<Set,i64> nx; for(auto&kv:cur){ vector<Set> by(M+1); for(u64 s:kv.first){ int o; u64 t=endrow(s,o); by[o].push_back(t);} for(auto&b:by) if(!b.empty()){ uniq(b); nx[move(b)]+=kv.second; } }
        for(auto&kv:nx) emit(kv.first,kv.second); },
      [&](const Set&S)->i64{ Set o; for(u64 s:S){ u64 y=0; for(int j=0;j<k;j++){ u64 c=get(s,j); y=y*8+out(val(c),acc(c)); } o.push_back(y);} uniq(o); return (i64)o.size(); },maxSets); }
};
static bool shape(const string&n,int&k,bool&tr){ static const regex rn("\\bn ?X ?(\\d+)\\b"),rk("\\b(\\d+) ?X ?n\\b"); smatch m; if(regex_search(n,m,rn)){k=stoi(m[1]);tr=false;return true;} if(regex_search(n,m,rk)){k=stoi(m[1]);tr=true;return true;} return false; }
static bool nbs(const string&n,bool&H,bool&V,bool&D,bool&X,string*phrase=nullptr){ static const regex r("(king-move|(?:horizontal|vertical|diagonal|antidiagonal)(?:(?:, | and | or )(?:horizontal|vertical|diagonal|antidiagonal))*) neighbors?"); smatch m; if(!regex_search(n,m,r)) return false; string p=m[1]; if(phrase)*phrase=p;
  if(p=="king-move"){H=V=D=X=true;return true;} H=p.find("horizontal")!=string::npos; V=p.find("vertical")!=string::npos; X=p.find("antidiagonal")!=string::npos; D=regex_search(p,regex("(^|[ ,])diagonal")); return true; }
// TEMPLATE 1: "arrays of the minimum value of corresponding elements and their ... neighbors in a random[, but sorted with lexicographically nondecreasing rows and nondecreasing/nonincreasing columns,] 0..q n X k array"
// TEMPLATE 2: Hilltop / Unmatched value / Unchanging value / Equals one / Equals two / Sum of neighbor / Majority value maps.
static bool localMaps(const Spec&s,const string&name,Automaton&A){
  LocalMap L; bool tr; if(!shape(name,L.k,tr)||!nbs(name,L.H,L.V,L.D,L.X)) return false; smatch m; static const regex rq("0\\.\\.(\\d+) (?:n ?X ?\\d+|\\d+ ?X ?n) array\\.?$"); if(!regex_search(name,m,rq)) return false; L.q=stoi(m[1]);
  if(name.find("minimum value of corr")!=string::npos) L.kind=MINV; else if(name.rfind("Hilltop maps",0)==0) L.kind=HILL; else if(name.rfind("Unmatched value maps",0)==0) L.kind=UNMATCH; else if(name.rfind("Unchanging value maps",0)==0) L.kind=UNCHANGE;
  else if(name.rfind("Equals one maps",0)==0) L.kind=EQ1; else if(name.rfind("Equals two maps",0)==0) L.kind=EQ2; else if(name.rfind("Sum of neighbor maps",0)==0){ L.kind=SUMMOD; static const regex r("sum mod (\\d+)"); if(!regex_search(name,m,r)) return false; L.mod=stoi(m[1]); if(L.mod>8) return false; } else if(name.rfind("Majority value maps",0)==0) L.kind=MAJOR; else return false;
  if(name.find("sorted")!=string::npos){ int r=1,c; if(name.find("lexicographically nondecreasing rows and columns")!=string::npos) c=1; else if(name.find("lexicographically nondecreasing rows and nonincreasing columns")!=string::npos) c=-1; else return false; L.rowOrd=tr?c:r; L.colOrd=tr?r:c; }
  if(tr) swap(L.H,L.V); A=L.make(); return true; }
int main(int argc,char**argv){ return runAll(argc,argv,"min_max_images",[](const Spec&s,const string&name,Automaton&A)->bool{
  if(localMaps(s,name,A)) return true;
  return false; }); }
