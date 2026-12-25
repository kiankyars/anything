// label_stream.cpp : second, independently written counter for hexagon patterns with sixfold rotation symmetry.
//
// Differences from cone_tm.cpp: (1) the state stores the colours of all frontier cells and, for every run of equal
// colour, the name of the connected component it belongs to - for occupied AND empty cells - so nothing is assumed
// about planarity or matching brackets; (2) each ring is processed in the order 1,2,...,k-1,0 (corner last) and the
// frontier never contains a cell twice; (3) no hash table of all states: the states are kept in one sorted stream.
// A step pops the oldest frontier cell (lowest bit) and pushes the new cell (highest bit), so writing the results into
// two streams (new cell empty / occupied) and concatenating them keeps the stream sorted. Counts are exact integers.
//
// usage: label_stream N holes(0/1) [slack [checkpointfile maxseconds]]
//   slack: weaken the lower bound by this amount (for testing). With a checkpoint file the program stops at the end of a
//   ring once maxseconds have passed (exit code 75); running the same command again continues from there.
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
static int N,HOLES,SLACK=0;
// ---------- chunked byte streams ----------
static const size_t CH=1u<<20, MAXREC=1100;   // one record needs at most 8+3+64*16+16 bytes
struct Chunk{ u8*p; u32 used; };
static vector<u8*> pool_; static size_t liveChunks=0,peakChunks=0;
static u8* getChunk(){ liveChunks++; peakChunks=max(peakChunks,liveChunks); if(!pool_.empty()){ u8*p=pool_.back(); pool_.pop_back(); return p; } u8*p=(u8*)malloc(CH); if(!p){fprintf(stderr,"oom\n");exit(1);} return p; }
static void putChunk(u8*p){ liveChunks--; if(pool_.size()<64) pool_.push_back(p); else free(p); }
struct Writer{ deque<Chunk> c; u8*w=nullptr; size_t left=0;
  inline void need(){ if(left<MAXREC){ if(!c.empty()) c.back().used=(u32)(CH-left); c.push_back({getChunk(),0}); w=c.back().p; left=CH; } }
  inline void u64w(u64 v){ memcpy(w,&v,8); w+=8; left-=8; }
  // coefficients: one byte "width", then n numbers of that many bytes each (little endian)
  inline void block(const u128*c,int n){ u128 any=0; for(int i=0;i<n;i++) any|=c[i]; u64 hi=(u64)(any>>64),lo=(u64)any; int by= hi? 16-__builtin_clzll(hi)/8 : lo? 8-__builtin_clzll(lo)/8 : 1;
    u8*q=w; *q++=(u8)by; for(int i=0;i<n;i++){ memcpy(q,c+i,16); q+=by; } left-=q-w; w=q; }
  void finish(){ if(!c.empty()) c.back().used=(u32)(CH-left); w=nullptr; left=0; } };
struct Reader{ deque<Chunk> c; const u8*r=nullptr,*e=nullptr;
  void start(){ r=e=nullptr; if(!c.empty()){ r=c.front().p; e=r+c.front().used; } }
  inline bool more(){ while(r==e){ if(c.empty()) return false; putChunk(c.front().p); c.pop_front(); if(c.empty()){ r=e=nullptr; return false; } r=c.front().p; e=r+c.front().used; } return true; }
  inline u64 u64r(){ u64 v; memcpy(&v,r,8); r+=8; return v; }
  inline void block(u128*c,int n){ int by=*r++; u128 mask= by==16? ~(u128)0 : (((u128)1)<<(8*by))-1; for(int i=0;i<n;i++){ u128 v; memcpy(&v,r,16); c[i]=v&mask; r+=by; } } };
// ---------- small accumulator for one colour pattern ----------
struct Acc{ static const int H=1<<14; int n=0; vector<int> slot; vector<u64> lab; vector<int> lo,hi,where; vector<u32> off; vector<u128> co; size_t used=0;
  Acc():slot(H,-1),lab(H),lo(H),hi(H),where(H),off(H),co(1<<16){}
  static inline u32 h(u64 k){ k*=0x9E3779B97F4A7C15ULL; return (u32)(k>>50); }
  void clear(){ for(int i=0;i<n;i++) slot[where[i]]=-1; n=0; used=0; } };
