// corners.cpp : second, independent method ("from the four corners inwards").
// Level k of a corner = the short diagonal at distance k from that corner cell. For board size n=m+1 and k<m/2 the four
// corner triangles {level<=k} do not overlap and the way they see each other does not depend on n. We grow all partial
// placements level by level, merge those with the same future ("signature"), and close them in the middle for each n.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;
struct Q{signed char c,i,j;};
struct Cfg{ vector<Q> q; int E,Xh,Xl; };
typedef unsigned long long ull;
// corners 0=TL 1=TR 2=BR 3=BL ; local coords i=dist from top/bottom side, j=dist from left/right side
static inline int hp(int c){static int t[4]={1,0,3,2};return t[c];} // horizontal partner (shares rows)
static inline int vp(int c){static int t[4]={3,2,1,0};return t[c];} // vertical partner (shares columns)
static inline int op(int c){return c^2;}                             // opposite (shares long diagonals)
struct Info{int def; bool rowIn,colIn,diaIn;};
static Info look(const vector<Q>&v,int a){ // rays of queen a
  const Q&p=v[a]; bool r[8]={0};
  for(size_t b=0;b<v.size();b++) if((int)b!=a){const Q&w=v[b];
    if(w.c==p.c){ if(w.i==p.i) r[w.j<p.j?0:1]=1; else if(w.j==p.j) r[w.i<p.i?2:3]=1;
      else if(w.i+w.j==p.i+p.j) r[w.i<p.i?4:5]=1; else if(w.i-w.j==p.i-p.j) r[w.i<p.i?6:7]=1; }
    else if(w.c==hp(p.c)){ if(w.i==p.i) r[1]=1; }
    else if(w.c==vp(p.c)){ if(w.j==p.j) r[3]=1; }
    else { if(w.i-w.j==-(p.i-p.j)) r[7]=1; } }
  Info f; f.def=0; for(int t=0;t<8;t++) f.def+=r[t]; f.rowIn=r[1]; f.colIn=r[3]; f.diaIn=r[7]; return f; }
static int DEPTHCAP=99;
static string sig(const Cfg&s,int K,int*pU,int*pH,int*pN){
  // lines: rows top(0)/bottom(1) idx i ; cols left(0)/right(1) idx j; diag groups 0 (corners0,2) ,1 (corners1,3)
  static int rA[2][64],rB[2][64],cA[2][64],cB[2][64],dA[2][130],dB[2][130];
  memset(rA,0,sizeof rA);memset(rB,0,sizeof rB);memset(cA,0,sizeof cA);memset(cB,0,sizeof cB);memset(dA,0,sizeof dA);memset(dB,0,sizeof dB);
  for(auto&p:s.q){ int tb=(p.c>=2), lr=(p.c==1||p.c==2); (lr?rB:rA)[tb][p.i]++; (tb?cB:cA)[lr][p.j]++;
    int g=p.c&1, o=p.i-p.j; if(p.c>=2)o=-o; (p.c>=2?dB:dA)[g][o+64]++; }
  string S; char buf[64]; sprintf(buf,"E%dh%dl%d;",s.E,s.Xh,s.Xl); S+=buf; int U=0,H=0,N=0;
  for(int t=0;t<2;t++)for(int i=0;i<=K;i++){ if(!rA[t][i]&&!rB[t][i]){sprintf(buf,"r%d:%dU ",t,i);S+=buf;U++;} else if(rA[t][i]&&rB[t][i]){sprintf(buf,"r%d:%dB ",t,i);S+=buf;} }
  for(int t=0;t<2;t++)for(int i=0;i<=K;i++){ if(!cA[t][i]&&!cB[t][i]){sprintf(buf,"c%d:%dU ",t,i);S+=buf;U++;} else if(cA[t][i]&&cB[t][i]){sprintf(buf,"c%d:%dB ",t,i);S+=buf;} }
  for(int g=0;g<2;g++)for(int o=-K;o<=K;o++){ if(!dA[g][o+64]&&!dB[g][o+64]){sprintf(buf,"d%d:%dH ",g,o);S+=buf;H++;} else if(dA[g][o+64]&&dB[g][o+64]){sprintf(buf,"d%d:%dB ",g,o);S+=buf;} }
  vector<string> nd; for(size_t a=0;a<s.q.size();a++){Info f=look(s.q,a); if(f.def<2){ N+=2-f.def; sprintf(buf,"q%d(%d,%d)n%d%c%c%c ",s.q[a].c,s.q[a].i,s.q[a].j,2-f.def,f.rowIn?'-':'r',f.colIn?'-':'c',f.diaIn?'-':'d'); nd.push_back(buf);} }
  sort(nd.begin(),nd.end()); for(auto&x:nd) S+=x; if(pU)*pU=U; if(pH)*pH=H; if(pN)*pN=N; return S; }
