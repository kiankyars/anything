// flips.cpp : complete search for big boards (n <= 63), using the coin flips themselves to avoid doing the same work twice.
// Everything of rings2.cpp (line count, symmetry of the corners, cover count) plus
// (3) THE FLIP LEMMA. Take a square part of the board: rows r0..r0+s, columns c0..c0+s, and 1 <= x < s/2. The 8 squares on its four sides at
//     distance x from its corners fall into two classes A = {top x, right x, bottom s-x, left s-x}, B = {top s-x, right s-x, bottom x, left x}
//     that lie on the same 12 lines (rows, columns, diagonals), one queen of A and one of B on each line. If a dance contains all of B, and on each
//     of the four side lines there are also queens further out than x at both ends, then the four queens of B have their two hands along the sides,
//     so they are alone on those 12 lines, and replacing B by A gives another dance. Such a swap makes the board (read row by row) strictly
//     "earlier", so every dance can be changed by swaps into one that has no swappable B: a "normal" dance.
//     This program lists ALL NORMAL DANCES only (a branch is cut as soon as a swappable B is on the board).
//     Because the recipe (with its mirror images) is closed under such swaps (see proof.md), it is enough to check that every normal dance is in the recipe.
// usage: flips n [1: print the normal dances] [2: also undo all swaps and count everything, small n only]
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
using namespace std;
typedef uint64_t u32; typedef uint64_t u64; // u32 is kept as the name of the board masks, now 64 bits wide
static int n, NQ, D; // D=2n-1
static bool useW=true;
struct St { u32 q[4][128], f[4][128]; int nq; int empt; signed char slo[40]; };
// line families: 0 rows (idx i, bit j), 1 cols (idx j, bit i), 2 diag i+j (bit i), 3 diag i-j+n-1 (bit i)
static inline int L(int k,int i,int j){ return k==0?i:k==1?j:k==2?i+j:i-j+n-1; }
static inline int B(int k,int i,int j){ return k==0?j:i; }
static inline void cellOf(int k,int l,int b,int&i,int&j){ if(k==0){i=l;j=b;} else if(k==1){i=b;j=l;} else if(k==2){i=b;j=l-b;} else {i=b;j=i-(l-(n-1));} }
static bool isQ(const St&s,int i,int j){return s.q[0][i]>>j&1;}
static int mm, KM; static int covA[80]; // mm = n-1, KM = largest integer < mm/2
static inline int levS(int l){return min(l,2*mm-l);} static inline int levD(int l){int d=l-mm; return mm-(d<0?-d:d);}
// upper bound minus marks for every K ; false if some bound is violated
static bool slackOf(const St&s,int*sl){
  int eR=0,e=0,x=0; int c[80]; memset(c,0,sizeof(int)*(KM+2)); // c[K] : contributions valid from level K on
  for(int k=0;k<2;k++) for(int l=0;l<n;l++) if(!s.q[k][l]&&!s.f[k][l]) eR++;
  for(int k=2;k<4;k++) for(int l=0;l<D;l++){ int lev=k==2?levS(l):levD(l); int off=mm-lev; int t=__builtin_popcountll(s.q[k][l]);
    if(!t&&!s.f[k][l]){ e++; if(lev<=KM) c[lev]++; if(off<=KM) c[off]--; }
    else if(t>1){ x+=t-1; if(lev<=KM) c[lev]-=t-1; if(off<=KM) c[off]+=t-1; } }
  int rem=4-eR-e, xr=2-eR-x; if(rem<0||xr<0) return false;
  int run=rem+xr-2; for(int K=0;K<=KM;K++){ run+=c[K]; sl[K]=run; }
  for(int i=1;i<n-1;i++) for(u32 r=s.q[0][i];r;r&=r-1){ int j=__builtin_ctzll(r); if(j==0||j==n-1) continue; int p=min(i,mm-i),q=min(j,mm-j); if(p>q) swap(p,q);
    for(int K=q-p;K<p+q&&K<=KM;K++) sl[K]--; for(int K=mm-p-q;K<=KM;K++) sl[K]--; }
  for(int K=0;K<=KM;K++) if(sl[K]<0) return false; return true; }
