// core.hpp - row by row automata for k x (n+shift) grids over 0..q-1, on top of tm.hpp
#pragma once
#include "tm.hpp"
typedef const signed char* Row;
struct G{ int k=0,q=0; bool tr=false; long shift=0; long mul=1; long factor=1; string tail; bool nv=false; }; // lines = mul*n+shift, k cells per line; tr: the lines are the columns of the array of the entry
struct Rules{
  function<bool(Row)> ok1; function<bool(Row,Row)> ok2; function<bool(Row,Row,Row)> ok3; // ok3(prev or null, cur, next)
  function<bool(Row,Row)> okEnd; // (prev or null, last)
  u64 aux0=0; function<bool(u64&,Row,Row)> aux; function<i64(u64)> fin; bool permInv=false; // aux(state, prev or null, cur)
};
struct Grid{ int k,q; long R; vector<signed char> d; Grid(int k,int q):k(k),q(q){ R=1; for(int i=0;i<k;i++) R*=q; d.resize(R*k+1); for(long r=0;r<R;r++){ long x=r; for(int j=0;j<k;j++){ d[r*k+j]=x%q; x/=q; } } } Row row(long r)const{ return &d[r*k]; } };
inline bool buildGrid(const G&g,Rules r,Automaton&A,size_t maxStates=600000){
  double lr=g.k*log2((double)g.q); if(lr>15.99) return false; Grid gr(g.k,g.q); vector<int> rows; for(long i=0;i<gr.R;i++) if(!r.ok1||r.ok1(gr.row(i))) rows.push_back(i);
  if(g.nv){ if(g.tr&&!r.permInv) return false; auto a0=r.aux; int k=g.k; auto f0=r.fin; r.aux=[a0,k](u64&s,Row p,Row c){ int m=s>>58; for(int j=0;j<k;j++){ if(c[j]>m) return false; if(c[j]==m) m++; } u64 t=s&((1ull<<58)-1); if(a0&&!a0(t,p,c)) return false; s=t|((u64)m<<58); return true; }; if(f0) r.fin=[f0](u64 s){ return f0(s&((1ull<<58)-1)); }; }
  vector<vector<int>> succ(gr.R); if(rows.size()>9000) return false; { long cnt=0; for(int a:rows){ for(int b:rows) if(!r.ok2||r.ok2(gr.row(a),gr.row(b))) succ[a].push_back(b); cnt+=succ[a].size(); if(cnt>150000000) return false; } }
  struct K{ int p,c; u64 a; bool operator==(const K&o)const{return p==o.p&&c==o.c&&a==o.a;} }; struct H{ size_t operator()(const K&x)const{ return U128Hash()(((u128)x.a<<64)|((u64)(unsigned)x.p<<32)|(unsigned)x.c); } };
  bool deep=(bool)r.ok3||(bool)r.okEnd; bool useCur=true; vector<pair<K,i64>> st; for(int a:rows){ u64 s=r.aux0; if(r.aux&&!r.aux(s,nullptr,gr.row(a))) continue; st.push_back({K{-1,a,s},1}); }
  A=build<K,H>(1-g.shift,st,[&](const K&x,auto emit){ Row p=x.p>=0?gr.row(x.p):nullptr,c=gr.row(x.c); for(int b:succ[x.c]){ if(r.ok3&&!r.ok3(p,c,gr.row(b))) continue; u64 s=x.a; if(r.aux&&!r.aux(s,c,gr.row(b))) continue; emit(K{deep?x.c:-1,b,s},1); } },
    [&](const K&x)->i64{ if(r.okEnd&&!r.okEnd(x.p>=0?gr.row(x.p):nullptr,gr.row(x.c))) return 0; return r.fin?r.fin(x.a):1; },maxStates);
  if(g.mul!=1){ // a step of the entry is mul lines: take the mul-th power on the reachable part
    if(g.mul!=2) return false; if(A.overflow) return true; Automaton B=A; long l0=1; // lines=2n+shift; first n with 2n+shift>=1
    long n0=(l0-g.shift)>0?(l0-g.shift+1)/2:-((g.shift-l0)/2); long extra=2*n0+g.shift-1; for(long e=0;e<extra;e++){ vector<i64> s2(A.size(),0); for(size_t i=0;i<A.size();i++) if(B.start[i]) for(auto&t:A.M[i]) s2[t.first]+=B.start[i]*t.second; B.start=s2; }
    for(size_t i=0;i<A.size();i++){ map<int,i64> m; for(auto&t:A.M[i]) for(auto&u:A.M[t.first]) m[u.first]+=t.second*u.second; B.M[i].assign(m.begin(),m.end()); } B.n0=n0; A=B; }
  return true; }
