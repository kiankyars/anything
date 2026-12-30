// nondecreasing_1.cpp - models for the OEIS slice "nondecreasing_1" (R. H. Hardin, "Empirical" formulas).  Built by mk.py from the parts unimodal.cpp, pairs.cpp, cells*.txt.
// compile: g++ -O2 -march=native -std=c++20 -I/workdir/tm nondecreasing_1.cpp -o nd
// run:     nd MODE slice.txt slice.names out.jsonl limit_seconds jobs [A-numbers]     MODE = unimodal | cells | misc | modcells | stepcells | other
//   unimodal   rows/columns/diagonals/antidiagonals each free, nondecreasing or unimodal; one step = one line. State = the last line and, for every unimodal line of cells that passes through one of its cells,
//              a flag "has already gone down" (up, then down is all a unimodal line may do). A nondecreasing line needs only the last value. The flag is put to 1 at the maximum value and to 0 where the line
//              has left the array, because it cannot matter there. "Antidiagonals nondecreasing" occurs only together with free or unimodal other lines, so the reading direction does not matter (turn the array by 180 degrees).
//   cells      the same rule, one step = one cell (period = width); used for the wide shapes.
//   misc       (1) pair sums b,c nondecreasing: a condition on 2x2 blocks, state = last row; lexicographic version: also a flag for every two adjacent columns of c "already strictly ordered".
//              (2) differences mod q to the right and downwards in a set D: state = last row minus its first entry (adding a constant changes nothing).
//              (3) consecutive windows of w bits nondecreasing as numbers: state = the last w rows (the last window of every column).
//              (4) rows and columns lexicographically nondecreasing forwards, nonincreasing backwards: state = last row and for two adjacent columns: equal so far / last difference < / last difference > (first difference must be <, last must be >).
//              (5) nonnegative arrays, first row and column 0, steps 0..m: state = last row (its first entry is 0, so it is bounded by m*(k-1)).
//              (6) n+e numbers mod q, each the sum of two (three) others: the condition depends only on the multiplicities capped at 3 (4); a capped vector with total S and u capped entries stands for x^S/(1-x)^u.
//              (7) each number after the second is one of the preceding w or a sum of two of them, last number q: state = the last (at most w) numbers.
//   modcells   (2) cell by cell;  stepcells  (5) cell by cell;  other  divisibility of the sum (state: last value, used values, sum mod lcm(1..q)) and arrays with nondecreasing slopes.
// The sequences with a fixed number of elements or with "sum zero" are done by ehrhart.py (proofs in METHOD.md).
#include "../tm.hpp"
inline vector<u64> termsper(const Automaton&A,long upto,u64 p,int per){ auto t=termsmod(A,(upto-1)*per+1,p); if(per==1) return t; vector<u64> r; for(long i=0;i<upto;i++) r.push_back(t[i*per]); return r; }
// Compare with the OEIS data, then prove every claim. Prints one JSON line. Automaton A must give a(n) for n>=A.n0; A.n0 may be larger than the offset only if small n are degenerate.
inline bool report2(const Spec&s,Automaton A,const string&family,ostream&os,int per){
  // per > 1: one step of A is one CELL, a(n)=start*M^(per*(n-n0))*fin with n0=A.n0; only states of phase 0 have start, fin <> 0, so b(t)=start*M^t*fin is 0 for t not divisible by per
  // and the claim for a(n) is the same as the claim for b(t) with coefficients c_i at distance per*i.
  size_t raw=A.size(); if(A.overflow){ os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"status\":\"TOO_BIG\"}"<<endl; return false; }
  A=reduced(A); int cnt=0,matched=0; long bad=-1; const auto P=primes(2); long upto=s.offset+(long)s.terms.size()-A.n0; if(upto>0&&A.size()){ auto t1=termsper(A,upto,P[0],per),t2=termsper(A,upto,P[1],per); for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<A.n0) continue; cnt++; long j=n-A.n0; if(t1[j]==strmod(s.terms[i],P[0])&&t2[j]==strmod(s.terms[i],P[1])) matched++; else if(bad<0) bad=n; } }
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"states_raw\":"<<raw<<",\"states\":"<<A.size()<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<matched; if(bad>=0) os<<",\"first_mismatch\":"<<bad;
  if(matched!=cnt||cnt<4){ os<<",\"status\":\"MODEL_MISMATCH\"}"<<endl; return false; }
  bool all=true; os<<",\"claims\":["; for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; long r=c.c.size(); Verdict v; bool early=true; long failn=-1;
    for(long n=c.N;n<min(c.N+100000,A.n0+r)&&early;n++){ if(n-r<s.offset||n-s.offset>=(long)s.terms.size()){ early=false; failn=n; break; } for(u64 p:P){ u64 x=strmod(s.terms[n-s.offset],p); for(long i=0;i<r;i++) x=(u64)(((u128)x+(u128)(p-strmod(c.c[i],p))*strmod(s.terms[n-1-i-s.offset],p))%p); if(x){early=false;failn=n;} } }
    if(!early){ v.status="FALSE"; v.how="early terms do not satisfy the claim"; v.failsAt=failn; } else if(per==1) v=proveRecurrence(A,c.c,c.N,60000); else { vector<string> cc(r*per,"0"); for(long i=0;i<r;i++) cc[i*per+per-1]=c.c[i]; Automaton B=A; B.n0=0; v=proveRecurrence(B,cc,per*(c.N-A.n0),60000); if(v.failsAt>=0) v.failsAt=v.failsAt/per+A.n0; }
    if(v.status=="PROVED") for(auto&q:c.vals){ long i=q.first-s.offset; bool ok=i>=0&&i<(long)s.terms.size()&&s.terms[i]==q.second;
      if(i>=(long)s.terms.size()){ // beyond the DATA section: a(n) itself comes from the automaton; both numbers are below 2^300, compared modulo six 61-bit primes
        ok=strlog2(q.second)<300; for(u64 p:primes(6)) ok=ok&&termsper(A,q.first-A.n0+1,p,per).back()==strmod(q.second,p); if(!ok){ v.status="FALSE"; v.how="initial value (automaton)"; v.failsAt=q.first; break; } } if(!ok){ v.status=(i>=0&&i<(long)s.terms.size())?"FALSE":"UNDECIDED"; v.how="initial value"; v.failsAt=q.first; break; } }
    all&=v.status=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<v.status<<"\",\"how\":\""<<v.how<<"\",\"primes\":"<<v.primesUsed; if(v.failsAt>=0) os<<",\"fails_at\":"<<v.failsAt; os<<"}"; }
  os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; return all; }
