// networks.cpp -- METHOD 1: go through the networks.
// Reads graphs (graph6 format, one per line) and decides for each one, exhaustively, whether its birds can finish the
// gossip in T rounds.  Every network that can is printed together with a schedule of calls.
//
//   g++ -O3 -march=native -o networks networks.cpp
//   geng -c -q 13 16:16 | ./networks 5            # geng is part of nauty, https://pallini.di.uniroma1.it
//   geng -c -q 13 16:16 | ./networks 5 -plain     # same, without the "tree bound" shortcut (slower)
//
// How one network is decided: try all sequences of T rounds, where a round is a maximal set of disjoint calls (an extra call
// never hurts).  A branch is cut as soon as some piece of news, known to the birds in S after round t, could not reach
// everybody within the T-t rounds left even if all calls were made for its benefit alone ("good" below, computed exactly).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;
typedef uint32_t u32; typedef unsigned long long u64;
#define ctz __builtin_ctz
#define pc __builtin_popcount
static int n,T; static u32 adj[32],ALL;
struct Round{ signed char mate[20]; };          // mate[i] = the bird that i talks to, or i itself
static vector<Round> rounds; static signed char cur[32];

static void list_rounds(int v,u32 used,u32 idle){ // all maximal sets of disjoint calls
  while(v<n&&(used>>v&1)) v++;
  if(v>=n){ Round m; for(int i=0;i<n;i++) m.mate[i]=cur[i]; rounds.push_back(m); return; }
  for(u32 x=adj[v]&~used&~idle&~((2u<<v)-1);x;x&=x-1){ int w=ctz(x); cur[v]=w; cur[w]=v;
    list_rounds(v+1,used|1u<<v|1u<<w,idle); cur[v]=v; cur[w]=w; }
  if(!(adj[v]&idle)) list_rounds(v+1,used,idle|1u<<v);
}

static vector<u32> stamp[8]; static vector<unsigned char> value[8]; static u32 now=0;
static bool good(int k,u32 S){                    // can news known exactly to S reach everybody in k more rounds?
  if(S==ALL) return true;
  if(k==0||((u64)pc(S)<<k)<(u64)n) return false;  // the audience at most doubles
  if(stamp[k][S]==now) return value[k][S];
  bool ok=true; u32 R=S;                          // nobody may be more than k calls away
  for(int i=0;i<k&&R!=ALL;i++){ u32 N=R; for(u32 x=R;x;x&=x-1) N|=adj[ctz(x)]; R=N; }
  if(R!=ALL) ok=false;
  if(ok){ ok=false; for(const Round&m:rounds){ u32 r=S; for(u32 x=S;x;x&=x-1) r|=1u<<m.mate[ctz(x)]; if(r!=S&&good(k-1,r)){ ok=true; break; } } }
  stamp[k][S]=now; value[k][S]=ok; return ok;
}

