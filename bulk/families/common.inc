#include "tm.hpp"
typedef __int128 i128;
// ---------- helpers
static int num(const string&s){ static const map<string,int> m{{"one",1},{"two",2},{"three",3},{"four",4},{"five",5},{"six",6},{"seven",7},{"twice",2},{"third",3},{"fourth",4}}; auto it=m.find(s); return it!=m.end()?it->second:stoi(s); }
static long ipow(long a,int e){ long r=1; while(e--) r*=a; return r; }
// a(n) of an automaton as an exact integer (used only for the few small n before the automaton starts)
static i128 evalAt(const Automaton&A,long n){ vector<i128> v(A.fin.begin(),A.fin.end()),w(v.size()); for(long t=A.n0;t<n;t++){ for(size_t i=0;i<v.size();i++){ i128 s=0; for(auto&e:A.M[i]) s+=(i128)e.second*v[e.first]; w[i]=s; } v.swap(w); } i128 s=0; for(size_t i=0;i<v.size();i++) s+=(i128)A.start[i]*v[i]; return s; }
// put a chain of extra states in front so that the automaton is right from n1 on: early[j] = a(n1+j), j < A.n0-n1
static Automaton withEarly(const Automaton&A,long n1,const vector<i64>&early){ size_t e=early.size(),d=A.size(); if(!e) return A; Automaton B; B.n0=n1; B.start.assign(d+e,0); B.fin.assign(d+e,0); B.M.resize(d+e); for(size_t i=0;i<d;i++){ B.fin[i]=A.fin[i]; B.M[i]=A.M[i]; }
  for(size_t j=0;j<e;j++){ B.fin[d+j]=early[j]; if(j+1<e) B.M[d+j].push_back({(int)(d+j+1),1}); else for(size_t i=0;i<d;i++) if(A.start[i]) B.M[d+j].push_back({(int)i,A.start[i]}); } B.start[d]=1; return B; }