// usage of the resulting program:  prog SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
// model(spec, name, A) fills the automaton and returns true, or returns false if it does not understand the name.
inline int runAll2(int argc,char**argv,const string&family,function<bool(const Spec&,const string&,Automaton&,int&)> model){
  if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids]\n"; return 1; }
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]);
  set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,7)); } }
  int fd=open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; nice(10);
  auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||(WIFEXITED(st)&&WEXITSTATUS(st)>10)){ put("{\"id\":\""+id+"\",\"family\":\""+family+"\",\"status\":\""+(WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH")+"\"}\n"); tally["timeout/crash"]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if(done.count(nm.first)||!specs.count(nm.first)) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); ostringstream os; int rc=2; try{ Automaton A; int period=1; const Spec&s=specs[nm.first]; if(model(s,nm.second,A,period)) rc=report2(s,A,family,os,period)?0:1; else os<<"{\"id\":\""<<nm.first<<"\",\"family\":\""<<family<<"\",\"status\":\"NO_MODEL\"}\n"; }catch(...){ _exit(77);} put(os.str()); _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }

using Model=function<bool(const Spec&,const string&,Automaton&,int&)>;
bool unimodal(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex rx("^Number of (?:(\\d+) ?X ?n|n ?X ?(\\d+)) 0\\.\\.(\\d+) arrays with ((?:rows|columns|diagonals|antidiagonals)[a-z, ]*)\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool tr=m[1].matched; int k=stoi(tr?m[1]:m[2]),q=stoi(m[3]); if(q>7||k>8) return false;
  int con[4]={0,0,0,0}; { string t=m[4]; stringstream ss(t); string w; vector<int> pend; while(ss>>w){ while(!w.empty()&&w.back()==',') w.pop_back(); if(w=="and") continue; if(w=="rows") pend.push_back(0); else if(w=="columns") pend.push_back(1); else if(w=="diagonals") pend.push_back(2); else if(w=="antidiagonals") pend.push_back(3); else if(w=="unimodal"||w=="nondecreasing"){ for(int x:pend) con[x]=w=="unimodal"?2:1; pend.clear(); } else return false; } if(!pend.empty()) return false; }
  if(tr) swap(con[0],con[1]); int cr=con[0],cc=con[1],cd=con[2],ca=con[3]; // cr: along the new line, cc: in growth direction, cd: from (prev,j-1), ca: from (prev,j+1)
  const int B=6; // bits per cell: 3 value, 3 flags (col, diag, anti)
  auto step=[&](u64 old,bool first,auto emit){ function<void(int,u64,int,bool)> rec=[&](int j,u64 acc,int left,bool rf0){ if(j==k){ emit(acc); return; }
      for(int v=0;v<=q;v++){ bool rf=rf0,c=false,d=false,a=false; if(j>0){ if(cr==1&&v<left) continue; if(cr==2){ if(v>left){ if(rf) continue; } else if(v<left) rf=true; } }
        if(!first){ int o=old>>(B*j)&63,u=o&7; if(cc==1&&v<u) continue; if(cc==2){ c=o>>3&1; if(v>u){ if(c) continue; } else if(v<u) c=true; }
          if(j>0){ o=old>>(B*(j-1))&63; u=o&7; if(cd==1&&v<u) continue; if(cd==2){ d=o>>4&1; if(v>u){ if(d) continue; } else if(v<u) d=true; } }
          if(j<k-1){ o=old>>(B*(j+1))&63; u=o&7; if(ca==1&&v<u) continue; if(ca==2){ a=o>>5&1; if(v>u){ if(a) continue; } else if(v<u) a=true; } } }
        if(v==q) c=d=a=true; if(cc!=2) c=false; if(cd!=2||j==k-1) d=false; if(ca!=2||j==0) a=false;
        rec(j+1,acc|((u64)(v|c<<3|d<<4|a<<5)<<(B*j)),v,rf); } }; rec(0,0,-1,false); };
  vector<pair<u64,i64>> st; step(0,true,[&](u64 t){ st.push_back({t,1}); });
  A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ step(key,false,[&](u64 t){ emit(t,1); }); },[&](u64)->i64{ return 1; },400000);
  return true; }
bool misc(const Spec&s,const string&name,Automaton&A,int&period){
  smatch m;
  { static const regex rx("^Number of \\(n\\+1\\) ?X ?(\\d+) 0\\.\\.(\\d+) arrays with column and row pair sums b\\(i,j\\) ?= ?a\\(i,j\\)\\+a\\(i,j-1\\) and c\\(i,j\\) ?= ?a\\(i,j\\)\\+a\\(i-1,j\\) (nondecreasing in column and row directions, respectively|such that rows of b\\(i,j\\) and columns of c\\(i,j\\) are lexicographically nondecreasing)\\.?$");
    if(regex_search(name,m,rx)){ int k=stoi(m[1]),q=stoi(m[2]); bool lex=m[3].str()[0]=='s'; if(k>8||q>7) return false;
      if(!lex){ // state = last row
        vector<pair<u64,i64>> st; u64 R=1; for(int i=0;i<k;i++) R*=q+1; for(u64 x=0;x<R;x++){ u64 y=x,z=0; for(int j=0;j<k;j++){ z|=(y%(q+1))<<(3*j); y/=q+1; } st.push_back({z,1}); }
        A=build<u64,hash<u64>>(0,st,[&](u64 old,auto emit){ function<void(int,u64)> rec=[&](int j,u64 acc){ if(j==k){ emit(acc,1); return; } int o=old>>(3*j)&7; for(int v=0;v<=q;v++){ if(j){ int p=old>>(3*(j-1))&7,l=acc>>(3*(j-1))&7; if(p+o>l+v||p+l>o+v) continue; } rec(j+1,acc|((u64)v<<(3*j))); } }; rec(0,0); },[](u64)->i64{return 1;},400000); return true; }
      // state = last row + for every pair of adjacent columns a flag "the columns of c are already strictly ordered"
      vector<pair<u64,i64>> st; u64 R=1; for(int i=0;i<k;i++) R*=q+1; for(u64 x=0;x<R;x++){ u64 y=x,z=0; for(int j=0;j<k;j++){ z|=(y%(q+1))<<(3*j); y/=q+1; } st.push_back({z,1}); }
      A=build<u64,hash<u64>>(0,st,[&](u64 old,auto emit){ function<void(int,u64,bool)> rec=[&](int j,u64 acc,bool dec){ if(j==k){ emit(acc,1); return; } int o=old>>(3*j)&7; for(int v=0;v<=q;v++){ bool d2=dec; u64 f=0; if(j){ int p=old>>(3*(j-1))&7,l=acc>>(3*(j-1))&7; if(!dec){ if(p+o>l+v) continue; if(p+o<l+v) d2=true; } bool fl=old>>(40+j)&1; if(!fl){ if(p+l>o+v) continue; if(p+l<o+v) fl=true; } if(fl) f=1ull<<(40+j); } rec(j+1,acc|((u64)v<<(3*j))|f,d2); } }; rec(0,0,false); },[](u64)->i64{return 1;},400000); return true; } }
  { // differences mod q to the right and downwards lie in a set D; the rule is invariant under adding a constant, so a state is the last row minus its first entry
    static const regex r1("^Number of n ?X ?(\\d+) 0\\.\\.(\\d+) arrays with (no entry|entries) increasing mod (\\d+) by ([0-9, or]+) rightwards (?:or|and) downwards, starting with upper left zero\\.?$");
    if(regex_search(name,m,r1)){ int k=stoi(m[1]),q=stoi(m[4]); if(stoi(m[2])!=q-1||q>8) return false; bool no=m[3]=="no entry"; unsigned D=0; { string t=m[5]; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i) D|=1u<<stoi(i->str()); } if(no) D=((1u<<q)-1)&~D;
      vector<pair<u64,i64>> st; function<void(int,u64,int)> first=[&](int j,u64 acc,int l){ if(j==k){ st.push_back({acc,1}); return; } for(int d=0;d<q;d++) if(D>>d&1){ int v=(l+d)%q; first(j+1,acc|((u64)v<<(3*j)),v); } }; first(1,0,0);
      A=build<u64,hash<u64>>(1,st,[&](u64 old,auto emit){ function<void(int,u64,int,int)> rec=[&](int j,u64 acc,int l,int s0){ if(j==k){ emit(acc,1); return; } int o=old>>(3*j)&7; for(int d=0;d<q;d++) if(D>>d&1){ int v=(l+d)%q; if(D>>((v-o+q)%q)&1) rec(j+1,acc|((u64)((v-s0+q)%q)<<(3*j)),v,s0); } }; for(int d=0;d<q;d++) if(D>>d&1) rec(1,0,d,d); },[](u64)->i64{return 1;},200000); return true; } }
  { static const regex r2("^Number of \\(n\\+(\\d+)\\) ?X ?(\\d+) binary arrays with consecutive windows of (two|three|four) bits considered as a binary number nondecreasing in every row and column\\.?$");
    if(regex_search(name,m,r2)){ int e=stoi(m[1]),k=stoi(m[2]),w=m[3]=="two"?2:m[3]=="three"?3:4; if(e!=w-1) return false; vector<u64> rows; for(u64 r=0;r<(1ull<<k);r++){ bool ok=true; int pv=-1; for(int j=0;j+w<=k&&ok;j++){ int v=0; for(int t=0;t<w;t++) v=v*2+(r>>(j+t)&1); if(v<pv) ok=false; pv=v; } if(ok) rows.push_back(r); }
      // state = the last min(w,#rows) rows, with their number; key: rows count (capped at w) in bits 60.., newest row lowest
      vector<pair<u64,i64>> st; for(u64 r:rows) st.push_back({r|(1ull<<60),1}); u64 mask=(1ull<<(k*w))-1;
      A=build<u64,hash<u64>>(1-e,st,[&](u64 key,auto emit){ int c=key>>60; u64 x=key&((1ull<<60)-1); for(u64 r:rows){ if(c==w){ bool ok=true; for(int j=0;j<k&&ok;j++){ int v=0; for(int t=w-1;t>=0;t--) v=v*2+(x>>(k*t+j)&1); int v2=(v*2+(r>>j&1))&((1<<w)-1); if(v2<v) ok=false; } if(!ok) continue; } emit((((x<<k)|r)&mask)|((u64)min(w,c+1)<<60),1); } },[](u64)->i64{return 1;},3000000); return true; } }
  { // rows and columns lexicographically nondecreasing read forwards and nonincreasing read backwards
    static const regex r3("^Number of n ?X ?(\\d+) 0\\.\\.(\\d+) arrays with rows and columns lexicographically nondecreasing read forwards,? and nonincreasing read backwards\\.?$");
    if(regex_search(name,m,r3)){ int k=stoi(m[1]),q=stoi(m[2]); vector<vector<int>> rows; { vector<int> r(k,0); while(true){ rows.push_back(r); int j=k-1; while(j>=0&&r[j]==q) r[j--]=0; if(j<0) break; r[j]++; } } // rows in lexicographic order
      int R=rows.size(); // state = last row + for adjacent columns: 0 equal so far, 1 first difference < and last difference <, 2 last difference >
      auto upd=[&](u64 p,int j,const vector<int>&r)->int{ int f=p>>(2*j)&3; if(r[j]==r[j+1]) return f; if(r[j]<r[j+1]) return 1; return f==0?-1:2; };
      auto next=[&](u64 p,const vector<int>&r,u64&t)->bool{ t=0; for(int j=0;j+1<k;j++){ int f=upd(p,j,r); if(f<0) return false; t|=(u64)f<<(2*j); } return true; };
      vector<pair<u64,i64>> st; for(int i=0;i<R;i++){ u64 t; if(next(0,rows[i],t)) st.push_back({t|((u64)i<<20),1}); }
      A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ int i=key>>20; u64 p=key&((1u<<20)-1); for(int i2=i;i2<R;i2++){ bool ok=true; for(int j=k-1;j>=0;j--) if(rows[i][j]!=rows[i2][j]){ ok=rows[i][j]>rows[i2][j]; break; } if(!ok) continue; u64 t; if(next(p,rows[i2],t)) emit(t|((u64)i2<<20),1); } },[&](u64 key)->i64{ for(int j=0;j+1<k;j++) if((key>>(2*j)&3)==1) return 0; return 1; },400000); return true; } }
  { // first row and first column are zero, steps to the right and downwards lie in 0..m
    static const regex r4("^Number of n ?X ?(\\d+) nonnegative integer arrays with each row and column increasing from zero by ([0-9, or]+)\\.?$");
    if(regex_search(name,m,r4)){ int k=stoi(m[1]); string t=m[2]; int mx=0,cnt=0; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i){ mx=max(mx,stoi(i->str())); cnt++; } if(cnt!=mx+1) return false;
      A=build<u64,hash<u64>>(1,{{0,1}},[&](u64 old,auto emit){ function<void(int,u64,int)> rec=[&](int j,u64 acc,int l){ if(j==k){ emit(acc,1); return; } int o=old>>(5*j)&31; for(int v=max(o,l);v<=min(o,l)+mx;v++) rec(j+1,acc|((u64)v<<(5*j)),v); }; rec(1,0,0); },[](u64)->i64{return 1;},400000); return true; } }
  { // multisets given by multiplicities; only min(c_v,cap) matters: cap 3 for two others, 4 for three others
    static const regex r5("^Number of nondecreasing arrangements of n\\+(\\d+) numbers in 0\\.\\.(\\d+) with each number being the sum mod (\\d+) of (two|three) others\\.?$");
    if(regex_search(name,m,r5)){ int e=stoi(m[1]),q=stoi(m[3]); bool three=m[4]=="three"; if(stoi(m[2])!=q-1) return false; int cap=three?4:3; map<pair<int,int>,i64> W; vector<int> c(q,0);
      while(true){ bool ok=true; for(int x=0;x<q&&ok;x++) if(c[x]){ c[x]--; bool f=false; if(!three){ for(int y=0;y<q&&!f;y++) if(c[y]){ int z=((x-y)%q+q)%q; if(z==y?c[y]>=2:c[z]>=1) f=true; } } else { for(int y=0;y<q&&!f;y++) if(c[y]){ c[y]--; for(int z=y;z<q&&!f;z++) if(c[z]){ c[z]--; int u=(((x-y-z)%q)+2*q)%q; if(c[u]) f=true; c[z]++; } c[y]++; } } c[x]++; ok=f; }
        if(ok){ int S=0,u=0; for(int x:c){ S+=x; u+=x==cap; } W[{S,u}]++; } int j=0; while(j<q&&c[j]==cap) c[j++]=0; if(j==q) break; c[j]++; }
      // x^S/(1-x)^u : wait S steps, then f_u(t)=C(t+u-1,u-1), f_u(t+1)=f_1(t)+...+f_u(t); f_0(t)=[t=0]
      vector<pair<int,i64>> st; for(auto&w:W) st.push_back({w.first.first*100+w.first.second,w.second});
      A=build<int,hash<int>>(-e,st,[&](int key,auto emit){ int S=key/100,u=key%100; if(S) emit((S-1)*100+u,1); else for(int i=1;i<=u;i++) emit(i,1); },[](int key)->i64{ return key<100; },400000); return true; } }
  { // each after the second is one of the preceding w numbers or a sum of two of them; the last one is q; state = the last (at most w) numbers
    static const regex r6("^Number of nondecreasing arrangements of n\\+(\\d+) numbers in 0\\.\\.(\\d+) with the last equal to (\\d+) and each after the second equal to the sum of one or two of the preceding (three|four)\\.?$");
    if(regex_search(name,m,r6)){ int e=stoi(m[1]),q=stoi(m[2]),w=m[4]=="three"?3:4; if(stoi(m[3])!=q) return false; vector<pair<vector<int>,i64>> st; for(int x=0;x<=q;x++) st.push_back({{x},1});
      A=build<vector<int>,VecHash>(1-e,st,[&](const vector<int>&h,auto emit){ for(int v=h.back();v<=q;v++){ bool ok=h.size()==1; for(size_t i=0;i<h.size()&&!ok;i++){ if(h[i]==v) ok=true; for(size_t j=0;j<i&&!ok;j++) if(h[i]+h[j]==v) ok=true; } if(!ok) continue; vector<int> g=h; g.push_back(v); if((int)g.size()>w) g.erase(g.begin()); emit(g,1); } },[&](const vector<int>&h)->i64{ return h.back()==q; },400000); return true; } }
  return false; }