static Acc acc[2];
struct Runs{ int n; int col[64],len[64],start[64]; bool wrap; };
static void getRuns(u64 C,int T,Runs&r){ r.n=0; int i=0; while(i<T){ int c=(C>>i)&1; int j=i; while(j<T && (int)((C>>j)&1)==c) j++; r.col[r.n]=c; r.len[r.n]=j-i; r.start[r.n]=i; r.n++; i=j; } r.wrap = r.n>1 && r.col[0]==r.col[r.n-1]; }
// minimal number of new cells needed to bridge each empty run (see text in README): g+1, corrected at the kink, seam and corner
static void gapCosts(u64 C,int T,int j,const Runs&r,int*cost){ // j = number of cells of the new ring already placed (j==T: ring complete)
  for(int i=0;i<r.n;i++){ cost[i]=0; if(r.col[i]) continue; if(r.wrap && i==r.n-1) continue; 
    int g=r.len[i], a=r.start[i]-1, b=r.start[i]+r.len[i]; // occupied neighbours at bits a (cyclic) and b
    if(r.wrap && i==0){ g+=r.len[r.n-1]; a=r.start[r.n-1]-1; }
    // closed cyclic interval [a..b]; pair (T-1,0) inside iff it wraps
    bool wraps = (r.wrap&&i==0) || r.start[i]==0 || r.start[i]+r.len[i]==T;
    int c=g+1;
    if(j==T){ if(!((C>>(T-1))&1) && (r.start[i]+r.len[i]==T || (r.wrap&&i==0))) c+=1; } // corner cell (last bit) lies in the gap
    else { if(wraps && ((C>>(T-1))&1)) c-=1; // kink between last and first bit, newest cell occupied
      int sL=T-j-1,sR=T-j; // seam between bits sL and sR
      bool in; if(r.wrap&&i==0) in = (sL>=a) || (sR<=b); else { int aa=r.start[i]-1; in = (sL>=aa && sR<=b); if(aa<0) in = (sR<=b); if(b>=T) in = (sL>=aa); }
      if(in && !((C>>sR)&1)) c+=1; }
    cost[i]=c<0?0:c; } }
// The new labels depend only on the old label string and on the pattern of runs, not on their lengths, so the result of
// the relabelling below is remembered (exact cache, never approximate).
static const u8 DEAD=1, ONE=2; // DEAD: a piece was lost or a hole closed; ONE: a single occupied component
struct Memo{ struct E{ u64 lab,meta,out; u64 flag; }; static const u64 NONE=~0ULL; int B=12; vector<E> t; size_t n=0; Memo():t((size_t)1<<12,E{0,NONE,0,0}){} // small, grows when half full
  inline size_t find(u64 L,u64 m)const{ u64 q=L*0x9E3779B97F4A7C15ULL; q^=q>>32; q=(q+m)*0xD6E8FEB86659FD93ULL; size_t i=(size_t)(q>>(64-B)),M=t.size()-1; while(t[i].meta!=NONE && (t[i].lab!=L||t[i].meta!=m)) i=(i+1)&M; return i; }
  E put(E e){ if(++n>t.size()/2){ vector<E> o; o.swap(t); B++; t.assign((size_t)1<<B,E{0,NONE,0,0}); for(auto&x:o) if(x.meta!=NONE) t[find(x.lab,x.meta)]=x; } t[find(e.lab,e.meta)]=e; return e; } };
static Memo memo;
// Names of the components, one per run of equal cells, 4 bits each. Names are given in order of appearance, so the first
// run of either colour (runs 0 and 1) always has name 0 and is not stored: 64 bits are enough for 18 runs (n <= 40).
static const int MAXRUNS=18;
static inline int nameOf(u64 L,int i){ return i<2?0:(int)((L>>(4*(i-2)))&15); }
static u64 trans=0, nStates=0, peakStates=0; static u128 F[64];

static u64 relabel(u64 packed,u64&flag,const Runs&o,int stored,int rL,int rR,int c0,bool insertion,int dropFirst,int x,const Runs&R,int ns){
  u8 lab[40]; for(int i=0;i<stored;i++) lab[i]=(u8)nameOf(packed,i); if(o.wrap) lab[o.n-1]=lab[0];
  // the new cell (colour x) touches the previous new cell (run rL), the oldest cell (run 0, about to leave) and the next one (run rR)
  int t=15,a1=-1,a2=-1,a3=-1; if(o.col[rL]==x) a1=lab[rL]; if(o.col[rR]==x) a2=lab[rR]; if(!insertion && c0==x) a3=lab[0];
  if(a1>=0) t=min(t,a1); if(a2>=0) t=min(t,a2); if(a3>=0) t=min(t,a3);
  if(t<15) for(int i=0;i<o.n;i++) if(o.col[i]==x && (lab[i]==a1||lab[i]==a2||lab[i]==a3)) lab[i]=t;
  if(!insertion && c0!=x && o.len[0]==1){ // the oldest cell leaves: its component must still be on the frontier
    bool alive=false; for(int i=2;i<o.n;i+=2) if(lab[i]==lab[0]) alive=true;
    if(!alive && !(HOLES && c0==0)){ flag=DEAD; return 0; } } // lost island, or an empty region closed off (a hole)
  int cntr=0; u8 nl[40]; for(int i=dropFirst;i<o.n;i++) nl[cntr++]=lab[i]; if(o.col[rL]!=x) nl[cntr++]=t;
  if(cntr!=R.n || (R.wrap && nl[0]!=nl[cntr-1])){ fprintf(stderr,"run mismatch\n"); exit(1); }
  if(ns>MAXRUNS){ fprintf(stderr,"too many runs\n"); exit(1); }
  u8 mp[2][16]; memset(mp,255,sizeof(mp)); int nx[2]={0,0}; u64 L=0; // name the components 0,1,2,... in order of appearance
  for(int i=0;i<ns;i++){ u8&z=mp[R.col[i]][nl[i]]; if(z==255){ z=nx[R.col[i]]++; if(z>14){ fprintf(stderr,"too many components\n"); exit(1); } } if(i>=2) L|=(u64)z<<(4*(i-2)); else if(z){ fprintf(stderr,"naming error\n"); exit(1); } }
  flag= nx[1]==1?ONE:0; return L; }
