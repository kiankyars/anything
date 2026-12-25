// rings.cpp : enumerate all placements of N=2n-2 queens on an n x n board such that every queen
// attacks exactly two others (a queen attacks in a direction iff there is ANY queen on that ray).
// General method: only fact used is "exactly 4 of the 6n-2 lines are empty" (E = 3N).
// DFS over uncovered lines with fewest candidate cells + propagation on the 8 rays of each queen.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <set>
#include <string>
#include <algorithm>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
static int n, NQ, D; // D=2n-1
static bool useW=true;
struct St { u32 q[4][64], f[4][64]; int nq; int empt; int wl; /*slack weight*/ u64 cov[4]; u64 dead[4]; };
// line families: 0 rows (idx i, bit j), 1 cols (idx j, bit i), 2 diag i+j (bit i), 3 diag i-j+n-1 (bit i)
static inline int L(int k,int i,int j){ return k==0?i:k==1?j:k==2?i+j:i-j+n-1; }
static inline int B(int k,int i,int j){ return k==0?j:i; }
static inline void cellOf(int k,int l,int b,int&i,int&j){ if(k==0){i=l;j=b;} else if(k==1){i=b;j=l;} else if(k==2){i=b;j=l-b;} else {i=b;j=i-(l-(n-1));} }
static u64 nodes=0; static vector<vector<u32>> sols; static u64 nsol=0;
static bool clearCell(St&s,int i,int j){ for(int k=0;k<4;k++) s.f[k][L(k,i,j)]&=~(1u<<B(k,i,j)); return true; }
static bool isQ(const St&s,int i,int j){return s.q[0][i]>>j&1;}
static bool isF(const St&s,int i,int j){return s.f[0][i]>>j&1;}
static void setQ(St&s,int i,int j){ for(int k=0;k<4;k++){int l=L(k,i,j);u32 b=1u<<B(k,i,j); s.f[k][l]&=~b; s.q[k][l]|=b;} s.nq++; }
// full propagation to fixpoint; returns false on contradiction
static bool propagate(St&s){
  bool ch=true;
  while(ch){ ch=false;
    if(s.nq>NQ) return false;
    // count empties
    int emp=0; int freeTot=0;
    for(int k=0;k<4;k++){int m=k<2?n:D; for(int l=0;l<m;l++) if(!s.q[k][l]&&!s.f[k][l]) emp++;}
    if(emp>4) return false; s.empt=emp;
    for(int i=0;i<n;i++) freeTot+=__builtin_popcount(s.f[0][i]);
    if(s.nq+freeTot<NQ) return false;
    if(s.nq==NQ && freeTot){ for(int k=0;k<4;k++) memset(s.f[k],0,sizeof s.f[k]); ch=true; continue; }
    if(emp==4){ // every uncovered line must be covered: unit lines force a queen
      for(int k=0;k<4&&!ch;k++){int m=k<2?n:D; for(int l=0;l<m;l++) if(!s.q[k][l]&&s.f[k][l]&&!(s.f[k][l]&(s.f[k][l]-1))){int i,j;cellOf(k,l,__builtin_ctz(s.f[k][l]),i,j);setQ(s,i,j);ch=true;break;}}
      if(ch) continue;
    }
    for(int i=0;i<n;i++) for(u32 r=s.q[0][i];r;r&=r-1){ int j=__builtin_ctz(r);
      int def=0,pos=0; int pk[8],pl[8]; u32 pm[8]; int np=0;
      for(int k=0;k<4;k++){int l=L(k,i,j),b=B(k,i,j); u32 lo=(1u<<b)-1, hi=~lo&~(1u<<b);
        for(int t=0;t<2;t++){u32 m=t?hi:lo; if(s.q[k][l]&m) def++; else if(s.f[k][l]&m){pk[np]=k;pl[np]=l;pm[np]=s.f[k][l]&m;np++;}}}
      if(def>2||def+np<2) return false;
      if(def==2){ for(int t=0;t<np;t++) for(u32 m=pm[t];m;m&=m-1){int a,b;cellOf(pk[t],pl[t],__builtin_ctz(m),a,b); if(isF(s,a,b)){clearCell(s,a,b);ch=true;}} }
      else if(def+np==2){ for(int t=0;t<np;t++) if(!(pm[t]&(pm[t]-1))){int a,b;cellOf(pk[t],pl[t],__builtin_ctz(pm[t]),a,b); if(isF(s,a,b)){setQ(s,a,b);ch=true;}} }
    }
    // free cells: would a queen there see > 2 directions? then clear
    for(int i=0;i<n;i++) for(u32 r=s.f[0][i];r;r&=r-1){int j=__builtin_ctz(r); int def=0;
      for(int k=0;k<4;k++){int l=L(k,i,j),b=B(k,i,j);u32 lo=(1u<<b)-1,hi=~lo&~(1u<<b); def+=!!(s.q[k][l]&lo); def+=!!(s.q[k][l]&hi);}
      if(def>2){clearCell(s,i,j);ch=true;}}
  }
  return true;
}
static void rec(St&s){
  nodes++;
  if(!propagate(s)) return;
  // choose uncovered line with fewest free cells
  int bk=-1,bl=0,bc=999;
  for(int k=0;k<4;k++){int m=k<2?n:D; for(int l=0;l<m;l++) if(!s.q[k][l]&&s.f[k][l]){int c=__builtin_popcount(s.f[k][l]); if(c<bc){bc=c;bk=k;bl=l;}}}
  if(bk<0){ // all lines decided; branch on remaining free cells
    int fi=-1,fj=-1; for(int i=0;i<n&&fi<0;i++) if(s.f[0][i]){fi=i;fj=__builtin_ctz(s.f[0][i]);}
    if(fi<0){ if(s.nq==NQ&&s.empt==4){ // final check
        nsol++; vector<u32> v(s.q[0],s.q[0]+n); sols.push_back(v);} return; }
    {St t=s; setQ(t,fi,fj); rec(t);} {St t=s; clearCell(t,fi,fj); rec(t);} return; }
  St t=s; // t accumulates cleared cells
  for(u32 m=s.f[bk][bl];m;m&=m-1){int i,j;cellOf(bk,bl,__builtin_ctz(m),i,j); St w=t; setQ(w,i,j); rec(w); clearCell(t,i,j);} 
  if(s.empt<4) rec(t);
}
static vector<u32> tr(const vector<u32>&v,int g){ vector<u32> w(n,0); for(int i=0;i<n;i++)for(int j=0;j<n;j++) if(v[i]>>j&1){int a=i,b=j; if(g&1)a=n-1-a; if(g&2)b=n-1-b; if(g&4)swap(a,b); w[a]|=1u<<b;} return w; }
int main(int c,char**a){ n=atoi(a[1]); NQ=c>2&&atoi(a[2])>0?atoi(a[2]):2*n-2; int pr=c>3?atoi(a[3]):0; D=2*n-1; St s; memset(&s,0,sizeof s);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<4;k++) s.f[k][L(k,i,j)]|=1u<<B(k,i,j);
  rec(s);
  set<vector<u32>> all(sols.begin(),sols.end()), can; long symcount[9]={0};
  for(auto&v:all){ vector<u32> best=v; int st=0; for(int g=0;g<8;g++){auto w=tr(v,g); if(w==v)st++; if(w<best)best=w;} if(can.insert(best).second) symcount[st]++; }
  printf("n=%d N=%d labelled=%zu (raw %llu) inequivalent=%zu nodes=%llu stab:",n,NQ,all.size(),(unsigned long long)nsol,can.size(),(unsigned long long)nodes); for(int i=1;i<=8;i++) if(symcount[i]) printf(" %d:%ld",i,symcount[i]); printf("\n");
  if(pr) for(auto&v:can){ for(int i=0;i<n;i++){for(int j=0;j<n;j++) putchar(v[i]>>j&1?'Q':'.'); putchar('\n');} putchar('\n'); }
}
