// Partial descriptions with unknown cells ("*"): F: classes of (A,B,C)=(y, x-y, n-x-y) -> {0,1,*}, class(v)=v if v<K else K+((v-K)mod P).
// Start from the values that are constant in a simulation, then demote to * every class whose update is not forced by the known neighbours (all values of
// unknown neighbours are tried), until stable. What remains is proved for all cells by induction on n.
// VERSION WITH TWO CONES split at x=n/2: cone 0: C>=B, coordinates (A,m=B,d=C-B); cone 1: C<B, coordinates (A,m=C,d=B-C).
// usage: absint2 rule  (reads list of "P K" pairs from argv)
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std; typedef unsigned char u8;
int main(int argc,char**argv){ int code=atoi(argv[1]); 
  for(int ai=2;ai+1<argc;ai+=2){ int P=atoi(argv[ai]),K=atoi(argv[ai+1]); int M=K+P,B=K+3*P+4,Bx=K+2*P+4,N=5*(B-1); int W=N+3;
    vector<u8> cur((size_t)W*W,0),nx((size_t)W*W,0); cur[0]=1; int bg=0; vector<u8> bgs; vector<u8> F((size_t)2*M*M*M,3); auto red=[&](int v){return v<M?v:K+(v-K)%P;};
    vector<int> rd(2*B+9); for(int v=0;v<2*B+9;v++) rd[v]=red(v); auto ix=[&](int A,int b,int C)->size_t{ int cn=C<b; int mm=cn?C:b, d=cn?b-C:C-b; return (((size_t)cn*M+rd[A])*M+rd[mm])*M+rd[d]; };
    for(int n=0;n<=N;n++){ bgs.push_back(bg);
      for(int y=0;y<B&&2*y<=n;y++) for(int b=0;2*y+b<=n;b++){int C=n-2*y-b; if(min(b,C)<B&&abs(b-C)<B){ u8&f=F[ix(y,b,C)]; u8 v=cur[(size_t)(y+b)*W+y]; if(f==3) f=v; else if(f!=v) f=2; }}
      int nb=(code>>(bg?9:0))&1; int lim=min(W-1,n+3); u8 tab[10]; for(int t=0;t<10;t++) tab[t]=(code>>t)&1;
      for(int x=0;x<lim;x++){ const u8*q=&cur[(size_t)x*W],*qu=&cur[(size_t)(x+1)*W],*qd=&cur[(size_t)(x?x-1:1)*W]; u8*o=&nx[(size_t)x*W]; o[0]=tab[2*(q[1]+q[1]+qu[0]+qd[0])+q[0]]; for(int y=1;y<lim;y++) o[y]=tab[2*(q[y+1]+q[y-1]+qu[y]+qd[y])+q[y]]; }
      int L2=min(W,n+6); for(int x=0;x<L2;x++) for(int y=(x<lim?lim:0);y<L2;y++) nx[(size_t)x*W+y]=nb; swap(cur,nx); bg=nb; }
    for(auto&f:F) if(f==3) f=2;
    bool per2=(code&1)&&!((code>>9)&1); auto bgv=[&](int n)->int{ if(n==0||!(code&1)) return 0; return per2?(n&1):1; };
    if(F[0]!=1&&K>0){printf("bad\n");continue;}
    auto get=[&](int A,int b,int C,int n)->int{ // value at time n of cell with coordinates A,b,C (A,b may be -1 -> handled by caller)
      if(C<0) return bgv(n); return F[ix(A,b,C)]; };
    int sweeps=0; bool ch=true; while(ch){ ch=false; sweeps++;
      for(int A=0;A<Bx;A++) for(int mm=0;mm<Bx;mm++){ for(int dd=-Bx+1;dd<Bx;dd++){ int b=dd<0?mm-dd:mm,C=dd<0?mm:mm+dd; int n=2*A+b+C; if(n==0) continue; u8&f=F[ix(A,b,C)]; if(f==2) continue; int m=n-1;
          int x=A+b,y=A; int v[5]; v[4]=get(A,b,C-1,m); int px[4]={x+1,x-1,x,x},py[4]={y,y,y+1,y-1}; 
          int cx[4],cy[4],cm[4],nc=0; for(int j=0;j<4;j++){ int X=abs(px[j]),Y=abs(py[j]); if(X<Y) swap(X,Y); int h=0; while(h<nc&&(cx[h]!=X||cy[h]!=Y)) h++; if(h==nc){cx[nc]=X;cy[nc]=Y;cm[nc]=0;nc++;} cm[h]++; }
          // the same cell seen twice (mirror symmetry) is one unknown with multiplicity
          int sums=1; for(int h=0;h<nc;h++){ int u=get(cy[h],cx[h]-cy[h],m-cx[h]-cy[h],m); if(u==2) sums|=sums<<cm[h]; else if(u==1) sums<<=cm[h]; }
          bool ok=true; for(int c=0;c<2&&ok;c++){ if(v[4]!=2&&v[4]!=c) continue; for(int s=0;s<=4;s++) if((sums>>s&1)&&((code>>(2*s+c))&1)!=f){ok=false;break;} }
          if(!ok){ f=2; ch=true; } } } }
    long kn=0; for(auto f:F) kn+=(f!=2); int ax=1,dg=1; for(int i=0;i<M;i++) for(int j=0;j<M;j++){ if(F[(size_t)i*M+j]==2) ax=0; if(j>0&&F[(size_t)M*M*M+(size_t)i*M+j]==2) ax=0; if(F[(size_t)i*M*M+j]==2) dg=0; }
    printf("{\"cones\":2,\"rule\":%d,\"P\":%d,\"K\":%d,\"axis\":%d,\"diag\":%d,\"known\":%ld,\"of\":%ld,\"sweeps\":%d}\n",code,P,K,ax,dg,kn,(long)F.size(),sweeps); fflush(stdout); if(ax&&dg) break; } }
