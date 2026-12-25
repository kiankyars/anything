// swan_sym MODE W L OM : exact numbers of symmetric excess-0 islands with bounding box W x L, by number o of sea cells (o <= OM).
//  MODE V : fixed by the left-right mirror (W odd; for W even there are none once the box is wider than 2).
//           The land graph is a tree, so its cells on the mirror axis form one unbroken run; every row meets the axis, so the axis column is all land.
//           Count half boxes of width (W+1)/2 whose last column is all land; sea cells count twice.
//  MODE R : fixed by the half turn (needs L odd; call it transposed otherwise; none exist when W and L are both even, because a half turn
//           fixes the centre of the tree, which is a cell or a shared edge). Build the top half with the middle row, then glue it to its own half turn.
//  (Quarter turns are counted by sat_sym.py.)
//  MODE D : fixed by the main diagonal mirror (square box). The tree has exactly one land cell on the diagonal. Count the triangle above it.
#define main dp_main
#include "swan_dp.cpp"
#undef main
static bool glue(const St&s,int&oTot){ // s = frontier after the middle row
  int w=W; int type[28]; for(int i=0;i<w;i++)type[i]=s.c[i]>=3?2:(s.c[i]==2?1:0);
  int omid=0; for(int i=0;i<w;i++){ int j=w-1-i; if(type[i]!=type[j])return false; if(type[i]==0){ omid++; if((s.c[i]==1)==(s.c[j]==1))return false; } }
  int run[28],R=0; for(int i=0;i<w;i++){ if(type[i]==2){ if(i==0||type[i-1]!=2)R++; run[i]=R-1; } else run[i]=-1; }
  int comps=0; {bool seen[28]={0}; for(int i=0;i<w;i++)if(s.c[i]>=3&&!seen[s.c[i]]){seen[s.c[i]]=1;comps++;}}
  if(R!=2*comps-1)return false;
  int p[28]; for(int i=0;i<R;i++)p[i]=i; auto f=[&](int x){while(p[x]!=x)x=p[x];return x;};
  int first[28]; for(int pass=0;pass<2;pass++){ for(int i=0;i<28;i++)first[i]=-1; for(int i=0;i<w;i++)if(type[i]==2){ int lab=pass?s.c[w-1-i]:s.c[i]; if(first[lab]<0)first[lab]=run[i]; else p[f(run[i])]=f(first[lab]); } }
  for(int i=1;i<R;i++)if(f(i)!=f(0))return false;
  oTot=2*s.o-omid; return true;
}
static void run_forward(int rows,bool forceLastLand,Map&cur){
  St s; memset(&s,0,sizeof s); cur.add(enc(s),1);
  for(int r=0;r<rows;r++)for(int c=0;c<W;c++){ Map nxt(std::max<size_t>(1<<12,(cur.mask+1)/2));
    for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ St t; dec(cur.K[i],t); u128 v=cur.V[i]; step(t,r,c,[&](St&u,int ty){ if(forceLastLand&&c==W-1&&ty!=2)return; nxt.add(enc(u),v); }); }
    std::swap(cur,nxt); }
}
// ---- diagonal mode ----
struct Sd{ uint8_t c[28]; uint8_t row,used,closed,o; };
static u128 encd(Sd&s){ uint8_t mp[28]; memset(mp,0,sizeof mp); int nx=3; u128 k=0; for(int i=0;i<W;i++){int v=s.c[i]; if(v>=3){if(!mp[v])mp[v]=nx++; v=mp[v];} k=(k<<4)|v;} return (((((k<<1)|s.row)<<1|s.used)<<1)|s.closed)<<6|s.o; }
static void decd(u128 k,Sd&s){ s.o=k&63;k>>=6;s.closed=k&1;k>>=1;s.used=k&1;k>>=1;s.row=k&1;k>>=1; for(int i=W-1;i>=0;i--){s.c[i]=k&15;k>>=4;} }
static bool allEnded(const Sd&s){ for(int i=0;i<W;i++)if(s.c[i]!=1)return false; return true; }
template<class F> static void stepd(const Sd&s0,int r,int c,F emit){
  bool diag=(c==r); int up=s0.c[c]; int left=diag?up:s0.c[c-1]; int wt=diag?1:2;
  bool started=diag?(up!=0):s0.row;
  auto fin=[&](Sd s){ if(c==W-1){ if(!s.row)return; s.row=0; // row (= line r) finished: drop column r
      int v=s.c[r]; s.c[r]=1; if(v>=3){ bool alive=false; for(int i=r+1;i<W;i++)if(s.c[i]==v)alive=true; if(!alive){ if(!allEnded(s))return; s.closed=1; } } }
    emit(s); };
  bool lone=false; if(up>=3){ lone=true; for(int i=0;i<W;i++)if(i!=c&&s0.c[i]==up)lone=false; }
  // land
  if(!s0.closed&&up!=1&&!(left<=1&&started&&!diag)&&!(diag&&s0.used)){
    Sd s=s0; bool ok=true; int lab;
    if(diag){ s.used=1; if(up>=3)lab=up; else { bool us[28]={0}; for(int i=0;i<W;i++)us[s.c[i]]=1; lab=3; while(us[lab])lab++; } }
    else if(up>=3&&left>=3){ if(up==left)ok=false; lab=up; if(ok)for(int i=0;i<W;i++)if(s.c[i]==left)s.c[i]=up; }
    else if(up>=3)lab=up; else if(left>=3)lab=left; else { bool us[28]={0}; for(int i=0;i<W;i++)us[s.c[i]]=1; lab=3; while(us[lab])lab++; }
    if(ok){ s.c[c]=lab; s.row=1; fin(s); }
  }
  // sea
  if(up!=2&&left!=2&&s0.o+wt<=OM){ Sd s=s0; s.o+=wt; s.c[c]=(up==0)?0:1; if(diag)s.row=started; bool ok=true; if(lone){ if(allEnded(s))s.closed=1; else ok=false; } if(ok)fin(s); }
  // lake
  if(!s0.closed&&r>0&&c<W-1&&up>=3&&left>=3&&!lone){ Sd s=s0; s.c[c]=2; if(diag)s.row=1; fin(s); }
}
int main(int argc,char**argv){
  char mode=argv[1][0]; int W0=atoi(argv[2]); L=atoi(argv[3]); int OM0=atoi(argv[4]); X=0; W=W0; OM=OM0;
  std::vector<u128> res(OM0+1,0);
  if(mode=='V'){ if(W0%2){ W=(W0+1)/2; OM=OM0/2; Map cur; run_forward(L,true,cur); for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ St s; dec(cur.K[i],s); int lab=0;bool ok=true; for(int j=0;j<W;j++){int v=s.c[j]; if(v==0||v==2)ok=false; else if(v>=3){if(!lab)lab=v; else if(lab!=v)ok=false;}} if(ok&&lab)res[2*s.o]+=cur.V[i]; } } }
  else if(mode=='R'){ if(L%2==0){ if(W%2)std::swap(W,L); } if(L%2){ Map cur; run_forward((L+1)/2,false,cur); for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ St s; dec(cur.K[i],s); int o; if(glue(s,o)&&o<=OM0)res[o]+=cur.V[i]; } } }
  else if(mode=='D'){ Map cur; Sd s; memset(&s,0,sizeof s); cur.add(encd(s),1); for(int r=0;r<W;r++)for(int c=r;c<W;c++){ Map nxt(std::max<size_t>(1<<12,(cur.mask+1)/2)); for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ Sd t; decd(cur.K[i],t); u128 v=cur.V[i]; stepd(t,r,c,[&](Sd&u){ nxt.add(encd(u),v); }); } std::swap(cur,nxt); }
    for(size_t i=0;i<=cur.mask;i++)if(cur.U[i]){ Sd t; decd(cur.K[i],t); if(t.closed&&t.used)res[t.o]+=cur.V[i]; } }
  for(int o=0;o<=OM0;o++)if(res[o])printf("%c %d %d sea %d count %s\n",mode,W0,atoi(argv[3]),o,str(res[o]).c_str());
}
