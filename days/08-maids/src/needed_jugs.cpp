// needed_jugs.cpp -- second, different computation of the hardest puzzle with n pints and ANY number of jugs.
//
// Step 1: for every arrangement g, find ALL minimal jug collections with which g can be made at all
//         (minimal = take one jug away and g becomes impossible). The number of pours is ignored in this step.
// Step 2: for every minimal collection, an ordinary breadth-first search with exactly those jugs gives the number of
//         pours for the arrangements it is minimal for.
// Extra jugs can only make a puzzle easier, so the largest number seen in step 2 is the hardest puzzle of all.
//
// Build: g++ -O3 -march=native -std=c++17 -o needed_jugs needed_jugs.cpp      Run: ./needed_jugs 8     (25 s)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64; typedef unsigned int u32;
static int n, pid[17][17], pc[200], px[200];                    // pid[c][x]: a jug of capacity c holding x
struct St { int m; unsigned char id[17]; };                      // non-empty jugs, codes in decreasing order
static u64 enc(const St& s){ u64 r=0; for(int i=0;i<s.m;i++) r=r<<6|s.id[i]; return r; }              // n<=10
static St dec(u64 r){ St s; unsigned char t[17]; int k=0; while(r){ t[k++]=r&63; r>>=6; } s.m=k; for(int i=0;i<k;i++) s.id[i]=t[k-1-i]; return s; }
static void rem(St& s,int i){ for(int j=i;j+1<s.m;j++) s.id[j]=s.id[j+1]; s.m--; }
static void add(St& s,int v){ int j=s.m++; while(j>0&&s.id[j-1]<v){ s.id[j]=s.id[j-1]; j--; } s.id[j]=v; }
// all pours from s; "empty jug" moves are offered for every capacity, the caller decides whether such a jug exists
template<class F> static void pours(const St& s,F f){
  int sum=0; for(int i=0;i<s.m;i++) sum+=px[s.id[i]]; int S=n-sum;
  if(S) for(int c=1;c<=n;c++){ St t=s; add(t,pid[c][min(S,c)]); f(t); }
  for(int i=0;i<s.m;i++){ if(i&&s.id[i]==s.id[i-1]) continue; int c=pc[s.id[i]], x=px[s.id[i]]; St r=s; rem(r,i);
    f(r);                                                                                   // back into S
    if(S&&x<c){ St t=r; add(t,pid[c][x+min(S,c-x)]); f(t); }                                // S into jug i
    for(int e=1;e<=n;e++) if(e!=c){ St t=r; int m=min(x,e); if(x>m) add(t,pid[c][x-m]); add(t,pid[e][m]); f(t); }
    for(int j=0;j<r.m;j++){ if(j&&r.id[j]==r.id[j-1]) continue; int e=pc[r.id[j]], y=px[r.id[j]], m=min(x,e-y); if(!m) continue;
      St t=r; rem(t,j); if(x>m) add(t,pid[c][x-m]); add(t,pid[e][y+m]); f(t); } } }
static bool leq(u64 a,u64 b){ for(int c=0;c<n;c++) if((a>>(4*c)&15)>(b>>(4*c)&15)) return false; return true; }
int main(int argc,char** argv){
  n=atoi(argv[1]); if(n>10) return 1; int k=1; for(int c=1;c<=n;c++) for(int x=1;x<=c;x++){ pid[c][x]=k; pc[k]=c; px[k]=x; k++; }
  unordered_map<u64,u32> id; vector<u64> code; vector<vector<u64>> need;                    // need[g] = minimal collections
  auto idx=[&](u64 e){ auto r=id.emplace(e,(u32)code.size()); if(r.second){ code.push_back(e); need.emplace_back(); } return r.first->second; };
  deque<pair<u32,u64>> Q; u32 s0=idx(0); need[s0].push_back(0); Q.push_back({s0,0});
  while(!Q.empty()){ u32 i=Q.front().first; u64 u=Q.front().second; Q.pop_front();
    if(find(need[i].begin(),need[i].end(),u)==need[i].end()) continue;                       // was beaten meanwhile
    pours(dec(code[i]),[&](const St& t){ int cnt[17]={0}; for(int a=0;a<t.m;a++) cnt[pc[t.id[a]]]++;
      u64 v=0; for(int c=1;c<=n;c++) v|=(u64)max<int>(u>>(4*(c-1))&15,cnt[c])<<(4*(c-1));
      u32 j=idx(enc(t)); auto& L=need[j]; for(u64 w:L) if(leq(w,v)) return;
      L.erase(remove_if(L.begin(),L.end(),[&](u64 w){ return leq(v,w); }),L.end()); L.push_back(v); Q.push_back({j,v}); }); }
  map<u64,vector<u32>> by; size_t pairs=0; for(u32 i=0;i<need.size();i++) for(u64 u:need[i]){ by[u].push_back(i); pairs++; }
  printf("n=%d arrangements=%zu minimal pairs=%zu minimal collections=%zu\n",n,code.size(),pairs,by.size());
  map<int,int> best; map<int,long> many; map<int,pair<u64,u64>> ex; vector<int> stamp(code.size(),0), dist(code.size(),0); int g=0; vector<u32> q;
  for(auto& kv:by){ u64 u=kv.first; int um[17], jugs=1; for(int c=1;c<=n;c++){ um[c]=u>>(4*(c-1))&15; jugs+=um[c]; }
    g++; q.assign(1,s0); stamp[s0]=g; dist[s0]=0;
    for(size_t h=0;h<q.size();h++){ u32 i=q[h]; pours(dec(code[i]),[&](const St& t){ int cnt[17]={0}; for(int a=0;a<t.m;a++) if(++cnt[pc[t.id[a]]]>um[pc[t.id[a]]]) return;
        u32 j=id.at(enc(t)); if(stamp[j]!=g){ stamp[j]=g; dist[j]=dist[i]+1; q.push_back(j); } }); }
    for(u32 i:kv.second){ if(stamp[i]!=g){ puts("inconsistent"); return 1; } if(!best.count(jugs)||dist[i]>best[jugs]){ best[jugs]=dist[i]; many[jugs]=0; ex[jugs]={u,code[i]}; } if(dist[i]==best[jugs]) many[jugs]++; } }
  int M=0; for(auto& b:best){ M=max(M,b.second); printf("jugs=%d hardest=%d (%ld) e.g. S",b.first,b.second,many[b.first]); u64 u=ex[b.first].first; for(int c=n;c>=1;c--) for(int z=0;z<(int)(u>>(4*(c-1))&15);z++) printf(" %d",c);
    St s=dec(ex[b.first].second); printf("  goal"); int sum=0; for(int i=0;i<s.m;i++){ printf(" %d/%d",px[s.id[i]],pc[s.id[i]]); sum+=px[s.id[i]]; } printf("  S=%d\n",n-sum); }
  printf("RESULT n=%d hardest=%d\n",n,M); }
