// A second, separately written search for the ribbon (MODE 2) and the wreath (MODE 3). One 64-bit integer per row, no vector code.
// How it differs from corners.cpp:
//  * the four neighbours of the 1x1 are placed as the mirror-image pinwheel;
//  * for every inner corner of the free region it measures directly how big a square fits there;
//  * it gives up by counting corners, not areas: a square has only one lower-left corner, so two corners of the same kind
//    need two different squares. If more corners have room for "size s or smaller" than there are such squares left, stop.
//
//   g++ -O3 -march=native -DN=7 -DMODE=3 -o second3 second.cpp && ./second3 [part parts]
//   testing: -DTT=16 and the environment variable STOCK=1,0,3,2,3,2,1 (how many squares of each size)
//
// The ribbon is searched on its unrolled double copy: width 2T, height T, where (x, y) and (x+T, T-1-y) are the same cell.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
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
enum{ T=TT, W=(MODE==2?2*TT:TT), H=(MODE==2?TT+2:TT) };          // the ribbon gets two solid border rows
static const u64 M=(1ull<<W)-1, LOOK=(1ull<<T)-1;                  // on the ribbon, looking at one of the two copies is enough
static int stock0[N+1],stock[N+1]; static u64 nodes=0,sols=0; static unsigned NEED[2][N];
static inline int up(int y){ return y+1==H?0:y+1; } static inline int dn(int y){ return y?y-1:H-1; }
// a row holds its W cells (1 = free) and, further left, a second copy, so that windows never have to wrap round
static inline void wipe(u64*f,int x,int y,int k){ u64 m=((1ull<<k)-1)<<x; m=(m|(m>>W))&M; m=~(m|(m<<W)); for(int j=0;j<k;j++){ f[y]&=m; y=up(y); } }
static inline void put(u64*f,int x,int y,int k){ wipe(f,x,y,k); if(MODE==2) wipe(f,(x+T)%W,T-y-k,k); }
// size of the largest free square (at most N) that starts at cell (x,y) and goes right (or left if o&1) and up (or down if o&2)
static inline int room(const u64*f,int x,int y,int o){ int s=(o&1)?(x>=N-1?x-(N-1):x-(N-1)+W):x; unsigned acc=~0u; int k=0; const unsigned*need=NEED[o&1];
  while(k<N){ acc&=(unsigned)(f[y]>>s); if((acc&need[k])!=need[k]) break; k++; y=(o&2)?dn(y):up(y); } return k; }
