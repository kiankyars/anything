// For {n,n+1}-leaper on (2n+1) x N: max number of edges in a simple 2-matching (bipartite max flow).
// prints deficiency (number of missing edges) for each even N.
#include <bits/stdc++.h>
using namespace std;
struct Dinic{
  struct E{int to,cap;};
  vector<E> es; vector<vector<int>> g; vector<int> lev,it;
  Dinic(int n):g(n),lev(n),it(n){}
  void add(int a,int b,int c){g[a].push_back(es.size());es.push_back({b,c});g[b].push_back(es.size());es.push_back({a,0});}
  bool bfs(int s,int t){fill(lev.begin(),lev.end(),-1);lev[s]=0;vector<int>q{s};for(size_t i=0;i<q.size();i++){int u=q[i];for(int id:g[u])if(es[id].cap&&lev[es[id].to]<0){lev[es[id].to]=lev[u]+1;q.push_back(es[id].to);}}return lev[t]>=0;}
  int dfs(int u,int t,int f){if(u==t)return f;for(int&i=it[u];i<(int)g[u].size();i++){int id=g[u][i];int v=es[id].to;if(es[id].cap&&lev[v]==lev[u]+1){int d=dfs(v,t,min(f,es[id].cap));if(d){es[id].cap-=d;es[id^1].cap+=d;return d;}}}return 0;}
  long long run(int s,int t){long long r=0;while(bfs(s,t)){fill(it.begin(),it.end(),0);while(int d=dfs(s,t,1<<30))r+=d;}return r;}
};
int main(int argc,char**argv){
  int n0=atoi(argv[1]),n1=atoi(argv[2]);
  int extra=argc>3?atoi(argv[3]):10;
  for(int n=n0;n<=n1;n++){
    int r=n,s=n+1,M=2*n+1;
    printf("n=%d:",n);
    int found=0;
    for(int N=2;;N+=2){
      int V=M*N;
      Dinic D(V+2);
      auto id=[&](int x,int y){return x*N+y;};
      int S=V,T=V+1;
      for(int x=0;x<M;x++)for(int y=0;y<N;y++){
        if((x+y)&1){D.add(id(x,y),T,2);continue;}
        D.add(S,id(x,y),2);
        int dx[8]={r,r,-r,-r,s,s,-s,-s},dy[8]={s,-s,s,-s,r,-r,r,-r};
        for(int k=0;k<8;k++){int a=x+dx[k],b=y+dy[k];if(a>=0&&a<M&&b>=0&&b<N)D.add(id(x,y),id(a,b),1);}
      }
      long long f=D.run(S,T);
      long long def=V-f;
      if(def==0){printf(" [%d]",N);found++;}
      else if(found||N>= (n<4?2:n*n+4*n)) printf(" %d:%lld",N,def);
      if(found&&found>=extra)break;
      if(N>3*n*n+200)break;
    }
    printf("\n");fflush(stdout);
  }
}
