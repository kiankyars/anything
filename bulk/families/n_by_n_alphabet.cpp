// Slice n_by_n_alphabet.  PART A: transfer matrices (fixed width or alphabet, length n).  PART B: arrays of a fixed number of elements, entries 0..n or -n..n (quasi-polynomials), proof in METHOD.md.
// usage: prog A|B slice.txt slice.names out.jsonl limit_seconds jobs [A-numbers...]   (A = transfer matrices, B = quasi-polynomials)
#include "../tm.hpp"
// PART B: arrays of a fixed number k of integers in 0..n or -n..n.  a(n) is a quasi-polynomial; METHOD.md proves that D(E) a = 0 for the polynomial D computed here.
// Then a claim C(E) a = 0 needs only deg(D/gcd(C,D)) consecutive zero defects, computed exactly (128 bit) from the model.
typedef __int128 i128; typedef vector<int> Row;
struct Model{ int k=0; bool neg=true; int nStart=1; int dim=0; int lat=1; vector<Row> normals; vector<Row> fixedRows; // fixedRows: equations that always hold
  bool tu=false; vector<Model> parts; function<i128(int)> eval; string fam; double cost=0; };
// exponent (largest invariant factor) of Z^r / A Z^k for r independent integer rows; 0 if the rows are dependent
static long exponentOf(vector<vector<long>> a){ int r=a.size(); if(!r) return 1; int k=a[0].size(); long last=1; for(int t=0;t<r;t++){ while(true){ int pi=-1,pj=-1; long best=0; for(int i=t;i<r;i++) for(int j=t;j<k;j++) if(a[i][j]&&(best==0||labs(a[i][j])<best)){best=labs(a[i][j]);pi=i;pj=j;} if(pi<0) return 0; swap(a[t],a[pi]); for(int i=0;i<r;i++) swap(a[i][t],a[i][pj]); long p=a[t][t]; bool again=false;
      for(int i=t+1;i<r;i++) if(a[i][t]){ long q=a[i][t]/p; for(int j=t;j<k;j++) a[i][j]-=q*a[t][j]; if(a[i][t]) again=true; } for(int j=t+1;j<k;j++) if(a[t][j]){ long q=a[t][j]/p; for(int i=t;i<r;i++) a[i][j]-=q*a[i][t]; if(a[t][j]) again=true; } if(again) continue;
      bool divs=true; for(int i=t+1;i<r&&divs;i++) for(int j=t+1;j<k;j++) if(a[i][j]%p){ for(int jj=t;jj<k;jj++) a[t][jj]+=a[i][jj]; divs=false; break; } if(divs) break; } last=labs(a[t][t]); } return last; }
static int phi(int m){ int r=m; for(int p=2;p<=m;p++) if(m%p==0){ r-=r/p; while(m%p==0) m/=p; } return r; }
// multiplicity of the primitive m-th roots of unity in D: m -> mult
static map<int,int> boundD(const Model&M){ map<int,int> D; if(!M.parts.empty()){ for(auto&P:M.parts) for(auto&x:boundD(P)) D[x.first]=max(D[x.first],x.second); return D; } int k=M.k,f=M.fixedRows.size(),d=k-f; D[1]=d+1; if(M.tu&&M.lat==1) return D; if(M.tu){ for(int m=1;m<=M.lat;m++) if(M.lat%m==0) D[m]=d+1; return D; }
  set<Row> S; for(auto r:M.normals){ int g=0; for(int x:r) g=__gcd(g,abs(x)); if(!g) continue; auto it=find_if(r.begin(),r.end(),[](int x){return x!=0;}); if(*it<0) for(int&x:r) x=-x; S.insert(r); } vector<Row> V(S.begin(),S.end()); vector<vector<long>> cur; for(auto&r:M.fixedRows) cur.push_back(vector<long>(r.begin(),r.end()));
  vector<set<long>> E(d+1); function<void(size_t,int)> go=[&](size_t i,int c){ long e=exponentOf(cur); if(!e) return; E[c].insert(e); if(c==d) return; for(size_t j=i;j<V.size();j++){ cur.push_back(vector<long>(V[j].begin(),V[j].end())); go(j+1,c+1); cur.pop_back(); } }; go(0,0);
  for(int c=0;c<=d;c++) for(long e0:E[c]){ long e=e0*M.lat; int j=M.lat>1?d:d-c; for(long m=1;m<=e;m++) if(e%m==0) D[m]=max(D[m],j+1); } return D; } // individual flats, no lcm: local formula of Berline-Vergne/McMullen, see METHOD.md
static vector<i128> cyclo(int m){ static map<int,vector<i128>> C; auto it=C.find(m); if(it!=C.end()) return it->second; vector<i128> a(m+1,0); a[m]=1; a[0]=-1; for(int d=1;d<m;d++) if(m%d==0){ auto b=cyclo(d); int db=b.size()-1; vector<i128> q(a.size()-db,0); for(int i=(int)a.size()-1;i>=db;i--){ i128 t=a[i]; q[i-db]=t; for(int j=0;j<=db;j++) a[i-db+j]-=t*b[j]; } a=q; } return C[m]=a; }
static int multIn(vector<i128> a,int m,int maxm){ auto b=cyclo(m); int db=b.size()-1,c=0; while(c<maxm&&(int)a.size()>db){ vector<i128> r=a,q(a.size()-db,0); for(int i=(int)r.size()-1;i>=db;i--){ i128 t=r[i]; q[i-db]=t; for(int j=0;j<=db;j++) r[i-db+j]-=t*b[j]; } for(int i=0;i<db;i++) if(r[i]!=0) return c; a=q; c++; } return c; }
static i128 s2i(const string&s){ i128 r=0; bool n=false; for(char c:s) if(c=='-') n=true; else if(isdigit(c)) r=r*10+(c-'0'); return n?-r:r; }
static bool reportB(const Spec&s,const Model&M,ostream&os,bool plan){ auto D=boundD(M); long degD=0; for(auto&x:D) degD+=(long)x.second*phi(x.first);
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\"n_by_n_alphabet/"<<M.fam<<"\",\"method\":\"Ehrhart quasi-polynomial, D(E)a=0 with D=prod Phi_m^mult (McMullen index bound), see METHOD.md\",\"k\":"<<M.k<<",\"deg_D\":"<<degD<<",\"D\":\""; for(auto&x:D) os<<x.first<<"^"<<x.second<<" "; os<<"\"";
  vector<i128> val; vector<char> have; auto a=[&](long n)->i128{ if((long)val.size()<=n){val.resize(n+1);have.resize(n+1,0);} if(!have[n]){val[n]=M.eval(n);have[n]=1;} return val[n]; };
  if(plan){ for(auto&c:s.claims){ int r=c.c.size(); vector<i128> C(r+1); C[r]=1; for(int i=0;i<r;i++) C[r-1-i]=-s2i(c.c[i]); long need=0; for(auto&x:D) need+=(long)phi(x.first)*(x.second-multIn(C,x.first,x.second)); os<<",\"need\":"<<need<<",\"nmax\":"<<max(c.N,(long)M.nStart+r)+need-1; } os<<"}\n"; return true; }
  int cnt=0,ok=0; long bad=-1; for(size_t i=0;i<s.terms.size()&&i<6&&bad<0;i++) if(a(s.offset+i)!=s2i(s.terms[i])) bad=s.offset+i;
  vector<string> cl; bool all=true; long top=0; int best=-1; if(bad<0) for(size_t q=0;q<s.claims.size();q++){ auto&c=s.claims[q]; int r=c.c.size(); vector<i128> C(r+1),cc(r); C[r]=1; for(int i=0;i<r;i++){ cc[i]=s2i(c.c[i]); C[r-1-i]=-cc[i]; } long need=0; for(auto&x:D) need+=(long)phi(x.first)*(x.second-multIn(C,x.first,x.second)); long n1=max(c.N,(long)M.nStart+r); long fail=-1;
    for(long n=c.N;n<=n1+need-1&&fail<0;n++){ if(n-r<s.offset){fail=n;break;} i128 t=a(n); for(int i=0;i<r;i++) t-=cc[i]*a(n-1-i); if(t!=0) fail=n; } for(auto&v:c.vals) if(fail<0&&a(v.first)!=s2i(v.second)) fail=v.first;
    all&=fail<0; if(fail<0&&best<0){best=q; top=max(n1+need-1,c.N-1);} ostringstream o; o<<"{\"claim\":"<<q<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<(fail<0?"PROVED":"FALSE")<<"\",\"how\":\"zero defects for n="<<c.N<<".."<<n1+need-1<<"\",\"zeros_needed\":"<<need; if(fail>=0) o<<",\"fails_at\":"<<fail; o<<"}"; cl.push_back(o.str()); }
  long direct=0; for(long i=0;i<(long)s.terms.size()&&bad<0;i++){ long n=s.offset+i; cnt++; if(best>=0&&n>top&&(n>=(long)val.size()||!have[n])){ auto&c=s.claims[best]; i128 t=0; for(size_t j=0;j<c.c.size();j++) t+=s2i(c.c[j])*a(n-1-(long)j); if((long)val.size()<=n){val.resize(n+1);have.resize(n+1,0);} val[n]=t; have[n]=1; } else direct++; if(a(n)==s2i(s.terms[i])) ok++; else bad=n; }
  os<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<ok<<",\"terms_counted_directly\":"<<direct; if(bad>=0||cnt<4){ os<<",\"first_mismatch\":"<<bad<<",\"status\":\"MODEL_MISMATCH\"}"<<endl; return false; }
  os<<",\"claims\":["; for(size_t q=0;q<cl.size();q++) os<<(q?",":"")<<cl[q]; os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}"<<endl; return all; }
// ---- generic counting. ok(p,have,n): p[0] is the new element, p[-1],p[-2].. the previous ones (have of them). weight(i,y): the total weight must be 0 if sum.
struct Scan{ int k,w; bool neg,sum; function<bool(const int*,int,int)> ok; function<long(int,int,int)> wt; function<bool(const int*,int)> fin; };
struct Dfs{ const Scan&S; int n,lo; int x[16]; i128 total=0; void go(int i,long s){ if(i==S.k){ if((!S.sum||s==0)&&(!S.fin||S.fin(x,n))) total++; return; }
    if(S.sum&&!S.wt){ long rem=(long)(S.k-1-i)*n; int a=max<long>(lo,-s-rem),b=min<long>(n,-s+(S.neg?rem:0)); for(int y=a;y<=b;y++){ x[i]=y; if(S.ok(x+i,i,n)) go(i+1,s+y); } return; }
    for(int y=lo;y<=n;y++){ x[i]=y; if(S.ok(x+i,i,n)) go(i+1,S.sum?s+(S.wt?S.wt(i,y,n):y):0); } } };
static i128 dfsCount(const Scan&S,int n){ Dfs d{S,n,S.neg?-n:0}; d.go(0,0); return d.total; }
static i128 dpCount(const Scan&S,int n){ int lo=S.neg?-n:0,B=n-lo+1; long W=1; for(int i=0;i<S.w;i++) W*=B; vector<long> mn(S.k+1,0),mx(S.k+1,0); if(S.sum) for(int i=S.k-1;i>=0;i--){ long a=LONG_MAX,b=LONG_MIN; for(int y=lo;y<=n;y++){ long t=S.wt?S.wt(i,y,n):y; a=min(a,t); b=max(b,t);} mn[i]=mn[i+1]+a; mx[i]=mx[i+1]+b; } // remaining weights
  vector<long> pmn(S.k+1,0),pmx(S.k+1,0); for(int i=0;i<S.k;i++){ pmn[i+1]=pmn[i]+(mn[i]-mn[i+1]); pmx[i+1]=pmx[i]+(mx[i]-mx[i+1]); }
  auto lower=[&](int i){return max(pmn[i],-mx[i]);}; auto upper=[&](int i){return min(pmx[i],-mn[i]);};
  vector<u128> f(1,1); long flo=0,fhi=0; long Wc=1; for(int i=0;i<S.k;i++){ int h=min(i,S.w); long glo=lower(i+1),ghi=upper(i+1); if(glo>ghi) return 0; int h2=min(i+1,S.w); long W2=1; for(int j=0;j<h2;j++) W2*=B; vector<u128> g(W2*(ghi-glo+1),0); int buf[8]; long SR=fhi-flo+1,SR2=ghi-glo+1;
    for(long st=0;st<Wc;st++){ long t=st; for(int j=0;j<h;j++){ buf[h-1-j]=(int)(t%B)+lo; t/=B; } const u128*src=&f[st*SR]; for(int y=lo;y<=n;y++){ buf[h]=y; if(!S.ok(buf+h,h,n)) continue; long st2=h2>h?st*B+(y-lo):(S.w?((st*B)%W2+(y-lo)):0); long wy=S.sum?(S.wt?S.wt(i,y,n):y):0; u128*dst=&g[st2*SR2]; long a=max(flo,glo-wy),b=min(fhi,ghi-wy); for(long s=a;s<=b;s++) dst[s+wy-glo]+=src[s-flo]; } }
    f.swap(g); flo=glo; fhi=ghi; Wc=W2; } i128 r=0; for(long st=0;st<Wc;st++) if(0>=flo&&0<=fhi) r+=(i128)f[st*(fhi-flo+1)+(0-flo)]; return r; }
static function<i128(int)> counter(Scan S){ return [S](int n)->i128{ double B=S.neg?2*n+1:n+1; double cd=pow(B,S.k-(S.sum&&!S.wt?1:0))*3, cp=pow(B,S.w+1)*(S.sum?B*S.k*0.6*(S.wt?3:1):1)*S.k*0.5+1000; if(S.fin||cd<cp) return dfsCount(S,n); return dpCount(S,n); }; }
static Row unit(int k,int i,int c=1){ Row r(k,0); r[i]=c; return r; }
static Row diffRow(int k,int i,int t){ Row r(k,0); long c=1; for(int j=0;j<=t;j++){ r[i+t-j]=(j&1)?-c:c; c=c*(t-j)/(j+1); } return r; } // t-th difference x_{i+t}-...
static void boxRows(Model&M){ for(int i=0;i<M.k;i++) M.normals.push_back(unit(M.k,i)); }
static void diffRows(Model&M,int t){ for(int i=0;i+t<M.k;i++) M.normals.push_back(diffRow(M.k,i,t)); }
static long dif(const int*p,int t){ long c=1,s=0; for(int j=0;j<=t;j++){ s+=(j&1)?-c*p[-j]:c*p[-j]; c=c*(t-j)/(j+1); } return s; }
static bool modelB(const string&name,Model&M);
// Models of PART B: every rule is a Boolean combination of homogeneous linear conditions L(x) (<,<=,=,!=) b*n; the rows L are listed in M.normals.
static bool modelB(const string&name,Model&M){ smatch m; Scan S; S.w=1; S.sum=false; S.neg=true;
  // B1 order rules on 0..n arrays: only comparisons of neighbours, all rows are x_i or x_i-x_j: totally unimodular.
  static const regex r1("^Number of 0\\.\\.n arrays x\\(0\\.\\.(\\d+)\\) of (\\d+) elements without any (.*)\\.$");
  if(regex_search(name,m,r1)){ int k=stoi(m[2]); if(stoi(m[1])!=k-1) return false; string t=m[3]; int kind; if(t=="two consecutive increases") kind=1; else if(t=="two consecutive increases or two consecutive decreases") kind=2; else if(t=="interior element greater than both neighbors") kind=3; else if(t=="interior element greater than both neighbors or less than both neighbors") kind=4; else return false;
    S.k=k; S.w=2; S.neg=false; S.ok=[kind](const int*p,int h,int){ if(h<2) return true; int a=p[-2],b=p[-1],c=p[0]; if(kind==1) return !(a<b&&b<c); if(kind==2) return !((a<b&&b<c)||(a>b&&b>c)); if(kind==3) return !(b>a&&b>c); return !((b>a&&b>c)||(b<a&&b<c)); };
    M.k=k; M.neg=false; M.tu=true; M.fam="order"; M.eval=counter(S); return true; }
  // B2 zero-sum -n..n arrays with a local rule
  static const regex r2("^Number of -n\\.\\.n arrays x\\(0\\.\\.(\\d+)\\) of (\\d+) elements with zero sum,? and (.*)\\.$"), r2b("^Number of zero-sum -n\\.\\.n arrays of (\\d+) elements with (.*) also in -n\\.\\.n\\.$"), r2c("^Number of arrays of (\\d+) integers in -n\\.\\.n with sum zero and (.*)\\.$"), r2d("^Number of -n\\.\\.n arrays of (\\d+) elements with (.*) also in -n\\.\\.n\\.$");
  auto zero=[&](int k){ S.k=k; S.sum=true; M.k=k; M.fixedRows={Row(k,1)}; boxRows(M); };
  if(regex_search(name,m,r2)){ int k=stoi(m[2]); if(stoi(m[1])!=k-1) return false; string t=m[3]; zero(k); M.fam="zero-sum rule";
    if(t=="no two neighbors equal"){ diffRows(M,1); S.ok=[](const int*p,int h,int){return h<1||p[0]!=p[-1];}; }
    else if(t=="no two neighbors summing to zero"){ M.tu=true; S.ok=[](const int*p,int h,int){return h<1||p[0]+p[-1]!=0;}; } // rows are 0/1 with consecutive ones: totally unimodular
    else if(t=="no two or three adjacent elements summing to zero"){ M.tu=true; S.w=2; S.ok=[](const int*p,int h,int){return (h<1||p[0]+p[-1]!=0)&&(h<2||p[0]+p[-1]+p[-2]!=0);}; }
    else if(t=="nonzero first and second differences"){ diffRows(M,1); diffRows(M,2); S.w=2; S.ok=[](const int*p,int h,int){return (h<1||dif(p,1))&&(h<2||dif(p,2));}; }
    else if(t=="nonzero second differences"){ diffRows(M,2); S.w=2; S.ok=[](const int*p,int h,int){return h<2||p[0]-2*p[-1]+p[-2]!=0;}; }
    else if(t=="nonzero second and third differences"){ diffRows(M,2); diffRows(M,3); S.w=3; S.ok=[](const int*p,int h,int){return (h<2||dif(p,2))&&(h<3||dif(p,3));}; }
    else if(t=="adjacent elements not both strictly positive and not both strictly negative"){ M.tu=true; S.ok=[](const int*p,int h,int){return h<1||!((p[0]>0&&p[-1]>0)||(p[0]<0&&p[-1]<0));}; }
    else if(t=="no two consecutive zero elements"){ M.tu=true; S.ok=[](const int*p,int h,int){return h<1||p[0]||p[-1];}; }
    else if(t=="adjacent elements not equal modulo three (with -1 modulo 3 = 2)"){ M.tu=true; M.lat=3; S.ok=[](const int*p,int h,int){return h<1||(p[0]-p[-1])%3!=0;}; } // rule depends on x mod 3: points of cosets of 3Z^k
    else return false; M.eval=counter(S); return true; }
  auto within=[&](int t){ for(int d=1;d<=t;d++) diffRows(M,d); S.w=t; S.ok=[t](const int*p,int h,int n){ for(int d=1;d<=min(t,h);d++) if(labs(dif(p,d))>n) return false; return true; }; };
  auto ord=[](const string&t){ return t=="adjacent element differences"?1:t=="first and second differences"?2:(t=="first, second and third differences"||t=="first through third differences")?3:t=="first through fourth differences"?4:0; };
  if(regex_search(name,m,r2b)){ int k=stoi(m[1]),t=ord(m[2]); if(!t) return false; zero(k); within(t); M.fam="zero-sum differences"; M.eval=counter(S); return true; }
  if(regex_search(name,m,r2d)){ int k=stoi(m[1]),t=ord(m[2]); if(!t) return false; S.k=k; M.k=k; boxRows(M); within(t); M.tu=t==1; M.fam="differences"; M.eval=counter(S); return true; }
  if(regex_search(name,m,r2c)){ int k=stoi(m[1]); string t=m[2]; zero(k); M.fam="zero-sum integers";
    if(t=="adjacent elements differing in absolute value"){ diffRows(M,1); for(int i=0;i+1<k;i++){ Row r(k,0); r[i]=r[i+1]=1; M.normals.push_back(r); } S.ok=[](const int*p,int h,int){return h<1||abs(p[0])!=abs(p[-1]);}; }
    else if(t=="the sum of every adjacent pair being odd"){ M.tu=true; M.lat=2; S.ok=[](const int*p,int h,int){return h<1||((p[0]+p[-1])&1);}; }
    else if(t=="equal numbers of elements greater than zero and less than zero"){ M.tu=true; int kk=k; S.ok=[](const int*,int,int){return true;}; S.wt=[kk](int,int y,int n)->long{ return y+(long)(kk*n+1)*((y>0)-(y<0)); }; } // |sum y| <= k n, so the weight is 0 iff both sums are 0
    else return false; M.eval=counter(S); return true; }
  // B3 all differences of orders 0..k-1 nonzero, sum free / zero / nonzero
  static const regex r3("^Number of -n\\.\\.n arrays x\\(0\\.\\.(\\d+)\\) of (\\d+) elements with (nonzero sum and with zero through (\\d+) differences all nonzero|sum zero and with zeroth through (\\d+)(?:st|nd|rd|th) differences all nonzero|zeroth through (\\d+)(?:st|nd|rd|th) differences all nonzero)\\.$");
  if(regex_search(name,m,r3)){ int k=stoi(m[2]); int t=stoi(m[4].matched?m[4]:m[5].matched?m[5]:m[6]); int type=m[4].matched?1:m[5].matched?2:0; if(t!=k-1) return false;
    if(type==2) zero(k); else { S.k=k; M.k=k; boxRows(M); if(type==1) M.normals.push_back(Row(k,1)); } for(int d=1;d<=t;d++) diffRows(M,d); S.w=min(t,7); S.ok=[t](const int*p,int h,int){ for(int d=0;d<=min(t,h);d++) if(!dif(p,d)) return false; return true; };
    if(type==1) S.fin=[k](const int*x,int){ long s=0; for(int i=0;i<k;i++) s+=x[i]; return s!=0; }; M.fam="all differences nonzero"; M.eval=[S](int n){return dfsCount(S,n);}; return true; }
  // B4 0..n arrays with zero t-th differences: x is determined by its first t elements y; every x_i is an integer combination of y. Rows in the k variables with the difference equations fixed.
  static const regex r4("^Number of 0\\.\\.n arrays x\\(0\\.\\.(\\d+)\\) of (\\d+) elements with zero (\\d+)(?:st|nd|rd|th) differences?\\.$");
  if(regex_search(name,m,r4)){ int k=stoi(m[2]),t=stoi(m[3]); if(stoi(m[1])!=k-1||t>=k) return false; M.k=t; M.neg=false; M.fam="zero t-th differences"; // variables = first t elements; the lattice of solutions is Z^t because the t-th difference has leading coefficient 1
    vector<Row> X; for(int i=0;i<k;i++){ if(i<t){ X.push_back(unit(t,i)); continue; } Row r(t,0); Row d=diffRow(t+1,0,t); for(int j=0;j<t;j++) for(int v=0;v<t;v++) r[v]-=d[j]*X[i-t+j][v]; X.push_back(r); } M.normals=X;
    if(k==t+1){ Row d=diffRow(k,0,t); S.k=k; S.w=0; S.neg=false; S.sum=true; S.wt=[d](int i,int y,int){return (long)d[i]*y;}; S.ok=[](const int*,int,int){return true;}; M.eval=[S](int n){return dpCount(S,n);}; }
    else M.eval=[k,t](int n)->i128{ // choose y_0..y_{t-1}; the others follow
      vector<long> x(k); i128 c=0; Row d=diffRow(t+1,0,t); function<void(int)> go=[&](int i){ if(i==t-1){ // last free element: x_j = A_j + B_j*y with 0<=x_j<=n gives an interval of y
            long lo=0,hi=n; vector<long> A(k),B(k); for(int j=0;j<t-1;j++){A[j]=x[j];B[j]=0;} A[t-1]=0;B[t-1]=1; for(int j=t;j<k;j++){ A[j]=B[j]=0; for(int v=0;v<t;v++){ A[j]-=d[v]*A[j-t+v]; B[j]-=d[v]*B[j-t+v]; } long a=A[j],b=B[j]; if(b==0){ if(a<0||a>n) return; continue; } auto fl=[](long p,long q){ long r=p/q; if(p%q!=0&&((p<0)!=(q<0))) r--; return r; }; if(b>0){ lo=max(lo,-fl(a,b)); hi=min(hi,fl(n-a,b)); } else { hi=min(hi,fl(a,-b)); lo=max(lo,-fl(n-a,-b)); } } if(hi>=lo) c+=hi-lo+1; return; } for(int y=0;y<=n;y++){ x[i]=y; go(i+1); } }; go(0); return c; };
    return true; }
  // B5 "each no smaller than the sum of its (w) previous elements modulo (n+1)": homogeneous in N=n+1: 0<=x_i<=N-1, S-tN with t=floor(S/N). Quasi-polynomial in N for N>=1, i.e. n>=0.
  static const regex r5("^Number of 0\\.\\.n arrays x\\(0\\.\\.(\\d+)\\) of (\\d+) elements with each no smaller than the sum of its (?:(two|three|four) )?previous (?:elements|neighbors) modulo \\(n\\+1\\)\\.$");
  if(regex_search(name,m,r5)){ int k=stoi(m[2]); if(stoi(m[1])!=k-1) return false; int w=!m[3].matched?k:m[3]=="two"?2:m[3]=="three"?3:4; M.k=k; M.neg=false; M.nStart=0; M.fam="sum modulo n+1"; boxRows(M);
    for(int i=1;i<k;i++){ Row r(k,0),q(k,0); for(int j=max(0,i-w);j<i;j++) r[j]=q[j]=1; q[i]=-1; M.normals.push_back(r); M.normals.push_back(q); }
    if(w>=k-1) M.eval=[k](int n)->i128{ int N=n+1; vector<i128> f(N,0); for(int y=0;y<N;y++) f[y]=1; for(int i=1;i<k;i++){ vector<i128> g(N,0); for(int s=0;s<N;s++) if(f[s]) for(int y=s;y<N;y++) g[(s+y)%N]+=f[s]; f=g; } i128 r=0; for(auto x:f) r+=x; return r; };
    else { S.k=k; S.w=w; S.neg=false; S.ok=[w](const int*p,int h,int n){ long s=0; for(int j=1;j<=min(w,h);j++) s+=p[-j]; return p[0]>=s%(n+1); }; M.eval=[S](int n){return dpCount(S,n);}; } return true; }
  // B6 necklaces: Burnside. fix(g) = arrays constant on the cycles of g: one variable per cycle, weight = cycle length, the rule read around the circle. a(n)=sum_g fix(g)/|G|.
  static const regex r6("^Number of (\\d+)-bead necklaces labeled with numbers -n\\.\\.n (not allowing|allowing) reversal, with sum zero( with no three beads in a row equal| and first differences in -n\\.\\.n| and first and second differences in -n\\.\\.n)?\\.$");
  if(regex_search(name,m,r6)){ int k=stoi(m[1]); bool rev=m[2]=="allowing"; string t=m[3]; int type=t==""?0:t.find("three")!=string::npos?1:t.find("second")!=string::npos?3:2;
    struct Part{ int o; vector<int> orb; Row w; vector<vector<vector<int>>> chk; i128 mult; }; vector<Part> parts; map<vector<int>,int> seen; // equal orbit patterns are counted once
    for(int g=0;g<(rev?2*k:k);g++){ vector<int> orb(k,-1); int o=0; for(int i=0;i<k;i++) if(orb[i]<0){ int j=i; while(orb[j]<0){ orb[j]=o; j=g<k?(j+g)%k:((g-k-j)%k+k)%k; } o++; } if(seen.count(orb)){ parts[seen[orb]].mult++; continue; } seen[orb]=parts.size(); Part P; P.o=o; P.orb=orb; P.mult=1; P.w.assign(o,0); for(int i=0;i<k;i++) P.w[orb[i]]++;
      P.chk.resize(o); Model Q; Q.k=o; int gg=0; for(int x:P.w) gg=__gcd(gg,x); Row fr=P.w; for(int&x:fr) x/=gg; Q.fixedRows={fr}; boxRows(Q); auto add=[&](Row pos,bool norm){ int mx=0; for(int j:pos) mx=max(mx,orb[j]); P.chk[mx].push_back(pos); (void)norm; };
      for(int i=0;i<k;i++){ int i1=(i+1)%k,i2=(i+2)%k; if(type){ Row r(o,0); r[orb[i]]--; r[orb[i1]]++; Q.normals.push_back(r); } if(type==1) add({i,i1,i2},true); if(type>=2) add({i,i1},true); if(type==3){ add({i,i1,i2},true); Row r(o,0); r[orb[i]]++; r[orb[i1]]-=2; r[orb[i2]]++; Q.normals.push_back(r); } }
      parts.push_back(P); M.parts.push_back(Q); }
    int G=rev?2*k:k; M.k=k; M.fam="necklaces (Burnside)"; M.eval=[parts,type,G](int n)->i128{ i128 tot=0; for(auto&P:parts){ int y[16]; i128 c=0; vector<long> rem(P.o+1,0); for(int j=P.o-1;j>=0;j--) rem[j]=rem[j+1]+(long)P.w[j]*n; auto good=[&](int j){ for(auto&q:P.chk[j]){ int a=y[P.orb[q[0]]],b=y[P.orb[q[1]]]; if(q.size()==2){ if(abs(a-b)>n) return false; } else { int d=y[P.orb[q[2]]]; if(type==1){ if(a==b&&b==d) return false; } else if(abs(a-2*b+d)>n) return false; } } return true; };
        auto go=[&](auto&&self,int j,long s)->void{ if(j==P.o){ if(s==0) c++; return; } if(j==P.o-1){ if(s%P.w[j]) return; long v=-s/P.w[j]; if(labs(v)>n) return; y[j]=v; if(good(j)) c++; return; } for(int v=-n;v<=n;v++){ long s2=s+(long)P.w[j]*v; if(labs(s2)>rem[j+1]) continue; y[j]=v; if(good(j)) self(self,j+1,s2); } }; go(go,0,0); tot+=c*P.mult; } if(tot%G!=0) return -1; return tot/G; }; return true; }
  return false; }
