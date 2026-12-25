// 2D outer-totalistic 5-neighbour rule from one ON cell: guess a digit automaton (base 2, least significant digit first,
// two's complement for x,y) for the whole space-time pattern X(n,x,y) from a simulation, then PROVE it by finite checks:
//  (a) output is stable under reading the padding digit (0,sx,sy);  (b) Y(0,x,y)=[x=y=0] for all x,y;
//  (c) Y(n+1,x,y)=f(Y(n,x,y),Y(n,x+-1,y),Y(n,x,y+-1)) for all n>=0 and all x,y, by exploring all reachable tuples (state,carry)^6.
// usage: digit2 rule w N maxTuples outfile
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <unordered_map>
#include <string>
#include <cstdint>
#include <cstring>
using namespace std; typedef uint8_t u8; typedef uint64_t u64;
int N; vector<vector<u64>> S; vector<u8> bg; vector<int> wd;
inline int getX(int n,int x,int y){ if(x<0)x=-x; if(y<0)y=-y; if(x+y>n) return bg[n]; return (S[n][(size_t)x*wd[n]+(y>>6)]>>(y&63))&1; }
struct H{size_t operator()(const array<u64,3>&a)const{u64 h=a[0]*0x9E3779B97F4A7C15ull; h^=h>>29; h=(h+a[1])*0xBF58476D1CE4E5B9ull; h^=h>>32; h=(h+a[2])*0x94D049BB133111EBull; return h^(h>>31);} };
int main(int argc,char**argv){
  int code=atoi(argv[1]),w=atoi(argv[2]); N=atoi(argv[3]); size_t maxT=atoll(argv[4]);
  { int W=N+3; vector<u8> cur((size_t)W*W,0),nx((size_t)W*W,0); cur[0]=1; int b=0; S.resize(N+1); bg.resize(N+1); wd.resize(N+1);
    for(int n=0;n<=N;n++){ bg[n]=b; wd[n]=(n>>6)+1; S[n].assign((size_t)(n+1)*wd[n],0);
      for(int x=0;x<=n;x++){ const u8*q=&cur[(size_t)x*W]; u64*o=&S[n][(size_t)x*wd[n]]; for(int y=0;y<=n-x;y++) o[y>>6]|=(u64)q[y]<<(y&63); }
      if(n==N) break; int lim=min(W-1,n+3); int nb=(code>>(b?9:0))&1;
      // only cells with x,y<=n+1 can differ from background; keep a frame
      for(int x=0;x<lim;x++){ const u8*q=&cur[(size_t)x*W],*qu=&cur[(size_t)(x+1)*W],*qd=&cur[(size_t)(x?x-1:1)*W]; u8*o=&nx[(size_t)x*W];
        o[0]=(code>>(2*(q[1]+q[1]+qu[0]+qd[0])+q[0]))&1; u8 tab[10]; for(int t=0;t<10;t++) tab[t]=(code>>t)&1;
        for(int y=1;y<lim;y++) o[y]=tab[2*(q[y+1]+q[y-1]+qu[y]+qd[y])+q[y]]; }
      // background elsewhere (needed next step up to index n+4)
      int L2=min(W,n+6); for(int x=0;x<L2;x++) for(int y=(x<lim?lim:0);y<L2;y++) nx[(size_t)x*W+y]=nb;
      swap(cur,nx); b=nb; } }
  struct St{int k,a,b,c;}; vector<St> st; vector<array<int,8>> dl; unordered_map<array<u64,3>,int,H> dict;
  auto sig=[&](int k,int a,int b,int c){ array<u64,3> h={1469598103934665603ull,0x1234567ull,88172645463325252ull}; u64 acc=0; int cnt=0;
    for(int n=0;n<w;n++) for(int x=-w-1;x<=w+1;x++) for(int y=-w-1;y<=w+1;y++){ acc=(acc<<1)|getX((n<<k)+a,x*(1<<k)+b,y*(1<<k)+c); if(++cnt==64){ h[0]=(h[0]^acc)*1099511628211ull; h[0]^=h[0]>>31; h[1]=(h[1]+acc)*0x9E3779B97F4A7C15ull; h[1]^=h[1]>>27; h[2]=(h[2]^(acc*0xC2B2AE3D27D4EB4Full))*0x165667B19E3779F9ull; h[2]^=h[2]>>33; acc=0;cnt=0; } }
    h[0]=(h[0]^acc)*1099511628211ull; h[1]=(h[1]+acc)*0x9E3779B97F4A7C15ull; h[2]^=acc; return h; };
  dict[sig(0,0,0,0)]=0; st.push_back({0,0,0,0}); int maxk=0;
  for(size_t i=0;i<st.size();i++){ St s=st[i]; array<int,8> ch; 
    if(((w-1)<<(s.k+1))+(1<<(s.k+1))-1>N){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"not closed\",\"states\":%zu,\"depth\":%d}\n",code,st.size(),s.k); return 0; }
    for(int d=0;d<8;d++){ int a=s.a+((d&1)<<s.k),b=s.b+(((d>>1)&1)<<s.k),c=s.c+(((d>>2)&1)<<s.k); auto h=sig(s.k+1,a,b,c); auto it=dict.find(h);
      if(it==dict.end()){ int id=st.size(); dict[h]=id; st.push_back({s.k+1,a,b,c}); ch[d]=id; if(s.k+1>maxk)maxk=s.k+1; } else ch[d]=it->second; }
    dl.push_back(ch); if(st.size()>400000){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"too many states\",\"depth\":%d}\n",code,s.k); return 0; } }
  int Q=st.size(); vector<array<u8,4>> tau(Q); for(int q=0;q<Q;q++) for(int t=0;t<4;t++) tau[q][t]=getX(st[q].a,-((t&1)<<st[q].k)+st[q].b,-((t>>1)<<st[q].k)+st[q].c);
  // (a)
  for(int q=0;q<Q;q++) for(int t=0;t<4;t++) if(tau[dl[q][t<<1]][t]!=tau[q][t]){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"padding\",\"states\":%d}\n",code,Q); return 0; }
  // (b)
  { vector<array<u8,2>> seen(Q,{0,0}); vector<pair<int,int>> stck={{0,1}}; seen[0][1]=1; while(!stck.empty()){ auto [q,f]=stck.back(); stck.pop_back(); for(int t=0;t<4;t++) if(tau[q][t]!=(f&&t==0)){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"initial row\",\"states\":%d}\n",code,Q); return 0; }
      for(int t=0;t<4;t++){ int r=dl[q][t<<1],g=f&&t==0; if(!seen[r][g]){seen[r][g]=1; stck.push_back({r,g});} } } }
  // evaluation at small arguments
  auto ev=[&](int q,int n,int x,int y){ while(n!=0||(x!=0&&x!=-1)||(y!=0&&y!=-1)){ q=dl[q][(n&1)|((x&1)<<1)|((y&1)<<2)]; n>>=1; x>>=1; y>>=1; } return (int)tau[q][(x?1:0)|((y?1:0)<<1)]; };
  // (c)
  typedef array<u64,3> T3; unordered_map<T3,int,H> seen; vector<T3> todo; 
  auto pack=[&](const int*q,const int*e,const int*f,const int*g){ u64 v[6]; for(int j=0;j<6;j++) v[j]=((u64)q[j]<<5)|(e[j]<<4)|((f[j]+1)<<2)|(g[j]+1); return T3{v[0]|(v[1]<<32),v[2]|(v[3]<<32),v[4]|(v[5]<<32)}; };
  int q[6]={0,0,0,0,0,0},e[6]={1,0,0,0,0,0},f[6]={0,0,1,-1,0,0},g[6]={0,0,0,0,1,-1}; T3 s0=pack(q,e,f,g); seen[s0]=1; todo.push_back(s0);
  for(size_t i=0;i<todo.size();i++){ T3 s=todo[i]; for(int j=0;j<6;j++){ u64 v=(j&1)?(s[j/2]>>32):(s[j/2]&0xffffffffu); q[j]=v>>5; e[j]=(v>>4)&1; f[j]=(int)((v>>2)&3)-1; g[j]=(int)(v&3)-1; }
    for(int t=0;t<4;t++){ int v[6]; for(int j=0;j<6;j++) v[j]=ev(q[j],e[j],-(t&1)+f[j],-(t>>1)+g[j]); if(v[0]!=((code>>(2*(v[2]+v[3]+v[4]+v[5])+v[1]))&1)){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"recursion fails\",\"states\":%d,\"tuples\":%zu}\n",code,Q,i); return 0; } }
    for(int d=0;d<8;d++){ int q2[6],e2[6],f2[6],g2[6]; for(int j=0;j<6;j++){ int a=(d&1)+e[j],b=((d>>1)&1)+f[j],c=((d>>2)&1)+g[j]; q2[j]=dl[q[j]][(a&1)|((b&1)<<1)|((c&1)<<2)]; e2[j]=a>>1; f2[j]=b>>1; g2[j]=c>>1; } T3 u=pack(q2,e2,f2,g2); if(seen.emplace(u,1).second) todo.push_back(u); }
    if(todo.size()>maxT){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"tuple limit\",\"states\":%d,\"tuples\":%zu,\"depth\":%d}\n",code,Q,todo.size(),maxk); return 0; } }
  printf("{\"rule\":%d,\"ok\":1,\"states\":%d,\"tuples\":%zu,\"depth\":%d}\n",code,Q,todo.size(),maxk);
  FILE*o=fopen(argv[5],"w"); fprintf(o,"{\"rule\":%d,\"Q\":%d,\"delta\":[",code,Q); for(int i=0;i<Q;i++) fprintf(o,"%s[%d,%d,%d,%d,%d,%d,%d,%d]",i?",":"",dl[i][0],dl[i][1],dl[i][2],dl[i][3],dl[i][4],dl[i][5],dl[i][6],dl[i][7]);
  fprintf(o,"],\"tau\":["); for(int i=0;i<Q;i++) fprintf(o,"%s[%d,%d,%d,%d]",i?",":"",tau[i][0],tau[i][1],tau[i][2],tau[i][3]); fprintf(o,"]}\n"); fclose(o);
}
