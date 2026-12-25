// tm.hpp - exact proofs of linear recurrences for sequences given by a finite automaton with weights.
//   a(n) = start * M^(n-n0) * fin   for all n >= n0   (M: nonnegative integer matrix, sparse)
// CLAIM  a(n) = c1 a(n-1) + ... + cr a(n-r)  for all n >= N.
// PROOF  Let D = (M^r - c1 M^(r-1) - ... - cr) fin and X_t = M^t D. The defect of the claim at n is e(n) = start*X_{n-r-n0}.
//   (i)  if X_t = 0 for some t, all later defects are 0; the finitely many earlier ones are looked at one by one; or
//   (ii) by Cayley-Hamilton the defects satisfy a recurrence of order d = number of states, so d zeros in a row suffice.
//   All tests "= 0" are exact: they are made modulo enough 61-bit primes that their product exceeds twice a proved bound.
#pragma once
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64; typedef long long i64; typedef unsigned __int128 u128;
struct Automaton { long n0=0; vector<i64> start, fin; vector<vector<pair<int,i64>>> M; size_t size()const{return start.size();} bool overflow=false; };
struct U128Hash{ size_t operator()(const u128&x)const{ u64 a=(u64)x,b=(u64)(x>>64); a^=b*0x9E3779B97F4A7C15ull; a^=a>>29; a*=0xBF58476D1CE4E5B9ull; a^=a>>32; return a; } };
struct VecHash{ template<class T> size_t operator()(const vector<T>&v)const{ u64 h=1469598103934665603ull; for(auto x:v){h^=(u64)x+0x9E3779B97F4A7C15ull; h*=1099511628211ull; h^=h>>29;} return h; } };
// Build by breadth first search. starts: list of (key,weight). next(key, emit) calls emit(key2, weight) for every step n -> n+1.
// fin(key) = number of ways to stop here. n0 = the index n that belongs to zero steps.
template<class K,class H,class Next,class Fin>
Automaton build(long n0,const vector<pair<K,i64>>&starts,Next next,Fin fin,size_t maxStates=3000000){
  Automaton A; A.n0=n0; unordered_map<K,int,H> id; vector<K> keys;
  auto get=[&](const K&k){ auto it=id.find(k); if(it!=id.end()) return it->second; int i=keys.size(); id.emplace(k,i); keys.push_back(k); A.start.push_back(0); return i; };
  for(auto&s:starts) { int i=get(s.first); A.start[i]+=s.second; }
  for(size_t i=0;i<keys.size();i++){ if(keys.size()>maxStates){A.overflow=true; return A;}
    vector<pair<int,i64>> row; K k=keys[i]; next(k,[&](const K&t,i64 w){ if(w) row.push_back({get(t),w}); });
    sort(row.begin(),row.end()); size_t m=0; for(size_t j=0;j<row.size();j++){ if(m&&row[m-1].first==row[j].first) row[m-1].second+=row[j].second; else row[m++]=row[j]; } row.resize(m); A.M.push_back(move(row)); }
  A.fin.resize(keys.size()); for(size_t i=0;i<keys.size();i++) A.fin[i]=fin(keys[i]); return A; }
inline Automaton transposed(const Automaton&A){ Automaton B; B.n0=A.n0; B.start=A.fin; B.fin=A.start; B.M.resize(A.size()); for(size_t i=0;i<A.size();i++) for(auto&e:A.M[i]) B.M[e.first].push_back({(int)i,e.second}); return B; }
inline Automaton trimmed(const Automaton&A){ // keep states that can reach a nonzero fin and be reached from a nonzero start
  size_t d=A.size(); vector<char> ok(d,0),ok2(d,0); { Automaton T=transposed(A); vector<int> q; for(size_t i=0;i<d;i++) if(A.fin[i]){ok[i]=1;q.push_back(i);} while(!q.empty()){int x=q.back();q.pop_back(); for(auto&e:T.M[x]) if(!ok[e.first]){ok[e.first]=1;q.push_back(e.first);} } }
  { vector<int> q; for(size_t i=0;i<d;i++) if(A.start[i]&&ok[i]){ok2[i]=1;q.push_back(i);} while(!q.empty()){int x=q.back();q.pop_back(); for(auto&e:A.M[x]) if(ok[e.first]&&!ok2[e.first]){ok2[e.first]=1;q.push_back(e.first);} } }
  vector<int> nid(d,-1); Automaton B; B.n0=A.n0; for(size_t i=0;i<d;i++) if(ok[i]&&ok2[i]){ nid[i]=B.start.size(); B.start.push_back(A.start[i]); B.fin.push_back(A.fin[i]); }
  B.M.resize(B.start.size()); for(size_t i=0;i<d;i++) if(nid[i]>=0) for(auto&e:A.M[i]) if(nid[e.first]>=0) B.M[nid[i]].push_back({nid[e.first],e.second}); return B; }
