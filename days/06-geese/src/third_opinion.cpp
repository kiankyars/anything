// third_opinion.cpp : one more check, written later and separately from the first programs: small, fast, numbers modulo 2^32 only.
//
// It lays the cells of the paper cone ring by ring from the tip outwards (ring k has k cells, cell 0 is the corner cell). State:
//   v = which rim cells are filled (top bit = the cell to be covered next, lowest bit = the newest cell),
//   p = bracket word: the outline strands crossing the rim, paired up by the outline inside the rim (bit 0 = the strand between the
//       newest cell and the top one, 1 = opening bracket).
// For each (v, p) it keeps the number of ways for each number of cells. When the last pair of strands closes with everything outside
// empty, a snowflake is finished. The v's are kept sorted, so every step merges two sorted lists.
//
// usage: third_opinion N [slack]     prints n and F(n) modulo 2^32 for n <= N <= 40 (mirror images counted separately).
//        -DCOEF=uint64_t gives numbers modulo 2^64. slack > 0 makes the early stopping more careful and must not change the output.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <chrono>
#include <sys/mman.h>
using namespace std; typedef uint64_t u64; typedef uint32_t u32;
#ifndef COEF
#define COEF uint32_t
#endif
typedef COEF T; static const int TW=sizeof(T)/4;
static int N,SL; static T F[64];
struct Buf{ u32*a=0; size_t n=0,cap=0; void need(size_t m){ if(n+m>cap){ cap=max(n+m,cap+cap/4+4096); a=(u32*)realloc(a,cap*4); if(!a){fprintf(stderr,"oom\n");exit(1);} } } };
struct Gen{ vector<u64> v,off; Buf w; size_t states=0; void clear(){ v.clear(); off.clear(); w.n=0; states=0; } };
static const int MAXC=22;
template<class Q> static Q* big(size_t n){ size_t by=(n*sizeof(Q)+(2u<<20)-1)&~(size_t)((2u<<20)-1); void*p=aligned_alloc(2u<<20,by); madvise(p,by,MADV_HUGEPAGE); memset(p,0,by); return (Q*)p; }
static uint8_t*P0; static u64*grp[2];
static inline int par0(u32 p){ int e=P0[p]; if(!e){ int d=1; do{ e++; d+=(p>>e&1)?1:-1; }while(d); P0[p]=e; } return e; }
// which gaps between filled runs belong to the same empty piece inside the rim: 4-bit label of the gap after run r; top bit = already computed
static u64 groups(int first,u32 p,int cnt){ u64&z=grp[first][p|(1u<<cnt)]; if(z) return z; int m=cnt/2,q[24],st[24],sp=0; for(int c=0;c<cnt;c++) if(p>>c&1) st[sp++]=c; else { int o=st[--sp]; q[c]=o;q[o]=c; }
  int uf[12]; for(int r=0;r<m;r++) uf[r]=r; auto fnd=[&](int x){ while(uf[x]!=x)x=uf[x]; return x; };
  for(int r=0;r<m;r++){ int startNext=(first+2*r+2)%cnt; int e=q[startNext]; int s=((e-first-1+2*cnt)%cnt)/2; int x=fnd(r),y=fnd(s); if(x!=y) uf[x]=y; }
  int lab[12],nl=0; for(int r=0;r<m;r++) lab[r]=-1; u64 res=1ULL<<63; for(int r=0;r<m;r++){ int x=fnd(r); if(lab[x]<0) lab[x]=nl++; res|=(u64)lab[x]<<(4*r); } z=res; return z; }
// ---- early stopping. The empty cells must reach the outside and the filled ones must hang together, so of all gaps of one empty piece
// exactly one stays open and the others get bridged further out. Bridging a gap of g cells takes at least g+1 cells (one more if the
// corner cell lies in the gap, one less at the step between old and new ring). lowb = the least number of cells still needed.
struct BI{ int cnt,m,first,total; int8_t pr[12]; bool bad; };
static void binfo(BI&I,u64 v,int L,int j,bool complete){ u64 full=(1ULL<<L)-1; u64 w=(v^((v>>1)|((v&1)<<(L-1))))&full; int cnt=__builtin_popcountll(w); I.cnt=cnt; I.m=cnt/2; I.total=0; I.bad=cnt>20;  if(!cnt||I.bad){ I.first=0; return; }
  int h[64],c=0; u64 t=w; while(t){ int b=63-__builtin_clzll(t); t^=1ULL<<b; h[c++]=b; } I.first=(v>>h[0]&1)?0:1; int m=I.m; if(m<2) return;
  int h0= complete?0:j-1; bool cor=!(v>>h0&1);
  for(int r=0;r<m;r++){ int gs=h[(I.first+2*r+1)%cnt], ge=h[(I.first+2*r+2)%cnt]; // gap cells: bit gs down to bit ge+1 (cyclically)
    int g=(gs-ge+L)%L; int pr=g+1; if(cor && (gs-h0+L)%L<g) pr++; if(!complete && gs==L-1 && (v&1)) pr--; I.pr[r]=pr; I.total+=pr; } }
