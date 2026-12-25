// Three Poulet numbers in geometric progression a<b<c, b^2 = a*c, all from a sorted list.
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1%m; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static bool isprime64(u64 n){ if(n<2) return false; for(u64 p:{2,3,5,7,11,13,17,19,23,29,31,37}){ if(n%p==0) return n==p; }
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(u64 a:{2,3,5,7,11,13,17,19,23,29,31,37}){ u64 x=powmod(a,d,n); if(x==1||x==n-1) continue; bool ok=false;
    for(int i=1;i<s;i++){ x=mulmod(x,x,n); if(x==n-1){ok=true;break;} } if(!ok) return false; } return true; }
static u64 rho(u64 n){ if(n%2==0) return 2; for(u64 c=1;;c++){ u64 x=2,y=2,d=1; auto f=[&](u64 v){return (mulmod(v,v,n)+c)%n;};
    while(d==1){ x=f(x); y=f(f(y)); d=__gcd(x>y?x-y:y-x,n);} if(d!=n) return d; } }
static void factor(u64 n, map<u64,int>&out){ if(n==1) return; if(isprime64(n)){out[n]++;return;}
  for(u64 p=2;p<200;p++) if(n%p==0){ out[p]++; factor(n/p,out); return; }
  u64 d=rho(n); factor(d,out); factor(n/d,out); }
int main(int argc,char**argv){ vector<u64> a; {FILE*f=fopen(argv[1],"r"); u64 x; while(fscanf(f,"%llu",&x)==1) a.push_back(x); fclose(f);}
  unordered_set<u64> S(a.begin(),a.end()); u64 MAXV=a.back(); long cnt=0, cntint=0;
  for(u64 b:a){ map<u64,int> F; factor(b,F); vector<u64> divs={1}; 
    for(auto&[p,e]:F){ size_t m=divs.size(); u64 pk=1; for(int k=1;k<=2*e;k++){ pk*=p; for(size_t i=0;i<m;i++){ u128 v=(u128)divs[i]*pk; if(v<b) divs.push_back((u64)v);} } }
    for(u64 x:divs){ if(x>=b || !S.count(x)) continue; u128 c=(u128)b*b/x; if(c>MAXV) continue; if(S.count((u64)c)){ cnt++; bool integ=(b%x==0); if(integ) cntint++;
        if(cnt<=40 || integ) printf("GP %llu %llu %llu%s\n",x,b,(u64)c, integ?"  (integer ratio)":""); } } }
  printf("total GP triples with c<=%llu: %ld (integer ratio: %ld)\n",MAXV,cnt,cntint);
}
