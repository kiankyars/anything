// smallest_sets.cpp -- a second checker's proof that no puzzle with n pints needs more pours than the list in the README says,
// for ANY number of jugs. The method was worked out after reading the README and verify.py, but before opening the other C++
// programs in this folder. (second_look.cpp came first; it was made before anything here was read.)
//
// For every arrangement f it lists all SMALLEST collections J of jugs that can make f (take one jug away and f is out of
// reach), and for each pair (J,f) the length of one real way to make f with the jugs of J alone.
// * Why the longest of these ways is an upper bound for every puzzle: if somebody's jugs can make f, they contain one of the
//   smallest collections J for f, and the way listed for (J,f) works with them too.
// * Why no smallest collection is missed: walk along a way to f inside J. Look at the last arrangement g on it that can also be
//   made with fewer jugs of J. The next pour can bring in only one new jug, so it leads from a listed pair (J',g) to the full
//   collection J, and from there on every arrangement on the way has J as a smallest collection. So pouring once from every
//   listed pair, again and again, finds them all.
// That the bound is reached is shown by explicit puzzles (data.json, checked by verify.py).
// "One amount": the same idea. For each t it takes the smallest collections that can put exactly t pints into some jug, and an
// ordinary breadth-first search in each of them gives the exact number of pours.
//
// Build: g++ -O3 -march=native -std=c++17 -o smallest_sets smallest_sets.cpp
// Run:   ./smallest_sets n low     (low = smallest jug size)      8 1: 1 s      9 1: 5 s      10 1: 40 s      11 2: 3 min, 0.7 GB
//        low = 2 is enough for the hardest puzzle if the answer is at least 2n-1: with a 1-pint jug the milk can be carried
//        pint by pint. (Not for "one amount": there low = 1 is needed.)
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <vector>
#include <sys/mman.h>
using namespace std; typedef unsigned long long u64; typedef unsigned char u8; typedef unsigned __int128 Key;
static int n, LOW;                                       // jug sizes LOW..n. The first jug (it holds the rest of the milk) is never listed
// Arrangement = its non-empty jugs, one byte each (16*size + pints), sorted, packed into 16 bytes.
// Collection for it = those jugs + E.  E counts the empty jugs that are also needed, 4 bits for each size.
// The entries of one arrangement (E in the low bits, length of the way in the top byte) stand side by side in a big pool.
static u64 H, LOWBITS, *pool; static size_t top=0; static const size_t CAP=1ull<<28; static vector<unsigned> spare[24];
struct List { unsigned at; unsigned short size, cls; };  // block of 2<<cls entries
static unsigned block(int cls){ if(spare[cls].size()){ unsigned r=spare[cls].back(); spare[cls].pop_back(); return r; } unsigned r=top; top+=2u<<cls; if(top>CAP){ puts("pool full"); exit(1); } return r; }
static vector<Key> key; static vector<List> list_; static vector<u8> stamp; static vector<int> slot; static u64 mask;
static inline u64 hashOf(Key k){ u64 a=(u64)k, b=(u64)(k>>64), x=(a^(a>>29))*0x9E3779B97F4A7C15ull^(b+0x7F4A7C15)*0xC2B2AE3D27D4EB4Full; x^=x>>32; x*=0xD6E8FEB86659FD93ull; return x^(x>>31); }
static void resize(size_t s){ vector<int>().swap(slot); slot.assign(s,0); mask=s-1; for(size_t i=0;i<key.size();i++){ u64 h=hashOf(key[i])&mask; while(slot[h]) h=(h+1)&mask; slot[h]=i+1; } }
static int number(Key k){ u64 h=hashOf(k)&mask; while(slot[h]){ if(key[slot[h]-1]==k) return slot[h]-1; h=(h+1)&mask; }
  key.push_back(k); list_.push_back({block(0),0,0}); stamp.push_back(255); slot[h]=key.size(); int id=key.size()-1; if(key.size()*10>slot.size()*7) resize(slot.size()*2); return id; }