inline Automaton lumpRight(const Automaton&A){ // merge states with equal fin and equal total weight into every class (exact partition refinement)
  size_t d=A.size(); vector<int> c(d); { map<i64,int> m; for(size_t i=0;i<d;i++){ auto it=m.emplace(A.fin[i],(int)m.size()).first; c[i]=it->second; } } size_t nc=0; {set<int> s(c.begin(),c.end()); nc=s.size();}
  while(true){ unordered_map<vector<i64>,int,VecHash> m; m.reserve(d*2); vector<int> c2(d); vector<pair<int,i64>> t; vector<i64> sig;
    for(size_t i=0;i<d;i++){ t.clear(); for(auto&e:A.M[i]) t.push_back({c[e.first],e.second}); sort(t.begin(),t.end()); sig.clear(); sig.push_back(c[i]); for(size_t j=0;j<t.size();){ size_t k=j; i64 w=0; while(k<t.size()&&t[k].first==t[j].first) w+=t[k++].second; sig.push_back(t[j].first); sig.push_back(w); j=k; }
      c2[i]=m.emplace(sig,(int)m.size()).first->second; } c.swap(c2); if(m.size()==nc) break; nc=m.size(); }
  Automaton B; B.n0=A.n0; B.start.assign(nc,0); B.fin.assign(nc,0); B.M.resize(nc); vector<char> done(nc,0);
  for(size_t i=0;i<d;i++){ B.start[c[i]]+=A.start[i]; if(!done[c[i]]){ done[c[i]]=1; B.fin[c[i]]=A.fin[i]; map<int,i64> r; for(auto&e:A.M[i]) r[c[e.first]]+=e.second; for(auto&x:r) B.M[c[i]].push_back({x.first,x.second}); } } return B; }
