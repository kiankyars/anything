// engine.cpp -- in how many ways can n different rows be rung on five bells?  (OEIS A324945, and A324944 for those that come home)
//
// The map: 120 rows; from each row 7 changes lead to other rows.  A ringing is a walk that never visits a row twice.
// Cut the walk in the middle.  Every count then has the form
//        cnt(A,B) = sum of w(S) w(T) over all S in A, T in B that share no row,
// where A and B are lists of sets of rows (the rows of half a walk) with multiplicities w.  The pairs are not looked at one by one.
// Give the rows labels, the rarest row the highest label, and sort the meeting pairs by the lowest... last label b they have in common:
//        cnt(A,B) = W(A) W(B) - sum over labels b of cnt(A_b, B_b)
// where A_b holds the sets that contain b, remembered only on the labels below b.  Sets that have become equal are merged.  Short
// lists are finished off 512 pairs at a time with bit vectors.  All sums are modulo 2^64; every final count is far below that.
//
// usage: engine path  a,b,..  j0 j1      ways to ring rows with a+b changes, any two halves from the list; jobs j0..j1-1 of 0..62,
//                                        add up the PART lines (job 0 also prints PART -1, the term W(A)W(B))
//        engine loops a,b,..  i0 i1      ways that come home after a+b changes; one line for each of the 44 kinds of half-way row x:
//                                        "X x size ... a+b=count", to be summed with the weights "size"
//        engine edge  a,b,..  0 63 x     walks cut at a middle CHANGE (rounds -> row number x): a+1+b changes; a second formula for "path"
//                                        (x = 1, 2, 7 count twice, x = 25 once; a+b and b+a must be averaged)
// environment: ORDER=seed takes the rows in another order (a check), ARENA=MB, GENCAP=millions of sets
// memory: about 1-2 GB for halves of 12 changes.  Needs AVX-512 (VBMI, GFNI, VPOPCNTDQ).   g++ -O3 -march=native -o engine engine.cpp
#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;
typedef unsigned __int128 u128; typedef uint64_t u64; typedef uint32_t u32; typedef __m512i V;

// ------------------------------------------------------------------ rows and changes
static vector<array<int,5>> P; static map<array<int,5>,int> idx; static int nb0[120][7];
static int mul(int a,int b){ array<int,5> c; for(int i=0;i<5;i++) c[i]=P[a][P[b][i]]; return idx[c]; }
static int inv(int a){ array<int,5> c; for(int i=0;i<5;i++) c[P[a][i]]=i; return idx[c]; }
static void build(){
  array<int,5> a={0,1,2,3,4}; do{ idx[a]=P.size(); P.push_back(a); }while(next_permutation(a.begin(),a.end()));
  const int sw[7][2]={{0,-1},{1,-1},{2,-1},{3,-1},{0,2},{0,3},{1,3}};
  for(int v=0;v<120;v++) for(int k=0;k<7;k++){ auto q=P[v]; for(int z:sw[k]) if(z>=0) swap(q[z],q[z+1]); nb0[v][k]=idx[q]; }
}
static int mirror(int v){ static int w0=idx[{4,3,2,1,0}]; return mul(mul(w0,v),w0); }

// ------------------------------------------------------------------ lists of sets: labels 0..63 in lo, 64.. in hi (hi may be missing)
static char*AR; static size_t ARn,ARp=0;                               // one big stack of memory
template<class T> static T*al(size_t n){ size_t b=(n*sizeof(T)+127)&~(size_t)63; if(ARp+b>ARn){ fprintf(stderr,"out of arena, set ARENA (MB)\n"); exit(3); } T*r=(T*)(AR+ARp); ARp+=b; return r; }
struct List{ u64*lo,*hi; u32*w; size_t n; };
static u64 sumw(const List&L){ u64 s=0; for(size_t i=0;i<L.n;i++) s+=L.w[i]; return s; }
static u64 lowmask(int b){ return b>=64?~0ull:((1ull<<b)-1); }
static const int MAXF=6; static int nf; static bool need[MAXF][MAXF];  // nf lists at once (different half lengths); which pairs are wanted
typedef array<array<u64,MAXF>,MAXF> Res;

