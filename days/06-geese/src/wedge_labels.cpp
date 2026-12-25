// wedge_labels.cpp : second, independently written counter for perfect (mirror-symmetric) snowflakes.
//
// It works in the 30-degree wedge between two neighbouring mirror lines. There ring k has the cells i = 0..k/2; i = 0 lies
// on one mirror line and, for even k, the last cell on the other. A cell on a mirror line stands for 6 hexagons (weight 1),
// every other cell for 12 (weight 2). Differences from cone_tm.cpp: the cells of a ring are visited from the other side
// (i = k/2 down to 0); a state is the colour of every rim cell plus the NAME of the connected piece it belongs to, for
// filled and empty cells alike, so nothing is assumed about planarity.
// Pruning: filled pieces separated by linked empty gaps must still be joined around all but one of these gaps. Going over a
// gap of g cells takes g+1 new cells of weight 2 (g if the gap ends at the cell placed last, which already sticks out).
// A gap at a mirror line only meets its own mirror image, so it is never the one to be bridged.
//
// usage: wedge_labels N [holes(0/1) [slack]]     prints n and the number of perfect snowflakes with 6n+1 hexagons
//   holes=1 also counts patterns with holes; slack weakens the pruning bound (for testing)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;
static string str(u128 v){ if(!v) return "0"; string s; while(v){ s+=char('0'+(int)(v%10)); v/=10; } reverse(s.begin(),s.end()); return s; }
struct Row{ u64 C; u128 L; u32 off; int lo,hi; };                     // colours, names (4 bits per run), counts for sizes lo..hi
static vector<Row> cur,nxt; static vector<u128> cc,nc; static vector<u32> slot; static size_t mask;
static size_t hashOf(u64 C,u128 L){ u64 h=C*0x9E3779B97F4A7C15ULL; h^=h>>31; h+=(u64)L; h*=0xBF58476D1CE4E5B9ULL; h^=h>>29; h+=(u64)(L>>64); h*=0x94D049BB133111EBULL; return h^(h>>32); }
int main(int argc,char**argv){
  int N=atoi(argv[1]), holes=argc>2?atoi(argv[2]):0, slack=argc>3?atoi(argv[3]):0; vector<u128> F(N+2,0); F[0]=1; F[1]=1; size_t peak=0;
  cur.push_back({1,0,0,1,1}); cc.push_back(1);                        // ring 1 filled
  for(int k=2;k<=N;k++){ int h=(k-1)/2,last=k/2;
    for(int i=last;i>=0;i--){                                         // rim: old cells 0..i-1, then new cells i..last
      bool ins=i>h; int T0=ins?last:last+1,T=last+1,w=(i==0||2*i==k)?1:2;
      size_t cap=1024; while(cap<cur.size()*4) cap*=2; slot.assign(cap,0); mask=cap-1; nxt.clear(); nc.clear();
      for(const Row&r:cur){ int name[48],q=-1; for(int p=0;p<T0;p++){ int c=(r.C>>p)&1; if(p==0||c!=(int)((r.C>>(p-1))&1)) q++; name[p]=2*(int)((r.L>>(4*q))&15)+c; }
        for(int x=0;x<2;x++){ int m[48]; memcpy(m,name,sizeof(int)*T0);
          int a[3]={ i<last?m[i+1]:-1, ins?-1:m[i], i>0?m[i-1]:-1 },t=99;   // neighbours: new cell i+1, old cells i and i-1
          for(int z:a) if(z>=0&&(z&1)==x) t=min(t,z);
          if(t<99){ for(int p=0;p<T0;p++) if((m[p]&1)==x&&(m[p]==a[0]||m[p]==a[1]||m[p]==a[2])) m[p]=t; } else t=60+x;
          if(!ins&&(m[i]&1)!=x){ bool alive=false; for(int p=0;p<T0;p++) if(p!=i&&m[p]==m[i]) alive=true; if(!alive&&!(holes&&x==1)) continue; } // lost piece or closed hole
          m[i]=t;
          int nm[64],cnt[2]={0,0}; fill(nm,nm+64,-1); u64 C=0; u128 L=0; int runs=0,sum[16]={0},big[16]={0},g=0; // rename in order of appearance
          for(int p=0;p<T;p++){ int c=m[p]&1; if(nm[m[p]]<0) nm[m[p]]=cnt[c]++; int z=nm[m[p]]; if(z>15||runs>31){ fprintf(stderr,"state too large\n"); return 1; }
            C|=(u64)c<<p; if(p==0||c!=(m[p-1]&1)){ L|=(u128)z<<(4*runs); runs++; g=0; } g++;
            if(!c&&(p==T-1||(m[p+1]&1))){ int cost=(p==T-1||p-g+1==0)?100000: p+1==i? 2*g : 2*(g+1); sum[z]+=cost; big[z]=max(big[z],cost); } } // a gap at a mirror line cannot be bridged
          size_t s=hashOf(C,L)&mask; while(slot[s]&&(nxt[slot[s]-1].C!=C||nxt[slot[s]-1].L!=L)) s=(s+1)&mask;
          int lo=r.lo+w*x;
          if(!slot[s]){ int need=-slack; for(int z=0;z<16;z++) need+=sum[z]-big[z]; int hi=N-max(0,need); if(lo>hi) continue;  // of linked gaps all but one must be bridged
            nxt.push_back({C,L,(u32)nc.size(),lo,hi}); nc.resize(nc.size()+hi-lo+1,0); slot[s]=(u32)nxt.size(); }
          Row&n=nxt[slot[s]-1]; if(lo<n.lo){ u32 o=(u32)nc.size(); nc.resize(o+n.hi-lo+1,0); for(int v=n.lo;v<=n.hi;v++) nc[o+v-lo]=nc[n.off+v-n.lo]; n.off=o; n.lo=lo; }
          for(int v=lo;v<=min(n.hi,r.hi+w*x);v++) nc[n.off+v-n.lo]+=cc[r.off+v-lo]; } }
      swap(cur,nxt); swap(cc,nc); peak=max(peak,cur.size()); }
    for(const Row&r:cur){ int q=-1; bool one=true; for(int p=0;p<=last;p++){ int c=(r.C>>p)&1; if(p==0||c!=(int)((r.C>>(p-1))&1)) q++; if(c&&((r.L>>(4*q))&15)) one=false; }
      if(one) for(int v=r.lo;v<=r.hi;v++) F[v]+=cc[r.off+v-r.lo]; }     // ring complete, all filled runs in one piece
    if(cur.empty()) break; }
  for(int n=0;n<=N;n++) printf("%d %s\n",n,str(F[n]).c_str());
  fprintf(stderr,"N=%d peak states %zu cpu %.1f s\n",N,peak,(double)clock()/CLOCKS_PER_SEC); }