inline int mainB(int argc,char**argv){ if(argc<6){ cerr<<"args: B slice.txt slice.names out.jsonl limit jobs [ids | plan]\n"; return 1; } auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; bool plan=false; for(int i=6;i<argc;i++) if(string(argv[i])=="plan") plan=true; else only.insert(argv[i]); set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,7)); } }
  int fd=plan?1:open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; nice(10); auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||WEXITSTATUS(st)>10){ string w=WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH"; put("{\"id\":\""+id+"\",\"family\":\"n_by_n_alphabet/ehrhart\",\"status\":\""+w+"\"}\n"); tally[w]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if((!plan&&done.count(nm.first))||!specs.count(nm.first)) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); ostringstream os; int rc=2; try{ Model M; if(modelB(nm.second,M)) rc=reportB(specs[nm.first],M,os,plan)?0:1; else if(!plan) os<<"{\"id\":\""<<nm.first<<"\",\"family\":\"n_by_n_alphabet\",\"status\":\"NO_MODEL\"}\n"; }catch(...){ _exit(77);} put(os.str()); _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }
// ---- PART A
// A1 "(n+s-1) X K 0..m matrices with each s X s subblock idempotent".  Edges = all s X K matrices in which every s X s window W satisfies W*W=W (over the integers),
//    state = last s-1 rows; appending a row means choosing an edge whose first s-1 rows are the state. n0=1: one edge (s rows).
struct Idem{ int s,K,m,off; vector<vector<unsigned char>> M; vector<u128> out; size_t cap=8000000; bool over=false;
  typedef array<array<unsigned char,8>,8> Blk; vector<vector<Blk>> P; // P[depth][offset] = partial sums of W*W over the assigned cells
  void go(int r,int c,int depth){ if(over) return; if(r==s){ u128 k=0; for(int i=0;i<s;i++) for(int j=0;j<K;j++) k=k*(m+1)+M[i][j]; out.push_back(k); if(out.size()>cap) over=true; return; }
    int nr=r,nc=c+1; if(nc==K){nr=r+1;nc=0;}
    for(int v=0;v<=m;v++){ M[r][c]=v; bool ok=true; auto&Q=P[depth+1]; Q=P[depth];
      for(int o=max(0,c-s+1);o<off&&o<=c&&ok;o++){ int jc=c-o; Blk&B=Q[o];
        if(v){ for(int i=0;i<=r&&ok;i++){ int cc=o+r; if(i==r&&cc>=c) continue; int w=M[i][cc]; if(w){ int t=B[i][jc]+w*v; if(t>m){ok=false;break;} B[i][jc]=t; } } // v is the second factor, k=r
          if(ok&&jc<=r) for(int j=0;j<s;j++){ if(jc==r&&o+j>c) break; int w=M[jc][o+j]; if(w){ int t=B[r][j]+v*w; if(t>m){ok=false;break;} B[r][j]=t; } } } // v is the first factor, k=jc
        if(!ok) break; for(int i=0;i<=r&&ok;i++) for(int j=0;j<s;j++){ if(i==r&&o+j>c) break; if(B[i][j]>M[i][o+j]){ok=false;break;} } }
      if(ok&&c==K-1){ for(int o=0;o<off&&ok;o++) for(int i=0;i<=r&&ok;i++){ bool full=true; for(int k=r+1;k<s;k++) if(M[i][o+k]) full=false; if(full) for(int j=0;j<s;j++) if(Q[o][i][j]!=M[i][o+j]){ok=false;break;} } }
      if(ok) go(nr,nc,depth+1); } M[r][c]=0; }
  void run(){ off=K-s+1; M.assign(s,vector<unsigned char>(K,0)); Blk z; for(auto&a:z) a.fill(0); P.assign(s*K+2,vector<Blk>(off,z)); go(0,0,0); } };
