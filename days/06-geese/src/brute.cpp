// brute.cpp : direct enumeration (Redelmeier) of hexagon patterns with sixfold rotational symmetry.
// We work in the quotient of the honeycomb by the 60-degree turn about the centre cell ("a paper cone"):
//   ring k (k>=1) has k cells, index i = 0..k-1, index 0 being the corner cell k*d0, index i the cell k*d0 + i*d2.
// A pattern = centre cell + n orbits. Connected in the plane <=> connected on the cone (centre included).
// Holes: Euler characteristic of the lifted pattern = 1 + 6*(sum of deltas), delta = 1 - (runs of occupied cells around the new cell).
// Output per n: fixed connected (any holes), fixed hole-free, mirror-symmetric connected, mirror-symmetric hole-free.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <map>
#include <array>
#include <algorithm>
using namespace std;
typedef unsigned long long u64;
static const int DX[6]={1,0,-1,-1,0,1}, DY[6]={0,1,1,0,-1,-1}; // axial directions in cyclic order
int NMAX;
int ncell; vector<array<int,6>> nb; vector<int> mir; vector<int> ringk, idx;
// canonical representative on the cone of an axial cell (x,y) != 0
static int cellid(int x,int y){
  int dist=max(max(abs(x),abs(y)),abs(x+y)); if(dist==0) return -2;
  for(int s=0;s<6;s++){ // rotate until it lies at k*d0+i*d2, 0<=i<k
    // k*d0+i*d2 = (k - i, i)
    int i=y, k=x+y; if(k==dist && i>=0 && i<k){ return k*(k-1)/2+i; }
    int nx=-y, ny=x+y; x=nx; y=ny; // rotate by 60 degrees
  }
  fprintf(stderr,"bad\n"); exit(1);
}
static u64 cAll[64], cFree[64], mAll[64], mFree[64];
static vector<uint8_t> occ, seen; 
static vector<int> stk; 
static vector<int> cur;
static int runsDelta(int c){
  int m=0; for(int d=0;d<6;d++){ int q=nb[c][d]; if(q==-2 || (q>=0 && occ[q])) m|=1<<d; }
  int rot=((m<<1)|(m>>5))&63; int runs=__builtin_popcount(m&~rot); 
  return 1-runs; // all six occupied: runs=0 -> +1
}
static bool mirrorSym(){ for(int c:cur) if(!occ[mir[c]]) return false; return true; }
static void rec(vector<int>&untried,int n,int chi){
  // standard Redelmeier
  while(!untried.empty()){
    int c=untried.back(); untried.pop_back();
    int d=runsDelta(c); occ[c]=1; cur.push_back(c);
    int nn=n+1, nchi=chi+d; bool m=mirrorSym();
    cAll[nn]++; if(nchi==0) cFree[nn]++; if(m){ mAll[nn]++; if(nchi==0) mFree[nn]++; }
    if(nn<NMAX){
      vector<int> u2(untried); size_t added=0; int newc[6];
      for(int e=0;e<6;e++){ int q=nb[c][e]; if(q>=0 && !seen[q]){ seen[q]=1; u2.push_back(q); newc[added++]=q; } }
      rec(u2,nn,nchi);
      for(size_t t=0;t<added;t++) seen[newc[t]]=0;
    }
    occ[c]=0; cur.pop_back();
  }
}
int main(int argc,char**argv){
  NMAX=atoi(argv[1]); int R=NMAX+1; ncell=R*(R+1)/2; nb.resize(ncell); mir.resize(ncell);
  for(int k=1;k<=R;k++) for(int i=0;i<k;i++){ int c=k*(k-1)/2+i; int x=k-i,y=i; for(int d=0;d<6;d++){ int nx=x+DX[d],ny=y+DY[d]; int dd=max(max(abs(nx),abs(ny)),abs(nx+ny)); nb[c][d]= dd>R?-1:cellid(nx,ny);} mir[c]=k*(k-1)/2+(i==0?0:k-i); }
  occ.assign(ncell,0); seen.assign(ncell,0);
  cAll[0]=cFree[0]=mAll[0]=mFree[0]=1;
  // ring 1 cell must be present for n>=1. Its orbit (6 cells round the centre) keeps chi=1, i.e. delta 0.
  occ[0]=1; cur.push_back(0); seen[0]=1; cAll[1]=cFree[1]=mAll[1]=mFree[1]=1;
  vector<int> u; for(int e=0;e<6;e++){ int q=nb[0][e]; if(q>=0 && !seen[q]){ seen[q]=1; u.push_back(q);} }
  if(NMAX>1) rec(u,1,0);
  printf("n size | connected(fixed) mirror free | holefree(fixed) mirror free\n");
  for(int n=0;n<=NMAX;n++) printf("%d %d | %llu %llu %llu | %llu %llu %llu\n",n,6*n+1,cAll[n],mAll[n],(cAll[n]+mAll[n])/2,cFree[n],mFree[n],(cFree[n]+mFree[n])/2);
}
