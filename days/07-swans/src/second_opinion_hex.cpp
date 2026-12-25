// second_opinion_hex N H : write out every connected set of N hexagon tiles with exactly H lakes; helper of second_opinion.py.
// Tiles (q,r) with neighbours (+-1,0), (0,+-1), (1,-1), (-1,1). A, B, C = number of lines the island meets in the three directions, t = number of
// triples of mutually touching tiles. Count the sides of all tiles: 6N = 2 x (touching pairs) + (sides on water). Euler's formula: pairs = N-1+H+t.
// Sides on water >= 6H + 2(A+B+C). So A+B+C+t <= 2N-4H+1. Turn the island so that A <= B <= C. For all such A, B, C and all positions of the third
// strip the program sweeps the window tile by tile, follows land AND water pieces, and then walks back to write the shapes out.
#include <bits/stdc++.h>
using namespace std;
typedef vector<signed char> V;   // per column the piece its newest tile belongs to (0 sea, odd = water that may become a lake, even = land); then tiles, lakes, sides touched, t
struct Hash{ size_t operator()(const V&v)const{ size_t x=1469598103934665603ull; for(signed char c:v){x^=(unsigned char)c;x*=1099511628211ull;} return x^(x>>29); } };
int N,H,A,B,C,low,spare;         // the window: 0 <= q < A, 0 <= r < B, low <= q+r < low+C
static bool in(int q,int r){ return q+r>=low&&q+r<low+C; }
static bool isLand(int c){ return c>1&&c%2==0; }
static bool step(const V&s,int q,int r,bool land,V&t){
  t=s; const int T=land?100:101; int up=r?s[q]:0,left=q?s[q-1]:0,ur=r&&q+1<A?s[q+1]:0;       // the three neighbours already placed (0 also outside the box)
  auto rename=[&](int a,int b){ for(int x=0;x<A;x++)if(t[x]==a)t[x]=b; };
  t[q]=T;
  if(land){
    if(!in(q,r)||++t[A]>N)return false;
    t[A+2]|=(q==0)|(q==A-1)<<1|(r==0)<<2|(r==B-1)<<3|(q+r==low)<<4|(q+r==low+C-1)<<5;
    t[A+3]+=(isLand(up)&&isLand(ur))+(isLand(up)&&isLand(left)); if(t[A+3]>spare)return false;
    for(int c:{up,left,ur})if(isLand(c))rename(c,T);
  } else {
    for(int c:{up,left,ur})if(c%2)rename(c,T);
    if(!up||!left||!ur||!in(q,r))rename(T,0);
  }
  if(up&&isLand(up)!=land){                                                                   // the tile above leaves the front: was it the last of its piece?
    bool seen=false; for(int x=0;x<A;x++)seen|=t[x]==up;
    if(!seen&&(isLand(up)||++t[A+1]>H))return false; }                                         // land cut off, or a lake too many
  int m[128]={0},w=1,l=2; for(int x=0;x<A;x++){ int c=t[x]; if(c&&!m[c]){int&k=c%2?w:l; m[c]=k; k+=2;} t[x]=m[c]; }   // number the pieces in order
  return true; }
int main(int argc,char**argv){
  if(argc<3)return 2; N=atoi(argv[1]); H=atoi(argv[2]); const int S=2*N-4*H+1; set<string> out;
  for(A=1;3*A<=S;A++)for(B=A;A+2*B<=S;B++)for(C=B;A+B+C<=S&&C<=A+B-1;C++)for(low=0;low+C<=A+B-1;low++){
    vector<int> rest(A*B+1,0); for(int i=A*B-1;i>=0;i--)rest[i]=rest[i+1]+in(i%A,i/A); if(rest[0]<N+H)continue; spare=S-A-B-C;
    vector<unordered_map<V,vector<pair<V,bool>>,Hash>> at(A*B+1); at[0][V(A+4,0)];
    for(int i=0;i<A*B;i++)for(auto&e:at[i])for(int land=0;land<2;land++){ V t; if(!step(e.first,i%A,i/A,land,t))continue;
      set<int> open; for(int x=0;x<A;x++)if(t[x]%2)open.insert(t[x]);
      if(N-t[A]+max(0,H-t[A+1]-(int)open.size())<=rest[i+1])at[i+1][t].push_back({e.first,land==1}); }                 // enough room for what is missing
    for(auto&e:at[A*B]){ const V&v=e.first; set<int> L; for(int x=0;x<A;x++)if(isLand(v[x]))L.insert(v[x]);
      if(v[A]!=N||v[A+1]!=H||v[A+2]!=63||L.size()!=1)continue;
      function<void(int,const V&,string)> back=[&](int i,const V&u,string g){                                          // g = the picture read backwards
        if(i)for(auto&k:at[i][u])back(i-1,k.first,g+(k.second?'#':'.')); else { reverse(g.begin(),g.end()); for(int r=B-1;r;r--)g.insert(r*A,"/"); out.insert(g); } };
      back(A*B,v,""); } }
  for(auto&p:out)puts(p.c_str()); }