static bool modelA(const Spec&s,const string&name,Automaton&A){ smatch m;
  static const regex ri("^Number of \\(n\\+(\\d+)\\) ?X ?(\\d+) 0\\.\\.(\\d) matrices with each (\\d+) ?X ?(\\d+) subblock idempotent\\.$");
  if(regex_search(name,m,ri)){ Idem I; I.s=stoi(m[4]); I.K=stoi(m[2]); I.m=stoi(m[3]); if(stoi(m[1])!=I.s-1||m[4]!=m[5]||I.K<I.s) return false; if(I.s*I.K*log2((double)I.m+1)>127) return false; I.run(); if(I.over){A.overflow=true;return true;}
    u128 rowp=1,topp=1; for(int j=0;j<I.K;j++) rowp*=I.m+1; for(int i=0;i<I.s-1;i++) topp*=rowp; vector<u128>&E=I.out; sort(E.begin(),E.end()); // edge = top*rowp+row; first s-1 rows = E/rowp ; last s-1 rows = E%topp
    unordered_map<u128,i64,U128Hash> st; for(auto e:E) st[e%topp]++; vector<pair<u128,i64>> sv(st.begin(),st.end());
    A=build<u128,U128Hash>(1,sv,[&](u128 k,auto emit){ auto it=lower_bound(E.begin(),E.end(),k*rowp); for(;it!=E.end()&&*it/rowp==k;++it) emit(*it%topp,1); },[&](u128)->i64{return 1;}); return true; }
  // A2 "0..m arrays x(0..n+1) of n+2 elements without ..."  state = (last value, direction of the last step: 0 none,1 up,2 down,3 flat). n0=-1: one element.
  //    interior element greater than both neighbours = up step then down step; two consecutive increases = up,up.
  static const regex ra("^Number of 0\\.\\.(\\d+) arrays x\\(0\\.\\.n\\+1\\) of n\\+2 elements without any (.*)\\.$");
  if(regex_search(name,m,ra)){ int q=stoi(m[1]); string t=m[2]; vector<pair<int,int>> bad; if(t=="two consecutive increases") bad={{1,1}}; else if(t=="two consecutive increases or two consecutive decreases") bad={{1,1},{2,2}}; else if(t=="interior element greater than both neighbors") bad={{1,2}}; else if(t=="interior element greater than both neighbors or less than both neighbors") bad={{1,2},{2,1}}; else return false;
    vector<pair<int,i64>> st; for(int v=0;v<=q;v++) st.push_back({v*4,1});
    A=build<int,hash<int>>(-1,st,[&](int k,auto emit){ int v=k/4,d=k%4; for(int w=0;w<=q;w++){ int e=w>v?1:w<v?2:3; bool ok=true; for(auto&b:bad) if(b.first==d&&b.second==e) ok=false; if(ok) emit(w*4+e,1); } },[&](int)->i64{return 1;}); return true; }
  // A3 "n X k binary matrices with no ..."  state = last two rows (last row suffices for the 2X2 rules, the older row is then dropped); n0=0: no rows (flag).
  static const regex rb("^Number of n ?X ?(\\d+) binary matrices with (.*)\\.$"), rc("^Number of \\(n\\+2\\) ?X ?(\\d+) binary matrices with every 3 ?X ?3 block having exactly four 1's\\.$");
  bool four=regex_search(name,m,rc); if(four||regex_search(name,m,rb)){ int k=stoi(m[1]); string t=four?"":string(m[2]); if(k>8) return false; int kind; bool two=true;
    if(four) kind=0; else if(regex_match(t,regex("no 2 ?X ?2 block having four 1's"))) kind=1,two=false; else if(regex_match(t,regex("no 2 ?X ?2 circuit having pattern 0101 in any orientation"))) kind=2,two=false;
    else if(t=="no two 1's adjacent diagonally or antidiagonally") kind=3,two=false; else if(t=="no three 1's adjacent in a line diagonally or antidiagonally") kind=4; else if(t=="no three 1's adjacent in a line horizontally, vertically, diagonally or antidiagonally") kind=5; else return false;
    int R=1<<k; auto ok=[&](int a,int b,int c,int rows)->bool{ // a,b older rows, c new row, rows = number of older rows present (0,1,2+)
      auto B=[&](int r,int j){return r>>j&1;};
      if(kind==1&&rows>=1) for(int j=0;j+1<k;j++) if(B(b,j)&&B(b,j+1)&&B(c,j)&&B(c,j+1)) return false;
      if(kind==2&&rows>=1) for(int j=0;j+1<k;j++) if(B(b,j)==B(c,j+1)&&B(b,j+1)==B(c,j)&&B(b,j)!=B(b,j+1)) return false;
      if(kind==3&&rows>=1) for(int j=0;j+1<k;j++) if((B(b,j)&&B(c,j+1))||(B(b,j+1)&&B(c,j))) return false;
      if(kind>=4&&rows>=2) for(int j=0;j+2<k;j++) if((B(a,j)&&B(b,j+1)&&B(c,j+2))||(B(a,j+2)&&B(b,j+1)&&B(c,j))) return false;
      if(kind==5){ if(rows>=2&&(a&b&c)) return false; if(c&(c>>1)&(c>>2)) return false; }
      if(kind==0&&rows>=2) for(int j=0;j+2<k;j++) if(__builtin_popcount(a>>j&7)+__builtin_popcount(b>>j&7)+__builtin_popcount(c>>j&7)!=4) return false;
      return true; };
    vector<pair<int,i64>> st={{0,1}}; // key = rows<<20 | a<<10 | b
    A=build<int,hash<int>>(four?-2:0,st,[&](int key,auto emit){ int rows=key>>20,a=key>>10&1023,b=key&1023; for(int c=0;c<R;c++) if(ok(a,b,c,rows)) emit((min(rows+1,two?2:1)<<20)|((two&&rows>=1?b:0)<<10)|c,1); },[&](int)->i64{return 1;}); return true; }
  return false; }
int main(int argc,char**argv){ if(string(argv[1])=="A") return runAll(argc-1,argv+1,"n_by_n_alphabet/transfer",modelA);
  return mainB(argc-1,argv+1); }
