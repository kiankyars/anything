// engine.cpp -- count self-avoiding walks / closed cycles on the "five bell" graph by cutting in the middle.
//
// The graph: 120 rows (permutations of 5 bells); two rows are joined when one change turns one into the other
// (7 changes = non-identity products of disjoint adjacent swaps).
//
// Every count we need has the form   cnt(A,B) = sum over S in A, T in B, S and T disjoint, of  wA(S)*wB(T)
// where A and B are weighted families of vertex sets (sets of rows visited by half walks).
// Identity used (peel off the vertices one at a time; "last common vertex"):
//    cnt(A,B; labels 0..k-1) = W(A)W(B) - sum_{b<k} cnt(A_b, B_b; labels 0..b-1)
// with A_b = {S in A : b in S}, remembered only on the labels below b (equal sets are merged, weights added).
//
// usage: engine MODE LENS JOB0 JOB1 [x]      MODE = path | loop | edge
//   path : A=B= walks from the identity with LENS steps  -> open paths with a+b steps
//   loop : A=B= walks identity->x with LENS steps, interiors -> closed loops through identity with a+b steps
//   edge : A = walks from identity avoiding g, B = walks from g avoiding the identity -> open paths with a+b+1 steps
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32;

// ---------- graph ----------
static vector<array<int,5>> P; static map<array<int,5>,int> idx; static int nb0[120][7]; static vector<array<int,5>> gens;
static int mulp(int a,int b){ array<int,5> c; for(int i=0;i<5;i++) c[i]=P[a][P[b][i]]; return idx[c]; } // a after b : (a*b)(i)=a(b(i))
static int invp(int a){ array<int,5> c; for(int i=0;i<5;i++) c[P[a][i]]=i; return idx[c]; }
static void build(){
  array<int,5> a={0,1,2,3,4}; do{ idx[a]=P.size(); P.push_back(a);}while(next_permutation(a.begin(),a.end()));
  for(int m=1;m<16;m++){ bool ok=true; for(int i=0;i<3;i++) if((m>>i&1)&&(m>>(i+1)&1)) ok=false; if(!ok) continue;
    array<int,5> g={0,1,2,3,4}; for(int i=0;i<4;i++) if(m>>i&1) swap(g[i],g[i+1]); gens.push_back(g);} 
  assert(gens.size()==7);
  for(int v=0;v<120;v++) for(int k=0;k<7;k++) nb0[v][k]=mulp(v,idx[gens[k]]);
}
// ---------- arena ----------
static char* AR; static size_t ARn, ARp=0, ARmax=0;
template<class T> static T* al(size_t n){ size_t b=(n*sizeof(T)+127)&~(size_t)63; if(ARp+b>ARn){fprintf(stderr,"arena full\n");exit(3);} T* r=(T*)(AR+ARp); ARp+=b; if(ARp>ARmax)ARmax=ARp; return r; }
struct List{ u64*lo; u64*hi; u32*w; size_t n; };
#define MAXF 6
static int nf; static bool need[MAXF][MAXF]; 
typedef array<array<u64,MAXF>,MAXF> Res;
static u64 st_nodes=0, st_leaf=0, st_elem=0, st_mergein=0, st_mergeout=0;
static int T_LEAF=2500, T_MERGE=16;

static inline u64 sumw(const List&L){ u64 s=0; for(size_t i=0;i<L.n;i++) s+=L.w[i]; return s; }

