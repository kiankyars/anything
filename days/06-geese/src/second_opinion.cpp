// second_opinion.cpp : a check of the snowflake counts, written later from the definition alone, without looking at the other programs.
//
// A snowflake with 6n+1 tiles is a set of n cells on the paper cone (ring k has k cells, 0..k-1, cell 0 is the corner cell). Set plus
// tip must be connected, and the empty cells must be connected to the outside. The other programs grow the set from the tip outwards.
// This one starts far outside, where everything is empty, and works INWARDS, cell by cell, until it reaches the tip.
//
// What it remembers:  v = which rim cells are filled (top bit = the cell to be replaced next, lowest bit = the newest cell),
//   p = a bracket word: the outline strands that cross the rim, paired up by the outline outside the rim (bit 0 = the strand between
//   the newest cell and the top one, 1 = opening bracket).  For each (v, p) it keeps the number of ways for each number of cells.
// Closing the last pair of strands ends the outline: after that every cell further in must be filled ("remain" cells).
// The v's are kept sorted, so that every step just merges two sorted lists.
//
// usage: second_opinion N [slack]     prints n and F(n) modulo 2^64 for n <= N (mirror images counted separately). N <= 38 was run.
//        compile with -DWIDE for 128-bit numbers. slack > 0 makes the early stopping more careful and must not change the output.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <chrono>
#include <sys/mman.h>
using namespace std;
typedef uint64_t u64; typedef uint32_t u32; typedef unsigned __int128 u128;
#ifdef WIDE
typedef u128 T;
#else
typedef u64 T;
#endif
static int N,SL; static T F[160];
struct Buf{ u64*a=0; size_t n=0,cap=0; void need(size_t m){ if(n+m>cap){ cap=max(n+m,cap+cap/3+4096); a=(u64*)realloc(a,cap*8); if(!a){fprintf(stderr,"oom\n");exit(1);} } } };
struct Gen{ vector<u64> v; vector<u64> off; Buf w; size_t states=0; void clear(){ v.clear(); off.clear(); w.n=0; states=0; } };
static const int TW=sizeof(T)/8;
// ---- tables for bracket words: partner of strand 0, and which filled runs of the rim already hang together outside it (blocks)
static const int MAXC=22;
static u64* blk[2]; // index p | 1<<(number of strands): block label of each run (4 bits each), bits 60..63 = number of blocks; 0 = not computed yet
static uint8_t*P0; // partner of strand 0 of a word starting with '('
template<class Q> static Q* big(size_t n){ size_t by=(n*sizeof(Q)+(2u<<20)-1)&~(size_t)((2u<<20)-1); void*p=aligned_alloc(2u<<20,by); madvise(p,by,MADV_HUGEPAGE); memset(p,0,by); return (Q*)p; }
static inline int par0(u32 p){ int e=P0[p]; if(!e){ int d=1; e=0; do{ e++; d+=(p>>e&1)?1:-1; }while(d); P0[p]=e; } return e; }
static u64 blockinfo(int first,u32 p,int cnt){ u32 ix=p|(1u<<cnt); u64 z=blk[first][ix]; if(z) return z;
  int m=cnt/2; int q[MAXC],st[MAXC],sp=0; for(int c=0;c<cnt;c++) if(p>>c&1) st[sp++]=c; else { int o=st[--sp]; q[c]=o;q[o]=c; }
  int uf[16]; for(int r=0;r<m;r++) uf[r]=r; auto fnd=[&](int x){ while(uf[x]!=x) x=uf[x]; return x; };
  for(int r=0;r<m;r++){ int e=(first+2*r+1)%cnt; int f=q[e]; int r2=((f-first+cnt)%cnt)/2; int x=fnd(r),y=fnd(r2); if(x!=y) uf[x]=y; }
  int lab[16],nb=0; u64 res=0; for(int r=0;r<m;r++) lab[r]=-1; for(int r=0;r<m;r++){ int x=fnd(r); if(lab[x]<0) lab[x]=nb++; res|=(u64)lab[x]<<(4*r); }
  res|=(u64)nb<<60; blk[first][ix]=res; return res; }