// ---------- METHOD 2 (see METHOD.md): sequences "fixed length L, entries 0..n" where a proved bound says that for n>=q0 a(n) satisfies the
// recurrence with characteristic polynomial P = prod Phi_d(x)^mult(d). v[j]=a(n1+j) are exact values computed from the definition, covering n1..q0+deg P-1.
struct Bounded{ long n1=0,q0=0; vector<i128> v; vector<pair<int,int>> phi; int L=1; long amp=2; string method; }; // a(n) <= (amp*n+amp)^L
static vector<vector<long>> cyclo(int D){ vector<vector<long>> C(D+1); for(int d=1;d<=D;d++){ vector<long> p(d+1,0); p[d]=1; p[0]=-1; for(int e=1;e<d;e++) if(d%e==0){ auto&q=C[e]; vector<long> r(p.size()-q.size()+1,0); for(int i=(int)r.size()-1;i>=0;i--){ r[i]=p[i+q.size()-1]; for(size_t j=0;j<q.size();j++) p[i+j]-=r[i]*q[j]; } p=r; } C[d]=p; } return C; }
// Four entries give, besides the recurrence, "for n mod m = r: a(n) = polynomial"; prep.py lost the condition "n mod m = r". The formulas below are copied from the
// OEIS entries (coefficients times 2, highest power first). a(n) and the formula both satisfy the recurrence with characteristic polynomial P*(x^m-1)^(deg+1),
// so equality for ord P + m(deg+1) consecutive n proves equality for all n.
struct Residue{ int m; vector<vector<long>> twice; };
static const map<string,Residue>& residueFormulas(){ static map<string,Residue> R; if(R.empty()){ vector<long> c1{0,20,40,80,0,60,0,80,40,20,0,120},c2{1,-19,-39,-79,1,-59,1,-79,-39,-19,1,-119}; Residue a{12,{}},b{12,{}}; for(int r=0;r<12;r++){ a.twice.push_back({2,-10,60,-130,r%2?38:68,2*c1[r]}); b.twice.push_back({20,-40,150,r%2?-28:-58,2*c2[r]}); } R["A247405"]=a; R["A247928"]=b; R["A247534"]=Residue{2,{{9,3,2,2},{9,3,-1,5}}}; R["A247728"]=Residue{2,{{2,2,9,3,0,0},{2,2,9,3,-3,3}}}; } return R; }
static int reportBounded(const Spec&s,const Bounded&B,const string&family,ostream&os){
  int mxd=1; for(auto&x:B.phi) mxd=max(mxd,x.first); auto C=cyclo(mxd); long R=0; for(auto&x:B.phi) R+=(long)(C[x.first].size()-1)*x.second;
  auto fail=[&](const string&st){ os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"order_bound\":"<<R<<",\"computed\":"<<B.v.size()<<",\"status\":\""<<st<<"\"}"<<endl; return 1; };
  if((long)B.v.size()<B.q0-B.n1+R) return fail("TOO_FEW_VALUES");
  long last=s.offset+(long)s.terms.size()-1; for(auto&c:s.claims) last=max(last,max(c.N,B.q0+(long)c.c.size())+R); auto rf=residueFormulas().find(s.id); bool useRes=rf!=residueFormulas().end(); if(useRes) last=max(last,s.offset+R+rf->second.m*(long)rf->second.twice[0].size());
  long double bits=0; for(auto&c:s.claims){ long double t=0; for(auto&q:c.c) t+=expl(max((long double)0,strlog2(q))*logl(2.0L)); bits=max(bits,log2l(t+2)); } bits+=B.L*log2l((long double)B.amp*(last+1))+4; for(auto&t:s.terms) bits=max(bits,strlog2(t)+4); int K=max(3,(int)ceill(bits/60.9L)+1); const auto P=primes(K);
  vector<vector<u64>> A(K); for(int k=0;k<K;k++){ u64 p=P[k]; vector<u64> f{1}; for(auto&x:B.phi) for(int m=0;m<x.second;m++){ auto&q=C[x.first]; vector<u64> g(f.size()+q.size()-1,0); for(size_t i=0;i<f.size();i++) for(size_t j=0;j<q.size();j++) if(q[j]) g[i+j]=(g[i+j]+(u64)((u128)f[i]*(u64)(q[j]>0?q[j]%(long)p:p-(u64)((-q[j])%(long)p))%p))%p; f=g; }
    auto&a=A[k]; for(auto x:B.v){ a.push_back((u64)(x%(i128)p)); } auto rec=[&](long i){ u128 t=0; for(long j=0;j<R;j++) t=(t+(u128)(p-f[j])%p*a[i-R+j])%p; return (u64)t; };
    for(long i=B.q0-B.n1+R;i<(long)a.size();i++) if(rec(i)!=a[i]) return fail("BOUND_VIOLATED"); while(B.n1+(long)a.size()<=last) a.push_back(rec(a.size())); }
  int cnt=0,matched=0; long bad=-1; for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<B.n1) continue; cnt++; bool ok=true; for(int k=0;k<K;k++) ok&=A[k][n-B.n1]==strmod(s.terms[i],P[k]); if(ok) matched++; else if(bad<0) bad=n; }
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"method\":\""<<B.method<<"\",\"order_bound\":"<<R<<",\"values_computed\":"<<B.v.size()<<",\"valid_from\":"<<B.q0<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<matched; if(bad>=0) os<<",\"first_mismatch\":"<<bad;
  if(matched!=cnt||cnt<4){ os<<",\"status\":\"MODEL_MISMATCH\"}"<<endl; return 1; }
  bool all=true; os<<",\"claims\":["; for(size_t k=0;k<(useRes?1:s.claims.size());k++){ auto&c=s.claims[k]; long r=c.c.size(); string st="PROVED",how; long fa=-1; long hi=max(c.N,B.q0+r)+R-1; 
    for(long n=c.N;n<=hi&&fa<0;n++){ if(n-r<B.n1){ st="UNDECIDED"; how="needs a value before the first computed one"; fa=n; break; } for(int q=0;q<K;q++){ u64 p=P[q]; u64 x=A[q][n-B.n1]; for(long i=0;i<r;i++) x=(u64)(((u128)x+(u128)(p-strmod(c.c[i],p))%p*A[q][n-1-i-B.n1])%p); if(x){ st="FALSE"; how="defect is not 0"; fa=n; break; } } }
    if(st=="PROVED"){ how="defect 0 for n="+to_string(c.N)+".."+to_string(hi)+", proved order bound "+to_string(R); for(auto&q:c.vals){ bool ok=q.first>=B.n1&&q.first<=last; if(ok) for(int z=0;z<K;z++) ok&=A[z][q.first-B.n1]==strmod(q.second,P[z]); if(!ok){ st=q.first>=B.n1?"FALSE":"UNDECIDED"; how="initial value"; fa=q.first; break; } } }
    all&=st=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<st<<"\",\"how\":\""<<how<<"\",\"primes\":"<<K; if(fa>=0) os<<",\"fails_at\":"<<fa; os<<"}"; }
  if(useRes){ auto&Q=rf->second; long hi=s.offset+R+Q.m*(long)Q.twice[0].size()-1,fa=-1; for(long n=s.offset;n<=hi&&fa<0;n++) for(int k=0;k<K;k++){ i128 v=0; for(long c:Q.twice[n%Q.m]) v=v*n+c; u64 p=P[k],x=(u64)(((v%(i128)p)+p)%p); if(x!=(u64)((u128)2*A[k][n-B.n1]%p)){ fa=n; break; } } all&=fa<0; os<<",{\"claim\":1,\"formula\":\"polynomials for the classes n mod "<<Q.m<<" (read from the OEIS entry; the parser had dropped the condition n mod "<<Q.m<<" = r)\",\"from\":"<<s.offset<<",\"status\":\""<<(fa<0?"PROVED":"FALSE")<<"\",\"how\":\"equal for n="<<s.offset<<".."<<hi<<"\""; if(fa>=0) os<<",\"fails_at\":"<<fa; os<<"}"; }
  os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; return all?0:1; }
// ---------- driver: like runAll of tm.hpp, but the callback writes the JSON line itself (0 = proved, 1 = not proved, 2 = name not understood)
static int runAll2(int argc,char**argv,function<int(const Spec&,const string&,ostream&)> model){
  if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids]\n"; return 1; }
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]);
  set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos&&l.rfind("\"status\":\"PROVED\"}")==l.size()-18){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,7)); } }
  int fd=open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; nice(10);
  auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||(WIFEXITED(st)&&WEXITSTATUS(st)>10)){ put("{\"id\":\""+id+"\",\"family\":\"length_n\",\"status\":\""+(WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH")+"\"}\n"); tally["timeout/crash"]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if(done.count(nm.first)||!specs.count(nm.first)) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); ostringstream os; int rc=2; try{ rc=model(specs[nm.first],nm.second,os); if(rc==2) os<<"{\"id\":\""<<nm.first<<"\",\"family\":\"length_n\",\"status\":\"NO_MODEL\"}\n"; }catch(...){ _exit(77);} put(os.str()); _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }
