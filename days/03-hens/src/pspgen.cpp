// pspgen: list every base-2 Fermat pseudoprime (Poulet number) n <= X.
// Method. Odd n is a psp iff for every prime p | n we have ord_p(2) | n-1 (plus the Wieferich-square
// cases 1093^2, 3511^2, handled by a full scan of n == p mod p*l_p for p = 1093, 3511).
// Let p1 = largest prime factor of squarefree psp n.
//  Part A (p1 <= P1 = isqrt(X)+1): depth-first search choosing prime factors in DECREASING order.
//    At a node M (product of chosen primes, L = lcm of their orders) the rest r = n/M satisfies
//    r == M^-1 (mod L), r <= X/M.  Either scan that progression (Fermat-testing M*r) or branch on
//    the next smaller prime, whichever is cheaper.  Every psp is reached on its own path.
//  Part B (p1 > P1): then r = n/p1 == 1 (mod l), l = ord_{p1}(2), so p1*(l+1) <= X and l < X/P1.
//    For each d < X/P1 we find all primes p in (P1, X/(d+1)] with 2^d == 1 (mod p):
//    d <= 63: factor 2^d-1 completely (Pollard rho + deterministic Miller-Rabin);
//    d >= 64: sieve the progression p == 1 (mod d or 2d) and test 2^d mod p.
//    Then scan n = p*(1+k*l_p) <= X.
// Every printed n passed 2^(n-1) == 1 (mod n) and is composite. Output: sorted, deduplicated.
// usage: pspgen X [partB_dlo partB_dhi] [partsmask]   (mask 1=A, 2=B, 4=Wieferich)   output to stdout
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long u64; typedef unsigned __int128 u128; typedef uint32_t u32;
static u64 X;
// ---------- Montgomery arithmetic for odd n < 2^63 ----------
struct Mont { u64 n, ninv, one;
  Mont(u64 n_):n(n_){ u64 x=n; for(int i=0;i<6;i++) x*=2-n*x; ninv=-x; one=(u64)(-n)%n; }
  inline u64 redc(u128 T) const { u64 m=(u64)T*ninv; u64 t=(u64)((T+(u128)m*n)>>64); return t>=n?t-n:t; }
  inline u64 mul(u64 a,u64 b) const { return redc((u128)a*b); }
  inline u64 dbl(u64 a) const { a<<=1; return a>=n?a-n:a; }
  // 2^e in Montgomery form
  inline u64 pow2(u64 e) const { if(e==0) return one; int b=63-__builtin_clzll(e); u64 x=dbl(one); // 2
    for(int i=b-1;i>=0;i--){ x=mul(x,x); if((e>>i)&1) x=dbl(x);} return x; }
};
static inline bool fermat2(u64 n){ if(!(n&1)||n<3) return false; Mont M(n); return M.pow2(n-1)==M.one; }
// ---------- plain helpers ----------
static u64 mulmod(u64 a,u64 b,u64 m){ return (u64)((u128)a*b%m); }
static u64 powmod(u64 a,u64 e,u64 m){ u64 r=1%m; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1;} return r; }
static bool isprime64(u64 n){ if(n<2) return false; for(u64 p:{2,3,5,7,11,13,17,19,23,29,31,37}){ if(n%p==0) return n==p; }
  u64 d=n-1; int s=0; while(!(d&1)){d>>=1;s++;}
  for(u64 a:{2,3,5,7,11,13,17,19,23,29,31,37}){ u64 x=powmod(a,d,n); if(x==1||x==n-1) continue; bool ok=false;
    for(int i=1;i<s;i++){ x=mulmod(x,x,n); if(x==n-1){ok=true;break;} } if(!ok) return false; } return true; }
static u64 rho(u64 n){ if(n%2==0) return 2; for(u64 c=1;;c++){ u64 x=2,y=2,d=1; auto f=[&](u64 v){return (mulmod(v,v,n)+c)%n;};
    while(d==1){ x=f(x); y=f(f(y)); d=__gcd(x>y?x-y:y-x,n);} if(d!=n) return d; } }
static void factor(u64 n, vector<u64>&out){ if(n==1) return; if(isprime64(n)){out.push_back(n);return;}
  for(u64 p=2;p<1000;p++) if(n%p==0){ out.push_back(p); factor(n/p,out); return; }
  u64 d=rho(n); factor(d,out); factor(n/d,out); }
