// Counts partridge tilings of the ribbon (Moebius band): a T x T sheet whose left edge is glued to its right edge with a half twist.
// Works on the unrolled double cover: a tube of circumference 2T where every square (x,y,k) has a partner (x+T, T-y-k, k).
// h[x] = filled height from below; the partner fills column x+T from above, so column x is free for h[x] <= y < T-h[x+T].
// g++ -O3 -march=native -o ribbon ribbon.cpp && ./ribbon 6 20 0      (prints total=0 after a second or two)
// Generic test mode: ribbon n log2table print T c1 c2 ... cn  (own sheet size and stock)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <immintrin.h>
using namespace std; typedef uint64_t u64;
static int n,T,C; static u64 CM; static bool generic=false; static __m512i SH[65]; static int cnt[34]; static u64 nodes=0,hits=0,leaves=0; static int wantprint=0;
struct Pl{uint8_t x,y,k;}; static Pl st[200]; static int sp=0; static u64 zc[33][33][2]; struct Ent{u64 key,val;}; static Ent*tab=0; static u64 tmask=0; static __m512i HK1,HK2;
static u64 rs=88172645463325252ull; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static inline __m512i sh(__m512i a,int s){return _mm512_permutexvar_epi8(SH[s],a);} // r[x]=a[x+s]
static void show(){ printf("SOL"); for(int i=0;i<sp;i++) printf(" %d,%d,%d",st[i].x,st[i].y,st[i].k); printf("\n"); fflush(stdout);}
static inline u64 mix(__m512i h,__m512i key){ __m512i a=_mm512_xor_si512(h,key); __m512i m=_mm512_mul_epu32(a,_mm512_srli_epi64(a,32)); __m512i r=_mm512_xor_si512(m,_mm512_mullo_epi64(a,key)); r=_mm512_xor_si512(r,_mm512_srli_epi64(r,29)); u64 x=_mm512_reduce_add_epi64(r); x^=x>>32; x*=0xD6E8FEB86659FD93ull; x^=x>>32; return x; }
static inline u64 rotr(u64 v,int s){ return s?((v>>s)|(v<<(C-s)))&CM:v; }
static inline u64 rotl(u64 v,int s){ return s?((v<<s)|(v>>(C-s)))&CM:v; }
static inline __m512i setv(__m512i h,u64 m,int val){ __m512i c=_mm512_set1_epi8((char)val); h=_mm512_mask_mov_epi8(h,m,c); 
  for(int j=C;j<64;j+=C) h=_mm512_mask_mov_epi8(h,m<<j,c); return h; } // keep the cyclic copy in bytes >= C
static bool prune(__m512i h){
  __m512i M=h; int need=0; int ne[34]; for(int k=n;k>=1;k--){ need+=2*cnt[k]*k*k; ne[k]=need; } const __m512i FF=_mm512_set1_epi8((char)255),vT=_mm512_set1_epi8((char)T);
  for(int k=1;k<=n;k++){ if(k>1) M=_mm512_max_epu8(M,sh(h,k-1)); if(!cnt[k]) continue; if(k==1&&!generic) continue;
    __m512i s=_mm512_add_epi8(M,sh(M,T)); __mmask64 fit=_mm512_cmple_epu8_mask(s,_mm512_set1_epi8((char)(T-k))); if(T<k) return true; __m512i L=_mm512_mask_mov_epi8(FF,fit,M);
    int have=1; while(have<k){ int q=min(have,k-have); L=_mm512_min_epu8(L,sh(L,C-q)); have+=q; }
    __mmask64 ok=_mm512_cmpneq_epu8_mask(L,FF)&CM; __m512i g=_mm512_maskz_sub_epi8(ok,vT,_mm512_add_epi8(L,sh(L,T))); int a=(int)_mm512_reduce_add_epi64(_mm512_sad_epu8(g,_mm512_setzero_si512())); if(a<ne[k]) return true; }
  return false; }
