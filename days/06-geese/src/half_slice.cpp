// half_slice.cpp : a later check of the "perfect" (mirror-symmetric) snowflakes, written separately from the first programs. It counts P(n).
//
// A perfect snowflake is decided by half a slice. Half-ring k has the cells 0..k/2; cell 0 lies on mirror line A, for even k the last
// cell lies on mirror line B. Cells on a line count once, all others twice. The pattern is in one piece and without holes exactly if
// its outline inside the half slice is ONE path from line A to line B. So along both lines the colours go filled ... filled, empty ... empty.
// Beyond both lines a filled "virtual" cell is imagined. Then the outline strands crossing the rim always form a bracket word, and the
// pattern is finished as soon as the rim is empty and the two virtual strands are partners.
//
// usage: half_slice N [slack]    prints n and P(n) modulo 2^64 for n <= N   (N = 60: seconds; N = 72 was run with -DCOEF=uint32_t, modulo 2^32)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std; typedef uint64_t u64; typedef uint32_t u32;
#ifndef COEF
#define COEF uint64_t
#endif
typedef COEF T;
static int N,SL;
struct Tab{ vector<u64> key; vector<T> co; vector<u32> h; u64 mask=0; static u64 mix(u64 x){ x*=0x9E3779B97F4A7C15ULL; x^=x>>31; x*=0xBF58476D1CE4E5B9ULL; return x^(x>>32); }
  void clear(){ key.clear(); co.clear(); if(h.size()<1024) h.resize(1024); fill(h.begin(),h.end(),~0u); mask=h.size()-1; }
  T*get(u64 k){ u64 p=mix(k)&mask; while(h[p]!=~0u&&key[h[p]]!=k) p=(p+1)&mask; if(h[p]==~0u){ if(key.size()*3>h.size()*2){ h.assign(h.size()*2,~0u); mask=h.size()-1; for(size_t i=0;i<key.size();i++){ u64 q=mix(key[i])&mask; while(h[q]!=~0u) q=(q+1)&mask; h[q]=i; } return get(k); }
      h[p]=key.size(); key.push_back(k); co.resize(co.size()+N+1,0); } return &co[(size_t)h[p]*(N+1)]; } };
static inline u64 bounds(u64 v,int L){ u64 e=1|(v<<1)|(1ULL<<(L+1)); return (e^(e>>1))&((1ULL<<(L+1))-1); }
// partner of strand i in the bracket word
static int mate(u32 w,int i){ int d=0; if(w>>i&1){ for(int j=i;;j++){ d+=(w>>j&1)?1:-1; if(!d) return j; } } for(int j=i;;j--){ d+=(w>>j&1)?-1:1; if(!d) return j; } }
// early stopping: the least number of cells still needed (999 = impossible). The gaps of one empty piece get bridged further out, all but one;
// a gap of g cells takes at least g+1 cells and as many in the mirror image. Gaps on a mirror line always stay open. nw = position of the newest cell.
static int need(u64 v,u32 w,int L,int nw){ u64 d=bounds(v,L); int c=__builtin_popcountll(d); if(!c) return 0; int m=c/2,uf[20],pr[20]; int pos[40],z=0; for(int i=0;i<=L;i++) if(d>>i&1) pos[z++]=i;
  for(int r=0;r<m;r++) uf[r]=r; auto f=[&](int x){ while(uf[x]!=x)x=uf[x]; return x; };
  for(int r=0;r<m;r++){ int a=f(r),b=f(mate(w,2*r+1)/2); if(a!=b) uf[a]=b; int s=pos[2*r],e=pos[2*r+1]; int g=e-s; pr[r]=2*(g+1); if(nw>=0&&s==nw+1) pr[r]-=2; }   // gap = positions s..e-1
  bool A=d&1,B=d>>L&1; int mx[20]={0},sum=0; for(int r=0;r<m;r++){ bool ax=(A&&r==0)||(B&&r==m-1); if(ax){ int x=f(r); if(mx[x]==1000&&!(r==0)){ return 999; } mx[x]=1000; } }
  if(A&&B&&m==1) return 0; if(A&&B&&f(0)==f(m-1)) return 999;
  for(int r=0;r<m;r++){ bool ax=(A&&r==0)||(B&&r==m-1); if(ax) continue; sum+=pr[r]; int x=f(r); if(mx[x]<1000) mx[x]=max(mx[x],pr[r]); }
  for(int r=0;r<m;r++) if(mx[r]>0&&mx[r]<1000) sum-=mx[r]; sum-=2*SL; return max(sum,0); }
