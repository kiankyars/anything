// euler_dp W L HMAX : an independent count that uses NO structural insight about smallest islands.
// Counts ALL connected sets of squares with bounding box exactly W x L, by (number of cells n, number of lakes h), using only
// Euler's formula: for a connected island  h = 1 + 3n - b - V,  with b = touching pairs of squares, V = grid points touched by the island.
// The state is the row of W+1 most recent cells (the extra one is the diagonal neighbour) with the connectivity of its land cells,
// plus "top / left / right side of the box already touched". No distinction between sea and lake is made anywhere.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <map>
typedef uint64_t u64; typedef unsigned __int128 u128;
int W,L,HM;
struct Poly{ std::vector<u64> a; }; // dense table indexed [n][k], k = (3n-b-V) + OFF
struct S{ uint8_t d; uint8_t c[14]; uint8_t t,l,r; }; // d: diagonal cell land?; c: labels (0 water); t,l,r: sides touched
static u64 enc(S&s){ uint8_t mp[16]={0}; int nx=1; u64 k=0; for(int i=0;i<W;i++){int v=s.c[i]; if(v){if(!mp[v])mp[v]=nx++; v=mp[v];} k=k*8+v;} return (((k*2+s.d)*2+s.t)*2+s.l)*2+s.r; }
static S dec(u64 k){ S s; s.r=k&1;k>>=1;s.l=k&1;k>>=1;s.t=k&1;k>>=1;s.d=k&1;k>>=1; for(int i=W-1;i>=0;i--){s.c[i]=k&7;k>>=3;} return s; }
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);HM=atoi(argv[3]); int NM=W*L; const int OFF=8; // k = lakes(P) - pieces(P) + (unfinished bottom grid points), so -W/2-1 <= k <= HM+W+2
  const int KM=HM+OFF+W+3; int SZ=(NM+1)*(KM+1);
  std::unordered_map<u64,std::vector<u64>> cur,nxt; { S s; memset(&s,0,sizeof s); auto&v=cur[enc(s)]; v.assign(SZ,0); v[0*(KM+1)+OFF]=1; }
  std::map<std::pair<int,int>,u64> res; size_t peak=0;
  for(int r=0;r<L;r++)for(int c=0;c<W;c++){
    nxt.clear();
    for(auto&kv:cur){ S s0=dec(kv.first); if(c==0)s0.d=0; int up=s0.c[c],left=c?s0.c[c-1]:0; bool wasEmpty=true; for(int i=0;i<W;i++)if(s0.c[i])wasEmpty=false;
      for(int fill=0;fill<2;fill++){ S s=s0; int dk=0,dn=fill;
        bool touched=fill||up||left||s0.d; dk-=touched; // grid point at the upper left corner of this cell
        if(c==W-1)dk-=(fill||up);                       // grid point at the upper right corner on the right side of the box
        if(fill){ dk+=3; dk-=(up>0)+(left>0); int lab;
          if(up&&left){lab=up; for(int i=0;i<W;i++)if(s.c[i]==left)s.c[i]=up;} else if(up)lab=up; else if(left)lab=left; else {bool us[16]={0}; for(int i=0;i<W;i++)us[s.c[i]]=1; lab=1; while(us[lab])lab++;}
          s.c[c]=lab; if(r==0)s.t=1; if(c==0)s.l=1; if(c==W-1)s.r=1;
        } else { s.c[c]=0; if(up){ bool alive=false; for(int i=0;i<W;i++)if(i!=c&&s0.c[i]==up)alive=true; if(!alive)continue; } } // a piece may not die before the last row
        s.d=up>0; u64 e=enc(s); auto&v=nxt[e]; if(v.empty())v.assign(SZ,0);
        const auto&o=kv.second; for(int n=0;n+dn<=NM;n++)for(int k=0;k<=KM;k++){ u64 x=o[n*(KM+1)+k]; if(x){ int k2=k+dk; if(k2<0||k2>KM){ if(k2>KM)continue; fprintf(stderr,"OFF too small\n");return 1;} v[(n+dn)*(KM+1)+k2]+=x; } }
      } }
    cur.swap(nxt); if(cur.size()>peak)peak=cur.size();
  }
  for(auto&kv:cur){ S s=dec(kv.first); if(!(s.t&&s.l&&s.r))continue; int lab=0;bool ok=true; int bot=0; for(int i=0;i<W;i++)if(s.c[i]){if(!lab)lab=s.c[i];else if(lab!=s.c[i])ok=false; } if(!ok||!lab)continue;
    for(int i=0;i<=W;i++){ bool a=i>0&&s.c[i-1], b=i<W&&s.c[i]; bot+=(a||b); } // grid points on the bottom side
    for(int n=0;n<=NM;n++)for(int k=0;k<=KM;k++){u64 x=kv.second[n*(KM+1)+k]; if(x){int h=1+(k-OFF)-bot; res[{n,h}]+=x;}} }
  for(auto&p:res)if(p.first.second>=0&&p.first.second<=HM)printf("box %d %d n %d h %d count %llu\n",W,L,p.first.first,p.first.second,(unsigned long long)p.second);
  fprintf(stderr,"%d x %d peak states %zu\n",W,L,peak);
}
