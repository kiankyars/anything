#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std; int main(int c,char**v){int code=atoi(v[1]),N=atoi(v[2]);int W=N+4;vector<vector<int>>a(W,vector<int>(W,0)),b=a;a[0][0]=1;int bg=0;for(int n=0;n<=N;n++){ if(n>=N-1){printf("rule %d n %d\n",code,n);for(int y=0;y<=n/2;y+=1){for(int x=0;x<=n-y;x++)putchar(x<y?' ':(a[x][y]?'#':'.'));putchar('\n');}} int nb=(code>>(bg?9:0))&1;for(auto&r:b)for(auto&x:r)x=nb;for(int x=0;x<=n+1&&x<W-1;x++)for(int y=0;y<=n+1&&y<W-1;y++)b[x][y]=(code>>(2*(a[x+1][y]+a[abs(x-1)][y]+a[x][y+1]+a[x][abs(y-1)])+a[x][y]))&1;swap(a,b);bg=nb;}}
