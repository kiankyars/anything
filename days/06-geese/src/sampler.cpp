// sampler.cpp : draws snowflakes uniformly at random from ALL hole-free patterns with sixfold rotation symmetry and
// 6n+1 hexagons (every fixed pattern has exactly the same probability).
// Method: run the counting recursion of stream_tm.cpp once, keep every layer, then walk backwards from a random final
// state, choosing each predecessor with probability proportional to its exact integer count. The program checks on
// the way that the predecessors' counts add up to the count of the state it came from.
//
// usage: sampler N seed n1 m1 [n2 m2 ...]   -> m1 samples of size n1, ... ; line = "n ring1 ring2 ..." (bitmasks, bit i = cell i)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <random>
#include <algorithm>
#include <unordered_map>
#include <map>
using namespace std;
typedef uint64_t u64; typedef unsigned __int128 u128; typedef uint8_t u8; typedef uint32_t u32;
static int N;
struct Runs{ int n; int col[64],len[64],start[64]; bool wrap; };
static void getRuns(u64 C,int T,Runs&r){ r.n=0; int i=0; while(i<T){ int c=(C>>i)&1; int j=i; while(j<T && (int)((C>>j)&1)==c) j++; r.col[r.n]=c; r.len[r.n]=j-i; r.start[r.n]=i; r.n++; i=j; } r.wrap = r.n>1 && r.col[0]==r.col[r.n-1]; }
struct Layer{ int k,j; vector<u64> C; vector<u32> first; vector<u64> hd; vector<u32> off; vector<u64> co; }; // hd: labels|lo<<48|len<<56
// apply one step to a state. returns false if forbidden; L = canonical labels of the result, joined = all occupied runs in one piece
static bool applyStep(u64 C,int Told,bool insertion,u64 labels,int x,u64&Cn,u64&L,bool&joined,int*eg=nullptr){
  Runs o; getRuns(C,Told,o); int rL=o.n-1,rR=insertion?0:(o.len[0]>=2?0:1); if(rR>=o.n) rR=o.n-1; int stored=o.wrap?o.n-1:o.n;
  int lab[40]; for(int i=0;i<stored;i++) lab[i]=(labels>>(3*i))&7; if(o.wrap) lab[o.n-1]=lab[0];
  int l2[40]; memcpy(l2,lab,sizeof(l2)); int t=15; vector<int> m; if(o.col[rL]==x) m.push_back(lab[rL]); if(o.col[rR]==x) m.push_back(lab[rR]); if(!insertion&&o.col[0]==x) m.push_back(lab[0]);
  for(int a:m) t=min(t,a); for(int i=0;i<o.n;i++) if(o.col[i]==x) for(int a:m) if(lab[i]==a) l2[i]=t;
  if(!insertion && o.col[0]!=x && o.len[0]==1){ bool alive=false; for(int i=2;i<o.n;i+=2) if(l2[i]==l2[0]) alive=true; if(!alive) return false; }
  Cn = insertion ? (C|((u64)x<<Told)) : ((C>>1)|((u64)x<<(Told-1))); int T=insertion?Told+1:Told; Runs R; getRuns(Cn,T,R);
  int nl[40],c=0; for(int i=(!insertion&&o.len[0]==1)?1:0;i<o.n;i++) nl[c++]=l2[i]; if(o.col[rL]!=x) nl[c++]=t;
  int ns=R.wrap?R.n-1:R.n; int mp[2][16]; memset(mp,-1,sizeof(mp)); int nx[2]={0,0}; L=0; for(int i=0;i<ns;i++){ int cc=R.col[i]; int&z=mp[cc][nl[i]]; if(z<0) z=nx[cc]++; L|=(u64)z<<(3*i); } joined=nx[1]==1; (void)eg; return true; }
