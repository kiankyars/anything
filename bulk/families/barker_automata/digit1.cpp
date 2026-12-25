// 1D elementary rule from one ON cell: digit automaton (base 2, LSB first, two's complement for i) guessed and then PROVED (same checks as digit2.cpp).
// The y digit of the output format is a dummy (ignored).
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <string>
#include <cstdint>
using namespace std; typedef uint8_t u8; typedef uint64_t u64;
int N; vector<vector<u8>> S; vector<u8> bg;
inline int getX(int n,int i){ if(i>n||i<-n) return bg[n]; return S[n][i+n]; }
int main(int argc,char**argv){ int code=atoi(argv[1]),w=atoi(argv[2]); N=atoi(argv[3]); size_t maxT=atoll(argv[4]);
  { int W=2*N+7,o=N+3; vector<u8> cur(W,0),nx(W,0); cur[o]=1; int b=0; for(int n=0;n<=N;n++){ bg.push_back(b); S.push_back(vector<u8>(cur.begin()+o-n,cur.begin()+o+n+1)); int nb=(code>>(b?7:0))&1; for(int j=1;j<W-1;j++) nx[j]=(code>>(4*cur[j-1]+2*cur[j]+cur[j+1]))&1; nx[0]=nx[W-1]=nb; swap(cur,nx); b=nb; } }
  struct St{int k,a,b;}; vector<St> st; vector<array<int,4>> dl; map<string,int> dict;
  auto sig=[&](int k,int a,int b){ string s; for(int n=0;n<w;n++) for(int x=-w-1;x<=w+1;x++) s+=char('0'+getX((n<<k)+a,x*(1<<k)+b)); return s; };
  dict[sig(0,0,0)]=0; st.push_back({0,0,0}); int maxk=0;
  for(size_t i=0;i<st.size();i++){ St s=st[i]; array<int,4> ch; if(((w-1)<<(s.k+1))+(1<<(s.k+1))-1>N){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"not closed\",\"states\":%zu,\"depth\":%d}\n",code,st.size(),s.k); return 0; }
    for(int d=0;d<4;d++){ int a=s.a+((d&1)<<s.k),b=s.b+((d>>1)<<s.k); auto h=sig(s.k+1,a,b); auto it=dict.find(h); if(it==dict.end()){ int id=st.size(); dict[h]=id; st.push_back({s.k+1,a,b}); ch[d]=id; maxk=max(maxk,s.k+1);} else ch[d]=it->second; }
    dl.push_back(ch); if(st.size()>20000){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"too many states\"}\n",code); return 0; } }
  int Q=st.size(); vector<array<u8,2>> tau(Q); for(int q=0;q<Q;q++) for(int t=0;t<2;t++) tau[q][t]=getX(st[q].a,-(t<<st[q].k)+st[q].b);
  for(int q=0;q<Q;q++) for(int t=0;t<2;t++) if(tau[dl[q][t<<1]][t]!=tau[q][t]){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"padding\"}\n",code); return 0; }
  { vector<array<u8,2>> seen(Q,{0,0}); vector<pair<int,int>> k={{0,1}}; seen[0][1]=1; while(!k.empty()){ auto [q,f]=k.back(); k.pop_back(); for(int t=0;t<2;t++) if(tau[q][t]!=(f&&t==0)){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"initial row\"}\n",code); return 0; } for(int t=0;t<2;t++){ int r=dl[q][t<<1],g=f&&t==0; if(!seen[r][g]){seen[r][g]=1;k.push_back({r,g});} } } }
  auto ev=[&](int q,int n,int x){ while(n!=0||(x!=0&&x!=-1)){ q=dl[q][(n&1)|((x&1)<<1)]; n>>=1; x>>=1; } return (int)tau[q][x?1:0]; };
  typedef array<int,12> T; map<T,int> seen; vector<T> todo; T s0={0,1,0, 0,0,0, 0,0,-1, 0,0,1}; seen[s0]=1; todo.push_back(s0); // (n+1,i) ; (n,i) ; (n,i-1) ; (n,i+1)
  for(size_t i=0;i<todo.size();i++){ T s=todo[i]; for(int t=0;t<2;t++){ int v[4]; for(int j=0;j<4;j++) v[j]=ev(s[3*j],s[3*j+1],-t+s[3*j+2]); if(v[0]!=((code>>(4*v[2]+2*v[1]+v[3]))&1)){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"recursion fails\",\"states\":%d}\n",code,Q); return 0; } }
    for(int d=0;d<4;d++){ T u; for(int j=0;j<4;j++){ int a=(d&1)+s[3*j+1],b=(d>>1)+s[3*j+2]; u[3*j]=dl[s[3*j]][(a&1)|((b&1)<<1)]; u[3*j+1]=a>>1; u[3*j+2]=b>>1; } if(seen.emplace(u,1).second) todo.push_back(u); } if(todo.size()>maxT){ printf("{\"rule\":%d,\"ok\":0,\"why\":\"tuple limit\"}\n",code); return 0; } }
  printf("{\"rule\":%d,\"ok\":1,\"states\":%d,\"tuples\":%zu,\"depth\":%d}\n",code,Q,todo.size(),maxk);
  FILE*o=fopen(argv[5],"w"); fprintf(o,"{\"rule\":%d,\"Q\":%d,\"delta\":[",code,Q); for(int i=0;i<Q;i++) fprintf(o,"%s[%d,%d,%d,%d,%d,%d,%d,%d]",i?",":"",dl[i][0],dl[i][1],dl[i][2],dl[i][3],dl[i][0],dl[i][1],dl[i][2],dl[i][3]);
  fprintf(o,"],\"tau\":["); for(int i=0;i<Q;i++) fprintf(o,"%s[%d,%d,%d,%d]",i?",":"",tau[i][0],tau[i][1],tau[i][0],tau[i][1]); fprintf(o,"]}\n"); fclose(o); }