static inline u64 one(int size){ return 1ull<<(4*(size-1)); }
static inline bool inside(u64 a,u64 b){ return (((b|H)-a)&H)==H; }                                     // a <= b for every size
static inline Key packed(u8* b,int k){ for(int i=1;i<k;i++){ u8 v=b[i]; int j=i; while(j&&b[j-1]<v){ b[j]=b[j-1]; j--; } b[j]=v; } Key r=0; for(int i=k-1;i>=0;i--) r=(r<<8)|b[i]; return r; }
// all pours from arrangement a:  to[] = result, in[] = size of the empty jug poured into (0 = none), out[] = size of the jug that became empty (0 = none)
static Key to[600]; static u8 in[600], out[600]; static int np; static inline void add(Key k,int i,int o){ to[np]=k; in[np]=i; out[np++]=o; }
static void pours(Key a){ np=0; u8 b[17], g[17]; int k=0, S=n; while(a){ b[k]=(u8)a; S-=b[k]&15; k++; a>>=8; }
  if(S) for(int i=0;i<k;i++){ int c=b[i]>>4, x=b[i]&15; if(x<c&&!(i&&b[i]==b[i-1])){ memcpy(g,b,17); g[i]=c<<4|(x+min(S,c-x)); add(packed(g,k),0,0); } }   // first jug -> jug i
  if(S) for(int t=LOW;t<=n;t++){ memcpy(g,b,17); g[k]=t<<4|min(S,t); add(packed(g,k+1),t,0); }                                                          // first jug -> empty t-jug
  for(int i=0;i<k;i++){ if(i&&b[i]==b[i-1]) continue; int c=b[i]>>4, x=b[i]&15; memcpy(g,b,17); g[i]=g[k-1]; add(packed(g,k-1),0,c);                     // jug i -> first jug
    for(int j=0;j<k;j++){ if(j==i||(j&&b[j]==b[j-1]&&j-1!=i)) continue; int e=b[j]>>4, y=b[j]&15, m=min(x,e-y); if(!m) continue;                         // jug i -> jug j
      memcpy(g,b,17); g[j]=e<<4|(y+m); if(m==x){ g[i]=g[k-1]; add(packed(g,k-1),0,c); } else { g[i]=c<<4|(x-m); add(packed(g,k),0,0); } }
    for(int t=LOW;t<=n;t++) if(t!=c){ int m=min(x,t); memcpy(g,b,17); if(m==x){ g[i]=t<<4|m; add(packed(g,k),t,c); } else { g[i]=c<<4|(x-m); g[k]=t<<4|m; add(packed(g,k+1),t,0); } } } }
static inline u64 after(u64 E,int s){ if(in[s]&&((E>>(4*(in[s]-1)))&7)) E-=one(in[s]); if(out[s]) E+=one(out[s]); return E; }                              // the empty jugs after pour s
static u64 sizes(Key a){ u64 J=0; for(;a;a>>=8) J+=one((u8)a>>4); return J; }
static bool holds(Key a,int t){ int S=n; for(;a;a>>=8){ S-=(u8)a&15; if(((int)a&15)==t) return true; } return S==t; }
static int fewest(u64 J,int t){ set<Key> seen{0}; vector<Key> now{0}, then; for(int d=0;now.size();d++){ then.clear();                                     // plain search with exactly the jugs J
    for(Key a:now){ if(holds(a,t)) return d; u64 E=J-sizes(a); pours(a); for(int s=0;s<np;s++) if((!in[s]||((E>>(4*(in[s]-1)))&7))&&seen.insert(to[s]).second) then.push_back(to[s]); }
    now.swap(then); } return -1; }
int main(int argc,char** argv){
  n=argc>1?atoi(argv[1]):8; LOW=argc>2?atoi(argv[2]):1; if(n<1||n>13){ puts("n = 1..13"); return 1; }
  LOWBITS=(1ull<<(4*n))-1; H=0x8888888888888888ull&LOWBITS; pool=(u64*)mmap(0,CAP*8,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0);
  resize(1<<18); number(0); pool[list_[0].at]=0; list_[0].size=1; vector<int> now{0}, then; static u64 mine[70000]; static int id[600];
  for(int d=0;now.size();d++){ then.clear();                                                                                       // d = pours so far
    for(int a:now){ int cnt=0; List L=list_[a]; for(int i=0;i<L.size;i++){ u64 e=pool[L.at+i]; if((int)(e>>56)==d) mine[cnt++]=e&LOWBITS; } if(!cnt) continue;
      pours(key[a]); for(int s=0;s<np;s++) __builtin_prefetch(&slot[hashOf(to[s])&mask]);                                          // (prefetch = speed only)
      for(int s=0;s<np;s++){ int q=slot[hashOf(to[s])&mask]; if(q){ __builtin_prefetch(&key[q-1]); __builtin_prefetch(&list_[q-1]); } }
      for(int s=0;s<np;s++){ id[s]=number(to[s]); __builtin_prefetch(&pool[list_[id[s]].at]); }
      for(int s=0;s<np;s++){ List& T=list_[id[s]]; for(int l=0;l<cnt;l++){ u64 E=after(mine[l],s), *p=pool+T.at; if(E&H){ puts("too many jugs of one size"); return 1; }
          bool known=false; for(int i=0;i<T.size&&!known;i++) known=inside(p[i]&LOWBITS,E); if(known) continue;                     // a collection inside this one is listed already
          int w=0; for(int i=0;i<T.size;i++) if(!inside(E,p[i]&LOWBITS)) p[w++]=p[i]; T.size=w;                                     // drop collections that are now too big
          if(T.size==(2u<<T.cls)){ unsigned b=block(T.cls+1); memcpy(pool+b,p,8ul*T.size); spare[T.cls].push_back(T.at); T.at=b; T.cls++; p=pool+b; }
          p[T.size++]=E|((u64)(d+1)<<56); if(stamp[id[s]]!=(u8)(d+1)){ stamp[id[s]]=d+1; then.push_back(id[s]); } } } }
    now.swap(then); }
  long pairs=0; int longest=0; map<int,long> count; vector<set<u64>> can(n+1);
  for(size_t a=0;a<key.size();a++){ u64 J=sizes(key[a]); for(int i=0;i<list_[a].size;i++){ u64 e=pool[list_[a].at+i]; pairs++; count[e>>56]++; longest=max<int>(longest,e>>56);
      if(LOW==1) for(int t=1;t<=n;t++) if(holds(key[a],t)) can[t].insert(J+(e&LOWBITS)); } }
  printf("n=%d, sizes %d..%d: %zu arrangements, %ld pairs (arrangement, smallest collection)\n  pairs by length of the way:",n,LOW,n,key.size(),pairs); for(auto& c:count) printf(" %d:%ld",c.first,c.second);
  printf("\nRESULT n=%d low=%d: no puzzle with any number of jugs needs more than %d pours\n",n,LOW,longest);
  if(LOW==1){ int worst=0; printf("one amount: "); for(int t=1;t<=n;t++){ auto jugs=[](u64 J){ int k=0; for(;J;J>>=4) k+=J&15; return k; }; vector<u64> all(can[t].begin(),can[t].end()), least;
      stable_sort(all.begin(),all.end(),[&](u64 a,u64 b){ return jugs(a)<jugs(b); }); for(u64 J:all){ bool bigger=false; for(u64 K:least) if(inside(K,J)){ bigger=true; break; } if(!bigger) least.push_back(J); }
      int w=0; for(u64 J:least) w=max(w,fewest(J,t)); worst=max(worst,w); printf(" %d:%d (%zu collections)",t,w,least.size()); }
    printf("\nRESULT n=%d: one amount, if it can be measured at all, never needs more than %d pours, and some amount needs that many\n",n,worst); } }
