// xcyc.cpp - count quintuplet LOOPS: tilings of the circle Z_{5n} by n drummers, drummer (d,a) hits a,a+d,...,a+4d (mod 5n),
// all steps different. Allowed steps: 1<=d<=5n/2 with five different hits (order of d >= 5); of the two steps of order exactly 5
// (d=n and d=2n, same rhythm) only d=n is allowed.  mode 0: all those steps;  mode 1: "within one round" 4d<5n only.
// Independent dancing-links program (beats primary, steps secondary). Prints the total number of loops T(n).
// mode 2: within one round AND u=0 (only steps not divisible by 5; there are exactly n of them, all must be used, so they
// are primary columns). By the residue lemma this covers every loop within one round when n<=20.
// In modes 2 and 3 the step-1 drummer is turned to start at beat 0 and the count is multiplied by 5n (a loop has 5n different
// turnings). mode 3 (a test of that trick): all steps, step 1 forced; for n=6,7,8 it gives 120, 280, 1280 = the number of loops
// that contain step 1 in the full mode-0 list.
// usage: xcyc n mode [printmax]
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
int n,N,mode; ll nodes=0,sols=0; int printmax=0;
vector<int> Lf,Rt,Up,Dn,Col,Sz,RowOf; vector<pair<int,int>> rows; vector<int> sol;
int newnode(int c){ int x=Col.size(); Col.push_back(c); Up.push_back(Up[c]); Dn.push_back(c); Dn[Up[c]]=x; Up[c]=x; Sz[c]++; Lf.push_back(x); Rt.push_back(x); RowOf.push_back(-1); return x; }
void cover(int c){ Rt[Lf[c]]=Rt[c]; Lf[Rt[c]]=Lf[c]; for(int i=Dn[c];i!=c;i=Dn[i]) for(int j=Rt[i];j!=i;j=Rt[j]){ Dn[Up[j]]=Dn[j]; Up[Dn[j]]=Up[j]; Sz[Col[j]]--; } }
void uncover(int c){ for(int i=Up[c];i!=c;i=Up[i]) for(int j=Lf[i];j!=i;j=Lf[j]){ Sz[Col[j]]++; Dn[Up[j]]=j; Up[Dn[j]]=j; } Rt[Lf[c]]=c; Lf[Rt[c]]=c; }
void search(){ nodes++;
  if(Rt[0]==0){ sols++; if(sols<=printmax){ vector<pair<int,int>> s; for(int r:sol) s.push_back(rows[r]); sort(s.begin(),s.end()); printf("LOOP"); for(auto&p:s) printf(" %d:%d",p.first,p.second); printf("\n"); } return; }
  int c=-1,best=INT_MAX; for(int j=Rt[0];j!=0;j=Rt[j]) if(Sz[j]<best){ best=Sz[j]; c=j; if(best<=1) break; }
  if(best==0) return; cover(c);
  for(int r=Dn[c];r!=c;r=Dn[r]){ sol.push_back(RowOf[r]); for(int j=Rt[r];j!=r;j=Rt[j]) cover(Col[j]); search(); for(int j=Lf[r];j!=r;j=Lf[j]) uncover(Col[j]); sol.pop_back(); }
  uncover(c); }
int main(int argc,char**argv){ n=atoi(argv[1]); mode=atoi(argv[2]); if(argc>3) printmax=atoi(argv[3]); N=5*n;
  vector<int> steps; for(int d=1;2*d<=N;d++){ int g=__gcd(d,N); if(N/g<5) continue; if(N/g==5 && d!=n) continue; if((mode==1||mode==2) && 4*d>=N) continue; if(mode==2 && d%5==0) continue; steps.push_back(d); }
  int S=steps.size(), total=1+N+S;
  for(int c=0;c<total;c++){ Col.push_back(c); Up.push_back(c); Dn.push_back(c); Sz.push_back(0); Lf.push_back(c); Rt.push_back(c); RowOf.push_back(-1); }
  int prev=0; int lastPrim=(mode==2? N+S : N); for(int c=1;c<=lastPrim;c++){ Rt[prev]=c; Lf[c]=prev; prev=c; } if(mode==3){ Rt[prev]=N+1; Lf[N+1]=prev; prev=N+1; } Rt[prev]=0; Lf[0]=prev;   // beats primary, steps secondary (primary in mode 2)
  for(int si=0;si<S;si++){ int d=steps[si]; int amax=(N/__gcd(d,N)==5)? n : N;   // a coset (order 5) is listed once
    for(int a=0;a<amax;a++){ if((mode==2||mode==3) && d==1 && a!=0) continue;   // turn the circle so that the step-1 drummer starts at 0
      int r=rows.size(); rows.push_back({d,a}); int first=-1,last=-1; vector<int> cs; for(int j=0;j<5;j++) cs.push_back(1+(a+j*d)%N); cs.push_back(1+N+si);
      for(int c:cs){ int x=newnode(c); RowOf[x]=r; if(first<0){ first=x; last=x; } else { Lf[x]=last; Rt[x]=first; Rt[last]=x; Lf[first]=x; last=x; } } } }
  auto t0=chrono::steady_clock::now(); search(); double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  printf("n=%d beats=%d mode=%d steps=%d loops=%lld nodes=%lld time=%.2fs\n",n,N,mode,S,(mode==2||mode==3)? sols*N : sols,nodes,el); }
