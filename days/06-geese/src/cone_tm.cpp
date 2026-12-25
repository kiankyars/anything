// cone_tm.cpp : ring-by-ring transfer matrix for hexagon patterns on a cone / in a wedge.
//
// Mode cone  : S sectors of 60 degrees glued to a cone. S=1 -> patterns with sixfold rotation symmetry,
//              S=6 -> the ordinary plane with a marked cell (used for validation against A001207).
// Mode wedge : the 30-degree wedge between two mirror axes -> patterns with all twelve symmetries.
//
// We build the pattern ring by ring outward from the centre cell and remember only the "frontier": the colours
// (occupied A / empty E) of the outermost processed cells and how the boundary curve hooks up below them.
// Between consecutive frontier cells there is either no wall (same colour) or a wall = a strand of the boundary
// curve; strands are matched in pairs below the frontier without crossings, so "(" and ")" describe everything.
// Hole-free + connected <=> the boundary is ONE closed curve <=> no loop is ever closed before the end.
//
// usage: cone_tm cone  S N holes(0/1) [prune 0/1] 
//        cone_tm wedge N [prune 0/1]
// N = number of orbits of cells (cone) or weight n (wedge). Output: lines "n count".
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
#ifdef MODP
typedef u64 Coef; static const u64 P=MODP; // P < 2^63
static inline void addc(Coef&a,Coef b){ a+=b; if(a>=P) a-=P; }
#else
typedef u128 Coef; static inline void addc(Coef&a,Coef b){ a+=b; }
#endif
static string str(u128 v){ if(!v) return "0"; string s; while(v){ s+=char('0'+(int)(v%10)); v/=10; } reverse(s.begin(),s.end()); return s; }
static int N, S=1, HOLES=0, PRUNE=1, WEDGE=0;
static const u128 COL=((u128)1)<<127;           // top bit: colour of first frontier cell (1 = occupied)
static inline int get(u128 w,int p){ return (int)((w>>(2*p))&3); }
static inline u128 bit(int v,int p){ return ((u128)v)<<(2*p); }
static const u64 M5=0x5555555555555555ULL;
static inline int nwalls(u128 w){ u64 a=(u64)w,b=(u64)(w>>64); return __builtin_popcountll((a|(a>>1))&M5)+__builtin_popcountll((b|(b>>1))&M5); }
static inline u128 low(u128 w,int p){ return p<=0?0: w&((((u128)1)<<(2*p))-1); } // positions 0..p-1
// partner of the bracket at p, or -1 if unmatched
static inline int partner(u128 w,int p,int len){ int t=get(w,p),d=0;
  if(t==1){ for(int q=p;q<len;q++){ int x=get(w,q); if(x==1)d++; else if(x==2){ if(--d==0) return q; } } }
  else { for(int q=p;q>=0;q--){ int x=get(w,q); if(x==2)d++; else if(x==1){ if(--d==0) return q; } } }
  return -1; }

struct Table{
  size_t cap=0,mask=0,n=0; vector<u128> key; vector<u32> off; vector<u8> lo,hi;
  vector<Coef*> chunk; size_t used=0; static const size_t CS=1u<<20;
  static inline u64 h(u128 k){ u64 a=(u64)k,b=(u64)(k>>64); a^=a>>31; a*=0x9E3779B97F4A7C15ULL; a^=b*0xC2B2AE3D27D4EB4FULL+0x165667B19E3779F9ULL; a^=a>>29; a*=0xBF58476D1CE4E5B9ULL; a^=a>>32; return a; }
  void init(size_t want){ size_t c=1024; while(c*6<want*10) c<<=1; if(c!=cap){ cap=c; mask=c-1; key.assign(c,0); off.assign(c,0); lo.assign(c,0); hi.assign(c,0);} else fill(key.begin(),key.end(),(u128)0); n=0; used=0; }
  void freeall(){ for(auto p:chunk) free(p); chunk.clear(); key=vector<u128>(); off=vector<u32>(); lo=vector<u8>(); hi=vector<u8>(); cap=0; used=0; n=0; }
  inline Coef* at(u32 o){ return chunk[o>>20]+(o&(CS-1)); }
  u32 alloc(int len){ size_t r=used&(CS-1); if(r+len>CS) used+=CS-r; if((used>>20)>=chunk.size()){ Coef*p=(Coef*)malloc(CS*sizeof(Coef)); if(!p){fprintf(stderr,"oom\n");exit(1);} chunk.push_back(p);} u32 o=(u32)used; if(used+len>0xFFFFFFF0ULL){fprintf(stderr,"pool overflow\n");exit(1);} used+=len; memset(at(o),0,len*sizeof(Coef)); return o; }
  void grow(){ size_t oc=cap; vector<u128> k2; vector<u32> o2; vector<u8> l2,h2; k2.swap(key); o2.swap(off); l2.swap(lo); h2.swap(hi); cap=oc*2; mask=cap-1; key.assign(cap,0); off.assign(cap,0); lo.assign(cap,0); hi.assign(cap,0);
    for(size_t i=0;i<oc;i++) if(k2[i]){ size_t j=h(k2[i])&mask; while(key[j]) j=(j+1)&mask; key[j]=k2[i]; off[j]=o2[i]; lo[j]=l2[i]; hi[j]=h2[i]; } }
};
static Table T0,T1; static Table*cur=&T0,*nxt=&T1;

