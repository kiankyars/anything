// check_rows.cpp : a cross-check, written after reading README.md, proofs.txt and verify.py but before opening snake_dp.cpp and search2.cpp.
// Longest open snakes / rings on the n x n torus, one row at a time, and how many there are.
//
// WASTE W = number of touching pairs of empty cells.  Counting contacts twice:  3k = 2n^2 - W (ring),  3k = 2n^2 - W - 1 (open).
// CUT: if the n row steps waste w_1..w_n with sum W, then for some choice of the first row the first k steps waste <= kW/n (cycle lemma).
// STATE: the cells of the row, and for each cell that continues down the other end of its strand.
// LOOK-AHEAD: e = empty cells of a row, h = touching empty pairs in it, V = links to the next row.  Exactly
//     (columns empty in both rows) = V - n + e + e'      and      V' = 2(e'-h') - (snake ends in the new row) - V,
//   so a small table tells how much waste a state may still have had if ANY completion exists.
// Every snake that is found is checked cell by cell against the definition (validate).
// usage: check_rows n ring|open Wmax exist|enum [part nparts]
//   exist: is there a snake with waste <= Wmax?   enum: list them all, print how many there are for each length
//   e.g. check_rows 14 open 13 exist  (no open snake of 126)     check_rows 11 ring 11 enum  (77 cells, 44 rings)
//   parts: split the work by first row; an "enum" in parts also writes the boards it found (one per line, up to shifts) to cls_*.txt
//   compile: g++ -O3 -march=native -o check_rows check_rows.cpp
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <array>
using namespace std;
typedef unsigned char u8; typedef uint32_t u32; typedef uint64_t u64;
static int n; static bool openM, enumM; static int Wmax; static int bud[70];
enum {E=0,D0=1,D2=2,ME=3,CU=4};            // CU+k: mate = current position k ; CU+n+k: mate = top stub k
struct Key{ u8 c[48]; bool operator==(const Key&o)const{return !memcmp(c,o.c,48);} };
struct Node{ Key k; int w; };
struct Link{ int prev; u32 B; int next; };   // linked list of predecessors
struct Layer{
  vector<Node> v; vector<int> head; vector<Link> links; vector<int> tab; vector<u32> stamp; u32 gen=1; u64 mask=0;
  void init(){ tab.assign(1<<12,0); stamp.assign(1<<12,0); mask=(1<<12)-1; }
  void clear(){ v.clear(); head.clear(); links.clear(); gen++; }
  static u64 h(const Key&k,int w){ u64 a[6]; memcpy(a,k.c,48); u64 x=0x9E3779B97F4A7C15ULL*(w+1); for(int i=0;i<6;i++){ x^=a[i]; x*=0xff51afd7ed558ccdULL; x^=x>>32; } return x; }
  void grow(){ u64 m=(mask+1)*4; tab.assign(m,0); stamp.assign(m,0); gen=1; mask=m-1; for(size_t i=0;i<v.size();i++){ u64 x=h(v[i].k,enumM?v[i].w:0)&mask; while(stamp[x]==gen) x=(x+1)&mask; stamp[x]=gen; tab[x]=i; } }
  void add(const Key&k,int w,int prev,u32 B){
    u64 x=h(k,enumM?w:0)&mask;
    while(stamp[x]==gen){ int i=tab[x]; if(v[i].k==k && (!enumM||v[i].w==w)){
        if(enumM){ links.push_back({prev,B,head[i]}); head[i]=links.size()-1; }
        else if(w<v[i].w){ v[i].w=w; links[head[i]]={prev,B,-1}; }
        return; } x=(x+1)&mask; }
    stamp[x]=gen; tab[x]=v.size(); v.push_back({k,w}); links.push_back({prev,B,-1}); head.push_back(links.size()-1);
    if(v.size()*2>mask) grow();
  }
};
static Layer L[24];
static u64 totStates=0, maxLayer=0, nStarts=0, nAccept=0;
static u32 A0;                               // layer 0
static map<int,set<string>> sols;            // cells -> set of canonical (translation class) boards
static int bestF=0; static string bestBoard;

