// direct.cpp -- an independent, deliberately plain check of the counts found by engine.cpp.
//   * lists the half walks with an ordinary depth-first search (no peeling, no projections, no reordering of rows),
//   * then compares EVERY half with EVERY half, 512 at a time, and adds up the pairs that share no row.
// usage: direct path a b   -> open paths with a+b steps    direct loop a b [i0 i1] -> closed loops with a+b steps
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std; typedef unsigned __int128 u128; typedef uint64_t u64;
static int nb[120][7]; static vector<string> rows;
struct Set{ u128 m; u64 w; };
static void dfs(int v,u128 seen,int left,int target,vector<u128>&out,u128 start){
  if(!left){ if(target<0) out.push_back(seen&~start); else if(v==target) out.push_back(seen&~start&~((u128)1<<v)); return; }
  for(int k=0;k<7;k++){ int t=nb[v][k]; if(seen>>t&1) continue; if(t==target&&left>1) continue; dfs(t,seen|(u128)1<<t,left-1,target,out,start); }
}
static vector<Set> halves(int steps,int target){ vector<u128> o; dfs(0,1,steps,target,o,1); sort(o.begin(),o.end()); vector<Set> r; for(auto m:o){ if(r.size()&&r.back().m==m) r.back().w++; else r.push_back({m,1}); } return r; }
static u64 disjoint_pairs(const vector<Set>&A,const vector<Set>&B,bool same){ // same: A and B are the same list, count each unordered pair of blocks once
  __m512i total=_mm512_setzero_si512(); size_t n=B.size(); u64 mw=0; for(auto&s:B) mw|=s.w; int np=64-__builtin_clzll(mw|1);
  vector<array<unsigned char,16>> el(A.size()); vector<int> len(A.size()); for(size_t i=0;i<A.size();i++){ int c=0; for(int v=0;v<120;v++) if(A[i].m>>v&1) el[i][c++]=v; len[i]=c; }
  for(size_t c=0;c<n;c+=512){ alignas(64) u64 row[120][8]={}, pl[40][8]={}; 
    for(size_t j=c;j<min(n,c+512);j++){ u64 bit=1ull<<(j&63); int q=(j-c)>>6; for(int v=0;v<120;v++) if(B[j].m>>v&1) row[v][q]|=bit; for(int p=0;p<np;p++) if(B[j].w>>p&1) pl[p][q]|=bit; }
    for(size_t i=same?c:0;i<A.size();i++){ __m512i U=_mm512_setzero_si512(); for(int z=0;z<len[i];z++) U=_mm512_or_si512(U,_mm512_load_si512(row[el[i][z]]));
      __m512i s=_mm512_setzero_si512(); for(int p=np-1;p>=0;p--) s=_mm512_add_epi64(_mm512_add_epi64(s,s),_mm512_popcnt_epi64(_mm512_andnot_si512(U,_mm512_load_si512(pl[p]))));
      total=_mm512_add_epi64(total,_mm512_mullo_epi64(s,_mm512_set1_epi64(A[i].w<<(same&&i>=c+512)))); } }
  return _mm512_reduce_add_epi64(total);
}
int main(int argc,char**argv){
  string p="12345"; map<string,int> id; do{ id[p]=rows.size(); rows.push_back(p);}while(next_permutation(p.begin(),p.end()));
  const int ch[7][2]={{0,-1},{1,-1},{2,-1},{3,-1},{0,2},{0,3},{1,3}}; // which neighbouring pairs swap
  for(int v=0;v<120;v++) for(int k=0;k<7;k++){ string q=rows[v]; for(int z=0;z<2;z++) if(ch[k][z]>=0) swap(q[ch[k][z]],q[ch[k][z]+1]); nb[v][k]=id[q]; }
  string mode=argv[1]; int a=atoi(argv[2]),b=atoi(argv[3]); if(a>b) swap(a,b);
  if(mode=="path"){ auto A=halves(a,-1),B=halves(b,-1); printf("path %d+%d: %zu x %zu sets, count %llu\n",a,b,A.size(),B.size(),(unsigned long long)disjoint_pairs(A,B,a==b)); }
  else { int i0=argc>4?atoi(argv[4]):1,i1=argc>5?atoi(argv[5]):120; u64 T=0; for(int x=i0;x<i1;x++) { auto A=halves(a,x),B=halves(b,x); T+=disjoint_pairs(A,B,a==b); } printf("loop %d+%d, meeting rows %d..%d: count %llu\n",a,b,i0,i1-1,(unsigned long long)T); }
}
