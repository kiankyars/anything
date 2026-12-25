// hex_dp W L : counts ALL connected sets of hexagons with axial extents exactly W x L, by (cells n, lakes h), for n small enough to
// matter:  keeps (n,h) only if n <= cap(h) = 2h+1+ceil(sqrt(12h-3)) (the honeycomb construction) for some reachable h <= HM.
// Only Euler's formula is used: lakes = 1 - n + (touching pairs) - (triples of mutually touching cells).
// With an extra argument "list n h" it writes out all such islands with n cells and h lakes (rows separated by '/').
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>
#include <unordered_map>
typedef uint64_t u64;
int W,L,HM,NM; int cap_[64];
struct S{ uint8_t c[16]; uint8_t t,l,r; int n,k; }; // k = pairs - triples - cells = lakes(P) - pieces(P)
static const int OFF=10;
static u64 enc(const S&s){ uint8_t mp[20]={0}; int nx=1; u64 q=0; for(int i=0;i<W;i++){int v=s.c[i]; if(v){if(!mp[v])mp[v]=nx++; v=mp[v];} q=q*8+v;} q=((q*2+s.t)*2+s.l)*2+s.r; q=q*128+s.n; return q*64+(s.k+OFF); }
static S dec(u64 q){ S s; s.k=(int)(q&63)-OFF;q>>=6; s.n=q&127;q>>=7; s.r=q&1;q>>=1;s.l=q&1;q>>=1;s.t=q&1;q>>=1; for(int i=W-1;i>=0;i--){s.c[i]=q&7;q>>=3;} return s; }
template<class F> static inline void step(const S&s0,int r,int c,F emit){
  int up=s0.c[c], left=c?s0.c[c-1]:0, ur=(c<W-1)?s0.c[c+1]:0; // for the first row everything above is water
  { S s=s0; s.n++; if(s.n<=NM){ s.k+= -1 + (up>0)+(left>0)+(ur>0) - (left&&up) - (up&&ur); int lab=0;
      if(up||left||ur){ lab=up?up:left?left:ur; for(int i=0;i<W;i++){ int v=s.c[i]; if(v&&(v==up||v==left||v==ur))s.c[i]=lab; } }
      else { bool us[20]={0}; for(int i=0;i<W;i++)us[s.c[i]]=1; lab=1; while(us[lab])lab++; }
      s.c[c]=lab; if(r==0)s.t=1; if(c==0)s.l=1; if(c==W-1)s.r=1; if(s.k<=HM)emit(s,1); } }
  { S s=s0; s.c[c]=0; if(up){ bool alive=false; for(int i=0;i<W;i++)if(i!=c&&s0.c[i]==up)alive=true; if(!alive)return; } emit(s,0); }
}
static bool fin(const S&s,int&h){ if(!(s.t&&s.l&&s.r))return false; int lab=0; for(int i=0;i<W;i++)if(s.c[i]){if(!lab)lab=s.c[i];else if(lab!=s.c[i])return false;} if(!lab)return false; h=1+s.k; return true; }
std::vector<std::unordered_map<u64,u64>> memo; int TN,TH; char G[32][32];
u64 comp(int pos,u64 q){ auto it=memo[pos].find(q); if(it!=memo[pos].end())return it->second; S s=dec(q); u64 t=0;
  int left=W*L-pos; if(s.n>TN||s.n+left<TN)t=0; else if(pos==W*L){ int h; t=fin(s,h)&&h==TH&&s.n==TN; } else step(s,pos/W,pos%W,[&](S&u,int){ t+=comp(pos+1,enc(u)); }); memo[pos][q]=t; return t; }
void walk(int pos,u64 q){ if(pos==W*L){ for(int r=0;r<L;r++){if(r)putchar('/'); fwrite(G[r],1,W,stdout);} putchar('\n'); return; } S s=dec(q); step(s,pos/W,pos%W,[&](S&u,int f){ u64 e=enc(u); if(comp(pos+1,e)){ G[pos/W][pos%W]=f?'#':'.'; walk(pos+1,e);} }); }
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);HM=atoi(argv[3]); for(int h=1;h<=HM;h++)cap_[h]=2*h+1+(int)std::ceil(std::sqrt(12.0*h-3)-1e-9); NM=cap_[HM];
  S s; memset(&s,0,sizeof s);
  if(argc>6){ TN=atoi(argv[5]);TH=atoi(argv[6]);NM=TN;HM=TH; memo.resize(W*L+1); u64 q=enc(s); if(comp(0,q))walk(0,q); return 0; }
  std::unordered_map<u64,u64> cur,nxt; cur[enc(s)]=1; size_t peak=0;
  for(int r=0;r<L;r++)for(int c=0;c<W;c++){ nxt.clear(); nxt.reserve(cur.size()*2); for(auto&kv:cur){ S t=dec(kv.first); step(t,r,c,[&](S&u,int){ nxt[enc(u)]+=kv.second; }); } cur.swap(nxt); peak=std::max(peak,cur.size()); }
  std::map<std::pair<int,int>,u64> res; for(auto&kv:cur){ S t=dec(kv.first); int h; if(fin(t,h)&&h>=1&&h<=HM&&t.n<=cap_[h])res[{h,t.n}]+=kv.second; }
  for(auto&p:res)printf("hex %d %d h %d n %d count %llu\n",W,L,p.first.first,p.first.second,(unsigned long long)p.second);
  printf("done %d %d peak %zu\n",W,L,peak);
}
