#include <cstdlib>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std; typedef unsigned long long u64;
static int ds(u64 n){int s=0;while(n){s+=n%10;n/=10;}return s;}
vector<unsigned> P; u64 LIM; int W; u64 cnt=0; vector<u64> hits; unsigned f[16];
void rec(int i0,int k,u64 v){
 if(k==W){ cnt++; int s=ds(v); for(int i=0;i<W;i++) if(ds(v/f[i])!=s) return; hits.push_back(v); return; }
 for(int i=i0;i<(int)P.size();i++){ // minimal completion
   u64 t=v; bool ok=true; for(int j=0;j<W-k;j++){ if(i+j>=(int)P.size()){ok=false;break;} if(t>LIM/P[i+j]){ok=false;break;} t*=P[i+j]; }
   if(!ok) break; f[k]=P[i];
   for(u64 w=v*P[i]; w<=LIM; ){ rec(i+1,k+1,w); if(w>LIM/P[i])break; w*=P[i]; }
 } }
// Compile: g++ -O2 -std=c++20 A306761.cpp ; without arguments: all numbers up to 1069808930190 with exactly ten prime factors, primes below 200000 (that covers every case).
int main(int c,char**v){ int w=c>3?atoi(v[1]):10; LIM=c>3?strtoull(v[2],0,10):1069808930190ull; W=w; int B=c>3?atoi(v[3]):200000; vector<char>s(B+1,0); for(int i=2;i<=B;i++){ if(!s[i]){P.push_back(i); for(long long j=(long long)i*i;j<=B;j+=i)s[j]=1;} }
 rec(0,0,1); sort(hits.begin(),hits.end()); printf("omega=%d lim=%llu candidates=%llu hits=%zu\n",W,LIM,cnt,hits.size()); for(size_t i=0;i<hits.size()&&i<5;i++) printf("  %llu mod54=%llu\n",hits[i],hits[i]%54); }