int main(int argc,char**argv){ N=atoi(argv[1]); SL=argc>2?atoi(argv[2]):0; vector<T> F(N+1,0); F[0]=1; Tab cur,nxt; cur.clear(); cur.get(1)[1]=1; size_t peak=0; // ring 1: its only cell is filled
  auto put=[&](u64 v,u32 w,int L,int nw,const T*src,int add){ int q=need(v,w,L,nw); if(q>N) return; if(w>>24){ fprintf(stderr,"word too long\n"); exit(1);} int hi=N-q; bool any=false; for(int n=0;n+add<=hi;n++) if(src[n]){ any=true; break; } if(!any) return; T*t=nxt.get(v|((u64)w<<40)); for(int n=0;n+add<=hi;n++) t[n+add]+=src[n]; };
  for(int k=1;k<=N&&cur.key.size();k++){ int K=k+1,h=k/2,h2=K/2,L=h+1;
    // corner cell of the new ring
    nxt.clear(); for(size_t x=0;x<cur.key.size();x++){ u64 v=cur.key[x]&((1ULL<<40)-1); u32 w=cur.key[x]>>40; const T*s=&cur.co[x*(N+1)]; vector<T> tmp(s,s+N+1); int o=v&1; put(v<<1,o?(w<<2)|1:w,L+1,0,tmp.data(),0); if(o) put((v<<1)|1,w,L+1,0,tmp.data(),1); }
    swap(cur,nxt); L++; peak=max(peak,cur.key.size());
    // cell j of the new ring takes the place of cell j-1 of the old one
    for(int j=1;j<=h2;j++){ nxt.clear(); int wt=(K%2==0&&j==h2)?1:2; for(size_t x=0;x<cur.key.size();x++){ u64 v=cur.key[x]&((1ULL<<40)-1); u32 w=cur.key[x]>>40; const T*s=&cur.co[x*(N+1)];
        int B=v>>j&1,A=v>>(j-1)&1,C=j+1<L?(v>>(j+1)&1):1; put(v,w,L,j,s,B?wt:0); int X=1-B; if(K%2==0&&j==h2&&X==1) continue; // line B: never filled again after empty
        u64 nv=v^(1ULL<<j); u64 d=bounds(v,L); int id=__builtin_popcountll(d&((1ULL<<j)-1)); bool l=A!=B,r=B!=C; u32 lo=w&((1u<<id)-1);
        if(!l&&!r) put(nv,lo|(1u<<id)|((w>>id)<<(id+2)),L,j,s,X?wt:0); else if(l!=r) put(nv,w,L,j,s,X?wt:0);
        else { int a=w>>id&1,b=w>>(id+1)&1; if(a&&!b) continue; u32 nw=w; if(a&&b) nw|=1u<<mate(w,id+1); else if(!a&&!b) nw&=~(1u<<mate(w,id)); put(nv,(nw&((1u<<id)-1))|((nw>>(id+2))<<id),L,j,s,X?wt:0); } }
      swap(cur,nxt); peak=max(peak,cur.key.size()); }
    // for odd K one old cell is left over on line B; empty rims are finished snowflakes
    nxt.clear(); bool drop=K%2==1; for(size_t x=0;x<cur.key.size();x++){ u64 v=cur.key[x]&((1ULL<<40)-1); u32 w=cur.key[x]>>40; const T*s=&cur.co[x*(N+1)]; int l=L;
      if(drop){ int o=v>>(L-1)&1,n=v>>(L-2)&1; if(!o&&n) continue; v&=(1ULL<<(L-1))-1; l=L-1; } 
      if(!v){ if(w==1) for(int n=0;n<=N;n++) F[n]+=s[n]; continue; } put(v,w,l,-1,s,0); }
    swap(cur,nxt); }
  for(int n=0;n<=N;n++) printf("%d %llu\n",n,(unsigned long long)F[n]); fprintf(stderr,"peak %zu states\n",peak); }