static inline int lowb(const BI&I,u32 p){ if(I.m<2) return 0; u64 z=groups(I.first,p,I.cnt); int mx[12]={0}; int s=I.total; for(int r=0;r<I.m;r++){ int l=(z>>(4*r))&15; if(I.pr[r]>mx[l]){ s-=I.pr[r]-mx[l]; mx[l]=I.pr[r]; } } s-=SL; return s<0?0:s; }
struct Slot{ u32 p; int lo,hi; T c[48]; };
int main(int argc,char**argv){ N=atoi(argv[1]); SL=argc>2?atoi(argv[2]):0; auto t0=chrono::steady_clock::now(); auto el=[&]{ return chrono::duration<double>(chrono::steady_clock::now()-t0).count(); };
  P0=big<uint8_t>(1u<<MAXC); grp[0]=big<u64>(1u<<MAXC); grp[1]=big<u64>(1u<<MAXC); u32*tab[2]={big<u32>(1u<<MAXC),big<u32>(1u<<MAXC)};
  vector<Slot> slots[2]; slots[0].resize(256); slots[1].resize(256); int ns[2]={0,0}; BI bi[2]; Gen A,B; double work=0; size_t peak=0,pw=0;
  auto flush=[&](Gen&out,u64 vv,int X){ if(!ns[X]) return; size_t before=out.states,o=out.w.n; int cnt=bi[X].cnt; for(int s=0;s<ns[X];s++){ Slot&S=slots[X][s]; tab[X][S.p|(1u<<cnt)]=0; if(S.hi<S.lo) continue; int len=S.hi-S.lo+1; out.w.need(1+len*TW); u32*q=out.w.a+out.w.n; q[0]=S.p|((u32)S.lo<<20)|((u32)(len-1)<<26); memcpy(q+1,S.c+S.lo,len*sizeof(T)); out.w.n+=1+len*TW; out.states++; }
    ns[X]=0; if(out.states>before){ out.v.push_back(vv); out.off.push_back(o); } };
  auto put=[&](int X,u32 p,const T*src,int lo,int len,int add){ if(bi[X].bad){ if(N>40){ fprintf(stderr,"too many strands\n"); exit(1); } return; } /* 11 runs need more than 40 cells: a stem of 20, a bar of 20, 11 teeth */ u32&tt=tab[X][p|(1u<<bi[X].cnt)]; int a=lo+add; Slot*S;
    if(!tt){ if(ns[X]==(int)slots[X].size()) slots[X].resize(slots[X].size()*2); S=&slots[X][ns[X]]; tt=++ns[X]; S->p=p; S->hi=N-lowb(bi[X],p); S->lo=S->hi+1; } else S=&slots[X][tt-1];
    int e=min(S->hi,a+len-1); if(a>e) return; if(a<S->lo){ for(int x=a;x<S->lo;x++) S->c[x]=0; S->lo=a; } T*d=S->c; const T*q=src-a; for(int x=a;x<=e;x++) d[x]+=q[x]; };
  // give used-up input pages back to the system
  size_t fr[2]; auto freeup=[&](int wh,size_t from,size_t upto){ size_t&f=fr[wh]; if(f<from) f=from; if(upto>f+(4u<<20)){ uintptr_t a=((uintptr_t)(A.w.a+f)+4095)&~(uintptr_t)4095,b=(uintptr_t)(A.w.a+upto)&~(uintptr_t)4095; if(b>a) madvise((void*)a,b-a,MADV_DONTNEED); f=upto; } };
  F[0]=1; A.v.push_back(1); /* ring 1 is one filled cell */ A.off.push_back(0); A.w.need(1+TW); { A.w.a[0]=(1u<<20); T one=1; memcpy(A.w.a+1,&one,sizeof(T)); A.w.n=1+TW; A.states=1; }
  for(int k=1;k<=N && A.v.size();k++){ size_t smax=0,wmax=0;
    { // first cell of ring k+1: it goes in between the corner cell of ring k (lowest bit) and cell 1 (top bit)
      B.clear(); int L=k,L2=k+1; A.off.push_back(A.w.n); fr[0]=0;
      for(size_t x=0;x<A.v.size();x++){ u64 v=A.v[x]; int a=v&1,c=v>>(L-1)&1; bool w=a!=c; for(int X=0;X<2;X++) binfo(bi[X],2*v+X,L2,1,false); u32*q=A.w.a+A.off[x],*qe=A.w.a+A.off[x+1];
        while(q<qe){ u32 p=q[0]&0xfffff; int lo=q[0]>>20&63,len=(q[0]>>26)+1; const T*src=(const T*)(q+1); q+=1+len*TW; 
          put(a,p,src,lo,len,a); int X=1-a; if(w){ int e=par0(p); put(X,(p>>1)|(1u<<(e-1)),src,lo,len,X); } else put(X,(p<<1)|1,src,lo,len,X); }
        flush(B,2*v,0); flush(B,2*v+1,1); freeup(0,0,A.off[x+1]); }
      swap(A,B); smax=max(smax,A.states); wmax=max(wmax,A.w.n); work+=A.states; }
    int L=k+1; u64 low=(1ULL<<(L-1))-1;
    for(int j=2;j<=k+1;j++){ bool complete=j==k+1; B.clear(); size_t n=A.v.size(),h=lower_bound(A.v.begin(),A.v.end(),1ULL<<(L-1))-A.v.begin(),x0=0,x1=h; A.off.push_back(A.w.n); fr[0]=fr[1]=0; size_t mid=A.off[h];
      while(x0<h||x1<n){ u64 u=~0ULL; if(x0<h) u=A.v[x0]&low; if(x1<n) u=min(u,A.v[x1]&low); for(int X=0;X<2;X++) binfo(bi[X],2*u+X,L,j,complete); int a=u&1,c= L==2?a:(int)(u>>(L-2)&1);
        for(int Bc=0;Bc<2;Bc++){ size_t&xx=Bc?x1:x0; size_t lim=Bc?n:h; if(xx>=lim||(A.v[xx]&low)!=u) continue; u32*q=A.w.a+A.off[xx],*qe=A.w.a+A.off[xx+1]; xx++; bool wl=a!=Bc,wr=Bc!=c; int cnt=bi[Bc].cnt; int X=1-Bc;
          while(q<qe){ u32 p=q[0]&0xfffff; int lo=q[0]>>20&63,len=(q[0]>>26)+1; const T*src=(const T*)(q+1); q+=1+len*TW; u32 rot=p; if(wl||wr){ int e=par0(p); rot=(p>>1)|(1u<<(e-1)); }
            put(Bc,wl?rot:p,src,lo,len,Bc);
            if(!wl&&!wr) put(X,(p<<1)|1,src,lo,len,X); else if(wl&&!wr) put(X,p,src,lo,len,X); else if(!wl) put(X,rot,src,lo,len,X);
            else { if(!(p>>1&1)){ if(cnt==2&&X==0) for(int z=0;z<len;z++) F[lo+z]+=src[z]; continue; } int e=1+par0(p>>1); put(X,(p|(1u<<e))>>2,src,lo,len,X); } } }
        flush(B,2*u,0); flush(B,2*u+1,1); freeup(0,0,A.off[x0]); freeup(1,mid,A.off[x1]); }
      swap(A,B); smax=max(smax,A.states); wmax=max(wmax,A.w.n); work+=A.states; }
    peak=max(peak,smax); pw=max(pw,wmax); fprintf(stderr,"ring %d: max states %zu, %.0f MB, state-steps %.3g, t=%.1f\n",k+1,smax,wmax*4/1048576.0,work,el()); }
  for(int n=0;n<=N;n++) printf("%d %llu\n",n,(unsigned long long)F[n]); fprintf(stderr,"peak %zu states, %.0f MB, time %.1f\n",peak,pw*4/1048576.0,el()); }
