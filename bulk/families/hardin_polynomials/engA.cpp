// Exact counts a(n) for rules that depend on the order pattern (and small differences) of the entries.
// input lines: id tmpl p1 p2 m n0 n1   -> output: id a(n0) ... a(n1)
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64; typedef vector<int> V;
static u64 ipow(u64 a,int e){u64 r=1;while(e--)r*=a;return r;}
typedef function<bool(const int*,int)> Pred;            // window x[0..w-1], n
// number of words of length m over 0..n all of whose windows of length w satisfy pred
u64 win(int w,int m,int n,const Pred&P,int first=-1){
  int q=n+1; if(m<w){ return first>=0?ipow(q,m-1):ipow(q,m);} u64 N=ipow(q,w-1); vector<char> ok(N*q);
  { vector<int> x(w,0); for(u64 i=0;i<N*q;i++){ u64 t=i; for(int j=w-1;j>=0;j--){x[j]=t%q;t/=q;} ok[i]=P(x.data(),n);} }
  vector<u64> f(N,1),g; if(first>=0){ u64 b=N/q; for(u64 i=0;i<N;i++) if((int)(i/b)!=first) f[i]=0; }
  for(int k=w-1;k<m;k++){ g.assign(N,0); u64 M=N/q; for(u64 i=0;i<N;i++) if(f[i]){ u64 b=(i%M)*q; for(int v=0;v<q;v++) if(ok[i*q+v]) g[b+v]+=f[i]; } f.swap(g);} 
  u64 s=0; for(u64 v:f) s+=v; return s; }