inline Automaton reduced(Automaton A){ A=trimmed(A); while(A.size()){ size_t d=A.size(); A=lumpRight(A); A=transposed(lumpRight(transposed(A))); A=trimmed(A); if(A.size()==d) break; } return A; }
// ---- arithmetic modulo primes
inline u64 mulm(u64 a,u64 b,u64 p){ return (u128)a*b%p; } inline u64 powm(u64 a,u64 e,u64 p){u64 r=1;while(e){if(e&1)r=mulm(r,a,p);a=mulm(a,a,p);e>>=1;}return r;}
inline bool isprime(u64 n){ if(n<2)return false; for(u64 q:{2,3,5,7,11,13,17,19,23,29,31,37}){if(n%q==0)return n==q;} u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(u64 a:{2,3,5,7,11,13,17,19,23,29,31,37}){u64 x=powm(a,d,n); if(x==1||x==n-1)continue; bool c=true; for(int i=1;i<s&&c;i++){x=mulm(x,x,n); if(x==n-1)c=false;} if(c)return false;} return true; }
inline const vector<u64>& primes(size_t k){ static vector<u64> P; static u64 x=(1ull<<61)-1; while(P.size()<k){ while(!isprime(x)) x-=2; P.push_back(x); x-=2; } return P; }
inline u64 strmod(const string&s,u64 p){ u64 r=0; bool neg=false; for(char ch:s){ if(ch=='-'){neg=true;continue;} if(ch=='+')continue; r=(u64)(((u128)r*10+(ch-'0'))%p);} return neg&&r?p-r:r; }
inline long double strlog2(const string&s){ string t; for(char c:s) if(isdigit(c)) t+=c; size_t i=0; while(i<t.size()&&t[i]=='0')i++; t=t.substr(i); if(t.empty()) return -1e18L; long double m=stold(t.substr(0,min<size_t>(18,t.size()))); return log2l(m)+(long double)(t.size()-min<size_t>(18,t.size()))*log2l(10.0L); }
inline vector<u64> termsmod(const Automaton&A,int count,u64 p){ size_t d=A.size(); vector<u64> v(d),w(d),r; for(size_t i=0;i<d;i++) v[i]=(u64)A.fin[i]%p; for(int n=0;n<count;n++){ u128 s=0; for(size_t i=0;i<d;i++) if(A.start[i]) s=(s+(u128)(u64)A.start[i]*v[i])%p; r.push_back((u64)s); for(size_t i=0;i<d;i++){ u128 t=0; for(auto&e:A.M[i]) t=(t+(u128)(u64)e.second*v[e.first])%p; w[i]=(u64)t;} v.swap(w);} return r; }
struct Verdict { string status; string how; long states=0; int primesUsed=0; long failsAt=-1; };
// claim: a(n) = sum c[i] a(n-1-i) for all n >= N (N >= n0 + r is needed for the part proved here; earlier n are checked by the caller on data)
inline Verdict proveRecurrence(const Automaton&A,const vector<string>&c,long N,long maxSteps=4000){
  Verdict V; size_t d=A.size(); V.states=d; int r=c.size(); long t0=N-r-A.n0; if(t0<0) t0=0; if(d==0){V.status="PROVED";V.how="no states: a(n)=0";return V;}
  // upper bounds, in floating point with a separate exponent and a safety margin
  long T=t0+(long)d; bool cut=false; if(T>maxSteps){T=max(t0+50,maxSteps);cut=true;}
  auto run=[&](u64 p,long upto,long&zeroAt,long&badAt,vector<char>*ez){ vector<u64> x(d),y(d),cm(r); for(int i=0;i<r;i++) cm[i]=strmod(c[i],p); vector<u64> f(d); for(size_t i=0;i<d;i++) f[i]=(u64)A.fin[i]%p; x=f;
    auto step=[&](){ for(size_t i=0;i<d;i++){ u128 t=0; for(auto&e:A.M[i]) t=(t+(u128)(u64)e.second*x[e.first])%p; y[i]=(u64)t; } x.swap(y); };
    for(int i=0;i<r;i++){ step(); if(cm[i]) for(size_t j=0;j<d;j++) x[j]=(u64)(((u128)x[j]+(u128)(p-cm[i])*f[j])%p); }
    zeroAt=-1; badAt=-1; for(long t=0;t<=upto;t++){ bool z=true; for(size_t i=0;i<d&&z;i++) if(x[i]) z=false; if(z){zeroAt=t;return;} if(t>=t0){ u128 s=0; for(size_t i=0;i<d;i++) if(A.start[i]) s=(s+(u128)(u64)A.start[i]*x[i])%p; if(s){badAt=t;return;} } if(t<upto) step(); } };
  long z,b; run(primes(1)[0],T,z,b,nullptr); if(b>=0){V.status="FALSE";V.failsAt=b+r+A.n0;V.how="defect is not 0";V.primesUsed=1;return V;}
  if(z<0&&cut){V.status="UNDECIDED";V.how="too many states for the Cayley-Hamilton test";return V;}
  long last=z>=0?max(z,t0):t0+(long)d-1; // needed range of t
  long double bits; { vector<long double> x(d),y(d),f(d); long ex=0; for(size_t i=0;i<d;i++) f[i]=(long double)A.fin[i]; x=f; long fe=0; auto step=[&](){ long double m=0; for(size_t i=0;i<d;i++){ long double t=0; for(auto&e:A.M[i]) t+=(long double)e.second*x[e.first]; y[i]=t; m=max(m,t);} x.swap(y); if(m>1e1000L){ for(auto&q:x) q=ldexpl(q,-3000); ex+=3000; } };
    long double best=0; auto mx=[&](){ long double m=0; for(auto q:x) m=max(m,q); return m>0?log2l(m)+(long double)ex:0.0L; };
    for(int i=0;i<r;i++){ step(); long double lc=strlog2(c[i]); if(lc>-1e17L){ for(size_t j=0;j<d;j++) if(f[j]!=0) x[j]+=expl(min((long double)11000,(log2l(f[j])+lc-(long double)ex))*logl(2.0L)); } } best=mx(); for(long t=0;t<last;t++){ step(); best=max(best,mx()); } long double ss=0; for(auto s:A.start) ss+=(long double)s; bits=best+log2l(max(1.0L,ss))+8; }
  if(!(bits<10000)){ V.status="UNDECIDED"; V.how="numbers too large for the bound"; return V; } // the bound above is clipped at 2^11000
  int K=max(2,(int)ceill(bits/60.99L)+1); V.primesUsed=K; const vector<u64> P=primes(K);
  for(int k=1;k<K;k++){ long z2,b2; run(P[k],last,z2,b2,nullptr); if(b2>=0){V.status="FALSE";V.failsAt=b2+r+A.n0;V.how="defect is not 0";return V;} if(z>=0&&(z2<0||z2>last)){ V.status="UNDECIDED"; V.how="vanishing modulo one prime only"; return V; } }
  V.status="PROVED"; V.how=z>=0?("defect vector is 0 after "+to_string(z)+" steps"):("Cayley-Hamilton: "+to_string(d)+" zero defects in a row"); return V; }

