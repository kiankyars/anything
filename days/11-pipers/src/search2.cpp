// Second search program for the longest snake on the n x n doughnut: a C++ version of search() in verify.py.
// It shares no code with snake_dp.cpp (other row states, explicit strand labels, all bookkeeping in plain maps).
//   g++ -O3 -march=native -o search2 search2.cpp        ./search2 n B ring(0/1) [part parts]
// Reports the least waste <= B of any snake (or that there is none) and the number of snakes with waste exactly B.
#include <bits/stdc++.h>
using namespace std; typedef uint32_t u32; typedef uint64_t u64;
int n,B,ring_,maxe; u32 full; const int E_=300,T_=200,NONE=-1;           // labels: 0..99 pair number, T_+c = strand from the top in column c, E_ = snake end
static inline u32 lf(u32 x){return ((x<<1)|(x>>(n-1)))&full;} static inline u32 rt(u32 x){return ((x>>1)|(x<<(n-1)))&full;}
static inline int pc(u32 x){return __builtin_popcount(x);} static inline int gapw(u32 x){u32 e=full&~x; return pc(e&lf(e));}
struct Nx{int c; u32 O2,must,may;};
unordered_map<u64,vector<Nx>> table_; size_t tsize=0;
const vector<Nx>& nxt(u32 O,u32 D){
  u64 key=((u64)O<<32)|D; auto it=table_.find(key); if(it!=table_.end()) return it->second;
  vector<Nx> r; u32 E=full&~O,M=E;
  while(true){
    u32 O2=D|(E&~M); int c=pc(M)+gapw(O2);
    if(c<=B&&O2!=full){ u32 a=lf(O2),b=rt(O2);
      if(!(O2&a&b&D)){ u32 one=O2&(a^b),zero=O2&~a&~b,must=zero&~D; if(pc(must)<=maxe) r.push_back({c,O2,must,(one&~D)|(zero&D)}); } }
    if(!M) break; M=(M-1)&E; }
  sort(r.begin(),r.end(),[](const Nx&x,const Nx&y){return x.c<y.c;}); tsize+=r.size(); return table_[key]=r; }
bool cheap_start(u32 O,u32 D){                                             // is there a next row of cost c with n*c <= B ?
  u32 E=full&~O,M=0;
  while(true){ if(n*pc(M)<=B){ u32 O2=D|(E&~M); int c=pc(M)+gapw(O2);
      if(n*c<=B&&O2!=full){ u32 a=lf(O2),b=rt(O2); if(!(O2&a&b&D)&&pc(O2&~a&~b&~D)<=maxe) return true; } }
    if(M==E) return false; M=(M-E)&E; } }
template<class F> void downs(u32 must,u32 may,int e,F f){                   // which cells are snake ends; the others go down
  e+=pc(must); if(e>maxe) return; u32 b=must|may; if(!(b&lf(b))) f(b,e);
  if(e<maxe){ vector<u32> cs; for(int j=0;j<n;j++) if(may>>j&1) cs.push_back(1u<<j);
    for(size_t i=0;i<cs.size();i++){ u32 b1=b&~cs[i]; if(!(b1&lf(b1))) f(b1,e+1);
      if(e+1<maxe) for(size_t k=i+1;k<cs.size();k++){ u32 b2=b1&~cs[k]; if(!(b2&lf(b2))) f(b2,e+2); } } } }
struct Strands{ bool done; int L[20],C[20]; Strands(){done=false; fill(L,L+20,NONE); fill(C,C+20,NONE);} };   // L: labels of the open strands (by column), C: top strands already joined
bool thread_(u32 D,u32 O2,u32 D2,const Strands&s,Strands&out){
  if(s.done){ out=Strands(); out.done=true; return O2==0; }
  int L[20],C[20],nw[20]; for(int c=0;c<20;c++){L[c]=c<n&&(D>>c&1)?s.L[c]:NONE; C[c]=s.C[c]; nw[c]=NONE;} int done=0,fresh=100;
  auto ren=[&](int a,int b){for(int c=0;c<n;c++){if(L[c]==a)L[c]=b; if(nw[c]==a)nw[c]=b;}};
  for(int c=0;c<n;c++) if((O2>>c&1)&&!(O2>>((c+n-1)%n)&1)){
    int l=c; while(O2>>((l+1)%n)&1) l=(l+1)%n;
    int kind[2],col[2],m=0;                                                 // 1 = up, 2 = down, 3 = snake end
    if(c==l){ if(D>>c&1){kind[m]=1;col[m++]=c;} if(D2>>c&1){kind[m]=2;col[m++]=c;} }
    else for(int q:{c,l}){ kind[m]=(D>>q&1)?1:(D2>>q&1)?2:3; col[m++]=q; }
    while(m<2){kind[m]=3;col[m++]=-1;}
    int lab[2],nd=0,dn[2]; for(int k=0;k<2;k++){ if(kind[k]==1){lab[k]=L[col[k]]; L[col[k]]=NONE;} else lab[k]=kind[k]==3?E_:NONE; if(kind[k]==2) dn[nd++]=col[k]; }
    if(nd==2){ fresh++; nw[dn[0]]=nw[dn[1]]=fresh; }
    else if(nd==1) nw[dn[0]]=lab[0]!=NONE?lab[0]:lab[1];
    else{ int a=lab[0],b=lab[1];
      if(a==b&&a!=E_){ if(!ring_) return false; done++; continue; }
      if(a==E_&&b==E_){ done++; continue; }
      if(a<T_) ren(a,b); else if(b<T_) ren(b,a);
      else{ if(a==E_) swap(a,b); C[a-T_]=b; if(b!=E_) C[b-T_]=a; } } }
  bool anyC=false,anyN=false; for(int c=0;c<n;c++){anyC|=C[c]!=NONE; anyN|=nw[c]!=NONE;}
  out=Strands(); if(done){ if(done>1||D2||anyC||anyN) return false; out.done=true; return true; }
  map<int,int> names; for(int c=0;c<n;c++){ out.C[c]=C[c]; int x=nw[c]; if(x!=NONE&&x<T_){ auto r=names.emplace(x,(int)names.size()); x=r.first->second; } out.L[c]=x; }
  return true; }