// the five square parts used: the whole board and the four (n-1) x (n-1) corner parts
static const int SQ[5][3]={{0,0,0},{1,0,1},{1,1,1},{0,0,1},{0,1,1}};
static inline bool spans(u32 v,int lo,int hi){ return (v&((1ull<<lo)-1)) && (v>>(hi+1)); } // a queen before lo and one after hi
static bool swappableB(const St&s,int t,int x,bool B){ int r0=SQ[t][0],c0=SQ[t][1],S=mm-SQ[t][2];
  bool have = B ? isQ(s,r0,c0+S-x)&&isQ(s,r0+S-x,c0+S)&&isQ(s,r0+S,c0+x)&&isQ(s,r0+x,c0) : isQ(s,r0,c0+x)&&isQ(s,r0+x,c0+S)&&isQ(s,r0+S,c0+S-x)&&isQ(s,r0+S-x,c0);
  return have && spans(s.q[0][r0],c0+x,c0+S-x) && spans(s.q[0][r0+S],c0+x,c0+S-x) && spans(s.q[1][c0],r0+x,r0+S-x) && spans(s.q[1][c0+S],r0+x,r0+S-x); }
static bool hasSwap(const St&s){ for(int t=0;t<5;t++){ int S=mm-SQ[t][2]; for(int x=1;2*x<S;x++) if(swappableB(s,t,x,true)) return true; } return false; }
// Mirror images: with exactly the two top corners occupied, the bottom row's leftmost queen may be assumed at least as close to the left side as the
// rightmost one is to the right side (otherwise look at the mirror image); with one corner occupied the same for the far ends of row 0 and column 0.
// Swaps never change the outermost queens of a border line, so this goes together with looking at normal dances only.
static int PAT=0;
static inline void farEnd(u32 q,u32 f,int&lo,int&hi){ u32 a=q|f; if(!a){lo=hi=0;return;} hi=63-__builtin_clzll(a); lo=q?63-__builtin_clzll(q):__builtin_ctzll(a); } // range of the last queen's position
static bool wrongMirror(const St&s){ int lo,hi,lo2,hi2;
  if(PAT==3){ u32 q=s.q[0][mm],a=q|s.f[0][mm]; if(!q&&(s.empt<4||!a)) return false; /* the row could still stay empty */ farEnd(q,s.f[0][mm],lo,hi); int first=__builtin_ctzll(a); return first>mm-lo; } // leftmost >= first, right gap <= mm-lo
  if(PAT==1){ farEnd(s.q[0][0],s.f[0][0],lo,hi); farEnd(s.q[1][0],s.f[1][0],lo2,hi2); return hi<lo2; } // want: end of row 0 >= end of column 0
  return false; }
