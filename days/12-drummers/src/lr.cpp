// lr.cpp - second, independent exhaustive search for perfect quintuplet tilings (k=5) of the beats 0..5n-1.
// Different algorithm from xc.cpp: plain bitset depth-first search that always fills either the leftmost empty beat
// (the voice there must START on it) or the rightmost empty beat (the voice there must END on it), whichever has fewer options.
// Structure used (proved in the README):  u = number of voices with 5|d in each residue class mod 5 (same for every class).
//   pass u=0: only tempos coprime to 5 (there are exactly n of them below L, so all are used);
//   pass u=1: every class mod 5 gets exactly one voice whose tempo is a multiple of 5 (tempos distinct).
// Mirror symmetry: tempo(voice on beat 0) <= tempo(voice on last beat).  usage: lr n u
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64; typedef long long ll;
const int W=4; struct BS{ u64 w[W]; };
int K=5,n,N,L,U; ll nodes=0,sols=0; bool usedT[200]; int classUsed[16]; int need; // voices still to place
static inline bool get(const BS&b,int x){ return (b.w[x>>6]>>(x&63))&1; }
static inline void clr(BS&b,int x){ b.w[x>>6]&=~(1ull<<(x&63)); }
static inline void setb(BS&b,int x){ b.w[x>>6]|=1ull<<(x&63); }
bool allowed(int d){ if(usedT[d]) return false; if(d%K==0) return U==1; return true; }
bool fits(const BS&F,int a,int d){ if(a<0||a+(K-1)*d>=N) return false; for(int j=0;j<K;j++) if(!get(F,a+j*d)) return false; return true; }
bool okClass(int a,int d){ return d%K!=0 || !classUsed[a%K]; }
vector<pair<int,int>> cur, first;
void place(BS&F,int a,int d,int s){ for(int j=0;j<K;j++){ if(s>0) clr(F,a+j*d); else setb(F,a+j*d); } usedT[d]=s>0; if(d%K==0) classUsed[a%K]=s>0; need-=s; }
void dfs(BS&F,int lo,int hi){ nodes++;
  while(lo<N && !get(F,lo)) lo++; while(hi>=0 && !get(F,hi)) hi--;
  if(need==0){ if(lo>=N){ sols++; if(first.empty()) first=cur; } return; }
  // pruning (u=1): the multiples of 5 still unused must be able to serve the classes still lacking one
  if(U==1){ int lack=0; for(int r=0;r<K;r++) lack+=!classUsed[r]; int avail=0; for(int d=K;d<=L;d+=K) avail+=!usedT[d]; if(avail<lack) return; if(need<lack) return; }
  { // exactly K*U of the n coprime tempos stay unused at the end: prune if more than that can no longer be placed
    int dead=0, deadMax=K*U; for(int d=L;d>=1;d--){ if(d%K==0||usedT[d]) continue; bool any=false; for(int a=lo;a+(K-1)*d<=hi && !any;a++) any=fits(F,a,d); if(!any && ++dead>deadMax) return; }
    if(U==1){ // the classes still lacking their multiple-of-K voice need enough multiples of K that still fit there
      int lack=0; for(int r=0;r<K;r++) lack+=!classUsed[r]; int ok=0; for(int d=K;d<=L;d+=K){ if(usedT[d]) continue; bool any=false; for(int a=lo;a+(K-1)*d<=hi && !any;a++) any=!classUsed[a%K] && fits(F,a,d); ok+=any; } if(ok<lack) return; } }
  // options for the leftmost and the rightmost empty beat
  int optL[200],nl=0,optR[200],nr=0;
  for(int d=1;d<=L;d++){ if(!allowed(d)) continue; if(fits(F,lo,d)&&okClass(lo,d)) optL[nl++]=d; int a=hi-(K-1)*d; if(a>=0&&fits(F,a,d)&&okClass(a,d)) optR[nr++]=d; }
  if(nl<=nr){ for(int i=0;i<nl;i++){ int d=optL[i]; place(F,lo,d,1); cur.push_back({d,lo}); dfs(F,lo+1,hi); cur.pop_back(); place(F,lo,d,-1); } }
  else { for(int i=0;i<nr;i++){ int d=optR[i]; int a=hi-(K-1)*d; place(F,a,d,1); cur.push_back({d,a}); dfs(F,lo,hi-1); cur.pop_back(); place(F,a,d,-1); } } }
int main(int argc,char**argv){ n=atoi(argv[1]); U=atoi(argv[2]); if(argc>3) K=atoi(argv[3]); N=K*n; L=(N-1)/(K-1); if(N>W*64){ puts("too big"); return 1; }
  if(U==1 && L/K<K){ printf("k=%d n=%d u=1 impossible: only %d multiples of k up to L=%d\n",K,n,L/K,L); return 0; }
  auto t0=chrono::steady_clock::now(); ll both=0;
  BS F; memset(&F,0,sizeof F); for(int x=0;x<N;x++) setb(F,x); need=n;
  // root: voice on beat 0 has tempo d1; voice on beat N-1 has tempo d2>=d1 (or is the same voice)
  for(int d1=1;d1<=L;d1++){ if(!allowed(d1)||!fits(F,0,d1)) continue; place(F,0,d1,1); cur.push_back({d1,0});
    if((K-1)*d1==N-1){ ll s0=sols; dfs(F,1,N-1); both+=sols-s0; }
    else for(int d2=d1+1;d2<=L;d2++){ int a=N-1-(K-1)*d2; if(!allowed(d2)||!fits(F,a,d2)||!okClass(a,d2)) continue; place(F,a,d2,1); cur.push_back({d2,a}); dfs(F,1,N-2); cur.pop_back(); place(F,a,d2,-1); }
    cur.pop_back(); place(F,0,d1,-1); }
  double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  printf("k=%d n=%d u=%d L=%d tilings=%lld nodes=%lld time=%.2fs\n",K,n,U,L,2*sols-both,nodes,el);
  if(!first.empty()){ printf("SOL"); for(auto&p:first) printf(" %d:%d",p.first,p.second+1); printf("\n"); } }
