// Finite certificates for cellular automata started from one ON cell.
// 2D: outer-totalistic 5-neighbour rule: new = bit (2*(N+S+E+W)+C) of code. Coordinates A=y, B=x-y, C=n-x-y on x>=y>=0, x+y<=n.
// 1D: elementary rule: new = bit (4l+2c+r). Coordinates L=n+i, R=n-i.
// For each rule: search the smallest (K,P) so that X is periodic (period P in every coordinate from K on) on the whole box [0,B)^d, K+2P<=B.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>
using namespace std; typedef unsigned char u8;
int main(int argc,char**argv){
  int dim=atoi(argv[1]), B=atoi(argv[2]), N=atoi(argv[3]); int code;
  while(scanf("%d",&code)==1){
    if(dim==2){
      if(N<4*(B-1)) return 1;
      int W=N+3; vector<u8> cur(W*W,0),nx(W*W,0); // quadrant 0..N+2, reflecting at 0
      vector<u8> X((size_t)B*B*B,2); cur[0]=1; int bg=0;
      vector<long long> cnt; vector<string> ax,dg; vector<int> bgs;
      for(int n=0;n<=N;n++){
        long long c=0; for(int x=0;x<=n;x++){const u8*q=&cur[x*W]; long long s=0; for(int y=1;y<=n;y++) s+=q[y]; c+=(x?2:1)*(2*s+q[0]);}
        cnt.push_back(c); bgs.push_back(bg);
        string s; for(int x=0;x<=n;x++) s+=char('0'+cur[x*W]); ax.push_back(s);
        s=""; for(int x=0;x<=n;x++) s+=char('0'+cur[x*W+x]); dg.push_back(s);
        for(int y=0;y<B&&2*y<=n;y++) for(int b=0;b<B&&2*y+b<=n;b++){int C=n-2*y-b; if(C<B) X[((size_t)y*B+b)*B+C]=cur[(y+b)*W+y];}
        // step: cells 0..N+1; outermost layer kept as background
        int nb=(code>>(bg?9:0))&1;
        for(int x=0;x<W-1;x++){ const u8*q=&cur[x*W],*qu=&cur[(x+1)*W],*qd=&cur[(x?x-1:1)*W]; u8*o=&nx[x*W];
          { int s=2*(q[1]+q[1]+qu[0]+qd[0])+q[0]; o[0]=(code>>s)&1; }
          for(int y=1;y<W-1;y++){ int s=2*(q[y+1]+q[y-1]+qu[y]+qd[y])+q[y]; o[y]=(code>>s)&1; } o[W-1]=nb; }
        for(int y=0;y<W;y++) nx[(W-1)*W+y]=nb;
        swap(cur,nx); bg=nb;
      }
      // cells at distance > n are background: guaranteed by the light cone; N+1,N+2 layers are exact because the cone never reaches them before N+1
      int bestP=0,bestK=0,kk[3]; size_t st[3]={(size_t)B*B,(size_t)B,1};
      for(int P=2;2*P<=B;P+=2){ int K=0; int kd[3];
        for(int d=0;d<3;d++){ int k=0; for(int v=B-P-1;v>=0;v--){ bool bad=false;
              for(int a=0;a<B&&!bad;a++) for(int b=0;b<B;b++){ size_t base; if(d==0) base=(size_t)a*B+b; else if(d==1) base=(size_t)a*B*B+b; else base=(size_t)a*B*B+(size_t)b*B;
                 if(X[base+v*st[d]]!=X[base+(v+P)*st[d]]){bad=true;break;} }
              if(bad){k=v+1;break;} }
          kd[d]=k; if(k>K)K=k; if(K+2*P>B) break; }
        if(K+2*P<=B){ bestP=P;bestK=K; kk[0]=kd[0];kk[1]=kd[1];kk[2]=kd[2]; break; } }
      printf("{\"dim\":2,\"rule\":%d,\"P\":%d,\"K\":%d,\"Kabc\":[%d,%d,%d],\"B\":%d,\"N\":%d,\"cnt\":[",code,bestP,bestK,bestP?kk[0]:-1,bestP?kk[1]:-1,bestP?kk[2]:-1,B,N);
      for(int n=0;n<=N;n++) printf("%s%lld",n?",":"",cnt[n]); printf("],\"bg\":["); for(int n=0;n<=N;n++) printf("%s%d",n?",":"",bgs[n]);
      printf("],\"ax\":["); for(int n=0;n<=N;n++) printf("%s\"%s\"",n?",":"",ax[n].c_str()); printf("],\"dg\":["); for(int n=0;n<=N;n++) printf("%s\"%s\"",n?",":"",dg[n].c_str()); printf("]}\n");
    } else {
      if(N<B-1) return 1;
      int W=2*N+5,o=N+2; vector<u8> cur(W,0),nx(W,0); cur[o]=1; int bg=0; vector<u8> X((size_t)B*B,2); vector<string> rows;
      for(int n=0;n<=N;n++){ string s; for(int i=-n;i<=n;i++) s+=char('0'+cur[o+i]); rows.push_back(s);
        for(int L=0;L<=2*n;L++){int R=2*n-L; if(L<B&&R<B) X[(size_t)L*B+R]=cur[o-n+L];}
        int nb=(code>>(bg?7:0))&1; for(int j=1;j<W-1;j++) nx[j]=(code>>(4*cur[j-1]+2*cur[j]+cur[j+1]))&1; nx[0]=nx[W-1]=nb; swap(cur,nx); bg=nb; }
      int bestP=0,bestK=0,k0=-1,k1=-1;
      for(int P=4;2*P<=B;P+=4){ int kd[2]; for(int d=0;d<2;d++){ int k=0; for(int v=B-P-1;v>=0;v--){ bool bad=false; for(int a=0;a<B;a++){ if((a+v)&1) continue; u8 p=d?X[(size_t)a*B+v]:X[(size_t)v*B+a], q=d?X[(size_t)a*B+v+P]:X[(size_t)(v+P)*B+a]; if(p!=q){bad=true;break;} } if(bad){k=v+1;break;} } kd[d]=k; }
        int K=kd[0]>kd[1]?kd[0]:kd[1]; if(K+2*P<=B){bestP=P;bestK=K;k0=kd[0];k1=kd[1];break;} }
      printf("{\"dim\":1,\"rule\":%d,\"P\":%d,\"K\":%d,\"Kabc\":[%d,%d],\"B\":%d,\"N\":%d,\"rows\":[",code,bestP,bestK,k0,k1,B,N); for(int n=0;n<=N;n++) printf("%s\"%s\"",n?",":"",rows[n].c_str()); printf("]}\n");
    }
    fflush(stdout);
  }
}