// ---- early stopping: the least number of cells that a rim still needs. All blocks must be joined further in. A gap of g empty cells is
// bridged by at least g+1 cells of the next ring (fewer if the way goes round the corner), so take the cheapest gaps that join all
// blocks (a spanning tree), and at least one cell in every ring further in. Gaps near the corner may share cells: up to 2 cells are
// taken off each of them. With the margins used here it was never above the exact cost of any rim for N = 12, 16 and 20.
struct BI{ int m,first,cnt,base,need; bool dead; int ne[3]; struct E{ int8_t w,a,b; } e[3][20]; };
static void binfo(BI&I,u64 v,int L,int k,int i){ // colours only: runs, gaps, prices. i cells of ring k are placed (i=0: ring k is complete, L=k)
  u64 full=(1ULL<<L)-1; u64 w=(v^((v>>1)|((v&1)<<(L-1))))&full; int cnt=__builtin_popcountll(w); I.cnt=cnt; I.m=cnt/2; I.base=k-1;
  bool xocc= i? (v&((1ULL<<i)-1))!=0 : true; I.need=xocc?0:1; I.dead=(i==k && !xocc); if(!cnt){ I.first=0; return; }
  int pos[64],c=0; u64 t=w; int topb=63-__builtin_clzll(t); I.first=(v>>topb&1)?0:1;
  while(t){ int h=63-__builtin_clzll(t); t^=1ULL<<h; pos[c++]=(i+(L-1-h))%L; }
  int m=I.m; if(m<2) return;
  auto cell=[&](int x){ return (int)(v>>(L-1-((x-i+L)%L))&1); };
  // run r: first cell S[r], last cell Z[r]; gap r between run r and r+1
  int S[32],Z[32]; for(int r=0;r<m;r++){ S[r]=pos[(I.first+2*r)%cnt]; Z[r]=(pos[(I.first+2*r+1)%cnt]-1+L)%L; }
  auto uof=[&](int a){ // steps from run end a (left of the corner) to the corner, and extra cost if it is still in ring k+1
      if(i==0) return k-a; if(a<=i-1) return k-a; return max(1,k-a)+1; };
  auto vof=[&](int b){ if(i==0||b<=i-1) return b; return b-1; };
  int corner=-1, crun=-1; bool c0=cell(0);
  BI::E fl[16]; int nf=0;
  for(int r=0;r<m;r++){ int ps=(Z[r]+1)%L, pe=S[(r+1)%m]; int g=(pe-ps+L)%L; 
    if(!c0 && (ps==0 || (pe<ps && pe>0))){ corner=r; continue; }
    int cst=g+1; if(i){ if(ps==i) cst--; if(pe==0) cst--; } fl[nf++]={(int8_t)max(cst,0),(int8_t)r,(int8_t)((r+1)%m)}; }
  if(c0) for(int r=0;r<m;r++){ int s=S[r],z=Z[r]; if(s==0 || z==0 || s>z) { crun=r; break; } }
  for(int pm=0;pm<3;pm++){ int ne=0; for(int z=0;z<nf;z++) I.e[pm][ne++]=fl[z];
    auto cw=[&](int A,int B){ int x=max(uof(Z[A]),vof(S[B]))-pm; if(x<0) x=0; I.e[pm][ne++]={(int8_t)x,(int8_t)A,(int8_t)B}; };
    if(corner>=0){ int K=corner,B=(corner+1)%m; cw(K,B); if(pm && m>=3){ int A=(K-1+m)%m, C=(B+1)%m; if(A!=B) cw(A,B); if(C!=K) cw(K,C); } }
    else if(pm && crun>=0 && m>=3){ int K=crun,A=(crun-1+m)%m,B=(crun+1)%m; if(A!=B) cw(A,B);
      int vl=vof(Z[K]), uf=S[K]==0?0:uof(S[K]); int x=max(max(uof(Z[A]),vl)-pm,0); I.e[pm][ne++]={(int8_t)x,(int8_t)A,(int8_t)K}; x=max(max(uf,vof(S[B]))-pm,0); I.e[pm][ne++]={(int8_t)x,(int8_t)K,(int8_t)B}; }
    I.ne[pm]=ne; for(int x=1;x<ne;x++){ auto y=I.e[pm][x]; int z=x; while(z>0 && I.e[pm][z-1].w>y.w){ I.e[pm][z]=I.e[pm][z-1]; z--; } I.e[pm][z]=y; } }
}
// the bound for one bracket word (cheapest gaps first, union-find on the blocks)
static inline int lowb(const BI&I,u32 p,int extra){ if(I.dead) return 99; if(I.m<2) return I.base+I.need;
  u64 z=blockinfo(I.first,p,I.cnt); int r=z>>60; if(r==1) return I.base+I.need;
  int pm=min(2,r-2); int left=r-1; int sum=0; const BI::E*e=I.e[pm]; int uf[16]; for(int x=0;x<r;x++) uf[x]=x;
  while(left>0){ int a=(z>>(4*e->a))&15,b=(z>>(4*e->b))&15; while(uf[a]!=a)a=uf[a]; while(uf[b]!=b)b=uf[b]; if(a!=b){ uf[a]=b; sum+=e->w; left--; } e++; }
  int lb=I.base-1+sum-extra-SL; return max(lb,I.base+I.need); }