// ---- definition-level check of a complete board (in i,j coordinates)
static bool validate(const vector<u8>&g,int&F){
  F=0; int ends=0,start=-1; auto at=[&](int i,int j){return g[((i%n+n)%n)*n+((j%n+n)%n)];};
  for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(at(i,j)){ F++; int d=at(i+1,j)+at(i-1,j)+at(i,j+1)+at(i,j-1); if(d==1){ends++;} else if(d!=2) return false; start=i*n+j; }
  if(ends!=(openM?2:0)||F==0) return false;
  vector<u8> seen(n*n,0); vector<int> st{start}; seen[start]=1; int c=0;
  while(!st.empty()){ int x=st.back(); st.pop_back(); c++; int i=x/n,j=x%n; int nb[4]={((i+1)%n)*n+j,((i+n-1)%n)*n+j,i*n+(j+1)%n,i*n+(j+n-1)%n}; for(int y:nb) if(g[y]&&!seen[y]){seen[y]=1;st.push_back(y);} }
  return c==F;
}
static string canon(const vector<u8>&g){ string best; for(int a=0;a<n;a++)for(int b=0;b<n;b++){ string s(n*n,'0'); for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(g[((i+a)%n)*n+(j+b)%n]) s[i*n+j]='1'; if(best.empty()||s<best) best=s; } return best; }

static u32 lay[24];
static void accept(){                         // lay[0..n-1] complete
  nAccept++; vector<u8> g(n*n,0); for(int s=0;s<n;s++) for(int p=0;p<n;p++) if(lay[s]>>p&1) g[s*n+p]=1;
  int F; if(!validate(g,F)){ printf("BUG: accepted board fails the definition check\n"); for(int i=0;i<n;i++){for(int j=0;j<n;j++)putchar(g[i*n+j]?'X':'.');puts("");} exit(2); }
  if(F>bestF){ bestF=F; bestBoard.clear(); for(int i=0;i<n;i++){ for(int j=0;j<n;j++) bestBoard+=g[i*n+j]?'X':'.'; bestBoard+='\n'; } }
  if(enumM) sols[F].insert(canon(g));
}
static void back(int s,int idx){              // L[s].v[idx] describes layer s; fill lay[s] and go back
  if(s==0){ accept(); return; }
  for(int l=L[s].head[idx]; l>=0; l=L[s].links[l].next){ lay[s]=L[s].links[l].B; back(s-1,L[s].links[l].prev); if(!enumM) return; }
}


static u32 full; static int maxE;
static inline int pr(int q){return q?q-1:n-1;} static inline int nx(int p){return p+1<n?p+1:0;}
static inline u32 lf(u32 x){return ((x<<1)|(x>>(n-1)))&full;} static inline u32 rg(u32 x){return ((x>>1)|(x<<(n-1)))&full;}
static map<pair<int,int>,vector<short>> LAc; static vector<short>*LA=nullptr;
static inline size_t LI(int s,int e,int V,int r){ return (((size_t)s*(n+1)+e)*(n+1)+V)*3+r; }
static void setLA(int e0,int h0,int U){ auto it=LAc.find({e0*64+h0,U}); if(it!=LAc.end()){ LA=&it->second; return; }
  vector<short> t((size_t)(n+1)*(n+1)*(n+1)*3,-1);
  for(int e=0;e<=n;e++){ int W=U-n+e+e0; if(W>=0&&W+h0<=Wmax) t[LI(n-1,e,U,0)]=min(bud[n-1],Wmax-W-h0); }
  for(int s=n-2;s>=1;s--) for(int e=0;e<=n;e++) for(int V=0;V<=n;V++) for(int r=0;r<3;r++){ int best=-1;
    for(int e2=1;e2<=n;e2++){ int v=V-n+e+e2; if(v<0) continue; if(v>Wmax) break; int h=(e2==n)?n:0,hm=(e2==n)?n:e2-1;
      for(;h<=hm&&v+h<=Wmax;h++) for(int t2=0;t2<=r;t2++){ int V2=2*(e2-h)-t2-V; if(V2<0||V2>n) continue; int q=t[LI(s+1,e2,V2,r-t2)]-v-h; if(q>best) best=q; } }
    t[LI(s,e,V,r)]=best<0?-1:min(best,bud[s]); }
  LA=&(LAc[{e0*64+h0,U}]=t); }
