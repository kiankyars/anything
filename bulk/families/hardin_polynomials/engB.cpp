// Engine B: linear sign conditions.  Two modes.
//  rays : enumerate all extreme rays (primitive generators) of the arrangement inside the box; prints heights / ranks
//  count: exact number of integer points by dynamic programming over partial sums
// problem text: id mode lo strict m nE eqs nF forms nC clauses  nmax ; each form = m coefficients, coefficient of n, constant; clause = k (form mask)*k, mask 1:<0 2:=0 4:>0
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef unsigned long long u64; typedef __int128 LL; typedef unsigned __int128 u128; typedef vector<ll> Vec;
struct Prob{ string id,mode; int lo,strict,m,nmax; vector<Vec> E,F; vector<vector<pair<int,int>>> C; };
static ll chk(LL x){ if(x>(LL)4e18||x<-(LL)4e18) throw runtime_error("overflow"); return (ll)x; }
static ll dotp(const Vec&a,const Vec&b){ LL s=0; for(size_t i=0;i<a.size();i++) s+=(LL)a[i]*b[i]; return chk(s); }
static void norm(Vec&v){ ll g=0; for(ll x:v) g=__gcd(g,x<0?-x:x); if(g>1) for(ll&x:v) x/=g; }
static vector<Vec> cut(const vector<Vec>&B,const Vec&f){ vector<ll> d(B.size()); int p=-1; for(size_t i=0;i<B.size();i++){ d[i]=dotp(f,B[i]); if(d[i]&&(p<0||llabs(d[i])<llabs(d[p]))) p=i; } if(p<0) return B; vector<Vec> R; for(size_t i=0;i<B.size();i++) if((int)i!=p){ Vec v(B[i].size()); for(size_t j=0;j<v.size();j++) v[j]=chk((LL)d[p]*B[i][j]-(LL)d[i]*B[p][j]); norm(v); R.push_back(v);} return R; }
static int rankOf(vector<Vec> M){ if(M.empty()) return 0; int n=M[0].size(),r=0; const ll P=2147483629LL; for(auto&v:M) for(ll&x:v) x=((x%P)+P)%P; auto pw=[&](ll a,ll e){ll t=1;while(e){if(e&1)t=(LL)t*a%P;a=(LL)a*a%P;e>>=1;}return t;}; for(int c=0;c<n&&r<(int)M.size();c++){ int p=-1; for(int i=r;i<(int)M.size();i++) if(M[i][c]){p=i;break;} if(p<0) continue; swap(M[p],M[r]); ll iv=pw(M[r][c],P-2); for(int i=r+1;i<(int)M.size();i++) if(M[i][c]){ ll k=(LL)M[i][c]*iv%P; for(int j=c;j<n;j++) M[i][j]=((M[i][j]-(LL)k*M[r][j])%P+P)%P; } r++; } return r; }
void rays(const Prob&p){ // coordinates x_0..x_{m-1}, n, u  (u only if some constant is non-zero)
  int m=p.m; bool nh=false; for(auto&f:p.F) nh|=f[m+1]!=0; for(auto&f:p.E) nh|=f[m+1]!=0; int D=m+1+(nh?1:0);
  vector<Vec> H; auto add=[&](Vec v){ v.resize(D); norm(v); Vec w=v; for(ll&x:w) x=-x; for(auto&h:H) if(h==v||h==w) return; bool z=true; for(ll x:v) z&=!x; if(!z) H.push_back(v); };
  for(int i=0;i<m;i++){ Vec a(m+2,0),b(m+2,0); a[i]=1;a[m]=-p.lo; b[i]=-1;b[m]=1; add(a); add(b);} for(auto&f:p.F) add(f); if(nh){ Vec u(m+2,0); u[m+1]=1; add(u);} 
  vector<Vec> B; for(int i=0;i<D;i++){ Vec e(D,0); e[i]=1; B.push_back(e);} for(auto e:p.E){ e.resize(D); B=cut(B,e);} int d=B.size();
  if(H.size()>128){ cout<<p.id<<" TOOMANY "<<H.size()<<endl; return; }
  // walk through all flats, level by level
  typedef pair<u64,u64> Key; auto maskOf=[&](const vector<Vec>&B){ Key k{0,0}; for(size_t i=0;i<H.size();i++){ bool z=true; for(auto&b:B) if(dotp(H[i],b)){z=false;break;} if(z){ if(i<64) k.first|=1ull<<i; else k.second|=1ull<<(i-64);} } return k; };
  map<Key,vector<Vec>> cur; cur[maskOf(B)]=B; size_t tot=0;
  // necessary condition for a flat to meet the box cone in more than 0: skipped (only the final rays are filtered)
  for(int dim=d;dim>1;dim--){ map<Key,vector<Vec>> nx; for(auto&e:cur){ for(size_t i=0;i<H.size();i++){ bool in=i<64?(e.first.first>>i&1):(e.first.second>>(i-64)&1); if(in) continue; auto C=cut(e.second,H[i]); Key k=maskOf(C); if(!nx.count(k)) nx.emplace(k,move(C)); } } cur.swap(nx); tot+=cur.size(); if(tot>3000000){ cout<<p.id<<" TOOBIG "<<tot<<endl; return; } }
  map<ll,vector<Vec>> byh; long double nu=0; ll nun=0,nud=1; for(auto&e:cur){ Vec r=e.second[0]; norm(r); ll n=r[m],u=nh?r[m+1]:0; if(n<0||(n==0&&u<0)){ for(ll&x:r)x=-x; n=r[m]; u=nh?r[m+1]:0; } if(nh&&u<0) continue; bool in=true; for(int i=0;i<m;i++) if(r[i]<p.lo*n||r[i]>n) in=false; if(!in) continue; if(n==0&&u==0) continue; if(u>0){ if((LL)n*nud>(LL)nun*u){nun=n;nud=u;} continue; } byh[n].push_back(r); }
  // for every j: rank of the rays whose height is divisible by j
  ll mx=0; vector<Vec> all; for(auto&e:byh){ mx=max(mx,e.first); for(auto&r:e.second) all.push_back(r);} int rk=rankOf(all); cout<<p.id<<" OK dim "<<rk<<" nu "<<nun<<" "<<nud<<" nrays "<<all.size()<<" flats "<<tot<<" e"; set<ll> js; for(auto&e:byh) for(ll j=1;j*j<=e.first;j++) if(e.first%j==0){ js.insert(j); js.insert(e.first/j);} for(ll j:js){ vector<Vec> M; for(auto&e:byh) if(e.first%j==0) for(auto&r:e.second) M.push_back(r); cout<<' '<<j<<':'<<rankOf(M); } cout<<endl; }
