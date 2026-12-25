// Smallest k-term arithmetic progressions (by last term) among the numbers in a sorted list.
// usage: apmin LIST KMAX LIMITLAST
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64;
int main(int argc,char**argv){
  vector<u64> a; {FILE*f=fopen(argv[1],"r"); u64 x; while(fscanf(f,"%llu",&x)==1) a.push_back(x); fclose(f);}
  int KMAX=atoi(argv[2]); size_t N=a.size();
  auto has=[&](u64 x){ return binary_search(a.begin(),a.end(),x); };
  // best[k] = minimal last term of a k-AP; search c increasing; for each c, all b<c.
  vector<int> found(KMAX+1,0);
  int kcur=3;
  for(size_t ic=0; ic<N && kcur<=KMAX; ic++){
    u64 c=a[ic];
    bool again=true;
    while(again && kcur<=KMAX){
      again=false;
      for(size_t ib=ic; ib-->0;){
        u64 b=a[ib], d=c-b;
        if((u64)(kcur-1)*d > c) break;            // first term would be <=0
        int len=2; u64 x=b;
        while(len<kcur){ if(x<=d) break; x-=d; if(!has(x)) break; len++; }
        if(len>=kcur){
          printf("k=%d last=%llu first=%llu diff=%llu idx_last=%zu\n",kcur,c,c-(u64)(kcur-1)*d,d,ic+1); fflush(stdout);
          kcur++; again=true; break;
        }
      }
    }
  }
  return 0;
}