bool single(const Strands&s,u32 D0){
  if(!D0) return s.done; if(s.done) return false;
  int lb[20],lt[20]; const int END=1000; fill(lb,lb+20,NONE); fill(lt,lt+20,NONE);     // links; bottom column c = c, top column c = 100+c
  map<int,int> pos; int cols=0; for(int c=0;c<n;c++) if(D0>>c&1){ cols++; int x=s.L[c];
    if(x<T_){ auto it=pos.find(x); if(it!=pos.end()){lb[c]=it->second; lb[it->second]=c;} else pos[x]=c; }
    else if(x==E_) lb[c]=END; else{ lb[c]=100+x-T_; lt[x-T_]=c; } }
  for(int c=0;c<n;c++) if(s.C[c]!=NONE) lt[c]=s.C[c]==E_?END:100+s.C[c]-T_;
  int p=-1; if(ring_) p=__builtin_ctz(D0); else{ for(int c=0;c<n&&p<0;c++) if(lb[c]==END) p=c; for(int c=0;c<n&&p<0;c++) if(lt[c]==END) p=100+c; } assert(p>=0);
  int st=p,cnt=0; while(true){ cnt+=2; p=p<100?lt[p]:lb[p-100]; assert(p!=NONE); if(p==END||p==st) return cnt==2*cols; } }
string pack(u32 O,u32 D,int e,int x,int t,const Strands&s){ string k; k.reserve(12+2*n); auto w=[&](u32 v){for(int i=0;i<3;i++)k.push_back((char)(v>>(8*i)));}; w(O);w(D);k.push_back(e);k.push_back(x);k.push_back(t);k.push_back(s.done);
  auto enc=[&](int v){return (char)(v==NONE?255:v==E_?254:v>=T_?100+v-T_:v);}; if(!s.done) for(int c=0;c<n;c++){ if(D>>c&1) k.push_back(enc(s.L[c])); } if(!s.done) for(int c=0;c<n;c++) k.push_back(enc(s.C[c])); return k; }