struct Ctx{ const u8*cur; const u8*top; u32 D,O2,D2,S; u32 seen; int oe[24]; };   // oe[c]: other end cell of the run of c (run ends only)
static int stopc=-1;
static int walkRow(Ctx&c,int q);
static int walkUp(Ctx&c,int q){ int m=c.cur[q]; if(m==ME||m>=CU+n) return m; return walkRow(c,m-CU); }
static int walkRow(Ctx&c,int q){ // entered the new row at q from above
  if(q==stopc) return 255;
  int r=c.oe[q]; if(r==q){ return (c.S>>q&1)?ME:CU+q; }
  if(c.D>>r&1){ c.seen|=(1u<<r)|(1u<<q); return walkUp(c,r); }
  return (c.S>>r&1)?ME:CU+r; }
static bool build(Ctx&c,int e,bool done,Key&out){
  memset(out.c,0,48); u8*nc=out.c; u8*nt=out.c+n; c.seen=0; bool complete=false, stubs=false; const u32 O2=c.O2;
  for(int q=0;q<n;q++) if(O2>>q&1){ if(!(c.D2>>q&1)){ nc[q]=1; continue; } stubs=true; int r=c.oe[q];
      if(r==q) nc[q]=(c.D>>q&1)? walkUp(c,q) : ME;
      else if(c.D>>r&1) nc[q]=walkUp(c,r); else if(c.S>>r&1) nc[q]=ME; else nc[q]=CU+r; }
  for(int k=0;k<n;k++){ int m=c.top[k]; nt[k]=(m>=CU&&m<CU+n)? walkRow(c,m-CU) : m; if(nt[k]) stubs=true; }
  int pieces=0;
  for(int q=0;q<n;q++) if((c.S>>q&1)&&!(c.D2>>q&1)){ // an END without a link down: look along the strand
      int r=c.oe[q]; int m; if(r==q) m=walkUp(c,q); else if(c.D>>r&1) m=walkUp(c,r); else m=(c.S>>r&1)?ME:0; if(m==ME) complete=true; }
  if(complete) pieces=1;
  for(int q=0;q<n;q++) if((O2>>q&1)&&(c.D>>q&1)){ int r=c.oe[q]; if(r!=q&&(c.D>>r&1)&&!(c.seen>>q&1)){ // U-turn met by no open strand
      c.seen|=(1u<<q)|(1u<<r); stopc=q; int m=walkUp(c,r); stopc=-1; pieces++; 
      if(m==255){ if(openM) return false; } else { m=walkUp(c,q); if(m!=ME) return false; } } }
  int ne=e+__builtin_popcount(c.S);
  if(pieces){ if(pieces>1||stubs||done) return false; if(openM&&ne!=2) return false; done=true; }
  out.c[2*n]=ne; out.c[2*n+1]=done; return true; }
static int curS, curIdx;
static void oends(u32 O2,int*oe){ for(int c=0;c<n;c++) if((O2>>c&1)&&!(O2>>pr(c)&1)){ int l=c; while(O2>>nx(l)&1) l=nx(l); oe[c]=l; oe[l]=c; } }
static void step(const Key&s,int w,int lim){
  u32 O=0,D=0; for(int c=0;c<n;c++) if(s.c[c]){ O|=1u<<c; if(s.c[c]!=1) D|=1u<<c; }
  int e=s.c[2*n]; bool done=s.c[2*n+1]; int V=__builtin_popcount(D); u32 E=full&~O; u32 M=E;
  Ctx c; c.cur=s.c; c.top=s.c+n; c.D=D;
  while(true){ // M = columns left empty although the row above is empty there
    int v=__builtin_popcount(M); u32 O2=D|(E&~M);
    if(w+v<=lim && O2!=full && !(done&&O2)){
      u32 E2=full&~O2; int h=__builtin_popcount(E2&lf(E2)); int cost=v+h;
      if(w+cost<=lim){ u32 a=lf(O2),b=rg(O2); 
        if(!(O2&a&b&D)){ u32 d1=O2&(a^b), d0=O2&~a&~b; u32 must=d0&~D, may=(d1&~D)|(d0&D);
          int mu=__builtin_popcount(must); int r=maxE-e; int e2=__builtin_popcount(E2);
          if(mu<=r){ oends(O2,c.oe); c.O2=O2;
            auto go=[&](u32 S){ int t2=__builtin_popcount(S); if(t2>r) return; int V2=2*(e2-h)-t2-V; c.S=S; c.D2=(may&~S)|must; 
               if(V2!=__builtin_popcount(c.D2)){ printf("BUG count identity\n"); exit(3); }
               if(w+cost>(*LA)[LI(curS+1,e2,V2,r-t2)]) return; Key o; if(build(c,e,done,o)) L[curS+1].add(o,w+cost,curIdx,O2); };
            go(must); if(mu<r) for(u32 x=may;x;x&=x-1){ u32 p=x&-x; go(must|p); if(mu+1<r) for(u32 y=x&(x-1);y;y&=y-1) go(must|p|(y&-y)); } } } } }
    if(!M) break; M=(M-1)&E; } }