// The same rule as unimodal(), scanned cell by cell (period = k single steps per line). State at phase j: new cells 0..j-1, old cells j..k-1, the old cell j-1 (for the diagonal),
// the flag "the new line already goes down", the phase, and "there is no old line". Flags and values that cannot matter any more are set to 0.
bool unimodalCells(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex rx("^Number of (?:(\\d+) ?X ?n|n ?X ?(\\d+)) 0\\.\\.(\\d+) arrays with ((?:rows|columns|diagonals|antidiagonals)[a-z, ]*)\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool tr=m[1].matched; int k=stoi(tr?m[1]:m[2]),q=stoi(m[3]); if(q>7||k>7||k<2) return false;
  int con[4]={0,0,0,0}; { string t=m[4]; stringstream ss(t); string w; vector<int> pend; while(ss>>w){ while(!w.empty()&&w.back()==',') w.pop_back(); if(w=="and") continue; if(w=="rows") pend.push_back(0); else if(w=="columns") pend.push_back(1); else if(w=="diagonals") pend.push_back(2); else if(w=="antidiagonals") pend.push_back(3); else if(w=="unimodal"||w=="nondecreasing"){ for(int x:pend) con[x]=w=="unimodal"?2:1; pend.clear(); } else return false; } if(!pend.empty()) return false; }
  if(tr) swap(con[0],con[1]); int cr=con[0],cc=con[1],cd=con[2],ca=con[3]; period=k; const int B=6; const u64 RF=1ull<<52,FI=1ull<<53; const int PH=54,X=B*7;
  A=build<u64,hash<u64>>(0,{{FI,1}},[&](u64 key,auto emit){ int j=key>>PH; bool first=key&FI,rf0=key&RF; int left=j?(int)(key>>(B*(j-1))&7):-1; int oj=key>>(B*j)&63, ox=key>>X&63;
      for(int v=0;v<=q;v++){ bool rf=rf0,c=false,d=false,a=false; if(j){ if(cr==1&&v<left) continue; if(cr==2){ if(v>left){ if(rf) continue; } else if(v<left) rf=true; } } if(cr==2&&v==q) rf=true;
        if(!first){ int u=oj&7; if(cc==1&&v<u) continue; if(cc==2){ c=oj>>3&1; if(v>u){ if(c) continue; } else if(v<u) c=true; }
          if(j){ u=ox&7; if(cd==1&&v<u) continue; if(cd==2){ d=ox>>4&1; if(v>u){ if(d) continue; } else if(v<u) d=true; } }
          if(j<k-1){ int o=key>>(B*(j+1))&63; u=o&7; if(ca==1&&v<u) continue; if(ca==2){ a=o>>5&1; if(v>u){ if(a) continue; } else if(v<u) a=true; } } }
        if(v==q) c=d=a=true; if(cc!=2) c=false; if(cd!=2||j==k-1) d=false; if(ca!=2||j==0) a=false;
        u64 t=key&((1ull<<X)-1); t&=~(63ull<<(B*j)); t|=(u64)(v|c<<3|d<<4|a<<5)<<(B*j); // new cell j
        if(j==k-1){ emit(t,1); continue; } // line finished: phase 0, no flags
        if(!first){ if(cd) t|=(u64)(oj&(7|16))<<X; if(j+1<k) t&=~(32ull<<(B*(j+1))); if(!cc&&!cd) t&=~(63ull<<(B*(j+1))); } // old cell j is kept for the diagonal; the antidiagonal flag of old cell j+1 has been used
        if(!cr&&!cc&&0) t&=~0ull; if(cr==2&&rf) t|=RF; if(first) t|=FI; t|=(u64)(j+1)<<PH; emit(t,1); } },
    [&](u64 key)->i64{ return (key>>PH)==0; },3000000);
  return true; }
// nondecreasing sequences over 1..q in which every (no) element divides the sum. State = (last value, set of used values, sum mod lcm(1..q)); divisibility by the used values is decided by the sum mod lcm.
bool divModel(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex rx("^Number of nondecreasing sequences of n 1\\.\\.(\\d+) integers with (every|no) element dividing the sequence sum\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int q=stoi(m[1]); bool every=m[2]=="every"; int L=1; for(int i=1;i<=q;i++) L=lcm(L,i);
  A=build<u64,hash<u64>>(0,{{1ull<<40,1}},[&](u64 key,auto emit){ int l=key>>40,u=key>>20&0xFFFFF,t=key&0xFFFFF; for(int v=l;v<=q;v++) emit((u64)v<<40|(u64)(u|1<<v)<<20|(t+v)%L,1); },[&](u64 key)->i64{ int u=key>>20&0xFFFFF,t=key&0xFFFFF; for(int v=1;v<=q;v++) if(u>>v&1) if((t%v==0)!=every) return 0; return 1; },400000); return true; }
// n X 2 arrays, rows and columns fitted by straight lines, slopes nondecreasing. The slope of row i is d_i=a(i,2)-a(i,1), so d_1<=d_2<=...; the slope of column 2 minus that of column 1 is
// a positive multiple of sum (i-mean)(d_i), which is >= 0 for every nondecreasing d (Chebyshev), so the condition on the columns holds by itself. State = last d; d occurs for q+1-|d| pairs.
bool slopes(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex rx("^Number of n X 2 0\\.\\.(\\d+) arrays with successive rows and columns fitting to straight lines with nondecreasing slope, with a single point array taken as having zero slope\\.?$"); smatch m; if(!regex_search(name,m,rx)) return false; int q=stoi(m[1]);
  A=build<int,hash<int>>(0,{{-q,1}},[&](int d0,auto emit){ for(int d=d0;d<=q;d++) emit(d,q+1-abs(d)); },[](int)->i64{return 1;}); return true; }
// Differences mod q to the right and downwards in a set D, scanned cell by cell; state = phase and frontier (new cells 0..j-1, old cells j..k-1) minus its cell 0 (the rule does not change when a constant is added).
bool modCells(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex r1("^Number of n ?X ?(\\d+) 0\\.\\.(\\d+) arrays with (no entry|entries) increasing mod (\\d+) by ([0-9, or]+) rightwards (?:or|and) downwards, starting with upper left zero\\.?$"); smatch m;
  if(!regex_search(name,m,r1)) return false; int k=stoi(m[1]),q=stoi(m[4]); if(stoi(m[2])!=q-1||q>8) return false; bool no=m[3]=="no entry"; unsigned D=0; { string t=m[5]; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i) D|=1u<<stoi(i->str()); } if(no) D=((1u<<q)-1)&~D;
  period=k; const u64 FI=1ull<<50; A=build<u64,hash<u64>>(0,{{FI,1}},[&](u64 key,auto emit){ int j=key>>54&15; bool first=key&FI; auto c=[&](int i){ return (int)(key>>(3*i)&7); }; for(int v=0;v<q;v++){ if(first&&j==0&&v) continue; if(j&&!(D>>((v-c(j-1)+q)%q)&1)) continue; if(!first&&!(D>>((v-c(j)+q)%q)&1)) continue;
      int s0=j?0:v; u64 t=0; for(int i=0;i<k;i++){ int x=i==j?v:(first&&i>j)?s0:c(i); t|=(u64)((x-s0+q)%q)<<(3*i); } if(j<k-1){ t|=(u64)(j+1)<<54; if(first) t|=FI; } emit(t,1); } },[](u64 key)->i64{ return (key>>50)==0; },400000);
  return true; }
// First row and first column 0, steps 0..mx to the right and downwards, scanned cell by cell (cells 1..k-1 of every row, period k-1). State = phase and frontier (new cells 1..j-1, old cells j..k-1).
bool stepCells(const Spec&s,const string&name,Automaton&A,int&period){
  static const regex r4("^Number of n ?X ?(\\d+) nonnegative integer arrays with each row and column increasing from zero by ([0-9, or]+)\\.?$"); smatch m; if(!regex_search(name,m,r4)) return false; int k=stoi(m[1]); if(k<3||k>9) return false;
  string t=m[2]; int mx=0,cnt=0; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i){ mx=max(mx,stoi(i->str())); cnt++; } if(cnt!=mx+1) return false; period=k-1;
  A=build<u64,hash<u64>>(1,{{0,1}},[&](u64 key,auto emit){ int j=(key>>56)+1; int o=key>>(5*j)&31,l=j>1?(int)(key>>(5*(j-1))&31):0; u64 b=key&((1ull<<56)-1)&~(31ull<<(5*j)); for(int v=max(o,l);v<=min(o,l)+mx;v++) emit(b|(u64)v<<(5*j)|(j<k-1?(u64)j<<56:0),1); },[](u64 key)->i64{ return (key>>56)==0; },1000000); return true; }
int main(int argc,char**argv){ string w=argc>1?argv[1]:""; Model f=w=="unimodal"?Model(unimodal):w=="cells"?Model(unimodalCells):w=="modcells"?Model(modCells):w=="stepcells"?Model(stepCells):w=="misc"?Model(misc):Model([](const Spec&s,const string&n,Automaton&A,int&p){ return divModel(s,n,A,p)||slopes(s,n,A,p); });
  return runAll2(argc-1,argv+1,w=="unimodal"||w=="cells"?"unimodal_lines":"nondecreasing_misc",f); }
