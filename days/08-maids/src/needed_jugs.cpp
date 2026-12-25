// needed_jugs.cpp -- second, different computation of the hardest puzzle with n pints and ANY number of jugs.
//
// Step 1: for every arrangement g, find ALL minimal jug collections with which g can be made at all
//         (minimal = take one jug away and g becomes impossible). The number of pours is ignored in this step.
// Step 2: for every minimal collection, an ordinary breadth-first search with exactly those jugs gives the number of
//         pours for the arrangements it is minimal for.
// Extra jugs can only make a puzzle easier, so the largest number seen in step 2 is the hardest puzzle of all.
//
// Build: g++ -O3 -march=native -std=c++17 -o needed_jugs needed_jugs.cpp
// Run:   ./needed_jugs 8        (3 s;  9 2: 15 s;  10 2: 3-4 minutes, 1 GB)
//        optional second number = smallest capacity allowed (2 = no 1-pint jugs. Enough if the answer is >= 2n-1, because
//        with a 1-pint jug the milk can be carried pint by pint in at most 2n-1 pours)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64; typedef unsigned int u32;
static int n, LOW=1, pid[17][17], pc[200], px[200];                    // pid[c][x]: a jug of capacity c holding x
struct St { int m; unsigned char id[17]; };                      // non-empty jugs, codes in decreasing order
static u64 enc(const St& s){ u64 r=0; for(int i=0;i<s.m;i++) r=r<<6|s.id[i]; return r; }              // n<=10
static St dec(u64 r){ St s; unsigned char t[17]; int k=0; while(r){ t[k++]=r&63; r>>=6; } s.m=k; for(int i=0;i<k;i++) s.id[i]=t[k-1-i]; return s; }
static void rem(St& s,int i){ for(int j=i;j+1<s.m;j++) s.id[j]=s.id[j+1]; s.m--; }
static void add(St& s,int v){ int j=s.m++; while(j>0&&s.id[j-1]<v){ s.id[j]=s.id[j-1]; j--; } s.id[j]=v; }
// all pours from s;  f(result, c): c = capacity of the empty jug that was poured into, 0 if none
template<class F> static void pours(const St& s,F f){
  int sum=0; for(int i=0;i<s.m;i++) sum+=px[s.id[i]]; int S=n-sum;
  if(S) for(int c=LOW;c<=n;c++){ St t=s; add(t,pid[c][min(S,c)]); f(t,c); }
  for(int i=0;i<s.m;i++){ if(i&&s.id[i]==s.id[i-1]) continue; int c=pc[s.id[i]], x=px[s.id[i]]; St r=s; rem(r,i);
    f(r,0);                                                                                 // back into S
    if(S&&x<c){ St t=r; add(t,pid[c][x+min(S,c-x)]); f(t,0); }                              // S into jug i
    for(int e=LOW;e<=n;e++) if(e!=c){ St t=r; int m=min(x,e); if(x>m) add(t,pid[c][x-m]); add(t,pid[e][m]); f(t,e); }
    for(int j=0;j<r.m;j++){ if(j&&r.id[j]==r.id[j-1]) continue; int e=pc[r.id[j]], y=px[r.id[j]], m=min(x,e-y); if(!m) continue;
      St t=r; rem(t,j); if(x>m) add(t,pid[c][x-m]); add(t,pid[e][y+m]); f(t,0); } } }
