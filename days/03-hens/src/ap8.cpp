// Is there an arithmetic progression of K Poulet numbers (from a sorted list) at all?  Reports the one with the
// smallest last term.  Open-addressing hash set for membership.  usage: ap8 LIST K
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int main(int argc,char**argv){ vector<u64> a; {FILE*f=fopen(argv[1],"r"); u64 x; while(fscanf(f,"%llu",&x)==1) a.push_back(x); fclose(f);}
  int K=atoi(argv[2]); size_t H=1; while(H<4*a.size()) H<<=1; vector<u64> T(H,0);
  auto h=[&](u64 x){ return (size_t)((x*0x9E3779B97F4A7C15ULL)>>(64-__builtin_ctzll(H))); };
  for(u64 x:a){ size_t i=h(x); while(T[i]) i=(i+1)&(H-1); T[i]=x; }
  auto has=[&](u64 x){ size_t i=h(x); while(T[i]){ if(T[i]==x) return true; i=(i+1)&(H-1);} return false; };
  u64 pairs=0;
  for(size_t ic=0;ic<a.size();ic++){ u64 c=a[ic];
    for(size_t ib=ic; ib-->0;){ u64 d=c-a[ib]; if((u64)(K-1)*d>=c) break; pairs++;
      int len=2; u64 x=a[ib]; while(len<K && has(x-d)){ x-=d; len++; }
      if(len>=K){ printf("K=%d first=%llu diff=%llu last=%llu\n",K,x,d,c); printf("pairs=%llu\n",pairs); return 0; } } }
  printf("no %d-term progression; pairs examined=%llu, largest last term considered=%llu\n",K,pairs,a.back()); return 0; }
