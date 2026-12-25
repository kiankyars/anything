// schedules.cpp -- METHOD 2: go through the schedules of calls.  No list of networks, no graph library, no "tree bound".
//
//   g++ -O3 -march=native -o schedules schedules.cpp
//   ./schedules 13 5 16              # 13 birds, 5 rounds, at most 16 lines: is there any schedule?
//   ./schedules 13 5 17 -all         # find every network with 17 lines (prints graph6 lines "G ...", with repeats up to renaming)
//   ./schedules 13 5 17 -all 0 8     # only part 0 of 8
//
// Facts used to cut the search (all elementary):
//  (growth)  A piece of news at most doubles its audience in a round.  So after round t it must be known to at least
//            ceil(n / 2^(T-t)) birds.  In particular every bird calls in round 1 or in round 2, because 2^(T-2) < n.
//  (tidy)    Once the lines are fixed, extra calls never hurt.  So we may assume that in no round an installed line has two
//            silent ends.  The film may also be run backwards; so we may assume round 1 has at least as many calls as round T.
//  (budget)  In the end the network is connected.  A connected network with n birds and m lines has m-n+1 more lines than it
//            needs for that, so at most m-n+1 lines may join two birds that were already connected.
//  (names)   Two half-finished schedules that differ only by the names of the birds are the same.
// Rounds 1 and 2 together form alternating paths, alternating rings and doubled calls; these "openings" are listed up to
// names, and for each of them ALL continuations with at most m lines are tried.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <set>
#include <string>
#include <vector>
using namespace std;
typedef uint32_t u32; typedef unsigned long long u64;
#define ctz __builtin_ctz
#define pc __builtin_popcount
static int n,T,m,first_calls; static u32 ALL; static bool want_all=false,stop_;
static u32 adj[20],busy[10];                 // installed lines; who calls in round t
static u32 comp[20]; static int rings,max_rings;   // connected parts of the network so far; lines that closed a ring
static signed char mate[10][20];             // mate[t][i] = partner of i in round t, or -1
static u64 nodes[10],full[10],kept[10],found; static set<string> nets;

// ---- 32 small counters at once: counter a = number of birds (in some set) that know piece of news a
typedef uint8_t V __attribute__((vector_size(32)));      // understood by g++ and clang++
static V tabA[1024],tabB[1024];
static inline V vec(u32 K){ return tabA[K&1023]|tabB[K>>10]; }
static inline V smaller(V a,V b){ V c=(V)(a<b); return (a&c)|(b&~c); }
static inline bool all_at_least(V a,V b){ V c=(V)(a>=b); u64 w[4]; memcpy(w,&c,32); return (w[0]&w[1]&w[2]&w[3])==~0ull; }

// ---- names: the calls so far are a graph whose edges carry round numbers, each number at most once at each bird.  Its smallest
//      "walk record" (start at any bird, follow the calls in the order of the rounds, number the birds as they appear) is a name.
struct Names{ int len=0; vector<uint8_t> store; vector<u32> tab; size_t cnt=0;       // exact set of records (no reliance on hashes)
  static u64 h(const uint8_t*p,int L){ u64 x=1469598103934665603ull; for(int i=0;i<L;i++) x=(x^p[i])*1099511628211ull; return x^(x>>29); }
  bool add(const uint8_t*p,int L){
    if(!len){ len=L; tab.assign(1<<12,0); }
    if(cnt*2>tab.size()){ vector<u32> t2(tab.size()*2,0); for(u32 e:tab) if(e){ size_t q=h(&store[(size_t)(e-1)*len],len)&(t2.size()-1); while(t2[q]) q=(q+1)&(t2.size()-1); t2[q]=e; } tab.swap(t2); }
    size_t q=h(p,L)&(tab.size()-1);
    while(tab[q]){ if(!memcmp(&store[(size_t)(tab[q]-1)*len],p,L)) return false; q=(q+1)&(tab.size()-1); }
    store.insert(store.end(),p,p+L); tab[q]=++cnt; return true; } };
static Names seen[10];
static bool fresh(int t){
  uint8_t out[200]; int L=0; u32 left=ALL; vector<string> parts;
  while(left){ u32 comp=0,fr=1u<<ctz(left); string best;
    while(fr){ comp|=fr; u32 nx=0; for(u32 x=fr;x;x&=x-1) for(int s=1;s<=t;s++){ int w=mate[s][ctz(x)]; if(w>=0) nx|=1u<<w; } fr=nx&~comp; }
    left&=~comp;
    for(u32 x=comp;x;x&=x-1){ signed char lab[20]; memset(lab,-1,20); int ord[20],c=0; lab[ctz(x)]=0; ord[c++]=ctz(x);
      char buf[200]; int b=0,cmp=best.empty()?-1:0; bool bad=false;
      for(int q=0;q<c&&!bad;q++) for(int s=1;s<=t;s++){ int w=mate[s][ord[q]]; uint8_t e=31; if(w>=0){ if(lab[w]<0){ lab[w]=c; ord[c++]=w; } e=lab[w]; }
        if(cmp==0){ uint8_t f=best[b]; if(e<f) cmp=-1; else if(e>f){ bad=true; break; } } buf[b++]=e; }
      if(!bad&&cmp<0) best.assign(buf,b); }
    parts.push_back(best); }
  sort(parts.begin(),parts.end()); for(auto&c:parts){ memcpy(out+L,c.data(),c.size()); L+=c.size(); }
  return seen[t].add(out,L);
}