static inline u32 inv32(u32 a,u32 m){ int32_t t=0,nt=1; uint32_t r=m,nr=a; while(nr){ uint32_t q=r/nr; int32_t tmp=t-(int32_t)q*nt; t=nt; nt=tmp; uint32_t tr=r-q*nr; r=nr; nr=tr; } if(t<0) t+=m; return (u32)t; }
static u64 egcd_inv(u64 a,u64 m){ // inverse of a mod m, gcd must be 1; returns 0 if not invertible (m>1)
  long long t=0,nt=1; long long r=m, nr=a%m; while(nr){ long long q=r/nr; long long tmp=t-q*nt; t=nt; nt=tmp; tmp=r-q*nr; r=nr; nr=tmp; }
  if(r!=1) return 0; if(t<0) t+=m; return (u64)t; }
// ---------- data ----------
static vector<u32> primes; static vector<u32> spf; static vector<u64> ordv; // ord of primes[i]
static vector<u64> out;
static u64 P1;
static u64 ord2_prime_small(u32 p){ // p odd prime <= P1
  u64 l=p-1; u64 m=p-1; while(m>1){ u32 q=spf[m]; while(m%q==0) m/=q; while(l%q==0 && powmod(2,l/q,p)==1) l/=q; } return l; }
static u64 nodes=0, tests=0;
static void scan_prog(u64 M,u64 c,u64 L,u64 R){ // r = c + t*L, 2<=r<=R; test n=M*r
  u64 r=c; if(r<2){ r+=L*((2-r+L-1)/L); }
  for(; r<=R; r+=L){ u64 n=M*r; tests++; if(fermat2(n)) out.push_back(n); }
}
static const double KBR=3.0;
static void dfs(u64 M,u64 L,size_t jidx /*index of smallest chosen prime*/, int depth){
  nodes++;
  if(depth>=2 && (M-1)%L==0) { tests++; if(fermat2(M)) out.push_back(M); }
  u64 R=X/M; if(R<3) return;
  u64 c = (L==1)?0:egcd_inv(M%L,L); if(L>1 && c==0) return; // gcd(M,L)!=1
  // children: primes q < primes[jidx], q <= R
  size_t nch = jidx; if(R < primes[jidx]) nch = upper_bound(primes.begin(),primes.end(),(u32)R)-primes.begin();
  if(nch>0 && primes[0]==2) nch--; // skip 2 (primes[0]==2)
  double prog = (double)R/(double)L;
  if(prog <= KBR*(double)nch + 64){ scan_prog(M,c,L,R); return; }
  size_t lim = (R < primes[jidx]) ? (size_t)(upper_bound(primes.begin(),primes.end(),(u32)R)-primes.begin()) : jidx;
  for(size_t i=1;i<lim;i++){ u64 q=primes[i]; if(L%q==0) continue; u64 lq=ordv[i]; if(__gcd(lq,M)!=1) continue;
    u64 L2=L/__gcd(L,lq)*lq; dfs(M*q,L2,i,depth+1); }
}
int main(int argc,char**argv){
  X=strtoull(argv[1],0,10); u64 dlo=1, dhi=~0ULL; int mask=7;
  if(argc>=4){ dlo=strtoull(argv[2],0,10); dhi=strtoull(argv[3],0,10);} if(argc>=5) mask=atoi(argv[4]);
  P1=(u64)sqrtl((long double)X); while(P1*P1>X) P1--; while((P1+1)*(P1+1)<=X) P1++; P1+=1;
  u64 S=max<u64>(P1, X/P1+2)+2; spf.assign(S+1,0);
  for(u64 i=2;i<=S;i++) if(!spf[i]){ for(u64 j=i;j<=S;j+=i) if(!spf[j]) spf[j]=i; }
  for(u64 i=2;i<=P1;i++) if(spf[i]==i) primes.push_back(i);
  ordv.assign(primes.size(),0); for(size_t i=1;i<primes.size();i++) ordv[i]=ord2_prime_small(primes[i]);
  fprintf(stderr,"X=%llu P1=%llu primes=%zu\n",X,P1,primes.size());
  if(mask&1){ // Part A
    for(size_t i=1;i<primes.size();i++){ dfs(primes[i],ordv[i],i,1); }
    fprintf(stderr,"partA done nodes=%llu tests=%llu found=%zu\n",nodes,tests,out.size());
  }
  if(mask&4){ // Wieferich squares: full progression for 1093, 3511
    for(u64 p: {1093ULL,3511ULL}){ u64 l=p-1; { vector<u64> f; factor(p-1,f); sort(f.begin(),f.end()); f.erase(unique(f.begin(),f.end()),f.end());
        for(u64 q:f) while(l%q==0 && powmod(2,l/q,p)==1) l/=q; }
      fprintf(stderr,"wieferich scan p=%llu l=%llu\n",p,l);
      for(u64 n=p+p*l; n<=X; n+=p*l){ tests++; if(fermat2(n)) out.push_back(n);} }
  }
  if(mask&2){ // Part B
    u64 D=X/P1; vector<u64> bigp; u64 cand=0, pw=0;
    const u32 Q=32768; vector<u32> sp; for(u32 q=3;q<Q;q++){ bool pr=true; for(u32 t=2;t*t<=q;t++) if(q%t==0){pr=false;break;} if(pr) sp.push_back(q);} 
    vector<u32> st(sp.size()); const u64 SEG=1<<16; vector<uint8_t> mark(SEG);
    for(u64 d=max<u64>(1,dlo); d<=D && d<=dhi; d++){
      u64 hi=X/(d+1); if(hi<=P1) continue;
      if(d<=63){ vector<u64> f; factor((1ULL<<d)-1,f); for(u64 p:f) if(p>P1 && p<=hi) bigp.push_back(p); continue; }
      // p prime with ord_p(2) = d exactly: p = 1 + j*d, and (2 is a QR mod p, i.e. p = +-1 mod 8) <=> j even.
      // p mod 8 depends on j mod 8, so only some residues r = j mod 8 are possible: p = (1+r*d) + t*(8d).
      u64 S8=8*d;
      for(u64 r=0;r<8;r++){
        u64 a=1+r*d; u64 pm=a&7; if(!(pm&1)) continue; bool qr=(pm==1||pm==7); if(qr != (r%2==0)) continue;
        u64 tmin=(P1>=a)?(P1-a)/S8+1:0; if(hi<a) continue; u64 tmax=(hi-a)/S8; if(tmax<tmin) continue;
        u64 cnt=tmax-tmin+1; cand+=cnt;
        auto test=[&](u64 p){ pw++; Mont Mo(p); if(Mo.pow2(d)==Mo.one && isprime64(p)) bigp.push_back(p); };
        if(cnt<4096){ for(u64 t=tmin;t<=tmax;t++){ u64 p=a+t*S8; if(p%3==0||p%5==0||p%7==0||p%11==0||p%13==0) { if(p>13) continue; } test(p);} continue; }
        // sieve: p = a + t*S8 divisible by q <=> t == -a*S8^{-1} (mod q)
        size_t nsp=sp.size(); { u64 qlim=cnt/2; if(qlim<Q) nsp=upper_bound(sp.begin(),sp.end(),(u32)qlim)-sp.begin(); }
        for(size_t k=0;k<nsp;k++){ u32 q=sp[k]; u32 sm=(u32)(S8%q); if(sm==0){ st[k]=UINT32_MAX; continue;} u64 iv=inv32(sm,q);
          u64 r0=(q - (a%q)*iv%q)%q; st[k]=(u32)((r0 + q - (tmin%q))%q); }
        for(u64 t0=tmin;t0<=tmax;t0+=SEG){ u64 len=min<u64>(SEG,tmax-t0+1); memset(mark.data(),0,len);
          for(size_t k=0;k<nsp;k++){ if(st[k]==UINT32_MAX) continue; u32 q=sp[k]; u64 o=st[k];
            for(;o<len;o+=q) mark[o]=1; st[k]=(u32)(o-len); }
          for(u64 o=0;o<len;o++) if(!mark[o]){ u64 p=a+(t0+o)*S8; test(p); }
        }
      }
    }
    if(argc>=6){ FILE*f=fopen(argv[5],"r"); u64 x; while(fscanf(f,"%llu",&x)==1) if(x>P1) bigp.push_back(x); fclose(f); }
    sort(bigp.begin(),bigp.end()); bigp.erase(unique(bigp.begin(),bigp.end()),bigp.end());
    fprintf(stderr,"partB: candidates=%llu powmods=%llu primes_small_order=%zu\n",cand,pw,bigp.size());
    if(mask&8){ for(u64 p:bigp) printf("%llu\n",p); return 0; }
    for(u64 p:bigp){ // exact order: divisor of p-1
      vector<u64> f; factor(p-1,f); sort(f.begin(),f.end()); f.erase(unique(f.begin(),f.end()),f.end());
      u64 l=p-1; for(u64 q:f) while(l%q==0 && powmod(2,l/q,p)==1) l/=q;
      if(p>X/(l+1)) continue;
      for(u64 r=1+l; r<=X/p; r+=l){ tests++; u64 n=p*r; if(fermat2(n)) out.push_back(n);} }
  }
  sort(out.begin(),out.end()); out.erase(unique(out.begin(),out.end()),out.end());
  // drop primes (fermat2 passes for primes): keep composites only
  vector<u64> res; for(u64 n:out) if(!isprime64(n)) res.push_back(n);
  fprintf(stderr,"tests=%llu found=%zu\n",tests,res.size());
  for(u64 n:res) printf("%llu\n",n);
}