static bool closeUp(const Key&s,int w,u32 U0){
  const u8*cur=s.c; const u8*top=s.c+n; u32 O=0,D=0; for(int c=0;c<n;c++) if(cur[c]){ O|=1u<<c; if(cur[c]!=1) D|=1u<<c; }
  if((O&A0)!=D||D!=U0) return false; if(s.c[2*n]!=maxE) return false; u32 E0=full&~A0; int cost=__builtin_popcount(E0&~O)+__builtin_popcount(E0&lf(E0)); if(w+cost>Wmax) return false;
  if(s.c[2*n+1]) return D==0; if(!D) return false; int links=__builtin_popcount(D),cnt=0; int c=-1; bool down=true;
  if(openM){ for(int i=0;i<n&&c<0;i++) if(cur[i]==ME) c=i; if(c<0){ down=false; for(int i=0;i<n&&c<0;i++) if(top[i]==ME) c=i; } if(c<0) return false; } else c=__builtin_ctz(D);
  int c0=c; while(true){ if(++cnt>links) return false; int m=down?top[c]:cur[c]; if(m==ME) return openM&&cnt==links; if(m>=CU+n){ c=m-CU-n; down=false; } else { c=m-CU; down=true; } if(!openM&&down&&c==c0) return cnt==links; } }
static u64 perA;
static void run0(u32 S,u32 D0,u32 U0,const Key&k){ // row 0 fixed
  u32 E0=full&~A0; int e0=__builtin_popcount(E0),h0=__builtin_popcount(E0&lf(E0)); setLA(e0,h0,__builtin_popcount(U0)); nStarts++;
  L[0].clear(); L[0].add(k,0,0,A0); 
  for(int s=0;s<n-1;s++){ L[s+1].clear(); curS=s; for(size_t i=0;i<L[s].v.size();i++){ curIdx=i; Key x=L[s].v[i].k; step(x,L[s].v[i].w,bud[s+1]); }
    totStates+=L[s+1].v.size(); maxLayer=max<u64>(maxLayer,L[s+1].v.size()); if(L[s+1].v.empty()) return; }
  for(size_t i=0;i<L[n-1].v.size();i++) if(closeUp(L[n-1].v[i].k,L[n-1].v[i].w,U0)){ lay[0]=A0; back(n-1,i); } }
static vector<pair<int,int>> R0;
static void starts(size_t i,u32 S,u32 D0,u32 U0,Key&k){ // give every run of row 0 its two ends
  if(__builtin_popcount(S)>maxE) return;
  if(i==R0.size()){ Key x=k; x.c[2*n]=__builtin_popcount(S); run0(S,D0,U0,x); return; }
  int p=R0[i].first,q=R0[i].second; Key sv=k; u8*c=k.c,*t=k.c+n; u32 P=1u<<p,Q=1u<<q;
  if(p==q){ c[p]=CU+n+p; t[p]=CU+p; starts(i+1,S,D0|P,U0|P,k); k=sv; if(openM){ c[p]=ME; starts(i+1,S|P,D0|P,U0,k); k=sv; t[p]=ME; starts(i+1,S|P,D0,U0|P,k); k=sv; } return; }
  c[p]=CU+q; c[q]=CU+p; starts(i+1,S,D0|P|Q,U0,k); k=sv;
  t[p]=CU+n+q; t[q]=CU+n+p; starts(i+1,S,D0,U0|P|Q,k); k=sv;
  c[p]=CU+n+q; t[q]=CU+p; starts(i+1,S,D0|P,U0|Q,k); k=sv;
  c[q]=CU+n+p; t[p]=CU+q; starts(i+1,S,D0|Q,U0|P,k); k=sv;
  if(openM){ c[p]=ME; starts(i+1,S|Q,D0|P,U0,k); k=sv; c[q]=ME; starts(i+1,S|P,D0|Q,U0,k); k=sv; t[p]=ME; starts(i+1,S|Q,D0,U0|P,k); k=sv; t[q]=ME; starts(i+1,S|P,D0,U0|Q,k); k=sv; } }
