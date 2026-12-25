// ring_sampler.cpp : uniformly random snowflakes for the largest sizes, using the ring layers saved by strand_fast
// (order 1, corner last). A state after ring k tells the colours of the whole ring, so walking backwards only needs,
// for every ring, all states of the previous ring that turn into the current state when exactly this ring is laid on
// top; one of them is chosen with probability proportional to its exact count. The counts must add up - this is checked.
//
// usage: ring_sampler N layerdir seed n m      -> m lines "n ring1 ring2 ..." (bitmask per ring, bit i = cell i)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
static string str(u128 v){ if(!v) return "0"; string s; while(v){ s+=char('0'+(int)(v%10)); v/=10; } reverse(s.begin(),s.end()); return s; }
static const u32 BAD=0xFFFFFFFFu;
static int partnerOfFirst(u32 b,int m){ int d=0; for(int a=0;a<m;a++){ d+=(b>>a&1)?1:-1; if(!d) return a; } return -1; }
static int partnerOfLast(u32 b,int m){ int d=0; for(int a=m-1;a>=0;a--){ d+=(b>>a&1)?-1:1; if(!d) return a; } return -1; }
// lay a complete ring (bits: cell i of ring k is bit i-1 for i>=1, the corner is bit k-1) on a state of ring k-1
struct Move{ int op,m; }; // 0 keep 1 push 2 rotate 3 join
static void plan(u64 C,u64 ring,int k,vector<Move>&mv){ mv.clear(); int T=k-1; u64 D=C; auto walls=[](u64 c,int t){ return __builtin_popcountll(c^((c>>1)|((c&1)<<(t-1)))); };
  int m=walls(D,T); { int X=ring&1,L=(D>>(T-1))&1,R=D&1; int o=(L==R&&X!=L)?1:0; mv.push_back({o,m}); D|=(u64)X<<T; T++; if(o==1) m+=2; }
  for(int j=2;j<=k;j++){ int X=(ring>>(j-1))&1,L=(D>>(T-1))&1,old=D&1,R=(D>>1)&1; bool s1=L!=old,s2=old!=R; int o=(!s1&&!s2)?(X!=old?1:0): !s2?0: !s1?2: X==old?2:3; mv.push_back({o,m}); D=(D>>1)|((u64)X<<(T-1)); if(o==1) m+=2; if(o==3) m-=2; } }
static u32 run(u32 b,const vector<Move>&mv){ for(auto&q:mv){ int m=q.m; if(q.op==1) b|=1u<<m; else if(q.op==2) b=(b>>1)|(1u<<(partnerOfFirst(b,m)-1)); else if(q.op==3){ int f=partnerOfFirst(b,m); if(f==m-1) return BAD; int l=partnerOfLast(b,m); b|=1u<<f; b&=~(1u<<l); b=(b>>1)&((1u<<(m-2))-1); } } return b; }
struct Layer{ vector<u8> d; vector<size_t> cut; }; // chunk ends
static bool load(const string&dir,int k,Layer&L){ L.d.clear(); L.cut.clear(); if(k==1){ // ring 1: one occupied cell
    L.d.resize(8+4+5+1+32); u8*p=L.d.data(); u64 c=1; u32 n=1,h=1u<<20; memcpy(p,&c,8); memcpy(p+8,&n,4); memcpy(p+12,&h,4); p[16]=1; p[17]=1; L.cut.push_back(18); return true; }
  char nm[512]; snprintf(nm,sizeof nm,"%s/ring%02d.bin",dir.c_str(),k); FILE*f=fopen(nm,"rb"); if(!f) return false; u32 u; while(fread(&u,4,1,f)==1){ size_t o=L.d.size(); L.d.resize(o+u); if(fread(&L.d[o],1,u,f)!=u) exit(1); L.cut.push_back(o+u); } fclose(f); L.d.resize(L.d.size()+32); return true; }
template<class Fn,class Bl> static void scan(const Layer&L,Bl block,Fn rec){ const u8*p=L.d.data(),*e=p+(L.cut.empty()?0:L.cut.back()); while(p<e){ u64 C; u32 n; memcpy(&C,p,8); memcpy(&n,p+8,4); p+=12; bool use=block(C); for(u32 q=0;q<n;q++){ u32 h; memcpy(&h,p,4); int by=p[4]; const u8*c=p+5; int len=(h>>26)+1; if(use) rec(C,h&0xFFFFF,(int)((h>>20)&63),len,by,c); p=c+len*by; } } }
static inline u128 num(const u8*c,int by,int i){ u128 v=0; memcpy(&v,c+(size_t)i*by,by); return v; }
int main(int argc,char**argv){ int N=atoi(argv[1]); string dir=argv[2]; mt19937_64 rng(strtoull(argv[3],0,10)); int n=atoi(argv[4]),M=atoi(argv[5]);
  auto below=[&](u128 W){ int b=0; while(b<128&&(W>>b)) b++; u128 v; do{ v=((u128)rng()<<64)|rng(); if(b<128) v&=(((u128)1)<<b)-1; }while(v>=W); return v; };
  // pass 1: total number of finished patterns of size n, per ring
  auto finished=[&](u64 C,u32 b,int k){ int m=__builtin_popcountll(C^((C>>1)|((C&1)<<(k-1)))); if(!m) return (bool)(C&1); if(C&1) return b==(0x55555555u&((1u<<m)-1)); u32 f=1; for(int a=1;a+1<m;a+=2) f|=1u<<a; return b==f; };
  vector<u128> tot(N+1,0); Layer L; int kmax=0; for(int k=1;k<=N&&k<=n;k++){ if(!load(dir,k,L)) break; kmax=k; scan(L,[](u64){return true;},[&](u64 C,u32 b,int lo,int len,int by,const u8*c){ if(n>=lo&&n<lo+len&&finished(C,b,k)) tot[k]+=num(c,by,n-lo); }); }
  u128 W=0; for(int k=1;k<=kmax;k++) W+=tot[k]; fprintf(stderr,"n=%d total %s\n",n,str(W).c_str());
  struct S{ int k; u128 pick; u64 C; u32 b; int s; u128 cnt; vector<u64> rings; bool on; }; vector<S> z(M); for(auto&x:z){ u128 v=below(W); int k=1; while(v>=tot[k]){ v-=tot[k]; k++; } x.k=k; x.pick=v; x.on=false; x.rings.assign(N+1,0); }
  for(int k=kmax;k>=1;k--){ // targets living on ring k: either starting here or coming from ring k+1
    if(!load(dir,k,L)) return 1; vector<int> start,cont; for(int i=0;i<M;i++){ if(z[i].on) cont.push_back(i); else if(z[i].k==k) start.push_back(i); }
    vector<vector<pair<u128,pair<u64,u32>>>> cand(M); vector<vector<Move>> mv(M); vector<char> ok(M);
    vector<u128> acc(M,0); u128 seen=0; vector<S> nz=z;
    // continuing samples: find all states of ring k that become (C,b) when ring k+1 = C is laid on them
    scan(L,[&](u64 C){ for(int i:cont) plan(C,z[i].C,k+1,mv[i]); return true; },[&](u64 C,u32 b,int lo,int len,int by,const u8*c){
      if(!start.empty()&&n>=lo&&n<lo+len&&finished(C,b,k)){ u128 v=num(c,by,n-lo); for(int i:start) if(z[i].pick>=seen&&z[i].pick<seen+v){ nz[i].on=true; nz[i].C=C; nz[i].b=b; nz[i].s=n; nz[i].cnt=v; } seen+=v; }
      for(int i:cont){ int sp=z[i].s-__builtin_popcountll(z[i].C); if(sp<lo||sp>=lo+len) continue; if(run(b,mv[i])!=z[i].b) continue; u128 v=num(c,by,sp-lo); if(v){ acc[i]+=v; cand[i].push_back({acc[i],{C,b}}); } } });
    for(int i:cont){ if(acc[i]!=z[i].cnt){ fprintf(stderr,"backward check failed: ring %d sample %d %s vs %s\n",k,i,str(acc[i]).c_str(),str(z[i].cnt).c_str()); return 1; } u128 v=below(acc[i]); size_t g=0; while(cand[i][g].first<=v) g++; nz[i].cnt=cand[i][g].first-(g?cand[i][g-1].first:0); nz[i].C=cand[i][g].second.first; nz[i].b=cand[i][g].second.second; nz[i].s=z[i].s-__builtin_popcountll(z[i].C); }
    z=nz; for(auto&x:z) if(x.on) x.rings[k]= k==1? 1 : ((x.C&((1ULL<<(k-1))-1))<<1)|(x.C>>(k-1)); }
  for(auto&x:z){ printf("%d",n); for(int k=1;k<=x.k;k++) printf(" %llu",(unsigned long long)x.rings[k]); printf("\n"); } }