static u32*HT; static const size_t HTn=1u<<22;                         // merge equal sets with a hash table
static void merge_small(List&L){
  size_t n=L.n,o=0; if(n<2) return; int lg=min(22,64-__builtin_clzll(2*n-1)); size_t sz=(size_t)1<<lg,lim=sz-sz/4; int sh=64-lg; memset(HT,0,sz*4);
  for(size_t i=0;i<n;i++){ u64 x=L.lo[i],y=L.hi?L.hi[i]:0; u32 w=L.w[i]; size_t h=((x^(y*0xC2B2AE3D27D4EB4Full)^(y>>29))*0x9E3779B97F4A7C15ull)>>sh;
    for(;;h=(h+1)&(sz-1)){ u32 t=HT[h]; if(!t){ HT[h]=o+1; L.lo[o]=x; if(L.hi) L.hi[o]=y; L.w[o]=w; if(++o>lim){ fprintf(stderr,"hash table full\n"); exit(4); } break; }
      if(L.lo[t-1]==x&&(!L.hi||L.hi[t-1]==y)){ L.w[t-1]+=w; break; } } }
  L.n=o;
}
static void merge(List&L){                                              // long lists are first dealt into heaps that fit the table
  if(L.n<=(1u<<20)){ merge_small(L); return; }
  int p=0; while((L.n>>p)>(1u<<17)&&p<12) p++; size_t np=(size_t)1<<p,sv=ARp; vector<size_t> c(np+1,0);
  auto H=[&](size_t i)->u64{ u64 x=L.lo[i]; if(L.hi){ u64 y=L.hi[i]; x^=(y*0xC2B2AE3D27D4EB4Full)^(y>>29); } return (x*0xD6E8FEB86659FD93ull)>>(64-p); };
  for(size_t i=0;i<L.n;i++) c[H(i)+1]++; for(size_t i=0;i<np;i++) c[i+1]+=c[i];
  List T{al<u64>(L.n),L.hi?al<u64>(L.n):nullptr,al<u32>(L.n),L.n}; vector<size_t> q(c.begin(),c.end()-1);
  for(size_t i=0;i<L.n;i++){ size_t o=q[H(i)]++; T.lo[o]=L.lo[i]; if(L.hi) T.hi[o]=L.hi[i]; T.w[o]=L.w[i]; }
  size_t o=0; for(size_t s=0;s<np;s++){ List S{T.lo+c[s],T.hi?T.hi+c[s]:nullptr,T.w+c[s],c[s+1]-c[s]}; merge_small(S); memcpy(L.lo+o,S.lo,S.n*8); if(L.hi) memcpy(L.hi+o,S.hi,S.n*8); memcpy(L.w+o,S.w,S.n*4); o+=S.n; }
  L.n=o; ARp=sv;
}
static List having(const List&L,int b){                                 // A_b: the sets that contain b, remembered on the labels below b
  const u64*tp=b>=64?L.hi:L.lo; V t=_mm512_set1_epi64(1ull<<(b&63)); size_t cap=16,o=0; for(size_t i=0;i<L.n;i++) cap+=tp[i]>>(b&63)&1;
  List R{al<u64>(cap),b>64?al<u64>(cap):nullptr,al<u32>(cap),0}; V ml=_mm512_set1_epi64(lowmask(b)),mh=_mm512_set1_epi64(b>64?lowmask(b-64):0);
  for(size_t i=0;i<L.n;i+=8){ __mmask8 f=L.n-i>=8?0xff:(1u<<(L.n-i))-1,k=_mm512_mask_test_epi64_mask(f,_mm512_maskz_loadu_epi64(f,tp+i),t);
    _mm512_storeu_si512(R.lo+o,_mm512_maskz_compress_epi64(k,_mm512_and_si512(_mm512_maskz_loadu_epi64(f,L.lo+i),ml)));
    if(R.hi) _mm512_storeu_si512(R.hi+o,_mm512_maskz_compress_epi64(k,_mm512_and_si512(_mm512_maskz_loadu_epi64(f,L.hi+i),mh)));
    _mm256_storeu_si256((__m256i*)(R.w+o),_mm256_maskz_compress_epi32(k,_mm256_maskz_loadu_epi32(f,L.w+i))); o+=__builtin_popcount(k); }
  R.n=o; return R;
}
static void strip(List&L,int b){                                        // forget the labels >= b
  if(b<=64){ L.hi=nullptr; u64 m=lowmask(b); for(size_t i=0;i<L.n;i++) L.lo[i]&=m; } else { u64 m=lowmask(b-64); for(size_t i=0;i<L.n;i++) L.hi[i]&=m; }
}

