// Main search for the glued sheets: vectorised bitmap engine (AVX-512).
// Starts from the pinwheel around the 1x1, then always fills the inner corner with the fewest surviving choices (one step of
// look-ahead), and gives up when some area can only be reached by squares that are too small or too few.
//   ribbon n=7: g++ -O3 -march=native -DN=7 -DMODE=2 -DSTRONG=14 -o ribbon7 corners.cpp && ./ribbon7 0 1
//   wreath n=7: g++ -O3 -march=native -DN=7 -DMODE=3 -DSTRONG=14 -DROWB=6 -o wreath7 corners.cpp && ./wreath7 0 1
// -DN=n -DMODE=m   m: 0 flat, 1 tube, 2 ribbon (Moebius), 3 wreath (torus), 4 Klein bottle
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <immintrin.h>
using namespace std;
typedef uint64_t u64;
#ifndef N
#define N 7
#endif
#ifndef MODE
#define MODE 3
#endif
#ifndef TT
#define TT (N*(N+1)/2)
#endif
const int T=TT; const bool TWIST=(MODE==2||MODE==4);
#if MODE==0
#define WW (TT+1)
#elif (MODE==2||MODE==4)
#define WW (2*TT)
#else
#define WW TT
#endif
#if (MODE==3||MODE==4)
#define HH TT
#else
#define HH (TT+1)
#endif
const int W=WW,H=HH;
#if WW<=32
typedef uint32_t R; const int L=16;
#define ANDN _mm512_andnot_si512
static inline __m512i set1(R a){return _mm512_set1_epi32(a);}
static inline __m512i srl(__m512i a,int s){return _mm512_srl_epi32(a,_mm_cvtsi32_si128(s));}
static inline __m512i sll(__m512i a,int s){return _mm512_sll_epi32(a,_mm_cvtsi32_si128(s));}
static inline __m512i perm2(__m512i a,__m512i i,__m512i b){return _mm512_permutex2var_epi32(a,i,b);}
static inline __m512i vpc(__m512i a){return _mm512_popcnt_epi32(a);}
static inline int hsum(__m512i a){return _mm512_reduce_add_epi32(a);}
static inline unsigned nzmask(__m512i a){return _mm512_test_epi32_mask(a,a);}
#else
typedef uint64_t R; const int L=8;
static inline __m512i set1(R a){return _mm512_set1_epi64(a);}
static inline __m512i srl(__m512i a,int s){return _mm512_srl_epi64(a,_mm_cvtsi32_si128(s));}
static inline __m512i sll(__m512i a,int s){return _mm512_sll_epi64(a,_mm_cvtsi32_si128(s));}
static inline __m512i perm2(__m512i a,__m512i i,__m512i b){return _mm512_permutex2var_epi64(a,i,b);}
static inline __m512i vpc(__m512i a){return _mm512_popcnt_epi64(a);}
static inline int hsum(__m512i a){return (int)_mm512_reduce_add_epi64(a);}
static inline unsigned nzmask(__m512i a){return _mm512_test_epi64_mask(a,a);}
#endif
const int K=(HH+L-1)/L; const int TAIL=HH-(K-1)*L; // rows in the last block
static const R M=(W==(int)(8*sizeof(R)))?~(R)0:(((R)1<<W)-1);
static __m512i VM, IDN[9], IUP[9], IWRAP, IWUP, LASTMASK; // tables
struct V{__m512i v[K];};
#define FOR for(int i=0;i<K;i++)
static inline V band(const V&a,const V&b){V r;FOR r.v[i]=_mm512_and_si512(a.v[i],b.v[i]);return r;}
static inline V bor(const V&a,const V&b){V r;FOR r.v[i]=_mm512_or_si512(a.v[i],b.v[i]);return r;}
static inline V bandn(const V&a,const V&b){V r;FOR r.v[i]=_mm512_andnot_si512(b.v[i],a.v[i]);return r;} // a & ~b
static inline V rr(const V&a,int s){V r;FOR r.v[i]=_mm512_and_si512(VM,_mm512_or_si512(srl(a.v[i],s),sll(a.v[i],W-s)));return r;} // bit x <- bit x+s
static inline V rl(const V&a,int s){V r;FOR r.v[i]=_mm512_and_si512(VM,_mm512_or_si512(sll(a.v[i],s),srl(a.v[i],W-s)));return r;} // bit x <- bit x-s
// row y <- row y-s  (0<=s<=8). previous-of-block-0 is the last L rows of the cyclic list
static inline V down(const V&a,int s){ if(!s) return a; V r; __m512i prev; 
  prev=(K>1)?perm2(a.v[K-2],IWRAP,a.v[K-1]):perm2(a.v[0],IWRAP,a.v[0]);
  FOR { __m512i p=i?a.v[i-1]:prev; r.v[i]=perm2(p,IDN[s],a.v[i]); } 
  r.v[K-1]=_mm512_and_si512(r.v[K-1],LASTMASK); return r; }