static void step(Reader&in,Writer*out,int Told,bool insertion,int k,int j){
  // Told: number of frontier cells before; after the step there are k cells, j of them in the new ring
  int T=k; u64 cnt=0; in.start();
  bool pending=false; u64 curKey=0; u64 outC[2]={0,0};
  Runs nr[2]; int cost[2][64]; bool prepared=false;
  auto flush=[&](){ for(int x=0;x<2;x++){ Acc&A=acc[x]; if(A.n){ Writer&w=out[x]; w.need(); w.u64w(outC[x]); w.u64w((u64)A.n); for(int i=0;i<A.n;i++){ w.need(); int l=A.lo[i],h=A.hi[i]; const u128*c=&A.co[A.off[i]]; while(h>l && c[h-l]==0) h--; w.u64w(A.lab[i]); w.w[0]=(u8)l; w.w[1]=(u8)(h-l); w.w+=2; w.left-=2; w.block(c,h-l+1); } cnt+=A.n; A.clear(); } } };
  while(in.more()){
    u64 C=in.u64r(); u64 m=in.u64r(); u64 key=insertion?C:(C>>1);
    if(pending && key!=curKey){ flush(); prepared=false; }
    pending=true; curKey=key;
    if(!prepared){ for(int x=0;x<2;x++){ outC[x]= insertion? (C|((u64)x<<Told)) : ((C>>1)|((u64)x<<(Told-1))); getRuns(outC[x],T,nr[x]); gapCosts(outC[x],T,j,nr[x],cost[x]); } prepared=true; }
    Runs o; getRuns(C,Told,o); int rL=o.n-1; int rR= insertion?0:(o.len[0]>=2?0:1); if(rR>=o.n) rR=o.n-1; int c0=o.col[0];
    int stored=o.wrap?o.n-1:o.n; int dropFirst=(!insertion && o.len[0]==1)?1:0;
    for(u64 q=0;q<m;q++){ in.more(); u64 hd=in.u64r(); int lo=in.r[0], len=in.r[1]+1; in.r+=2; u128 co[64]; in.block(co,len);
      for(int x=0;x<2;x++){ trans++; Runs&R=nr[x]; int ns=R.wrap?R.n-1:R.n;
        u64 meta=(u64)(c0|(o.wrap?2:0)|(o.len[0]==1?4:0)|(insertion?8:0)|(x<<4)|(o.n<<5)); size_t mi=memo.find(hd,meta);
        Memo::E mv=memo.t[mi]; if(mv.meta!=meta){ mv.lab=hd; mv.meta=meta; mv.flag=0; mv.out=relabel(hd,mv.flag,o,stored,rL,rR,c0,insertion,dropFirst,x,R,ns); memo.put(mv); }
        if(mv.flag&DEAD) continue; u64 L=mv.out;
        int nlo=lo+x; Acc&A=acc[x]; u32 hs=Acc::h(L); while(A.slot[hs]>=0 && A.lab[A.slot[hs]]!=L) hs=(hs+1)&(Acc::H-1);
        int id=A.slot[hs];
        if(id<0){ // new state: lower bound from the linked empty runs
          int sum[16]={0},mx[16]={0},tot=0; for(int i=0;i<ns;i++) if(!R.col[i]){ int z=nameOf(L,i); sum[z]+=cost[x][i]; mx[z]=max(mx[z],cost[x][i]); } for(int z=0;z<16;z++) tot+=sum[z]-mx[z];
          tot-=SLACK; if(tot<0) tot=0; int nhi=N-tot; if(nlo>nhi) continue;
          id=A.n++; if(A.n>=Acc::H*3/4){ fprintf(stderr,"acc full\n"); exit(1); } A.slot[hs]=id; A.where[id]=hs; A.lab[id]=L; A.lo[id]=nlo; A.hi[id]=nhi; A.off[id]=(u32)A.used; int ln=nhi-nlo+1; if(A.used+ln>A.co.size()) A.co.resize(A.co.size()*2); memset(&A.co[A.used],0,ln*sizeof(u128)); A.used+=ln;
        } else if(nlo<A.lo[id]){ int ln=A.hi[id]-nlo+1; if(A.used+ln>A.co.size()) A.co.resize(A.co.size()*2); memset(&A.co[A.used],0,ln*sizeof(u128)); for(int s=A.lo[id];s<=A.hi[id];s++) A.co[A.used+s-nlo]=A.co[A.off[id]+s-A.lo[id]]; A.off[id]=(u32)A.used; A.used+=ln; A.lo[id]=nlo; }
        u128*d=&A.co[A.off[id]]; int l=A.lo[id],h=min(A.hi[id],lo+len-1+x); for(int s=nlo;s<=h;s++) d[s-l]+=co[s-nlo];
        if(j==T && (mv.flag&ONE)) for(int s=nlo;s<=min(N,lo+len-1+x);s++) F[s]+=co[s-nlo]; // ring complete and all occupied runs already joined
      } }
  }
  flush(); out[0].finish(); out[1].finish(); nStates=cnt; peakStates=max(peakStates,cnt);
}
int main(int argc,char**argv){
  N=atoi(argv[1]); HOLES=atoi(argv[2]); if(argc>3) SLACK=atoi(argv[3]); double t0=now();
  F[0]=1; F[1]+=1; // centre alone; centre + first ring
  const char*ck=argc>5?argv[4]:nullptr; double maxs=argc>5?atof(argv[5]):1e18; int k0=2;
  Reader in; { Writer w; w.need(); w.u64w(1); w.u64w(1); w.u64w(0); w.w[0]=1; w.w[1]=0; w.w+=2; w.left-=2; { u128 one=1; w.block(&one,1); } w.finish(); in.c=w.c; }
  if(ck) if(FILE*f=fopen(ck,"rb")){ // resume
    while(!in.c.empty()){ putChunk(in.c.front().p); in.c.pop_front(); } u64 hd[4]; if(fread(hd,8,4,f)!=4||(int)hd[0]!=N||(int)hd[1]!=HOLES){ fprintf(stderr,"bad checkpoint\n"); return 1; }
    k0=(int)hd[2]; if(fread(F,sizeof(F),1,f)!=1) return 1; for(u64 i=0;i<hd[3];i++){ Chunk c; c.p=getChunk(); if(fread(&c.used,4,1,f)!=1||fread(c.p,1,c.used,f)!=c.used){ fprintf(stderr,"short checkpoint\n"); return 1; } in.c.push_back(c); } fclose(f); fprintf(stderr,"resumed before ring %d\n",k0); }
  for(int k=k0;k<=N;k++){ u64 ringPeak=0;
    if(ck && now()-t0>maxs){ string tmp=string(ck)+".tmp"; FILE*f=fopen(tmp.c_str(),"wb"); u64 hd[4]={(u64)N,(u64)HOLES,(u64)k,(u64)in.c.size()}; fwrite(hd,8,4,f); fwrite(F,sizeof(F),1,f); for(auto&c:in.c){ fwrite(&c.used,4,1,f); if(fwrite(c.p,1,c.used,f)!=c.used){ fprintf(stderr,"write error\n"); return 1; } } if(fclose(f)){ fprintf(stderr,"write error\n"); return 1; } rename(tmp.c_str(),ck); fprintf(stderr,"checkpoint before ring %d\n",k); return 75; }
    for(int j=1;j<=k;j++){ Writer out[2]; step(in,out,j==1?k-1:k,j==1,k,j); in.c=out[0].c; for(auto&c:out[1].c) in.c.push_back(c); ringPeak=max(ringPeak,nStates); if(!nStates) break; }
    fprintf(stderr,"ring %d peak %llu states %llu trans %.3g mem %zu MB t=%.1f\n",k,(unsigned long long)ringPeak,(unsigned long long)nStates,(double)trans,peakChunks,now()-t0);
    if(!nStates) break; }
  for(int n=0;n<=N;n++) printf("%d %s\n",n,str(F[n]).c_str());
  fprintf(stderr,"peak states %llu, peak stream memory %zu MB, time %.1f s, remembered relabellings %zu\n",(unsigned long long)peakStates,peakChunks,now()-t0,memo.n);
}