static u64 nodes=0; static vector<vector<u32>> sols; static u64 nsol=0;
static bool clearCell(St&s,int i,int j){ for(int k=0;k<4;k++) s.f[k][L(k,i,j)]&=~(1ull<<B(k,i,j)); return true; }
static bool isF(const St&s,int i,int j){return s.f[0][i]>>j&1;}
static void setQ(St&s,int i,int j){ for(int k=0;k<4;k++){int l=L(k,i,j);u32 b=1ull<<B(k,i,j); s.f[k][l]&=~b; s.q[k][l]|=b;} s.nq++; }
// full propagation to a fixpoint, whole rows at a time; returns false on a contradiction
static bool propagate(St&s){
  const u32 full=(1ull<<n)-1; u32 Dn[64],DL[64],DR[64],U[64],UL[64],UR[64],sat[64],uns[64],clr[64];
  for(;;){ bool ch=false;
    if(s.nq>NQ) return false;
    int emp=0; for(int k=0;k<4;k++){int m=k<2?n:D; for(int l=0;l<m;l++) emp+=!(s.q[k][l]|s.f[k][l]);}
    if(emp>4) return false; s.empt=emp; if(hasSwap(s)||wrongMirror(s)) return false;
    int sl[80]; if(!slackOf(s,sl)) return false;
    bool same=true; for(int K=0;K<=KM;K++) if(s.slo[K]!=sl[K]){ same=false; s.slo[K]=sl[K]; }
    if(!same){ // squares whose marks no longer fit under the bound
      int nz[82],n1[82]; nz[KM+1]=n1[KM+1]=KM+1; for(int K=KM;K>=0;K--){ nz[K]=sl[K]<1?K:nz[K+1]; n1[K]=sl[K]<2?K:n1[K+1]; }
      for(int i=1;i<n-1;i++) for(u32 r=s.f[0][i]&(full>>1)&~1ull;r;r&=r-1){ int j=__builtin_ctzll(r); int p=min(i,mm-i),q=min(j,mm-j); if(p>q) swap(p,q);
        int lo=q-p,hi=min(p+q,KM+1),lo2=mm-p-q; bool bad = lo<=KM&&nz[lo]<hi; if(!bad&&lo2<=KM) bad = nz[lo2]<=KM||n1[max(lo,lo2)]<=KM;
        if(bad){ clearCell(s,i,j); ch=true; } }
      if(ch) continue; }
    int freeTot=0; for(int i=0;i<n;i++) freeTot+=__builtin_popcountll(s.f[0][i]);
    if(s.nq+freeTot<NQ) return false;
    if(s.nq==NQ && freeTot){ for(int k=0;k<4;k++) memset(s.f[k],0,sizeof s.f[k]); continue; }
    if(emp==4){ // every uncovered line must be covered: a single free square there gets a queen
      for(int k=0;k<4;k++){int m=k<2?n:D; for(int l=0;l<m;l++) if(!s.q[k][l]&&s.f[k][l]&&!(s.f[k][l]&(s.f[k][l]-1))){int i,j;cellOf(k,l,__builtin_ctzll(s.f[k][l]),i,j);setQ(s,i,j);ch=true;}}
      if(ch) continue; }
    // which squares see a queen in each of the 8 directions, one machine word per row
    const u32*q=s.q[0],*f=s.f[0]; Dn[n-1]=DL[n-1]=DR[n-1]=0; for(int i=n-2;i>=0;i--){ Dn[i]=Dn[i+1]|q[i+1]; DL[i]=((DL[i+1]|q[i+1])<<1)&full; DR[i]=(DR[i+1]|q[i+1])>>1; }
    U[0]=UL[0]=UR[0]=0; bool any=false;
    for(int i=0;i<n;i++){ if(i){ U[i]=U[i-1]|q[i-1]; UL[i]=((UL[i-1]|q[i-1])<<1)&full; UR[i]=(UR[i-1]|q[i-1])>>1; }
      u32 le=0,ri=0; if(q[i]){ le=~((2ull<<__builtin_ctzll(q[i]))-1)&full; ri=(1ull<<(63-__builtin_clzll(q[i])))-1; }
      u32 c1=0,c2=0,c3=0; u32 M[8]={le,ri,U[i],Dn[i],UL[i],UR[i],DL[i],DR[i]}; for(int t=0;t<8;t++){ c3|=c2&M[t]; c2|=c1&M[t]; c1|=M[t]; }
      if(q[i]&c3) return false; sat[i]=q[i]&c2; uns[i]=q[i]&~c2; clr[i]=f[i]&c3; // a queen on such a square would have three hands
      if(sat[i]){ int lo=__builtin_ctzll(q[i]),hi=63-__builtin_clzll(q[i]); if(sat[i]>>lo&1) clr[i]|=f[i]&((1ull<<lo)-1); if(sat[i]>>hi&1) clr[i]|=f[i]&~((2ull<<hi)-1); } }
    // a queen with two hands forbids all free squares on her empty rays
    { u32 v=0,a=0,b=0; for(int i=0;i<n;i++){ clr[i]|=f[i]&((v&~Dn[i])|(a&~DR[i])|(b&~DL[i])); v=(v&~q[i])|sat[i]; a=(((a&~q[i])|sat[i])<<1)&full; b=((b&~q[i])|sat[i])>>1; } }
    { u32 v=0,a=0,b=0; for(int i=n-1;i>=0;i--){ clr[i]|=f[i]&((v&~U[i])|(a&~UR[i])|(b&~UL[i])); v=(v&~q[i])|sat[i]; a=(((a&~q[i])|sat[i])<<1)&full; b=((b&~q[i])|sat[i])>>1; } }
    for(int i=0;i<n;i++) if(clr[i]){ any=true; for(u32 r=clr[i];r;r&=r-1) clearCell(s,i,__builtin_ctzll(r)); }
    if(any) continue;
    // queens still missing a hand, one by one
    for(int i=0;i<n&&!ch;i++) for(u32 r=uns[i];r&&!ch;r&=r-1){ int j=__builtin_ctzll(r);
      int def=0; int pk[8],pl[8]; u32 pm[8]; int np=0;
      for(int k=0;k<4;k++){int l=L(k,i,j),b=B(k,i,j); u32 lo=(1ull<<b)-1, hi=~lo&~(1ull<<b);
        for(int t=0;t<2;t++){u32 m=t?hi:lo; if(s.q[k][l]&m) def++; else if(s.f[k][l]&m){pk[np]=k;pl[np]=l;pm[np]=s.f[k][l]&m;np++;}}}
      if(def>2||def+np<2) return false;
      if(def<2&&def+np==2){ for(int t=0;t<np;t++) if(!(pm[t]&(pm[t]-1))){int a,b;cellOf(pk[t],pl[t],__builtin_ctzll(pm[t]),a,b); if(isF(s,a,b)){setQ(s,a,b);ch=true;}} }
    }
    if(!ch) return true;
  }
}
static void rec(St&s){
  nodes++;
  if(!propagate(s)) return;
  // Which uncovered line to branch on: forced ones first, then the short diagonals from the four corners inwards (this order keeps
  // the number of cases polynomial in n, together with the flip lemma), then the line with the fewest free cells.
  int bk=-1,bl=0,bc=1<<30;
  for(int k=0;k<4;k++){int m=k<2?n:D; for(int l=0;l<m;l++) if(!s.q[k][l]&&s.f[k][l]){int c=__builtin_popcountll(s.f[k][l]);
    int lev=k==2?levS(l):k==3?levD(l):999; int w=c<=1?c:lev<=KM?10+100*lev+c:1000000+c; if(w<bc){bc=w;bk=k;bl=l;}}}
  if(bk<0){ // all lines decided; branch on remaining free cells
    int fi=-1,fj=-1; for(int i=0;i<n&&fi<0;i++) if(s.f[0][i]){fi=i;fj=__builtin_ctzll(s.f[0][i]);}
    if(fi<0){ if(s.nq==NQ&&s.empt==4){ // final check
        nsol++; vector<u32> v(s.q[0],s.q[0]+n); sols.push_back(v);} return; }
    {St t=s; setQ(t,fi,fj); rec(t);} {St t=s; clearCell(t,fi,fj); rec(t);} return; }
  St t=s; // t accumulates cleared cells
  for(u32 m=s.f[bk][bl];m;m&=m-1){int i,j;cellOf(bk,bl,__builtin_ctzll(m),i,j); St w=t; setQ(w,i,j); rec(w); clearCell(t,i,j);} 
  if(s.empt<4) rec(t);
}
static vector<u32> tr(const vector<u32>&v,int g){ vector<u32> w(n,0); for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(v[i]>>j&1){int a=i,b=j; if(g&1)a=n-1-a; if(g&2)b=n-1-b; if(g&4)swap(a,b); w[a]|=1ull<<b;} return w; }
int main(int c,char**a){ n=atoi(a[1]); NQ=2*n-2; int pr=c>2?atoi(a[2]):0; D=2*n-1; mm=n-1; KM=(mm-1)/2;
  auto act=[&](int w,int g){ int r=0; for(int b=0;b<4;b++) if(w>>b&1){ int i=b>>1,j=b&1; if(g&1)i^=1; if(g&2)j^=1; if(g&4)swap(i,j); r|=1<<(2*i+j);} return r; };
  size_t total=0; u64 labelled=0;
  for(int w=0;w<16;w++){ set<int> orb; for(int g=0;g<8;g++) orb.insert(act(w,g)); if(*orb.begin()!=w) continue;
    PAT = pr==2?0:w; St s; memset(&s,0,sizeof s); for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<4;k++) s.f[k][L(k,i,j)]|=1ull<<B(k,i,j);
    for(int b=0;b<4;b++){ int i=(b>>1)*mm,j=(b&1)*mm; if(w>>b&1) setQ(s,i,j); else clearCell(s,i,j); }
    sols.clear(); u64 n0=nodes; rec(s); set<vector<u32>> all(sols.begin(),sols.end()); total+=all.size();
    printf("n=%d corners %d%d%d%d: %zu normal dances, %llu nodes\n",n,w&1,w>>1&1,w>>2&1,w>>3&1,all.size(),(unsigned long long)(nodes-n0)); fflush(stdout);
    if(pr==1) for(auto&v:all){ printf("D"); for(int i=0;i<n;i++) printf(" %llx",(unsigned long long)v[i]); printf("\n"); }
    if(pr==2){ vector<vector<u32>> st(all.begin(),all.end()); // undo swaps in both directions
      while(st.size()){ vector<u32> v=st.back(); st.pop_back(); St z; memset(&z,0,sizeof z); for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(v[i]>>j&1) for(int k=0;k<4;k++) z.q[k][L(k,i,j)]|=1ull<<B(k,i,j);
        for(int t=0;t<5;t++){ int r0=SQ[t][0],c0=SQ[t][1],S=mm-SQ[t][2]; for(int x=1;2*x<S;x++) for(int b=0;b<2;b++) if(swappableB(z,t,x,b)){ vector<u32> y=v; int X[8][2]={{r0,c0+x},{r0+x,c0+S},{r0+S,c0+S-x},{r0+S-x,c0},{r0,c0+S-x},{r0+S-x,c0+S},{r0+S,c0+x},{r0+x,c0}}; for(auto&p:X) y[p[0]]^=1ull<<p[1]; if(all.insert(y).second) st.push_back(y); } } }
      labelled+=all.size()*orb.size(); } }
  printf("n=%d: %zu normal dances in all, %llu nodes",n,total,(unsigned long long)nodes); if(pr==2) printf(", %llu placements after undoing all swaps",(unsigned long long)labelled); printf("\n");
}