// ------------------------------------------------------------------ short lists: all pairs, directly
static u64 pairs(const List&A,const List&B,bool same){                  // very short: one by one
  u64 r=0; for(size_t i=0;i<A.n;i++){ u64 s=0; for(size_t j=same?i+1:0;j<B.n;j++) if(!(A.lo[i]&B.lo[j])&&(!A.hi||!(A.hi[i]&B.hi[j]))) s+=B.w[j]; r+=(same?2*s:s)*A.w[i]; if(same&&!A.lo[i]&&(!A.hi||!A.hi[i])) r+=(u64)A.w[i]*A.w[i]; }
  return r;
}
static void transpose64(const u64*x,u64*out,int stride){                // out[b*stride] = bit b of x[0..63]
  alignas(64) static u64 pp[16]; static V P1,P2; static bool init=false;
  if(!init){ alignas(64) unsigned char a[64],b[64]; for(int j=0;j<8;j++)for(int k=0;k<8;k++){ a[8*j+k]=8*(7-k)+j; b[8*j+k]=8*k+j; } P1=_mm512_load_si512(a); P2=_mm512_load_si512(b); init=true; (void)pp; }
  const V I=_mm512_set1_epi64(0x8040201008040201ull); alignas(64) u64 c[8][8],d[8],e[8];
  for(int r=0;r<8;r++) _mm512_store_si512(c[r],_mm512_gf2p8affine_epi64_epi8(I,_mm512_permutexvar_epi8(P1,_mm512_loadu_si512(x+8*r)),0));
  for(int j=0;j<8;j++){ for(int r=0;r<8;r++) d[r]=c[r][j]; _mm512_store_si512(e,_mm512_permutexvar_epi8(P2,_mm512_load_si512(d))); for(int s=0;s<8;s++) out[(8*j+s)*stride]=e[s]; }
}
struct Sliced{ V*row,*pl; int nb,*np,*po; };                            // block c: row[128c+b] = which of its 512 sets contain b; weight bit planes pl[po[c]..]
static void heavy_first(List&L){                                        // then most blocks need only one or two planes
  if(L.n<=512) return; u32 c[34]={0}; for(size_t i=0;i<L.n;i++) c[__builtin_clz(L.w[i])+1]++; for(int q=0;q<33;q++) c[q+1]+=c[q];
  size_t sv=ARp; List T{al<u64>(L.n),L.hi?al<u64>(L.n):nullptr,al<u32>(L.n),L.n}; for(size_t i=0;i<L.n;i++){ u32 o=c[__builtin_clz(L.w[i])]++; T.lo[o]=L.lo[i]; T.w[o]=L.w[i]; if(L.hi) T.hi[o]=L.hi[i]; }
  memcpy(L.lo,T.lo,L.n*8); memcpy(L.w,T.w,L.n*4); if(L.hi) memcpy(L.hi,T.hi,L.n*8); ARp=sv;
}
static Sliced slice_up(const List&L){
  Sliced S; S.nb=(L.n+511)/512; S.np=al<int>(S.nb); S.po=al<int>(S.nb); int o=0; u64 buf[64];
  for(int c=0;c<S.nb;c++){ u32 mw=0; for(size_t i=c*512ull;i<min<size_t>(L.n,(c+1)*512ull);i++) mw|=L.w[i]; S.np[c]=32-__builtin_clz(mw); S.po[c]=o; o+=S.np[c]; }
  S.row=al<V>(S.nb*128ull); S.pl=al<V>(o); memset(S.pl,0,sizeof(V)*o);
  for(int h=0;h<(L.hi?2:1);h++) for(int c=0;c<S.nb;c++) for(int g=0;g<8;g++){ size_t s=c*512ull+g*64; const u64*src=h?L.hi:L.lo,*p=src+s; if(s+64>L.n){ memset(buf,0,512); if(s<L.n) memcpy(buf,src+s,(L.n-s)*8); p=buf; } transpose64(p,(u64*)(S.row+c*128+64*h)+g,8); }
  for(size_t i=0;i<L.n;i++) for(u32 w=L.w[i];w;w&=w-1) ((u64*)(S.pl+S.po[i>>9]+__builtin_ctz(w)))[(i&511)>>6]|=1ull<<(i&63);
  return S;
}
static u64 against(const List&A,size_t s,size_t e,const Sliced&B,int c){ // sets s..e-1 of A against the 512 sets of block c of B
  const V*row=B.row+c*128,*pl=B.pl+B.po[c]; int np=B.np[c]; V acc=_mm512_setzero_si512();
  for(size_t i=s;i<e;i++){ V U=_mm512_setzero_si512(); for(u64 x=A.lo[i];x;x&=x-1) U=_mm512_or_si512(U,row[__builtin_ctzll(x)]); if(A.hi) for(u64 x=A.hi[i];x;x&=x-1) U=_mm512_or_si512(U,row[64+__builtin_ctzll(x)]);
    V t=_mm512_popcnt_epi64(_mm512_andnot_si512(U,pl[np-1])); for(int p=np-2;p>=0;p--) t=_mm512_add_epi64(_mm512_add_epi64(t,t),_mm512_popcnt_epi64(_mm512_andnot_si512(U,pl[p])));
    acc=_mm512_add_epi64(acc,_mm512_mullo_epi64(t,_mm512_set1_epi64(A.w[i]))); }
  return _mm512_reduce_add_epi64(acc);
}
static void finish(List*L,u64 sign,Res&R){
  Sliced S[MAXF]; bool have[MAXF]={}; for(int i=0;i<nf;i++) heavy_first(L[i]);
  for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]&&L[i].n&&L[j].n){
    if(L[i].n*L[j].n<=(i==j?1600u:800u)){ R[i][j]+=sign*pairs(L[i],L[j],i==j); continue; }
    int q=L[j].n>=L[i].n?j:i,a=i+j-q; if(!have[q]){ S[q]=slice_up(L[q]); have[q]=true; } u64 r=0;
    for(int c=0;c<S[q].nb;c++) if(i==j){ size_t m=min<size_t>(L[i].n,(c+1)*512ull); r+=against(L[i],c*512ull,m,S[q],c)+2*against(L[i],m,L[i].n,S[q],c); } else r+=against(L[a],0,L[a].n,S[q],c);
    R[i][j]+=sign*r; }
}