// ---- shape and prefix of a name
inline string trimdot(string s){ while(!s.empty()&&(s.back()=='.'||s.back()==' ')) s.pop_back(); return s; }
inline bool parseShape(const string&name0,G&g){
  string s=trimdot(name0); smatch m; s=regex_replace(s,regex(" \\((?:colorings|unlabelled|constant-stress|zeroless).*\\)$"),""); s=regex_replace(s,regex("(\\d|n|\\)) [xX] ?(\\d|n|\\()"),"$1 X $2"); s=regex_replace(s,regex("(\\d|n|\\)) [xX] ?(\\d|n|\\()"),"$1 X $2");
  static const regex pre("^(?:(1/(\\d+) the number|1/(\\d+) of the number|[Hh]alf the number|One quarter the number|One half the number|The number|Number) of )"); if(!regex_search(s,m,pre)) return false; string f=m[1]; if(m[2].matched) g.factor=stol(m[2]); else if(m[3].matched) g.factor=stol(m[3]); else if(f.find("alf")!=string::npos) g.factor=2; else if(f.find("quarter")!=string::npos) g.factor=4; s=m.suffix();
  static const regex shp("^(?:(\\d+)\\*?)?(n|\\(n\\+(\\d+)\\)|\\((\\d+)\\+(\\d+)\\)|\\d+) X (?:(n)|\\(n\\+(\\d+)\\)|\\((\\d+)\\+(\\d+)\\)|(\\d+)) (binary|0\\.\\.(\\d+)|(\\d+)\\.\\.(\\d+)|0,1) (?:arrays?|matrices) (.*)$");
  if(!regex_search(s,m,shp)) return false; string a=m[2]; bool nfirst=a=="n"||m[3].matched; if(m[1].matched){ if(!nfirst||m[3].matched) return false; g.mul=stol(m[1]); }
  bool nsecond=m[6].matched||m[7].matched; if(nfirst==nsecond) return false; int other; if(nfirst){ g.shift=m[3].matched?stol(m[3]):0; other=m[8].matched?stoi(m[8])+stoi(m[9]):stoi(m[10]); } else { g.tr=true; g.shift=m[7].matched?stol(m[7]):0; other=m[4].matched?stoi(m[4])+stoi(m[5]):stoi(a); }
  g.k=other; string al=m[11]; if(al=="binary"||al=="0,1") g.q=2; else if(m[12].matched) g.q=stoi(m[12])+1; else { g.q=stoi(m[14])-stoi(m[13])+1; } g.tail=m[15]; return g.k>=1&&g.q>=1; }
inline string bigmul(const string&s,long f){ bool neg=s[0]=='-'; string r; long c=0; for(int i=s.size()-1;i>=(neg?1:0);i--){ long t=(s[i]-'0')*f+c; r+=char('0'+t%10); c=t/10; } while(c){ r+=char('0'+c%10); c/=10; } if(neg) r+='-'; reverse(r.begin(),r.end()); return r; }
// exact comparison of ALL published terms with the automaton: enough 61-bit primes that their product exceeds twice an upper bound of both numbers
inline bool exactTerms(const Spec&s,Automaton A,int&K){ A=reduced(A); long upto=s.offset+(long)s.terms.size()-A.n0; if(upto<=0||!A.size()) return true; size_t d=A.size(); vector<long double> x(d),y(d); long ex=0; for(size_t i=0;i<d;i++) x[i]=A.fin[i]; long double best=1; for(long n=0;n<upto;n++){ long double t=0,m=0; for(size_t i=0;i<d;i++) t+=(long double)A.start[i]*x[i]; if(t>0) best=max(best,log2l(t)+ex); for(size_t i=0;i<d;i++){ long double u=0; for(auto&e:A.M[i]) u+=(long double)e.second*x[e.first]; y[i]=u; m=max(m,u);} x.swap(y); if(m>1e1000L){ for(auto&q:x) q=ldexpl(q,-3000); ex+=3000; } }
  for(auto&t:s.terms) best=max(best,strlog2(t)); K=max(2,(int)ceill((best+4)/60.99L)); const vector<u64> P=primes(K); for(u64 p:P){ auto t=termsmod(A,upto,p); for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+(long)i; if(n>=A.n0&&t[n-A.n0]!=strmod(s.terms[i],p)) return false; } } return true; }
// a list of candidate readings (variants); the first one that reproduces ALL published terms is used
typedef function<bool(const string&name,vector<function<bool(Automaton&)>>&variants,long&factor)> Template;
inline int runTemplates(int argc,char**argv,const string&family,vector<pair<string,Template>> T){
  if(argc<6){ cerr<<"args: specs names out limit jobs [ids]\n"; return 1; }
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]);
  set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"")!=string::npos){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,7)); } }
  int fd=open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; if(nice(5)){}
  auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||(WIFEXITED(st)&&WEXITSTATUS(st)>10)){ put("{\"id\":\""+id+"\",\"status\":\""+(WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH")+"\"}\n"); tally["timeout/crash"]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if(done.count(nm.first)||!specs.count(nm.first)) continue;
    vector<function<bool(Automaton&)>> vs; long factor=1; string tn; for(auto&t:T){ vs.clear(); factor=1; bool ok=false; try{ ok=t.second(nm.second,vs,factor);}catch(...){} if(ok&&!vs.empty()){ tn=t.first; break; } vs.clear(); }
    if(vs.empty()) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3000000000ull,3000000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); int rc=2; try{ Spec s=specs[nm.first]; if(factor!=1){ for(auto&t:s.terms) t=bigmul(t,factor); for(auto&c:s.claims) for(auto&v:c.vals) v.second=bigmul(v.second,factor); }
        string last; for(size_t v=0;v<vs.size();v++){ Automaton A; if(!vs[v](A)) continue; ostringstream os; rc=report(s,A,tn+(vs.size()>1?"#"+to_string(v+1):""),os)?0:1; last=os.str(); if(last.find("MODEL_MISMATCH")==string::npos&&!A.overflow){ int K=0; bool ex=exactTerms(s,A,K); last.insert(last.find(",\"states\""),string(",\"terms_exact\":")+(ex?"true":"false")+",\"term_primes\":"+to_string(K)); } if(last.find("MODEL_MISMATCH")==string::npos) break; } if(last.empty()) last="{\"id\":\""+nm.first+"\",\"family\":\""+tn+"\",\"status\":\"TOO_BIG\"}\n"; put(last); }catch(...){ _exit(77);} _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }
