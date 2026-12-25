// all_jugs.cpp -- the hardest milk puzzle with n pints and ANY number of jugs of ANY sizes.
//
// Rules: jug S (big enough for everything) starts with all n pints; all other jugs start empty.
// A pour goes from one jug to another until the first is empty or the second is full.
// Capacities 1..n are enough ("n" stands for "n or more": such a jug never overflows).
//
// Idea: breadth-first search over PAIRS (arrangement s, shopping list u).
//   s = which jugs are non-empty and what they hold (equal jugs are interchangeable; S is special),
//   u = for each capacity, the largest number of jugs of that size that were non-empty at the same moment so far.
// A sequence of pours can be carried out with a jug collection C exactly when u <= C, size by size.
// A pair (s,u) is dropped if some (s,u') with u' <= u was found before (it is no slower and needs no jug more).
// So a pair kept at step d says: "with exactly the jugs u, arrangement s takes exactly d pours", and every
// puzzle (C,s) that takes d pours is represented by a pair kept at step d.  Hence
//      M(n) = the last step at which a pair is kept = the hardest puzzle over all jug collections,
//      A(n) = the same with "some jug holds exactly t pints" (1<=t<=n) in place of a full arrangement.
//
// Build: g++ -O3 -march=native -std=c++17 -o all_jugs all_jugs.cpp
// Run:   ./all_jugs n low hash_bits pool_millions      e.g.  ./all_jugs 8 1 20 20     (1 s)
//        low = smallest capacity allowed. low=2 is enough for M(n) once M(n) >= 2n-1, because with a 1-pint jug every
//        arrangement can be made pint by pint in at most 2n-1 pours.   ./all_jugs 10 2 22 400  (1-2 min, 0.7 GB)
#include <bits/stdc++.h>
#include <sys/mman.h>
#ifdef __AVX512F__
#include <immintrin.h>
#endif
using namespace std;
typedef unsigned long long u64; typedef unsigned int u32;
static int n, LOW, pid[17][17], pc[256], px[256];   // pid[c][x] = code of "a jug of capacity c holding x"

struct St { int m; unsigned char id[18]; };          // codes sorted in decreasing order
static inline void rem(St& s,int i){ for(int j=i;j+1<s.m;j++) s.id[j]=s.id[j+1]; s.m--; }
static inline void add(St& s,int v){ int j=s.m++; while(j>0&&s.id[j-1]<v){ s.id[j]=s.id[j-1]; j--; } s.id[j]=v; }
// 64-bit key: jugs with >=2 pints take 7 bits, jugs with 1 pint take 4 bits (good up to n=12)
static inline u64 enc(const St& s){ u64 r=0; int p=0,q=0; for(int i=0;i<s.m;i++){ if(s.id[i]>=16){r=r<<7|s.id[i];p++;} else {r=r<<4|s.id[i];q++;} } return (r<<7)|(p<<4)|q; }
static inline void dec(u64 r,St& s){ int q=r&15,p=(r>>4)&7; r>>=7; s.m=p+q; for(int i=p+q-1;i>=p;i--){s.id[i]=r&15;r>>=4;} for(int i=p-1;i>=0;i--){s.id[i]=r&127;r>>=7;} }

struct Map { vector<u64> key; vector<u32> val; size_t mask; u32 cnt=0;
  void init(int b){ key.assign(1ull<<b,~0ull); val.resize(1ull<<b); mask=(1ull<<b)-1; }
  static inline u64 hs(u64 k){ k^=k>>31; k*=0x9E3779B97F4A7C15ull; k^=k>>29; return k; }
  u32 get(u64 k,bool& isnew){ size_t h=hs(k)&mask; while(key[h]!=~0ull){ if(key[h]==k){isnew=false;return val[h];} h=(h+1)&mask; }
    key[h]=k; val[h]=cnt++; isnew=true; if((size_t)cnt*10>mask*9){puts("hash table full");exit(1);} return cnt-1; } };

// lists of shopping lists live in one big pool, in blocks of growing size
static u64 *pool; static size_t poolTop=0, poolCap; static vector<u32> cls; static vector<vector<u32>> freeBlocks;
static u32 allocBlock(int c){ if(!freeBlocks[c].empty()){u32 r=freeBlocks[c].back();freeBlocks[c].pop_back();return r;}
  u32 r=poolTop; poolTop+=cls[c]; if(poolTop>poolCap){puts("pool full");exit(1);} return r; }
struct Node { u32 ptr,sz,done,stamp; unsigned char c; };

// u is packed in 5-bit fields (4-bit count + guard bit).  w<=v in every field  <=>  no guard bit is borrowed in (v|G)-w
static u64 G=0;
static inline bool dominated(const u64* L,u32 sz,u64 v){
  u32 i=0;
#ifdef __AVX512F__
  __m512i V=_mm512_set1_epi64((long long)(v|G)), GG=_mm512_set1_epi64((long long)G);
  for(;i+8<=sz;i+=8){ __m512i r=_mm512_and_si512(_mm512_sub_epi64(V,_mm512_loadu_si512(L+i)),GG); if(_mm512_cmpeq_epi64_mask(r,GG)) return true; }
#endif
  for(;i<sz;i++) if((((v|G)-L[i])&G)==G) return true;
  return false; }

int main(int argc,char** argv){
  if(argc<5){ puts("usage: all_jugs n low hash_bits pool_millions"); return 1; }
  n=atoi(argv[1]); LOW=atoi(argv[2]); int bits=atoi(argv[3]); poolCap=atol(argv[4])*1000000ul;
  int k=16; for(int c=1;c<=n;c++) for(int x=1;x<=c;x++){ int id=(x==1)?c:k++; pid[c][x]=id; pc[id]=c; px[id]=x; }
  int nf=n-LOW+1; if(k>128||nf*5>60){ puts("n too large"); return 1; }
  for(int i=0;i<nf;i++) G|=16ull<<(5*i);
  pool=(u64*)mmap(0,poolCap*8,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0);
  for(u32 a=2;a<(1u<<22);a*=2){ cls.push_back(a); cls.push_back(a+a/2); } freeBlocks.resize(cls.size());
  Map M; M.init(bits); vector<Node> nd; vector<u64> code;
  auto idx=[&](u64 e){ bool nw; u32 i=M.get(e,nw); if(nw){ Node a{allocBlock(0),0,0,0,0}; nd.push_back(a); code.push_back(e);} return i; };
  auto push=[&](u32 j,u64 v){ Node& a=nd[j]; if(a.sz==cls[a.c]){ u32 np=allocBlock(a.c+1); memcpy(pool+np,pool+a.ptr,a.sz*8ul); freeBlocks[a.c].push_back(a.ptr); a.ptr=np; a.c++; } pool[a.ptr+a.sz++]=v; };
  // statistics
  vector<int> best(80,-1); vector<long> many(80,0); vector<u64> bu(80),bs(80);           // by number of jugs
  vector<vector<u64>> amt(n+1); vector<int> At(n+1,-1); vector<u64> Atu(n+1,0);          // by amount t
  vector<pair<u64,u64>> last,prev;
  auto show=[&](u64 u,u64 cs){ printf(" S"); for(int c=n;c>=LOW;c--) for(int z=0;z<(int)((u>>(5*(c-LOW)))&15);z++) printf(" %d",c);
    printf("  goal"); St s; dec(cs,s); int sum=0; for(int i=0;i<s.m;i++){ printf(" %d/%d",px[s.id[i]],pc[s.id[i]]); sum+=px[s.id[i]]; } printf("  S=%d\n",n-sum); };
  St e0; e0.m=0; u32 s0=idx(enc(e0)); push(s0,0); vector<u32> fr{s0},fr2,en; int d=0; size_t total=0;
  while(!fr.empty()){
    en.resize(fr.size()); last.clear(); size_t newl=0;
    for(size_t f=0;f<fr.size();f++){ Node& a=nd[fr[f]]; en[f]=a.sz; newl+=a.sz-a.done; } total+=newl;
    for(size_t f=0;f<fr.size();f++){ Node& a=nd[fr[f]]; u64 cs=code[fr[f]]; St s; dec(cs,s); unsigned mask=0; int sum=0;
      for(int i=0;i<s.m;i++){ mask|=1u<<px[s.id[i]]; sum+=px[s.id[i]]; } mask|=1u<<(n-sum);
      for(u32 l=a.done;l<en[f];l++){ u64 u=pool[a.ptr+l]; int kk=1; for(u64 z=u;z;z>>=5) kk+=z&15;
        if(d>best[kk]){ best[kk]=d; many[kk]=0; bu[kk]=u; bs[kk]=cs; } many[kk]++; if(newl<300) last.push_back({u,cs});
        for(int t=1;t<=n;t++) if((mask>>t&1)&&!dominated(amt[t].data(),amt[t].size(),u)){ amt[t].push_back(u); if(d>At[t]){At[t]=d;Atu[t]=u;} } } }
    printf("step %d: %zu new pairs, %zu arrangements seen\n",d,newl,code.size()); fflush(stdout); prev=last; d++; fr2.clear();
    for(size_t f=0;f<fr.size();f++){ u32 si=fr[f], a0=nd[si].done, a1=en[f]; St s; dec(code[si],s); int cnt[17]={0}, sum=0;
      for(int i=0;i<s.m;i++){ cnt[pc[s.id[i]]]++; sum+=px[s.id[i]]; } int S=n-sum;
      auto visit=[&](const St& t,int newc){           // newc: capacity of a jug that has just stopped being empty (0 = none)
        u32 j=idx(enc(t)); u64 fm=0,fv=0; if(newc){ int sh=5*(newc-LOW); fv=(u64)(cnt[newc]+1)<<sh; fm=31ull<<sh; }
        for(u32 l=a0;l<a1;l++){ u64 v=pool[nd[si].ptr+l]; if(newc&&(v&fm)<fv) v=(v&~fm)|fv; const Node& b=nd[j];
          if(dominated(pool+b.ptr,b.sz,v)) continue; push(j,v); if(nd[j].stamp!=(u32)d){ nd[j].stamp=d; fr2.push_back(j); } } };
      if(S) for(int c=LOW;c<=n;c++){ St t=s; add(t,pid[c][min(S,c)]); visit(t,c); }                      // S -> empty jug
      for(int i=0;i<s.m;i++){ if(i&&s.id[i]==s.id[i-1]) continue; int c=pc[s.id[i]], x=px[s.id[i]];
        if(S&&x<c){ St t=s; rem(t,i); add(t,pid[c][x+min(S,c-x)]); visit(t,0); }                         // S -> jug i
        { St t=s; rem(t,i); visit(t,0); }                                                                // jug i -> S
        for(int e=LOW;e<=n;e++) if(e!=c){ St t=s; rem(t,i); int m=min(x,e); if(x>m) add(t,pid[c][x-m]); add(t,pid[e][m]); visit(t,e); } // -> empty jug
        for(int j=0;j<s.m;j++){ if(j==i) continue; if(j&&s.id[j]==s.id[j-1]&&j-1!=i) continue; if(j>=2&&j-1==i&&s.id[j]==s.id[j-2]) continue;
          int e=pc[s.id[j]], y=px[s.id[j]], m=min(x,e-y); if(!m) continue; St t; t.m=0; for(int z=0;z<s.m;z++) if(z!=i&&z!=j) t.id[t.m++]=s.id[z];
          if(x>m) add(t,pid[c][x-m]); add(t,pid[e][y+m]); visit(t,0); } }                                // jug i -> jug j
      nd[si].done=a1; }
    fr.swap(fr2); }
  printf("RESULT n=%d low=%d hardest=%d arrangements=%zu pairs=%zu\n",n,LOW,d-1,code.size(),total);
  printf("hardest puzzles (%zu pairs; pairs with useless spare jugs may appear too):\n",prev.size()); for(auto& p:prev) show(p.first,p.second);
  for(int kk=1;kk<80;kk++) if(best[kk]>=0){ printf("jugs=%d hardest puzzle that uses all of them=%d (%ld pairs) e.g.",kk,best[kk],many[kk]); show(bu[kk],bs[kk]); }
  int An=0; printf("amounts:"); for(int t=1;t<=n;t++){ printf(" %d:%d",t,At[t]); An=max(An,At[t]); } printf("\nRESULT n=%d low=%d hardest amount takes %d;",n,LOW,An);
  for(int t=1;t<=n;t++) if(At[t]==An){ printf(" t=%d with S",t); for(int c=n;c>=LOW;c--) for(int z=0;z<(int)((Atu[t]>>(5*(c-LOW)))&15);z++) printf(" %d",c); printf(";"); } printf("\n");
}
