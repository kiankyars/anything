// Fast tabu search for the covering radius of the Lights Out kernel code K (full problem, all multiplicities).
// State: B_j in {-m_j,-m_j+2,...,m_j} for each nonzero column type t_j (multiplicity m_j)
//        (B_j = 2*(#pressed cells of type j) - m_j);  W[u] = sum_j B_j*chi_j(u),  chi_j(u)=(-1)^{popcount(u&t_j)}.
// For the press pattern x:  dist(x,K) = z + (N - z + min_u W[u]) / 2.   We maximise M = min_u W[u].
// A move changes one B_j by +-2, so every W[u] changes by exactly +-2: a move is scored using only the
// "low set" of u with W[u] <= M+6 (levels M..M+6), which is small.
#include <bits/stdc++.h>
using namespace std;
int n,k,N,z,T; vector<long long> tv; vector<int> mult;
int main(int argc,char**argv){
  const char* fn=argv[1]; double tlim=atof(argv[2]); unsigned seed=atoi(argv[3]); int tenure=argc>4?atoi(argv[4]):10;
  const char* init=argc>5?argv[5]:nullptr;
  FILE*f=fopen(fn,"r"); if(fscanf(f,"%d %d %d %d %d",&n,&k,&N,&z,&T)!=5) return 1;
  tv.resize(T); mult.resize(T);
  for(int j=0;j<T;j++){ if(fscanf(f,"%lld %d",&tv[j],&mult[j])!=2) return 1; for(int i=0;i<mult[j];i++){int c; if(fscanf(f,"%d",&c)!=1) return 1;} } fclose(f);
  int U=1<<k;
  vector<int8_t> chi((size_t)T*U);
  for(int j=0;j<T;j++) for(int u=0;u<U;u++) chi[(size_t)j*U+u]= (__builtin_popcountll(u&tv[j])&1)? -1: 1;
  mt19937_64 rng(seed);
  vector<int> B(T); vector<int16_t> W(U,0);
  for(int j=0;j<T;j++){ int m=mult[j]; B[j]=(m&1)?((rng()&1)?1:-1):0; }
  if(init){ FILE*g=fopen(init,"r"); for(int j=0;j<T;j++) if(fscanf(g,"%d",&B[j])!=1) return 2; fclose(g); }
  for(int j=0;j<T;j++){ const int8_t*c=&chi[(size_t)j*U]; int b=B[j]; if(b) for(int u=0;u<U;u++) W[u]+=b*c[u]; }
  int best=INT_MIN; vector<int> bestB=B; vector<long long> tabu(T,-1);
  const double wt[6]={1e15,1e12,1e9,1e6,1e3,1}; // weights for new level M-2, M, M+2, M+4, M+6, M+8
  auto t0=chrono::steady_clock::now(); vector<int> low; low.reserve(U);
  long long it=0, lastimp=0;
  for(;;it++){
    int M=INT_MAX; for(int u=0;u<U;u++) M=min(M,(int)W[u]);
    if(M>best){ best=M; bestB=B; lastimp=it; double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
      printf("it %lld best minW %d  rho %d  (%.1fs)\n",it,best,z+(N-z+best)/2,el); fflush(stdout);}
    low.clear(); for(int u=0;u<U;u++) if(W[u]<=M+6) low.push_back(u);
    double bs=1e300; int bj=-1,bd=0; 
    for(int j=0;j<T;j++){
      const int8_t*c=&chi[(size_t)j*U];
      for(int d=-2;d<=2;d+=4){
        int nb=B[j]+d; if(nb>mult[j]||nb<-mult[j]) continue;
        double s=0; int nm=INT_MAX;
        for(int u:low){ int v=W[u]+d*c[u]; int lv=(v-M+2)>>1; s+=wt[lv]; if(v<nm)nm=v; }
        bool istabu=tabu[j]>it; if(istabu && nm<=best) continue;
        s+= (rng()%1000)*1e-4;
        if(s<bs){bs=s;bj=j;bd=d;}
      }
    }
    if(bj<0){ continue; }
    B[bj]+=bd; { const int8_t*c=&chi[(size_t)bj*U]; for(int u=0;u<U;u++) W[u]+=bd*c[u]; }
    tabu[bj]=it+tenure+(rng()%5);
    if(it-lastimp>20000){ // perturb: random kicks
      for(int r=0;r<8;r++){ int j=rng()%T; int d=(rng()&1)?2:-2; int nb=B[j]+d; if(nb>mult[j]||nb<-mult[j]) d=-d; nb=B[j]+d; if(nb>mult[j]||nb<-mult[j]) continue; B[j]=nb; const int8_t*c=&chi[(size_t)j*U]; for(int u=0;u<U;u++) W[u]+=d*c[u]; }
      lastimp=it;
    }
    if((it&255)==255){ double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count(); if(el>tlim) break; }
  }
  printf("FINAL best minW %d rho %d iters %lld\nB",best,z+(N-z+best)/2,it);
  for(int j=0;j<T;j++) printf(" %d",bestB[j]); printf("\n");
}