#ifdef DIVE
static double est=0,wgt=1; static u64 rs=88172645463325252ull; static u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
#endif
static void rec(const u64*f,int ys){                                // ys: row where the scan starts (just below the newest square)
  nodes++;
#ifdef DIVE
  est+=wgt;
#endif
  int upto[N+1],kinds[N+1]; upto[0]=kinds[0]=0; for(int k=1;k<=N;k++){ upto[k]=upto[k-1]+stock[k]; kinds[k]=kinds[k-1]+(stock[k]>0); }
  if(!upto[N]){ sols++; return; }
  int few[4][N+1]; memset(few,0,sizeof few); int bo=-1,bx=0,by=0,br=0,bn=99;
  for(int i=0,y=ys;i<H;i++,y=up(y)){ u64 a=f[y],v=a&M; if(!v) continue; u64 l=v&~((v<<1)|(v>>(W-1)))&LOOK,r=v&~(a>>1)&LOOK; if(!(l|r)) continue;
    u64 d=~f[dn(y)],u=~f[up(y)]; u64 q[4]={l&d,r&d,l&u,r&u};
    for(int o=0;o<4;o++) for(u64 z=q[o];z;z&=z-1){ int x=__builtin_ctzll(z),m=room(f,x,y,o),c=kinds[m]; if(!c) return;   // nothing fits here
      few[o][m]++; if(c<bn||(c==bn&&m<br)){ bn=c; br=m; bo=o; bx=x; by=y; } } }
  if(MODE==3){ for(int o=0;o<4;o++){ int s=0; for(int k=1;k<=N;k++){ s+=few[o][k]; if(s>upto[k]) return; } } }
  else for(int o=0;o<2;o++){ int s=0; for(int k=1;k<=N;k++){ s+=few[o][k]+few[o+2][k]; if(s>2*upto[k]) return; } }   // two copies of every square
  struct Opt{ int x,y,k; } op[2*N*N]; int no=0;
  if(bo>=0){ for(int k=br;k>=1;k--) if(stock[k]) op[no++]={(bo&1)?(bx-k+1+W)%W:bx,(bo&2)?(by-k+1+H)%H:by,k}; }
  else {                                                            // no inner corner: a free cell with a covered cell on its left (or below it)
    int cx=-1,cy=0,side=0; for(int y=0;y<H&&cx<0;y++){ u64 v=f[y]&M,l=v&~((v<<1)|(v>>(W-1))); if(l){cx=__builtin_ctzll(l);cy=y;} }
    if(cx<0){ side=1; for(int y=0;y<H&&cx<0;y++){ u64 l=f[y]&~f[dn(y)]&M; if(l){cx=__builtin_ctzll(l);cy=y;} } }
    for(int k=N;k>=1;k--) if(stock[k]) for(int t=0;t<k;t++){ int x=side?(cx-t+W)%W:cx,y=side?cy:(cy-t+H)%H; if(room(f,x,y,0)>=k) op[no++]={x,y,k}; } }
#ifdef DIVE
  if(!no) return; { auto o=op[rnd()%no]; double w=wgt; wgt*=no; u64 g[H]; memcpy(g,f,sizeof g); put(g,o.x,o.y,o.k); stock[o.k]--; rec(g,dn(MODE==2&&o.x>=T?T-o.y-o.k:o.y)); stock[o.k]++; wgt=w; return; }
#endif
  for(int i=0;i<no;i++){ int x=op[i].x,y=op[i].y,k=op[i].k; u64 g[H]; memcpy(g,f,sizeof g); put(g,x,y,k); stock[k]--; rec(g,dn(MODE==2&&x>=T?T-y-k:y)); stock[k]++; }
}
int main(int argc,char**argv){
  int part=argc>1?atoi(argv[1]):0,parts=argc>2?atoi(argv[2]):1,dives=argc>3?atoi(argv[3]):0;
  for(int k=0;k<N;k++){ NEED[0][k]=(1u<<(k+1))-1; NEED[1][k]=((1u<<(k+1))-1)<<(N-1-k); }
  for(int k=1;k<=N;k++) stock0[k]=k; if(getenv("STOCK")){ char*q=getenv("STOCK"); for(int i=1;i<=N;i++){ stock0[i]=strtol(q,&q,10); if(*q)q++; } }
  u64 weighted=0; int id=0,used=0; double S=0,S2=0;
  // The 1x1 sits at column 0; on the wreath also at row 0, on the ribbon at row y0 of the lower half (turning the sheet over does the rest).
  for(int y0=0;y0<=(MODE==2?(T-1)/2:0);y0++) for(int a=2;a<=N;a++)for(int b=2;b<=N;b++)for(int c=2;c<=N;c++)for(int d=2;d<=N;d++){
    int t[4]={a,b,c,d},period=4; bool ok=true;
    if(MODE==3) for(int r=1;r<4&&ok;r++){ int cmp=0; for(int i=0;i<4&&!cmp;i++) cmp=t[(i+r)%4]-t[i]; if(cmp<0) ok=false; if(cmp==0&&period==4) period=r; } // quarter turns: keep one of four
    if(!ok) continue; for(int k=1;k<=N;k++) stock[k]=stock0[k]; stock[1]--; for(int i=0;i<4;i++) if(--stock[t[i]]<0) ok=false; if(!ok) continue;
    // right neighbour hangs down, lower neighbour sticks out to the left, left neighbour stands up, upper neighbour sticks out to the right
    int p[5][3]={{0,y0,1},{1,y0+1-a,a},{1-b,y0-b,b},{-c,y0,c},{0,y0+1,d}}; if(MODE==2) for(auto&q:p) if(q[1]<0||q[1]+q[2]>T) ok=false; if(!ok) continue;
    int me=id++; if(!dives&&me%parts!=part) continue;
    u64 f[H]; for(int y=0;y<H;y++) f[y]=(MODE==2&&y>=T)?0:(M|(M<<W));
    for(auto&q:p){ int x=(q[0]+W)%W,y=(q[1]+H)%H; for(int i=0;i<q[2];i++)for(int j=0;j<q[2];j++) if(!((f[(y+j)%H]>>((x+i)%W))&1)) ok=false; if(!ok) break; put(f,x,y,q[2]); }
    if(!ok) continue; used++;
#ifdef DIVE
    double s=0,s2=0; for(int q=0;q<dives;q++){ est=0;wgt=1; rec(f,0); s+=est; s2+=est*est; } double m=s/dives; S+=m; S2+=(s2/dives-m*m)/dives; continue;
#endif
    u64 z0=sols; rec(f,0); weighted+=(sols-z0)*(MODE==3?period:((2*y0+1==T)?1:2)); }
#ifdef DIVE
  printf("mode %d n=%d est nodes %.3e +- %.1e (%d roots) actual %llu\n",MODE,N,S,sqrt(S2),used,(unsigned long long)nodes); return 0;
#endif
  printf("second %s n=%d T=%d part %d/%d roots %d: %s x classes = %llu nodes=%llu\n",MODE==3?"wreath":"ribbon",N,T,part,parts,used,MODE==3?"4":"2",(unsigned long long)weighted,(unsigned long long)nodes);
}
