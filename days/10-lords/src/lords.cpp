// lords.cpp : search a closed tour of the {n,n+1}-leaper on a board with 2n+1 rows and N columns.
//   g++ -O3 -march=native -o lords lords.cpp ;  ./lords n N seconds seed out.txt [temperature [x1 y1 x2 y2]]
// The optional last four numbers force a link between two squares. If it is not a leap, the result is an open tour from
// (x1,y1) to (x2,y2): this is how the tiles for longer halls were found, e.g. ./lords 3 22 20 1 tile.txt 0.25 4 19 1 21
// Output: n N, start square (row, column), and the letters a..h of the leaps as explained in tours.json.
// 1. Every square must get exactly two leaps ("2-factor"): found by bipartite matching (max flow).
// 2. Leaps that are the same in every 2-factor are frozen; frozen runs are contracted to single links.
// 3. The rest is a pile of loops. We flip "alternating rings" (used, unused, used, unused ... leaps): used and
//    unused leaps swap roles, every square keeps two leaps, loops merge or split. Annealing on the number of loops.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static u64 rs[2]={88172645463325252ULL,362436069ULL};
static inline u64 rng(){u64 s1=rs[0],s0=rs[1];rs[0]=s0;s1^=s1<<23;rs[1]=s1^s0^(s1>>18)^(s0>>5);return rs[1]+s0;}
static inline double rnd(){return (rng()>>11)*(1.0/9007199254740992.0);}
int n,N,M,V;
vector<array<int,4>> A;            // up to four neighbours of each square (-1 = none)
vector<unsigned char> U,Fr,Fo;        // bit k: leap k is used / is free (not frozen)
vector<array<unsigned char,4>> bk; // index of the reverse leap in the neighbour's list
static inline bool blk(int v){return ((v/N+v%N)&1)==0;}
// ---------- 2-factor ----------
vector<int> lev,itb;vector<char> need;
bool bfs(){fill(lev.begin(),lev.end(),-1);vector<int>q;for(int v=0;v<V;v++)if(blk(v)&&need[v]>0){lev[v]=0;q.push_back(v);}bool ok=false;
  for(size_t i=0;i<q.size();i++){int u=q[i];bool b=blk(u);for(int k=0;k<4;k++){int w=A[u][k];if(w<0||(Fo[u]>>k&1)||(bool)(U[u]>>k&1)==b)continue;if(lev[w]<0){lev[w]=lev[u]+1;if(!b||need[w]<=0)q.push_back(w);else ok=true;}}}return ok;}
bool dfs(int u){bool b=blk(u);if(!b&&need[u]>0){need[u]--;return true;}
  for(int&k=itb[u];k<4;k++){int w=A[u][k];if(w<0||(Fo[u]>>k&1)||(bool)(U[u]>>k&1)==b||lev[w]!=lev[u]+1)continue;if(dfs(w)){U[u]^=1<<k;U[w]^=1<<bk[u][k];return true;}}return false;}
int factor(){lev.assign(V,0);itb.assign(V,0);need.assign(V,2);for(int v=0;v<V;v++)need[v]-=__builtin_popcount(Fo[v]);
  for(int v=0;v<V;v++)if(blk(v)){int o=rng()&3;for(int kk=0;kk<4;kk++){int k=(kk+o)&3,w=A[v][k];if(w>=0&&!(Fo[v]>>k&1)&&need[v]>0&&need[w]>0){U[v]|=1<<k;U[w]|=1<<bk[v][k];need[v]--;need[w]--;}}}
  while(bfs()){fill(itb.begin(),itb.end(),0);for(int v=0;v<V;v++)if(blk(v))while(need[v]>0&&dfs(v))need[v]--;}
  int d=0;for(int v=0;v<V;v++)d+=need[v];return d;}
