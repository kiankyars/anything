// second_opinion MODE W TARGETS : a separate recount of the smallest islands, written by a second checker before reading the other programs here.
// It works straight from the definition. It sweeps the W-wide box square by square and remembers, for the newest square of every column,
// which piece of LAND or which body of WATER it belongs to, plus the number n of squares and h of finished lakes so far. Nothing else is assumed:
// an island counts if its land is one piece, it touches all four sides of the box, and it has exactly the wanted n and h.
//   MODE 1  all islands (W = short side). Also joins half-way states to their own mirror image or half turn: lines UD and R180.
//   MODE 2  islands with a left-right mirror, from half the box: lines LR.        MODE 3  islands with a diagonal mirror (W x W box): lines DIAG.
//   TARGETS a file with lines "h n". Output lines: NAME W H n h count, for every box W x H that could hold such an island.
// Only shortcut: n+1-2h-(W+H) = loops + sum over lakes (rows + columns it spans in pieces - 2) + inner sea pieces. The right side only grows during
// the sweep, so a state is dropped once it is too large; the same goes for the number of sea squares, which can be at most W*H-n-h.
// (Tested in a version where it can be switched off: the counts stay the same, and then equal a brute force over all sets of squares in boxes of up to 21 squares.)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64;
static inline u64 mix(u128 k){ u64 a=(u64)k^((u64)(k>>64)*0x9E3779B97F4A7C15ull); for(int i=0;i<2;i++){a^=a>>32;a*=0xD6E8FEB86659FD93ull;} return a^(a>>32); }
struct Ent{ u64 lo,hi,v; };
struct Tab{ vector<Ent> t; size_t mask=0,cnt=0;                                          // hash table state -> number of ways
  void init(size_t p){ t.assign(p,Ent{0,0,0}); mask=p-1; cnt=0; }
  void add(u128 k,u64 v){ if(cnt*10>=t.size()*6)grow(); u64 lo=(u64)k,hi=(u64)(k>>64); size_t i=mix(k)&mask;
    for(;;){ Ent&e=t[i]; if(!e.lo&&!e.hi){e={lo,hi,v};cnt++;return;} if(e.lo==lo&&e.hi==hi){e.v+=v;return;} i=(i+1)&mask; } }
  void grow(){ vector<Ent> o; o.swap(t); init(o.size()*2); for(auto&e:o)if(e.lo||e.hi)add(((u128)e.hi<<64)|e.lo,e.v); } };
// c[x]: 0 sea in a column without land so far, 1 other sea, 2..13 bodies of water that may become lakes, 16.. pieces of land. f[x]: that piece touches the mirror axis.
struct S{ int c[20],f[20],n,h,need; };                                                   // need (mode 3): line r still has no land
int mode,W,m;                                                                            // m = number of columns that are swept
static u128 packS(const S&s,int lo){ int mp[40]; memset(mp,-1,sizeof mp); int nw=2,nl=16; u128 k=1;     // rename pieces in order of appearance
  for(int x=0;x<m;x++){ int c=x<lo?1:s.c[x],f=x<lo?0:s.f[x]; if(c>=2){ if(mp[c]<0)mp[c]=c>=16?nl++:nw++; c=mp[c]; } else f=0; k=(k<<6)|(unsigned)(c|(f<<5)); }
  return ((((k<<8)|(unsigned)s.n)<<7)|(unsigned)s.h)<<1|(unsigned)s.need; }