static u64 rec(__m512i h){
  nodes++;
  __m512i sum=_mm512_add_epi8(h,sh(h,T)); u64 closed=_mm512_cmpeq_epi8_mask(sum,_mm512_set1_epi8((char)T))&CM; if(closed==CM){ leaves++; if(wantprint>0){wantprint--;show();} return 1; }
  __m512i Hh=h; Hh=_mm512_mask_mov_epi8(Hh,_mm512_cmpeq_epi8_mask(sum,_mm512_set1_epi8((char)T)),_mm512_set1_epi8((char)255));
  __m512i hl=sh(Hh,C-1),hr=sh(Hh,1); u64 D=_mm512_cmpgt_epu8_mask(hl,Hh)&CM,U=_mm512_cmpgt_epu8_mask(hr,Hh)&CM,E=_mm512_cmpeq_epi8_mask(hr,Hh)&CM;
  alignas(64) uint8_t hb[64]; _mm512_store_si512(hb,h);
  if(!D){ int y=hb[0]; u64 tot=0; for(int k=n;k>=1;k--) if(cnt[k]&&2*y+k<=T&&k<=T){ // level circle: every square may start anywhere
      // the square and its partner must not overlap: they sit T apart, k<=T
      cnt[k]--; st[sp++]={0,(uint8_t)y,(uint8_t)k}; __m512i q=setv(h,(k>=64?~0ull:((1ull<<k)-1)),y+k); if(!prune(q)) tot+=(u64)k*rec(q); sp--; cnt[k]++; } return tot; }
  int bs=-1,bw=1000; u64 NE=~E&CM; for(u64 d=D;d;d&=d-1){ int s=__builtin_ctzll(d); int e=__builtin_ctzll(rotr(NE,s)); int en=(s+e)%C; if((U>>en)&1){ if(e+1<bw){bw=e+1;bs=s;} } }
  int y=hb[bs];
  Ent*e=0; u64 k1=0; if(tab){ __m512i c=sh(h,bs); k1=mix(c,HK1); u64 k2=mix(c,HK2); for(int k=1;k<=n;k++){k1^=zc[k][cnt[k]][0];k2^=zc[k][cnt[k]][1];} k1|=1; e=tab+(k2&tmask); if(e->key==k1){hits++;return e->val;} if(e[1].key==k1){hits++;return e[1].val;} }
  u64 tot=0;
  for(int k=min(bw,n);k>=1;k--){ if(!cnt[k]) continue; bool ok=true; for(int j=0;j<k&&ok;j++) if(y+k>T-hb[(bs+j+T)%C]) ok=false; if(!ok) continue; if(!generic&&bw-k==1&&(!cnt[1]||k==1)) continue;
    // a k-square and its partner never overlap because k<=T
    cnt[k]--; st[sp++]={(uint8_t)bs,(uint8_t)y,(uint8_t)k}; __m512i q=setv(h,rotl((1ull<<k)-1,bs),y+k); if(!prune(q)) tot+=rec(q); sp--; cnt[k]++; }
  if(e){ Ent*q=(rnd()&1)?e:e+1; if(!e->key)q=e; q->key=k1;q->val=tot; }
  return tot;
}
int main(int c,char**v){
  n=atoi(v[1]); int lg=c>2?atoi(v[2]):0; wantprint=c>3?atoi(v[3]):0; T=n*(n+1)/2; for(int k=1;k<=n;k++)cnt[k]=k; if(c>4){ generic=true; T=atoi(v[4]); for(int k=1;k<=n;k++)cnt[k]=atoi(v[4+k]); }
  C=2*T; if(C>64){printf("too big\n");return 1;} CM=(C==64)?~0ull:((1ull<<C)-1);
  for(int s=0;s<=C;s++){ alignas(64) uint8_t t[64]; for(int i=0;i<64;i++)t[i]=(i+s)%C; SH[s]=_mm512_load_si512(t);} 
  { alignas(64) u64 t[8]; u64 r0=rs; rs=0x9E3779B97F4A7C15ull; for(int i=0;i<8;i++){rnd();rnd();t[i]=rnd()|1;} HK1=_mm512_load_si512(t); for(int i=0;i<8;i++){rnd();rnd();t[i]=rnd()|1;} HK2=_mm512_load_si512(t); for(int k=0;k<33;k++)for(int j=0;j<33;j++)for(int z=0;z<2;z++){rnd();rnd();zc[k][j][z]=rnd()*0xE7037ED1A0B428DBull;} rs=r0; }
  if(lg){ u64 sz=1ull<<lg; tmask=sz-1; tab=(Ent*)aligned_alloc(64,((sz+4)*sizeof(Ent)+63)&~63ull); memset(tab,0,(sz+4)*sizeof(Ent)); }
  u64 r=rec(_mm512_setzero_si512()); printf("ribbon n=%d T=%d total=%llu /(4T)=%llu r%llu nodes=%llu hits=%llu\n",n,T,(unsigned long long)r,(unsigned long long)r/(4*T),(unsigned long long)r%(4*T),(unsigned long long)nodes,(unsigned long long)hits);
}