// ------------------------------------------------------------------ peeling off the labels, from the highest down
static const size_t SHORT=2500,LONG=1500000;
static void count(List*L,int k,u64 sign,Res&R);
static bool relevant(const List*L){ for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]&&L[i].n&&L[j].n) return true; return false; }
struct Heaps{ u64*lo,*hi; u32*w; u32 off[121],cnt[120]; };             // heap b: sets whose highest remaining label is b, stored without it
static void deal(Heaps&B,const List&S){
  for(size_t i=0;i<S.n;i++){ u64 h=S.hi?S.hi[i]:0,x=S.lo[i]; int b; if(h){ b=127-__builtin_clzll(h); h^=1ull<<(b-64); } else if(x){ b=63-__builtin_clzll(x); x^=1ull<<b; } else continue;
    u32 o=B.off[b]+B.cnt[b]++; B.lo[o]=x; if(B.hi) B.hi[o]=h; B.w[o]=S.w[i]; }
}
static void peel_medium(const List*L,int k,u64 sign,Res&R){             // sum over b of -cnt(A_b,B_b); each set moves on to the heap of its next label
  Heaps*B=al<Heaps>(nf);
  for(int i=0;i<nf;i++){ u32 c[128]={0}; for(size_t j=0;j<L[i].n;j++){ for(u64 x=L[i].lo[j];x;x&=x-1) c[__builtin_ctzll(x)]++; if(L[i].hi) for(u64 x=L[i].hi[j];x;x&=x-1) c[64+__builtin_ctzll(x)]++; }
    u32 o=0; for(int b=0;b<k;b++){ B[i].off[b]=o; B[i].cnt[b]=0; o+=c[b]; } B[i].lo=al<u64>(o+1); B[i].w=al<u32>(o+1); B[i].hi=L[i].hi?al<u64>(o+1):nullptr; deal(B[i],L[i]); }
  for(int b=k-1;b>=0;b--){ List S[MAXF]; for(int i=0;i<nf;i++){ u32 o=B[i].off[b]; S[i]=List{B[i].lo+o,b>64&&B[i].hi?B[i].hi+o:nullptr,B[i].w+o,B[i].cnt[b]}; if(S[i].n>16) merge_small(S[i]); }
    size_t sv=ARp; count(S,b,-sign,R); ARp=sv; for(int i=0;i<nf;i++) deal(B[i],S[i]); }
}
static void peel_long(List*L,int k,u64 sign,Res&R){                     // the same, scanning the list for each label; destroys L
  int since=0; for(int b=k-1;b>=0;b--){ size_t tot=0; for(int i=0;i<nf;i++) tot+=L[i].n;
    if(since>=6||(tot<=LONG&&since)){ tot=0; for(int i=0;i<nf;i++){ strip(L[i],b+1); merge(L[i]); tot+=L[i].n; } since=0; }
    size_t sv=ARp; if(tot<=LONG&&!since){ peel_medium(L,b+1,sign,R); ARp=sv; return; }
    List S[MAXF]; for(int i=0;i<nf;i++){ S[i]=having(L[i],b); merge(S[i]); } count(S,b,-sign,R); ARp=sv; since++; }
}
static void product(const List*L,u64 sign,Res&R){ u64 W[MAXF]; for(int i=0;i<nf;i++) W[i]=sumw(L[i]); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) R[i][j]+=sign*W[i]*W[j]; }
static void count(List*L,int k,u64 sign,Res&R){                         // R += sign * cnt, for lists on the labels below k
  if(!relevant(L)) return; size_t tot=0,sv=ARp; for(int i=0;i<nf;i++) tot+=L[i].n;
  if(tot<=SHORT) finish(L,sign,R); else { product(L,sign,R); if(tot<=LONG) peel_medium(L,k,sign,R); else peel_long(L,k,sign,R); } ARp=sv;
}

