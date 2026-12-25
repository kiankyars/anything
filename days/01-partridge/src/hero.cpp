// Finds one ordinary partridge tiling for a big n. It made the 78 x 78 picture (n = 12) in data.json.
// Beam search: build upwards square by square, keep only the smoothest-looking partial tilings for each covered area,
// then finish promising ones with a small complete search. It finds solutions; it proves nothing about how many there are.
//   g++ -O3 -march=native -DUNIT=1 -o hero hero.cpp
//   LO=0.74 HI=0.90 LIMIT=30000 SECS=12 WANT=3 ./hero 12 40 11 1 0.1 1 5
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <ctime>
#include <immintrin.h>
using namespace std;
typedef uint64_t u64; typedef uint8_t u8; typedef unsigned __int128 u128; static u64 rs=88172645463325252ull; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
struct V{__m512i a,b;};
#ifndef UNIT
#define UNIT 2
#endif
#ifndef NOISE
#define NOISE 3
#endif
static int n,T,P,mode; static int cnt[32],m0[32]; static bool pu; static long nodes,limit,found=0,want=5; struct Pl{int x,y,k;}; static Pl st[200],stf[200]; static int spf=0; static int sp; static u64 hits=0;
static __m512i UL[33],UH[33],DL[33],DH[33]; static __mmask64 UM[33],DM[33]; static __m512i FF;
static inline V up(const V&v,int s){ V r; r.a=_mm512_permutex2var_epi8(v.a,UL[s],v.b); r.b=_mm512_mask_permutexvar_epi8(FF,UM[s],UH[s],v.b); return r; } // r[x]=v[x+s], 255 beyond
static inline V dn(const V&v,int s){ V r; r.a=_mm512_mask_permutexvar_epi8(FF,DM[s],DL[s],v.a); r.b=_mm512_permutex2var_epi8(v.a,DH[s],v.b); return r; } // r[x]=v[x-s], 255 before
static inline V vmax(const V&p,const V&q){ return {_mm512_max_epu8(p.a,q.a),_mm512_max_epu8(p.b,q.b)}; }
static inline V vmin(const V&p,const V&q){ return {_mm512_min_epu8(p.a,q.a),_mm512_min_epu8(p.b,q.b)}; }
static inline u128 mk(__mmask64 a,__mmask64 b){ return ((u128)b<<64)|a; }
static inline u128 low(int k){ return k>=128?~(u128)0:(((u128)1<<k)-1); }
static inline V setr(const V&v,int x,int k,int val){ u128 m=low(k)<<x; __m512i c=_mm512_set1_epi8((char)val); return {_mm512_mask_mov_epi8(v.a,(__mmask64)(u64)m,c),_mm512_mask_mov_epi8(v.b,(__mmask64)(u64)(m>>64),c)}; }
static inline int ctz128(u128 v){ u64 l=(u64)v; return l?__builtin_ctzll(l):64+__builtin_ctzll((u64)(v>>64)); }
static bool diagok(int d){ int need=pu?0:P; for(int k=1;k<=n;k++) if(cnt[k]&1) need+=k; return need<=T-d; }
static bool prune(const V&h,int d){
  V M=h; int stock=0; const int UN=UNIT; const __m512i vT=_mm512_set1_epi8((char)T); u128 dm=low(d); __mmask64 d0=(u64)dm,d1=(u64)(dm>>64); stock=(cnt[1]/UN);
  for(int k=2;k<=n;k++){ V s=up(h,k-1); M=vmax(M,s); if(cnt[k]<UN) continue; __m512i lim=_mm512_set1_epi8((char)(T-k));
    V L; L.a=_mm512_mask_mov_epi8(vT,_mm512_cmple_epu8_mask(M.a,lim),M.a); L.b=_mm512_mask_mov_epi8(vT,_mm512_cmple_epu8_mask(M.b,lim),M.b);
    int have=1; while(have<k){ int q=min(have,k-have); L=vmin(L,dn(L,q)); have+=q; }
    __m512i ga=_mm512_maskz_sub_epi8(d0,L.a,h.a),gb=_mm512_maskz_sub_epi8(d1,L.b,h.b); int def=(int)_mm512_reduce_add_epi64(_mm512_add_epi64(_mm512_sad_epu8(ga,_mm512_setzero_si512()),_mm512_sad_epu8(gb,_mm512_setzero_si512())));
    if(def>stock) return true; stock+=(cnt[k]/UN)*k*k; }
  return false; }