static string graph6(){ string s(1,char(63+n)); int k=0,b=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++){ b=b<<1|(adj[i]>>j&1); if(++k%6==0){ s+=char(63+b); b=0; } } if(k%6) s+=char(63+(b<<(6-k%6))); return s; }
// (budget) installing and removing a line, with a count of the lines that closed a ring
struct Undo{ u32 ci=0,cj=0; bool ring=false; };
static inline bool install(int i,int j,Undo&u){
  u.ring=comp[i]>>j&1; if(u.ring){ if(rings>=max_rings) return false; rings++; }
  else { u.ci=comp[i]; u.cj=comp[j]; u32 c=u.ci|u.cj; for(u32 x=c;x;x&=x-1) comp[ctz(x)]=c; }
  adj[i]|=1u<<j; adj[j]|=1u<<i; return true; }
static inline void remove_(int i,int j,const Undo&u){
  adj[i]&=~(1u<<j); adj[j]&=~(1u<<i); if(u.ring) rings--; else { for(u32 x=u.ci;x;x&=x-1) comp[ctz(x)]=u.ci; for(u32 x=u.cj;x;x&=x-1) comp[ctz(x)]=u.cj; } }
// a new line first used in round t must not have had two silent ends in an earlier round
static inline bool tidy(int t,int i,int j){ for(int s=1;s<t;s++) if(!((busy[s]>>i|busy[s]>>j)&1)) return false; return true; }
static void next_round(int t,const u32*K,int lines);

static void last_round(const u32*K,u32 open,int lines,int calls){   // every bird that still misses something needs a partner
  nodes[T]++; u32 inc=0; for(u32 x=open;x;x&=x-1) if(K[ctz(x)]!=ALL) inc|=1u<<ctz(x);
  if(!inc){ found++; nets.insert(graph6()); if(!want_all) stop_=true; return; }
  if(calls>=first_calls) return;
  int i=ctz(inc);
  for(u32 x=open&~(1u<<i);x;x&=x-1){ int j=ctz(x); if((K[i]|K[j])!=ALL) continue; bool nw=!(adj[i]>>j&1);
    Undo u; if(nw&&(!tidy(T,i,j)||!install(i,j,u))) continue;
    last_round(K,open&~(1u<<i)&~(1u<<j),lines+nw,calls+1);
    if(nw) remove_(i,j,u);
    if(stop_) return; }
}
// Round t<T: K = knowledge before, N = knowledge after (for birds already decided), open = undecided birds, idle = silent birds;
// done / und = audiences among decided birds (new knowledge) / undecided birds (old knowledge).
static void decide(int t,V need,const u32*K,u32*N,u32 open,u32 idle,V done,V und,int lines){
  nodes[t]++;
  V pot=done+smaller(und+und,V{}+(uint8_t)pc(open));   // best possible audience of each piece of news after this round
  if(!all_at_least(pot,need)) return;                  // (growth) violated
  if(!open){ full[t]++; busy[t]=ALL&~idle; if(t<T-1&&!fresh(t)) return; /* the last check is quicker than finding a name */ kept[t]++; u32 K2[20]; memcpy(K2,N,sizeof(u32)*n); next_round(t+1,K2,lines); return; }
  // decide next about a holder of the piece of news that is closest to being lost
  uint8_t sl[32],un[32]; V slack=pot-need; memcpy(sl,&slack,32); memcpy(un,&und,32);
  int i=ctz(open),bs=255; for(int a=0;a<n;a++) if(un[a]&&sl[a]<bs){ bs=sl[a]; for(u32 x=open;x;x&=x-1) if(K[ctz(x)]>>a&1){ i=ctz(x); break; } }
  u32 rest=open&~(1u<<i);
  for(u32 x=rest;x;x&=x-1){ int j=ctz(x); bool nw=!(adj[i]>>j&1);
    Undo u; if(nw&&(!tidy(t,i,j)||!install(i,j,u))) continue;
    N[i]=N[j]=K[i]|K[j]; mate[t][i]=j; mate[t][j]=i; V v=vec(N[i]);
    decide(t,need,K,N,rest&~(1u<<j),idle,done+v+v,und-vec(K[i])-vec(K[j]),lines+nw);
    if(nw) remove_(i,j,u);
    if(stop_) return; }
  if(!(adj[i]&idle)){ N[i]=K[i]; mate[t][i]=-1; decide(t,need,K,N,rest,idle|1u<<i,done+vec(K[i]),und-vec(K[i]),lines); }
}
static void next_round(int t,const u32*K,int lines){
  if(t==T){ last_round(K,ALL,lines,0); return; }
  V und={},pad; for(int i=0;i<n;i++) und+=vec(K[i]);
  for(int a=0;a<32;a++) pad[a]=a<n?0:100;              // counters beyond n are padding
  u32 N[20]; int need=(n+(1<<(T-t))-1)>>(T-t);
  decide(t,V{}+(uint8_t)need,K,N,ALL,0,pad,und,lines);
}