static u32 rotl(u32 a,int k){ return ((a<<k)|(a>>(n-k)))&((1u<<n)-1); }
int main(int argc,char**argv){
  if(argc<5||(n=atoi(argv[1]))<3||n>23){ puts("usage: n (3 to 23) ring|open Wmax exist|enum [part nparts]"); return 1; } openM=!strcmp(argv[2],"open"); Wmax=atoi(argv[3]); enumM=!strcmp(argv[4],"enum"); int part=argc>5?atoi(argv[5]):0,np=argc>6?atoi(argv[6]):1;
  full=(1u<<n)-1; maxE=openM?2:0; for(int k=0;k<=n;k++) bud[k]=k*Wmax/n; for(auto&l:L) l.init();
  int cnt=0; 
  for(u32 a=0;a<(1u<<n);a++){ bool rep=true; for(int k=0;k<n&&rep;k++){ if(rotl(a,k)<a) rep=false; } if(rep){ u32 r=0; for(int p=0;p<n;p++) if(a>>p&1) r|=1u<<((n-p)%n); for(int k=0;k<n&&rep;k++) if(rotl(r,k)<a) rep=false; } if(!rep) continue;
    if((cnt++)%np!=part) continue; A0=a; if(a==full) continue; R0.clear(); for(int c=0;c<n;c++) if((a>>c&1)&&!(a>>pr(c)&1)){ int l=c; while(a>>nx(l)&1) l=nx(l); R0.push_back({c,l}); } Key k; memset(k.c,0,48); for(int c=0;c<n;c++) if(a>>c&1) k.c[c]=1; starts(0,0,0,0,k); }
  printf("n=%d %s Wmax=%d (cells >= %d) %s part %d/%d: starts=%llu states=%llu maxlayer=%llu accepted=%llu best=%d\n",n,argv[2],Wmax,(2*n*n-Wmax-(openM?1:0)+2)/3,argv[4],part,np,(unsigned long long)nStarts,(unsigned long long)totStates,(unsigned long long)maxLayer,(unsigned long long)nAccept,bestF);
  if(bestF) printf("%s",bestBoard.c_str());
  if(enumM) for(auto&kv:sols){ // close under translations and the mirror j -> -j
    set<string> all; for(const string&s:kv.second) for(int sw=0;sw<2;sw++){ vector<u8> g(n*n); for(int i=0;i<n;i++)for(int j=0;j<n;j++) g[i*n+j]=(sw?s[i*n+(n-j)%n]:s[i*n+j])=='1'; all.insert(canon(g)); }
    long tot=0; for(const string&s:all){ set<string> orb; vector<u8> g(n*n); for(int i=0;i<n*n;i++) g[i]=s[i]=='1'; int stab=0; for(int a=0;a<n;a++)for(int b=0;b<n;b++){ bool same=true; for(int i=0;i<n&&same;i++)for(int j=0;j<n;j++) if(g[((i+a)%n)*n+(j+b)%n]!=g[i*n+j]){same=false;break;} stab+=same; } tot+=n*n/stab; }
    printf("  cells=%d : %zu translation classes, %ld boards in all\n",kv.first,all.size(),tot);
    if(np>1){ char fn[64]; sprintf(fn,"cls_%d_%s_%d_%d.txt",n,argv[2],kv.first,part); FILE*f=fopen(fn,"w"); for(const string&s:all) fprintf(f,"%s\n",s.c_str()); fclose(f); } }
  return 0;
}