static void out(){ printf("FOUND n=%d P=%d:",n,P); for(int i=0;i<sp;i++)printf(" %d,%d,%d",st[i].x,st[i].y,st[i].k); printf("\n"); fflush(stdout); }
struct Ent{u64 key,val;}; static Ent*tab=0; static u64 tmask=0; static u64 zc[33][33][2],zp[2]; static __m512i HK[4];
static inline u64 mixa(__m512i a,__m512i b,__m512i ka,__m512i kb){ a=_mm512_xor_si512(a,ka); b=_mm512_xor_si512(b,kb); __m512i m=_mm512_mul_epu32(a,_mm512_srli_epi64(a,32)),m2=_mm512_mul_epu32(b,_mm512_srli_epi64(b,32)); __m512i r=_mm512_add_epi64(_mm512_xor_si512(m,_mm512_mullo_epi64(a,kb)),_mm512_xor_si512(m2,_mm512_mullo_epi64(b,ka))); r=_mm512_xor_si512(r,_mm512_srli_epi64(r,29)); u64 x=_mm512_reduce_add_epi64(r); x^=x>>32; x*=0xD6E8FEB86659FD93ull; x^=x>>32; return x; }
static u64 rec(const V&h,int d){ // returns number of completions (exact in exhaustive mode)
  if(++nodes>limit) return 0;
  V hl=dn(h,1),hr=up(h,1); u128 dm=low(d); u128 Dn=mk(_mm512_cmpgt_epu8_mask(hl.a,h.a),_mm512_cmpgt_epu8_mask(hl.b,h.b))&dm, U=mk(_mm512_cmpgt_epu8_mask(hr.a,h.a),_mm512_cmpgt_epu8_mask(hr.b,h.b))&dm, E=mk(_mm512_cmpeq_epi8_mask(hr.a,h.a),_mm512_cmpeq_epi8_mask(hr.b,h.b));
  // right end of the built part: beyond column d lies the empty diagonal, which is a wall only when d==T
  if(d<T&&d>0){ u128 last=(u128)1<<(d-1); U&=~last; E&=~last; }
  alignas(64) u8 hb[128]; _mm512_store_si512(hb,h.a); _mm512_store_si512(hb+64,h.b);
  int bx=-1,bw=1000; u128 NE=~E; for(u128 q=Dn;q;q&=q-1){ int s=ctz128(q); if(hb[s]>=T) continue; int e=ctz128(NE>>s); int en=s+e; if((U>>en)&1){ if(e+1<bw){bw=e+1;bx=s;} } }
  if(d==T&&bx<0){ found++; spf=sp; memcpy(stf,st,sizeof st); return 1; }
  Ent*e=0; u64 k1=0; if(tab){ k1=mixa(h.a,h.b,HK[0],HK[1]); u64 k2=mixa(h.a,h.b,HK[2],HK[3]); for(int k=1;k<=n;k++){k1^=zc[k][cnt[k]][0];k2^=zc[k][cnt[k]][1];} if(pu){k1^=zp[0];k2^=zp[1];} k1|=1; e=tab+(k2&tmask); if(e->key==k1){hits++;return e->val;} if(e[1].key==k1){hits++;return e[1].val;} }
  u64 tot=0; long f0=found;
  if(bx<0){ int op[40],no=0; for(int k=n;k>=1;k--) if(cnt[k]&&d+k<=T) op[no++]=k; if(!pu&&d+P<=T) op[no++]=-P; if(mode==0){ for(int i=no-1;i>0;i--) swap(op[i],op[rnd()%(i+1)]); }
    for(int i=0;i<no;i++){ int k=op[i]; int s=k<0?P:k; if(k<0)pu=true; else cnt[k]--; V q=setr(h,d,s,d+s); st[sp++]={d,d,k}; if(diagok(d+s)&&!prune(q,d+s)) tot+=rec(q,d+s); sp--; if(k<0)pu=false; else cnt[k]++; if(nodes>limit||(mode==0&&tot)) return tot; }
  } else { int by=hb[bx]; int op[40],no=0; for(int k=min(bw,n);k>=1;k--) if(cnt[k]>=UNIT&&by+k<=T&&(UNIT==1?(bw-k!=1||(cnt[1]&&k!=1)):bw-k!=1)&&T-by-k!=1) op[no++]=k; 
    if(mode==0) for(int i=0;i+1<no;i++) if(rnd()%NOISE==0) swap(op[i],op[i+1]);
    for(int i=0;i<no;i++){ int k=op[i]; cnt[k]-=UNIT; V q=setr(h,bx,k,by+k); st[sp++]={bx,by,k}; if(!prune(q,d)) tot+=rec(q,d); sp--; cnt[k]+=UNIT; if(nodes>limit||(mode==0&&tot)) return tot; } }
  (void)f0; if(e){ Ent*q=(rnd()&1)?e:e+1; if(!e->key)q=e; q->key=k1;q->val=tot; }
  return tot;
}

