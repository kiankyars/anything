// Deliberately naive counter used only to test the fast engines: exact cover, always fills the first empty cell.
// g++ -O3 -march=native -o brute brute.cpp && ./brute 3 6 0 1 2 3      (prints 0)
// brute surface T fix c1 c2 c3 ...   surface: 0 flat 1 tube 2 ribbon 3 wreath; fix=0 none, 1: 1x1 pinned to cell (0,0), 2: 1x1 pinned to column 0
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std; typedef unsigned long long u64;
struct B{u64 w[7];}; static int T,S,n,NW; static int cnt[40]; struct P{B m;int k;}; static vector<P> at[448]; static u64 calls=0;
static int cell(int x,int y){
  if(S==0){ if(x>=T||y>=T) return -1; return y*T+x; } if(S==1){ if(y>=T) return -1; return y*T+x%T; }
  if(S==2){ if(y>=T) return -1; if(x>=T) return (T-1-y)*T+(x-T); return y*T+x; } return (y%T)*T+x%T; }
static u64 rec(const B&occ){ calls++; int c=-1; for(int i=0;i<NW;i++) if(~occ.w[i]){c=i*64+__builtin_ctzll(~occ.w[i]);break;} if(c<0||c>=T*T) return 1; u64 t=0;
  for(auto&p:at[c]) if(cnt[p.k]){ bool ok=true; for(int i=0;i<NW;i++) if(p.m.w[i]&occ.w[i]){ok=false;break;} if(!ok) continue; B q; for(int i=0;i<NW;i++)q.w[i]=occ.w[i]|p.m.w[i]; cnt[p.k]--; t+=rec(q); cnt[p.k]++; } return t; }
int main(int c,char**v){ S=atoi(v[1]);T=atoi(v[2]);int fix=atoi(v[3]);n=c-4;for(int i=1;i<=n;i++)cnt[i]=atoi(v[3+i]); NW=(T*T+63)/64;
  for(int k=1;k<=n&&k<=T;k++)for(int y=0;y<T;y++)for(int x=0;x<T;x++){ B m; memset(&m,0,sizeof m); bool ok=true; for(int i=0;i<k&&ok;i++)for(int j=0;j<k;j++){ int z=cell(x+i,y+j); if(z<0||((m.w[z>>6]>>(z&63))&1)){ok=false;break;} m.w[z>>6]|=1ull<<(z&63); } if(!ok) continue; if(k==1&&fix==1&&(x||y)) continue; if(k==1&&fix==2&&x) continue; for(int z=0;z<T*T;z++) if((m.w[z>>6]>>(z&63))&1) at[z].push_back({m,k}); }
  B occ; memset(&occ,0,sizeof occ); if(fix==1){occ.w[0]=1;cnt[1]--;} u64 r=rec(occ); printf("%llu calls %llu\n",r,calls); }
