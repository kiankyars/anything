// shape_check W L H N < shapes : independent check of every shape by flood fill, and symmetry census.
// Only the '#' cells are trusted; lakes are recomputed from scratch. Prints fixed count, number of free shapes in this box, symmetry histogram.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
#include <map>
#include <unordered_set>
using namespace std;
int W,L;
typedef vector<string> G;
int flood(vector<vector<int>>&v,int r,int c,int R,int C,int from,int to){ vector<pair<int,int>> st{{r,c}}; v[r][c]=to; int n=0; while(!st.empty()){ auto [a,b]=st.back(); st.pop_back(); n++; const int d[4][2]={{0,1},{1,0},{0,-1},{-1,0}}; for(auto&e:d){int x=a+e[0],y=b+e[1]; if(x>=0&&y>=0&&x<R&&y<C&&v[x][y]==from){v[x][y]=to;st.push_back({x,y});}} } return n; }
string rotflip(const string&s,int w,int l,int g){ // g in 0..7: apply symmetry to the land set, only for shapes staying in the box
  string t(s.size(),'.'); for(int r=0;r<l;r++)for(int c=0;c<w;c++){ int a=r,b=c; if(g&1)b=w-1-b; if(g&2)a=l-1-a; if(g&4){swap(a,b);} t[a*w+b]=s[r*w+c]; } return t; }
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);int H=atoi(argv[3]),N=atoi(argv[4]); string line; long long fixed=0; map<int,long long> stab; unordered_set<size_t> seen; bool dedup=argc>5; map<string,long long> cls;
  while(getline(cin,line)){
    string s; for(char ch:line)if(ch!='/')s+=(ch=='#')?'#':'.'; if((int)s.size()!=W*L){puts("BAD size");return 1;}
    vector<vector<int>> v(L+2,vector<int>(W+2,0)); int n=0,fr=-1,fc=-1; for(int r=0;r<L;r++)for(int c=0;c<W;c++)if(s[r*W+c]=='#'){v[r+1][c+1]=1;n++;fr=r+1;fc=c+1;}
    if(n!=N){puts("BAD n");return 1;}
    if(flood(v,fr,fc,L+2,W+2,1,2)!=n){puts("BAD connectivity");return 1;}
    flood(v,0,0,L+2,W+2,0,3); int h=0; for(int r=0;r<L+2;r++)for(int c=0;c<W+2;c++)if(v[r][c]==0){flood(v,r,c,L+2,W+2,0,4);h++;}
    if(h!=H){puts("BAD h");return 1;}
    bool t=0,b=0,lf=0,rt=0; for(int c=0;c<W;c++){t|=s[c]=='#';b|=s[(L-1)*W+c]=='#';} for(int r=0;r<L;r++){lf|=s[r*W]=='#';rt|=s[r*W+W-1]=='#';} if(!(t&&b&&lf&&rt)){puts("BAD box");return 1;}
    if(dedup&&!seen.insert(hash<string>()(s)).second){puts("BAD duplicate (or hash clash)");return 1;}
    int k=0; string sig; for(int g=0;g<(W==L?8:4);g++)if(rotflip(s,W,L,g)==s){k++;sig+=char('0'+g);} stab[k]++; cls[sig]++; fixed++;
  }
  long long num=0; for(auto&p:stab)num+=p.first*p.second; int den=(W==L?8:4); if(num%den){puts("BAD orbit count");return 1;}
  printf("%d %d h %d n %d fixed %lld free %lld sym",W,L,H,N,fixed,num/den); for(auto&p:cls)printf(" %s:%lld",p.first.c_str(),p.second); puts("");
}
