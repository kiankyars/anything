#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
typedef unsigned long long u64; typedef unsigned __int128 u128; using std::vector;
static std::string s128(u128 x){ if(!x) return "0"; std::string s; while(x){ s+=char('0'+(int)(x%10)); x/=10; } std::reverse(s.begin(),s.end()); return s; }
// #{p in [0,n]^m : sum i*p_i = n*m(m+1)/4 [, sum p_i = n*m/2]}.  Weighted sums are taken relative to h=floor((m+1)/2) when sum p_i is fixed.
static u128 galley(int m,int c,int n){ if((n*m*(m+1))%4) return 0; if(c==2&&(n*m)%2) return 0; long T=(long)n*m*(m+1)/4;
  if(c==1){ vector<u128> f(T+1,0),g; f[0]=1; for(int i=1;i<=m;i++){ g=f; for(long t=i;t<=T;t++) g[t]+=g[t-i]; for(long t=T;t>=(long)i*(n+1);t--) g[t]-=0; vector<u128> h(T+1); for(long t=0;t<=T;t++) h[t]=g[t]-(t>=(long)i*(n+1)?g[t-(long)i*(n+1)]:0); f.swap(h); } return f[T]; }
  int hh=(m+1)/2; long S=(long)n*m/2, target=T-hh*S; // sum (i-hh) p_i
  auto half=[&](const vector<int>&w,long&lo,long&W,long&Smax){ lo=0; long hi=0; for(int x:w){ if(x<0) lo+=(long)x*n; else hi+=(long)x*n; } W=hi-lo+1; Smax=(long)w.size()*n; vector<u64> f((Smax+1)*W,0),g; f[(0)*W+(0-lo)]=1; long top=0; for(int x:w){ g.assign((Smax+1)*W,0); top+=n; for(long s=0;s<=top;s++){ u64*G=&g[s*W]; const u64*F=&f[s*W]; for(long t=0;t<W;t++) G[t]=F[t]; if(s>=1){ const u64*G1=&g[(s-1)*W]; long a=std::max(0L,(long)x),b=std::min(W,W+x); for(long t=a;t<b;t++) G[t]+=G1[t-x]; } if(s>=n+1){ const u64*F1=&f[(s-n-1)*W]; long sh=(long)x*(n+1); long a=std::max(0L,sh),b=std::min(W,W+sh); for(long t=a;t<b;t++) G[t]-=F1[t-sh]; } } f.swap(g); } return f; };
  vector<int> A,B; for(int i=1;i<=m;i++){ int x=i-hh; ((i-1)%4==0||(i-1)%4==3?A:B).push_back(x); } long la,Wa,Sa,lb,Wb,Sb; auto F=half(A,la,Wa,Sa),G=half(B,lb,Wb,Sb); u128 r=0; for(long s=std::max(0L,S-Sb);s<=std::min(S,Sa);s++) for(long t=0;t<Wa;t++){ u64 x=F[s*Wa+t]; if(!x) continue; long o=target-(t+la)-lb; if(o<0||o>=Wb) continue; r+=(u128)x*G[(S-s)*Wb+o]; } return r; }
int main(int argc,char**argv){ int m=atoi(argv[1]),c=atoi(argv[2]),K=atoi(argv[3]); for(int n=0;n<=K;n++) printf("%s\n",s128(galley(m,c,n)).c_str()); }
