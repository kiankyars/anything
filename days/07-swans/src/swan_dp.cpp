// swan_dp: exact count of "nearly perfect" islands in a w x l box, by a cell-by-cell transfer matrix.
//
// An island A = connected set of n unit squares with h lakes (holes), bounding box exactly w x l.
// Counting edges:  4n = 2b + p_out + p_lakes,   b >= n-1 (connected),  p_lakes >= 4h,  p_out >= 2(w+l).
// Hence            excess := n + 1 - 2h - (w+l)  = cycles + sum(p(lake)-4)/2 + (p_out-2(w+l))/2  >= 0.
// This program counts islands of excess 0 and 1 exactly, sorted by the number o of box cells that belong to the sea.
//   excess 0:                 h = ((w-1)(l-1) - o)/3        n = w+l-1+2h
//   excess 1 (kind 1 cycle):  h = ((w-1)(l-1) - o - 1)/3    n = w+l+2h
//   excess 1 (kind 2 domino lake): h = ((w-1)(l-1)-o-2)/3   n = w+l+2h
//   excess 1 (kind 3 notch in the coast): h = ((w-1)(l-1)-o-1)/3, n = w+l+2h
// Cell codes on the moving frontier: 0 sea (column has met no land yet), 1 sea (column has met land), 2 lake, 3.. land (component label)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
#include <cstring>
typedef unsigned __int128 u128; typedef uint64_t u64;
struct Map{ // open addressing hash map u128 -> u128
  std::vector<u128> K,V; std::vector<uint8_t> U; size_t mask,n;
  Map(size_t cap=1<<12){init(cap);} void init(size_t cap){K.assign(cap,0);V.assign(cap,0);U.assign(cap,0);mask=cap-1;n=0;}
  static inline u64 hsh(u128 k){u64 a=(u64)k,b=(u64)(k>>64);a^=b*0x9E3779B97F4A7C15ull;a^=a>>32;a*=0xD6E8FEB86659FD93ull;a^=a>>32;a*=0xD6E8FEB86659FD93ull;a^=a>>32;return a;}
  void add(u128 k,u128 v){ if(n*10>=(mask+1)*7)grow(); size_t i=hsh(k)&mask; while(U[i]&&K[i]!=k)i=(i+1)&mask; if(!U[i]){U[i]=1;K[i]=k;V[i]=v;n++;} else V[i]+=v; }
  void grow(){ Map m((mask+1)*2); for(size_t i=0;i<=mask;i++)if(U[i])m.add(K[i],V[i]); std::swap(*this,m); }
};
std::string str(u128 x){ if(!x)return "0"; std::string s; while(x){s+=char('0'+(int)(x%10));x/=10;} std::reverse(s.begin(),s.end()); return s; }
int W,L,OM,X;
struct St{ uint8_t c[28]; uint8_t row,kind,o; };
static inline u128 enc(St&s){ // canonical relabel + pack
  uint8_t mp[28]; memset(mp,0,sizeof mp); int nx=3; u128 k=0;
  for(int i=0;i<W;i++){ int v=s.c[i]; if(v>=3){ if(!mp[v])mp[v]=nx++; v=mp[v]; } k=(k<<4)|v; }
  return (((k<<1)|s.row)<<2|s.kind)<<6|s.o;
}
static inline void dec(u128 k,St&s){ s.o=k&63;k>>=6;s.kind=k&3;k>>=2;s.row=k&1;k>>=1; for(int i=W-1;i>=0;i--){s.c[i]=k&15;k>>=4;} }
template<class F> static inline void step(const St&s0,int r,int c,F emit){ // all legal ways to fill cell (r,c)
  int up=s0.c[c], left=c?s0.c[c-1]:0; bool leftSea=left<=1, lastc=(c==W-1);
  { // land
    St s=s0; int ex=0,kind=0;
    if(up==1){ex++;kind=3;}
    if(leftSea){ if(s.row){ex++;kind=3;} else s.row=1; }
    int lab;
    if(up>=3&&left>=3){ if(up==left){ex++;kind=1;lab=up;} else { lab=up; for(int i=0;i<W;i++)if(s.c[i]==left)s.c[i]=up; } }
    else if(up>=3)lab=up; else if(left>=3)lab=left;
    else { bool us[28]={0}; for(int i=0;i<W;i++)us[s.c[i]]=1; lab=3; while(us[lab])lab++; }
    s.c[c]=lab;
    if(ex==0||(ex==1&&X>=1&&s0.kind==0)){ if(ex)s.kind=kind; if(lastc)s.row=0; emit(s,2); }
  }
  bool closes=false; if(up>=3){ closes=true; for(int i=0;i<W;i++)if(i!=c&&s0.c[i]==up){closes=false;break;} }
  if(closes)return;
  if(up!=2&&left!=2&&s0.o<OM){ // sea
    St s=s0; s.c[c]=(up==0)?0:1; s.o++; if(!(lastc&&!s.row)){ if(lastc)s.row=0; emit(s,0); }
  }
  if(r>0&&r<L-1&&c>0&&!lastc&&up>=2&&left>=2){ // lake
    St s=s0; int ex=(up==2)+(left==2); s.c[c]=2;
    if(ex==0||(ex==1&&X>=1&&s0.kind==0)){ if(ex)s.kind=2; emit(s,1); }
  }
}
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);OM=atoi(argv[3]);X=atoi(argv[4]); // need W<=24
  Map cur; { St s; memset(&s,0,sizeof s); cur.add(enc(s),1); }
  size_t peak=0;
  for(int r=0;r<L;r++)for(int c=0;c<W;c++){
    Map nxt(std::max<size_t>(1<<12,(cur.mask+1)/2));
    for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ St s; dec(cur.K[i],s); u128 v=cur.V[i]; step(s,r,c,[&](St&t,int){ nxt.add(enc(t),v); }); }
    std::swap(cur,nxt); peak=std::max(peak,cur.n);
  }
  std::vector<std::vector<u128>> res(4,std::vector<u128>(OM+1,0));
  for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ St s; dec(cur.K[i],s); int lab=0;bool ok=true; for(int j=0;j<W;j++){int v=s.c[j]; if(v==0||v==2)ok=false; else if(v>=3){ if(!lab)lab=v; else if(lab!=v)ok=false; }} if(ok&&lab)res[s.kind][s.o]+=cur.V[i]; }
  for(int k=0;k<4;k++)for(int o=0;o<=OM;o++)if(res[k][o]){
    int t=(W-1)*(L-1)-o-(k>0)-(k==2); if(t%3){printf("BAD residue w%d l%d k%d o%d\n",W,L,k,o);return 1;} int h=t/3, n=W+L-1+2*h+(k>0);
    printf("box %d %d kind %d sea %d h %d n %d count %s\n",W,L,k,o,h,n,str(res[k][o]).c_str());
  }
  printf("done %d %d OM %d X %d peak %zu\n",W,L,OM,X,peak); return 0;
}