// Tree bound: F[k][w][s] = the most birds that w (just informed by its s-th friend) can be responsible for within k more
// rounds if no two chains of calls ever met.  It is never too small, so a network failing it can be thrown away at once.
static int nb[32][32],dg[32],slot[32][32],F[9][32][33];
static void tree_bound(){
  for(int v=0;v<n;v++){ dg[v]=0; for(u32 x=adj[v];x;x&=x-1){ int w=ctz(x); slot[v][w]=dg[v]; nb[v][dg[v]++]=w; } }
  for(int v=0;v<n;v++) for(int s=0;s<=dg[v];s++) F[0][v][s]=1;
  static int best[1<<16];
  for(int k=1;k<=T;k++) for(int w=0;w<n;w++){ int d=dg[w]; best[0]=0;
    for(int M=1;M<1<<d;M++){ int i=pc(M); best[M]=-1; if(i>k) continue;           // M = the friends called in rounds 1..i
      for(int x=M;x;x&=x-1){ int a=ctz(x),y=nb[w][a]; best[M]=max(best[M],best[M&~(1<<a)]+F[k-i][y][slot[y][w]]); } }
    for(int s=0;s<=d;s++){ int b=0; for(int M=0;M<1<<d;M++) if(s==d||!(M>>s&1)) b=max(b,best[M]); F[k][w][s]=1+b; } }
}
static bool cover(u32 must,u32 freeb,const u32*a){ // disjoint calls along a[] that reach every bird in "must"?
  if(!must) return true;
  int v=ctz(must);
  for(u32 x=must;x;x&=x-1) if(pc(a[ctz(x)]&freeb)<pc(a[v]&freeb)) v=ctz(x);
  for(u32 x=a[v]&freeb;x;x&=x-1){ int w=ctz(x); u32 z=~(1u<<v)&~(1u<<w); if(cover(must&z,freeb&z,a)) return true; }
  return false;
}
static bool tree_test(){                          // is there a first round that the tree bound does not forbid?
  tree_bound(); u32 must=0,a[32];
  for(int v=0;v<n;v++){ if(F[T][v][dg[v]]<n) return false; if(F[T-1][v][dg[v]]<n) must|=1u<<v;
    a[v]=0; for(int s=0;s<dg[v];s++){ int w=nb[v][s]; if(F[T-1][v][s]+F[T-1][w][slot[w][v]]>=n) a[v]|=1u<<w; } }
  return cover(must,ALL,a);
}

static int plan[8];
static bool dfs(int t,const u32*K){               // K[i] = the news known to bird i after t rounds
  for(size_t q=0;q<rounds.size();q++){ const Round&m=rounds[q]; u32 K2[20]; bool ok=true;
    for(int i=0;i<n;i++) K2[i]=K[i]|K[(int)m.mate[i]];
    if(t+1==T){ for(int i=0;i<n;i++) ok&=K2[i]==ALL; if(ok){ plan[t]=q; return true; } continue; }
    u32 D[20]={0}; for(int i=0;i<n;i++) for(u32 x=K2[i];x;x&=x-1) D[ctz(x)]|=1u<<i;   // D[a] = audience of news a
    for(int a=0;a<n&&ok;a++) ok=good(T-t-1,D[a]);
    if(!ok) continue;
    plan[t]=q; if(dfs(t+1,K2)) return true; }
  return false;
}
int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"usage: geng -c -q n m:m | networks T [-plain]\n"); return 1; }
  T=atoi(argv[1]); bool plain=argc>2&&!strcmp(argv[2],"-plain"); char line[256]; u64 count=0,searched=0,yes=0;
  while(fgets(line,sizeof line,stdin)){
    line[strcspn(line,"\r\n")]=0; if(!line[0]||line[0]=='>') continue;
    n=line[0]-63; ALL=(1u<<n)-1; memset(adj,0,sizeof adj); int k=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++,k++) if((line[1+k/6]-63)>>(5-k%6)&1){ adj[i]|=1u<<j; adj[j]|=1u<<i; }
    count++;
    if(stamp[1].size()<(size_t)ALL+1) for(int i=1;i<8;i++){ stamp[i].assign(ALL+1,0); value[i].assign(ALL+1,0); }
    if(!plain&&!tree_test()) continue;
    now++; searched++; rounds.clear(); for(int i=0;i<n;i++) cur[i]=i; list_rounds(0,0,0);
    bool ok=true; for(int v=0;v<n&&ok;v++) ok=good(T,1u<<v);
    u32 K[20]; for(int i=0;i<n;i++) K[i]=1u<<i;
    if(ok&&dfs(0,K)){ yes++; printf("%s",line);
      for(int t=0;t<T;t++){ printf(" |"); for(int i=0;i<n;i++){ int w=rounds[plan[t]].mate[i]; if(w>i) printf(" %d-%d",i,w); } } printf("\n"); fflush(stdout); }
  }
  fprintf(stderr,"T=%d: %llu networks read, %llu searched, %llu work\n",T,count,searched,yes);
}
