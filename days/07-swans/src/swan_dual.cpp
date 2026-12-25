// swan_dual W L OM : second count of perfect islands (no waste) with bounding box exactly W x L and at most OM sea squares inside the box.
//
// swan_dp follows the pieces of LAND. This program never looks at land pieces: it follows the WATER.
// Join two lakes that touch at a corner, and join a lake to the sea if it touches a sea square at a corner. Then (planar duality)
//     land is in one piece        <=>  these joins never close a ring (a ring would cut off some land)
//     land has no closed loop     <=>  there is no 2x2 block of land, and every lake is linked to the sea through such joins
// So an island is perfect exactly when: no 2x2 block of land; every lake is one square with land on its four sides; in every row and column
// the sea squares lie only at the two ends; and lakes + sea form a TREE under the corner joins.
// Codes on the frontier: 0 sea above all land of its column, 1 land, 2 sea below land, 3 lake linked to the sea, 4.. groups of lakes not yet linked.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
typedef unsigned __int128 u128; typedef uint64_t u64;
struct Table{ std::vector<u128> K; std::vector<u64> V; size_t n,mask; // open addressing, value 0 = empty slot
  Table(size_t cap=4096):K(cap),V(cap,0),n(0),mask(cap-1){}
  static size_t h(u128 k){ u64 x=(u64)(k^(k>>61))*0xff51afd7ed558ccdull; x^=x>>33; x+=(u64)(k>>64)*0xc4ceb9fe1a85ec53ull; x*=0x9E3779B97F4A7C15ull; return x^(x>>29); }
  void add(u128 k,u64 v){ if(4*n>=3*(mask+1)){ Table t(2*(mask+1)); for(size_t i=0;i<=mask;i++)if(V[i])t.add(K[i],V[i]); std::swap(*this,t); }
    size_t i=h(k)&mask; while(V[i]&&K[i]!=k)i=(i+1)&mask; if(!V[i]){K[i]=k;n++;} V[i]+=v; } };
int W,L,OM;
struct St{ uint8_t a[26],corner,flag,o; }; // a[c]: newest square of column c; corner: square up-left of the next one; flag: row has 0 only sea yet, 1 met land, 2 ended in sea
static u128 pack(const St&s){ uint8_t m[32]={0}; int nx=4; u128 k=0; for(int i=0;i<=W;i++){ int v=i<W?s.a[i]:s.corner; if(v>=4){ if(!m[v])m[v]=nx++; v=m[v]; } k=k<<4|v; } return (k<<2|s.flag)<<6|s.o; }
static St unpack(u128 k){ St s; s.o=k&63;k>>=6; s.flag=k&3;k>>=2; s.corner=k&15;k>>=4; for(int i=W-1;i>=0;i--){s.a[i]=k&15;k>>=4;} return s; }
static void rename(St&s,int from,int to){ for(int i=0;i<W;i++)if(s.a[i]==from)s.a[i]=to; if(s.corner==from)s.corner=to; }
static bool isWater(int v){return v!=1;} static int group(int v){return v<3?3:v;} // sea counts as group 3
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);OM=atoi(argv[3]); Table cur; { St s; memset(&s,0,sizeof s); cur.add(pack(s),1); } size_t peak=0;
  for(int r=0;r<L;r++)for(int c=0;c<W;c++){ Table nxt(std::max<size_t>(4096,(cur.mask+1)/2)); bool last=c==W-1;
    for(size_t i=0;i<=cur.mask;i++)if(cur.V[i]){ const St s0=unpack(cur.K[i]); u64 ways=cur.V[i]; int up=s0.a[c],left=c?s0.a[c-1]:0,right=last?1:s0.a[c+1];
      auto finish=[&](St s,int code){ // write the square, let the old corner leave the picture
        int gone=s.corner; s.corner=s.a[c]; s.a[c]=code;
        if(gone>=4){ bool seen=s.corner==gone; for(int j=0;j<W;j++)seen|=s.a[j]==gone; if(!seen)return; } // lakes cut off from the sea for ever: a closed loop of land
        if(last){ if(!s.flag)return; s.flag=0; s.corner=0; } nxt.add(pack(s),ways); };
      if(s0.flag!=2&&up!=2&&!(c&&up==1&&left==1&&s0.corner==1)){ St s=s0; s.flag=1; finish(s,1); }              // land
      if(s0.o<OM&&up<3&&left<3){ St s=s0; bool ok=true; s.o++; if(s.flag)s.flag=2;                                // sea
        if(s.corner>=3){ if(s.corner==3)ok=false; else rename(s,s.corner,3); }
        if(ok&&!last&&s.a[c+1]>=3){ if(s.a[c+1]==3)ok=false; else rename(s,s.a[c+1],3); }
        if(ok)finish(s,up==0?0:2); }
      if(r>0&&r<L-1&&c>0&&!last&&up==1&&left==1){ St s=s0; int code=15; bool ok=true;                             // lake
        bool A=isWater(s.corner),B=isWater(right); int ga=group(s.corner),gb=group(right);
        if(A&&B){ if(ga==gb)ok=false; else { int keep=std::min(ga,gb),drop=std::max(ga,gb); rename(s,drop,keep); code=keep; } } else if(A)code=ga; else if(B)code=gb;
        if(ok)finish(s,code); } }
    std::swap(cur,nxt); peak=std::max(peak,cur.n); }
  std::vector<u64> res(OM+1,0);
  for(size_t i=0;i<=cur.mask;i++)if(cur.V[i]){ St s=unpack(cur.K[i]); bool ok=true; for(int j=0;j<W;j++)ok&=s.a[j]!=0; if(ok)res[s.o]+=cur.V[i]; }
  for(int o=0;o<=OM;o++)if(res[o])printf("dual %d %d sea %d count %llu\n",W,L,o,(unsigned long long)res[o]);
  printf("done %d %d OM %d peak %zu\n",W,L,OM,peak); }