// row y <- row y+1
static inline V up1(const V&a){ V r; FOR { if(i<K-1) r.v[i]=perm2(a.v[i],IUP[1],a.v[i+1]); } 
  r.v[K-1]=perm2(a.v[K-1],IWUP,a.v[0]); r.v[K-1]=_mm512_and_si512(r.v[K-1],LASTMASK); return r; }
static inline bool nz(const V&a){ __m512i o=a.v[0]; for(int i=1;i<K;i++)o=_mm512_or_si512(o,a.v[i]); return nzmask(o)!=0; }
static inline int area(const V&a){ __m512i s=vpc(a.v[0]); for(int i=1;i<K;i++)s=_mm512_add_epi32(s,vpc(a.v[i])); return hsum(s);} 
static inline bool first(const V&a,int&x,int&y){ FOR { unsigned m=nzmask(a.v[i]); if(m){ int l=__builtin_ctz(m); alignas(64) R t[L]; _mm512_store_si512(t,a.v[i]); y=i*L+l; x=__builtin_ctzll((u64)t[l]); return true; } } return false; }
static inline bool bit(const V&a,int x,int y){ const R*p=(const R*)&a; return (p[y]>>x)&1; }
static int cnt[N+2]; static int cnt0[N+2]; static u64 nodes=0,sols=0,hits=0; static int wantprint=0; static u64 maxsol=0;
struct Pl{int x,y,k;}; static Pl st[N*N+5]; static int sp=0;
static void show(){ printf("SOL"); for(int i=0;i<sp;i++) printf(" %d,%d,%d",st[i].x,st[i].y,st[i].k); printf("\n"); fflush(stdout);}
static V sqm[N+1][WW]; // unused rows version
static R rowmask[N+1][WW];
static u64 zk1[N+1][WW][HH], zk2[N+1][WW][HH], zc1[N+1][N+2], zc2[N+1][N+2];
static inline void clearsq(V&F,int x,int y,int k){ R m=~rowmask[k][x]; R*p=(R*)&F; for(int j=0;j<k;j++){int yy=y+j; if(yy>=H)yy-=H; p[yy]&=m;} }
static inline void place(V&F,int x,int y,int k){ clearsq(F,x,y,k); if(TWIST){ int x2=x+T; if(x2>=W)x2-=W; int y2=T-y-k; if(y2<0)y2+=H; clearsq(F,x2,y2,k);} }
static inline void keyof(int x,int y,int k,u64&a,u64&b){ a=zk1[k][x][y]; b=zk2[k][x][y]; if(TWIST){ int x2=x+T; if(x2>=W)x2-=W; int y2=T-y-k; if(y2<0)y2+=H; a^=zk1[k][x2][y2]; b^=zk2[k][x2][y2]; } }
struct Ent{u64 key; u64 val;}; static Ent*tab=0; static u64 tmask=0; // val = number of completions (only complete subtrees are stored)
struct Opt{uint8_t x,y,k;};
static u64 rs=88172645463325252ull; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
#ifdef DIVE
static double est=0,wgt=1,evw=0;
#endif