// ---------- loops on the contracted graph ----------
vector<int> lk;                    // frozen link partner (or -1)
vector<array<int,2>> nb;           // current two neighbours of a free square
vector<int> cid,pos,csz,freeId;int nl;
int trace(int v,int c){int u=v,pr=-1,p=0;do{cid[u]=c;pos[u]=p++;int w=nb[u][0];if(w==pr&&p>1){w=nb[u][1];}else if(p==1)w=nb[u][0];pr=u;u=w;}while(u!=v||false);return p;}
static inline void setnb(int v){int c=0;if(lk[v]>=0)nb[v][c++]=lk[v];unsigned m=U[v]&Fr[v];while(m){int k=__builtin_ctz(m);m&=m-1;nb[v][c++]=A[v][k];}}
int main(int argc,char**argv){
  n=atoi(argv[1]);N=atoi(argv[2]);double secs=atof(argv[3]);u64 seed=atoll(argv[4]);const char*out=argv[5];
  rs[0]^=seed*0x9E3779B97F4A7C15ULL;for(int i=0;i<20;i++)rng();
  M=2*n+1;V=M*N;int r=n,s=n+1;double T=argc>6?atof(argv[6]):1.0/(3.0+max(0.0,log(V/9500.0)));
  int dx[8]={r,r,-r,-r,s,s,-s,-s},dy[8]={s,-s,s,-s,r,-r,r,-r};
  A.assign(V,{-1,-1,-1,-1});bk.resize(V);U.assign(V,0);Fr.assign(V,0);
  for(int x=0;x<M;x++)for(int y=0;y<N;y++){int c=0;for(int k=0;k<8;k++){int a=x+dx[k],b=y+dy[k];if(a>=0&&a<M&&b>=0&&b<N)A[x*N+y][c++]=a*N+b;}}
  Fo.assign(V,0);int vu=-1,vv=-1;
  auto slot=[&](int a,int b,bool&virt){for(int k=0;k<4;k++)if(A[a][k]==b){virt=false;return k;}for(int k=0;k<4;k++)if(A[a][k]<0){A[a][k]=b;virt=true;return k;}printf("no slot\n");exit(7);};
  for(int i=7;i+3<argc;i+=4){int a=atoi(argv[i])*N+atoi(argv[i+1]),b=atoi(argv[i+2])*N+atoi(argv[i+3]);bool v1,v2;int k1=slot(a,b,v1),k2=slot(b,a,v2);Fo[a]|=1<<k1;Fo[b]|=1<<k2;U[a]|=1<<k1;U[b]|=1<<k2;if(v1){vu=a;vv=b;}}
  for(int v=0;v<V;v++)for(int k=0;k<4;k++)if(A[v][k]>=0)for(int j=0;j<4;j++)if(A[A[v][k]][j]==v)bk[v][k]=j;
  int d=factor();if(d){printf("n=%d N=%d no 2-factor (missing %d)\n",n,N,d);return 1;}
  {// frozen leaps: endpoints in different strongly connected components of the residual digraph
   vector<int> comp(V,-1),idx(V,-1),low(V),st,it(V,0),cs;vector<char>on(V,0);int cnt=0,nc=0;
   for(int v0=0;v0<V;v0++)if(idx[v0]<0){cs.assign(1,v0);idx[v0]=low[v0]=cnt++;st.push_back(v0);on[v0]=1;
    while(!cs.empty()){int u=cs.back();bool b=blk(u),ps=false;while(it[u]<4){int k=it[u]++;int w=A[u][k];if(w<0||(Fo[u]>>k&1)||(bool)(U[u]>>k&1)==b)continue;if(idx[w]<0){idx[w]=low[w]=cnt++;st.push_back(w);on[w]=1;cs.push_back(w);ps=true;break;}else if(on[w])low[u]=min(low[u],idx[w]);}
     if(ps)continue;cs.pop_back();if(!cs.empty())low[cs.back()]=min(low[cs.back()],low[u]);if(low[u]==idx[u]){int w;do{w=st.back();st.pop_back();on[w]=0;comp[w]=nc;}while(w!=u);nc++;}}}
   for(int v=0;v<V;v++)for(int k=0;k<4;k++)if(A[v][k]>=0&&!(Fo[v]>>k&1)&&comp[v]==comp[A[v][k]])Fr[v]|=1<<k;}
  vector<int> fv;for(int v=0;v<V;v++)if(Fr[v])fv.push_back(v);
  // contract frozen used runs
  lk.assign(V,-1);long long covered=0;for(int v:fv){covered++;unsigned m=U[v]&~Fr[v];if(__builtin_popcount(m)>1){printf("unexpected\n");return 9;}
    if(m){int u=v,k=__builtin_ctz(m);int w=A[u][k];while(!Fr[w]){covered++;unsigned mm=U[w]&~(1u<<bk[u][k]);u=w;k=__builtin_ctz(mm);w=A[u][k];}lk[v]=w;}}
  // each frozen square is seen from both ends
  long long frozen=V-(long long)fv.size();if(covered-(long long)fv.size()!=2*frozen){printf("n=%d N=%d frozen loop exists: no tour (%lld %lld)\n",n,N,covered-(long long)fv.size(),2*frozen);return 5;}
  nb.assign(V,{-1,-1});cid.assign(V,-1);pos.assign(V,0);for(int v:fv)setnb(v);
  nl=0;for(int v:fv)if(cid[v]<0){csz.push_back(0);csz[nl]=trace(v,nl);nl++;}
  printf("n=%d N=%d squares=%d free squares=%zu loops at start=%d T=%.3f\n",n,N,V,fv.size(),nl,T);fflush(stdout);
  vector<int> mark(V,0),pre(V),q;q.reserve(V);int stp=0;long long it=0,acc=0;int best=nl;auto t0=chrono::steady_clock::now();double el=0;
  vector<int> pv,pk;struct C{int c,p,a,b;};vector<C> cut;vector<int> nxt,prv,ids,touched;vector<pair<int,int>> ve;vector<int> par;vector<char> usd,sn;
  int F=fv.size();
  while(nl>1){
    if((++it&511)==0){el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();if(el>secs)break;}
    int u=fv[rng()%F];
    if(it&1){ // half of the time start in a loop that is not the longest one
      int big=0;for(int i=1;i<(int)csz.size();i++)if(csz[i]>csz[big])big=i;for(int t=0;t<400&&cid[u]==big;t++)u=fv[rng()%F];}
    bool b=blk(u);unsigned m=(b?~U[u]:U[u])&Fr[u];if(!m)continue;int k0=__builtin_ctz(m);if((m&(m-1))&&(rng()&1))k0=__builtin_ctz(m&(m-1));
    int w=A[u][k0];stp++;q.clear();q.push_back(w);mark[w]=stp;pre[w]=bk[u][k0];bool ok=false;
    for(size_t i=0;i<q.size()&&!ok;i++){int x=q[i];bool bb=blk(x);unsigned mm=(bb?~U[x]:U[x])&Fr[x];bool rev=rng()&1;
      while(mm){int k=rev?31-__builtin_clz(mm):__builtin_ctz(mm);mm&=~(1u<<k);int z=A[x][k];if(z==u){if(x==w)continue;pre[u]=bk[x][k];ok=true;break;}if(mark[z]!=stp){mark[z]=stp;pre[z]=bk[x][k];q.push_back(z);}}}
    if(!ok)continue;
    // ring: squares pv[i], leap pk[i] leads to pv[i+1]
    pv.clear();pk.clear();{int x=u;do{pv.push_back(x);pk.push_back(pre[x]);x=A[x][pre[x]];}while(x!=u);}
    int L=pv.size();cut.clear();
    for(int i=0;i<L;i++)if(U[pv[i]]>>pk[i]&1){int a=pv[i],bb=pv[(i+1)%L];int c=cid[a],sz=csz[c];if((pos[a]+1)%sz!=pos[bb])swap(a,bb);cut.push_back({c,pos[a],a,bb});}
    int k=cut.size();sort(cut.begin(),cut.end(),[](const C&x,const C&y){return x.c!=y.c?x.c<y.c:x.p<y.p;});
    nxt.assign(k,0);prv.assign(k,0);touched.clear();
    for(int i=0;i<k;){int j=i;while(j<k&&cut[j].c==cut[i].c)j++;for(int t=i;t<j;t++){int t2=t+1<j?t+1:i;nxt[t]=t2;prv[t2]=t;}touched.push_back(cut[i].c);i=j;}
    // arc t runs from cut[t].b to cut[nxt[t]].a ; stubs: 2t = start of arc t (square b), 2t+1 = square a of cut t (end of arc prv[t])
    ve.clear();for(int t=0;t<k;t++){ve.push_back({cut[t].b,2*t});ve.push_back({cut[t].a,2*t+1});}sort(ve.begin(),ve.end());
    usd.assign(2*k,0);par.assign(2*k,-1);
    auto take=[&](int v){auto z=lower_bound(ve.begin(),ve.end(),make_pair(v,-1));while(z!=ve.end()&&z->first==v){if(!usd[z->second]){usd[z->second]=1;return z->second;}++z;}return -1;};
    bool bad=false;for(int i=0;i<L;i++)if(!(U[pv[i]]>>pk[i]&1)){int c1=take(pv[i]),c2=take(pv[(i+1)%L]);if(c1<0||c2<0){bad=true;break;}par[c1]=c2;par[c2]=c1;}
    if(bad){printf("internal error\n");return 2;}
    sn.assign(2*k,0);int loops=0;for(int i=0;i<2*k;i++)if(!sn[i]){loops++;int x=i;do{sn[x]=1;int o=(x&1)?2*prv[x>>1]:2*nxt[x>>1]+1;sn[o]=1;x=par[o];}while(x!=i);}
    int nn=nl-(int)touched.size()+loops;
    if(nn<=nl||rnd()<exp((nl-nn)/T)){
      for(int i=0;i<L;i++){int a=pv[i],kk=pk[i],bb=pv[(i+1)%L];U[a]^=1<<kk;U[bb]^=1<<bk[a][kk];}
      for(int v:pv)setnb(v);acc++;
      ids=touched;while((int)ids.size()<loops){int id;if(!freeId.empty()){id=freeId.back();freeId.pop_back();}else{id=csz.size();csz.push_back(0);}ids.push_back(id);}
      for(int v:pv)cid[v]=-1;int j=0;for(int v:pv)if(cid[v]==-1){int id=ids[j++];csz[id]=trace(v,id);}
      for(;j<(int)ids.size();j++){csz[ids[j]]=0;freeId.push_back(ids[j]);}
      nl=nn;best=min(best,nl);
    }
  }
  el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  printf("  loops=%d best=%d tries=%lld flips=%lld time=%.1fs\n",nl,best,it,acc,el);if(nl!=1)return 3;
  int st=vu>=0?vu:0;string t;int u=st,pr=vu>=0?vv:-1;long long cnt=0;do{int k=-1;for(int kk=0;kk<4;kk++)if((U[u]>>kk&1)&&A[u][kk]!=pr){k=kk;break;}int w=A[u][k];if(u==vv&&w==st)break;int X=w/N-u/N,Y=w%N-u%N;for(int j=0;j<8;j++)if(dx[j]==X&&dy[j]==Y)t+=char('a'+j);pr=u;u=w;cnt++;}while(u!=st&&cnt<=V);
  if((int)t.size()!=V-(vu>=0)){printf("not one loop?! %zu\n",t.size());return 4;}
  FILE*o=fopen(out,"w");fprintf(o,"%d %d %d %d %s\n",n,N,st/N,st%N,t.c_str());fclose(o);printf("  tour written to %s\n",out);fflush(stdout);
}