// ---- counting
struct Map{ vector<u128> k; vector<u64> v; size_t n=0,mask; Map(size_t c=1<<12){ k.assign(c,~(u128)0); v.assign(c,0); mask=c-1;} static size_t h(u128 x){ u64 a=(u64)x*0x9E3779B97F4A7C15ull^((u64)(x>>64)*0xC2B2AE3D27D4EB4Full); a^=a>>29; a*=0xBF58476D1CE4E5B9ull; return a^(a>>32);} void add(u128 q,u64 c){ size_t i=h(q)&mask; while(k[i]!=~(u128)0&&k[i]!=q) i=(i+1)&mask; if(k[i]==~(u128)0){ k[i]=q; v[i]=c; if(++n*2>mask) grow(); } else v[i]+=c; } void grow(){ Map w((mask+1)*4); for(size_t i=0;i<=mask;i++) if(k[i]!=~(u128)0) w.add(k[i],v[i]); swap(*this,w);} };
struct Plan{ struct Step{ vector<int> T; /* basis forms kept after this step */ vector<int> done; /* forms finished here */ vector<int> need; /* forms whose partial sum is needed at this step (before) */ map<int,vector<pair<ll,ll>>> comb; /* form -> rational combination over previous basis */ vector<int> bits; }; vector<Step> st; };
struct Q{ ll a,b; }; static ll g_(ll a,ll b){ a=llabs(a);b=llabs(b); while(b){ll t=a%b;a=b;b=t;} return a?a:1; } static Q mk(LL a,LL b){ if(b<0){a=-a;b=-b;} LL x=a<0?-a:a,y=b; while(y){LL t=x%y;x=y;y=t;} if(x==0)x=1; return {chk(a/x),chk(b/x)}; }
static Q sub(Q x,Q y){ return mk((LL)x.a*y.b-(LL)y.a*x.b,(LL)x.b*y.b);} static Q mul(Q x,Q y){ return mk((LL)x.a*y.a,(LL)x.b*y.b);} static Q dv(Q x,Q y){ return mk((LL)x.a*y.b,(LL)x.b*y.a);} 
// express target as rational combination of independent rows; returns false if impossible
static bool solve(const vector<Vec>&B,const Vec&t,int len,vector<Q>&c){ int r=B.size(); vector<vector<Q>> A(len,vector<Q>(r+1)); for(int i=0;i<len;i++){ for(int j=0;j<r;j++) A[i][j]={B[j][i],1}; A[i][r]={t[i],1}; } int row=0; for(int j=0;j<r;j++){ int p=-1; for(int i=row;i<len;i++) if(A[i][j].a){p=i;break;} if(p<0) return false; swap(A[p],A[row]); Q iv=A[row][j]; for(int k=0;k<=r;k++) A[row][k]=dv(A[row][k],iv); for(int i=0;i<len;i++) if(i!=row&&A[i][j].a){ Q f=A[i][j]; for(int k=0;k<=r;k++) A[i][k]=sub(A[i][k],mul(f,A[row][k])); } row++; } for(int i=row;i<len;i++) if(A[i][r].a) return false; c.assign(r,{0,1}); for(int j=0;j<r;j++) c[j]=A[j][r]; return true; }
u64 countN(const Prob&p,int n){ int m=p.m; vector<Vec> F=p.E; int nE=F.size(); for(auto&f:p.F) F.push_back(f); int nf=F.size(); ll loV=(ll)p.lo*n,hiV=p.strict?n-1:n; if(hiV<loV) return 0;
  vector<int> first(nf,m),last(nf,-1); for(int f=0;f<nf;f++) for(int i=0;i<m;i++) if(F[f][i]){ first[f]=min(first[f],i); last[f]=i; }
  auto cst=[&](int f){ return F[f][m]*n+F[f][m+1]; }; for(int f=0;f<nE;f++) if(last[f]<0&&cst(f)) return 0;
  vector<int> cl(p.C.size()),cf(p.C.size()); // last and first step at which a literal of the clause is decided
  for(size_t c=0;c<p.C.size();c++){ cl[c]=-1; cf[c]=m; for(auto&l:p.C[c]){ cl[c]=max(cl[c],last[l.first+nE]); cf[c]=min(cf[c],last[l.first+nE]); } }
  vector<vector<int>> T(m); vector<vector<Vec>> Tb(m); auto part=[&](int f,int k){ Vec v(k+1); for(int i=0;i<=k;i++) v[i]=F[f][i]; return v; };
  for(int k=0;k<m;k++){ for(int f=0;f<nf;f++) if(first[f]<=k&&last[f]>k){ Vec v=part(f,k); vector<Q> c; if(Tb[k].empty()||!solve(Tb[k],v,k+1,c)){ T[k].push_back(f); Tb[k].push_back(v);} } }
  struct Lin{ int f; vector<ll> num; ll den; ll co; }; vector<vector<Lin>> need(m); vector<vector<int>> bitsC(m); // clauses in progress after step k
  for(int k=0;k<m;k++){ for(int f=0;f<nf;f++) if(first[f]<=k&&last[f]>=k){ Lin L; L.f=f; L.co=F[f][k]; L.den=1; if(k>0&&first[f]<k){ vector<Q> c; if(!solve(Tb[k-1],part(f,k-1),k,c)) throw runtime_error("solve"); LL d=1; for(auto&q:c){ ll g=g_((ll)d,q.b); d=d/g*q.b; } L.den=chk(d); for(auto&q:c) L.num.push_back(chk((LL)q.a*(L.den/q.b))); } else L.num.assign(k>0?T[k-1].size():0,0); need[k].push_back(L);} for(size_t c=0;c<p.C.size();c++) if(cf[c]<=k&&cl[c]>k) bitsC[k].push_back(c); }
  int width=0; ll off=0; for(int f=0;f<nf;f++){ ll s=0; for(int i=0;i<m;i++) s+=llabs(F[f][i])*max(llabs(loV),llabs(hiV)); off=max(off,s);} while((1ll<<width)<2*off+2) width++;
  // remaining range of the equalities
  vector<vector<pair<ll,ll>>> rem(m,vector<pair<ll,ll>>(nE)); for(int k=0;k<m;k++) for(int f=0;f<nE;f++){ ll a=0,b=0; for(int i=k+1;i<m;i++){ ll u=F[f][i]*loV,v=F[f][i]*hiV; a+=min(u,v); b+=max(u,v);} rem[k][f]={a+cst(f),b+cst(f)}; }
  Map cur; cur.add(0,1); u64 total=0; vector<ll> pos(nf);
  for(int k=0;k<m;k++){ Map nx; int tp=k?T[k-1].size():0; int bp=k?bitsC[k-1].size():0; if((int)T[k].size()*width+(int)bitsC[k].size()>127) throw runtime_error("wide"); vector<ll> s(tp); vector<ll> base(need[k].size()); vector<ll> val(nf); vector<char> sat(p.C.size());
    int solveL=-1; for(size_t i=0;i<need[k].size();i++) if(need[k][i].f<nE&&last[need[k][i].f]==k) solveL=i;
    vector<int> chkC; for(size_t c=0;c<p.C.size();c++){ bool h=false; for(auto&l:p.C[c]) if(last[l.first+nE]==k||(k==0&&last[l.first+nE]<0)) h=true; if(h) chkC.push_back(c); }
    for(size_t z=0;z<=cur.mask;z++) if(cur.k[z]!=~(u128)0){ u128 key=cur.k[z]; u64 cnt=cur.v[z]; for(int i=0;i<bp;i++){ sat[bitsC[k-1][i]]=(char)(key&1); key>>=1; } for(int i=0;i<tp;i++){ s[i]=(ll)(key&(((u128)1<<width)-1))-off; key>>=width; }
      for(size_t i=0;i<need[k].size();i++){ LL t=0; for(int j=0;j<tp;j++) t+=(LL)need[k][i].num[j]*s[j]; base[i]=(ll)(t/need[k][i].den); }
      ll a=loV,b=hiV; if(solveL>=0){ ll c=need[k][solveL].co,t=-(base[solveL]+cst(need[k][solveL].f)); if(t%c) continue; a=b=t/c; if(a<loV||a>hiV) continue; }
      for(ll v=a;v<=b;v++){ bool ok=true; for(size_t i=0;i<need[k].size();i++){ int f=need[k][i].f; ll w=base[i]+need[k][i].co*v; val[f]=w; if(f<nE){ if(w+rem[k][f].first>0||w+rem[k][f].second<0){ok=false;break;} } } if(!ok) continue;
        u64 satnow=0; vector<char>&S=sat; static thread_local vector<char> S2; S2=S; for(int c:chkC){ bool y=(cf[c]<k&&S2[c]); if(!y) for(auto&l:p.C[c]){ int f=l.first+nE; if(last[f]==k||(k==0&&last[f]<0)){ ll w=(last[f]<0?0:val[f])+cst(f); int sg=w<0?1:w==0?2:4; if(sg&l.second){y=true;break;} } } if(cl[c]<=k&&!y){ok=false;break;} S2[c]=y; } (void)satnow; if(!ok) continue;
        if(k==m-1){ total+=cnt; continue; } u128 q=0; for(int i=(int)T[k].size()-1;i>=0;i--) q=(q<<width)|(u128)(val[T[k][i]]+off); for(int i=(int)bitsC[k].size()-1;i>=0;i--) q=(q<<1)|(u128)(S2[bitsC[k][i]]?1:0); nx.add(q,cnt); } }
    if(k<m-1) swap(cur,nx); }
  return total; }
int main(){ ios::sync_with_stdio(false); Prob p; int nE,nF,nC; while(cin>>p.id>>p.mode>>p.lo>>p.strict>>p.m>>nE){ p.E.assign(nE,Vec(p.m+2)); for(auto&f:p.E) for(ll&x:f) cin>>x; cin>>nF; p.F.assign(nF,Vec(p.m+2)); for(auto&f:p.F) for(ll&x:f) cin>>x; cin>>nC; p.C.assign(nC,{}); for(auto&c:p.C){ int k; cin>>k; c.resize(k); for(auto&l:c) cin>>l.first>>l.second; } cin>>p.nmax; try{ if(p.mode=="rays") rays(p); else { cout<<p.id; for(int n=0;n<=p.nmax;n++){ cout<<' '<<countN(p,n)<<flush; } cout<<endl; } }catch(exception&e){ cout<<p.id<<" ERR "<<e.what()<<endl; } } }
