// strand_fast.cpp : table-driven version of the strand counter; can visit each ring corner-first or corner-last.
//
// State: colours of the frontier cells (one block per colour word, blocks kept sorted) and one bit per wall telling
// whether the wall's partner - the other end of the same outline strand below the frontier - comes later (1) or
// earlier (0). Covering one old cell by a new one does the same thing to every state of a block, one of four moves:
//    keep   : nothing changes                         push : two new walls, hooked to each other, at the end
//    rotate : the first wall becomes the last wall    join : first and last wall disappear, their partners get hooked
// join is forbidden when the two walls are partners of each other: that would close a loop too early (a hole or an island).
//
// order 0 (corner first): ring k is visited 0,1,..,k-1; the old corner cell is carried twice (0 and 0').
//     word after placing cell i:  [ i, .., k-2, 0', X0, .., Xi ]   steps: insert, k-1 replacements, drop 0'
// order 1 (corner last): ring k is visited 1,2,..,k-1,0.
//     word after j placements:    [ j, .., k-2, 0, X1, .., Xj ]    steps: insert, k-1 replacements
//
// usage: strand_fast N holes(0/1) order(0/1) [slack [checkpointfile maxseconds [layerdir]]]
//   slack weakens the pruning bound (testing); with a checkpoint file the program stops at the end of a ring once
//   maxseconds have passed (exit code 75) and continues when started again; layerdir keeps the states after every ring
//   (needed by ring_sampler.cpp).
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include <chrono>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
static string str(u128 v){ if(!v) return "0"; string s; while(v){ s+=char('0'+(int)(v%10)); v/=10; } reverse(s.begin(),s.end()); return s; }
static double now(){ return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
static int N,HOLES,ORDER,SLACK=0;
// ---- streams of 1 MB chunks ----
static const size_t CH=1u<<20, ROOM=1024;
struct Chunk{ u8*p; u32 used; };
static size_t live=0,peakChunks=0; static vector<u8*> spare;
static u8* take(){ live++; peakChunks=max(peakChunks,live); if(!spare.empty()){ u8*p=spare.back(); spare.pop_back(); return p; } u8*p=(u8*)malloc(CH+64); if(!p){ fprintf(stderr,"oom\n"); exit(1);} return p; }
static void give(u8*p){ live--; if(spare.size()<64) spare.push_back(p); else free(p); }
struct Out{ deque<Chunk> c; u8*w=nullptr,*end=nullptr;
  inline void room(){ if((size_t)(end-w)<ROOM){ close(); c.push_back({take(),0}); w=c.back().p; end=w+CH; } }
  void close(){ if(!c.empty()) c.back().used=(u32)(w-c.back().p); }
  template<class T> inline void raw(T v){ memcpy(w,&v,sizeof(T)); w+=sizeof(T); } };
struct In{ deque<Chunk> c; const u8*r=nullptr,*e=nullptr;
  inline bool more(){ while(r==e){ if(r){ give(c.front().p); c.pop_front(); } if(c.empty()){ r=e=nullptr; return false; } r=c.front().p; e=r+c.front().used; } return true; }
  template<class T> inline T raw(){ T v; memcpy(&v,r,sizeof(T)); r+=sizeof(T); return v; } };
// record: u32 = bits(20) | lo(6) | len-1(6) ; u8 = bytes per number ; then the numbers, little endian
// ---- move tables, one set per number of walls m ----
static const int MW=20; static const u32 BAD=0xFFFFFFFFu;
struct Tab{ vector<u32> rot,join; vector<u64> grp[2]; }; static Tab tab[MW+1]; static u32 FIN[2][MW+1];
static void words(int m,int i,int depth,u32 b,vector<u32>&v){ if(i==m){ if(!depth) v.push_back(b); return; } if(depth<m-i) words(m,i+1,depth+1,b|1u<<i,v); if(depth) words(m,i+1,depth-1,b,v); }
static void makeTables(){ for(int m=0;m<=MW;m+=2){ Tab&t=tab[m]; t.rot.assign((size_t)1<<m,BAD); t.join.assign((size_t)1<<m,BAD); t.grp[0].assign((size_t)1<<m,0); t.grp[1].assign((size_t)1<<m,0); vector<u32> v; words(m,0,0,0,v);
    for(u32 b:v){ int par[MW],st[MW],sp=0; for(int a=0;a<m;a++) if(b>>a&1) st[sp++]=a; else { int q=st[--sp]; par[a]=q; par[q]=a; }
      if(m){ t.rot[b]=(b>>1)|(1u<<(par[0]-1)); if(par[0]!=m-1){ u32 c=b|(1u<<par[0]); c&=~(1u<<par[m-1]); t.join[b]=(c>>1)&((1u<<(m-2))-1); } }
      // empty gaps: colour of first cell occupied -> gap z between walls 2z,2z+1 ; empty -> between 2z+1 and 2z+2 (last one wraps)
      for(int occ=0;occ<2&&m;occ++){ int n=m/2,gapOf[MW],g[MW/2]; for(int z=0;z<n;z++){ int a=2*z+(1-occ); gapOf[a]=z; gapOf[(a+1)%m]=z; g[z]=-1; } int ng=0; for(int z=0;z<n;z++) if(g[z]<0){ int q=z; do{ g[q]=ng; q=gapOf[par[(2*q+(1-occ)+1)%m]]; }while(q!=z); ng++; } u64 w=0; for(int z=0;z<n;z++) w|=(u64)g[z]<<(4*z); t.grp[occ][b]=w; } }
    FIN[1][m]=0x55555555u&(m?((1u<<m)-1):0); u32 f=0; if(m){ f=1; for(int a=1;a+1<m-0;a+=2) f|=1u<<a; } FIN[0][m]= m? f&((1u<<m)-1) : BAD; } }
struct Gaps{ int m,n,price[16],total; };
// A gap of g empty cells between two occupied cells needs at least g+1 new cells to bridge it. Small corrections:
//  finished ring: +1 if the corner cell is one of the empty cells (the next ring is longer there)
//  -1 if the gap starts right after the newest cell (the bridge can start in the unfinished ring)
//  at the seam between the old and the new end of the ring: see cases below.
static void gaps(u64 C,int T,int k,int placed,bool fin,Gaps&g){
  u64 W=C^((C>>1)|((C&1)<<(T-1))); int m=__builtin_popcountll(W); if(m>MW){ fprintf(stderr,"too many walls\n"); exit(1); }
  g.m=m; g.n=m/2; g.total=0; if(!m) return; int n=g.n, occ=C&1; u64 w=W; int first=__builtin_ctzll(w);
  if(occ){ for(int z=0;z<n;z++){ int a=__builtin_ctzll(w); w&=w-1; int b=__builtin_ctzll(w); w&=w-1; g.price[z]=b-a+1; } }
  else { w&=w-1; for(int z=0;z<n-1;z++){ int a=__builtin_ctzll(w); w&=w-1; int b=__builtin_ctzll(w); w&=w-1; g.price[z]=b-a+1; } int a=__builtin_ctzll(w); g.price[n-1]=T-a+first+1; }
  auto bit=[&](int q){ return (int)((C>>q)&1); };
  auto gapAt=[&](int c){ int r=__builtin_popcountll(W&((1ULL<<c)-1)); return occ? (r-1)/2 : r==0? n-1 : r/2-1; }; // gap containing the empty cell c
  if(fin){ int corner= ORDER==0?0:T-1; if(!bit(corner)) g.price[gapAt(corner)]++; }
  else { if(bit(T-1)&&!occ) g.price[n-1]--;
    if(ORDER==0){ int z=k-placed; // z: copy 0', z+1: first cell of the new ring
      if(bit(z+1)){ if(!bit(z)) g.price[gapAt(z)]--; }
      else { int h=gapAt(z+1); bool both=!bit(T-1)&&gapAt(T-1)==h; if(!both && !(placed==k&&bit(z))) g.price[h]++; } }
    else { int s=T-placed; if(!bit(s)) g.price[gapAt(s)]++; } }
  for(int z=0;z<n;z++) g.total+=g.price[z]; }
#ifdef CHECKGAPS
static void gapsSlow(u64 C,int T,int k,int placed,bool fin,Gaps&g){ int pos[64],m=0; auto bit=[&](int q){ return (int)((C>>(q%T))&1); };
  for(int q=0;q<T;q++) if(bit(q)!=bit(q+1)) pos[m++]=q; g.m=m; g.n=0; g.total=0; if(m>MW){ fprintf(stderr,"too many walls\n"); exit(1); }
  for(int a=0;a<m;a++) if(bit(pos[a])){ int b=(a+1)%m,A=pos[a]; int len=(pos[b]-A+T)%T; int c=len+1; auto inside=[&](int q){ return (q-A+T)%T<=len; };
    if(fin){ int corner= ORDER==0?0:T-1; int d=(corner-A+T)%T; if(d>=1&&d<=len) c+=1; }
    else if(ORDER==0){ int zero2=k-placed; // position of 0'
      bool kink=inside(T-1),seam=inside(zero2),newest=bit(T-1),x0=bit(zero2+1); if(kink&&newest) c-=1; if(seam){ if(x0) c-=1; else if(!(kink&&!newest)) c+=(placed==k&&bit(zero2)==1)?0:1; } }
    else { int s=T-placed-1; bool kink=inside(T-1),seam=inside(s); if(kink&&bit(T-1)) c-=1; if(seam&&!bit(s+1)) c+=1; }
    c=max(c,0); g.price[g.n++]=c; g.total+=c; } }
#endif
static inline int bound(const Gaps&g,u64 grp){ int mx[16]={0}; for(int z=0;z<g.n;z++){ int q=(grp>>(4*z))&15; if(g.price[z]>mx[q]) mx[q]=g.price[z]; } int t=g.total; for(int z=0;z<g.n;z++) t-=mx[z]; return max(0,t-SLACK); }
struct Bag{ int n=0; vector<int> slot; u32 br[1<<15]; int lo[1<<15],hi[1<<15]; u32 off[1<<15]; vector<u128> co; size_t used=0; Bag():slot((size_t)1<<MW,-1),co(1<<18){}
  u32 grab(int len){ if(used+len>co.size()) co.resize(co.size()*2); memset(&co[used],0,len*sizeof(u128)); u32 o=(u32)used; used+=len; return o; } };
static Bag bag[4]; static u64 trans=0,nStates=0,peakStates=0; static u128 F[64];
enum{ INSERT, REPLACE, DROP };
static void step(In&in,Out*out,int kind,int k,int placed,bool fin){
  int T0= ORDER==0? (kind==INSERT?k-1:k+1) : (kind==INSERT?k-1:k), T1= ORDER==0? (kind==DROP?k:k+1) : k;
  int nb= kind==DROP?1 : (kind==INSERT&&ORDER==0)?4:2; bool open=false,have[4]={0}; u64 key=0,Cn[4]={0},cnt=0; Gaps G[4];
  auto flush=[&](){ for(int x=0;x<nb;x++){ Bag&b=bag[x]; if(b.n){ Out&w=out[x]; w.room(); w.raw<u64>(Cn[x]); w.raw<u32>((u32)b.n);
        for(int q=0;q<b.n;q++){ w.room(); int l=b.lo[q],h=b.hi[q]; const u128*c=&b.co[b.off[q]]; while(h>l&&!c[h-l]) h--; int ln=h-l+1; u128 a=0; for(int s=0;s<ln;s++) a|=c[s]; u64 hi64=(u64)(a>>64); int by= hi64? 16-__builtin_clzll(hi64)/8 : a? 8-__builtin_clzll((u64)a)/8 : 1;
          w.raw<u32>(b.br[q]|((u32)l<<20)|((u32)(ln-1)<<26)); w.raw<u8>((u8)by); for(int s=0;s<ln;s++){ memcpy(w.w,&c[s],16); w.w+=by; } b.slot[b.br[q]]=-1; }
        cnt+=b.n; b.n=0; b.used=0; } have[x]=false; } };
  while(in.more()){
    u64 C=in.raw<u64>(); u32 num=in.raw<u32>(); u64 ky= kind==INSERT?C:C>>1; if(open&&ky!=key) flush(); open=true; key=ky;
    int m=__builtin_popcountll(C^((C>>1)|((C&1)<<(T0-1))));
    int L=(C>>(T0-1))&1,old=C&1,R=T0>1?(C>>1)&1:old; int nx= kind==DROP?1:2; int op[2],sl[2],add[2]; const Tab&t=tab[m];
    for(int X=0;X<nx;X++){ u64 D; int o; // 0 keep, 1 push, 2 rotate, 3 join
      if(kind==INSERT){ add[X]=X; if(ORDER==0){ sl[X]=2*X+old; D=C|((u64)old<<T0)|((u64)X<<(T0+1)); o= X!=old?1:0; } else { sl[X]=X; D=C|((u64)X<<T0); o= (L==old&&X!=L)?1:0; } }
      else { bool s1=L!=old,s2=old!=R; if(kind==DROP){ add[X]=0; sl[X]=0; D=C>>1; o= !s2?0: !s1?2:3; } else { add[X]=X; sl[X]=X; D=(C>>1)|((u64)X<<(T0-1)); o= (!s1&&!s2)?(X!=old?1:0): !s2?0: !s1?2: X==old?2:3; } }
      op[X]=o; if(!have[sl[X]]){ have[sl[X]]=true; Cn[sl[X]]=D; gaps(D,T1,k,placed,fin,G[sl[X]]);
#ifdef CHECKGAPS
        Gaps z; gapsSlow(D,T1,k,placed,fin,z); bool same=z.m==G[sl[X]].m&&z.total==G[sl[X]].total; for(int q=0;same&&q<z.n;q++) same=z.price[q]==G[sl[X]].price[q]; if(!same){ fprintf(stderr,"gap price mismatch k=%d placed=%d fin=%d\n",k,placed,(int)fin); exit(1); }
#endif
      } int m2= o==1?m+2: o==3?m-2: m; if(G[sl[X]].m!=m2){ fprintf(stderr,"wall mismatch\n"); exit(1); } }
    for(u32 q=0;q<num;q++){ in.more(); u32 hd=in.raw<u32>(); int by=in.raw<u8>(); u32 br=hd&0xFFFFF; int lo=(hd>>20)&63,len=(int)(hd>>26)+1; u128 co[64];
      if(by<=8){ u64 mask= by==8?~0ULL:((1ULL<<(8*by))-1); for(int s=0;s<len;s++){ u64 v; memcpy(&v,in.r,8); in.r+=by; co[s]=v&mask; } } else { u128 mask= by==16?~(u128)0:((((u128)1)<<(8*by))-1); for(int s=0;s<len;s++){ u128 v; memcpy(&v,in.r,16); in.r+=by; co[s]=v&mask; } }
      trans+=nx;
      for(int X=0;X<nx;X++){ u32 b2; switch(op[X]){ case 0: b2=br; break; case 1: b2=br|(1u<<m); break; case 2: b2=t.rot[br]; break; default: b2=t.join[br]; if(b2==BAD){ if(!(HOLES&&old==0)) continue; b2=(br>>1)&((1u<<(m-2))-1); } }
        const Gaps&g=G[sl[X]]; Bag&b=bag[sl[X]]; int nlo=lo+add[X]; int id=b.slot[b2];
        if(id<0){ int hi=N-bound(g,tab[g.m].grp[Cn[sl[X]]&1][b2]); if(nlo>hi) continue; id=b.n++; if(b.n>=(1<<15)){ fprintf(stderr,"bag full\n"); exit(1); } b.slot[b2]=id; b.br[id]=b2; b.lo[id]=nlo; b.hi[id]=hi; b.off[id]=b.grab(hi-nlo+1); }
        else if(nlo<b.lo[id]){ u32 o=b.grab(b.hi[id]-nlo+1); for(int s=b.lo[id];s<=b.hi[id];s++) b.co[o+s-nlo]=b.co[b.off[id]+s-b.lo[id]]; b.off[id]=o; b.lo[id]=nlo; }
        u128*d=&b.co[b.off[id]]+(nlo-b.lo[id]); int c=min(len,b.hi[id]-nlo+1); for(int s=0;s<c;s++) d[s]+=co[s];
        if(fin){ bool one= g.m? b2==FIN[Cn[sl[X]]&1][g.m] : (Cn[sl[X]]&1); if(one) for(int s=0;s<len&&nlo+s<=N;s++) F[nlo+s]+=co[s]; } } } }
  flush(); for(int x=0;x<nb;x++) out[x].close(); nStates=cnt; peakStates=max(peakStates,cnt); }
int main(int argc,char**argv){ N=atoi(argv[1]); HOLES=atoi(argv[2]); ORDER=atoi(argv[3]); if(argc>4) SLACK=atoi(argv[4]); const char*ck=argc>6?argv[5]:nullptr; double maxs=argc>6?atof(argv[6]):1e18,t0=now(); const char*dir=argc>7?argv[7]:nullptr; makeTables();
  F[0]=1; F[1]=1; int k0=2; deque<Chunk> cur; { Out w; w.room(); w.raw<u64>(1); w.raw<u32>(1); w.raw<u32>(1u<<20); w.raw<u8>(1); w.raw<u8>(1); w.close(); cur=w.c; }
  if(ck) if(FILE*f=fopen(ck,"rb")){ for(auto&c:cur) give(c.p); cur.clear(); u64 h[5]; if(fread(h,8,5,f)!=5||(int)h[0]!=N||(int)h[1]!=HOLES||(int)h[4]!=ORDER||fread(F,sizeof(F),1,f)!=1){ fprintf(stderr,"bad checkpoint\n"); return 1; } k0=(int)h[2]; for(u64 q=0;q<h[3];q++){ Chunk c; c.p=take(); if(fread(&c.used,4,1,f)!=1||fread(c.p,1,c.used,f)!=c.used){ fprintf(stderr,"short checkpoint\n"); return 1; } cur.push_back(c); } fclose(f); fprintf(stderr,"resumed before ring %d\n",k0); }
  for(int k=k0;k<=N&&!cur.empty();k++){
    if(ck&&now()-t0>maxs){ string tmp=string(ck)+".tmp"; FILE*f=fopen(tmp.c_str(),"wb"); u64 h[5]={(u64)N,(u64)HOLES,(u64)k,(u64)cur.size(),(u64)ORDER}; bool ok=fwrite(h,8,5,f)==5&&fwrite(F,sizeof(F),1,f)==1; for(auto&c:cur) ok=ok&&fwrite(&c.used,4,1,f)==1&&fwrite(c.p,1,c.used,f)==c.used; ok=(fclose(f)==0)&&ok; if(!ok){ fprintf(stderr,"write error\n"); return 1; } rename(tmp.c_str(),ck); fprintf(stderr,"checkpoint before ring %d\n",k); return 75; }
    u64 rp=0; int steps= ORDER==0?k+1:k; for(int s=1;s<=steps;s++){ In in; in.c.swap(cur); Out out[4]; int kind= s==1?INSERT: s==k+1?DROP: REPLACE; step(in,out,kind,k,min(s,k),s==steps); for(auto&o:out) for(auto&c:o.c) cur.push_back(c); rp=max(rp,nStates); }
    if(dir&&!cur.empty()){ char nm[512]; snprintf(nm,sizeof nm,"%s/ring%02d.bin",dir,k); FILE*f=fopen(nm,"wb"); bool ok=f; for(auto&c:cur) ok=ok&&fwrite(&c.used,4,1,f)==1&&fwrite(c.p,1,c.used,f)==c.used; if(!ok||fclose(f)){ fprintf(stderr,"layer write error\n"); return 1; } }
    fprintf(stderr,"ring %d peak %llu states %llu trans %.3g mem %zu MB t=%.1f cpu=%.1f\n",k,(unsigned long long)rp,(unsigned long long)nStates,(double)trans,peakChunks,now()-t0,(double)clock()/CLOCKS_PER_SEC); }
  for(int n=0;n<=N;n++) printf("%d %s\n",n,str(F[n]).c_str());
  fprintf(stderr,"peak states %llu, peak stream memory %zu MB, time %.1f s, cpu %.1f s\n",(unsigned long long)peakStates,peakChunks,now()-t0,(double)clock()/CLOCKS_PER_SEC); }