static u64 evals=0;
struct An{V P[N+1],Q[N+1][4],g1[4],g2[4],g3[4],g4[4],nl,fd;};
// returns false if the position is certainly dead
static inline bool analyse(const V&F,An&A){
  evals++;
  A.P[1]=F; for(int k=2;k<=N;k++){ V a=band(A.P[k-1],rr(A.P[k-1],1)); A.P[k]=band(a,up1(a)); }
  int need=0,need1=0; for(int k=N;k>=2;k--) if(cnt[k]){ need+=cnt[k]*k*k; need1+=cnt[k]*k; V D=A.P[k]; int have=1; 
      while(have<k){int s=min(have,k-have); D=bor(D,down(D,s)); have+=s;} V E=D; have=1; while(have<k){int s=min(have,k-have); D=bor(D,rl(D,s)); have+=s;}
      int a=area(D); if(TWIST)a/=2; if(a<need) return false;
#ifdef ROWB
      if(k>=ROWB){ // in every row, squares of size >= k are disjoint intervals: greedy count, rows cut at a cell no such square can cover
        __m512i tot=_mm512_setzero_si512(); const __m512i one=set1(1),vW=set1(W);
        FOR { __m512i z=_mm512_andnot_si512(D.v[i],VM); // cells not covered
              __m512i full=_mm512_cmpeq_epi32_mask(z,_mm512_setzero_si512())?z:z; (void)full;
              __mmask16 isfull=_mm512_testn_epi32_mask(z,z);
              __m512i low=_mm512_and_si512(z,_mm512_sub_epi32(_mm512_setzero_si512(),z)); __m512i r=_mm512_popcnt_epi32(_mm512_sub_epi32(low,one)); r=_mm512_maskz_mov_epi32((__mmask16)~isfull,r);
              __m512i e=E.v[i]; e=_mm512_and_si512(VM,_mm512_or_si512(_mm512_srlv_epi32(e,r),_mm512_sllv_epi32(e,_mm512_sub_epi32(vW,r))));
              __m512i c=_mm512_setzero_si512(); int lim=W/k; for(int t=0;t<lim;t++){ __mmask16 nzm=_mm512_test_epi32_mask(e,e); c=_mm512_mask_add_epi32(c,nzm,c,one); __m512i lo=_mm512_and_si512(e,_mm512_sub_epi32(_mm512_setzero_si512(),e)); e=_mm512_and_si512(e,_mm512_sub_epi32(_mm512_setzero_si512(),_mm512_slli_epi32(lo,k))); }
              c=_mm512_mask_mov_epi32(c,(__mmask16)(isfull&nzmask(D.v[i])),set1(W/k)); tot=_mm512_add_epi32(tot,c); }
        if(hsum(tot)<need1) return false; }
#endif
      }
  V nl=bandn(F,rl(F,1)), nr=bandn(F,rr(F,1)); V fd=down(F,1), fu=up1(F); A.nl=nl; A.fd=fd;
  V C[4]={bandn(nl,fd),bandn(nr,fd),bandn(nl,fu),bandn(nr,fu)}; memset(A.g1,0,sizeof(V)*16);
  for(int k=1;k<=N;k++) if(cnt[k]){ int s=k-1; A.Q[k][0]=A.P[k]; A.Q[k][1]=s?rl(A.P[k],s):A.P[k]; A.Q[k][2]=down(A.P[k],s); A.Q[k][3]=s?rl(A.Q[k][2],s):A.Q[k][2];
    for(int o=0;o<4;o++) FOR { __m512i q=_mm512_and_si512(C[o].v[i],A.Q[k][o].v[i]); A.g4[o].v[i]=_mm512_or_si512(A.g4[o].v[i],_mm512_and_si512(A.g3[o].v[i],q)); A.g3[o].v[i]=_mm512_or_si512(A.g3[o].v[i],_mm512_and_si512(A.g2[o].v[i],q)); A.g2[o].v[i]=_mm512_or_si512(A.g2[o].v[i],_mm512_and_si512(A.g1[o].v[i],q)); A.g1[o].v[i]=_mm512_or_si512(A.g1[o].v[i],q); } }
  V dead; memset(&dead,0,sizeof dead); for(int o=0;o<4;o++) dead=bor(dead,bandn(C[o],A.g1[o]));
  return !nz(dead);
}
#ifndef STRONG
#define STRONG 12
#endif
static int strongdepth=STRONG;
static inline int options(const An&A,int o,int bx,int by,Opt*op){ int no=0; for(int k=N;k>=1;k--) if(cnt[k]){ int ax=(o&1)?bx-(k-1):bx, ay=(o&2)?by-(k-1):by; if(ax<0)ax+=W; if(ay<0)ay+=H; if(bit(A.P[k],ax,ay)) op[no++]={(uint8_t)ax,(uint8_t)ay,(uint8_t)k}; } return no; }
static u64 rec(const V&F){
  nodes++;
#ifdef DIVE
  est+=wgt;
#endif
  if(!nz(F)){ sols++; if(wantprint>0){wantprint--;show();} if(maxsol&&sols>=maxsol){printf("stopped after %llu solutions, nodes=%llu\n",(unsigned long long)sols,(unsigned long long)nodes); exit(0);} return 1; }
  An A; 
#ifdef DIVE
  double ev0=evals; bool okk=analyse(F,A); evw+=wgt*(evals-ev0); if(!okk) return 0;
#else
  if(!analyse(F,A)) return 0;
#endif
  Opt op[N*N*N+4]; int no=0; V Z[4]; int bo=-1,bx=0,by=0; int lev=0;
  for(lev=1;lev<=4;lev++){ V a; memset(&a,0,sizeof a); for(int o=0;o<4;o++){ Z[o]=lev==1?bandn(A.g1[o],A.g2[o]):lev==2?bandn(A.g2[o],A.g3[o]):lev==3?bandn(A.g3[o],A.g4[o]):A.g4[o]; a=bor(a,Z[o]); } if(nz(a)) break; }
  if(lev<=4){
    if(lev>1 && sp<strongdepth){ // try every option of every corner one step ahead; keep the corner with fewest survivors
      int bs=1000; Opt bestop[N+1]; An*B=(An*)alloca(sizeof(An)+64); B=(An*)(((uintptr_t)B+63)&~(uintptr_t)63);
#ifdef DIVE
      double e0=evals;
#endif
      for(int l2=lev;l2<=4&&bs>1;l2++) for(int o=0;o<4&&bs>1;o++){ V z=l2==1?bandn(A.g1[o],A.g2[o]):l2==2?bandn(A.g2[o],A.g3[o]):l2==3?bandn(A.g3[o],A.g4[o]):A.g4[o]; const R*zp=(const R*)&z; for(int y=0;y<H&&bs>1;y++){ R r=zp[y]; while(r&&bs>1){ int x=__builtin_ctzll((u64)r); r&=r-1; Opt o2[N+1]; int m=options(A,o,x,y,o2); int sv=0; Opt keep[N+1]; 
           for(int t=0;t<m&&sv<bs;t++){ V G=F; int k=o2[t].k; place(G,o2[t].x,o2[t].y,k); cnt[k]--; if(!nz(G)||analyse(G,*B)) keep[sv++]=o2[t]; cnt[k]++; }
           if(sv<bs){ bs=sv; for(int t=0;t<sv;t++) bestop[t]=keep[t]; } } } }
#ifdef DIVE
      evw+=wgt*(evals-e0);
#endif
      no=bs; for(int t=0;t<no;t++) op[t]=bestop[t]; 
    } else {
      for(int k=N;k>=2;k--) if(cnt[k]){ V Y[4],a; memset(&a,0,sizeof a); for(int o=0;o<4;o++){ Y[o]=bandn(Z[o],A.Q[k][o]); a=bor(a,Y[o]); } if(nz(a)) for(int o=0;o<4;o++) Z[o]=Y[o]; }
      for(int o=0;o<4&&bo<0;o++) if(first(Z[o],bx,by)) bo=o;
      no=options(A,bo,bx,by,op); }
  } else {
    if(!first(A.nl,bx,by)) if(!first(bandn(F,A.fd),bx,by)) first(F,bx,by);
    for(int k=N;k>=1;k--) if(cnt[k]) for(int i=0;i<k;i++)for(int j=0;j<k;j++){ int ax=(bx-i+W)%W, ay=(by-j+H)%H; if(bit(A.P[k],ax,ay)) op[no++]={(uint8_t)ax,(uint8_t)ay,(uint8_t)k}; }
  }
#ifdef DIVE
  if(no==0) return 0; { int t=rnd()%no; double w0=wgt; wgt*=no; V G=F; int k=op[t].k; place(G,op[t].x,op[t].y,k); cnt[k]--; st[sp++]={op[t].x,op[t].y,k}; rec(G); sp--; cnt[k]++; wgt=w0; return 0; }
#endif
  u64 total=0; for(int t=0;t<no;t++){ V G=F; int k=op[t].k; place(G,op[t].x,op[t].y,k); cnt[k]--; st[sp++]={op[t].x,op[t].y,k}; total+=rec(G); sp--; cnt[k]++; }
  return total;
}
static void init(){
  VM=set1(M); alignas(64) R t[L]; 
  for(int s=0;s<=8;s++){ for(int l=0;l<L;l++) t[l]= (l-s>=0)? (R)(L+l-s) : (R)(l-s+L); IDN[s]=_mm512_load_si512(t); } // perm2(prev, idx, cur): idx<L -> prev, >=L -> cur
  for(int s=0;s<=8;s++){ for(int l=0;l<L;l++) t[l]=(R)(l+s); IUP[s]=_mm512_load_si512(t);} // perm2(cur, idx, next)
  // IWRAP: last L rows of the cyclic list, from blocks K-2 (0..L-1) and K-1 (L..2L-1): row H-L+l = (K-1)*L+TAIL-L+l -> index in concatenation = TAIL+l
  for(int l=0;l<L;l++) t[l]=(R)(TAIL+l); IWRAP=_mm512_load_si512(t);
  // IWUP: last block row l -> l+1 inside block, or row 0 of block 0 when l=TAIL-1
  for(int l=0;l<L;l++) t[l]=(R)(l==TAIL-1?L:l+1<L?l+1:l); IWUP=_mm512_load_si512(t);
  for(int l=0;l<L;l++) t[l]=l<TAIL?~(R)0:0; LASTMASK=_mm512_load_si512(t);
  for(int k=1;k<=N;k++)for(int x=0;x<W;x++){ R m=0; for(int i=0;i<k;i++) m|=(R)1<<((x+i)%W); rowmask[k][x]=m; }
  static u64 c1[WW][HH],c2[WW][HH]; u64 s0=rs; rs=0x9E3779B97F4A7C15ull; for(int x=0;x<W;x++)for(int y=0;y<H;y++){ for(int j=0;j<3;j++)rnd(); c1[x][y]=rnd()*0xD6E8FEB86659FD93ull; for(int j=0;j<3;j++)rnd(); c2[x][y]=rnd()*0xA0761D6478BD642Full; }
  for(int k=1;k<=N;k++)for(int c=0;c<=N;c++){ rnd();rnd(); zc1[k][c]=rnd()*0xE7037ED1A0B428DBull; rnd();rnd(); zc2[k][c]=rnd()*0x8EBC6AF09C88C6E3ull; }
  for(int k=1;k<=N;k++)for(int x=0;x<W;x++)for(int y=0;y<H;y++){ u64 a=0,b=0; for(int i=0;i<k;i++)for(int j=0;j<k;j++){ a^=c1[(x+i)%W][(y+j)%H]; b^=c2[(x+i)%W][(y+j)%H]; } zk1[k][x][y]=a; zk2[k][x][y]=b; }
  rs=s0;
}
int main(int c,char**v){
  // args: part, parts, print, maxsol, log2table, dives, seed
  int part=c>1?atoi(v[1]):0,parts=c>2?atoi(v[2]):1; wantprint=c>3?atoi(v[3]):0; maxsol=c>4?atoll(v[4]):0; int lg=c>5?atoi(v[5]):0; int dives=c>6?atoi(v[6]):0; rs^=(c>7?atoi(v[7]):0)*1234567ull; if(!rs)rs=1;
  for(int i=1;i<=N;i++)cnt0[i]=i; if(getenv("STOCK")){ char*q=getenv("STOCK"); for(int i=1;i<=N;i++){cnt0[i]=strtol(q,&q,10); if(*q)q++;} } init(); if(lg){ u64 sz=1ull<<lg; tmask=sz-1; tab=(Ent*)aligned_alloc(64,(sz+4)*sizeof(Ent)); memset(tab,0,(sz+4)*sizeof(Ent)); }
  for(int i=1;i<=N;i++)cnt[i]=cnt0[i]; V F; memset(&F,0,sizeof F); R*p=(R*)&F; for(int y=0;y<H;y++)p[y]=M; if(MODE==0){ p[T]=0; for(int y=0;y<T;y++)p[y]&=~((R)1<<T);} if(MODE==1||MODE==2)p[T]=0;
  if(MODE==0){
#ifdef DIVE
    double s1=0,s2=0; for(int d=0;d<dives;d++){est=0;wgt=1;rec(F);s1+=est;s2+=est*est;} double m=s1/dives; printf("flat n=%d est nodes %.3e rel %.2f\n",N,m,sqrt((s2/dives-m*m)/dives)/m); return 0;
#endif
    u64 t=rec(F); printf("n=%d flat total=%llu /8=%llu nodes=%llu hits=%llu\n",N,(unsigned long long)t,(unsigned long long)t/8,(unsigned long long)nodes,(unsigned long long)hits); return 0; }
  if(MODE==3){ // the 1x1 is at (0,0); its four neighbours form a pinwheel (a right, b up, c left, d down); keep one of each rotation class
    int id=0; u64 q4=0; 
#ifdef DIVE
    double S1=0,S2=0; 
#endif
    for(int a=N;a>=2;a--)for(int b=N;b>=2;b--)for(int cc=N;cc>=2;cc--)for(int d=N;d>=2;d--){ int t[4]={a,b,cc,d}; bool rep=true; int period=4; for(int r=1;r<4;r++){ int cmp=0; for(int i=0;i<4&&!cmp;i++){ int z=t[(i+r)%4]; cmp=(z>t[i])-(z<t[i]); } if(cmp>0){rep=false;break;} if(cmp==0&&period==4) period=r; } if(!rep) continue;
      int use[N+1]={0}; for(int i=0;i<4;i++)use[t[i]]++; bool bad=false; for(int k=1;k<=N;k++) if(use[k]>cnt0[k]) bad=true; if(bad) continue;
      int me=id++; if(dives==0&&me%parts!=part) continue;
      V G=F; sp=0; int pos[5][3]={{0,0,1},{1,0,a},{(1-b+T)%T,1,b},{T-cc,(1-cc+T)%T,cc},{0,T-d,d}}; for(int i=1;i<=N;i++)cnt[i]=cnt0[i]; u64 h1=1,h2=1; bool clash=false;
      for(int i=0;i<5&&!clash;i++){ int x=pos[i][0],y=pos[i][1],k=pos[i][2]; for(int u=0;u<k;u++)for(int w=0;w<k;w++) if(!bit(G,(x+u)%W,(y+w)%H)) clash=true; if(clash)break; place(G,x,y,k); cnt[k]--; st[sp++]={x,y,k}; u64 A,B; keyof(x,y,k,A,B); h1^=A;h2^=B; } if(clash) continue; for(int k=1;k<=N;k++){h1^=zc1[k][cnt[k]];h2^=zc2[k][cnt[k]];}
#ifdef DIVE
      double s1=0,s2=0; for(int q=0;q<dives;q++){ est=0;wgt=1; rec(G); s1+=est; s2+=est*est; } double m=s1/dives; S1+=m; S2+=(s2/dives-m*m)/dives; continue;
#endif
      u64 n0=nodes; u64 z=rec(G); q4+=z*period; if(z){ printf("pinwheel %d %d %d %d: %llu tilings (period %d) nodes %llu\n",a,b,cc,d,(unsigned long long)z,period,(unsigned long long)(nodes-n0)); fflush(stdout);} 
      if(c>8&&nodes-n0>0){ printf("done %d (%d %d %d %d) nodes %llu hits %llu\n",me,a,b,cc,d,(unsigned long long)(nodes-n0),(unsigned long long)hits); fflush(stdout);} }
#ifdef DIVE
    printf("wreath n=%d classes %d est nodes %.4e +- %.1e  evals %.4e actual %llu\n",N,id,S1,sqrt(S2),evw/dives,(unsigned long long)nodes); return 0;
#endif
    printf("n=%d wreath part %d/%d: 4 x classes = %llu nodes=%llu evals=%llu (of %d pinwheels)\n",N,part,parts,(unsigned long long)q4,(unsigned long long)nodes,(unsigned long long)evals,id); return 0; }
  // tube, ribbon, Klein: the 1x1 in column 0, row y (upper half only), neighbours in an "R extends up" pinwheel (a mirror gives the other hand)
  u64 all2=0; int ymid=(T-1)/2; int id=0;
#ifdef DIVE
  double S1=0,S2=0;
#endif
  for(int y=0;y<=ymid;y++){ u64 zy=0,n0=nodes,e0=evals; for(int a=N;a>=2;a--)for(int b=N;b>=2;b--)for(int cc=N;cc>=2;cc--)for(int d=N;d>=2;d--){
      int t[4]={a,b,cc,d}; int use[N+1]={0}; for(int i=0;i<4;i++)use[t[i]]++; bool bad=false; for(int k=1;k<=N;k++) if(use[k]>cnt0[k]) bad=true; if(bad) continue;
      if((MODE==1||MODE==2) && (y+a>T||y+1+b>T||y+1-cc<0||y-d<0)) continue;
      int me=id++; if(dives==0&&me%parts!=part) continue;
      V G=F; sp=0; int pos[5][3]={{0,y,1},{1,y,a},{(1-b+W)%W,(y+1)%H,b},{W-cc,(y+1-cc+H)%H,cc},{0,(y-d+H)%H,d}}; for(int i=1;i<=N;i++)cnt[i]=cnt0[i]; bool clash=false;
      for(int i=0;i<5&&!clash;i++){ int x=pos[i][0],yy=pos[i][1],k=pos[i][2]; for(int u=0;u<k;u++)for(int w=0;w<k;w++) if(!bit(G,(x+u)%W,(yy+w)%H)) clash=true; if(clash)break; place(G,x,yy,k); cnt[k]--; st[sp++]={x,yy,k}; } if(clash) continue;
#ifdef DIVE
      double s1=0,s2=0; for(int q=0;q<dives;q++){ est=0;wgt=1; rec(G); s1+=est; s2+=est*est; } double m=s1/dives; S1+=m; S2+=(s2/dives-m*m)/dives; continue;
#endif
      zy+=rec(G); }
    all2+=(2*y+1==T)?zy:2*zy;
    if(dives==0){ printf("n=%d mode %d row %d: %llu nodes=%llu evals=%llu\n",N,MODE,y,(unsigned long long)zy,(unsigned long long)(nodes-n0),(unsigned long long)(evals-e0)); fflush(stdout);} }
#ifdef DIVE
  printf("mode %d n=%d roots %d est nodes %.3e +- %.1e evals %.3e\n",MODE,N,id,S1,sqrt(S2),evw/dives); return 0;
#endif
  printf("n=%d mode %d part %d/%d 2 x classes=%llu nodes=%llu evals=%llu\n",N,MODE,part,parts,(unsigned long long)all2,(unsigned long long)nodes,(unsigned long long)evals);
}