struct Piece{ int k; vector<pair<int,int>> a,b; };                  // k birds, their calls in round 1 and in round 2
static vector<Piece> P; static u64 openings=0; static int part=0,parts=1;
static void play_opening(const vector<int>&choice){
  int off=0; vector<pair<int,int>> M[3];
  for(int c:choice){ for(auto&p:P[c].a) M[1].push_back({p.first+off,p.second+off}); for(auto&p:P[c].b) M[2].push_back({p.first+off,p.second+off}); off+=P[c].k; }
  memset(adj,0,sizeof adj); memset(mate,-1,sizeof mate); u32 K[20]; for(int i=0;i<n;i++) K[i]=1u<<i; int lines=0; rings=0; max_rings=99; for(int i=0;i<n;i++) comp[i]=1u<<i;
  for(int t=1;t<=2;t++){ busy[t]=0; for(auto&p:M[t]){ int i=p.first,j=p.second; K[i]=K[j]=K[i]|K[j]; busy[t]|=1u<<i|1u<<j; mate[t][i]=j; mate[t][j]=i;
      if(!(adj[i]>>j&1)){ Undo u; lines++; install(i,j,u); } } }
  max_rings=m-n+1; if(rings>max_rings||openings++%parts!=(u64)part) return;
  first_calls=M[1].size(); stop_=false; u64 before=found; next_round(3,K,lines);
  printf("opening %llu: %zu calls, then %zu calls, %d lines -> %s\n",openings-1,M[1].size(),M[2].size(),lines,found>before?"WORKS":"impossible"); fflush(stdout);
}
static void list_openings(size_t c,int left,vector<int>&ch){
  if(!left){ play_opening(ch); return; } if(c==P.size()) return;
  for(int q=left/P[c].k;q>=0;q--){ ch.insert(ch.end(),q,(int)c); list_openings(c+1,left-q*P[c].k,ch); ch.resize(ch.size()-q); }
}
int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage: schedules n T m [-all] [part parts]\n"); return 1; }
  n=atoi(argv[1]); T=atoi(argv[2]); m=atoi(argv[3]); int q=4; if(argc>q&&!strcmp(argv[q],"-all")){ want_all=true; q++; } if(argc>q+1){ part=atoi(argv[q]); parts=atoi(argv[q+1]); }
  if(n>20||T<3||(1<<(T-2))>=n){ fprintf(stderr,"needs n<=20, T>=3 and 2^(T-2)<n\n"); return 1; }
  ALL=(1u<<n)-1;
  for(u32 K=0;K<1024;K++) for(int i=0;i<32;i++){ tabA[K][i]=i<10?K>>i&1:0; tabB[K][i]=i>=10&&i<20?K>>(i-10)&1:0; }
  P.push_back({2,{{0,1}},{{0,1}}});                                 // the same call twice
  for(int k=3;k<=n;k++){ Piece p{k,{},{}},r{k,{},{}}; for(int i=0;i+1<k;i++){ (i%2?p.b:p.a).push_back({i,i+1}); (i%2?r.a:r.b).push_back({i,i+1}); }
    P.push_back(p);                                                 // path that begins with a round-1 call
    if(k%2==0){ P.push_back(r); p.b.push_back({0,k-1}); P.push_back(p); } } // path that begins and ends in round 2; ring
  vector<int> ch; list_openings(0,n,ch);
  for(auto&s:nets) printf("G %s\n",s.c_str());
  for(int t=3;t<T-1;t++) printf("rounds 1-%d: %llu half-finished schedules, %llu up to names\n",t,full[t],kept[t]);
  if(T>3) printf("rounds 1-%d: %llu almost finished schedules, each checked for a possible last round\n",T-1,full[T-1]);
  printf("n=%d T=%d at most %d lines, part %d/%d: %llu openings, %llu successful schedules, %zu labelled networks\n",n,T,m,part,parts,openings,found,nets.size());
}
