// The first and simplest fast engine. No vector instructions, no memory. Tube n=7 in a few seconds:
//   g++ -O3 -o plain plain_skyline.cpp && ./plain 7 cyl
// Counts partridge tilings of a T x T box (mode flat) or a T x T tube (mode cyl: left edge glued to right edge).
// Skyline depth-first search. Always fills the narrowest valley of the skyline, from its left corner.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std;
typedef uint64_t u64; typedef unsigned __int128 u128;
static int n,T; static bool cyl; static int cnt[32]; static u64 nodes=0; static u64 sols=0; static int wantprint=0;
static const int INF=200;
struct Ring{int ns; uint8_t w[40],h[40],x[40];};
struct Rec{int x,y,k;}; static Rec st[200]; static int sp=0;
static void show(){ printf("SOL"); for(int i=0;i<sp;i++) printf(" %d,%d,%d",st[i].x%T,st[i].y,st[i].k); printf("\n"); fflush(stdout);}
static inline bool prune(const Ring&r){
  // area that only squares of side <= s can cover must not exceed the area still in stock
  int A[40]; int V[40]; for(int i=0;i<=n;i++){A[i]=0;V[i]=0;}
  for(int i=0;i<r.ns;i++){ if(r.h[i]==INF) continue; int l=r.h[(i+r.ns-1)%r.ns], q=r.h[(i+1)%r.ns]; int g=T-r.h[i];
    if(g>0&&g<=n) V[g]+=g*r.w[i];
    int m=min(l,q); if(m>r.h[i]&&r.w[i]<=n){ int d=min(m,T)-r.h[i]; A[r.w[i]]+=d*r.w[i]; } }
  int a=0,v=0,s=0; for(int i=1;i<=n;i++){ a+=A[i]; v+=V[i]; s+=cnt[i]*i*i; if(a>s||v>s) return true; }
  return false;
}
static u64 rec(const Ring&r){
  nodes++;
  if(r.ns==1 || (r.ns==2 && r.h[0]==INF)){ // level everywhere
    int idx=r.ns-1; int h=r.h[idx]; if(h==T){ sols++; if(wantprint>0){wantprint--; show();} return 1; }
    if(r.ns==1){ u64 tot=0; for(int k=n;k>=1;k--) if(cnt[k]&&h+k<=T&&k<=T){ cnt[k]--; st[sp++]={r.x[0],h,k}; Ring q; 
        if(k==T){q.ns=1;q.w[0]=T;q.h[0]=h+k;q.x[0]=r.x[0];} else {q.ns=2;q.w[0]=k;q.h[0]=h+k;q.x[0]=r.x[0];q.w[1]=T-k;q.h[1]=h;q.x[1]=(r.x[0]+k)%T;}
        if(!prune(q)) tot+=(u64)k*rec(q); sp--; cnt[k]++; } return tot; }
  }
  // choose narrowest valley
  int best=-1,bw=1000,bd=0; for(int i=0;i<r.ns;i++){ if(r.h[i]==INF) continue; int l=r.h[(i+r.ns-1)%r.ns], q=r.h[(i+1)%r.ns]; if(l>r.h[i]&&q>r.h[i]){ int d=min(l,q)-r.h[i]; if(r.w[i]<bw||(r.w[i]==bw&&d>bd)){bw=r.w[i];best=i;bd=d;} } }
  int i=best; int w=r.w[i],h=r.h[i]; u64 tot=0; int li=(i+r.ns-1)%r.ns, ri=(i+1)%r.ns;
  for(int k=min(w,n);k>=1;k--){ if(!cnt[k]||h+k>T) continue; if(T-h-k==1) continue; if(w-k==1&&!cnt[1]) continue; if(w-k==1&&k==1) continue;
    cnt[k]--; st[sp++]={r.x[i],h,k};
    // build the new ring in linear order starting after li
    Ring q; q.ns=0; int nh=h+k; 
    auto push=[&](int W,int H,int X){ if(q.ns&&q.h[q.ns-1]==H){ q.w[q.ns-1]+=W; } else { q.w[q.ns]=W;q.h[q.ns]=H;q.x[q.ns]=X;q.ns++; } };
    push(r.w[li],r.h[li],r.x[li]);
    push(k,nh,r.x[i]);
    if(k<w) push(w-k,h,(r.x[i]+k)%T);
    for(int j=ri,c=0;c<r.ns-2;c++,j=(j+1)%r.ns) push(r.w[j],r.h[j],r.x[j]);
    // wrap merge
    if(q.ns>1&&q.h[q.ns-1]==q.h[0]){ q.w[0]+=q.w[q.ns-1]; q.x[0]=q.x[q.ns-1]; q.ns--; }
    if(cyl==false){ // rotate so that the wall is first
      int p=0; while(q.h[p]!=INF)p++; if(p){ Ring t; t.ns=q.ns; for(int j=0;j<q.ns;j++){t.w[j]=q.w[(p+j)%q.ns];t.h[j]=q.h[(p+j)%q.ns];t.x[j]=q.x[(p+j)%q.ns];} q=t; } }
    if(!prune(q)) tot+=rec(q);
    sp--; cnt[k]++; }
  return tot;
}
int main(int c,char**v){ n=atoi(v[1]); cyl=!strcmp(v[2],"cyl"); wantprint=c>3?atoi(v[3]):0; T=n*(n+1)/2; for(int i=1;i<=n;i++)cnt[i]=i; Ring r;
  if(cyl){r.ns=1;r.w[0]=T;r.h[0]=0;r.x[0]=0;} else {r.ns=2;r.w[0]=1;r.h[0]=INF;r.x[0]=T;r.w[1]=T;r.h[1]=0;r.x[1]=0;}
  u64 t=rec(r); printf("n=%d T=%d %s total=%llu /T=%llu rem %llu /8=%llu nodes=%llu leaves=%llu\n",n,T,v[2],(unsigned long long)t,(unsigned long long)(t/T),(unsigned long long)(t%T),(unsigned long long)(t/8),(unsigned long long)nodes,(unsigned long long)sols); }