static void unpackS(u128 k,S&s){ s.need=(int)(k&1);k>>=1; s.h=(int)(k&127);k>>=7; s.n=(int)(k&255);k>>=8; for(int x=m-1;x>=0;x--){int v=(int)(k&63);k>>=6;s.c[x]=v&31;s.f[x]=v>>5;} }
struct Target{ int H,n,h,d,D; }; vector<Target> tg; int Hmax,maxD[64][8],extra;
map<array<int,3>,u64> res,resR,resU; set<array<int,3>> want;
static void accept(int H,int n,int h,u64 v){ if(want.count({H,n,h}))res[{H,n,h}]+=v; }
static int wt(int r,int x){ return mode==1?1:mode==2?(((W&1)&&x==m-1)?1:2):(x==r?1:2); } // how many squares of the whole island this one stands for
// put land or water on square (r,x); false = this state is dead or finished
static bool step(const S&a,int r,int x,bool land,S&s,u64 v){
  s=a; const int UP=19,T=land?30:14; int lo=mode==3?r:0; bool axis=(mode==2&&x==m-1)||(mode==3&&x==r),hasL=mode==3?x>r:x>0,finish=false;
  int U=r?a.c[x]:0; s.c[UP]=U; s.f[UP]=r?a.f[x]:0; s.c[x]=T; s.f[x]=axis;
  auto each=[&](auto fn){ for(int y=lo;y<m;y++)fn(y); fn(UP); };
  auto join=[&](int A,int B){ if(A==B)return; int fl=0; each([&](int y){if(s.c[y]==A||s.c[y]==B)fl|=s.f[y];}); each([&](int y){if(s.c[y]==A)s.c[y]=B; if(s.c[y]==B)s.f[y]=fl;}); };
  if(land){ if(U>=16)join(U,T); if(hasL&&s.c[x-1]>=16)join(s.c[x-1],T); s.n+=wt(r,x); if(mode==3&&x>r)s.need=0; }
  else { bool out=r==0||(mode==1&&(x==0||x==W-1))||(mode==2&&x==0)||(mode==3&&x==m-1);   // water on the rim is sea
    if(r){ if(U>=2&&U<16)join(U,T); else if(U<=1)out=true; }
    if(hasL){ int L=s.c[x-1]; if(L!=T){ if(L>=2&&L<16)join(L,T); else if(L<=1)out=true; } }
    if(out){ each([&](int y){if(s.c[y]==T){s.c[y]=1;s.f[y]=0;}}); s.c[x]=U==0?0:1; s.f[x]=0; } }
  auto leave=[&](int code,int fl)->bool{                                                 // a square leaves the frontier: is its piece complete?
    if(code<2)return true; for(int y=lo;y<m;y++)if(s.c[y]==code)return true;
    if(code<16){ s.h+=(fl||mode==1)?1:2; return true; }                                  // water shut in for ever = a lake
    if(mode!=3)return false;                                                             // land cut off
    for(int y=lo;y<m;y++)if(s.c[y]>=16)return false; if(!fl)return false; finish=true; return true; };
  if(r&&!leave(s.c[UP],s.f[UP]))return false;
  if(mode==3&&x==r+1){ int dc=s.c[r],df=s.f[r]; if(dc==0&&!land)s.need=1; lo=r+1; if(!leave(dc,df))return false; }
  if(finish){ bool ok=!s.need; for(int y=lo;y<m;y++)if(s.c[y]==0)ok=false; if(ok)accept(W,s.n,s.h,v); return false; }
  return true; }
static bool keep(const S&s,int r,int x){                                                 // the shortcut described at the top
  int lo=mode==3?(x==r?r:r+1):0,cnt[32]={0},cw[32]={0},fl[32]={0},V=0;
  for(int y=lo;y<m;y++){ int c=s.c[y]; if(c==0)V+=mode==2?wt(r,y):1; else if(c>=2){cnt[c]++;cw[c]+=mode==2?wt(r,y):2;fl[c]|=s.f[y];} }
  int K=0,open=0,minus=0,cur=s.c[x]; bool prog=x<m-1;
  for(int c=2;c<32;c++)if(cnt[c]){ if(c>=16){K+=mode==1?1:(fl[c]?1:2);continue;} int p=c==cur&&prog;
    if(mode==1){open++;minus+=max(0,2-cnt[c]-p);} else if(!fl[c]){open+=2;minus+=2*max(0,2-cnt[c]-(p&&!(mode==3&&x==r)));} else {open++; if(mode==2)minus+=max(0,2-cw[c]-p);} }
  int R,C,done;
  if(mode==3){ int others=0; for(int y=r+1;y<m;y++)others+=s.c[y]!=0; C=R=r+(x==r?s.c[r]!=0:!s.need)+others; done=0; for(int i=0;i<r;i++)done+=1+2*(m-1-i); done+=1+2*(x-r); }
  else { C=W-V; bool any=false; for(int y=0;y<=x;y++)any|=s.c[y]>=16; if(mode==1){R=r+any;done=r*W+x+1;} else {R=x<m-1?r+2*any:r+any;done=r*W;for(int y=0;y<=x;y++)done+=wt(r,y);} }
  int waste=max(0,s.n+K-R-C-2*s.h-minus); return waste<8&&done-s.n-s.h-open-extra<=maxD[r][waste]; }
static void halves(const Tab&t,int rows){                                                // glue a finished top half to its mirror image / half turn
  for(int par=0;par<2;par++){ int H=2*rows-par; bool any=false; for(auto&g:tg)any|=g.H==H; if(!any)continue;
    for(auto&e:t.t){ if(!e.lo&&!e.hi)continue; S s; unpackS(((u128)e.hi<<64)|e.lo,s); int lr=0; for(int x=0;x<W;x++)lr+=s.c[x]>=16; int nt=2*s.n-(par?lr:0);
      { set<int> A,Q; bool gap=false; for(int x=0;x<W;x++){ int c=s.c[x]; if(c>=16)A.insert(c); else if(c>=2)Q.insert(c); else if(!c)gap=true; }
        array<int,3> k={H,nt,2*s.h+(int)Q.size()}; if(!gap&&A.size()==1&&want.count(k))resU[k]+=e.v; }
      { int p[64]; iota(p,p+64,0); auto F=[&](int a){while(p[a]!=a)a=p[a];return a;}; auto nd=[&](int c,int cp){return c<=1?0:c+cp*32;}; bool ok=true;
        for(int x=0;x<W&&ok;x++){ int a=s.c[x],b=s.c[W-1-x]; if(!a&&!b)ok=false; if(par&&(a>=16)!=(b>=16))ok=false; if((a>=16)==(b>=16))p[F(nd(a,0))]=F(nd(b,1)); }
        if(!ok)continue; set<int> A,Q; int o=F(0); for(int x=0;x<W;x++)for(int cp=0;cp<2;cp++){ int c=s.c[x]; if(c>=16)A.insert(F(nd(c,cp))); else if(c>=2&&F(nd(c,cp))!=o)Q.insert(F(nd(c,cp))); }
        array<int,3> k={H,nt,2*s.h+(int)Q.size()}; if(A.size()==1&&want.count(k))resR[k]+=e.v; } } } }
int main(int argc,char**argv){
  if(argc<4)return 2; mode=atoi(argv[1]); W=atoi(argv[2]); ifstream in(argv[3]); int h,n; m=mode==2?(W+1)/2:W;
  while(in>>h>>n)for(int d=0;d<=3;d++){ int H=n+1-2*h-d-W,D=W*H-n-h; if(H<1||D<0||(mode==3&&H!=W)||(mode==1&&H<W))continue; tg.push_back({H,n,h,d,D}); want.insert({H,n,h}); Hmax=max(Hmax,H); }
  if(!Hmax)return 0; int dm=0; for(auto&g:tg)dm=max(dm,g.d); extra=((dm+2)*(dm+2))/4-1;
  for(int r=0;r<64;r++)for(int d=0;d<8;d++){ maxD[r][d]=-1000; for(auto&g:tg)if(g.H>=r+1&&g.d>=d)maxD[r][d]=max(maxD[r][d],g.D); }
  Tab A,B; A.init(1024); S s0; memset(&s0,0,sizeof s0); A.add(packS(s0,0),1);
  for(int r=0;r<Hmax;r++){
    for(int x=mode==3?r:0;x<m;x++){ B.init(max<size_t>(1024,A.t.size()/2)); int lo=mode==3?(x==r?r:r+1):0;
      for(auto&e:A.t){ if(!e.lo&&!e.hi)continue; S a,s; unpackS(((u128)e.hi<<64)|e.lo,a);
        for(int land=0;land<2;land++){ if(!step(a,r,x,land,s,e.v))continue;
          if(x==m-1){ bool any=false; for(int y=lo;y<m;y++)any|=s.c[y]>=16; if(mode!=3&&!any)continue; if(mode==3&&(s.need||(x==r&&s.c[x]<16)))continue; }
          if(keep(s,r,x))B.add(packS(s,lo),e.v); } }
      swap(A,B); }
    if(mode==3&&r<W-1)continue;
    for(auto&e:A.t){ if(!e.lo&&!e.hi)continue; S s; unpackS(((u128)e.hi<<64)|e.lo,s); int L=-1; bool ok=true;     // a complete box?
      for(int x=mode==3?m-1:0;x<m;x++){ int c=s.c[x]; if(c==0)ok=false; if(c>=16){ if(L<0)L=c; else if(L!=c)ok=false; if(mode!=1&&!s.f[x])ok=false; } } if(ok&&L>=0)accept(r+1,s.n,s.h,e.v); }
    if(mode==1)halves(A,r+1); }
  for(auto&g:tg)res[{g.H,g.n,g.h}]+=0;
  auto out=[&](const char*nm,map<array<int,3>,u64>&q){ for(auto&p:q)printf("%s %d %d %d %d %llu\n",nm,W,p.first[0],p.first[1],p.first[2],(unsigned long long)p.second); };
  out(mode==1?"ALL":mode==2?"LR":"DIAG",res); if(mode==1){out("R180",resR);out("UD",resU);} }