// brute force with a whole-word predicate and prefix pruning
u64 dfs(V&x,int k,int m,int n,const function<bool(const V&,int)>&pre){ if(k==m) return 1; u64 s=0; for(int v=0;v<=n;v++){ x[k]=v; if(pre(x,k+1)) s+=dfs(x,k+1,m,n,pre);} return s; }
u64 med3(int a,int b,int c){ return max(min(a,b),min(max(a,b),c)); }
int main(int argc,char**argv){ ios::sync_with_stdio(false); string id,t; int p1,p2,m,n0,n1; map<string,u64> cache;
 while(cin>>id>>t>>p1>>p2>>m>>n0>>n1){ cout<<id; for(int n=n0;n<=n1;n++){ int q=n+1; u64 r=0;
  if(t=="maxmin_no"||t=="maxmin_some"){ int J=p2; bool some=t=="maxmin_some"; int w=p1; r=win(w,m,n,[=](const int*x,int){ int s[8]; memcpy(s,x,4*w); sort(s,s+w); return (s[J-1]==s[J])==some; }); }
  else if(t=="medians") r=win(4,m,n,[](const int*x,int){ return med3(x[0],x[1],x[2])<=med3(x[1],x[2],x[3]); });
  else if(t=="no2inc") r=win(3,m,n,[](const int*x,int){ return !(x[0]<x[1]&&x[1]<x[2]); });
  else if(t=="no2incdec") r=win(3,m,n,[](const int*x,int){ return !(x[0]<x[1]&&x[1]<x[2])&&!(x[0]>x[1]&&x[1]>x[2]); });
  else if(t=="nopeakvalley") r=win(3,m,n,[](const int*x,int){ return !(x[1]>x[0]&&x[1]>x[2])&&!(x[1]<x[0]&&x[1]<x[2]); });
  else if(t=="nopeak") r=win(3,m,n,[](const int*x,int){ return !(x[1]>x[0]&&x[1]>x[2]); });
  else if(t=="zeronadj") r=win(2,m,n,[](const int*x,int n){ return !(x[0]==0&&x[1]==n)&&!(x[0]==n&&x[1]==0); });
  else if(t.substr(0,4)=="nbr_"){ // each element related to at least one neighbour; p2=1: starts with 0
    auto rel=[&](int a,int b){ int d=abs(a-b); if(t=="nbr_ne") return d!=0; if(t=="nbr_ge") return d>=p1; if(t=="nbr_other") return d!=p1; if(t=="nbr_le") return d<=p1; abort(); };
    // state: last value, whether last value already has a good neighbour
    vector<array<u64,2>> f(q),g; for(int a=0;a<q;a++) if(!p2||a==0) f[a][0]=1; for(int k=1;k<m;k++){ g.assign(q,{0,0}); for(int a=0;a<q;a++) for(int s=0;s<2;s++) if(f[a][s]) for(int b=0;b<q;b++){ bool R=rel(a,b); if(!s&&!R) continue; g[b][R]+=f[a][s]; } f.swap(g);} for(int a=0;a<q;a++) r+=f[a][1]; }
  else if(t.substr(0,4)=="rep_"){ // repeated value = x(i)=x(i-1); compare with the previous repeated value
    auto okp=[&](int v,int p)->bool{ int d=v-p,L=n+1; auto md=[&](int a){return ((a%L)+L)%L;}; 
      if(t=="rep_nge") return !(v>=p); if(t=="rep_ngt") return !(v>p); if(t=="rep_neq") return v!=p; if(t=="rep_ndiff1") return abs(d)!=1; if(t=="rep_only1") return abs(d)==1; if(t=="rep_le1") return abs(d)<=1; if(t=="rep_gt1") return abs(d)>1;
      if(t=="rep_p2_0_m1") return d==2||d==0||d==-1; if(t=="rep_p2_m1") return d==2||d==-1; if(t=="rep_pm1mod") return md(d)==md(1)||md(d)==md(-1); if(t=="rep_npm1mod") return !(md(d)==md(1)||md(d)==md(-1)); if(t=="rep_p1mod") return md(d)==md(1); if(t=="rep_np1mod") return md(d)!=md(1); abort(); };
    vector<u64> f(q*(q+1),0),g; for(int a=0;a<q;a++) f[a*(q+1)+q]=1; for(int k=1;k<m;k++){ g.assign(q*(q+1),0); for(int a=0;a<q;a++) for(int p=0;p<=q;p++){ u64 c=f[a*(q+1)+p]; if(!c) continue; for(int b=0;b<q;b++){ if(b!=a) g[b*(q+1)+p]+=c; else if(p==q||okp(b,p)) g[b*(q+1)+b]+=c; } } f.swap(g);} for(u64 c:f) r+=c; }
  else if(t=="first_nge"||t=="first_ngt"){ bool ge=t=="first_nge"; vector<u64> f(q*(q+1),0),g; for(int a=0;a<q;a++) f[a*(q+1)+q]=1; for(int k=1;k<m;k++){ g.assign(q*(q+1),0); for(int a=0;a<q;a++) for(int p=0;p<=q;p++){ u64 c=f[a*(q+1)+p]; if(!c) continue; for(int b=0;b<q;b++){ if(p<q){ if(ge?b>=p:b>p) continue; g[b*(q+1)+p]+=c; } else g[b*(q+1)+(b==a?b:q)]+=c; } } f.swap(g);} for(u64 c:f) r+=c; }
  else if(t=="updown"){ V x(m); r=dfs(x,0,m,n,[](const V&x,int k){ if(k<2) return true; int a=x[k-2],b=x[k-1]; if(b==a-1) for(int i=0;i+1<k-1;i++) if(x[i]==b&&x[i+1]==a) return false; return true; }); }
  else if(t=="up_once"){ V x(m); r=dfs(x,0,m,n,[](const V&x,int k){ if(k<2) return true; int a=x[k-2],b=x[k-1]; if(b==a+1) for(int i=0;i+1<k-1;i++) if(x[i]==a&&x[i+1]==b) return false; return true; }); }
  else if(t=="intro"){ V x(m); r=dfs(x,0,m,n,[](const V&x,int k){ if(k<2||x[k-1]!=x[k-2]) return true; int mx=-1; for(int i=1;i<k-1;i++) if(x[i]==x[i-1]) mx=max(mx,x[i]); return x[k-1]<=mx+1; }); }
  else if(t=="maxima"){ int L=m-2; V b(L); function<void(int)> go=[&](int k){ if(k==L){ V x(m); for(int i=0;i<m;i++){ int v=n; for(int j=max(0,i-2);j<=min(L-1,i);j++) v=min(v,b[j]); x[i]=v; } for(int j=0;j<L;j++) if(max({x[j],x[j+1],x[j+2]})!=b[j]) return; r++; return; } for(b[k]=0;b[k]<=n;b[k]++) go(k+1); }; go(0); }
  else if(t=="median_img"||t=="median_img_ne"){ bool ne=t=="median_img_ne"; // set of images, transfer over (last two values) with subset states
    int L=m-2; map<vector<char>,u64> f,g; vector<char> all(q*q,1); if(ne) for(int a=0;a<q;a++) all[a*q+a]=0; f[all]=1; for(int k=0;k<L;k++){ g.clear(); for(auto&e:f) for(int b=0;b<q;b++){ vector<char> T(q*q,0); bool any=false; for(int x=0;x<q;x++) for(int y=0;y<q;y++) if(e.first[x*q+y]) for(int z=0;z<q;z++) if((!ne||z!=y)&&(int)med3(x,y,z)==b){ T[y*q+z]=1; any=true; } if(any) g[T]+=e.second; } f.swap(g);} for(auto&e:f) r+=e.second; }
  else { r=0; cerr<<"unknown "<<t<<"\n"; }
  cout<<' '<<r; } cout<<endl; } }
