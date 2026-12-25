// signed_outline.cpp : another later check of the snowflake counts. It never looks at what hangs together with what.
//
// Give every outline curve of a pattern a direction o = +1 or -1 and multiply weights on the way: w^o for a 60-degree turn
// one way, w^-o for a turn the other way (w = a primitive 24th root of 1), and s^o or s^-o whenever the curve crosses the ray
// through the corner cells (0 = the seam of the paper cone). Now add up over all directions:
//    a curve that does not go round the tip makes 6 turns more one way than the other:  w^6 + w^-6 = i - i = 0,
//    a curve round the tip makes 1 turn and crosses the seam once:                      z + 1/z with z = w*s.
// s is chosen so that z + 1/z = e, an infinitesimal with e*e = 0. So everything cancels except patterns whose outline is ONE
// curve round the tip, that is: in one piece and without holes. They are the coefficient of e.
// Every rule is local: the state is just the colours of the rim cells and one sign per outline strand crossing the rim.
// All arithmetic is modulo the prime P (24 divides P-1), so the output is F(n) modulo P (mirror images counted separately).
//
// The rings are visited from the outside to the tip. usage: signed_outline N [slack]      prints n and F(n) mod P for n <= N
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
using namespace std; typedef uint64_t u64; typedef uint32_t u32;
static const u64 P=2147483497; static int N,SLACK; static u64 W[49];              // W[e+24] = w^e
static u64 power(u64 a,u64 e){ u64 r=1; for(a%=P;e;e>>=1,a=a*a%P) if(e&1) r=r*a%P; return r; }
struct Table{ vector<u64> key; vector<u32> co,h; u64 mask;                         // state -> numbers (finite part, e part) for each size
  static u64 mix(u64 x){ x*=0x9E3779B97F4A7C15ULL; x^=x>>31; x*=0xBF58476D1CE4E5B9ULL; return x^(x>>32); }
  void clear(size_t est){ size_t c=1024; while(c<2*est) c*=2; h.assign(c,~0u); mask=c-1; key.clear(); co.clear(); }
  u32*get(u64 k){ u64 p=mix(k)&mask; while(h[p]!=~0u&&key[h[p]]!=k) p=(p+1)&mask;
    if(h[p]==~0u){ if(key.size()*3>h.size()*2){ h.assign(h.size()*2,~0u); mask=h.size()-1; for(size_t i=0;i<key.size();i++){ u64 q=mix(key[i])&mask; while(h[q]!=~0u) q=(q+1)&mask; h[q]=i; } return get(k); }
      h[p]=key.size(); key.push_back(k); co.resize(co.size()+2*(N+1),0); } return &co[(size_t)h[p]*2*(N+1)]; } };
// Colours b on a rim of L cells at ring k: can a finished snowflake with n <= N look like this? All filled runs must hang together, inside or
// outside the rim, so every empty gap but one is bridged (a gap of g cells costs at least g more cells; the one at the corner may be cheaper:
// count 0), and each ring further in needs a cell. Two cells are given away as a margin; slack = 2 more changed nothing for N = 16 and 20.
// The answer depends on the colours only, so dropping a rim never disturbs the cancellation.
static bool possible(u64 b,int L,int k){ if(!b) return true; int c=__builtin_popcountll(b),sum=0,big=0,s=0; while(!(b>>s&1)) s++;
  for(int x=1,g=0,cor=0;x<=L;x++){ int q=(s+x)%L; if(b>>q&1){ if(!cor){ sum+=g; big=max(big,g); } g=cor=0; } else { g++; if(q==0) cor=1; } }
  return c+k-1+sum-big-2-SLACK<=N; }
int main(int argc,char**argv){ N=atoi(argv[1]); SLACK=argc>2?atoi(argv[2]):0; if(N>30) return 1; u64 w=0; for(u64 g=2;!w;g++){ u64 c=power(g,(P-1)/24); if(power(c,12)==P-1&&power(c,8)!=1) w=c; }
  for(int e=-24;e<=24;e++) W[e+24]=power(w,e+48); u64 a=(P-power(w,6))*power(2,P-2)%P;    // s = w^5 (1 + a e),  1/s = w^-5 (1 - a e)
  Table cur,nxt; cur.clear(16); cur.get(0)[0]=1; size_t peak=0; auto sgn=[](int c){ return c?1:-1; };
  for(int k=N;k>=1;k--){ int L=k+1;                                                // rim = ring k+1 (cells 0..k); lay ring k below it
    for(int j=0;j<=k;j++){ nxt.clear(cur.key.size()*3/2+16);                       // j<k: cell j of the old ring gives way to cell j of ring k; j=k: drop the last old cell
      auto put=[&](u64 b,u64 sg,const u32*src,int add,int turn,int seam){ if(!possible(b,j<k?L:k,k)) return; int lim=N-(b?k-1:0); u64 c=W[turn+5*seam+24],as=seam==0?0:seam>0?a:P-a; u32*d=nxt.get(b|sg<<32);
        for(int n=0;n+add<=lim;n++){ u64 u=src[2*n],v=src[2*n+1]; if(!(u|v)) continue; v=(v+as*u)%P; u32*t=d+2*(n+add); t[0]=(t[0]+u*c)%P; t[1]=(t[1]+v*c)%P; } };
      for(size_t x=0;x<cur.key.size();x++){ u64 b=cur.key[x]&0xffffffffu,sg=cur.key[x]>>32; const u32*src=&cur.co[x*2*(N+1)];
        int jr=j<k?j+1:0, B=b>>j&1, A=(j?b>>(j-1):b>>k)&1, C=b>>jr&1, o1=sg>>j&1?1:-1, o2=sg>>jr&1?1:-1; bool l=A!=B,r=B!=C; u64 bl=1ULL<<j,br=1ULL<<jr,rest=sg&~(bl|br);
        if(j==k){ u64 nb=b&(bl-1); if(l&&r){ if(o1==o2) put(nb,rest,src,0,o1*sgn(B),0); } else if(l) put(nb,rest|(o1>0),src,0,o1*sgn(A),0); else put(nb,rest|(r&&o2>0),src,0,r?o2*sgn(C):0,0); continue; }
        put(b,sg,src,B,(l?o1*sgn(A):0)+(r?o2*sgn(C):0),0);                          // new cell has the colour of the old one
        int X=1-B,sm=j==0?X-B:0; u64 nb=b^bl;                                        // new cell has the other colour
        if(!l&&!r) for(int o=-1;o<=1;o+=2) put(nb,sg|(o>0?bl|br:0),src,X,2*o*sgn(X),o*sm);
        else if(l&&!r) put(nb,rest|(o1>0?br:0),src,X,0,o1*sm); else if(!l) put(nb,rest|(o2>0?bl:0),src,X,0,o2*sm);
        else if(o1==o2) put(nb,rest,src,X,2*o1*sgn(B),o1*sm); }
      swap(cur,nxt); peak=max(peak,cur.key.size()); } }
  vector<u64> F(N+1,0); for(size_t x=0;x<cur.key.size();x++) for(int n=0;n<=N;n++) F[n]=(F[n]+cur.co[x*2*(N+1)+2*n+(cur.key[x]&1)])%P;   // ring 1 filled: e part; empty: only the bare tip
  for(int n=0;n<=N;n++) printf("%d %llu\n",n,(unsigned long long)F[n]); fprintf(stderr,"peak %zu states\n",peak); }