// ------------------------------------------------------------------ labels, and a symmetry tau of the map that swaps labels in pairs
struct Job{ int b,sz; };                                                // labels {b,b+1} are swapped by tau (sz 2), or b is fixed (sz 1)
static int K,nbr[120][7],dist_[120][120]; static u128 NB[120]; static vector<int> lab; static vector<Job> jobs; // jobs from the highest label down
static void relabel(const vector<double>&pop,const vector<int>&tau,const vector<int>&special){
  int top=119,c=0; lab.assign(120,-1); vector<char> seen(120,0); for(int s:special){ lab[s]=top--; seen[s]=1; } K=top+1; jobs.clear();
  vector<double> q(120,1); if(getenv("ORDER")){ mt19937 g(atoi(getenv("ORDER"))); for(auto&z:q) z=0.8+0.4*(g()%1000)/1000; }  // another order of the rows: all steps change, the sum must not
  vector<pair<double,int>> orb; for(int v=0;v<120;v++) if(!seen[v]){ seen[v]=seen[tau[v]]=1; orb.push_back({-(pop[v]+pop[tau[v]])*q[v],v}); } sort(orb.begin(),orb.end());
  for(auto&o:orb){ int v=o.second; lab[v]=c; if(tau[v]!=v) lab[tau[v]]=c+1; int z=tau[v]==v?1:2; jobs.push_back({c,z}); c+=z; } assert(c==K); reverse(jobs.begin(),jobs.end());
  for(int v=0;v<120;v++){ NB[lab[v]]=0; for(int k=0;k<7;k++){ nbr[lab[v]][k]=lab[nb0[v][k]]; NB[lab[v]]|=(u128)1<<lab[nb0[v][k]]; } }
  for(int s=0;s<120;s++){ fill(dist_[s],dist_[s]+120,99); deque<int> q={s}; dist_[s][s]=0; while(q.size()){ int v=q.front(); q.pop_front(); for(int t:nbr[v]) if(dist_[s][t]==99){ dist_[s][t]=dist_[s][v]+1; q.push_back(t); } } }
}

