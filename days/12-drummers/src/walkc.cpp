// walk.cpp - random walk among nearly complete rhythmic tilings.
// State: a set of k-beat voices with distinct tempos, no two sharing a beat.  "Level" j = number of voices still missing,
// so there are k*j free beats (holes).  Moves:
//   slide : a voice (a,d) whose next beat a+k*d (or a-d) is a hole moves one step; the hole jumps by k*d
//   add   : when k holes happen to form a progression with an unused tempo, a new voice is put there (level-1)
//   remove: after too long at one level a voice is taken out (level+1)
// Residue-aware: U voices with k|d in every class mod k are placed at the start and never removed (they may slide).
// CIRCLE version: beats 0..N-1 on a circle, a voice (a,d) covers a+jd mod N, tempos 1..L (4d<N).
// Usage: walkc k n U seed seconds tournament M1 M2 M3 M4 ...
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned __int128 mask;
static inline int ctz(mask m){ u64 lo=(u64)m; return lo? __builtin_ctzll(lo) : 64+__builtin_ctzll((u64)(m>>64)); }
static inline int popc(mask m){ return __builtin_popcountll((u64)m)+__builtin_popcountll((u64)(m>>64)); }
struct RNG{ u64 s[4]; static u64 rotl(u64 x,int k){return (x<<k)|(x>>(64-k));}
  void seed(u64 x){ for(int i=0;i<4;i++){ x+=0x9e3779b97f4a7c15ULL; u64 z=x; z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL; z=(z^(z>>27))*0x94d049bb133111ebULL; s[i]=z^(z>>31);} }
  u64 next(){ u64 r=rotl(s[1]*5,7)*9,t=s[1]<<17; s[2]^=s[0]; s[3]^=s[1]; s[1]^=s[2]; s[0]^=s[3]; s[2]^=t; s[3]=rotl(s[3],45); return r; }
  inline uint32_t below(uint32_t m){ return (uint32_t)(((next()>>32)*(u64)m)>>32); } } rng;
int K,n,N,L;
const int OFF=1100, SZ=3400;
uint8_t cov_[SZ]; mask up_[SZ],dn_[SZ];
uint8_t*cov=cov_+OFF; mask*up=up_+OFF,*dn=dn_+OFF;
bool inuse[130]; int st[130],holes[1000],hp_[SZ],*hp=hp_+OFF,nh,unused_[130],upos[130],nu,used_[130],uspos[130],nused;
inline mask bit(int d){ return ((mask)1)<<d; }
inline int md(int x){ x%=N; return x<0? x+N : x; }
inline void links(int d,int a){ up[md(a+K*d)]^=bit(d); dn[md(a-d)]^=bit(d); }
void place(int d,int a){ a=md(a); for(int j=0;j<K;j++){ int x=md(a+j*d); cov[x]=1; int p=hp[x],y=holes[--nh]; holes[p]=y; hp[y]=p; } st[d]=a; inuse[d]=1; links(d,a);
  int p=upos[d],e=unused_[--nu]; unused_[p]=e; upos[e]=p; uspos[d]=nused; used_[nused++]=d; }
void take(int d){ int a=st[d]; for(int j=0;j<K;j++){ int x=md(a+j*d); cov[x]=0; hp[x]=nh; holes[nh++]=x; } links(d,a); st[d]=0; inuse[d]=0;
  int p=uspos[d],e=used_[--nused]; used_[p]=e; uspos[e]=p; upos[d]=nu; unused_[nu++]=d; }
// returns new hole
inline int slide(int h,int d){ int a=st[d]; links(d,a); int h2;
  if(h==md(a+K*d)){ h2=a; a=md(a+d); } else { h2=md(a+(K-1)*d); a=md(a-d); }
  st[d]=a; links(d,a); cov[h]=1; cov[h2]=0; int p=hp[h]; holes[p]=h2; hp[h2]=p; return h2; }
// look for a new voice through hole h; returns true and places it
inline bool tryadd(int h,int bd,int ba){ // (bd,ba) = forbidden tile
  for(int i=0;i<nu;i++){ int d=unused_[i]; bool u=!cov[md(h+d)], v=!cov[md(h-d)]; if(!(u|v)) continue;
    int c=0,b=0; while(c<K-1 && !cov[md(h+(c+1)*d)]) c++; while(b<K-1 && !cov[md(h-(b+1)*d)]) b++;
    int opts=b+c+1-(K-1); if(opts<=0) continue;
    int lo=h-b*d; int r=opts>1? rng.below(opts):0; int a=lo+r*d;
    if(d==bd && a==ba){ if(opts==1) continue; r=(r+1)%opts; a=lo+r*d; }
    place(d,a); return true; }
  return false; }