// ---- minimal recurrence of a reduced automaton: Berlekamp-Massey modulo primes, Chinese remainders, then an exact proof.
//      (By Fatou's lemma the minimal recurrence of an integer sequence has integer coefficients.)
inline vector<u64> bm(const vector<u64>&s,u64 p,int&L){ vector<u64> C{1},B{1}; L=0; int m=1; u64 b=1; for(size_t n=0;n<s.size();n++){ u128 d=s[n]; for(int i=1;i<=L&&i<(int)C.size();i++) d=(d+(u128)C[i]*s[n-i])%p; u64 e=(u64)d; if(!e){m++;continue;} vector<u64> T=C; u64 f=mulm(e,powm(b,p-2,p),p); if(C.size()<B.size()+m) C.resize(B.size()+m,0); for(size_t i=0;i<B.size();i++) C[i+m]=(C[i+m]+p-mulm(f,B[i],p))%p; if(2*L<=(int)n){ L=n+1-L; B=T; b=e; m=1; } else m++; } C.resize(L+1,0); return C; }
typedef vector<u64> Big; inline void muladd(Big&x,u64 m,u64 a){ u128 c=a; for(auto&w:x){ c+=(u128)w*m; w=(u64)c; c>>=64; } if(c) x.push_back((u64)c); }
inline u64 modb(const Big&x,u64 p){ u128 r=0; for(int i=(int)x.size()-1;i>=0;i--) r=((r<<64)|x[i])%p; return (u64)r; } // p < 2^61
inline int cmpb(Big a,Big b){ while(a.size()&&!a.back())a.pop_back(); while(b.size()&&!b.back())b.pop_back(); if(a.size()!=b.size()) return a.size()<b.size()?-1:1; for(int i=(int)a.size()-1;i>=0;i--) if(a[i]!=b[i]) return a[i]<b[i]?-1:1; return 0; }
inline Big subb(Big a,const Big&b){ u64 br=0; for(size_t i=0;i<a.size();i++){ u128 y=(u128)(i<b.size()?b[i]:0)+br; if((u128)a[i]>=y){a[i]-=(u64)y;br=0;} else {a[i]=(u64)(((u128)1<<64)+a[i]-y);br=1;} } return a; }
inline string decb(Big x){ string r; while(x.size()&&!x.back())x.pop_back(); if(x.empty()) return "0"; while(!x.empty()){ u128 c=0; const u64 D=1000000000000000000ull; for(int i=(int)x.size()-1;i>=0;i--){ c=(c<<64)|x[i]; x[i]=(u64)(c/D); c%=D; } while(x.size()&&!x.back())x.pop_back(); string t=to_string((u64)c); if(!x.empty()) t=string(18-t.size(),'0')+t; r=t+r; } return r; }
inline void mulbig(Big&P,u64 m){ muladd(P,m,0); }
struct MinRec{ bool ok=false; long L=0,order=0,validFrom=0; vector<string> c; Verdict v; string why; };
inline MinRec minimalRecurrence(const Automaton&A,long hintL){ // hintL: expected number of terms before the recurrence holds (0 = unknown)
  MinRec R; long d=A.size(); if(!d){ R.why="empty"; return R; } long cnt=hintL>0?min(2*d+4,2*hintL+12):2*d+4; if(cnt>9000){R.why="too many states"; return R;}
  vector<Big> x; Big P{1}; int L0=-1; vector<string> last; for(int k=0;k<40;k++){ u64 p=primes(k+1)[k]; int L; auto C=bm(termsmod(A,cnt,p),p,L); if(L0<0){ L0=L; x.assign(L+1,Big{0}); } if(L!=L0){ if(L>L0){ L0=L; x.assign(L+1,Big{0}); P=Big{1}; last.clear(); } else continue; }
    u64 pm=modb(P,p),inv=powm(pm,p-2,p); for(int i=0;i<=L;i++){ u64 t=mulm((C[i]+p-modb(x[i],p))%p,inv,p); Big y=P; muladd(y,t,0); u128 c=0; if(y.size()<x[i].size()) y.resize(x[i].size(),0); for(size_t j=0;j<y.size();j++){ c+=(u128)y[j]+(j<x[i].size()?x[i][j]:0); y[j]=(u64)c; c>>=64; } if(c) y.push_back((u64)c); x[i]=y; } mulbig(P,p);
    vector<string> now; for(int i=1;i<=L;i++){ Big n=subb(P,x[i]); if(cmpb(n,x[i])<0) now.push_back(decb(n)); else { string s=decb(x[i]); now.push_back(s=="0"?s:"-"+s); } } // recurrence a(n)=sum -C[i] a(n-i)
    if(now==last){ long r=now.size(); while(r&&now[r-1]=="0") r--; now.resize(r); R.L=L; R.order=r; R.validFrom=A.n0+L; R.c=now; if(!r){ R.why="finitely many nonzero terms"; return R; } R.v=proveRecurrence(A,now,R.validFrom); R.ok=R.v.status=="PROVED"; R.why=R.v.how; return R; } last=now; }
  R.why="coefficients did not stabilise"; return R; }