// a collection of jugs is a 64-bit word: 5 bits per capacity (4-bit number of jugs + 1 spare bit)
static u64 G=0; static inline bool leq(u64 a,u64 b){ return (((b|G)-a)&G)==G; }
static inline int num(u64 u,int c){ return u>>(5*(c-1))&15; }
int main(int argc,char** argv){
  n=argc>1?atoi(argv[1]):8; if(argc>2) LOW=atoi(argv[2]); if(n<1||n>10) return 1; int k=1; for(int c=1;c<=n;c++){ G|=16ull<<(5*(c-1)); for(int x=1;x<=c;x++){ pid[c][x]=k; pc[k]=c; px[k]=x; k++; } }
  // the map of all pours between all arrangements (unlimited jugs)
  unordered_map<u64,u32> id; vector<u64> code{0}, have; vector<size_t> first{0}; vector<u32> to; vector<unsigned char> grp; /* grp: where the pours into an empty c-jug end */ id[0]=0; vector<u32> tmp;
  for(size_t i=0;i<code.size();i++){ St s=dec(code[i]); u64 h=0; for(int a=0;a<s.m;a++) h+=1ull<<(5*(pc[s.id[a]]-1)); have.push_back(h); tmp.clear();
    pours(s,[&](const St& t,int c){ auto r=id.emplace(enc(t),(u32)code.size()); if(r.second) code.push_back(enc(t)); tmp.push_back(r.first->second|(u32)c<<28); });
    sort(tmp.begin(),tmp.end()); tmp.erase(unique(tmp.begin(),tmp.end()),tmp.end()); to.insert(to.end(),tmp.begin(),tmp.end()); first.push_back(to.size());
    if(tmp.size()>255){ puts("too many pours"); return 1; } for(int c=0,z=0;c<=n;c++){ while(z<(int)tmp.size()&&(int)(tmp[z]>>28)<=c) z++; grp.push_back(z); } }
  u32 N=code.size(); unordered_map<u64,u32>().swap(id); printf("n=%d arrangements=%u pours=%zu\n",n,N,to.size()); fflush(stdout);
  // step 1: need[g] = minimal collections. Collections are handled in order of size, so an accepted one is final.
  vector<vector<u64>> need(N); vector<vector<pair<u32,u64>>> todo(4*n+8); todo[0].push_back({0,0});
  for(size_t z=0;z<todo.size();z++){ for(size_t q=0;q<todo[z].size();q++){ u32 i=todo[z][q].first; u64 u=todo[z][q].second;
      bool old=false; for(u64 w:need[i]) if(leq(w,u)){ old=true; break; } if(old) continue; need[i].push_back(u);
      for(size_t e=first[i];e<first[i+1];e++){ u32 j=to[e]&0xfffffff; int c=to[e]>>28; u64 v=u; size_t y=z; if(c&&num(have[i],c)+1>num(u,c)){ v=u+(1ull<<(5*(c-1))); y++; }
        bool dom=false; for(u64 w:need[j]) if(leq(w,v)){ dom=true; break; } if(!dom) todo[y].push_back({j,v}); } }
    vector<pair<u32,u64>>().swap(todo[z]); if(z+1<todo.size()){ auto& T=todo[z+1]; sort(T.begin(),T.end()); T.erase(unique(T.begin(),T.end()),T.end()); } }
  vector<pair<u64,u32>> by; for(u32 i=0;i<N;i++){ for(u64 u:need[i]) by.push_back({u,i}); vector<u64>().swap(need[i]); } sort(by.begin(),by.end());
  size_t sets=0; for(size_t a=0;a<by.size();a++) sets+=(a==0||by[a].first!=by[a-1].first);
  printf("minimal pairs=%zu minimal collections=%zu   (%.1f s)\n",by.size(),sets,(double)clock()/CLOCKS_PER_SEC); fflush(stdout);
  // step 2
  vector<int> best(64,-1); vector<long> many(64,0); vector<pair<u64,u32>> ex(64); vector<u32> stamp(N,0), q; vector<unsigned short> dist(N,0); vector<char> want(N,0); u32 g=0;
  for(size_t a=0,b;a<by.size();a=b){ u64 u=by[a].first; int jugs=1; for(int c=1;c<=n;c++) jugs+=num(u,c); for(b=a;b<by.size()&&by[b].first==u;b++) want[by[b].second]=1;
    size_t left=b-a; g++; q.assign(1,0); stamp[0]=g; dist[0]=0;
    for(size_t h=0;h<q.size()&&left;h++){ u32 i=q[h]; if(want[i]){ want[i]=0; left--; if(dist[i]>best[jugs]){ best[jugs]=dist[i]; many[jugs]=0; ex[jugs]={u,i}; } if(dist[i]==best[jugs]) many[jugs]++; }
      const u32* P=&to[first[i]]; const unsigned char* E=&grp[(size_t)i*(n+1)]; const int di=dist[i]+1; const u64 room=u-have[i];
      for(int c=0;c<=n;c++){ if(c&&!num(room,c)) continue;                                        // no empty c-jug left
        for(int e=c?E[c-1]:0;e<E[c];e++){ u32 j=P[e]&0xfffffff; if(stamp[j]!=g){ stamp[j]=g; dist[j]=di; q.push_back(j); } } } }
    if(left){ puts("inconsistent"); return 1; } }
  int M=0; for(int z=1;z<64;z++) if(best[z]>=0){ M=max(M,best[z]); printf("jugs=%d hardest=%d (%ld) e.g. S",z,best[z],many[z]); for(int c=n;c>=1;c--) for(int y=0;y<num(ex[z].first,c);y++) printf(" %d",c);
    St s=dec(code[ex[z].second]); printf("  goal"); int sum=0; for(int i=0;i<s.m;i++){ printf(" %d/%d",px[s.id[i]],pc[s.id[i]]); sum+=px[s.id[i]]; } printf("  S=%d\n",n-sum); }
  printf("RESULT n=%d low=%d hardest=%d   (%.1f s)\n",n,LOW,M,(double)clock()/CLOCKS_PER_SEC); }
