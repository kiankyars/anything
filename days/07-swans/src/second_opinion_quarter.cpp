// second_opinion_quarter TARGETS FROM TO : islands in an s x s box (s = FROM..TO) that a quarter turn leaves unchanged; helper of second_opinion.py.
// Plain search: four squares at a time (the turned copies of one), then a flood fill of the finished picture. TARGETS: lines "h n".
// An island with n+1-2h-2s = 0 or 1 has at most one flaw (loop, lake of two squares, notch). Off-centre flaws come in fours under a quarter turn,
// so there is no 2x2 block of land except perhaps in the very centre, all lakes are single squares, and the sea is one staircase at each corner.
#include <bits/stdc++.h>
using namespace std;
int s,G[26][26]; bool done_[26][26]; vector<array<int,2>> want; map<array<int,2>,long long> cnt; vector<array<int,2>> order_;   // G: 0 sea, 1 land, 2 lake
array<array<int,2>,4> turns(int r,int c){ array<array<int,2>,4> a; for(auto&p:a){ p={r,c}; int t=r; r=c; c=s-1-t; } return a; }
const int DX[]={1,-1,0,0},DY[]={0,0,1,-1};
void look(){                                                                       // count squares, pieces and lakes of the finished picture
  vector<vector<int>> v(s+2,vector<int>(s+2,0)),q=v; int n=0,pieces[2]={0,0};
  for(int i=0;i<s;i++)for(int j=0;j<s;j++)if(G[i][j]==1){v[i+1][j+1]=1;n++;}
  for(int i=0;i<s+2;i++)for(int j=0;j<s+2;j++)if(!q[i][j]){ int t=v[i][j]; pieces[t]++; vector<array<int,2>> st{{i,j}}; q[i][j]=1;
    while(!st.empty()){ auto p=st.back(); st.pop_back(); for(int k=0;k<4;k++){ int x=p[0]+DX[k],y=p[1]+DY[k]; if(x<0||y<0||x>=s+2||y>=s+2||q[x][y]||v[x][y]!=t)continue; q[x][y]=1; st.push_back({x,y}); } } }
  bool top=false; for(int j=0;j<s;j++)top|=G[0][j]==1;
  array<int,2> k={n,pieces[0]-1}; if(pieces[1]==1&&top&&count(want.begin(),want.end(),k))cnt[k]++; }
bool fits(int r,int c){
  if(G[r][c]==2){ if(!r||!c||r==s-1||c==s-1)return false; for(int k=0;k<4;k++){int x=r+DX[k],y=c+DY[k]; if(done_[x][y]&&G[x][y]!=1)return false;} return true; }
  for(int x=r-1;x<=r;x++)for(int y=c-1;y<=c;y++){ if(x<0||y<0||x+1>=s||y+1>=s)continue; bool all=true;
    for(int i=0;i<4;i++)all&=done_[x+i/2][y+i%2]&&G[x+i/2][y+i%2]==1; if(all&&!(s%2==0&&x==s/2-1&&y==s/2-1))return false; }
  return true; }
void fill(size_t i){ if(i==order_.size()){look();return;} int r=order_[i][0],c=order_[i][1]; if(done_[r][c]){fill(i+1);return;} auto R=turns(r,c);
  for(int t=1;t<=2;t++){ for(auto&p:R){done_[p[0]][p[1]]=true;G[p[0]][p[1]]=t;} bool ok=true; for(auto&p:R)ok=ok&&fits(p[0],p[1]); if(ok)fill(i+1); for(auto&p:R)done_[p[0]][p[1]]=false; } }
void stairs(int row,int widest,int left){ fill(0); if(left<=0||row>=s/2)return;     // every staircase of sea at the corner, up to the allowed size
  for(int k=1;k<=min({widest,left,s/2});k++){ for(int c=0;c<k;c++)for(auto&p:turns(row,c)){done_[p[0]][p[1]]=true;G[p[0]][p[1]]=0;}
    stairs(row+1,k,left-k); for(int c=0;c<k;c++)for(auto&p:turns(row,c))done_[p[0]][p[1]]=false; } }
int main(int argc,char**argv){ if(argc<4)return 2; ifstream in(argv[1]); vector<array<int,2>> all; int h,n; while(in>>h>>n)all.push_back({n,h});
  for(s=atoi(argv[2]);s<=atoi(argv[3]);s++){ want.clear(); cnt.clear(); int most=-1; for(auto&p:all){ int d=p[0]+1-2*p[1]-2*s,D=s*s-p[0]-p[1]; if(d>=0&&d<=1&&D>=0){want.push_back(p);most=max(most,D);} }
    if(want.empty())continue; order_.clear(); for(int r=0;r<s/2;r++)for(int c=0;c<(s+1)/2;c++)order_.push_back({r,c}); if(s&1)order_.push_back({s/2,s/2});
    memset(done_,0,sizeof done_); stairs(0,s/2,most/4); for(auto&p:want)printf("R90 %d %d %d %d %lld\n",s,s,p[0],p[1],cnt[p]); } }
