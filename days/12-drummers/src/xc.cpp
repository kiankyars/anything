// xc.cpp - exhaustive search (Knuth's dancing links) for perfect rhythmic tilings of the beats 1..k*n.
// mode 0 ("plain"): beats are primary columns, tempos secondary (each used at most once).
// mode 1 ("u=0", prime k): only tempos not divisible by k; they are primary (there are exactly n of them, so all are used).
// mode 2 ("u=1", prime k): tempos not divisible by k secondary; tempos divisible by k secondary; plus one primary column per
//        residue class r mod k that must receive exactly one voice with k | d.
// Reflection symmetry is broken by requiring tempo(voice on beat 1) <= tempo(voice on beat kn); solutions are counted with
// their mirror images (each mirror pair counted twice, as in the OEIS), by doubling except for self-mirror cases (impossible).
// usage: xc k n mode [maxsol]
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int K,n,N,L,mode; ll nodes=0,sols=0,maxsol=1LL<<60; ll hist[64];
vector<int> Lf,Rt,Up,Dn,Col,Sz,RowOf; vector<pair<int,int>> rows; int ncols,nprim;
vector<int> sol; vector<vector<pair<int,int>>> found;
int newnode(int c){ int x=Col.size(); Col.push_back(c); Up.push_back(Up[c]); Dn.push_back(c); Dn[Up[c]]=x; Up[c]=x; Sz[c]++; Lf.push_back(x); Rt.push_back(x); RowOf.push_back(-1); return x; }
void cover(int c){ Rt[Lf[c]]=Rt[c]; Lf[Rt[c]]=Lf[c]; for(int i=Dn[c];i!=c;i=Dn[i]) for(int j=Rt[i];j!=i;j=Rt[j]){ Dn[Up[j]]=Dn[j]; Up[Dn[j]]=Up[j]; Sz[Col[j]]--; } }
void uncover(int c){ for(int i=Up[c];i!=c;i=Up[i]) for(int j=Lf[i];j!=i;j=Lf[j]){ Sz[Col[j]]++; Dn[Up[j]]=j; Up[Dn[j]]=j; } Rt[Lf[c]]=c; Lf[Rt[c]]=c; }
void search(){ nodes++; if(sols>=maxsol) return;
  if(Rt[0]==0){ sols++; vector<pair<int,int>> s; int cm=0; for(int r:sol){ s.push_back(rows[r]); cm+=(rows[r].first%K==0); } hist[cm]++; sort(s.begin(),s.end()); if(found.size()<5) found.push_back(s); return; }
  int c=-1,best=INT_MAX; for(int j=Rt[0];j!=0;j=Rt[j]) if(Sz[j]<best){ best=Sz[j]; c=j; if(best<=1) break; }
  if(best==0) return; cover(c);
  for(int r=Dn[c];r!=c;r=Dn[r]){ sol.push_back(RowOf[r]); for(int j=Rt[r];j!=r;j=Rt[j]) cover(Col[j]); search(); for(int j=Lf[r];j!=r;j=Lf[j]) uncover(Col[j]); sol.pop_back(); if(sols>=maxsol) break; }
  uncover(c); }
// build the matrix for a fixed first voice (d1 on beat 1); forbid voices ending on beat N with tempo < d1
ll run(int d1){
  Lf.clear(); Rt.clear(); Up.clear(); Dn.clear(); Col.clear(); Sz.clear(); RowOf.clear(); rows.clear();
  // columns: 0 = header, 1..N beats (primary), then class columns (mode 2), then tempo columns
  int nb=N, ncl=(mode==2?K:0); vector<int> tcol(L+1,-1); nprim=nb+ncl; ncols=nprim;
  vector<int> primT, secT; for(int d=1;d<=L;d++){ bool mul=(d%K==0); if(mode==1&&mul) continue; if(mode==1) primT.push_back(d); else if(mode==2&&mul&&L/K==K) primT.push_back(d); /* exactly K multiples: all forced */ else secT.push_back(d); }
  int total=1+nb+ncl+(int)primT.size()+(int)secT.size();
  for(int c=0;c<total;c++){ Col.push_back(c); Up.push_back(c); Dn.push_back(c); Sz.push_back(0); Lf.push_back(c); Rt.push_back(c); RowOf.push_back(-1); }
  // header list: primary columns linked, secondary columns self-linked
  vector<int> prim; for(int c=1;c<=nb+ncl;c++) prim.push_back(c); int idx=1+nb+ncl; for(int d:primT){ tcol[d]=idx; prim.push_back(idx); idx++; } for(int d:secT){ tcol[d]=idx; idx++; }
  int prev=0; for(int c:prim){ Rt[prev]=c; Lf[c]=prev; prev=c; } Rt[prev]=0; Lf[0]=prev;
  for(int d=1;d<=L;d++){ if(tcol[d]<0) continue; bool mul=(d%K==0); if(mode==2 && false) {}
    for(int a=1;a+(K-1)*d<=N;a++){
      if(a==1 && d!=d1) continue;                 // beat 1 is covered by the chosen first voice
      if(a+(K-1)*d==N && d<d1) continue;          // symmetry breaking
      vector<int> cs; for(int j=0;j<K;j++) cs.push_back(a+j*d); if(mode==2 && mul) cs.push_back(1+nb+(a%K)); cs.push_back(tcol[d]);
      int r=rows.size(); rows.push_back({d,a}); int first=-1,last=-1;
      for(int c:cs){ int x=newnode(c); RowOf[x]=r; if(first<0){ first=x; last=x; } else { Lf[x]=last; Rt[x]=first; Rt[last]=x; Lf[first]=x; last=x; } } } }
  ll s0=sols; search(); return sols-s0; }
int main(int argc,char**argv){ K=atoi(argv[1]); n=atoi(argv[2]); mode=atoi(argv[3]); if(argc>4) maxsol=atoll(argv[4]);
  N=K*n; L=(N-1)/(K-1); ll tot=0,both=0; auto t0=chrono::steady_clock::now();
  for(int d1=1;d1<=L;d1++){ if(mode==1 && d1%K==0) continue; if(1+(K-1)*d1>N) break; { ll r=run(d1); tot+=r; if(1+(K-1)*d1==N) both+=r; } if(sols>=maxsol) break; }
  double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  // every tiling has exactly one of {itself, mirror} with tempo(beat1) <= tempo(beat N), unless they are equal (one voice
  // covering both ends, which forces a self-mirror voice; then the tiling is counted once and its mirror once more below)
  printf("k=%d n=%d mode=%d L=%d tilings=%lld (canonical %lld, both-ends %lld) nodes=%lld time=%.2fs\n",K,n,mode,L,2*tot-both,tot,both,nodes,el);
  printf("canonical histogram by number of tempos divisible by k:"); for(int i=0;i<64;i++) if(hist[i]) printf(" %d:%lld",i,hist[i]); printf("\n");
  for(auto&s:found){ printf("SOL"); for(auto&p:s) printf(" %d:%d",p.first,p.second); printf("\n"); }
}