// merge equal masks with a small hash table (in place)
static u32* HT; static size_t HTn;
static void merge_small(List&L){
  size_t n=L.n; if(n<2) return; int lg=64-__builtin_clzll(n*2-1); size_t sz=(size_t)1<<lg; if(sz>HTn){ sz=HTn; lg=__builtin_ctzll(HTn); } const size_t lim=sz-sz/4; 
  memset(HT,0,sz*4); int sh=64-lg; size_t o=0; st_mergein+=n;
  if(!L.hi){ for(size_t i=0;i<n;i++){ u64 x=L.lo[i]; u32 w=L.w[i]; size_t h=(x*0x9E3779B97F4A7C15ull)>>sh; 
      for(;;){ u32 t=HT[h]; if(!t){ HT[h]=o+1; L.lo[o]=x; L.w[o]=w; if(++o>lim){fprintf(stderr,"HT small\n");exit(4);} break;} if(L.lo[t-1]==x){ L.w[t-1]+=w; break;} h=(h+1)&(sz-1);} } }
  else { for(size_t i=0;i<n;i++){ u64 x=L.lo[i],y=L.hi[i]; u32 w=L.w[i]; size_t h=((x^(y*0xC2B2AE3D27D4EB4Full)^(y>>29))*0x9E3779B97F4A7C15ull)>>sh; 
      for(;;){ u32 t=HT[h]; if(!t){ HT[h]=o+1; L.lo[o]=x; L.hi[o]=y; L.w[o]=w; if(++o>lim){fprintf(stderr,"HT small\n");exit(4);} break;} if(L.lo[t-1]==x&&L.hi[t-1]==y){ L.w[t-1]+=w; break;} h=(h+1)&(sz-1);} } }
  L.n=o; st_mergeout+=o;
}
static inline u64 lowmask(int b){ return b>=64?~0ull:((1ull<<b)-1); }
// sublist of the sets containing label b, remembered on labels < b.  Output freshly allocated.
static size_t count_bit(const List&L,int b){ size_t c=0; const u64*p=b>=64?L.hi:L.lo; __m512i t=_mm512_set1_epi64(1ull<<(b&63)); size_t i=0; for(;i+8<=L.n;i+=8) c+=__builtin_popcount(_mm512_test_epi64_mask(_mm512_loadu_si512(p+i),t)); for(;i<L.n;i++) c+=(p[i]>>(b&63))&1; return c; }
static List filter(const List&L,int b){
  List R; size_t cap=(L.n>2048?count_bit(L,b):L.n)+16; R.lo=al<u64>(cap); R.hi=(b>64)?al<u64>(cap):nullptr; R.w=al<u32>(cap); size_t o=0;
  const u64*tp=b>=64?L.hi:L.lo; __m512i t=_mm512_set1_epi64(1ull<<(b&63));
  __m512i ml=_mm512_set1_epi64(b>=64?~0ull:lowmask(b)), mh=_mm512_set1_epi64(b>64?lowmask(b-64):0);
  for(size_t i=0;i<L.n;i+=8){ __mmask8 f=(L.n-i>=8)?0xff:((1u<<(L.n-i))-1);
    __m512i a=_mm512_maskz_loadu_epi64(f,tp+i); __mmask8 k=_mm512_mask_test_epi64_mask(f,a,t);
    __m512i l=_mm512_and_si512(_mm512_maskz_loadu_epi64(f,L.lo+i),ml);
    _mm512_storeu_si512(R.lo+o,_mm512_maskz_compress_epi64(k,l));
    if(R.hi){ __m512i h=_mm512_and_si512(_mm512_maskz_loadu_epi64(f,L.hi+i),mh); _mm512_storeu_si512(R.hi+o,_mm512_maskz_compress_epi64(k,h)); }
    _mm256_storeu_si256((__m256i*)(R.w+o),_mm256_maskz_compress_epi32(k,_mm256_maskz_loadu_epi32(f,L.w+i)));
    o+=__builtin_popcount(k); }
  R.n=o; return R;
}
// ---------- leaves: direct test of all pairs ----------
static inline u64 row1(u64 a,const u64*lo,const u32*w,size_t s,size_t n){ // sum of w[j], j>=s, lo[j]&a==0
  __m512i A=_mm512_set1_epi64(a), acc=_mm512_setzero_si512(); size_t j=s;
  for(;j+8<=n;j+=8){ __mmask8 k=_mm512_testn_epi64_mask(A,_mm512_loadu_si512(lo+j)); acc=_mm512_mask_add_epi64(acc,k,acc,_mm512_cvtepu32_epi64(_mm256_loadu_si256((const __m256i*)(w+j)))); }
  if(j<n){ __mmask8 f=(1u<<(n-j))-1; __mmask8 k=_mm512_mask_testn_epi64_mask(f,A,_mm512_maskz_loadu_epi64(f,lo+j)); acc=_mm512_mask_add_epi64(acc,k,acc,_mm512_cvtepu32_epi64(_mm256_maskz_loadu_epi32(f,w+j))); }
  return _mm512_reduce_add_epi64(acc);
}
static inline u64 row2(u64 a,u64 b,const u64*lo,const u64*hi,const u32*w,size_t s,size_t n){
  __m512i A=_mm512_set1_epi64(a),B=_mm512_set1_epi64(b), acc=_mm512_setzero_si512();
  for(size_t j=s;j<n;j+=8){ __mmask8 f=(n-j>=8)?0xff:((1u<<(n-j))-1); 
    __m512i t=_mm512_and_si512(A,_mm512_maskz_loadu_epi64(f,lo+j)); t=_mm512_or_si512(t,_mm512_and_si512(B,_mm512_maskz_loadu_epi64(f,hi+j)));
    __mmask8 k=_mm512_mask_testn_epi64_mask(f,t,t); acc=_mm512_mask_add_epi64(acc,k,acc,_mm512_cvtepu32_epi64(_mm256_maskz_loadu_epi32(f,w+j))); }
  return _mm512_reduce_add_epi64(acc);
}
static u64 pairs(const List&A,const List&B,bool same){
  u64 r=0;
  if(same){ for(size_t i=0;i<A.n;i++){ u64 s=A.hi?row2(A.lo[i],A.hi[i],A.lo,A.hi,A.w,i+1,A.n):row1(A.lo[i],A.lo,A.w,i+1,A.n); r+=2*s*A.w[i]; if(!A.lo[i]&&(!A.hi||!A.hi[i])) r+=(u64)A.w[i]*A.w[i]; } }
  else { const List&S=A.n<=B.n?A:B; const List&G=A.n<=B.n?B:A; for(size_t i=0;i<S.n;i++){ u64 s=S.hi?row2(S.lo[i],S.hi[i],G.lo,G.hi,G.w,0,G.n):row1(S.lo[i],G.lo,G.w,0,G.n); r+=s*S.w[i]; } }
  return r;
}
// big merge: partition by hash then merge each part
static void merge_big(List&L){
  if(L.n<= (1u<<20)){ merge_small(L); return; }
  // order-of-magnitude partition into 2^p parts, out of place
  int p=0; while((L.n>>p)>(1u<<17)) p++; if(p>12)p=12; size_t np=(size_t)1<<p; vector<size_t> c(np+1,0);
  auto H=[&](size_t i)->u64{ u64 x=L.lo[i]; if(L.hi){u64 y=L.hi[i]; x^=(y*0xC2B2AE3D27D4EB4Full)^(y>>29);} return (x*0xD6E8FEB86659FD93ull)>>(64-p); };
  for(size_t i=0;i<L.n;i++) c[H(i)+1]++; for(size_t i=0;i<np;i++) c[i+1]+=c[i];
  size_t sv=ARp; List T; T.n=L.n; T.lo=al<u64>(L.n+16); T.hi=L.hi?al<u64>(L.n+16):nullptr; T.w=al<u32>(L.n+16);
  vector<size_t> q(c.begin(),c.end()-1); for(size_t i=0;i<L.n;i++){ size_t o=q[H(i)]++; T.lo[o]=L.lo[i]; if(L.hi) T.hi[o]=L.hi[i]; T.w[o]=L.w[i]; }
  size_t o=0; for(size_t s=0;s<np;s++){ List S; S.lo=T.lo+c[s]; S.hi=T.hi?T.hi+c[s]:nullptr; S.w=T.w+c[s]; S.n=c[s+1]-c[s]; merge_small(S);
    memcpy(L.lo+o,S.lo,S.n*8); if(L.hi) memcpy(L.hi+o,S.hi,S.n*8); memcpy(L.w+o,S.w,S.n*4); o+=S.n; }
  L.n=o; ARp=sv;
}
// ---------- leaves, second kernel: bit-sliced.  row[b] = 512-bit vector telling which sets of a block contain label b ----------
static int T_BS=100;
static inline void transpose64(const u64*x,u64*out,int stride){ // out[b*stride] = bits x[0..63]>>b&1
  static const __m512i P1=_mm512_set_epi8( // qword j <- byte j of the 8 qwords, byte order reversed (for gf2p8affine transposition)
    7,15,23,31,39,47,55,63, 6,14,22,30,38,46,54,62, 5,13,21,29,37,45,53,61, 4,12,20,28,36,44,52,60, 3,11,19,27,35,43,51,59, 2,10,18,26,34,42,50,58, 1,9,17,25,33,41,49,57, 0,8,16,24,32,40,48,56);
  static const __m512i P2=_mm512_set_epi8(63,55,47,39,31,23,15,7, 62,54,46,38,30,22,14,6, 61,53,45,37,29,21,13,5, 60,52,44,36,28,20,12,4, 59,51,43,35,27,19,11,3, 58,50,42,34,26,18,10,2, 57,49,41,33,25,17,9,1, 56,48,40,32,24,16,8,0);
  const __m512i I=_mm512_set1_epi64(0x8040201008040201ull); __m512i C[8];
  for(int r=0;r<8;r++) C[r]=_mm512_gf2p8affine_epi64_epi8(I,_mm512_permutexvar_epi8(P1,_mm512_loadu_si512(x+8*r)),0);
  // 8x8 qword transpose
  __m512i t[8],u[8]; for(int i=0;i<4;i++){ t[2*i]=_mm512_unpacklo_epi64(C[2*i],C[2*i+1]); t[2*i+1]=_mm512_unpackhi_epi64(C[2*i],C[2*i+1]); }
  for(int i=0;i<2;i++) for(int j=0;j<2;j++){ u[4*i+j]=_mm512_shuffle_i64x2(t[4*i+j],t[4*i+2+j],0x88); u[4*i+2+j]=_mm512_shuffle_i64x2(t[4*i+j],t[4*i+2+j],0xdd); }
  __m512i D[8]; for(int j=0;j<4;j++){ D[j]=_mm512_shuffle_i64x2(u[j],u[4+j],0x88); D[4+j]=_mm512_shuffle_i64x2(u[j],u[4+j],0xdd); }
  alignas(64) u64 e[8]; for(int j=0;j<8;j++){ _mm512_store_si512(e,_mm512_permutexvar_epi8(P2,D[j])); for(int s=0;s<8;s++) out[(8*j+s)*stride]=e[s]; }
}
struct Sliced{ __m512i*row; __m512i*pl; int nb; int*np; int*po; }; // row[c*128+b]; planes of block c: pl[po[c]..po[c]+np[c])
static void byweight(List&L){ // heavy sets first, so that most blocks need only one or two weight planes (order inside a list is irrelevant)
  if(L.n<=512) return; u32 c[34]={0}; for(size_t i=0;i<L.n;i++) c[__builtin_clz(L.w[i])+1]++; if(c[32]==L.n) return; for(int q=0;q<33;q++) c[q+1]+=c[q];
  size_t sv=ARp; u64*lo=al<u64>(L.n),*hi=L.hi?al<u64>(L.n):nullptr; u32*w=al<u32>(L.n);
  for(size_t i=0;i<L.n;i++){ u32 o=c[__builtin_clz(L.w[i])]++; lo[o]=L.lo[i]; w[o]=L.w[i]; if(hi) hi[o]=L.hi[i]; }
  memcpy(L.lo,lo,L.n*8); memcpy(L.w,w,L.n*4); if(hi) memcpy(L.hi,hi,L.n*8); ARp=sv;
}
static Sliced mkslice(const List&L){
  Sliced S; S.nb=(L.n+511)/512; S.np=al<int>(S.nb); S.po=al<int>(S.nb+1); int o=0; 
  for(int c=0;c<S.nb;c++){ u32 mw=0; size_t e=min(L.n,(size_t)(c+1)*512); for(size_t i=(size_t)c*512;i<e;i++) mw|=L.w[i]; S.np[c]=32-__builtin_clz(mw); S.po[c]=o; o+=S.np[c]; }
  S.row=al<__m512i>((size_t)S.nb*128); S.pl=al<__m512i>(o); memset(S.pl,0,sizeof(__m512i)*o); u64 buf[64];
  for(int c=0;c<S.nb;c++) for(int g=0;g<8;g++){ size_t o=(size_t)c*512+g*64; const u64*p=L.lo+o; bool part=o+64>L.n; if(part){ memset(buf,0,512); if(o<L.n) memcpy(buf,L.lo+o,(L.n-o)*8); p=buf; } transpose64(p,(u64*)(S.row+c*128)+g,8);
      if(L.hi){ p=L.hi+o; if(part){ memset(buf,0,512); if(o<L.n) memcpy(buf,L.hi+o,(L.n-o)*8); p=buf; } transpose64(p,(u64*)(S.row+c*128+64)+g,8); } }
  for(size_t i=0;i<L.n;i++){ u32 w=L.w[i]; int c=i>>9; __m512i*pl=S.pl+S.po[c]; while(w){ int p=__builtin_ctz(w); w&=w-1; ((u64*)(pl+p))[(i&511)>>6]|=1ull<<(i&63); } }
  return S;
}
static inline u64 slicedrange(const List&A,size_t s,size_t e,const __m512i*row,const __m512i*pl,int np){ // sum over a in [s,e) of w_a * weight of block members disjoint from a
  __m512i acc=_mm512_setzero_si512();
  for(size_t i=s;i<e;i++){ __m512i U=_mm512_setzero_si512(); u64 x=A.lo[i]; while(x){ U=_mm512_or_si512(U,row[__builtin_ctzll(x)]); x&=x-1; } if(A.hi){ x=A.hi[i]; while(x){ U=_mm512_or_si512(U,row[64+__builtin_ctzll(x)]); x&=x-1; } }
    __m512i t=_mm512_popcnt_epi64(_mm512_andnot_si512(U,pl[np-1])); for(int p=np-2;p>=0;p--) t=_mm512_add_epi64(_mm512_add_epi64(t,t),_mm512_popcnt_epi64(_mm512_andnot_si512(U,pl[p])));
    acc=_mm512_add_epi64(acc,_mm512_mullo_epi64(t,_mm512_set1_epi64(A.w[i]))); }
  return _mm512_reduce_add_epi64(acc);
}
static void leaf(List*L,u64 sign,Res&R){
  Sliced S[MAXF]; bool have[MAXF]={0}; for(int i=0;i<nf;i++) byweight(L[i]);
  for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]&&L[i].n&&L[j].n){
    if((i==j&&L[i].n<=(size_t)T_BS)||(i!=j&&min(L[i].n,L[j].n)*max(L[i].n,L[j].n)<=(size_t)T_BS*T_BS/2)){ R[i][j]+=sign*pairs(L[i],L[j],i==j); continue; }
    int q=L[j].n>=L[i].n?j:i, a=i+j-q; if(!have[q]){ S[q]=mkslice(L[q]); have[q]=true; } u64 r=0;
    if(i==j){ for(int c=0;c<S[q].nb;c++){ size_t m=min(L[i].n,(size_t)(c+1)*512); r+=slicedrange(L[i],(size_t)c*512,m,S[q].row+c*128,S[q].pl+S[q].po[c],S[q].np[c]); if(m<L[i].n) r+=2*slicedrange(L[i],m,L[i].n,S[q].row+c*128,S[q].pl+S[q].po[c],S[q].np[c]); } }
    else for(int c=0;c<S[q].nb;c++) r+=slicedrange(L[a],0,L[a].n,S[q].row+c*128,S[q].pl+S[q].po[c],S[q].np[c]);
    R[i][j]+=sign*r; }
}
// ---------- recursion ----------
static int T_BIG=1500000;
static void rec(List*L,int k,u64 sign,Res&R);
static inline bool relevant(const List*L){ for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]&&L[i].n&&L[j].n) return true; return false; }
// how many sets contain each label (positional popcount)
static void poscount(const u64*p,size_t n,u32*c){ // c[64]
  __m512i acc32[4]; for(auto&x:acc32) x=_mm512_setzero_si512(); size_t i=0;
  while(i<n){ size_t e=min(n,i+255); __m512i a=_mm512_setzero_si512(); for(;i<e;i++) a=_mm512_sub_epi8(a,_mm512_movm_epi8(p[i]));
    acc32[0]=_mm512_add_epi32(acc32[0],_mm512_cvtepu8_epi32(_mm512_extracti32x4_epi32(a,0))); acc32[1]=_mm512_add_epi32(acc32[1],_mm512_cvtepu8_epi32(_mm512_extracti32x4_epi32(a,1)));
    acc32[2]=_mm512_add_epi32(acc32[2],_mm512_cvtepu8_epi32(_mm512_extracti32x4_epi32(a,2))); acc32[3]=_mm512_add_epi32(acc32[3],_mm512_cvtepu8_epi32(_mm512_extracti32x4_epi32(a,3))); }
  for(int q=0;q<4;q++) _mm512_storeu_si512(c+16*q,acc32[q]);
}
struct Bk{ u64*lo,*hi; u32*w; u32 off[121],cnt[120]; };
static inline void put(Bk&B,const List&S){ // drop every set into the bucket of its highest label, with that label removed
  if(S.hi) for(size_t i=0;i<S.n;i++){ u64 h=S.hi[i],x=S.lo[i]; if(h){ int b=63-__builtin_clzll(h); u32 o=B.off[64+b]+B.cnt[64+b]++; B.lo[o]=x; B.hi[o]=h^(1ull<<b); B.w[o]=S.w[i]; }
      else if(x){ int b=63-__builtin_clzll(x); u32 o=B.off[b]+B.cnt[b]++; B.lo[o]=x^(1ull<<b); B.w[o]=S.w[i]; } }
  else for(size_t i=0;i<S.n;i++){ u64 x=S.lo[i]; if(x){ int b=63-__builtin_clzll(x); u32 o=B.off[b]+B.cnt[b]++; B.lo[o]=x^(1ull<<b); B.w[o]=S.w[i]; } }
}
// - sum_b cnt(A_b,B_b) for lists of moderate size; does not modify L
static void peel_small(const List*L,int k,u64 sign,Res&R){
  Bk*B=al<Bk>(nf); 
  for(int i=0;i<nf;i++){ u32 c[128]; poscount(L[i].lo,L[i].n,c); if(L[i].hi) poscount(L[i].hi,L[i].n,c+64); else memset(c+64,0,256);
    u32 o=0; for(int b=0;b<k;b++){ B[i].off[b]=o; B[i].cnt[b]=0; o+=c[b]+1; } B[i].lo=al<u64>(o); B[i].w=al<u32>(o); B[i].hi=L[i].hi?al<u64>(o):nullptr; put(B[i],L[i]); }
  for(int b=k-1;b>=0;b--){ List S[MAXF]; for(int i=0;i<nf;i++){ u32 o=B[i].off[b]; S[i].lo=B[i].lo+o; S[i].w=B[i].w+o; S[i].hi=(b>64&&B[i].hi)?B[i].hi+o:nullptr; S[i].n=B[i].cnt[b]; if(S[i].n>(size_t)T_MERGE) merge_small(S[i]); }
    size_t sv=ARp; rec(S,b,-sign,R); ARp=sv; for(int i=0;i<nf;i++) put(B[i],S[i]); }
}
static void strip(List&L,int b){ // forget labels >= b
  if(b<=64){ L.hi=nullptr; u64 m=lowmask(b); for(size_t i=0;i<L.n;i++) L.lo[i]&=m; } else { u64 m=lowmask(b-64); for(size_t i=0;i<L.n;i++) L.hi[i]&=m; }
}
// same for huge lists; L is destroyed
static void peel_big(List*L,int k,u64 sign,Res&R){
  int since=0;
  for(int b=k-1;b>=0;b--){
    size_t tot=0; for(int i=0;i<nf;i++) tot+=L[i].n;
    if(since>=6||(tot<=(size_t)T_BIG&&since)){ for(int i=0;i<nf;i++){ strip(L[i],b+1); merge_big(L[i]); } since=0; tot=0; for(int i=0;i<nf;i++) tot+=L[i].n; }
    if(tot<=(size_t)T_BIG&&since==0){ size_t sv=ARp; peel_small(L,b+1,sign,R); ARp=sv; return; }
    size_t sv=ARp; List S[MAXF]; for(int i=0;i<nf;i++){ S[i]=filter(L[i],b); merge_big(S[i]); } rec(S,b,-sign,R); ARp=sv; since++; }
}
static void rec(List*L,int k,u64 sign,Res&R){
  st_nodes++; if(!relevant(L)) return; size_t tot=0; for(int i=0;i<nf;i++) tot+=L[i].n;
  if(tot<=(size_t)T_LEAF){ st_leaf++; size_t sv=ARp; leaf(L,sign,R); ARp=sv; return; }
  u64 W[MAXF]; for(int i=0;i<nf;i++) W[i]=sumw(L[i]);
  for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) R[i][j]+=sign*W[i]*W[j];
  st_elem+=tot; size_t sv=ARp; if(tot<=(size_t)T_BIG) peel_small(L,k,sign,R); else peel_big(L,k,sign,R); ARp=sv;
}
// top level on a full list with an involution tau of the labels: orbits {b+1,b} (sz 2) or {b} (sz 1), listed from the top label down.
// The sets containing b+1 but judged on labels < b give the same count as those containing b, hence the factor 2.
struct Job{int b,sz;};
static void rec_sym(List*L,const vector<Job>&jobs,Res&R){
  if(!relevant(L)) return; u64 W[MAXF]; for(int i=0;i<nf;i++) W[i]=sumw(L[i]);
  for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) R[i][j]+=W[i]*W[j];
  int since=0; size_t sv0=ARp;
  for(auto&J:jobs){ int b=J.b; List S[MAXF],D[MAXF];
    if(J.sz==1){ for(int i=0;i<nf;i++){ S[i]=filter(L[i],b); merge_big(S[i]); } rec(S,b,-1ull,R); ARp=sv0; }
    else { for(int i=0;i<nf;i++) S[i]=filter(L[i],b+1); for(int i=0;i<nf;i++){ D[i]=filter(S[i],b); merge_big(D[i]); strip(S[i],b); merge_big(S[i]); } rec(S,b,-2ull,R); rec(D,b,1,R); ARp=sv0; }
    if(++since>=4){ for(int i=0;i<nf;i++){ strip(L[i],b); merge_big(L[i]); } since=0; } }
}
// ---------- generation of half walks ----------
static int K; static int nbr[120][7]; static int dist_[120][120]; static u128 NB[120];
struct St{u128 m; int e; u32 w;};
struct Fam{ int start,end,len; u128 forbid; int base; vector<St>*st; };
static vector<Fam> F; static double tgen=0; static double cpu(){ return clock()/(double)CLOCKS_PER_SEC; }
static vector<St> states(int start,u128 forbid,int L){ // all walks of L steps from start avoiding forbid, merged by (set,end); start is in the set
  vector<St> cur={{(u128)1<<start,start,1}};
  for(int k=1;k<=L;k++){ vector<St> nx; nx.reserve(cur.size()*6+8); for(auto&s:cur) for(int j=0;j<7;j++){int t=nbr[s.e][j]; if((s.m|forbid)>>t&1) continue; nx.push_back({s.m|((u128)1<<t),t,s.w});}
    sort(nx.begin(),nx.end(),[](const St&a,const St&b){return a.m!=b.m? a.m<b.m : a.e<b.e;});
    size_t o=0; for(size_t i=0;i<nx.size();i++){ if(o&&nx[o-1].m==nx[i].m&&nx[o-1].e==nx[i].e) nx[o-1].w+=nx[i].w; else nx[o++]=nx[i]; } nx.resize(o); nx.shrink_to_fit(); cur.swap(nx); }
  return cur;
}
struct Gen{ // collects projected sets with periodic merging
  u64*lo,*hi; u32*w; size_t n,cap; u128 proj; int k; u128 req; int rv[2],nr; int end; u128 forbid; size_t nextmerge;
  void compact();
  inline void out(u128 m,u32 c){ m&=proj; lo[n]=(u64)m; if(hi) hi[n]=(u64)(m>>64); w[n]=c; if(++n==cap) compact(); }
  void go(u128 m,int e,int rem,u32 c){
    for(int i=0;i<nr;i++) if(!(m>>rv[i]&1)&&dist_[e][rv[i]]>rem) return;
    if(end<0){
      if(rem==0){ if((m&req)==req) out(m,c); return; }
      if(rem==1){ u128 fr=NB[e]&~(m|forbid); u128 miss=req&~m; if(miss){ if(miss&(miss-1)) return; if(!(fr&miss)) return; out(m|miss,c); return; }
        u128 in=fr&proj; int o=__builtin_popcountll((u64)(fr&~proj))+__builtin_popcountll((u64)((fr&~proj)>>64)); if(o) out(m,c*o); 
        while(in){ u128 l=in&-in; out(m|l,c); in^=l; } return; }
    } else { // must arrive at 'end' at the last step; the set recorded excludes end
      if(dist_[e][end]>rem) return;
      if(rem==1){ if((m&req)==req) out(m,c); return; }
    }
    for(int j=0;j<7;j++){ int t=nbr[e][j]; if((m|forbid)>>t&1) continue; go(m|((u128)1<<t),t,rem-1,c); }
  }
};
void Gen::compact(){ List L{lo,hi,w,n}; merge_big(L); if(L.n>cap*3/4){ fprintf(stderr,"generation buffer too small (%zu of %zu)\n",L.n,cap); exit(5);} n=L.n; }
static size_t GENCAP=(size_t)40<<20;
static List gen(const Fam&f,int k,u128 req){ double t0=cpu();
  Gen g; g.k=k; g.proj=(((u128)1)<<k)-1; g.req=req; g.nr=0; for(int v=0;v<120;v++) if(req>>v&1) g.rv[g.nr++]=v; g.end=f.end; g.forbid=f.forbid; g.n=0;
  // generous temporary buffer at the far part of the arena, then shrink
  g.cap=GENCAP; size_t sv=ARp; g.lo=al<u64>(g.cap+16); g.hi=k>64?al<u64>(g.cap+16):nullptr; g.w=al<u32>(g.cap+16);
  int rem=f.len-f.base; for(const St&s:*f.st) g.go(s.m,s.e,rem,s.w);
  List L{g.lo,g.hi,g.w,g.n}; merge_big(L);
  // shrink to fit
  ARp=sv; List R; R.n=L.n; R.lo=al<u64>(L.n+16); memmove(R.lo,L.lo,L.n*8); 
  if(L.hi){ R.hi=al<u64>(L.n+16); memmove(R.hi,L.hi,L.n*8);} else R.hi=nullptr; R.w=al<u32>(L.n+16); memmove(R.w,L.w,L.n*4); tgen+=cpu()-t0;
  return R;
}
static vector<St> base0; static int base0L=-1; static map<int,vector<St>> shortst; // walks from the identity in the original labels
static void solve_loop(int x,const vector<int>&lens,Res&R){
  int e=0,w0=idx[{4,3,2,1,0}],xi=invp(x); vector<int> tau(120); iota(tau.begin(),tau.end(),0); int sx=mulp(mulp(w0,x),w0);
  if(xi==x) for(int v=0;v<120;v++) tau[v]=mulp(x,v); else if(sx==x) for(int v=0;v<120;v++) tau[v]=mulp(mulp(w0,v),w0); else if(sx==xi) for(int v=0;v<120;v++) tau[v]=mulp(mulp(w0,mulp(xi,v)),w0);
  int mx=*max_element(lens.begin(),lens.end()); vector<double> pop(120,0); u128 bx=(u128)1<<x;
  { int LL=min(8,mx-1); memcpy(nbr,nb0,sizeof nbr); if(!shortst.count(LL)) shortst[LL]=states(e,0,LL); for(auto&t:shortst[LL]){ if(t.m&bx) continue; bool adj=false; for(int k=0;k<7;k++) if(nb0[t.e][k]==x) adj=true; if(!adj) continue; u64 q=(u64)t.m; while(q){ pop[__builtin_ctzll(q)]+=t.w; q&=q-1; } q=(u64)(t.m>>64); while(q){ pop[64+__builtin_ctzll(q)]+=t.w; q&=q-1; } } }
  vector<int> lab(120,-1); lab[e]=119; lab[x]=118; K=118; vector<char> seen(120,0); seen[e]=seen[x]=1; vector<pair<double,int>> orb; for(int v=0;v<120;v++) if(!seen[v]){ seen[v]=1; seen[tau[v]]=1; orb.push_back({-(pop[v]+pop[tau[v]])/2,v}); }
  sort(orb.begin(),orb.end()); int c=0; vector<Job> jobs; for(auto&o:orb){ int v=o.second; if(tau[v]==v){ lab[v]=c; jobs.push_back({c,1}); c++; } else { lab[v]=c; lab[tau[v]]=c+1; jobs.push_back({c,2}); c+=2; } } assert(c==K); reverse(jobs.begin(),jobs.end());
  for(int v=0;v<120;v++){ NB[lab[v]]=0; for(int k=0;k<7;k++){ nbr[lab[v]][k]=lab[nb0[v][k]]; NB[lab[v]]|=(u128)1<<lab[nb0[v][k]]; } }
  for(int s=0;s<120;s++){ for(int v=0;v<120;v++) dist_[s][v]=99; deque<int> q={s}; dist_[s][s]=0; while(q.size()){int v=q.front();q.pop_front(); for(int k=0;k<7;k++){int t=nbr[v][k]; if(dist_[s][t]>dist_[s][v]+1){dist_[s][t]=dist_[s][v]+1;q.push_back(t);}}} }
  static u128 T[15][256]; for(int y=0;y<15;y++) for(int z=0;z<256;z++){ T[y][z]=0; for(int q=0;q<8;q++) if(z>>q&1) T[y][z]|=(u128)1<<lab[y*8+q]; }
  F.clear(); static map<int,vector<St>> bs; bs.clear(); nf=lens.size(); memset(need,0,sizeof need); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) need[i][j]=true;
  int back=getenv("BACK")?atoi(getenv("BACK")):3; size_t sv=ARp; List L[MAXF];
  for(int i=0;i<nf;i++){ Fam f; f.len=lens[i]; f.start=119; f.end=118; f.forbid=(u128)1<<118; f.base=max(0,min(9,lens[i]-1-back)); memcpy(nbr,nb0,sizeof nbr); if(!shortst.count(f.base)) shortst[f.base]=states(e,0,f.base);
    for(int v=0;v<120;v++) for(int k=0;k<7;k++) nbr[lab[v]][k]=lab[nb0[v][k]];
    vector<St> st; st.reserve(shortst[f.base].size()); int rem=f.len-f.base; for(auto&t:shortst[f.base]){ if((t.m&bx)||dist_[lab[t.e]][118]>rem) continue; u128 m=0; u64 a=(u64)t.m,b=(u64)(t.m>>64); for(int y=0;y<8;y++){ m|=T[y][a&255]; a>>=8; } for(int y=8;y<15;y++){ m|=T[y][b&255]; b>>=8; } st.push_back({m,lab[t.e],t.w}); }
    f.st=&st; L[i]=gen(f,K,0); }
  if(getenv("INFO")) fprintf(stderr,"x=%d n=%zu cpu %.2f gen %.2f\n",x,L[nf-1].n,cpu(),tgen);
  rec_sym(L,jobs,R); ARp=sv;
}
int main(int argc,char**argv){
  build(); string mode=argv[1]; vector<int> lens; { stringstream ss(argv[2]); string t; while(getline(ss,t,',')) lens.push_back(atoi(t.c_str())); }
  int j0=atoi(argv[3]), j1=atoi(argv[4]); int x=argc>5?atoi(argv[5]):-1;
  if(getenv("LEAF")) T_LEAF=atoi(getenv("LEAF")); if(getenv("BS")) T_BS=atoi(getenv("BS")); if(getenv("BIG")) T_BIG=atoi(getenv("BIG")); if(getenv("MERGE")) T_MERGE=atoi(getenv("MERGE")); if(getenv("GENCAP")) GENCAP=(size_t)atoi(getenv("GENCAP"))<<20;
  size_t mb=getenv("ARENA")?atoi(getenv("ARENA")):2000; ARn=mb<<20; AR=(char*)aligned_alloc(1<<21,ARn); HTn=1u<<22; HT=(u32*)aligned_alloc(64,HTn*4);
  if(mode=="loops"){ // engine loops LENS i0 i1 : end point classes i0..i1-1 (of 44), one line each: X x classsize ...
    int w0=idx[{4,3,2,1,0}]; vector<char> seen(120,0); vector<pair<int,int>> cls; for(int x=1;x<120;x++) if(!seen[x]){ set<int> o={x}; for(int r=0;r<3;r++){ set<int> n=o; for(int y:o){ n.insert(invp(y)); n.insert(mulp(mulp(w0,y),w0)); } o=n; } for(int y:o) seen[y]=1; cls.push_back({x,(int)o.size()}); }
    for(int c=j0;c<j1&&c<(int)cls.size();c++){ Res Q; for(auto&r:Q) r.fill(0); solve_loop(cls[c].first,lens,Q); printf("X %d %d TOTAL 0 0",cls[c].first,cls[c].second); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) printf(" %d+%d=%llu",lens[i],lens[j],(unsigned long long)Q[i][j]); printf("\n"); fflush(stdout); }
    if(getenv("INFO")) fprintf(stderr,"cpu %.2f gen %.2f arena %.0fMB\n",cpu(),tgen,ARmax/1048576.0); return 0; }
  int e=0; // identity
  int w0=idx[{4,3,2,1,0}];
  // involution tau that preserves the problem
  vector<int> tau(120); iota(tau.begin(),tau.end(),0); vector<int> special;
  if(mode=="path"){ for(int v=0;v<120;v++) tau[v]=mulp(mulp(w0,v),w0); special={e}; }
  else if(mode=="loop"){ special={e,x}; int xi=invp(x); bool ok=false;
    if(xi==x){ for(int v=0;v<120;v++) tau[v]=mulp(x,v); ok=true; }              // swaps e and x
    if(!ok){ int sx=mulp(mulp(w0,x),w0); if(sx==x){ for(int v=0;v<120;v++) tau[v]=mulp(mulp(w0,v),w0); ok=true; } // fixes e and x
      else if(sx==xi){ for(int v=0;v<120;v++) tau[v]=mulp(mulp(w0,mulp(xi,v)),w0); ok=true; } } }   // v -> w0 x^-1 v w0 swaps e and x
  else if(mode=="edge"){ special={e,x}; for(int v=0;v<120;v++) tau[v]=mulp(x,v); }
  for(int v=0;v<120;v++){ assert(tau[tau[v]]==v); for(int k=0;k<7;k++){ bool ok=false; for(int q=0;q<7;q++) if(nb0[tau[v]][q]==tau[nb0[v][k]]) ok=true; assert(ok);} }
  // popularity from short walks (Monte-Carlo free: exact on 7-step walks weighted by distance), computed with the original labels
  vector<double> pop(120,0);
  { memcpy(nbr,nb0,sizeof nbr); int L=min(7,*max_element(lens.begin(),lens.end())); u128 fb=0; if(mode!="path") fb|=(u128)1<<x; 
    vector<int> d(120,-1);
    if(mode=="path"){ auto s=states(e,0,L); for(auto&t:s) for(int v=0;v<120;v++) if(t.m>>v&1) pop[v]+=t.w; }
    else if(mode=="edge"){ auto s=states(e,fb,L); for(auto&t:s) for(int v=0;v<120;v++) if(t.m>>v&1){ pop[v]+=t.w; pop[tau[v]]+=t.w; } }
    else { // loop: walks e->x of given length, sampled with the largest length <= 9 reaching x
      int LL=min(9,*max_element(lens.begin(),lens.end())); auto s=states(e,fb,LL-1); for(auto&t:s){ bool adj=false; for(int k=0;k<7;k++) if(nb0[t.e][k]==x) adj=true; if(!adj) continue; for(int v=0;v<120;v++) if(t.m>>v&1) pop[v]+=t.w; }
      vector<double> q(120); for(int v=0;v<120;v++) q[v]=pop[v]+pop[tau[v]]; pop=q; }
  }
  // labels: 0 = most popular; orbits of tau contiguous; special vertices on top
  vector<int> lab(120,-1); int top=119; for(int s:special) lab[s]=top--; K=top+1;
  vector<int> ord; vector<char> seen(120,0); for(int s:special) seen[s]=1; vector<pair<double,int>> orb; for(int v=0;v<120;v++) if(!seen[v]){ seen[v]=1; seen[tau[v]]=1; orb.push_back({-(pop[v]+pop[tau[v]])/2,v}); }
  sort(orb.begin(),orb.end()); int c=0; vector<Job> jobs; for(auto&o:orb){ int v=o.second; if(tau[v]==v){ lab[v]=c; jobs.push_back({c,1}); c++; } else { lab[v]=c; lab[tau[v]]=c+1; jobs.push_back({c,2}); c+=2; } } assert(c==K);
  reverse(jobs.begin(),jobs.end()); // least popular first
  for(int v=0;v<120;v++){ NB[lab[v]]=0; for(int k=0;k<7;k++){ nbr[lab[v]][k]=lab[nb0[v][k]]; NB[lab[v]]|=(u128)1<<lab[nb0[v][k]]; } }
  for(int s=0;s<120;s++){ for(int v=0;v<120;v++) dist_[s][v]=99; deque<int> q={s}; dist_[s][s]=0; while(q.size()){int v=q.front();q.pop_front(); for(int k=0;k<7;k++){int t=nbr[v][k]; if(dist_[s][t]>dist_[s][v]+1){dist_[s][t]=dist_[s][v]+1;q.push_back(t);}}} }
  int le=lab[e], lx=x>=0?lab[x]:-1;
  map<pair<int,int>,vector<St>> cache; auto getst=[&](int s,u128 fb,int L,int key)->vector<St>*{ auto kk=make_pair(key,L); if(!cache.count(kk)) cache[kk]=states(s,fb,L); return &cache[kk]; };
  int back=getenv("BACK")?atoi(getenv("BACK")):3;
  for(int L:lens){ Fam f; f.len=L; if(mode=="path"){ f.start=le; f.end=-1; f.forbid=0; f.base=max(0,L-back); f.st=getst(le,0,f.base,0); F.push_back(f); }
    else if(mode=="loop"){ f.start=le; f.end=lx; f.forbid=(u128)1<<lx; f.base=max(0,L-1-back); f.st=getst(le,f.forbid,f.base,0); F.push_back(f); }
    else { f.start=le; f.end=-1; f.forbid=(u128)1<<lx; f.base=max(0,L-back); f.st=getst(le,f.forbid,f.base,0); F.push_back(f); Fam g=f; g.start=lx; g.forbid=(u128)1<<le; g.st=getst(lx,g.forbid,f.base,1); F.push_back(g); } }
  nf=F.size(); memset(need,0,sizeof need); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) need[i][j]=(mode=="edge")? (F[i].start!=F[j].start) : true;
  Res R; for(auto&r:R) r.fill(0);
  auto show=[&](const char*tag,const Res&R){ printf("%s",tag); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) printf(" %d+%d=%llu",F[i].len,F[j].len,(unsigned long long)R[i][j]); printf("\n"); fflush(stdout); };
  if(j0==0){ // the W(A)W(B) term
    size_t sv=ARp; vector<u64> W; for(int i=0;i<nf;i++){ List L=gen(F[i],0,0); W.push_back(sumw(L)); ARp=sv; }
    for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) R[i][j]+=W[i]*W[j]; char t[64]; sprintf(t,"PART %d",-1); show(t,R); }
  auto t0=chrono::steady_clock::now();
  if(getenv("INFO")) printf("K=%d jobs=%zu nf=%d\n",K,jobs.size(),nf);
  for(int j=j0;j<j1&&j<(int)jobs.size();j++){ Res Q; for(auto&r:Q) r.fill(0); int b=jobs[j].b; size_t sv=ARp; List L[MAXF];
    auto ta=chrono::steady_clock::now();
    if(jobs[j].sz==1){ for(int i=0;i<nf;i++) L[i]=gen(F[i],b,(u128)1<<b); double tg=chrono::duration<double>(chrono::steady_clock::now()-ta).count(); if(getenv("INFO")) fprintf(stderr,"job %d b=%d n=%zu gen %.2fs\n",j,b,L[nf-1].n,tg); rec(L,b,-1ull,Q); ARp=sv; }
    else { for(int i=0;i<nf;i++) L[i]=gen(F[i],b,(u128)1<<(b+1)); double tg=chrono::duration<double>(chrono::steady_clock::now()-ta).count(); if(getenv("INFO")) fprintf(stderr,"job %d b=%d n=%zu gen %.2fs\n",j,b,L[nf-1].n,tg); rec(L,b,-2ull,Q); ARp=sv; for(int i=0;i<nf;i++) L[i]=gen(F[i],b,(u128)3<<b); rec(L,b,1,Q); ARp=sv; }
    for(int i=0;i<nf;i++)for(int k=i;k<nf;k++) R[i][k]+=Q[i][k];
    char t[96]; sprintf(t,"PART %d",j); show(t,Q);
    if(getenv("INFO")) fprintf(stderr,"  job %d done %.2fs total %.1fs arena %.0fMB nodes %llu leaves %llu elems %llu merge %.3f\n",j,chrono::duration<double>(chrono::steady_clock::now()-ta).count(),chrono::duration<double>(chrono::steady_clock::now()-t0).count(),ARmax/1048576.0,(unsigned long long)st_nodes,(unsigned long long)st_leaf,(unsigned long long)st_elem,st_mergein?(double)st_mergeout/st_mergein:1.0);
  }
  if(getenv("INFO")) fprintf(stderr,"cpu total %.2f gen %.2f\n",cpu(),tgen);
  char t[96]; sprintf(t,"TOTAL %d %d",j0,min(j1,(int)jobs.size())); show(t,R);
}
