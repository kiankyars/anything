// check_diagonals.cpp : a cross-check with a different geometry: the board is swept along its diagonals.
// Written from the definition alone, before reading any proof or program in this folder.
// Longest open snakes / rings on the n x n torus.  Layer s = cells with i+j = s (mod n), position p = j.
// Cell (s,p) touches (s+1,p), (s+1,p+1), (s-1,p), (s-1,p-1); no two cells of one layer touch.
//
// WASTE W = number of touching pairs of empty cells.  Counting contacts twice:  3k = 2n^2 - W (ring),  3k = 2n^2 - W - 1 (open).
// CUT: if the n layer gaps waste w_1..w_n with sum W, then for some choice of layer 0 the first k gaps waste <= kW/n (cycle lemma).
// Every snake that is found is checked cell by cell against the definition (validate).
// usage: check_diagonals n ring|open Wmax exist|enum [part nparts]
//   e.g. check_diagonals 13 open 25 exist  (no open snake of 104)     check_diagonals 17 ring 17 enum  (187 cells, 68 rings)
//   parts: split the work by first layer; an "enum" in parts also writes the boards it found (one per line, up to shifts) to cls_*.txt
//   compile: g++ -O3 -march=native -o check_diagonals check_diagonals.cpp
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
  nAccept++; vector<u8> g(n*n,0); for(int s=0;s<n;s++) for(int p=0;p<n;p++) if(lay[s]>>p&1) g[((s-p+n)%n)*n+p]=1;
  int F; if(!validate(g,F)){ printf("BUG: accepted board fails the definition check\n"); for(int i=0;i<n;i++){for(int j=0;j<n;j++)putchar(g[i*n+j]?'X':'.');puts("");} exit(2); }
  if(F>bestF){ bestF=F; bestBoard.clear(); for(int i=0;i<n;i++){ for(int j=0;j<n;j++) bestBoard+=g[i*n+j]?'X':'.'; bestBoard+='\n'; } }
  if(enumM) sols[F].insert(canon(g));
}
static void back(int s,int idx){              // L[s].v[idx] describes layer s; fill lay[s] and go back
  if(s==0){ accept(); return; }
  for(int l=L[s].head[idx]; l>=0; l=L[s].links[l].next){ lay[s]=L[s].links[l].B; back(s-1,L[s].links[l].prev); if(!enumM) return; }
}

// Look-ahead from two exact counts.  Layer s has e empties and m contacts down to layer s+1 (= sum of demands).  Then
//   waste of the gap  W = m - 2n + 2e + 2e'   and   m' = 2(n-e') - (ENDs in layer s+1) - m .
// LA[s][e][m][r] = largest waste allowed so far at layer s so that SOME sequence of (e,m) reaches layer 0 again within all budgets.
static map<pair<int,int>,vector<short>> LAc; static vector<short>*LA=nullptr;
static inline size_t LI(int s,int e,int m,int r){ return (((size_t)s*(n+1)+e)*(2*n+1)+m)*3+r; }
static void setLA(int e0,int M0){ auto it=LAc.find({e0,M0}); if(it!=LAc.end()){ LA=&it->second; return; }
  vector<short> t((size_t)(n+1)*(n+1)*(2*n+1)*3,-1);
  for(int e=0;e<=n;e++){ int m=M0; if(m<0||m>2*n) break; int W=m-2*n+2*e+2*e0; if(W>=0&&W<=Wmax) t[LI(n-1,e,m,0)]=min(bud[n-1],Wmax-W); }
  for(int s=n-2;s>=1;s--) for(int e=0;e<=n;e++) for(int m=0;m<=2*n;m++) for(int r=0;r<3;r++){ int best=-1;
    for(int e2=0;e2<=n;e2++){ int W=m-2*n+2*e+2*e2; if(W<0) continue; if(W>Wmax) break; for(int t2=0;t2<=r;t2++){ int m2=2*(n-e2)-t2-m; if(m2<0) continue; int v=t[LI(s+1,e2,m2,r-t2)]-W; if(v>best) best=v; } }
    t[LI(s,e,m,r)]=best<0?-1:min(best,bud[s]); }
  LA=&(LAc[{e0,M0}]=t); }