// ---- lower bound on the number of further orbits needed to join all occupied pieces ----
// frontier: T cells, walls at positions 0..T-1 (cone: position T-1 joins last to first) or 0..T-2 (wedge)
// kink = index of last processed cell of the new ring if the ring is unfinished, else -1. seam=1: cell T-1 is the extra copy 0'.
// For an E-gap of g cells the joining path over it needs at least  g+1 + kinkadj + seamadj  cells.
// E-gaps that are linked to each other below the frontier: all but one of them must be closed.
static int lowerBound(u128 k,int T,int kink,int seam){
  int c0=(k&COL)?1:0; u128 w=k&~COL; int L=WEDGE?T-1:T;
  int pos[64],typ[64],m=0; // walls
  { u64 a=(u64)w; int base=0; for(int rep=0;rep<2;rep++){ u64 x=(a|(a>>1))&M5; while(x){ int b=__builtin_ctzll(x); pos[m]=base+b/2; typ[m]=(int)((a>>b)&3); m++; x&=x-1; } a=(u64)(w>>64); base=32; } }
  (void)L;
  if(m<=2 && !WEDGE) return 0; if(WEDGE && m<=1) return 0;
  int par[64],st[64],sp=0; for(int i=0;i<m;i++){ if(typ[i]==1) st[sp++]=i; else if(sp){ int j=st[--sp]; par[i]=j; par[j]=i; } else par[i]=-1; } while(sp) par[st[--sp]]=-1;
  // run r (r=0..m): cells between wall r-1 and wall r. In the cone run 0 and run m are the same run.
  // E-runs: run r is E iff (c0 ^ (r&1))==0
  int cost[65]; int first=c0?1:0; // first E-run index
  int res=0;
  if(!WEDGE){
    // E-runs r=first, first+2, ... ; r in 0..m-1 (cyclic, m even)
    for(int r=first;r<m;r+=2){ int a=(r==0)?pos[m-1]:pos[r-1]; int b=pos[r]; // left A cell index = a, right A cell index = b+1
      int g=(r==0)? (T-1-a)+(b+1) : b-a; int c=g+1;
      bool kinkE=false;
      // cells from a (A) to b+1 (A)
      if(kink>=0){ // pair (kink,kink+1) inside [a..b+1]?
        bool in = (r==0)? (kink>=a || kink<=b) : (kink>=a && kink<=b);
        if(in && kink==a) c-=1; else if(in) kinkE=true; }
      if(seam){ // pair (T-1,0) inside
        if(r==0) c+= kinkE?0:1;   // first cell X0 is E here (if the gap also spans the kink the bridge can stay on the next ring)
        else if(c0 && b==T-1) c-=1; // gap ends exactly at the seam: X0 is occupied, wall at position T-1
      } else if(r==0) c+=1;       // finished ring: gap contains corner cell 0
      cost[r]=c<0?0:c; }
    bool vis[65]={0};
    for(int r=first;r<m;r+=2) if(!vis[r]){ int sum=0,mx=0,q=r; do{ vis[q]=true; sum+=cost[q]; mx=max(mx,cost[q]); // follow right wall q to its partner, the E-run on the other side
        int p=par[q]; // wall index; E-run adjacent to wall p: either run p (wall p is its right wall) or run p+1
        int e=((c0^(p&1))==0)?p:(p+1)%m; q=e; } while(q!=r); res+=sum-mx; }
  } else {
    // linear: runs 0..m. E-run touching an axis end can never be closed.
    for(int r=first;r<=m;r+=2){ if(r==0||r==m){ cost[r]=1000; continue; } int a=pos[r-1],b=pos[r]; int g=b-a,c=g+1; if(kink>=0 && kink==a) c-=1; cost[r]=2*c; }
    // components of E-runs via matched walls
    int id[65]; for(int r=first;r<=m;r+=2) id[r]=r; 
    auto fnd=[&](int x){ while(id[x]!=x) x=id[x]; return x; };
    for(int i=0;i<m;i++) if(par[i]>i){ int p=par[i]; int e1=((c0^(i&1))==0)?i:i+1, e2=((c0^(p&1))==0)?p:p+1; int x=fnd(e1),y=fnd(e2); if(x!=y) id[y]=x; }
    int sum[65]={0},mx[65]={0}; for(int r=first;r<=m;r+=2){ int x=fnd(r); sum[x]+=cost[r]; mx[x]=max(mx[x],cost[r]); }
    for(int r=first;r<=m;r+=2) if(fnd(r)==r) res+=sum[r]-mx[r];
  }
  return res;
}
static u64 nTrans=0;
static inline void emit(u128 key,int shift,const Coef*src,int slo,int shi,int T,int kink,int seam){
  Table&t=*nxt; nTrans++;
  size_t j=Table::h(key)&t.mask; while(t.key[j] && t.key[j]!=key) j=(j+1)&t.mask;
  int nlo=slo+shift;
  if(!t.key[j]){
    int lb=PRUNE?lowerBound(key,T,kink,seam):0; int nh=N-lb; if(nlo>nh) return;
    if((t.n+1)*10>t.cap*7){ t.grow(); j=Table::h(key)&t.mask; while(t.key[j]) j=(j+1)&t.mask; }
    t.key[j]=key; t.lo[j]=nlo; t.hi[j]=nh; t.off[j]=t.alloc(nh-nlo+1); t.n++;
  } else if(nlo<t.lo[j]){ int nh=t.hi[j]; u32 o=t.alloc(nh-nlo+1); Coef*d=t.at(o),*s=t.at(t.off[j]); for(int x=t.lo[j];x<=nh;x++) d[x-nlo]=s[x-t.lo[j]]; t.off[j]=o; t.lo[j]=nlo; }
  Coef*d=t.at(t.off[j]); int l=t.lo[j],h=min((int)t.hi[j],shi+shift);
  for(int x=nlo;x<=h;x++) addc(d[x-l],src[x-nlo]);
}
// join strands at positions p,p+1 (both present) and erase them. returns false if forbidden.
static inline bool join(u128&w,int p,int len,int colB){
  int s1=get(w,p),s2=get(w,p+1);
  if(s1==1&&s2==2){ w&=~(bit(3,p)|bit(3,p+1)); return HOLES && colB==0; } // closes a loop round B1: a hole (allowed only with HOLES) or a lost island
  if(s1==2&&s2==1){ if(WEDGE){ if(partner(w,p,len)<0 && partner(w,p+1,len)<0) return false; } }
  else if(s1==2&&s2==2){ int p1=partner(w,p,len); if(p1>=0){ w&=~bit(3,p1); w|=bit(2,p1);} }
  else if(s1==1&&s2==1){ int q2=partner(w,p+1,len); if(q2>=0){ w&=~bit(3,q2); w|=bit(1,q2);} }
  w&=~(bit(3,p)|bit(3,p+1)); return true;
}
static Coef F[256]; static size_t peak=0; static double tstart; 
static double now(){ return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
static void swapT(){ peak=max(peak,nxt->n); swap(cur,nxt); }
template<class Fn> static void forall(Fn f){ Table&t=*cur; for(size_t i=0;i<t.cap;i++) if(t.key[i]) f(t.key[i],t.at(t.off[i]),(int)t.lo[i],(int)t.hi[i]); }
// all occupied runs joined below the frontier?  every interior E-run has its two walls matched to each other
static bool finalState(u128 k){ int c0=(k&COL)?1:0; u128 w=k&~COL; int seq[64],m=0; for(int p=0;p<63;p++){ int x=get(w,p); if(x) seq[m++]=x; }
  if(m==0) return c0==1;
  if(!WEDGE){ if(c0){ for(int i=0;i<m;i++) if(seq[i]!=(i%2?2:1)) return false; return true; }
    if(seq[0]!=1||seq[m-1]!=2) return false; for(int i=1;i<m-1;i++) if(seq[i]!=(i%2?1:2)) return false; return true; }
  // wedge: runs 0..m; E-run r has left wall r-1 and right wall r
  int depthOK=1; (void)depthOK; int first=c0?1:0; for(int r=first;r<=m;r+=2){ int lw=r-1,rw=r; if(lw>=0&&rw<m){ if(!(seq[lw]==1&&seq[rw]==2)) return false; } else if(lw<0&&rw<m){ if(seq[rw]!=2) return false; } else if(lw>=0&&rw>=m){ if(seq[lw]!=1) return false; } }
  // first E-run at left end must hang on the left axis: its wall ")" is then automatically unmatched (first wall); same on the right
  return true; }
static void collect(){ forall([&](u128 k,Coef*c,int lo,int hi){ if(finalState(k)) for(int s=lo;s<=hi;s++) addc(F[s],c[s-lo]); }); }

static void runCone(){
  // ring 0: the centre cell. Start as a "ring" with K=1... for S sectors ring 1 is made of S corner cells around the centre.
  // state after centre: frontier = [centre] cyclic, no walls, colour A, 0 orbits used.
  cur->init(16); nxt->init(16);
  { Coef one=1; swap(cur,nxt); emit(COL,0,&one,0,0,1,-1,0); swap(cur,nxt); }
  addc(F[0],1);
  for(int k=1;k<=N;k++){
    int K=(k==1)?1:S*(k-1), Kn=S*k;
    // X0 above cell 0; frontier becomes [X0, 0, 1..K-1, 0']  (k==1: [X0, centre] and the centre is "0'")
    int T=(k==1)?2:K+2;
    nxt->init(cur->n*2);
    forall([&](u128 key,Coef*c,int lo,int hi){ int c0=(key&COL)?1:0; u128 w=key&~COL;
      for(int X=0;X<2;X++){ u128 v=(k==1)?0:(w<<2); if(X!=c0) v|=bit(1,0)|bit(2,T-1); if(X) v|=COL; 
        if(Kn==1){ // S=1, ring 1: a single self-adjacent cell; close at once
          if(X!=c0) continue; v=X?COL:0; emit(v,X,c,lo,hi,1,-1,0); }
        else emit(v,X,c,lo,hi,T,0,1); } });
    swapT();
    for(int i=1;i<Kn;i++){
      bool corner=(i%k==0), last=(i==Kn-1);
      nxt->init(cur->n+cur->n/4);
      int T2=corner?T+1:T; // frontier length after this step
      forall([&](u128 key,Coef*c,int lo,int hi){ int c0=(key&COL)?1:0; u128 w=key&~COL; int cL=c0^(nwalls(low(w,i-1))&1);
        for(int X=0;X<2;X++){ u128 v=w; 
          if(corner){ int s=get(w,i-1); int B=cL^(s?1:0); // insert X between L and B
            u128 lo_=low(w,i-1), hi_=(w>>(2*i))<<(2*(i+1)); v=lo_|hi_;
            if(s==0){ if(X!=cL) v|=bit(1,i-1)|bit(2,i); } else { if(X==cL) v|=bit(s,i); else v|=bit(s,i-1); } (void)B; }
          else { int s1=get(w,i-1),s2=get(w,i); int B1=cL^(s1?1:0); u128 r=w&~(bit(3,i-1)|bit(3,i));
            if(!s1&&!s2){ v= X==cL? r : r|bit(1,i-1)|bit(2,i); }
            else if(!s1||!s2){ int s=s1|s2; int B2=cL^1; v= X==B2? r|bit(s,i-1) : r|bit(s,i); }
            else { if(X==B1) v=w; else { v=w; if(!join(v,i-1,T2,B1)) continue; } } }
          u128 kk=v; int TT=T2;
          if(last){ // close the ring: cell 0' (index Kn) is now covered; walls Kn-1 (X_last,0') and Kn (0',X_0)
            int a=get(v,Kn-1),b=get(v,Kn); if(a&&b){ int cB=X^1; if(!join(kk,Kn-1,T2,cB)) continue; } else { kk=v&~(bit(3,Kn-1)|bit(3,Kn)); kk|=bit(a|b,Kn-1); } TT=Kn; }
          if(c0) kk|=COL;
          if(!kk) continue; // everything empty: only reachable by closing the outer loop, never here
          if(last) emit(kk,X,c,lo,hi,TT,-1,0); else emit(kk,X,c,lo,hi,TT,i,1);
        } });
      T=T2; swapT();
    }
    collect();
    fprintf(stderr,"ring %d states %zu peak %zu coefs %zu trans %.3g t=%.1f\n",k,cur->n,peak,cur->used,(double)nTrans,now()-tstart);
    if(cur->n==0) break;
  }
}
static void runWedge(){
  cur->init(16); nxt->init(16);
  { Coef one=1; swap(cur,nxt); emit(COL,1,&one,0,0,1,-1,0); swap(cur,nxt); } // ring 1: one cell, on the left axis, must be occupied, weight 1
  addc(F[0],1); collect();
  for(int k=2;k<=N;k++){
    int h=(k-1)/2, hn=k/2; // last indices of old and new ring
    int T=h+2; // frontier [X0,0..h]
    nxt->init(cur->n*2);
    forall([&](u128 key,Coef*c,int lo,int hi){ int c0=(key&COL)?1:0; u128 w=key&~COL;
      for(int X=0;X<2;X++){ if(!c0&&X) continue; u128 v=w<<2; if(X!=c0) v|=bit(2,0); if(X) v|=COL; else if(!v) continue;
        emit(v,X,c,lo,hi,T,0,0); } });
    swapT();
    for(int i=1;i<=hn;i++){
      bool lastEven=(k%2==0 && i==hn), lastOdd=(k%2==1 && i==hn); int wt=(k%2==0&&i==k/2)?1:2;
      nxt->init(cur->n+cur->n/4);
      forall([&](u128 key,Coef*c,int lo,int hi){ int c0=(key&COL)?1:0; u128 w=key&~COL; int cL=c0^(nwalls(low(w,i-1))&1);
        for(int X=0;X<2;X++){ u128 v;
          int s1=get(w,i-1); int B1=cL^(s1?1:0);
          if(lastEven){ // no B2: the right axis runs through the middle of X
            if(X!=B1 && !(B1==1&&X==0)) continue; // on the axis the colour may only change once, from A to E
            if(!s1){ v= X==cL? w : w|bit(1,i-1); }
            else { if(X==B1) v=w; else { if(partner(w,i-1,T)<0) continue; v=w&~bit(3,i-1); } }
          } else {
            int s2=get(w,i); u128 r=w&~(bit(3,i-1)|bit(3,i));
            if(!s1&&!s2){ v= X==cL? r : r|bit(1,i-1)|bit(2,i); }
            else if(!s1||!s2){ int s=s1|s2; int B2=cL^1; v= X==B2? r|bit(s,i-1) : r|bit(s,i); }
            else { if(X==B1) v=w; else { v=w; if(!join(v,i-1,T,B1)) continue; } }
            if(lastOdd){ int s=get(v,i); if(s){ // X differs from the old axis cell B2: the wall runs into the right axis
                 if(!(X==0)) continue; // need B2=A, X=E
                 if(partner(v,i,T)<0) continue; // would complete the outline
                 v&=~bit(3,i); } }
          }
          if(c0) v|=COL; if(!v) continue;
          bool done=(i==hn);
          if(done) emit(v,X?wt:0,c,lo,hi,hn+1,-1,0); else emit(v,X?wt:0,c,lo,hi,T,i,0);
        } });
      swapT();
    }
    collect();
    if(k%4==0||cur->n==0) fprintf(stderr,"ring %d states %zu peak %zu coefs %zu trans %.3g t=%.1f\n",k,cur->n,peak,cur->used,(double)nTrans,now()-tstart);
    if(cur->n==0) break;
  }
}
int main(int argc,char**argv){ tstart=now();
  string mode=argv[1];
  if(mode=="cone"){ S=atoi(argv[2]); N=atoi(argv[3]); HOLES=atoi(argv[4]); if(argc>5) PRUNE=atoi(argv[5]); if(S*N+3>63){ fprintf(stderr,"too wide\n"); return 1; } runCone(); }
  else { WEDGE=1; N=atoi(argv[2]); if(argc>3) PRUNE=atoi(argv[3]); runWedge(); }
  for(int n=0;n<=N;n++) printf("%d %s\n",n,str(F[n]).c_str());
  fprintf(stderr,"peak states %zu  time %.1f s\n",peak,now()-tstart);
}