#include <vector>
#include <unordered_set>
#include <unordered_map>
struct S{ V h; u8 c[16]; int par; float sc; u8 x,y,k,pad; };
static vector<S*> dummy;

int main(int c,char**v){ // beam n B seed alpha
  n=atoi(v[1]); int B=atoi(v[2]); rs^=atoll(v[3])*0x9E3779B97F4A7C15ull; double al=c>4?atof(v[4]):1.0, be=c>5?atof(v[5]):0.1, noise=c>6?atof(v[6]):1.0, ga=c>7?atof(v[7]):0; T=n*(n+1)/2; pu=true;P=0;
  FF=_mm512_set1_epi8((char)255); for(int s=0;s<=32;s++){ alignas(64) u8 t[64]; for(int i=0;i<64;i++)t[i]=(i+s)&127; UL[s]=_mm512_load_si512(t); u64 m=0; for(int i=0;i<64;i++){t[i]=(i+s)&63; if(i+s<64)m|=1ull<<i;} UH[s]=_mm512_load_si512(t); UM[s]=m; m=0; for(int i=0;i<64;i++){t[i]=(i-s)&63; if(i-s>=0)m|=1ull<<i;} DL[s]=_mm512_load_si512(t); DM[s]=m; for(int i=0;i<64;i++)t[i]=(64+i-s)&127; DH[s]=_mm512_load_si512(t); }
  int A=T*T; vector<vector<S>> bk(A+1); vector<unordered_set<u64>> seen(A+1); alignas(64) u8 hb[128]; memset(hb,255,128); for(int x=0;x<T;x++)hb[x]=0; S s0; s0.h={_mm512_load_si512(hb),_mm512_load_si512(hb+64)}; for(int k=0;k<16;k++)s0.c[k]=(k<=n)?k:0; s0.par=-1; s0.sc=0; s0.x=s0.y=s0.k=0; bk[0].push_back(s0);
  long ev=0; for(int a=0;a<A;a++){ auto&L=bk[a]; unordered_set<u64>().swap(seen[a]); for(int i=0;i<(int)L.size();i++){ S s=L[i]; alignas(64) u8 hh[128]; _mm512_store_si512(hh,s.h.a); _mm512_store_si512(hh+64,s.h.b);
      // narrowest valley
      int bx=-1,bw=1000; for(int x=0;x<T;){ int e=x; while(e<T&&hh[e]==hh[x])e++; int l=x?hh[x-1]:255,r=e<T?hh[e]:255; if(l>hh[x]&&r>hh[x]&&e-x<bw){bw=e-x;bx=x;} x=e; } int y=hh[bx]; for(int k=1;k<=n;k++)cnt[k]=s.c[k];
      for(int k=min(bw,n);k>=1;k--){ if(!cnt[k]||y+k>T||T-y-k==1||(bw-k==1&&(!cnt[1]||k==1))) continue; cnt[k]--; S q=s; q.h=setr(s.h,bx,k,y+k); ev++; if(!prune(q.h,T)){ alignas(64) u8 g[128]; _mm512_store_si512(g,q.h.a); _mm512_store_si512(g+64,q.h.b); int seg=0,ro=0; u64 hs=1469598103934665603ull; for(int x=0;x<T;x++){ if(x&&g[x]!=g[x-1]){seg++;ro+=abs((int)g[x]-(int)g[x-1]);} hs=(hs^g[x])*1099511628211ull; } for(int j=1;j<=n;j++){ hs=(hs^cnt[j])*1099511628211ull; } int na=a+k*k; if(seen[na].insert(hs).second){ q.c[k]--; q.par=i; q.x=bx;q.y=y;q.k=k; double small=0; for(int j=1;j<=n;j++) small+=cnt[j]*(double)1/j; q.sc=al*seg+be*ro-ga*small+noise*(rnd()%1000)/1000.0; 
            auto&Q=bk[na]; auto cmp=[](const S&p,const S&r){return p.sc<r.sc;}; if((int)Q.size()<B){ Q.push_back(q); push_heap(Q.begin(),Q.end(),cmp);} else if(q.sc<Q.front().sc){ pop_heap(Q.begin(),Q.end(),cmp); Q.back()=q; push_heap(Q.begin(),Q.end(),cmp);} } }
        cnt[k]++; } } }
  int far=0; size_t tot=0; for(int a=0;a<=A;a++) if(!bk[a].empty()){ far=a; tot+=bk[a].size(); } printf("beam n=%d B=%d seed %s evals %ld furthest area %d of %d, full states %zu, all states %zu\n",n,B,v[3],ev,far,A,bk[A].size(),tot);
  { auto path=[&](int a,int i){ vector<S> p; while(bk[a][i].par>=0){ p.push_back(bk[a][i]); int q=bk[a][i].par; int k=bk[a][i].k; a-=k*k; i=q; } reverse(p.begin(),p.end()); return p; };
    if(getenv("FLAT")) for(int H=1;H<T;H++) for(int i=0;i<(int)bk[H*T].size();i++){ alignas(64) u8 g[128]; _mm512_store_si512(g,bk[H*T][i].h.a); _mm512_store_si512(g+64,bk[H*T][i].h.b); bool f=true; for(int x=0;x<T;x++) if(g[x]!=H) f=false; if(!f) continue; printf("FLAT %d",H); for(auto&p:path(H*T,i)) printf(" %d,%d,%d",p.x,p.y,p.k); printf("\n"); } }
  // finish promising states exactly with a small depth-first search
  { double lo=atof(getenv("LO")),hi=atof(getenv("HI")); limit=atol(getenv("LIMIT")); mode=0; long tried=0,tn=0; int ok=0; clock_t t0=clock(); double secs=atof(getenv("SECS")); int WANT=atoi(getenv("WANT")); long full=0;
    vector<pair<int,int>> todo; for(int a=(int)(lo*A);a<=(int)(hi*A);a++) for(int i=0;i<(int)bk[a].size();i++) todo.push_back({a,i}); for(size_t i=todo.size();i>1;i--) swap(todo[i-1],todo[rnd()%i]);
    for(auto&q:todo){ if(ok>=WANT||(double)(clock()-t0)/CLOCKS_PER_SEC>secs) break; S&s=bk[q.first][q.second]; for(int k=1;k<=n;k++)cnt[k]=s.c[k]; sp=0; nodes=0; pu=true; tab=0; tried++; u64 r=rec(s.h,T); tn+=nodes; if(nodes<=limit) full++; if(r){ ok++; printf("SOL"); int a=q.first,i=q.second; vector<S> p; while(bk[a][i].par>=0){ p.push_back(bk[a][i]); int z=bk[a][i].par; int k=bk[a][i].k; a-=k*k; i=z; } for(int j=(int)p.size()-1;j>=0;j--) printf(" %d,%d,%d",p[j].x,p[j].y,p[j].k); for(int j=0;j<spf;j++) printf(" %d,%d,%d",stf[j].x,stf[j].y,stf[j].k); printf("\n"); fflush(stdout); } }
    printf("finish: states %zu tried %ld (%ld searched completely) nodes %ld solutions %d\n",todo.size(),tried,full,tn,ok); return 0; }
  // meet in the middle: a state and an upside-down state that fit together exactly
  unordered_map<u64,pair<int,int>> M; M.reserve(tot*2); auto key=[&](const u8*g,const int*used,bool mir){ u64 hs=1469598103934665603ull; for(int x=0;x<T;x++) hs=(hs^g[mir?T-1-x:x])*1099511628211ull; for(int j=1;j<=n;j++) hs=(hs^used[j])*1099511628211ull; return hs; };
  int found=0; for(int a=0;a<=A;a++) for(int i=0;i<(int)bk[a].size();i++){ alignas(64) u8 g[128]; _mm512_store_si512(g,bk[a][i].h.a); _mm512_store_si512(g+64,bk[a][i].h.b); int us[20]; for(int j=1;j<=n;j++)us[j]=j-bk[a][i].c[j]; M[key(g,us,false)]={a,i}; }
  auto path=[&](int a,int i){ vector<S> p; while(bk[a][i].par>=0){ p.push_back(bk[a][i]); int q=bk[a][i].par; int k=bk[a][i].k; a-=k*k; i=q; } reverse(p.begin(),p.end()); return p; };
  for(int a=0;a<=A/2&&found<20;a++) for(int i=0;i<(int)bk[a].size()&&found<20;i++){ alignas(64) u8 g[128]; _mm512_store_si512(g,bk[a][i].h.a); _mm512_store_si512(g+64,bk[a][i].h.b); u8 q[128]; int us[20]; for(int x=0;x<T;x++)q[x]=T-g[x]; for(int j=1;j<=n;j++)us[j]=bk[a][i].c[j]; 
      for(int mir=0;mir<2;mir++){ auto it=M.find(key(q,us,mir)); if(it==M.end()||it->second.first!=A-a) continue; found++; printf("SOL"); for(auto&p:path(a,i)) printf(" %d,%d,%d",p.x,p.y,p.k); for(auto&p:path(it->second.first,it->second.second)){ int x=mir?T-p.x-p.k:p.x; printf(" %d,%d,%d",x,T-p.y-p.k,p.k); } printf("\n"); } }
  printf("matches %d\n",found);
}