struct Ctx{ const u8*cur; const u8*top; u32 A,B; u8 dem[24]; int u[24]; u32 endm; u32 seen; };
static inline int pr(int q){return q?q-1:n-1;} static inline int nx(int p){return p+1<n?p+1:0;}
static int walkUp(Ctx&c,int p,int q);
static int stopq=-1;
static int walkDown(Ctx&c,int q,int from){
  if(q==stopq) return 255;
  if(c.u[q]==1) return (c.endm>>q&1)? ME : CU+q;
  c.seen|=1u<<q; int p2=(from==q)?pr(q):q; return walkUp(c,p2,q);
}
static int walkUp(Ctx&c,int p,int q){
  if(c.dem[p]==2){ int q2=(q==p)?nx(p):p; return walkDown(c,q2,p); }
  int m=c.cur[p]; if(m==ME) return ME; if(m>=CU+n) return m; int p2=m-CU; int q2=(c.B>>p2&1)?p2:nx(p2); return walkDown(c,q2,p2);
}
// one transition with chosen next layer B and END set endm. returns false if impossible
static bool build(Ctx&c,int e,bool done,Key&out){
  const u32 B=c.B; memset(out.c,0,48); u8*nc=out.c; u8*nt=out.c+n; c.seen=0; bool complete=false; bool stubs=false;
  for(int q=0;q<n;q++) if(B>>q&1){
    bool en=c.endm>>q&1;
    if(c.u[q]==2){ nc[q]=D0; }
    else if(c.u[q]==0){ nc[q]=en?ME:D2; stubs=true; }
    else { int p=(c.A>>q&1)?q:pr(q); int r=walkUp(c,p,q); if(en){ nc[q]=D0; if(r==ME) complete=true; } else { nc[q]=r; stubs=true; } }
  }
  for(int k=0;k<n;k++){ int m=c.top[k]; if(m>=CU&&m<CU+n){ int p2=m-CU; int q2=(B>>p2&1)?p2:nx(p2); nt[k]=walkDown(c,q2,p2); } else nt[k]=m; if(nt[k]) stubs=true; }
  // cells met by no open strand: they lie on a closed ring or on a finished END-END path
  for(int q=0;q<n;q++) if((B>>q&1)&&c.u[q]==2&&!(c.seen>>q&1)){
     if(complete) return false;                       // a second finished piece
     c.seen|=1u<<q; stopq=q; int r=walkUp(c,q,q);
     if(r==255){ stopq=-1; if(openM) return false; } else { r=walkUp(c,pr(q),q); stopq=-1; if(r!=ME) return false; }
     complete=true; }
  int ne=e+__builtin_popcount(c.endm);
  if(complete){ if(stubs||done) return false; if(openM&&ne!=2) return false;
     done=true; }
  out.c[2*n]=ne; out.c[2*n+1]=done; return true;
}
static int curS; static int curIdx;
static void emit(const Key&s,int w,u32 A,u32 B,int cost){     // B = next layer
  int e=s.c[2*n]; bool done=s.c[2*n+1]; if(done&&B) return;
  Ctx c; c.cur=s.c; c.top=s.c+n; c.A=A; c.B=B; for(int p=0;p<n;p++) c.dem[p]=s.c[p]==E||s.c[p]==D0?0:(s.c[p]==D2?2:1);
  int m=0; for(int p=0;p<n;p++) m+=c.dem[p]; int e2=n-__builtin_popcount(B); int r=openM?2-e:0;
  auto ok=[&](int t2){ int m2=2*(n-e2)-t2-m; return m2>=0 && r-t2>=0 && w+cost<=(*LA)[LI(curS+1,e2,m2,r-t2)]; };
  bool k0=ok(0),k1=r>=1&&ok(1),k2=r>=2&&ok(2); if(!k0&&!k1&&!k2) return;
  u32 can=0; for(int q=0;q<n;q++){ c.u[q]=(A>>q&1)+(A>>pr(q)&1); if((B>>q&1)&&c.u[q]<=1) can|=1u<<q; }
  Key o; c.endm=0; if(k0&&build(c,e,done,o)) L[curS+1].add(o,w+cost,curIdx,B);
  if(openM&&e<2&&(k1||k2)){ for(int q=0;q<n;q++) if(can>>q&1){ c.endm=1u<<q; if(k1&&build(c,e,done,o)) L[curS+1].add(o,w+cost,curIdx,B);
      if(e==0&&k2) for(int r=q+1;r<n;r++) if(can>>r&1){ c.endm=(1u<<q)|(1u<<r); if(build(c,e,done,o)) L[curS+1].add(o,w+cost,curIdx,B); } } }
}
static void recNext(const Key&s,int w,u32 A,int p,int bp,int b0,u32 B,int cost,int lim){
  if(p==n){ if(bp==b0) emit(s,w,A,B&((1u<<n)-1),cost); return; }
  if(A>>p&1){ int d=(s.c[p]==D0)?0:(s.c[p]==D2?2:1); int nb=d-bp; if(nb<0||nb>1) return; recNext(s,w,A,p+1,nb,b0,B|((u32)nb<<(p+1)),cost,lim); }
  else for(int nb=0;nb<2;nb++){ int c=cost+2-bp-nb; if(w+c<=lim) recNext(s,w,A,p+1,nb,b0,B|((u32)nb<<(p+1)),c,lim); }
}
static bool closeUp(const Key&s,int w,u32 A){        // next layer is layer 0 again
  const u8*cur=s.c; const u8*top=s.c+n; const u32 B=A0; int e=s.c[2*n]; bool done=s.c[2*n+1]; int cost=0; int edges=0;
  if(openM&&e!=2) return false;
  int dem[24],u[24];
  for(int p=0;p<n;p++){ int b=(B>>p&1)+(B>>nx(p)&1); if(A>>p&1){ dem[p]=cur[p]==D0?0:(cur[p]==D2?2:1); if(b!=dem[p]) return false; edges+=b; } else cost+=2-b; }
  if(w+cost>Wmax) return false;
  for(int q=0;q<n;q++){ u[q]=(A>>q&1)+(A>>pr(q)&1); if(B>>q&1){ int d=top[q]==0?0:(top[q]==D2?2:1); if(u[q]!=d) return false; } }
  if(done) return edges==0;
  if(edges==0) return false;
  // walk through the glued gap; state = (going up from parent p, reached via child q) ...
  int cnt=0; int p,q; int startp=-1,startq=-1;
  // moves: atUp(p,q): we crossed edge q->p upward; atDown(q,p): crossed p->q downward
  bool goDown; 
  if(openM){ // start at an END stub
    int f=-1; bool isTop=false; for(int i=0;i<n;i++) if(cur[i]==ME){f=i;break;} if(f<0){ for(int i=0;i<n;i++) if(top[i]==ME){f=i;isTop=true;break;} } if(f<0) return false;
    if(!isTop){ p=f; q=(B>>p&1)?p:nx(p); goDown=true; } else { q=f; p=(A>>q&1)?q:pr(q); goDown=false; }
  } else { p=0; while(!(A>>p&1)||dem[p]==0) p++; q=(B>>p&1)?p:nx(p); goDown=true; startp=p; startq=q; }
  while(1){ cnt++; if(cnt>edges) return false;
    if(goDown){ // now in layer-0 cell q, came from parent p
      int m=top[q];
      if(m==D2){ p=(p==q)?pr(q):q; goDown=false; }
      else if(m==ME) return openM&&cnt==edges;
      else if(m>=CU+n){ q=m-CU-n; p=(A>>q&1)?q:pr(q); goDown=false; }
      else { p=m-CU; q=(B>>p&1)?p:nx(p); goDown=true; }
    } else { // now in last-layer cell p, came from child q
      int m=cur[p];
      if(m==D2){ q=(q==p)?nx(p):p; goDown=true; }
      else if(m==ME) return openM&&cnt==edges;
      else if(m>=CU+n){ q=m-CU-n; p=(A>>q&1)?q:pr(q); goDown=false; }
      else { p=m-CU; q=(B>>p&1)?p:nx(p); goDown=true; }
    }
    if(!openM && goDown && p==startp && q==startq) return cnt==edges;
  }
}
static u32 rotl(u32 a,int k){ return ((a<<k)|(a>>(n-k)))&((1u<<n)-1); }
static void runFrom(){                      // L[1] is filled
  curS=1;
  for(int s=1;s<n-1;s++){ L[s+1].clear(); curS=s; int lim=bud[s+1];
    for(size_t i=0;i<L[s].v.size();i++){ curIdx=i; Key k=L[s].v[i].k; int w=L[s].v[i].w; u32 A=0; for(int p=0;p<n;p++) if(k.c[p]) A|=1u<<p; for(int b0=0;b0<2;b0++) recNext(k,w,A,0,b0,b0,b0,0,lim); }
    totStates+=L[s+1].v.size(); maxLayer=max<u64>(maxLayer,L[s+1].v.size()); if(L[s+1].v.empty()) return; }
  for(size_t i=0;i<L[n-1].v.size();i++){ const Key&k=L[n-1].v[i].k; u32 A=0; for(int p=0;p<n;p++) if(k.c[p]) A|=1u<<p; if(closeUp(k,L[n-1].v[i].w,A)){ lay[0]=A0; back(n-1,i); } }
}
static void starts(int p,int bp,int b0,u32 B,int cost,int lim){ // choose layer 1 = B
  if(p<n){ if(A0>>p&1){ for(int nb=0;nb<2;nb++) starts(p+1,nb,b0,B|((u32)nb<<(p+1)),cost,lim); }
    else for(int nb=0;nb<2;nb++){ int c=cost+2-bp-nb; if(c<=lim) starts(p+1,nb,b0,B|((u32)nb<<(p+1)),c,lim); } return; }
  if(bp!=b0) return; B&=(1u<<n)-1; nStarts++;
  u32 can=0; int dd[24]; for(int q=0;q<n;q++){ dd[q]=(B>>q&1)+(B>>nx(q)&1); if((A0>>q&1)&&dd[q]<=1) can|=1u<<q; }
  vector<u32> es{0}; if(openM) for(int q=0;q<n;q++) if(can>>q&1){ es.push_back(1u<<q); for(int r=q+1;r<n;r++) if(can>>r&1) es.push_back((1u<<q)|(1u<<r)); }
  L[1].clear();
  for(u32 em:es){ Key k; memset(k.c,0,48);
    for(int q=0;q<n;q++) if(A0>>q&1){ bool en=em>>q&1;
      if(dd[q]==2) k.c[q]=D2; else if(dd[q]==1){ if(en) k.c[q]=ME; else { k.c[q]=CU+n+q; k.c[n+q]=CU+q; } } else { k.c[q]=D0; k.c[n+q]=en?ME:D2; } }
    int t0=__builtin_popcount(em), m0=0; for(int q=0;q<n;q++) if(A0>>q&1) m0+=dd[q]; int a0=__builtin_popcount(A0); setLA(n-a0,2*a0-t0-m0);
    k.c[2*n]=t0; L[1].clear(); curS=0; curIdx=0; emit(k,0,A0,B,cost); runFrom(); }
}
int main(int argc,char**argv){
  if(argc<5||(n=atoi(argv[1]))<3||n>23){ puts("usage: n (3 to 23) ring|open Wmax exist|enum [part nparts]"); return 1; } openM=!strcmp(argv[2],"open"); Wmax=atoi(argv[3]); enumM=!strcmp(argv[4],"enum"); int part=argc>5?atoi(argv[5]):0,np=argc>6?atoi(argv[6]):1;
  for(int k=0;k<=n;k++) bud[k]=k*Wmax/n; for(auto&l:L) l.init();
  int cnt=0; 
  for(u32 a=0;a<(1u<<n);a++){ bool rep=true; for(int k=0;k<n&&rep;k++){ if(rotl(a,k)<a) rep=false; } if(rep){ u32 r=0; for(int p=0;p<n;p++) if(a>>p&1) r|=1u<<((n-p)%n); for(int k=0;k<n&&rep;k++) if(rotl(r,k)<a) rep=false; } if(!rep) continue;
    if((cnt++)%np!=part) continue; A0=a; for(int b0=0;b0<2;b0++) starts(0,b0,b0,b0,0,bud[1]); }
  printf("n=%d %s Wmax=%d (cells >= %d) %s part %d/%d: starts=%llu states=%llu maxlayer=%llu accepted=%llu best=%d\n",n,argv[2],Wmax,(2*n*n-Wmax-(openM?1:0)+2)/3,argv[4],part,np,(unsigned long long)nStarts,(unsigned long long)totStates,(unsigned long long)maxLayer,(unsigned long long)nAccept,bestF);
  if(bestF) printf("%s",bestBoard.c_str());
  if(enumM) for(auto&kv:sols){ // close under translations and the swap (i,j)->(j,i)
    set<string> all; for(const string&s:kv.second) for(int sw=0;sw<2;sw++){ vector<u8> g(n*n); for(int i=0;i<n;i++)for(int j=0;j<n;j++) g[i*n+j]=(sw?s[j*n+i]:s[i*n+j])=='1'; all.insert(canon(g)); }
    long tot=0; for(const string&s:all){ set<string> orb; vector<u8> g(n*n); for(int i=0;i<n*n;i++) g[i]=s[i]=='1'; int stab=0; for(int a=0;a<n;a++)for(int b=0;b<n;b++){ bool same=true; for(int i=0;i<n&&same;i++)for(int j=0;j<n;j++) if(g[((i+a)%n)*n+(j+b)%n]!=g[i*n+j]){same=false;break;} stab+=same; } tot+=n*n/stab; }
    printf("  cells=%d : %zu translation classes, %ld boards in all\n",kv.first,all.size(),tot);
    if(np>1){ char fn[64]; sprintf(fn,"cls_%d_%s_%d_%d.txt",n,argv[2],kv.first,part); FILE*f=fopen(fn,"w"); for(const string&s:all) fprintf(f,"%s\n",s.c_str()); fclose(f); } }
  return 0;
}
