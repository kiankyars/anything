// second_look.cpp -- a plain check by a second checker. Method and first version come from the rules of the puzzle, before
// anything in this folder was read. (This is a tidier version with the same method.)
//
// For 0, 1, 2, ... extra jugs it tries EVERY choice of sizes (one breadth-first search each) and notes the hardest arrangement.
// When may it stop? Call a pair (jugs J, arrangement f) NEW if J can make f, but not after any one jug is taken away from J.
// * If no choice of m extra jugs has a new pair, then no larger choice has one. Suppose (J,f) is new with m+1 extra jugs. Walk
//   along a way to f inside J, up to the last arrangement g that can also be made with fewer jugs of J. Let J' be a smallest
//   such set for g. The next pour can bring in only one more jug, and after it all of J is needed. So J' has m jugs, and (J',g) is new.
// * Whatever jugs somebody owns, if they can make f, they contain jugs J with (J,f) new. More jugs never make f harder. So the
//   hardest puzzle for any number of jugs is the hardest one seen before the search stops.
//
// Build: g++ -O3 -march=native -std=c++17 -o second_look second_look.cpp
// Run:   ./second_look n low most     (low = smallest size, most = largest number of extra jugs, at most 12; processor time)
//        7 1: 5 s      8 2: 30 s, any number of jugs      8 1 7: 2 s, all choices of 2 to 8 jugs, the histogram in data.json
//        low = 2 is enough for the hardest puzzle if the answer is at least 2n-1: with a 1-pint jug the milk can be carried pint by pint.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
#include <immintrin.h>
using namespace std; typedef unsigned long long u64; typedef unsigned char u8;
static int n, m, cap_[16], from_[16], to_[16];            // m extra jugs, sizes in increasing order; jug i stands in the block from_[i]..to_[i]-1 of equal jugs
static const u64 F=0x1f1f1f1f1f1f1f1full;                 // an arrangement = contents of the extra jugs, 5 bits each; inside a block of equal jugs the fullest comes first
static u64 pack(const u8* b){ u64 x,y; memcpy(&x,b,8); memcpy(&y,b+8,8); return _pext_u64(x,F)|_pext_u64(y,F)<<40; }
static void unpack(u64 a,u8* b){ u64 x=_pdep_u64(a&((1ull<<40)-1),F), y=_pdep_u64(a>>40,F); memcpy(b,&x,8); memcpy(b+8,&y,8); }
static vector<u64> table_; static vector<u8> old; static int shift_; static vector<u64> Q; static vector<unsigned> place;   // hash table, queue
static void clean(int lg){ table_.assign(1ull<<lg,0); old.assign(1ull<<lg,0); shift_=64-lg; }
static unsigned find(u64 x){ u64 h=(x+1)*0x9E3779B97F4A7C15ull>>shift_; while(table_[h]&&table_[h]!=x+1) h=(h+1)&(table_.size()-1); return h; }
static void push(u64 x){ unsigned h=find(x); if(table_[h]) return; table_[h]=x+1; Q.push_back(x); place.push_back(h);
  if(Q.size()*2>table_.size()){ clean(65-shift_); place.clear(); for(u64 y:Q){ unsigned g=find(y); table_[g]=y+1; place.push_back(g); } } }
static void order(u8* b,int i){ for(int x=from_[i]+1;x<to_[i];x++){ u8 v=b[x]; int k=x; while(k>from_[i]&&b[k-1]<v){ b[k]=b[k-1]; k--; } b[k]=v; } }
static int amounts;                                       // pours until the last new single amount has shown up
static int search(){ Q.clear(); place.clear(); push(0); amounts=0; unsigned seen=0; size_t lo=0; int d=0;
  while(true){ size_t hi=Q.size(); unsigned before=seen;
    for(size_t q=lo;q<hi;q++){ u8 a[16], b[16]; unpack(Q[q],a); int first=n; for(int i=0;i<m;i++){ first-=a[i]; seen|=1u<<a[i]; } seen|=1u<<first;
      for(int j=0;j<m;j++){ int t=min<int>(first,cap_[j]-a[j]); if(t>0){ memcpy(b,a,16); b[j]+=t; order(b,j); push(pack(b)); } }                  // first jug -> jug j
      for(int i=0;i<m;i++) if(a[i]){ memcpy(b,a,16); b[i]=0; order(b,i); push(pack(b));                                                           // jug i -> first jug
        for(int j=0;j<m;j++){ int t=min<int>(a[i],cap_[j]-a[j]); if(j!=i&&t>0){ memcpy(b,a,16); b[i]-=t; b[j]+=t; order(b,i); order(b,j); push(pack(b)); } } } }  // jug i -> jug j
    if(seen!=before) amounts=d;
    if(Q.size()==hi) return d;                            // nothing new: d is the hardest arrangement for these jugs
    lo=hi; d++; } }
static u64 name(const int* c,int k){ u64 x=(u64)k<<60; for(int i=0;i<k;i++) x|=(u64)c[i]<<(5*i); return x; }
int main(int argc,char** argv){
  n=argc>1?atoi(argv[1]):7; int low=argc>2?atoi(argv[2]):1, most=argc>3?atoi(argv[3]):12; if(n<1||n>31||low<1||low>n||most>12){ puts("n = 1..31, low = 1..n, most = 0..12"); return 1; }
  clean(14); unordered_map<u64,vector<u64>> smaller, now; int best=0, bestm=0, one=0;
  for(m=0;m<=most;m++){ now.clear(); map<int,long> hist; long sets=0, fresh=0; int hard=-1; string who; vector<int> C(m,low);
    while(true){ for(int i=0;i<m;i++){ cap_[i]=C[i]; from_[i]=(i&&C[i]==C[i-1])?from_[i-1]:i; } for(int i=m-1;i>=0;i--) to_[i]=(i+1<m&&C[i]==C[i+1])?to_[i+1]:i+1;
      int d=search(); sets++; hist[d]++; one=max(one,amounts);
      if(d>hard){ hard=d; who=to_string(n); for(int i=m-1;i>=0;i--) who+=" "+to_string(C[i]); }
      long known=0; for(int g=0;g<m;g=to_[g]){ int D[16], k=0, gone=to_[g]-1; for(int i=0;i<m;i++) if(i!=gone) D[k++]=C[i];                       // take one jug away: what can the others make?
        u64 below=(1ull<<(5*gone))-1; for(u64 y:smaller.at(name(D,k))){ unsigned h=find((y&below)|(y&~below)<<5); if(!table_[h]){ puts("error"); return 1; } if(!old[h]){ old[h]=1; known++; } } }
      if(m) fresh+=Q.size()-known;
      now.emplace(name(C.data(),m),Q); for(unsigned h:place) table_[h]=old[h]=0;
      int i=m-1; while(i>=0&&C[i]==n) i--; if(i<0) break; int v=C[i]+1; for(;i<m;i++) C[i]=v; }
    if(hard>best){ best=hard; bestm=m; }
    printf("%d jugs: %ld choices, hardest puzzle %d (first found with %s), new pairs %ld\n  choices by hardest puzzle:",m+1,sets,hard,who.c_str(),fresh); for(auto& h:hist) printf(" %d:%ld",h.first,h.second); puts(""); fflush(stdout);
    if(m&&!fresh){ printf("RESULT n=%d, sizes %d..%d, ANY number of jugs: hardest puzzle %d pours, first with %d jugs; one amount: at most %d pours\n",n,low,n,best,bestm+1,one); return 0; }
    smaller.swap(now); }
  printf("stopped at %d jugs, hardest puzzle so far %d pours (this is not yet a proof for more jugs)\n",m,best); }
