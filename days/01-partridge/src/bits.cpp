// Second engine: bitmap search on any surface obtained by gluing edges of a T x T sheet.
// Compile with -DN=n -DMODE=0..4 : 0 flat, 1 tube (cylinder), 2 ribbon (Moebius), 3 wreath (torus), 4 Klein bottle.
// -DMODE=5: only wreath tilings that look the same after a half turn. This is the program for n = 8:
//   g++ -O3 -march=native -DN=8 -DMODE=5 -o half8 bits.cpp && ./half8
// Always branches on the corner cell with the fewest possible squares; prunes with an area bound.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <algorithm>
using namespace std;
typedef uint64_t u64;
#ifndef N
#define N 6
#endif
#ifndef MODE
#define MODE 3
#endif
const int T=N*(N+1)/2;
const bool TWIST=(MODE==2||MODE==4);
const bool HALF=(MODE==5); // wreath tilings that look the same after a half turn
const int W = MODE==0?T+1:(TWIST?2*T:T);
const int H = (MODE==3||MODE==4||MODE==5)?T:T+1;
#if (MODE==2||MODE==4)
#define WW (N*(N+1))
#else
#define WW (N*(N+1)/2+1)
#endif
#if WW>64
typedef unsigned __int128 R;
#elif WW>32
typedef uint64_t R;
#else
typedef uint32_t R;
#endif
static const R ONE=1;
static const R M = (W==(int)(8*sizeof(R)))?~(R)0:((ONE<<W)-1);
static inline int pc(R v){ if(sizeof(R)==16) return __builtin_popcountll((u64)v)+__builtin_popcountll((u64)((unsigned __int128)v>>64)); return __builtin_popcountll((u64)v);}
static inline int ctz(R v){ if(sizeof(R)==16){ u64 l=(u64)v; if(l) return __builtin_ctzll(l); return 64+__builtin_ctzll((u64)((unsigned __int128)v>>64)); } return __builtin_ctzll((u64)v);}
static inline R rr(R v,int s){ return s?(((v>>s)|(v<<(W-s)))&M):v; }  // bit x <- bit x+s
static inline R rl(R v,int s){ return s?(((v<<s)|(v>>(W-s)))&M):v; }  // bit x <- bit x-s
static int cnt[N+2]; static u64 nodes=0,sols=0; static int wantprint=0; static u64 maxsol=0;
struct Pl{int x,y,k;}; static Pl st[N*N+5]; static int sp=0;
static void show(){ printf("SOL"); for(int i=0;i<sp;i++) printf(" %d,%d,%d",st[i].x,st[i].y,st[i].k); printf("\n"); fflush(stdout);}
static inline void clearsq(R*F,int x,int y,int k){ R m=rl(((ONE<<k)-1),x); for(int j=0;j<k;j++){int yy=y+j; if(yy>=H)yy-=H; F[yy]&=~m;} }
static inline void place(R*F,int x,int y,int k){ clearsq(F,x,y,k); if(TWIST){ int x2=(x+T)%W; int y2=((T-y-k)%H+H)%H; clearsq(F,x2,y2,k);} if(HALF){ clearsq(F,((1-x-k)%T+T)%T,((1-y-k)%T+T)%T,k);} }
struct Opt{uint8_t x,y,k;};
static void rec(const R*F){
  nodes++;
  alignas(64) R P[N+1][H+1];
  for(int y=0;y<H;y++)P[1][y]=F[y]; P[1][H]=F[0];
  R any=0; for(int y=0;y<H;y++) any|=F[y];
  if(!any){ sols++; if(wantprint>0){wantprint--;show();} if(maxsol&&sols>=maxsol){printf("stopped after %llu solutions, nodes=%llu\n",(unsigned long long)sols,(unsigned long long)nodes); exit(0);} return; }
  for(int k=2;k<=N;k++){ for(int y=0;y<H;y++){ R a=P[k-1][y]&P[k-1][y+1]; P[k][y]=a&rr(a,1);} P[k][H]=P[k][0]; }
  // area bound: cells that only squares of size < k can cover
  { alignas(64) R U[H]; for(int y=0;y<H;y++)U[y]=0; int stock=0; for(int k=1;k<=N;k++) stock+=cnt[k]*k*k; 
    for(int k=N;k>=1;k--){ if(cnt[k]){ alignas(64) R D[H]; for(int y=0;y<H;y++){R v=P[k][y]; int have=1; while(have<k){int s=min(have,k-have); v|=rl(v,s); have+=s;} D[y]=v;}
          int have=1; while(have<k){int s=min(have,k-have); alignas(64) R E[H]; for(int y=0;y<H;y++)E[y]=D[y]; for(int y=0;y<s;y++)D[y]|=E[y-s+H]; for(int y=s;y<H;y++)D[y]|=E[y-s]; have+=s;}
          for(int y=0;y<H;y++)U[y]|=D[y]; }
        stock-=cnt[k]*k*k; int c=0; for(int y=0;y<H;y++) c+=pc(F[y]&~U[y]); if(TWIST||HALF)c/=2; if(c>stock) return; } }
  // corner cells, four orientations; bit-sliced count of options
  alignas(64) R C[4][H],g1[4][H],g2[4][H],g3[4][H],g4[4][H];
  for(int y=0;y<H;y++){ R f=F[y],dn=~F[y?y-1:H-1],up=~F[y+1<H?y+1:0],lf=~rl(f,1),rt=~rr(f,1); C[0][y]=f&lf&dn&M; C[1][y]=f&rt&dn&M; C[2][y]=f&lf&up&M; C[3][y]=f&rt&up&M; }
  memset(g1,0,sizeof g1);memset(g2,0,sizeof g2);memset(g3,0,sizeof g3);memset(g4,0,sizeof g4);
  for(int k=1;k<=N;k++) if(cnt[k]){ alignas(64) R S[H]; int s=k-1; for(int y=0;y<s;y++)S[y]=P[k][y-s+H]; for(int y=s;y<H;y++)S[y]=P[k][y-s];
    #define STEP(o,EXPR) for(int y=0;y<H;y++){ R q=C[o][y]&(EXPR); g4[o][y]|=g3[o][y]&q; g3[o][y]|=g2[o][y]&q; g2[o][y]|=g1[o][y]&q; g1[o][y]|=q; }
    STEP(0,P[k][y]) STEP(1,rl(P[k][y],s)) STEP(2,S[y]) STEP(3,rl(S[y],s)) }
  R dead=0,c1=0,c2=0,c3=0,c4=0; for(int o=0;o<4;o++)for(int y=0;y<H;y++){ dead|=C[o][y]&~g1[o][y]; c1|=g1[o][y]&~g2[o][y]; c2|=g2[o][y]&~g3[o][y]; c3|=g3[o][y]&~g4[o][y]; c4|=g4[o][y]; }
  if(dead) return;
  Opt op[N*N*N+4]; int no=0; 
  if(c1||c2||c3||c4){ int bo=-1,by=0,bx=0; int lev=c1?1:c2?2:c3?3:4;
    for(int o=0;o<4&&bo<0;o++)for(int y=0;y<H;y++){ R q= lev==1?g1[o][y]&~g2[o][y]:lev==2?g2[o][y]&~g3[o][y]:lev==3?g3[o][y]&~g4[o][y]:g4[o][y]; if(q){bo=o;by=y;bx=ctz(q);break;} }
    for(int k=N;k>=1;k--) if(cnt[k]){ int ax=(bo&1)?(bx-(k-1)+W)%W:bx, ay=(bo&2)?(by-(k-1)+H)%H:by; if((P[k][ay]>>ax)&1) op[no++]={(uint8_t)ax,(uint8_t)ay,(uint8_t)k}; }
  } else { // no corner: take a free cell next to a filled one (or any free cell) and try every square covering it
    int by=-1,bx=0; for(int y=0;y<H&&by<0;y++){ R q=F[y]&(~rl(F[y],1))&M; if(q){by=y;bx=ctz(q);} }
    for(int y=0;y<H&&by<0;y++){ R q=F[y]&~F[y?y-1:H-1]; if(q){by=y;bx=ctz(q);} }
    for(int y=0;y<H&&by<0;y++){ if(F[y]){by=y;bx=ctz(F[y]);} }
    for(int k=N;k>=1;k--) if(cnt[k]) for(int i=0;i<k;i++)for(int j=0;j<k;j++){ int ax=(bx-i+W)%W, ay=(by-j+H)%H; if((P[k][ay]>>ax)&1) op[no++]={(uint8_t)ax,(uint8_t)ay,(uint8_t)k}; }
  }
  for(int t=0;t<no;t++){ alignas(64) R G[H]; memcpy(G,F,sizeof(R)*H); int k=op[t].k; place(G,op[t].x,op[t].y,k); cnt[k]--; st[sp++]={op[t].x,op[t].y,k}; rec(G); sp--; cnt[k]++; }
}
int main(int c,char**v){
  // args: first 1x1 row, last 1x1 row (+1), number to print, stop after
  int y0=c>1?atoi(v[1]):0,y1=c>2?atoi(v[2]):T; wantprint=c>3?atoi(v[3]):0; maxsol=c>4?atoll(v[4]):0;
  for(int i=1;i<=N;i++)cnt[i]=i; alignas(64) R F[H]; for(int y=0;y<H;y++)F[y]=M; 
  if(MODE==0){ F[T]=0; for(int y=0;y<T;y++)F[y]&=~(ONE<<T);} if(MODE==1||MODE==2) F[T]=0;
  const char*nm[]={"flat","tube","ribbon","wreath","klein"};
  if(MODE==0){ rec(F); printf("n=%d %s total=%llu /8=%llu rem %llu nodes=%llu\n",N,nm[MODE],(unsigned long long)sols,(unsigned long long)sols/8,(unsigned long long)sols%8,(unsigned long long)nodes); return 0; }
  if(y1>T)y1=T; if(MODE==3){y0=0;y1=1;}
  if(HALF){ // 1,3,5,7 sit on the four fixed points of the half turn; every other square comes with its partner
    int pos[3][2]={{T/2,0},{0,T/2},{T/2,T/2}}; int sz[3]={3,5,7}; int nodd=(N+1)/2-1; int perm[3]={0,1,2};
    if(T%2||nodd>3){ printf("n=%d: half-turn symmetry impossible\n",N); return 0; }
    do{ // which fixed point gets 3, 5, 7
      if(nodd<3){ bool ok=true; for(int i=nodd;i<2;i++) if(perm[i]>perm[i+1]) ok=false; if(!ok) continue; }
      alignas(64) R G[H]; memcpy(G,F,sizeof G); sp=0; int full[N+2]; for(int i=1;i<=N;i++) full[i]=i; clearsq(G,0,0,1); st[sp++]={0,0,1}; full[1]=0; bool bad=false;
      for(int i=0;i<nodd;i++){ int k=sz[i]; int x=((pos[perm[i]][0]-(k-1)/2)%T+T)%T,y=((pos[perm[i]][1]-(k-1)/2)%T+T)%T; for(int a=0;a<k&&!bad;a++)for(int b=0;b<k;b++) if(!((G[(y+b)%T]>>((x+a)%T))&1)){bad=true;break;} if(bad)break; clearsq(G,x,y,k); st[sp++]={x,y,k}; full[k]--; }
      if(bad) continue; for(int i=1;i<=N;i++){ if(full[i]&1){printf("parity\n");return 1;} cnt[i]=full[i]/2; }
      u64 s0=sols,n0=nodes; rec(G); printf("n=%d half-turn wreath: 3,5,7 at points",N); for(int i=0;i<nodd;i++)printf(" (%d,%d)",pos[perm[i]][0],pos[perm[i]][1]); printf(": %llu tilings nodes=%llu\n",(unsigned long long)(sols-s0),(unsigned long long)(nodes-n0)); fflush(stdout);
    }while(next_permutation(perm,perm+3));
    printf("n=%d half-turn wreath total=%llu nodes=%llu\n",N,(unsigned long long)sols,(unsigned long long)nodes); return 0; }
  u64 tot=0; for(int y=y0;y<y1;y++){ u64 s0=sols,n0=nodes; alignas(64) R G[H]; memcpy(G,F,sizeof G); place(G,0,y,1); cnt[1]=0; st[sp++]={0,y,1}; rec(G); sp--; cnt[1]=1; printf("n=%d %s 1x1 at row %d: %llu tilings, nodes=%llu\n",N,nm[MODE],y,(unsigned long long)(sols-s0),(unsigned long long)(nodes-n0)); fflush(stdout); }
  printf("n=%d %s total (1x1 in fixed column) = %llu nodes=%llu\n",N,nm[MODE],(unsigned long long)sols,(unsigned long long)nodes);
}