// ---- specs written by prep.py:  id|offset|terms,comma,separated|claim;claim;...   claim = N:c1,c2,...,cr[@n=v,n=v...]
struct Claim{ long N; vector<string> c; vector<pair<long,string>> vals; string tag; };
struct Spec{ string id; long offset; vector<string> terms; vector<Claim> claims; };
inline vector<string> splits(const string&s,char ch){ vector<string> r; string t; stringstream ss(s); while(getline(ss,t,ch)) r.push_back(t); return r; }
inline map<string,Spec> loadSpecs(const string&file){ map<string,Spec> R; ifstream f(file); string l; while(getline(f,l)){ auto p=splits(l,'|'); if(p.size()<4) continue; Spec s; s.id=p[0]; s.offset=stol(p[1]); s.terms=splits(p[2],','); for(auto&q:splits(p[3],';')){ Claim c; if(q.rfind("ord:",0)==0){ auto w=splits(q,':'); c.tag="ord"; c.c.clear(); c.N=w.size()>2&&!w[2].empty()?stol(w[2]):LONG_MIN; c.vals.push_back({stol(w[1]),""}); s.claims.push_back(c); continue; } auto h=q.find(':'); c.N=stol(q.substr(0,h)); string rest=q.substr(h+1); auto at=rest.find('@'); if(at!=string::npos){ for(auto&v:splits(rest.substr(at+1),',')){ auto e=v.find('='); c.vals.push_back({stol(v.substr(0,e)),v.substr(e+1)}); } rest=rest.substr(0,at);} c.c=splits(rest,','); s.claims.push_back(c);} R[s.id]=s; } return R; }
// Compare with the OEIS data, then prove every claim. Prints one JSON line. Automaton A must give a(n) for n>=A.n0; A.n0 may be larger than the offset only if small n are degenerate.
inline bool report(const Spec&s,Automaton A,const string&family,ostream&os=cout){
  size_t raw=A.size(); if(A.overflow){ os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"status\":\"TOO_BIG\"}"<<endl; return false; }
  if(const char*dp=getenv("TM_DUMP")){ ofstream o(string(dp)+"/"+s.id+".aut"); o<<A.n0<<" "<<A.size()<<"\n"; for(size_t i=0;i<A.size();i++){ o<<A.start[i]<<" "<<A.fin[i]; for(auto&e:A.M[i]) o<<" "<<e.first<<":"<<e.second; o<<"\n"; } }
  A=reduced(A); int cnt=0,matched=0; long bad=-1; const auto P=primes(2); long upto=s.offset+(long)s.terms.size()-A.n0; if(upto>0&&A.size()){ auto t1=termsmod(A,upto,P[0]),t2=termsmod(A,upto,P[1]); for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<A.n0) continue; cnt++; long j=n-A.n0; if(t1[j]==strmod(s.terms[i],P[0])&&t2[j]==strmod(s.terms[i],P[1])) matched++; else if(bad<0) bad=n; } }
  if(!A.size()) /*size0: no way to finish, so a(n)=0*/ for(size_t i=0;i<s.terms.size();i++){ long n=s.offset+i; if(n<A.n0) continue; cnt++; if(s.terms[i]=="0") matched++; else if(bad<0) bad=n; }
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\""<<family<<"\",\"states_raw\":"<<raw<<",\"states\":"<<A.size()<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<matched; if(bad>=0) os<<",\"first_mismatch\":"<<bad;
  if(matched!=cnt||cnt<4){ os<<",\"status\":\"MODEL_MISMATCH\"}"<<endl; return false; }
  bool all=true; os<<",\"claims\":["; for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; if(c.tag=="ord"){ long want=c.vals[0].first; MinRec R=minimalRecurrence(A,c.N!=LONG_MIN?max(c.N-A.n0,want):0); bool good=R.ok&&R.order==want&&(c.N==LONG_MIN||R.validFrom<=c.N); all&=good; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"type\":\"order\",\"order\":"<<want<<",\"found_order\":"<<R.order<<",\"from\":"<<R.validFrom<<",\"claimed_from\":"<<(c.N==LONG_MIN?-1:c.N)<<",\"status\":\""<<(good?"PROVED":R.ok?"DIFFERENT":"UNDECIDED")<<"\",\"how\":\""<<R.why<<"\",\"primes\":"<<R.v.primesUsed<<",\"recurrence\":["; for(size_t i=0;i<R.c.size();i++) os<<(i?",":"")<<R.c[i]; os<<"]}"; continue; } long r=c.c.size(); Verdict v; bool early=true; long failn=-1;
    for(long n=c.N;n<min(c.N+100000,A.n0+r)&&early;n++){ if(n-r<s.offset||n-s.offset>=(long)s.terms.size()){ early=false; failn=n; break; } for(u64 p:P){ u64 x=strmod(s.terms[n-s.offset],p); for(long i=0;i<r;i++) x=(u64)(((u128)x+(u128)(p-strmod(c.c[i],p))*strmod(s.terms[n-1-i-s.offset],p))%p); if(x){early=false;failn=n;} } }
    if(!early){ v.status="FALSE"; v.how="early terms do not satisfy the claim"; v.failsAt=failn; } else v=proveRecurrence(A,c.c,c.N);
    if(v.status=="PROVED") for(auto&q:c.vals){ long i=q.first-s.offset; bool ok=i>=0&&i<(long)s.terms.size()&&s.terms[i]==q.second; if(!ok){ v.status=(i>=0&&i<(long)s.terms.size())?"FALSE":"UNDECIDED"; v.how="initial value"; v.failsAt=q.first; break; } }
    all&=v.status=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<v.status<<"\",\"how\":\""<<v.how<<"\",\"primes\":"<<v.primesUsed; if(v.failsAt>=0) os<<",\"fails_at\":"<<v.failsAt; os<<"}"; }
  os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; return all; }
// ---- driver: one forked child per sequence with its own time and memory limit; results are appended as JSON lines.
#include <sys/wait.h>
#include <sys/resource.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
// usage of the resulting program:  prog SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
// model(spec, name, A) fills the automaton and returns true, or returns false if it does not understand the name.
inline int runAll(int argc,char**argv,const string&family,function<bool(const Spec&,const string&,Automaton&)> model){
  if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids]\n"; return 1; }
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]);
  set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,l.find('"',p+6)-p-6)); } }
  int fd=open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; nice(10);
  auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||(WIFEXITED(st)&&WEXITSTATUS(st)>10)){ put("{\"id\":\""+id+"\",\"family\":\""+family+"\",\"status\":\""+(WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH")+"\"}\n"); tally["timeout/crash"]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if(done.count(nm.first)||!specs.count(nm.first)) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); ostringstream os; int rc=2; try{ Automaton A; const Spec&s=specs[nm.first]; if(model(s,nm.second,A)) rc=report(s,A,family,os)?0:1; else os<<"{\"id\":\""<<nm.first<<"\",\"family\":\""<<family<<"\",\"status\":\"NO_MODEL\"}\n"; }catch(...){ _exit(77);} put(os.str()); _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }
