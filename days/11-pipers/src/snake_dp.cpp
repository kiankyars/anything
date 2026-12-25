// snake_dp.cpp : exact longest snakes on the n x n torus (doughnut), open or closed, and how many there are.
//
// WASTE.  k = cells of the snake, W = number of adjacent pairs of EMPTY cells.  Counting neighbours gives
//     W = 2n^2 - 1 - 3k  (open snake)        W = 2n^2 - 3k  (closed snake),
// so a longest snake is a snake with least waste, and "waste <= B" is a strong search budget.
//
// CUT.  x_i = waste inside row i + waste between rows i-1 and i.  By the cycle lemma some row can be called row 1
//     so that x_1+...+x_i <= i*B/n for every i.  So the first rows are almost waste-free: few starting states.
//
// STATE between two rows = (O, D, e, links):  O = snake cells of the last row, D = those that continue down,
//     e = snake ends used so far, links = which open strands belong together (including strands through the cut).
// For each starting state the program
//   1. ignores links: finds the least waste F from the start and R back to the start for every (O,D,e);
//   2. repeats the walk with links, only through (O,D,e) with F+R <= B, counting ways;
//   3. glues the last row to the first and keeps the results that form one single snake.
// usage: snake_dp n B closed(0/1) [part parts]      e.g.  snake_dp 11 13 0   (open, 76 cells)   snake_dp 11 11 1   (ring, 77 cells)
#include <bits/stdc++.h>
using namespace std;
typedef uint64_t u64; typedef uint32_t u32;
static int n,B,closedMode=0; static u32 FULL;
static inline int pc(u32 x){return __builtin_popcount(x);}
static inline u32 rl(u32 x){return ((x<<1)|(x>>(n-1)))&FULL;}
static inline u32 rr(u32 x){return ((x>>1)|(x<<(n-1)))&FULL;}
static inline u64 mk(u32 O,u32 D,int e){return (u64)O|((u64)D<<24)|((u64)e<<48);}
static inline u32 kO(u64 k){return k&0xffffff;} static inline u32 kD(u64 k){return (k>>24)&0xffffff;} static inline int kE(u64 k){return k>>48;}

// all legal next rows, cost <= maxc:  f(O2,D2,e2,cost)
template<class F> static inline void succ(u32 O,u32 D,int e,int maxc,F f){
  const u32 E=FULL&~O; const int maxe=closedMode?0:2;
  for(u32 M=E;;M=(M-1)&E){                 // M: empty cells that stay empty in the next row (vertical waste)
    int v=pc(M);
    if(v<=maxc){
      u32 O2=D|(E&~M),Z=FULL&~O2; int c=v+pc(Z&rl(Z));
      if(c<=maxc){
        if(O2==FULL){ if(!D&&closedMode) f(O2,0u,e,c); }
        else{
          u32 L=rl(O2),R=rr(O2);
          if(!(O2&L&R&D)){                 // nobody may have three neighbours
            u32 h1=O2&(L^R),h0=O2&~L&~R, t1=(h1&~D)|(h0&D), t0=h0&~D; int z=pc(t0);
            if(e+z<=maxe){
              u32 b=t1|t0; int left=maxe-e-z;
              if(!(b&rl(b))) f(O2,b,e+z,c);
              if(left>=1) for(u32 a=t1;a;a&=a-1){ u32 b1=b&~(a&-a);
                if(!(b1&rl(b1))) f(O2,b1,e+z+1,c);
                if(left>=2) for(u32 a2=a&(a-1);a2;a2&=a2-1){ u32 b2=b1&~(a2&-a2); if(!(b2&rl(b2))) f(O2,b2,e+z+2,c); } }
            }
          }
        }
      }
    }
    if(!M) break;
  }
}
// cost of closing from (O,D,e) straight into the start state (SO,SD) with all ends used, or -1
static inline int closeCost(u32 O,u32 D,int e,u32 SO,u32 SD){
  if((SO&O)!=D||(D&~SO)) return -1;
  if(SO==FULL) return (closedMode&&!D&&!SD)? 0 : -1;
  u32 L=rl(SO),R=rr(SO); if(SO&L&R&D) return -1;
  u32 h1=SO&(L^R),h0=SO&~L&~R,t1=(h1&~D)|(h0&D),t0=h0&~D,b=t1|t0;
  if(SD&~b) return -1; u32 q=b&~SD; if(q&~t1) return -1;
  if(e+pc(t0)+pc(q)!=(closedMode?0:2)) return -1;
  u32 Z=FULL&~SO; return pc(FULL&~O&Z)+pc(Z&rl(Z));
}
static const u64 DONE=~0ull; static const int END=31;
// thread the strands through one row; false if a loop closes too early
static inline bool joinRow(u32 D,u32 O2,u32 D2,int seam,u64 code,u64&out){
  if(code==DONE){ if(O2) return false; out=DONE; return true; }
  int P[24],nd=pc(D);
  for(int i=0;i<nd;i++){int p=(code>>(4*i))&15; P[i]=(p==i)?END:p;}
  for(int i=8;i<8+seam;i++){int p=(code>>(4*i))&15; P[i]=(p==i)?END:p;}
  int done=0;
  if(O2==FULL) done=1;
  else if(O2){
    int s=0; while((O2>>s)&1) s++;
    for(int t=0;t<n;){
      int j=(s+t)%n; if(!((O2>>j)&1)){t++;continue;}
      int len=0; while((O2>>((j+len)%n))&1) len++;
      int l=(j+len-1)%n,a[2],na=0;
      auto up=[&](int c){return (D>>c)&1;}; auto dn=[&](int c){return (D2>>c)&1;};
      auto rk=[&](u32 S,int c){return pc(S&((1u<<c)-1));};
      if(len==1){ if(up(j)) a[na++]=rk(D,j); if(dn(j)) a[na++]=-1-rk(D2,j); while(na<2) a[na++]=END; }
      else{ a[0]=up(j)?rk(D,j):dn(j)?-1-rk(D2,j):END; a[1]=up(l)?rk(D,l):dn(l)?-1-rk(D2,l):END; }
      if(a[0]>a[1]) swap(a[0],a[1]);       // order: down (<0) , up (0..7) , END
      int x=a[0],y=a[1];
      if(x<0&&y<0){int p=15-x,q=15-y;P[p]=q;P[q]=p;}
      else if(x<0&&y==END) P[15-x]=END;
      else if(x<0){int p=15-x,w=P[y];P[p]=w;if(w!=END)P[w]=p;}
      else if(x==END) done++;
      else if(y==END){int w=P[x]; if(w==END)done++; else P[w]=END;}
      else{int w=P[x],z=P[y]; if(w==y){ if(!closedMode) return false; done++; }
           else{ if(w!=END)P[w]=z; if(z!=END)P[z]=w; if(w==END&&z==END)done++; }}
      t+=len;
    }
  }
  if(done){ if(done>1||D2||seam) return false; out=DONE; return true; }
  u64 r=0; int nd2=pc(D2);
  for(int i=0;i<nd2;i++){int p=P[16+i]; p=(p==END)?i:(p>=16?p-16:p); r|=(u64)p<<(4*i);}
  for(int i=8;i<8+seam;i++){int p=P[i]; p=(p==END)?i:(p>=16?p-16:p); r|=(u64)p<<(4*i);}
  out=r; return true;
}
static bool closes(int m,u64 code){        // glue strand i (bottom) to strand 8+i (cut); one snake only
  if(m==0) return code==DONE; if(code==DONE) return false;
  int P[16]; for(int i=0;i<16;i++) P[i]=(code>>(4*i))&15;
  if(closedMode){ int cur=0,cnt=0; do{ int o=cur^8; cnt+=2; cur=P[o]; }while(cur&&cnt<=2*m); return cnt==2*m&&!cur; }
  int cur=-1; for(int i=0;i<m&&cur<0;i++) if(P[i]==i)cur=i; for(int i=8;i<8+m&&cur<0;i++) if(P[i]==i)cur=i;
  if(cur<0) return false;
  for(int cnt=2;;cnt+=2){ int o=cur^8; if(P[o]==o) return cnt==2*m; cur=P[o]; if(cnt>2*m) return false; }
}
struct Layer{ vector<u64> k; vector<uint8_t> F,R; vector<int> t; u64 mask=0;
  static inline u64 h(u64 z){z*=0x9E3779B97F4A7C15ull; z^=z>>32; z*=0xBF58476D1CE4E5B9ull; return z^(z>>29);}
  void clear(){k.clear();F.clear();R.clear(); if(t.size()!=1024)t.assign(1024,-1); else fill(t.begin(),t.end(),-1); mask=1023;}
  void rebuild(size_t s){t.assign(s,-1);mask=s-1;for(size_t i=0;i<k.size();i++){u64 p=h(k[i])&mask;while(t[p]>=0)p=(p+1)&mask;t[p]=i;}}
  void add(u64 x,int f){ if((k.size()+1)*2>t.size())rebuild(t.size()*2); u64 p=h(x)&mask; while(t[p]>=0){int i=t[p]; if(k[i]==x){if(f<F[i])F[i]=f;return;} p=(p+1)&mask;}
    t[p]=k.size();k.push_back(x);F.push_back(f);R.push_back(255);}
  int find(u64 x)const{u64 p=h(x)&mask; while(t[p]>=0){if(k[t[p]]==x)return t[p];p=(p+1)&mask;}return -1;}
  void keep(){ size_t w=0; for(size_t i=0;i<k.size();i++) if(R[i]!=255&&F[i]+R[i]<=B){k[w]=k[i];F[w]=F[i];R[w]=R[i];w++;} k.resize(w);F.resize(w);R.resize(w);
    size_t s=1024; while(s<w*2+2)s*=2; rebuild(s);} };
struct FK{u64 code; u32 rel; uint16_t X,ties; bool operator==(const FK&o)const{return code==o.code&&rel==o.rel&&X==o.X&&ties==o.ties;}};
struct Full{ vector<FK> k; vector<u64> c; vector<int> par; vector<int> t; u64 mask=0;
  static inline u64 h(const FK&x){u64 z=x.code*0x9E3779B97F4A7C15ull^(((u64)x.rel<<32|(u64)x.X<<16|x.ties)+0x7F4A7C15ull)*0xBF58476D1CE4E5B9ull; z^=z>>31; z*=0x94D049BB133111EBull; return z^(z>>29);}
  void clear(){k.clear();c.clear();par.clear(); if(t.size()!=1024)t.assign(1024,-1); else fill(t.begin(),t.end(),-1); mask=1023;}
  void add(const FK&x,u64 cnt,int parent){ if((k.size()+1)*2>t.size()){size_t s=t.size()*2;t.assign(s,-1);mask=s-1;for(size_t i=0;i<k.size();i++){u64 p=h(k[i])&mask;while(t[p]>=0)p=(p+1)&mask;t[p]=i;}}
    u64 p=h(x)&mask; while(t[p]>=0){if(k[t[p]]==x){c[t[p]]+=cnt;return;}p=(p+1)&mask;} t[p]=k.size();k.push_back(x);c.push_back(cnt);par.push_back(parent);} };
int main(int argc,char**argv){
  n=atoi(argv[1]);B=atoi(argv[2]);closedMode=argc>3?atoi(argv[3]):0; int part=argc>4?atoi(argv[4]):0,parts=argc>5?atoi(argv[5]):1;
  FULL=(1u<<n)-1; auto bound=[&](int i){return i*B/n;}; const int goal=closedMode?0:2;
  struct S{u32 O,D;int orb;}; vector<S> st;                // starting states up to rotation / mirror image of the row
  for(u32 O=0;O<=FULL;O++){
    { u32 x=O; bool can=true; for(int r=0;r<n&&can;r++){ if(x<O)can=false; x=rl(x);} if(!can) continue; }
    u32 allow=O&~(rl(O)&rr(O));
    for(u32 D=allow;;D=(D-1)&allow){
      if(!(D&rl(D))&&pc(O&~rl(O)&~rr(O)&~D)<=goal){
        // cheapest possible first row must respect the budget: vertical waste 0 forces O2 = D | ~O
        bool can=true; int same=0;
        for(int m=0;m<2&&can;m++){ u32 x=O,y=D; if(m){x=y=0;for(int j=0;j<n;j++){if((O>>j)&1)x|=1u<<(n-1-j);if((D>>j)&1)y|=1u<<(n-1-j);}}
          for(int r=0;r<n;r++){ if(x<O||(x==O&&y<D)){can=false;break;} if(x==O&&y==D)same++; x=rl(x);y=rl(y);} }
        if(can){ bool any=false; succ(O,D,0,bound(1),[&](u32,u32,int,int){any=true;}); if(any) st.push_back({O,D,2*n/same}); }
      }
      if(!D)break;
    }
  }
  map<int,map<int,u64>> total; int best=1<<30; vector<u32> bestRows; size_t mxRel=0,mxFull=0; int live=0; auto T0=chrono::steady_clock::now();
  vector<Layer> L(n); vector<Full> A(n+1); Layer goalL;
  auto secs=[&](){return chrono::duration<double>(chrono::steady_clock::now()-T0).count();}; double lastp=0;
  for(size_t si=part;si<st.size();si+=parts){ S s=st[si];
    if(secs()-lastp>30){lastp=secs(); fprintf(stderr,"  n=%d B=%d part %d/%d start %zu/%zu live %d maxRel %zu %.0fs\n",n,B,part,parts,si,st.size(),live,mxRel,lastp);}
    // 1a. forward, no links.  Layer i = states after i rows.  Layer n-1 keeps only states that can close.
    L[0].clear(); L[0].add(mk(s.O,s.D,0),0); bool dead=false;
    for(int i=1;i<n&&!dead;i++){ L[i].clear(); int bi=bound(i);
      for(size_t u=0;u<L[i-1].k.size();u++){ u64 kk=L[i-1].k[u]; int F=L[i-1].F[u];
        succ(kO(kk),kD(kk),kE(kk),bi-F,[&](u32 O2,u32 D2,int e2,int c){
          if(i==n-1){int cc=closeCost(O2,D2,e2,s.O,s.D); if(cc<0||F+c+cc>B) return;}
          L[i].add(mk(O2,D2,e2),F+c); }); }
      mxRel=max(mxRel,L[i].k.size()); if(L[i].k.empty()) dead=true; }
    if(dead) continue;
    // 1b. backward
    for(size_t u=0;u<L[n-1].k.size();u++){ u64 kk=L[n-1].k[u]; L[n-1].R[u]=closeCost(kO(kk),kD(kk),kE(kk),s.O,s.D); }
    L[n-1].keep();
    for(int i=n-2;i>=0;i--){ int bi=bound(i+1);
      for(size_t u=0;u<L[i].k.size();u++){ u64 kk=L[i].k[u]; int F=L[i].F[u],r=255;
        succ(kO(kk),kD(kk),kE(kk),bi-F,[&](u32 O2,u32 D2,int e2,int c){ int w=L[i+1].find(mk(O2,D2,e2)); if(w>=0&&c+L[i+1].R[w]<r) r=c+L[i+1].R[w]; });
        L[i].R[u]=r; }
      L[i].keep(); if(L[i].k.empty()){dead=true;break;} }
    if(dead) continue; live++;
    // 2. with links
    int m=pc(s.D); u64 c0=0; for(int i=0;i<m;i++){c0|=(u64)(8+i)<<(4*i);c0|=(u64)i<<(4*(8+i));}
    A[0].clear(); A[0].add(FK{c0,(u32)L[0].find(mk(s.O,s.D,0)),0,0},1,-1);
    for(int i=1;i<=n;i++){ A[i].clear(); vector<vector<int>> by(L[i-1].k.size()); for(size_t u=0;u<A[i-1].k.size();u++) by[A[i-1].k[u].rel].push_back(u);
      for(size_t ru=0;ru<by.size();ru++){ if(by[ru].empty()) continue; u64 kk=L[i-1].k[ru]; u32 D=kD(kk);
        auto step=[&](u32 O2,u32 D2,int w,int R2,int c){ for(int u:by[ru]){ const FK x=A[i-1].k[u]; int X2=x.X+c; if(X2>bound(i)||X2+R2>B) continue; u64 nc;
            if(!joinRow(D,O2,D2,m,x.code,nc)) continue; A[i].add(FK{nc,(u32)w,(uint16_t)X2,(uint16_t)(x.ties+((i<n&&X2*n==i*B)?1:0))},A[i-1].c[u],u); } };
        if(i<n) succ(kO(kk),D,kE(kk),bound(i)-L[i-1].F[ru],[&](u32 O2,u32 D2,int e2,int c){ int w=L[i].find(mk(O2,D2,e2)); if(w>=0) step(O2,D2,w,L[i].R[w],c); });
        else { int c=closeCost(kO(kk),D,kE(kk),s.O,s.D); if(c>=0) step(s.O,s.D,0,0,c); } }
      mxFull=max(mxFull,A[i].k.size()); }
    // 3. glue
    for(size_t u=0;u<A[n].k.size();u++){ FK x=A[n].k[u]; if(!closes(m,x.code)) continue; total[x.X][x.ties]+=A[n].c[u]*s.orb;
      if(x.X<best){best=x.X;bestRows.assign(1,s.O);int cur=A[n].par[u];for(int i=n-1;i>=1;i--){bestRows.push_back(kO(L[i].k[A[i].k[cur].rel]));cur=A[i].par[cur];} reverse(bestRows.begin(),bestRows.end());} }
  }
  printf("n=%d B=%d closed=%d part=%d/%d starts=%zu live=%d maxRel=%zu maxLinks=%zu sec=%.1f\n",n,B,closedMode,part,parts,st.size(),live,mxRel,mxFull,secs());
  for(auto&c:total){ printf("  waste %d cells %d",c.first,((closedMode?2*n*n:2*n*n-1)-c.first)/3); long double N=0; printf(" starts-by-ties"); for(auto&t:c.second){printf(" %d:%llu",t.first,(unsigned long long)t.second); N+=(long double)n*t.second/(1+t.first);}
    if(c.first==B&&parts==1) printf("  total number of snakes %.3Lf",N); puts(""); }
  if(total.empty()) printf("  NO snake with waste <= %d\n",B);
  for(u32 r:bestRows){ printf("    "); for(int j=0;j<n;j++)putchar((r>>j)&1?'X':'.'); puts(""); }
}