// simple valid lower bound: linked empty runs, all but the longest must be bridged, a gap of g cells costs at least g-1 (safe, slightly weaker than in stream_tm)
static int bound(u64 C,int T,u64 L){ Runs R; getRuns(C,T,R); int ns=R.wrap?R.n-1:R.n; int sum[8]={0},mx[8]={0},tot=0; for(int i=0;i<ns;i++) if(!R.col[i]){ int g=R.len[i]+((R.wrap&&i==0)?R.len[R.n-1]:0); int z=(L>>(3*i))&7; int c=max(0,g); sum[z]+=c; mx[z]=max(mx[z],c);} for(int z=0;z<8;z++) tot+=sum[z]-mx[z]; return tot; }
int main(int argc,char**argv){
  N=atoi(argv[1]); mt19937_64 rng(strtoull(argv[2],0,10)); vector<Layer> Ls;
  { Layer a; a.k=1; a.j=1; a.C={1}; a.first={0,1}; a.hd={((u64)1<<48)|((u64)1<<56)}; a.off={0}; a.co={1}; Ls.push_back(a); }
  size_t total=0;
  for(int k=2;k<=N;k++) for(int j=1;j<=k;j++){
    Layer&A=Ls.back(); Layer B[2]; bool ins=j==1; int Told=ins?k-1:k;
    struct E{ int lo; vector<u64> c; };
    size_t b=0; while(b<A.C.size()){ size_t e=b+1; u64 key=ins?A.C[b]:A.C[b]>>1; while(e<A.C.size() && !ins && (A.C[e]>>1)==key) e++;
      map<u64,E> acc[2]; u64 Cn2[2]={0,0};
      for(size_t q=b;q<e;q++) for(u32 r=A.first[q];r<A.first[q+1];r++){ u64 hd=A.hd[r]; int lo=(hd>>48)&255,len=hd>>56; for(int x=0;x<2;x++){ u64 Cn,L; bool jn; if(!applyStep(A.C[q],Told,ins,hd&0xFFFFFFFFFFFFULL,x,Cn,L,jn)) continue; int hi=N-bound(Cn,k,L); if(lo+x>hi) continue; Cn2[x]=Cn; auto it=acc[x].find(L); if(it==acc[x].end()) it=acc[x].emplace(L,E{lo+x,{}}).first; E&w=it->second; if(lo+x<w.lo){ w.c.insert(w.c.begin(),w.lo-lo-x,0); w.lo=lo+x; } for(int s=0;s<len && lo+x+s<=hi;s++){ size_t z=lo+x+s-w.lo; if(w.c.size()<=z) w.c.resize(z+1,0); w.c[z]+=A.co[A.off[r]+s]; } } }
      for(int x=0;x<2;x++) if(!acc[x].empty()){ Layer&W=B[x]; W.C.push_back(Cn2[x]); W.first.push_back((u32)W.hd.size()); for(auto&p:acc[x]){ W.hd.push_back(p.first|((u64)p.second.lo<<48)|((u64)p.second.c.size()<<56)); W.off.push_back((u32)W.co.size()); for(u64 v:p.second.c) W.co.push_back(v); } }
      b=e; }
    Layer Z; Z.k=k; Z.j=j; for(int x=0;x<2;x++){ u32 h0=(u32)Z.hd.size(),c0=(u32)Z.co.size(); for(u64 c:B[x].C) Z.C.push_back(c); for(u32 f:B[x].first) Z.first.push_back(f+h0); for(u64 h:B[x].hd) Z.hd.push_back(h); for(u32 o:B[x].off) Z.off.push_back(o+c0); for(u64 v:B[x].co) Z.co.push_back(v); B[x]=Layer(); } Z.first.push_back((u32)Z.hd.size());
    Z.C.shrink_to_fit(); Z.hd.shrink_to_fit(); Z.off.shrink_to_fit(); Z.co.shrink_to_fit();
    total+=Z.hd.size(); Ls.push_back(move(Z)); if(Ls.back().hd.empty()) break; }
  fprintf(stderr,"layers %zu states %zu\n",Ls.size(),total);
  auto below=[&](u64 W){ // uniform integer in [0,W)
    u64 lim=(~(u64)0)-((~(u64)0)%W+1)%W; u64 v; do v=rng(); while(v>lim); return v%W; };
  for(int a=3;a+1<argc;a+=2){ int n=atoi(argv[a]),m=atoi(argv[a+1]);
    struct Fin{ int layer; u32 blk,rec; u64 w; }; vector<Fin> fin; u64 W=0;
    for(size_t t=0;t<Ls.size();t++){ Layer&A=Ls[t]; if(A.j!=A.k) continue; for(size_t q=0;q<A.C.size();q++){ Runs R; getRuns(A.C[q],A.k,R); int ns=R.wrap?R.n-1:R.n; for(u32 r=A.first[q];r<A.first[q+1];r++){ u64 hd=A.hd[r]; int lo=(hd>>48)&255,len=hd>>56; if(n<lo||n>=lo+len) continue; bool one=true; for(int i=0;i<ns;i++) if(R.col[i] && ((hd>>(3*i))&7)!=0) one=false; if(!one) continue; u64 w=A.co[A.off[r]+n-lo]; if(w){ W+=w; fin.push_back({(int)t,(u32)q,r,W}); } } } }
    fprintf(stderr,"n=%d total fixed patterns %llu\n",n,(unsigned long long)W);
    for(int z=0;z<m;z++){ u64 v=below(W); size_t f=upper_bound(fin.begin(),fin.end(),v,[](u64 a,const Fin&b){ return a<b.w; })-fin.begin(); int t=fin[f].layer; u64 C=Ls[t].C[fin[f].blk],hd=Ls[t].hd[fin[f].rec]; u64 L=hd&0xFFFFFFFFFFFFULL; int s=n; u64 need=Ls[t].co[Ls[t].off[fin[f].rec]+n-((hd>>48)&255)];
      vector<u64> ring(N+2,0); ring[1]=1;
      while(t>0){ Layer&B=Ls[t],&A=Ls[t-1]; int k=B.k,j=B.j; bool ins=j==1; int x=(C>>(k-1))&1; if(x) ring[k]|=(u64)1<<(j==k?0:j); int sp=s-x; u64 r=C&~((u64)1<<(k-1)); u64 cand[2]; int nc=0; if(ins) cand[nc++]=r; else { cand[nc++]=r<<1; cand[nc++]=(r<<1)|1; }
        struct P{ u64 C,L; u64 w; }; vector<P> ps; u64 tot=0; for(int c=0;c<nc;c++){ // blocks are sorted inside each of the two halves; just search linearly via lower_bound on whole (sorted by construction)
          auto it=lower_bound(A.C.begin(),A.C.end(),cand[c]); if(it==A.C.end()||*it!=cand[c]) continue; size_t q=it-A.C.begin(); for(u32 rr=A.first[q];rr<A.first[q+1];rr++){ u64 h=A.hd[rr]; int lo=(h>>48)&255,len=h>>56; if(sp<lo||sp>=lo+len) continue; u64 w=A.co[A.off[rr]+sp-lo]; if(!w) continue; u64 Cn,Ln; bool jn; if(!applyStep(A.C[q],ins?k-1:k,ins,h&0xFFFFFFFFFFFFULL,x,Cn,Ln,jn)) continue; if(Cn==C&&Ln==L){ tot+=w; ps.push_back({A.C[q],h&0xFFFFFFFFFFFFULL,tot}); } } }
        if(tot!=need){ fprintf(stderr,"backward check failed at layer %d: %llu vs %llu\n",t,(unsigned long long)tot,(unsigned long long)need); return 1; }
        u64 u=below(tot); size_t g=0; while(ps[g].w<=u) g++; need=ps[g].w-(g?ps[g-1].w:0); C=ps[g].C; L=ps[g].L; s=sp; t--; }
      printf("%d",n); for(int k=1;k<=N&&true;k++){ bool rest=false; for(int q=k;q<=N;q++) if(ring[q]) rest=true; if(!rest) break; printf(" %llu",(unsigned long long)ring[k]); } printf("\n"); } }
}