struct St{u32 O,D;int e,x,t;Strands s;u64 w;};
int main(int ac,char**av){
  n=atoi(av[1]);B=atoi(av[2]);ring_=atoi(av[3]);int part=ac>4?atoi(av[4]):0,parts=ac>5?atoi(av[5]):1; full=(1u<<n)-1;maxe=ring_?0:2; auto t0=clock();
  auto mirror=[&](u32 x){u32 y=0;for(int j=0;j<n;j++)if(x>>j&1)y|=1u<<(n-1-j);return y;};
  struct S0{u32 O,D;int w;}; vector<S0> starts;
  for(u32 O=0;O<=full;O++){ u32 a=O;bool ok=true; for(int i=0;i<n;i++){if(a<O){ok=false;break;} a=lf(a);} if(!ok) continue;
    u32 allow=O&~(lf(O)&rt(O)),D=allow;
    while(true){ if(!(D&lf(D))&&pc(O&~lf(O)&~rt(O)&~D)<=maxe){ bool best=true;int same=0;
        for(int k=0;k<2&&best;k++){ u32 x=k?mirror(O):O,y=k?mirror(D):D; for(int i=0;i<n;i++){ if(x<O||(x==O&&y<D)){best=false;break;} same+=(x==O&&y==D); x=lf(x);y=lf(y);} }
        if(best&&cheap_start(O,D)) starts.push_back({O,D,2*n/same}); }
      if(!D) break; D=(D-1)&allow; } }
  int answer=999; vector<unsigned __int128> number(n+1,0); size_t live=0,biggest=0; auto key3=[&](u32 O,u32 D,int e){return ((u64)O<<32)|((u64)D<<2)|e;};
  for(size_t si=part;si<starts.size();si+=parts){ u32 O0=starts[si].O,D0=starts[si].D; if(tsize>4000000){table_.clear();tsize=0;}
    vector<vector<pair<u64,int>>> lay(n+1); vector<unordered_map<u64,int>> back(n+1); lay[0]={{key3(O0,D0,0),0}}; bool dead=false;   // first pass: forget which strands belong together
    for(int i=1;i<=n&&!dead;i++){ int lim=i*B/n; unordered_map<u64,int> now; for(auto&q:lay[i-1]){ u32 O=q.first>>32,D=(u32)q.first>>2; int e=q.first&3,f=q.second;
        for(auto&v:nxt(O,D)){ if(f+v.c>lim) break; if(i==n&&v.O2!=O0) continue; if(i==n-1&&((v.O2&O0)&~(v.must|v.may))) continue;
          downs(v.must,v.may,e,[&](u32 D2,int e2){ if(i==n&&(D2!=D0||e2!=maxe)) return; if(i==n-1&&D2!=(v.O2&O0)) return; auto r=now.emplace(key3(v.O2,D2,e2),f+v.c); if(!r.second&&r.first->second>f+v.c) r.first->second=f+v.c; }); }
        if(tsize>4000000){table_.clear();tsize=0;} }
      dead=now.empty(); lay[i].assign(now.begin(),now.end()); }
    if(dead) continue; back[n][key3(O0,D0,maxe)]=0;
    for(int i=n-1;i>=0;i--){ for(auto&q:lay[i]){ u32 O=q.first>>32,D=(u32)q.first>>2; int e=q.first&3,f=q.second,r=999;
        for(auto&v:nxt(O,D)){ if(f+v.c>B) break; downs(v.must,v.may,e,[&](u32 D2,int e2){ auto it=back[i+1].find(key3(v.O2,D2,e2)); if(it!=back[i+1].end()) r=min(r,it->second+v.c); }); }
        if(f+r<=B) back[i][q.first]=r; if(tsize>4000000){table_.clear();tsize=0;} }
      vector<pair<u64,int>>().swap(lay[i]); }
    if(back[0].empty()) continue; live++;
    unordered_map<string,St> cur; { St s; s.O=O0;s.D=D0;s.e=s.x=s.t=0;s.w=1; for(int c=0;c<n;c++) if(D0>>c&1) s.s.L[c]=T_+c; cur.emplace(pack(O0,D0,0,0,0,s.s),s); }   // second pass: follow the strands
    for(int i=1;i<=n&&!cur.empty();i++){ unordered_map<string,St> nw; int lim=i*B/n;
      for(auto&kv:cur){ const St&s=kv.second; for(auto&v:nxt(s.O,s.D)){ if(s.x+v.c>lim) break;
          downs(v.must,v.may,s.e,[&](u32 D2,int e2){ auto it=back[i].find(key3(v.O2,D2,e2)); if(it==back[i].end()||s.x+v.c+it->second>B) return; St q; if(!thread_(s.D,v.O2,D2,s.s,q.s)) return;
            q.O=v.O2;q.D=D2;q.e=e2;q.x=s.x+v.c;q.t=s.t+(i<n&&n*q.x==i*B);q.w=s.w; auto r=nw.emplace(pack(q.O,q.D,q.e,q.x,q.t,q.s),q); if(!r.second) r.first->second.w+=s.w; }); } }
      cur.swap(nw); biggest=max(biggest,cur.size()); }
    for(auto&kv:cur){ const St&s=kv.second; if(single(s.s,D0)){ answer=min(answer,s.x); if(s.x==B) number[s.t]+=(unsigned __int128)s.w*starts[si].w; } } }
  u64 lcm=1; for(int i=2;i<=n+1;i++) lcm=lcm/__gcd(lcm,(u64)i)*i; unsigned __int128 tot=0; for(int t=0;t<=n;t++) tot+=number[t]*n*(lcm/(t+1));
  printf("n=%d %s waste<=%d part %d/%d: ",n,ring_?"ring":"open",B,part,parts);
  if(answer==999) printf("NONE"); else{ int k=(2*n*n-(ring_?0:1)-answer)/3; printf("least waste %d = %d cells; snakes with waste %d: ",answer,k,B); if(parts==1){ assert(tot%lcm==0); printf("%llu",(unsigned long long)(tot/lcm)); } else printf("%.6f",(double)tot/lcm); }
  printf("   (starts %zu, live %zu, largest layer %zu, %.1fs cpu)\n",starts.size(),live,biggest,(double)(clock()-t0)/CLOCKS_PER_SEC); }