struct Slot{ u32 p; int lo,hi; T c[72]; };
int main(int argc,char**argv){ N=atoi(argv[1]); SL=argc>2?atoi(argv[2]):0; auto t0=chrono::steady_clock::now();
  auto el=[&]{ return chrono::duration<double>(chrono::steady_clock::now()-t0).count(); };
  blk[0]=big<u64>(1u<<MAXC); blk[1]=big<u64>(1u<<MAXC); P0=big<uint8_t>(1u<<MAXC);
  u32* tab[2]={big<u32>(1u<<MAXC),big<u32>(1u<<MAXC)};
  vector<Slot> slots[2]; int ns[2]={0,0}; slots[0].resize(256); slots[1].resize(256); BI bi[2]; 
  Gen A,B; F[0]=1; size_t peak=0,peakw=0; double work=0;
  auto flush=[&](Gen&out,u64 vv,int X,int cnt){ if(!ns[X]) return; size_t before=out.states; size_t o=out.w.n;
    for(int s=0;s<ns[X];s++){ Slot&S=slots[X][s]; tab[X][S.p|(1u<<cnt)]=0; if(S.hi<S.lo) continue; int len=S.hi-S.lo+1; out.w.need(1+len*TW); u64*q=out.w.a+out.w.n; q[0]=S.p|((u64)S.lo<<32)|((u64)len<<40); memcpy(q+1,S.c+S.lo,len*sizeof(T)); out.w.n+=1+len*TW; out.states++; }
    ns[X]=0; if(out.states>before){ out.v.push_back(vv); out.off.push_back(o); } };
  auto put=[&](int X,u32 p,int cnt,const T*src,int lo,int len,int add,int extra){ u32&tt=tab[X][p|(1u<<cnt)]; int a=lo+add; Slot*S;
    if(!tt){ if(ns[X]==(int)slots[X].size()) slots[X].resize(slots[X].size()*2); S=&slots[X][ns[X]]; tt=++ns[X]; S->p=p; S->hi=N-lowb(bi[X],p,extra); S->lo=S->hi+1; }
    else S=&slots[X][tt-1];
    int e=min(S->hi,a+len-1); if(a>e) return; if(a<S->lo){ for(int x=a;x<S->lo;x++) S->c[x]=0; S->lo=a; } T*d=S->c; const T*q=src-a; for(int x=a;x<=e;x++) d[x]+=q[x]; };
  // give used-up input pages back to the system, so that the peak is about one generation instead of two
  size_t fr[2]={0,0}; auto freeup=[&](int wh,size_t from,size_t upto){ size_t&f=fr[wh]; if(f<from) f=from; if(upto>f+(4u<<20)){ uintptr_t a=((uintptr_t)(A.w.a+f)+4095)&~(uintptr_t)4095, b=(uintptr_t)(A.w.a+upto)&~(uintptr_t)4095; if(b>a) madvise((void*)a,b-a,MADV_DONTNEED); f=upto; } };
  T one=1;
  // rim = cells 0..k of ring k+1 (cell 0 is met at both ends); now lay ring k under it, cell by cell
  for(int k=N;k>=1;k--){ int L=k+1; size_t smax=0,wmax=0; u64 full=(1ULL<<L)-1;
    for(int j=0;j<k;j++){ B.clear(); int i=j+1; /* cell j of ring k replaces cell j of ring k+1 */ int extra=(i==k)?2:0; int remain=(k-1-j)+k*(k-1)/2; u64 low=(1ULL<<(L-1))-1;
      size_t n=A.v.size(); size_t h=lower_bound(A.v.begin(),A.v.end(),1ULL<<(L-1))-A.v.begin(); size_t x0=0,x1=h; bool vac=true; A.off.push_back(A.w.n); fr[0]=0; fr[1]=0; size_t mid=A.off[h];
      while(x0<h || x1<n || vac){ u64 u=~0ULL; if(x0<h) u=A.v[x0]&low; if(x1<n) u=min(u,A.v[x1]&low); if(vac) u=0; 
        int cntX[2]; for(int X=0;X<2;X++){ u64 nv=((u<<1)|X)&full; binfo(bi[X],nv,L,k,i); cntX[X]=bi[X].cnt; if(cntX[X]>=MAXC){fprintf(stderr,"too many strands\n");exit(1);} }
        if(vac){ put(1,1,2,&one,0,1,1,extra); vac=false; } // nothing filled so far: this is the first filled cell
        int a=u&1, c=(u>>(L-2))&1; if(L==2) c=a; 
        for(int Bc=0;Bc<2;Bc++){ size_t&xx=Bc?x1:x0; size_t lim=Bc?n:h; if(xx>=lim || (A.v[xx]&low)!=u) continue; u64*q=A.w.a+A.off[xx], *qe=A.w.a+A.off[xx+1]; xx++;
          bool wl=a!=Bc, wr=Bc!=c; int cnt=cntX[Bc]; int X=1-Bc; int cn2=cntX[X];
          while(q<qe){ u32 p=(u32)q[0]; int lo=q[0]>>32&255,len=q[0]>>40&255; const T*src=(const T*)(q+1); q+=1+len*TW;
            u32 rot=p; if(cnt){ if(wl||wr){ int e=par0(p); rot=(p>>1)|(1u<<(e-1)); } } // first strand moved to the end
            // X = B
            put(Bc, wl?rot:p, cnt, src,lo,len,Bc,extra);
            // X != B
            if(!wl&&!wr) put(X,(p<<1)|1,cn2,src,lo,len,X,extra);
            else if(wl&&!wr) put(X,p,cn2,src,lo,len,X,extra);
            else if(!wl&&wr) put(X,rot,cn2,src,lo,len,X,extra);
            else { if(!(p>>1&1)){ if(cnt==2 && X==1){ for(int z=0;z<len;z++){ int tot=lo+z+1+remain; if(tot<=N) F[tot]+=src[z]; } } continue; }
              int e=1+par0(p>>1); put(X,(p|(1u<<e))>>2,cn2,src,lo,len,X,extra); }
          } }
        flush(B,(u<<1),0,cntX[0]); flush(B,(u<<1)|1,1,cntX[1]); freeup(0,0,A.off[x0]); freeup(1,mid,A.off[x1]);
      }
      swap(A,B); smax=max(smax,A.states); wmax=max(wmax,A.w.n); work+=A.states; }
    // remove cell k (now the top bit): merge the two halves
    { B.clear(); u64 low=(1ULL<<k)-1; size_t n=A.v.size(); size_t h=lower_bound(A.v.begin(),A.v.end(),1ULL<<k)-A.v.begin(); size_t x0=0,x1=h; A.off.push_back(A.w.n); fr[0]=0; fr[1]=0; size_t mid=A.off[h];
      while(x0<h||x1<n){ u64 u=~0ULL; if(x0<h) u=A.v[x0]&low; if(x1<n) u=min(u,A.v[x1]&low); binfo(bi[0],u,k,k,0); int cn=bi[0].cnt; int a=u&1,c=(u>>(k-1))&1;
        for(int Bc=0;Bc<2;Bc++){ size_t&xx=Bc?x1:x0; size_t lim=Bc?n:h; if(xx>=lim||(A.v[xx]&low)!=u) continue; u64*q=A.w.a+A.off[xx],*qe=A.w.a+A.off[xx+1]; xx++;
          bool wl=a!=Bc,wr=Bc!=c; int cnt=cn+((wl&&wr)?2:0);
          while(q<qe){ u32 p=(u32)q[0]; int lo=q[0]>>32&255,len=q[0]>>40&255; const T*src=(const T*)(q+1); q+=1+len*TW;
            if(!u) continue;
            if(!(wl&&wr)) put(0,p,cn,src,lo,len,0,0);
            else { if(!(p>>1&1)){ if(cnt==2 && u==low) for(int z=0;z<len;z++){ int tot=lo+z+k*(k-1)/2; if(tot<=N) F[tot]+=src[z]; } continue; }
              int e=1+par0(p>>1); put(0,(p|(1u<<e))>>2,cn,src,lo,len,0,0); } } }
        flush(B,u,0,cn); freeup(0,0,A.off[x0]); freeup(1,mid,A.off[x1]); }
      swap(A,B); work+=A.states; }
    peak=max(peak,smax); peakw=max(peakw,wmax);
    fprintf(stderr,"ring %d: max states %zu, words %zu; complete-ring rims %zu states %zu  t=%.1f\n",k,smax,wmax,A.v.size(),A.states,el());
  }
  for(int n=0;n<=N;n++){
#ifdef WIDE
    u128 v=F[n]; char buf[64]; int p=63; buf[p]=0; do{ buf[--p]='0'+(int)(v%10); v/=10; }while(v); printf("%d %s\n",n,buf+p);
#else
    printf("%d %llu\n",n,(unsigned long long)F[n]);
#endif
  }
  fprintf(stderr,"peak states %zu words %zu, state-steps %.3g, time %.1f\n",peak,peakw,work,el());
}
