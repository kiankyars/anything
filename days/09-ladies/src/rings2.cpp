// rings2.cpp : the same complete search as rings.cpp, made faster for bigger boards by two extra ideas.
// (1) Symmetry: the pattern of occupied corners is fixed up to the 8 symmetries of the board (6 cases instead of 16).
// (2) The "cover count". For a queen at distances a <= b from the nearest horizontal/vertical sides, a >= 1, mark the levels
//     b-a <= K < a+b, and once more m-a-b <= K (all for 0 <= K < m/2, m = n-1). Counting the lines of each level gives EXACTLY
//        marks(K) = E_s(K) + X_l(K) - E_l(K) - X_s(K) - 2,
//     E_s/X_s = empty diagonals/surplus queens on the short diagonals at distance <= K from a corner,
//     E_l/X_l = the same for the long diagonals at distance <= K from the two main diagonals.
//     At most 4 lines are empty and at most 2 queens are surplus on diagonals, so marks(K) has an upper bound at any moment.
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
typedef uint32_t u32; typedef uint64_t u64;
static int n, NQ, D; // D=2n-1
static bool useW=true;
struct St { u32 q[4][64], f[4][64]; int nq; int empt; int wl; /*slack weight*/ u64 cov[4]; u64 dead[4]; };
// line families: 0 rows (idx i, bit j), 1 cols (idx j, bit i), 2 diag i+j (bit i), 3 diag i-j+n-1 (bit i)
static inline int L(int k,int i,int j){ return k==0?i:k==1?j:k==2?i+j:i-j+n-1; }
static inline int B(int k,int i,int j){ return k==0?j:i; }
static inline void cellOf(int k,int l,int b,int&i,int&j){ if(k==0){i=l;j=b;} else if(k==1){i=b;j=l;} else if(k==2){i=b;j=l-b;} else {i=b;j=i-(l-(n-1));} }
static int mm, KM; static int covA[40]; // mm = n-1, KM = largest integer < mm/2
static inline int levS(int l){return min(l,2*mm-l);} static inline int levD(int l){int d=l-mm; return mm-(d<0?-d:d);}
// upper bound minus marks for every K ; false if some bound is violated
static bool slackOf(const St&s,int*sl){
  int eR=0,e=0,x=0; int c[40]; memset(c,0,sizeof(int)*(KM+2)); // c[K] : contributions valid from level K on
  for(int k=0;k<2;k++) for(int l=0;l<n;l++) if(!s.q[k][l]&&!s.f[k][l]) eR++;
  for(int k=2;k<4;k++) for(int l=0;l<D;l++){ int lev=k==2?levS(l):levD(l); int off=mm-lev; int t=__builtin_popcount(s.q[k][l]);
    if(!t&&!s.f[k][l]){ e++; if(lev<=KM) c[lev]++; if(off<=KM) c[off]--; }
    else if(t>1){ x+=t-1; if(lev<=KM) c[lev]-=t-1; if(off<=KM) c[off]+=t-1; } }
  int rem=4-eR-e, xr=2-eR-x; if(rem<0||xr<0) return false;
  int run=rem+xr-2; for(int K=0;K<=KM;K++){ run+=c[K]; sl[K]=run; }
  for(int i=1;i<n-1;i++) for(u32 r=s.q[0][i];r;r&=r-1){ int j=__builtin_ctz(r); if(j==0||j==n-1) continue; int p=min(i,mm-i),q=min(j,mm-j); if(p>q) swap(p,q);
    for(int K=q-p;K<p+q&&K<=KM;K++) sl[K]--; for(int K=mm-p-q;K<=KM;K++) sl[K]--; }
  for(int K=0;K<=KM;K++) if(sl[K]<0) return false; return true; }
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
    { int sl[40]; if(!slackOf(s,sl)) return false; bool cl=false;
      for(int i=1;i<n-1;i++) for(u32 r=s.f[0][i];r;r&=r-1){ int j=__builtin_ctz(r); if(j==0||j==n-1) continue; int p=min(i,mm-i),q=min(j,mm-j); if(p>q) swap(p,q);
        bool bad=false; int lo2=mm-p-q; for(int K=min(q-p,lo2);K<=KM&&!bad;K++){ int u=(K>=q-p&&K<p+q)+(K>=lo2); if(u>sl[K]) bad=true; }
        if(bad){ clearCell(s,i,j); cl=true; } }
      if(cl){ ch=true; continue; } }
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
int main(int c,char**a){ n=atoi(a[1]); NQ=2*n-2; int pr=c>2?atoi(a[2]):0; D=2*n-1; mm=n-1; KM=(mm-1)/2;
  // corner patterns: bit0 (0,0), bit1 (0,m), bit2 (m,0), bit3 (m,m)
  auto act=[&](int w,int g){ int r=0; for(int b=0;b<4;b++) if(w>>b&1){ int i=b>>1,j=b&1; if(g&1)i^=1; if(g&2)j^=1; if(g&4)swap(i,j); r|=1<<(2*i+j);} return r; };
  set<vector<u32>> can; map<int,long> sc; u64 weighted=0;
  for(int w=0;w<16;w++){ set<int> orb; for(int g=0;g<8;g++) orb.insert(act(w,g)); if(*orb.begin()!=w) continue;
    St s; memset(&s,0,sizeof s); for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<4;k++) s.f[k][L(k,i,j)]|=1u<<B(k,i,j);
    for(int b=0;b<4;b++){ int i=(b>>1)*mm,j=(b&1)*mm; if(w>>b&1) setQ(s,i,j); else clearCell(s,i,j); }
    sols.clear(); u64 n0=nodes; rec(s); set<vector<u32>> all(sols.begin(),sols.end()); weighted+=all.size()*orb.size();
    printf("  corners %d%d%d%d (x%zu): %zu placements, %llu nodes\n",w&1,w>>1&1,w>>2&1,w>>3&1,orb.size(),all.size(),(unsigned long long)(nodes-n0)); fflush(stdout);
    for(auto&v:all){ vector<u32> best=v; int st=0; for(int g=0;g<8;g++){auto z=tr(v,g); if(z==v)st++; if(z<best)best=z;} if(can.insert(best).second) sc[st]++; } }
  u64 lab=0; for(auto&t:sc) lab+=t.second*(8/t.first);
  printf("n=%d N=%d placements=%llu (counted in two ways: %s) different=%zu nodes=%llu symmetric:%s\n",n,NQ,(unsigned long long)weighted,lab==weighted?"agree":"DISAGREE",can.size(),(unsigned long long)nodes,sc.size()==1&&sc.begin()->first==1?" none":" some");
  if(pr) for(auto&v:can){ for(int i=0;i<n;i++){for(int j=0;j<n;j++) putchar(v[i]>>j&1?'Q':'.'); putchar('\n');} putchar('\n'); }
}