// ------------------------------------------------------------------ listing the half walks
struct St{ u128 m; int e; u32 w; };                                     // rows visited, last row, number of ways
static vector<St> states(int start,u128 forbid,int L,const int (*nb)[7]){ // all walks of L changes, those with equal rows and end merged
  vector<St> cur={{(u128)1<<start,start,1}};
  for(int k=1;k<=L;k++){ vector<St> nx; for(auto&s:cur) for(int j=0;j<7;j++){ int t=nb[s.e][j]; if(!((s.m|forbid)>>t&1)) nx.push_back({s.m|((u128)1<<t),t,s.w}); }
    sort(nx.begin(),nx.end(),[](const St&a,const St&b){ return a.m!=b.m?a.m<b.m:a.e<b.e; });
    size_t o=0; for(auto&s:nx) if(o&&nx[o-1].m==s.m&&nx[o-1].e==s.e) nx[o-1].w+=s.w; else nx[o++]=s; nx.resize(o); nx.shrink_to_fit(); cur.swap(nx); }
  return cur;
}
struct Family{ int end,len,base; u128 forbid; const vector<St>*st; };   // walks of len changes grown from the states of base changes; end=-1: any end
struct Gen{ List L; size_t cap; u128 proj,req,forbid; int rv[2],nr,end;
  void out(u128 m,u32 c){ m&=proj; L.lo[L.n]=(u64)m; if(L.hi) L.hi[L.n]=(u64)(m>>64); L.w[L.n]=c; if(++L.n==cap){ merge(L); if(L.n>cap*3/4){ fprintf(stderr,"list too long, set GENCAP (millions)\n"); exit(5); } } }
  void go(u128 m,int e,int rem,u32 c){                                  // req: rows that must be visited (at most two)
    for(int i=0;i<nr;i++) if(!(m>>rv[i]&1)&&dist_[e][rv[i]]>rem) return;
    if(end>=0){ if(dist_[e][end]>rem) return; if(rem==1){ if((m&req)==req) out(m,c); return; } }   // the last change leads to 'end', which is not recorded
    else if(rem==0){ if((m&req)==req) out(m,c); return; }
    else if(rem==1){ u128 fr=NB[e]&~(m|forbid),miss=req&~m; if(miss){ if(!(miss&(miss-1))&&(fr&miss)) out(m|miss,c); return; }
      u128 un=fr&~proj; int o=__builtin_popcountll((u64)un)+__builtin_popcountll((u64)(un>>64)); if(o) out(m,c*o); for(u128 in=fr&proj;in;in&=in-1) out(m|(in&-in),c); return; }
    for(int t:nbr[e]) if(!((m|forbid)>>t&1)) go(m|((u128)1<<t),t,rem-1,c); }
};
static size_t GENCAP=(size_t)40<<20;
static List list_halves(const Family&f,int k,u128 req){                 // sets restricted to labels below k, of walks that visit req
  Gen g; g.proj=(((u128)1)<<k)-1; g.req=req; g.nr=0; for(int v=0;v<120;v++) if(req>>v&1) g.rv[g.nr++]=v; g.end=f.end; g.forbid=f.forbid; g.cap=GENCAP; size_t sv=ARp;
  g.L=List{al<u64>(g.cap+16),k>64?al<u64>(g.cap+16):nullptr,al<u32>(g.cap+16),0}; for(const St&s:*f.st) g.go(s.m,s.e,f.len-f.base,s.w); List L=g.L; merge(L); ARp=sv;
  List R; R.n=L.n; R.lo=al<u64>(L.n+16); memmove(R.lo,L.lo,L.n*8); R.hi=nullptr; if(L.hi){ R.hi=al<u64>(L.n+16); memmove(R.hi,L.hi,L.n*8); } R.w=al<u32>(L.n+16); memmove(R.w,L.w,L.n*4); return R;
}
static void show(const char*tag,const vector<Family>&F,const Res&R){ printf("%s",tag); for(int i=0;i<nf;i++)for(int j=i;j<nf;j++) if(need[i][j]) printf(" %d+%d=%llu",F[i].len,F[j].len,(unsigned long long)R[i][j]); printf("\n"); fflush(stdout); }

