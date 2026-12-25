// Fast skyline engine for the flat box (MODE 0) and the tube (MODE 1), one AVX-512 register per skyline (n <= 10).
// Fills the narrowest valley of the skyline, left corner first. Prunes with a closing bound:
// the area that squares of size >= k can still reach must be at least the area of those squares.
// Optional table of already solved positions (skyline + stock -> number of completions).
//   tube n=7: g++ -O3 -march=native -DN=7 -DMODE=1 -o tube7 skyline.cpp && ./tube7 20     (20: table with 2^20 entries)
//   flat n=8: g++ -O3 -march=native -DN=8 -DMODE=0 -o flat8 skyline.cpp && ./flat8 24     (counts all 8 x 2332 placements)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <immintrin.h>
using namespace std; typedef uint64_t u64;
#ifndef N
#define N 8
#endif
#ifndef MODE
#define MODE 0
#endif

#ifndef TT
#define TT (N*(N+1)/2)
#endif
const int T=TT, C=MODE?T:T+1; const int INF=200;
static const u64 CM=(C==64)?~0ull:((1ull<<C)-1);
static __m512i SH[65]; // SH[s][i]=(i+s)%C
static int cnt[N+2]; static u64 nodes=0,hits=0,leaves=0; static int wantprint=0; static u64 maxsol=0;
struct Pl{uint8_t x,y,k;}; static Pl st[400]; static int sp=0;
static u64 zc[N+1][40][2], A1,A2;
struct Ent{u64 key,val;}; static Ent*tab=0; static u64 tmask=0;
static u64 rs=88172645463325252ull; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static inline __m512i sh(__m512i a,int s){return _mm512_permutexvar_epi8(SH[s],a);} // result[x]=a[x+s]
static __m512i HK1,HK2; 
#ifdef DIVE
static double est=0,wgt=1;
#endif
static void show(){ printf("SOL"); for(int i=0;i<sp;i++) printf(" %d,%d,%d",st[i].x,st[i].y,st[i].k); printf("\n"); fflush(stdout);}
static inline u64 mix(__m512i h,__m512i key){ __m512i a=_mm512_xor_si512(h,key); __m512i m=_mm512_mul_epu32(a,_mm512_srli_epi64(a,32)); __m512i r=_mm512_xor_si512(m,_mm512_mullo_epi64(a,key)); r=_mm512_xor_si512(r,_mm512_srli_epi64(r,29)); u64 x=_mm512_reduce_add_epi64(r); x^=x>>32; x*=0xD6E8FEB86659FD93ull; x^=x>>32; return x; }
static inline bool prune(__m512i h){
  __m512i M=h; int need=0; int ne[N+2]; for(int k=N;k>=1;k--){ need+=cnt[k]*k*k; ne[k]=need; }
  const __m512i vT=_mm512_set1_epi8((char)T);
  for(int k=2;k<=N;k++){ M=_mm512_max_epu8(M,sh(h,k-1)); if(!cnt[k]) continue; __m512i m=M; int have=1; while(have<k){ int s=min(have,k-have); m=_mm512_min_epu8(m,sh(m,C-s)); have+=s; }
    __mmask64 fit=_mm512_cmple_epu8_mask(m,_mm512_set1_epi8((char)(T-k)))&CM; __m512i g=_mm512_maskz_sub_epi8(fit,vT,m); int a=(int)_mm512_reduce_add_epi64(_mm512_sad_epu8(g,_mm512_setzero_si512())); if(a<ne[k]) return true; }
  return false; }
