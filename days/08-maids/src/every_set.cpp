// every_set.cpp -- brute force for a fixed number of jugs k: try EVERY choice of capacities, one ordinary BFS each.
// Jug S (capacity >= n) starts with all n pints, the other k-1 jugs (capacities 1..n, "n" = "n or more") start empty.
// Every jug has its own place in the state (nothing clever about equal jugs), so this shares no ideas with all_jugs.cpp.
// Output: k n hardest | capacities of the hardest collection | its hardest arrangement | how many collections are as hard
//         any = the hardest single amount ("some jug holds exactly t pints", 1<=t<=n), with an example
//
// Build: g++ -O3 -march=native -std=c++17 -o every_set every_set.cpp
// Run:   ./every_set 8 8 8        all 3432 collections of 8 jugs for 8 pints (2 s)
//        ./every_set 8 8 8 all    the same, and how many collections need 1, 2, 3, ... pours
//        ./every_set 4 1 60       four jugs, 1 to 60 pints (1-2 min)
#include <bits/stdc++.h>
using namespace std;
static bool showAll=false;                                    // optional 4th argument: also print how many collections have each difficulty
template<int J> static void run(int n){
  size_t cap=1; for(int i=0;i<J;i++) cap*=n+1;
  static vector<unsigned> seen,q; static unsigned g=0; if(seen.size()<cap){ seen.assign(cap,0); g=0; } if(q.size()<cap) q.resize(cap);
  int c[J], bc[J], fc[J]; int best=-1, bestAny=-1, anyT=0; map<int,long> hist; long ties=0, sets=0, states=0; unsigned bs=0; vector<int> dt(n+1);
  auto bfs=[&](){
    unsigned mul[J], t=1; for(int j=J-1;j>=0;j--){ mul[j]=t; t*=c[j]+1; }
    g++; size_t h=0, e=0; q[e++]=0; seen[0]=g; int step=0; fill(dt.begin(),dt.end(),-1);
    while(h<e){ size_t end=e; for(;h<end;h++){
        unsigned s=q[h], r=s; int x[J], S=n; for(int j=0;j<J;j++){ x[j]=r/mul[j]; r-=x[j]*mul[j]; S-=x[j]; if(dt[x[j]]<0) dt[x[j]]=step; }
        if(dt[S]<0) dt[S]=step;
        auto go=[&](unsigned v){ if(seen[v]!=g){ seen[v]=g; q[e++]=v; } };
        for(int j=0;j<J;j++){
          int room=c[j]-x[j]; if(S&&room) go(s+(unsigned)min(S,room)*mul[j]);                  // S -> j
          if(x[j]){ go(s-x[j]*mul[j]);                                                          // j -> S
            for(int i=0;i<J;i++) if(i!=j){ int m=min(x[j],c[i]-x[i]); if(m) go(s-m*mul[j]+m*mul[i]); } } } }  // j -> i
      step++; }
    int ecc=step-1; sets++; states+=e; hist[ecc]++;
    if(ecc>best){ best=ecc; ties=0; memcpy(bc,c,sizeof c); bs=q[e-1]; } if(ecc==best) ties++;
    for(int t2=1;t2<=n;t2++) if(dt[t2]>bestAny){ bestAny=dt[t2]; anyT=t2; memcpy(fc,c,sizeof c); } };
  function<void(int,int)> rec=[&](int i,int m){ if(i==J){ bfs(); return; } for(int v=1;v<=m;v++){ c[i]=v; rec(i+1,v); } };
  rec(0,n);
  unsigned mul[J], t=1, r=bs; for(int j=J-1;j>=0;j--){ mul[j]=t; t*=bc[j]+1; } int S=n, x[J]; for(int j=0;j<J;j++){ x[j]=r/mul[j]; r-=x[j]*mul[j]; S-=x[j]; }
  printf("%d %d %d | %d",J+1,n,best,n); for(int j=0;j<J;j++) printf(" %d",bc[j]); printf(" | %d",S); for(int j=0;j<J;j++) printf(" %d",x[j]);
  printf(" | %ld of %ld | any %d t=%d with %d",ties,sets,bestAny,anyT,n); for(int j=0;j<J;j++) printf(" %d",fc[j]); printf(" | states %ld\n",states);
  if(showAll){ printf("  pours:collections"); for(auto&h:hist) printf(" %d:%ld",h.first,h.second); printf("\n"); } fflush(stdout); }
int main(int argc,char** argv){
  if(argc<4){ puts("usage: every_set k n_from n_to [all]"); return 1; } int k=atoi(argv[1]); showAll=argc>4;
  for(int n=atoi(argv[2]);n<=atoi(argv[3]);n++) switch(k){ case 2:run<1>(n);break; case 3:run<2>(n);break; case 4:run<3>(n);break;
    case 5:run<4>(n);break; case 6:run<5>(n);break; case 7:run<6>(n);break; case 8:run<7>(n);break; case 9:run<8>(n);break; } }