bool verify(){ vector<int> c(N,0); set<int> D; for(int d=1;d<=L;d++) if(inuse[d]){ D.insert(d); for(int j=0;j<K;j++){ c[(st[d]+j*d)%N]++; } } for(int x=0;x<N;x++) if(c[x]!=1) return false; return (int)D.size()==n; }
int U; int main(int argc,char**argv){ K=atoi(argv[1]); n=atoi(argv[2]); U=atoi(argv[3]); argv++; argc--; u64 seed=atoll(argv[3]); double secs=atof(argv[4]); int T=atoi(argv[5]);
  vector<u64> M(200,atoll(argv[argc-1])); for(int i=6;i<argc;i++) M[i-5]=(u64)atof(argv[i]);
  N=K*n; L=(N-1)/(K-1); rng.seed(seed); memset(cov_,1,sizeof cov_); nh=0; for(int x=0;x<N;x++){ cov[x]=0; hp[x]=nh; holes[nh++]=x; }
  nu=0; nused=0; for(int d=1;d<=L;d++){ upos[d]=nu; unused_[nu++]=d; st[d]=0; }
  // fixed multiples of k: choose K*U of them at random, place U in each class
  { vector<int> mk; for(int d=K;d<=L;d+=K) mk.push_back(d); for(int i=(int)mk.size()-1;i>0;i--) swap(mk[i],mk[rng.below(i+1)]); if((int)mk.size()<K*U){ puts("not enough multiples"); return 1; }
    sort(mk.begin(),mk.begin()+K*U,greater<int>()); int idx=0; fprintf(stderr,"fixed:");
    for(int r=0;r<K;r++) for(int t=0;t<U;t++){ int d=mk[idx++]; bool okp=false; for(int tr=0;tr<100000&&!okp;tr++){ int a=rng.below(N); if(a%K!=r) continue; bool ok=true; for(int j=0;j<K&&ok;j++) ok=!cov[md(a+j*d)]; if(ok){ place(d,a); okp=true; fprintf(stderr," %d@%d",d,a);} } if(!okp){ puts("could not place fixed"); return 1; } }
    fprintf(stderr,"\n");
    // remove the remaining multiples of k from the unused list for good
    for(int d=K;d<=L;d+=K) if(!inuse[d]){ int p=upos[d],e=unused_[--nu]; unused_[p]=e; upos[e]=p; upos[d]=-1; } 
    // fixed voices must not be removed: keep them out of the used_ list (they still slide through up/dn masks)
    for(int d=K;d<=L;d+=K) if(inuse[d]){ int p=uspos[d],e=used_[--nused]; used_[p]=e; uspos[e]=p; uspos[d]=-1; }
  }
  // greedy start: large tempos first
  for(int d=L;d>=1&&nused<n-K*U;d--){ if(d%K==0) continue; for(int t=0;t<60;t++){ int a=rng.below(N); bool ok=true; for(int j=0;j<K&&ok;j++) ok=!cov[md(a+j*d)]; if(ok){ place(d,a); break; } } }
  vector<u64> steps(200,0),adds(200,0),arr(200,0),xch(200,0); int best=99; u64 since=0; auto t0=chrono::steady_clock::now(); int sols=0; u64 it=0; int bd=0,ba=0; int lev=n-K*U-nused; const int LMAX=max(8,n/2); double lastp=0;
  while(true){ it++; if((it&0xfffff)==0){ double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); if(el>secs) break; if(el-lastp>60){ lastp=el; fprintf(stderr,"[%.0fs] it=%.3g ",el,(double)it); for(int j=0;j<=6;j++) fprintf(stderr," L%d:steps %.3g arr %.3g",j,(double)steps[j],(double)arr[j]); fprintf(stderr,"\n"); } }
    lev=n-K*U-nused; steps[lev]++; 
    if(since++>=M[lev] && lev<LMAX){ // take a voice out, prefer small tempos (tournament)
      int d=used_[rng.below(nused)]; for(int t=1;t<T;t++){ int e=used_[rng.below(nused)]; if(e<d) d=e; } bd=d; ba=st[d]; take(d); since=0; lev++; arr[lev]++;
      // scan the new hole set for an exchange (the same voice may not simply go back)
      { static int tmp[1000]; int m=nh; memcpy(tmp,holes,m*sizeof(int)); int s0=rng.below(m); bool done=false; for(int i=0;i<m&&!done;i++) done=tryadd(tmp[(i+s0)%m],bd,ba);
        if(done){ adds[lev]++; lev--; arr[lev]++; xch[lev]++; } }
      continue; }
    int h=holes[rng.below(nh)]; mask m=up[h]|dn[h]; if(!m){ if(lev>=LMAX-1 && tryadd(h,0,0)){ adds[lev]++; lev--; arr[lev]++; since=0; } continue; } int c=popc(m); if(c>1){ int r=rng.below(c); while(r--) m&=m-1; } int d=ctz(m);
    int h2=slide(h,d);
    if(tryadd(h2,bd,ba)){ adds[lev]++; lev--; arr[lev]++; since=0; if(lev<best){ best=lev; double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); fprintf(stderr,"level %d at %.1fs it=%.3g\n",lev,el,(double)it); }
      if(lev==0){ sols++; bool ok=verify(); double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); printf("LOOPSOLUTION k=%d n=%d U=%d ok=%d t=%.1f it=%.4g :",K,n,U,ok,el,(double)it); for(int e=1;e<=L;e++) if(inuse[e]) printf(" %d:%d",e,st[e]); printf("\n"); fflush(stdout);
        for(int r=0;r<4;r++) take(used_[rng.below(nused)]); }
    } }
  double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); printf("done k=%d n=%d sols=%d it=%.4g rate=%.3g/s best=%d\n",K,n,sols,(double)it,it/el,best);
  for(int j=0;j<20;j++) if(steps[j]||arr[j]) printf(" level %d steps %.4g adds %.4g rate %.3g arrivals %.4g exchanges %.4g\n",j,(double)steps[j],(double)adds[j],steps[j]?adds[j]/(double)steps[j]:0.0,(double)arr[j],(double)xch[j]);
}
