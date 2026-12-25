// 1D elementary rule from a single ON cell. Coordinates: j=|i|, C=n-|i|, separately for i>=0 and i<=0.
// Find the smallest (P,K), P even, with X_side(j+P,C)=X_side(j,C) for j>=K and X_side(j,C+P)=X_side(j,C) for C>=K on the box [0,B)^2, K+2P<=B.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std; typedef unsigned char u8;
int main(int argc,char**argv){ int B=atoi(argv[1]),N=atoi(argv[2]),code; if(N<2*(B-1)) return 1;
  while(scanf("%d",&code)==1){ int W=2*N+5,o=N+2; vector<u8> cur(W,0),nx(W,0); cur[o]=1; int bg=0; vector<u8> X[2]; X[0].assign((size_t)B*B,2); X[1]=X[0]; vector<string> rows; vector<int> bgs;
    for(int n=0;n<=N;n++){ string s; for(int i=-n;i<=n;i++) s+=char('0'+cur[o+i]); rows.push_back(s); bgs.push_back(bg);
      for(int j=0;j<=n&&j<B;j++) if(n-j<B){ X[0][(size_t)j*B+n-j]=cur[o+j]; X[1][(size_t)j*B+n-j]=cur[o-j]; }
      int nb=(code>>(bg?7:0))&1; for(int j=1;j<W-1;j++) nx[j]=(code>>(4*cur[j-1]+2*cur[j]+cur[j+1]))&1; nx[0]=nx[W-1]=nb; swap(cur,nx); bg=nb; }
    int bP=0,bK=0,kj=-1,kc=-1;
    for(int P=2;3*P<=B;P+=2){ int kd[2]={0,0}; for(int d=0;d<2;d++) for(int s=0;s<2;s++){ int k=0; for(int v=B-P-1;v>=0;v--){ bool bad=false; for(int a=0;a<B;a++){ u8 p=d?X[s][(size_t)a*B+v]:X[s][(size_t)v*B+a], q=d?X[s][(size_t)a*B+v+P]:X[s][(size_t)(v+P)*B+a]; if(p!=q){bad=true;break;} } if(bad){k=v+1;break;} } if(k>kd[d])kd[d]=k; }
      int K=kd[0]>kd[1]?kd[0]:kd[1]; if(K+2*P<=B){bP=P;bK=K;kj=kd[0];kc=kd[1];break;} }
    printf("{\"dim\":1,\"rule\":%d,\"P\":%d,\"K\":%d,\"Kabc\":[%d,%d],\"B\":%d,\"N\":%d,\"bg\":[",code,bP,bK,kj,kc,B,N); for(int n=0;n<=N;n++) printf("%s%d",n?",":"",bgs[n]); printf("],\"rows\":["); for(int n=0;n<=N;n++) printf("%s\"%s\"",n?",":"",rows[n].c_str()); printf("]}\n"); }
}
