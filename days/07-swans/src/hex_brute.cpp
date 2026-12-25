// hex_brute NMAX : plain brute force. Builds EVERY connected set of up to NMAX hexagons once (Redelmeier's method) and counts its lakes by
// flooding the water from outside. Prints the number of placements by (tiles, lakes). Used to test hex_dp for 1 to 3 lakes.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
const int S=32,Z=S/2-1; int N; uint32_t land[S]; // rows of bits; (q,r) touches (q+-1,r) (q,r+-1) (q+1,r-1) (q-1,r+1)
bool seen[S][S]; unsigned long long cnt[20][8]; int Q[400],R[400];
static int lakes(int lo,int hi){ // number of separate pieces of water that the outside cannot reach
  uint32_t w[S],f[S]; for(int r=lo;r<=hi;r++){w[r]=~land[r];f[r]=0;} int k=-1; int r0=lo,c0=0;
  for(;;){ f[r0]|=1u<<c0; bool ch=true; while(ch){ ch=false;
      for(int r=lo;r<=hi;r++){ uint32_t x=f[r],u=r>lo?f[r-1]:0,d=r<hi?f[r+1]:0; x|=((x<<1)|(x>>1)|u|(u>>1)|d|(d<<1))&w[r]; if(x!=f[r]){f[r]=x;ch=true;} }
      for(int r=hi;r>=lo;r--){ uint32_t x=f[r],u=r>lo?f[r-1]:0,d=r<hi?f[r+1]:0; x|=((x<<1)|(x>>1)|u|(u>>1)|d|(d<<1))&w[r]; if(x!=f[r]){f[r]=x;ch=true;} } }
    k++; bool any=false; for(int r=lo;r<=hi&&!any;r++)if(w[r]&~f[r]){ r0=r; c0=__builtin_ctz(w[r]&~f[r]); any=true; } if(!any)return k; } }
static const int DQ[6]={1,-1,0,0,1,-1},DR[6]={0,0,1,-1,-1,1};
static void grow(int from,int to,int n,int top,int bot){ // untried squares are Q/R[from..to)
  for(int i=from;i<to;i++){ int q=Q[i],r=R[i],t=to; land[r]|=1u<<q; int lo=r<top?r:top,hi=r>bot?r:bot; cnt[n+1][lakes(lo-1,hi+1)]++;
    if(n+1<N){ for(int d=0;d<6;d++){ int a=q+DQ[d],b=r+DR[d]; if((b>Z||(b==Z&&a>Z))&&!seen[b][a]){ seen[b][a]=true; Q[t]=a;R[t]=b;t++; } } // only squares after the start, so each set is built once
      grow(i+1,t,n+1,lo,hi); for(int j=to;j<t;j++)seen[R[j]][Q[j]]=false; }
    land[r]&=~(1u<<q); } }
int main(int argc,char**argv){ N=atoi(argv[1]); Q[0]=R[0]=Z; seen[Z][Z]=true; grow(0,1,0,Z,Z);
  for(int n=1;n<=N;n++){ unsigned long long t=0; printf("tiles %2d :",n); for(int k=0;k<8;k++){t+=cnt[n][k]; if(cnt[n][k])printf(" %d lakes %llu;",k,cnt[n][k]);} printf(" total %llu\n",t); } }