static bool okAll(const vector<Q>&v){ for(size_t a=0;a<v.size();a++) if(look(v,a).def>2) return false; return true; }
static int lowExcess(const vector<Q>&v){ static int c[2][130]; memset(c,0,sizeof c); int x=0; for(auto&p:v){int o=p.i-p.j; if(p.c>=2)o=-o; if(c[p.c&1][o+64]++) x++;} return x; }
struct Node{Cfg s; ull cnt;};
typedef map<string,Node> Layer;
static void expand(const Cfg&s,int K,const function<void(const Cfg&)>&f){
  // add level K at the four corners
  function<void(int,Cfg)> go=[&](int c,Cfg t){
    if(c==4){ f(t); return; }
    // subset of cells of size 0..3 on this short diagonal
    if(t.E<4){ Cfg u=t; u.E++; go(c+1,u); }
    function<void(int,int,Cfg)> pick=[&](int from,int cnt,Cfg u){ // u has cnt queens on this diag
      for(int i=from;i<=K;i++){ Q q={(signed char)c,(signed char)i,(signed char)(K-i)}; if(min(i,K-i)>DEPTHCAP) continue; Cfg w=u; w.q.push_back(q); if(cnt>=1) w.Xh++; w.Xl=lowExcess(w.q);
        if(w.Xh+w.Xl>2) continue; if(!okAll(w.q)) continue; go(c+1,w); if(cnt<2&&w.Xh<2) pick(i+1,cnt+1,w); } };
    pick(0,0,t); };
  go(0,s); }
// closing on the real board
static ull close(const Cfg&s,int K,int m,vector<vector<pair<int,int>>>*out){
  int n=m+1; int rem=2*m-(int)s.q.size(); if(rem<0||rem>4) return 0; 
  vector<vector<char>> b(n,vector<char>(n,0)); vector<pair<int,int>> qs;
  for(auto&p:s.q){int i=p.c>=2?m-p.i:p.i,j=(p.c==1||p.c==2)?m-p.j:p.j; b[i][j]=1; qs.push_back({i,j});}
  auto deg=[&](int i,int j){int d=0; for(int a=-1;a<=1;a++)for(int c=-1;c<=1;c++) if(a||c){int x=i+a,y=j+c; while(x>=0&&x<n&&y>=0&&y<n){ if(b[x][y]){d++;break;} x+=a;y+=c;}} return d;};
  vector<pair<int,int>> cand; for(int i=0;i<n;i++)for(int j=0;j<n;j++){int S=i+j,D=i-j; if(S<=K||S>=2*m-K||D<=-(m-K)||D>=m-K) continue; b[i][j]=1; bool ok=deg(i,j)<=2; if(ok) for(auto&p:qs) if(deg(p.first,p.second)>2){ok=false;break;} b[i][j]=0; if(ok)cand.push_back({i,j});}
  ull tot=0; function<void(size_t,int)> rec=[&](size_t from,int r){ if(r==0){ for(auto&p:qs) if(deg(p.first,p.second)!=2) return; tot++; if(out) out->push_back(qs); return; }
    for(size_t x=from;x<cand.size();x++){ b[cand[x].first][cand[x].second]=1; qs.push_back(cand[x]); bool ok=true; for(auto&p:qs) if(deg(p.first,p.second)>2){ok=false;break;} if(ok) rec(x+1,r-1); qs.pop_back(); b[cand[x].first][cand[x].second]=0; } };
  rec(0,rem); return tot; }
int main(int argc,char**argv){ int KM=atoi(argv[1]); int verbose=argc>2?atoi(argv[2]):0; if(argc>3) DEPTHCAP=atoi(argv[3]);
  Layer L; { Cfg z; z.E=z.Xh=z.Xl=0; Node nd; nd.s=z; nd.cnt=1; L["start"]=nd; }
  for(int K=0;K<=KM;K++){ Layer N; for(auto&kv:L) expand(kv.second.s,K,[&](const Cfg&t){ int U,H,Ne; string S=sig(t,K,&U,&H,&Ne);
        // sanity: the two identities
        if(H!=t.E-2+t.Xl-t.Xh||2*U+Ne!=2*(t.E-2*t.Xh-t.Xl)){ printf("IDENTITY FAILS %s U%d H%d N%d\n",S.c_str(),U,H,Ne); exit(1);} 
        auto it=N.find(S); if(it==N.end()){Node nd; nd.s=t; nd.cnt=kv.second.cnt; N[S]=nd;} else it->second.cnt+=kv.second.cnt; });
    L.swap(N); ull tot=0; for(auto&kv:L) tot+=kv.second.cnt; 
    ull a=0,b=0; int ca=0,cb=0; for(auto&kv:L){ ull x=close(kv.second.s,K,2*K+1,0); a+=x*kv.second.cnt; ca+=x>0; x=close(kv.second.s,K,2*K+2,0); b+=x*kv.second.cnt; cb+=x>0; }
    printf("level %d: signatures %zu, partials %llu | n=%d labelled %llu (from %d states) | n=%d labelled %llu (from %d states)\n",K,L.size(),tot,2*K+2,a,ca,2*K+3,b,cb); fflush(stdout);
    if(verbose&&K==KM) for(auto&kv:L) printf("%8llu  %s\n",kv.second.cnt,kv.first.c_str()); }
}