// ------------------------------------------------------------------ loops: both halves run from rounds to the same row x
static void loops(int x,int size,const vector<int>&lens){
  static map<int,vector<St>> shorts; auto sh=[&](int L)->vector<St>&{ if(!shorts.count(L)) shorts[L]=states(0,0,L,nb0); return shorts[L]; };
  vector<int> tau(120); iota(tau.begin(),tau.end(),0); int xi=inv(x),sx=mirror(x);  // a symmetry that keeps the pair {rounds, x}
  for(int v=0;v<120;v++) if(xi==x) tau[v]=mul(x,v); else if(sx==x) tau[v]=mirror(v); else if(sx==xi) tau[v]=mirror(mul(xi,v));
  vector<double> pop(120,0); u128 bx=(u128)1<<x; for(auto&t:sh(min(8,*max_element(lens.begin(),lens.end())-1))) if(!(t.m&bx)&&count_if(nb0[t.e],nb0[t.e]+7,[&](int y){return y==x;})) for(int v=0;v<120;v++) if(t.m>>v&1) pop[v]+=t.w;
  relabel(pop,tau,{0,x}); nf=lens.size(); for(int i=0;i<nf;i++)for(int j=0;j<nf;j++) need[i][j]=true;
  size_t sv=ARp; List L[MAXF]; vector<Family> F;
  for(int i=0;i<nf;i++){ Family f; f.len=lens[i]; f.end=118; f.forbid=(u128)1<<118; f.base=max(0,min(9,f.len-4)); vector<St> st;
    for(auto&t:sh(f.base)) if(!(t.m&bx)&&dist_[lab[t.e]][118]<=f.len-f.base){ u128 m=0; for(int v=0;v<120;v++) if(t.m>>v&1) m|=(u128)1<<lab[v]; st.push_back({m,lab[t.e],t.w}); }
    f.st=&st; L[i]=list_halves(f,K,0); F.push_back(f); }
  Res R; for(auto&r:R) r.fill(0); if(relevant(L)){ product(L,1,R); int since=0; size_t s0=ARp;
    for(auto&J:jobs){ int b=J.b; List S[MAXF],D[MAXF];                  // tau: the label b+1 gives as much as the label b, "both" was counted twice
      if(J.sz==1) for(int i=0;i<nf;i++){ S[i]=having(L[i],b); merge(S[i]); } else { for(int i=0;i<nf;i++) S[i]=having(L[i],b+1); for(int i=0;i<nf;i++){ D[i]=having(S[i],b); merge(D[i]); strip(S[i],b); merge(S[i]); } }
      count(S,b,J.sz==1?-1ull:-2ull,R); if(J.sz==2) count(D,b,1,R); ARp=s0; if(++since>=4){ for(int i=0;i<nf;i++){ strip(L[i],b); merge(L[i]); } since=0; } } }
  ARp=sv; char t[64]; sprintf(t,"X %d %d TOTAL 0 0",x,size); show(t,F,R);
}
int main(int argc,char**argv){
  if(argc<5){ fprintf(stderr,"usage: see the top of engine.cpp\n"); return 1; } build(); string mode=argv[1]; vector<int> lens; { stringstream ss(argv[2]); string t; while(getline(ss,t,',')) lens.push_back(atoi(t.c_str())); }
  int j0=atoi(argv[3]),j1=atoi(argv[4]),x=argc>5?atoi(argv[5]):-1; if(getenv("GENCAP")) GENCAP=(size_t)atoi(getenv("GENCAP"))<<20;
  ARn=(size_t)(getenv("ARENA")?atoi(getenv("ARENA")):2000)<<20; AR=(char*)aligned_alloc(1<<21,ARn); HT=(u32*)aligned_alloc(64,HTn*4);
  if(mode=="loops"){ vector<char> seen(120,0); int c=0; for(int y=1;y<120;y++) if(!seen[y]){ set<int> o={y,inv(y),mirror(y),mirror(inv(y))}; for(int z:o) seen[z]=1; if(c>=j0&&c<j1) loops(y,o.size(),lens); c++; } return 0; }
  // path and edge: one job per orbit of labels; the lists A_b are made afresh for each job, so the full list never has to be stored
  bool edge=mode=="edge"; vector<int> tau(120); for(int v=0;v<120;v++) tau[v]=edge?mul(x,v):mirror(v);  // the mirror image, or the swap of the two ends of the middle change
  vector<double> pop(120,0); for(auto&t:states(0,edge?(u128)1<<x:0,min(7,*max_element(lens.begin(),lens.end())),nb0)) for(int v=0;v<120;v++) if(t.m>>v&1){ pop[v]+=t.w; if(edge) pop[tau[v]]+=t.w; }
  relabel(pop,tau,edge?vector<int>{0,x}:vector<int>{0}); vector<Family> F; map<pair<int,int>,vector<St>> keep; int e=lab[0],g=edge?lab[x]:-1; nf=0;
  for(int L:lens) for(int side=0;side<=edge;side++){ Family f; f.len=L; f.end=-1; f.base=max(0,L-3); f.forbid=edge?(u128)1<<(side?e:g):0; auto k=make_pair(side,f.base); if(!keep.count(k)) keep[k]=states(side?g:e,f.forbid,f.base,nbr); f.st=&keep[k]; F.push_back(f); nf++; }
  for(int i=0;i<nf;i++)for(int j=0;j<nf;j++) need[i][j]=!edge||(i&1)!=(j&1);
  Res R; for(auto&r:R) r.fill(0); size_t sv=ARp; List L[MAXF]; char tag[64];
  if(j0==0){ for(int i=0;i<nf;i++){ L[i]=list_halves(F[i],0,0); } product(L,1,R); ARp=sv; show("PART -1",F,R); }
  for(int j=j0;j<j1&&j<(int)jobs.size();j++){ Res Q; for(auto&r:Q) r.fill(0); int b=jobs[j].b,two=jobs[j].sz==2;
    for(int i=0;i<nf;i++) L[i]=list_halves(F[i],b,(u128)1<<(b+two)); count(L,b,two?-2ull:-1ull,Q); ARp=sv;
    if(two){ for(int i=0;i<nf;i++) L[i]=list_halves(F[i],b,(u128)3<<b); count(L,b,1,Q); ARp=sv; }
    for(int i=0;i<nf;i++)for(int k=i;k<nf;k++) R[i][k]+=Q[i][k]; sprintf(tag,"PART %d",j); show(tag,F,Q); }
  sprintf(tag,"TOTAL %d %d",j0,min(j1,(int)jobs.size())); show(tag,F,R);
}