static inline u64 rotr(u64 v,int s){ return s?((v>>s)|(v<<(C-s)))&CM:v; }
static u64 rec(__m512i h){
  nodes++;
#ifdef DIVE
  est+=wgt;
#endif
  __m512i hl=sh(h,C-1),hr=sh(h,1); u64 D=_mm512_cmpgt_epu8_mask(hl,h)&CM,U=_mm512_cmpgt_epu8_mask(hr,h)&CM,E=_mm512_cmpeq_epi8_mask(hr,h)&CM;
  alignas(64) uint8_t hb[64]; 
  if(!D){ // level everywhere (tube only) 
    _mm512_store_si512(hb,h); int y=hb[0]; if(y==T){ leaves++; if(wantprint>0){wantprint--;show();} if(maxsol&&leaves>=maxsol){printf("stopped\n");exit(0);} return 1; }
    u64 tot=0; 
#ifdef DIVE
    { int op[N+1],no=0; for(int k=1;k<=N;k++) if(cnt[k]&&y+k<=T) op[no++]=k; int k=op[rnd()%no]; double w0=wgt; wgt*=no; cnt[k]--; rec(_mm512_mask_mov_epi8(h,(1ull<<k)-1,_mm512_set1_epi8((char)(y+k)))); cnt[k]++; wgt=w0; return 0; }
#endif
    for(int k=N;k>=1;k--) if(cnt[k]&&y+k<=T){ cnt[k]--; st[sp++]={0,(uint8_t)y,(uint8_t)k}; __m512i q=_mm512_mask_mov_epi8(h,((1ull<<k)-1),_mm512_set1_epi8((char)(y+k))); 
      if(C<64){ alignas(64) uint8_t t[64]; _mm512_store_si512(t,q); for(int i=C;i<64;i++)t[i]=t[i%C]; q=_mm512_load_si512(t);} if(!prune(q)) tot+=(u64)k*rec(q); sp--; cnt[k]++; }
    return tot; }
  int bs=-1,bw=1000; u64 NE=~E&CM; for(u64 d=D;d;d&=d-1){ int s=__builtin_ctzll(d); int e=__builtin_ctzll(rotr(NE,s)); int en=(s+e)%C; if((U>>en)&1){ if(e+1<bw){bw=e+1;bs=s;} } }
  _mm512_store_si512(hb,h); int y=hb[bs]; 
  if(MODE==0 && bw==T && y==T){}
  if(y>=T){ leaves++; if(wantprint>0){wantprint--;show();} if(maxsol&&leaves>=maxsol){printf("stopped\n");exit(0);} return 1; }
  // rotate so that the valley starts at column 0 when using the table on the tube
  Ent*e=0; u64 k1=0; if(tab){ __m512i c=MODE?sh(h,bs):h; k1=mix(c,HK1); u64 k2=mix(c,HK2); for(int k=1;k<=N;k++){k1^=zc[k][cnt[k]][0];k2^=zc[k][cnt[k]][1];} k1|=1; e=tab+(k2&tmask); if(e->key==k1){hits++;return e->val;} if(e[1].key==k1){hits++;return e[1].val;} }
  u64 tot=0;
#ifdef DIVE
  int op[N+1],no=0;
#endif
  for(int k=min(bw,N);k>=1;k--){ if(!cnt[k]||y+k>T||T-y-k==1) continue; if(bw-k==1&&(!cnt[1]||k==1)) continue; if(k==1&&bw==1){ /* 1x1 must exactly level one side */ }
    u64 m=((1ull<<k)-1); m=((m<<bs)|(bs?m>>(C-bs):0))&CM; 
    __m512i q=_mm512_mask_mov_epi8(h,m,_mm512_set1_epi8((char)(y+k)));
    if(C<64){ u64 lo=(1ull<<(64-C))-1; u64 mm=(m&lo)<<C; q=_mm512_mask_mov_epi8(q,mm,_mm512_set1_epi8((char)(y+k))); }
    cnt[k]--; st[sp++]={(uint8_t)bs,(uint8_t)y,(uint8_t)k};
#ifdef DIVE
    if(!prune(q)) op[no++]=k;
#else
    if(!prune(q)) tot+=rec(q);
#endif
    sp--; cnt[k]++; }
#ifdef DIVE
  if(no){ int k=op[rnd()%no]; double w0=wgt; wgt*=no; u64 m=((1ull<<k)-1); m=((m<<bs)|(bs?m>>(C-bs):0))&CM; __m512i q=_mm512_mask_mov_epi8(h,m,_mm512_set1_epi8((char)(y+k)));
    if(C<64){ u64 lo=(1ull<<(64-C))-1; u64 mm=(m&lo)<<C; q=_mm512_mask_mov_epi8(q,mm,_mm512_set1_epi8((char)(y+k))); } cnt[k]--; rec(q); cnt[k]++; wgt=w0; }
#endif
  if(e){ Ent*q=(rnd()&1)?e:e+1; if(!e->key)q=e; q->key=k1;q->val=tot; }
  return tot;
}
int main(int c,char**v){ // log2table print maxsol dives seed
  int lg=c>1?atoi(v[1]):0; wantprint=c>2?atoi(v[2]):0; maxsol=c>3?atoll(v[3]):0; int dives=c>4?atoi(v[4]):0; rs^=(c>5?atoi(v[5]):0)*7654321ull;
  for(int s=0;s<=C;s++){ alignas(64) uint8_t t[64]; for(int i=0;i<64;i++)t[i]=(i+s)%C; SH[s]=_mm512_load_si512(t);} 
  { alignas(64) u64 t[8]; u64 r0=rs; rs=0x9E3779B97F4A7C15ull; for(int i=0;i<8;i++){rnd();rnd();t[i]=rnd()|1;} HK1=_mm512_load_si512(t); for(int i=0;i<8;i++){rnd();rnd();t[i]=rnd()|1;} HK2=_mm512_load_si512(t); for(int k=1;k<=N;k++)for(int j=0;j<40;j++)for(int z=0;z<2;z++){rnd();rnd();zc[k][j][z]=rnd()*0xE7037ED1A0B428DBull;} rs=r0; }
  if(lg){ u64 sz=1ull<<lg; tmask=sz-1; tab=(Ent*)aligned_alloc(64,((sz+4)*sizeof(Ent)+63)&~63ull); memset(tab,0,(sz+4)*sizeof(Ent)); }
  for(int k=1;k<=N;k++)cnt[k]=k; if(getenv("STOCK")){ char*q=getenv("STOCK"); for(int i=1;i<=N;i++){cnt[i]=strtol(q,&q,10); if(*q)q++;} } alignas(64) uint8_t t[64]; for(int i=0;i<64;i++) t[i]=(MODE==0&&i%C==T)?INF:0; __m512i h=_mm512_load_si512(t);
#ifdef DIVE
  double s1=0,s2=0; for(int d=0;d<dives;d++){est=0;wgt=1;rec(h);s1+=est;s2+=est*est;} double m=s1/dives; printf("mode %d n=%d est nodes %.3e rel %.2f actual %llu\n",MODE,N,m,__builtin_sqrt((s2/dives-m*m)/dives)/m,(unsigned long long)nodes); return 0;
#endif
  u64 r=rec(h); printf("n=%d mode %d total=%llu  /8=%llu r%llu  /T=%llu r%llu  /(4T)=%llu r%llu  nodes=%llu hits=%llu\n",N,MODE,(unsigned long long)r,(unsigned long long)r/8,(unsigned long long)r%8,(unsigned long long)r/T,(unsigned long long)r%T,(unsigned long long)r/(4*T),(unsigned long long)r%(4*T),(unsigned long long)nodes,(unsigned long long)hits);
}
