// Slice subblock_other: rules on the m X m subblocks of an array, m = 4, 5, 6.
//
// TEMPLATE 1  "Number of (n+m-1) X K 0..q-1 (or binary) arrays with every m X m subblock commuting with each horizontal and
//   vertical neighbor m X m subblock."   Neighbor = the subblock moved by one column or one row (the example arrays of size
//   (m+1) X m have exactly two subblocks); commuting = AB = BA as integer matrices.
//   Every horizontal pair lies in m consecutive rows and every vertical pair in m+1 consecutive rows. So for n >= 2 an array with
//   n+m-1 rows is good if and only if each of its n-1 windows of m+1 consecutive rows is good.
//   STATE = the last m rows (an m X K window). STEP = a good (m+1) X K array, leading from its upper m rows to its lower m rows.
//   Hence a(n) = number of walks of n-1 steps, for n >= 2 (n0 = 2, start = number of steps that end in the window, fin = 1).
//   For n = 1 there is no step (a(1) counts single windows; windows that lie on no step at all occur only there), so n0 = 2.
//   Windows from which no step leaves are merged into one dead end (same fin, no continuation).
//   All good (m+1) X K arrays are listed: first K = m by a search row by row, then column by column.
//   Search: with rows R[0..m], upper block A = R[0..m-1], lower block B = R[1..m], row i of AB - BA in column c is
//     sum_t k_i[t] R[t][c],  k_i[t] = R[i][t-1] (t>=1) - R[i+1][t] (t<=m-1),
//   so once rows i and i+1 are chosen, equation i is a linear filter on each column by itself.
//
// TEMPLATE 2  "Number of (n+3) X (1+3) 0..1 arrays with no 4 X 4 subblock diagonal sum less than (not equal) the antidiagonal sum."
//   With d_i = r_i[0]-r_i[3] and e_i = r_i[1]-r_i[2] for row i, diagonal - antidiagonal of rows i..i+3 is d_i+e_(i+1)-e_(i+2)-d_(i+3);
//   it must be >= 0 (or = 0). STATE = (d,e) of the last three rows, each pair weighted by the number of 0..1 rows with that (d,e).
#include "../tm.hpp"
struct Commute { int m,q,K,b; int Q; // Q = q^(m+1) column vectors of height m+1
  vector<array<signed char,8>> dig; vector<u64> top,bot; vector<vector<int>> P; // P = good (m+1) X m arrays as lists of columns
  void search(int row,vector<vector<int>>&L,vector<array<int,8>>&R){ // rows 0..row-1 are chosen, L[c] = columns still possible
    if(row>m){ vector<int> p(m); for(int c=0;c<m;c++) p[c]=L[c][0]; P.push_back(p); return; }
    vector<vector<int>> N(m); function<void(int)> pick=[&](int c){
      if(c==m){ if(row==0){ search(1,N,R); return; } // equation i=row-1
        int i=row-1; int k[8]; for(int t=0;t<=m;t++) k[t]=(t>=1?R[i][t-1]:0)-(t<=m-1?R[i+1][t]:0);
        vector<vector<int>> F(m); for(int c2=0;c2<m;c2++){ for(int x:N[c2]){ int s=0; for(int t=0;t<=m;t++) s+=k[t]*dig[x][t]; if(!s) F[c2].push_back(x); } if(F[c2].empty()) return; }
        search(row+1,F,R); return; }
      for(int v=0;v<q;v++){ vector<int> t; for(int x:L[c]) if(dig[x][row]==v) t.push_back(x); if(t.empty()) continue; N[c].swap(t); R[row][c]=v; pick(c+1); } };
    pick(0); }
  bool commuteH(const int*col,int off){ // blocks in rows off..off+m-1: columns col[0..m-1] and col[1..m]
    for(int i=0;i<m;i++) for(int c=0;c<m;c++){ int s=0; for(int j=0;j<m;j++) s+=dig[col[j]][off+i]*dig[col[c+1]][off+j]-dig[col[j+1]][off+i]*dig[col[c]][off+j]; if(s) return false; } return true; }
  bool make(Automaton&A){ b=q==2?1:2; Q=1; for(int i=0;i<=m;i++) Q*=q; dig.resize(Q); top.assign(Q,0); bot.assign(Q,0);
    for(int x=0;x<Q;x++){ int y=x; for(int t=0;t<=m;t++){ dig[x][t]=y%q; y/=q; } for(int t=0;t<m;t++){ top[x]|=(u64)dig[x][t]<<(b*t); bot[x]|=(u64)dig[x][t+1]<<(b*t); } }
    vector<vector<int>> L(m); for(auto&l:L){ l.resize(Q); iota(l.begin(),l.end(),0); } vector<array<int,8>> R(m+1); search(0,L,R);
    // continue to the right: next[p] = the arrays p2 in P that overlap p in m-1 columns so that both horizontal pairs commute
    unordered_map<vector<int>,vector<int>,VecHash> byPrefix; for(size_t i=0;i<P.size();i++) byPrefix[vector<int>(P[i].begin(),P[i].end()-1)].push_back(i);
    vector<vector<int>> nxt(P.size()); if(K>m) for(size_t i=0;i<P.size();i++){ auto it=byPrefix.find(vector<int>(P[i].begin()+1,P[i].end())); if(it==byPrefix.end()) continue;
      int col[9]; for(int c=0;c<m;c++) col[c]=P[i][c]; for(int j:it->second){ col[m]=P[j][m-1]; if(commuteH(col,0)&&commuteH(col,1)) nxt[i].push_back(j); } }
    vector<char> can(P.size(),1); vector<vector<char>> ok(K-m+1); ok[0]=can; for(int s=1;s<=K-m;s++){ ok[s].assign(P.size(),0); for(size_t i=0;i<P.size();i++) for(int j:nxt[i]) if(ok[s-1][j]){ ok[s][i]=1; break; } }
    vector<pair<u128,u128>> E; int w=b*m; function<void(int,int,u128,u128)> walk=[&](int i,int left,u128 u,u128 d){ if(!left){ E.push_back({u,d}); return; } for(int j:nxt[i]) if(ok[left-1][j]){ int x=P[j][m-1]; walk(j,left-1,(u<<w)|top[x],(d<<w)|bot[x]); } };
    for(size_t i=0;i<P.size();i++) if(ok[K-m][i]){ u128 u=0,d=0; for(int c=0;c<m;c++){ u=(u<<w)|top[P[i][c]]; d=(d<<w)|bot[P[i][c]]; } walk(i,K-m,u,d); }
    // automaton: node 0 = dead end; other nodes = windows that are the lower part of one step and the upper part of another one
    vector<u128> lo; lo.reserve(E.size()); for(auto&e:E) lo.push_back(e.second); sort(lo.begin(),lo.end()); lo.erase(unique(lo.begin(),lo.end()),lo.end());
    vector<u128> node; { vector<u128> up; up.reserve(E.size()); for(auto&e:E) up.push_back(e.first); sort(up.begin(),up.end()); up.erase(unique(up.begin(),up.end()),up.end()); set_intersection(up.begin(),up.end(),lo.begin(),lo.end(),back_inserter(node)); }
    auto id=[&](u128 k)->int{ auto it=lower_bound(node.begin(),node.end(),k); return it!=node.end()&&*it==k?(int)(it-node.begin())+1:0; };
    size_t d=node.size()+1; A=Automaton(); A.n0=2; A.start.assign(d,0); A.fin.assign(d,1); A.M.resize(d);
    for(auto&e:E){ int y=id(e.second); A.start[y]++; int x=id(e.first); if(x) A.M[x].push_back({y,1}); } // x = 0: the upper window has no step into it, so it matters only for a(2)
    for(auto&r:A.M){ sort(r.begin(),r.end()); size_t k=0; for(size_t j=0;j<r.size();j++){ if(k&&r[k-1].first==r[j].first) r[k-1].second+=r[j].second; else r[k++]=r[j]; } r.resize(k); }
    return true; } };
int main(int argc,char**argv){ return runAll(argc,argv,"subblock_other",[](const Spec&s,const string&name,Automaton&A)->bool{ (void)s; smatch t;
  static const regex rx("^Number of \\(n\\+(\\d+)\\) ?X ?(\\d+) (?:binary|0\\.\\.(\\d+)) arrays with every (\\d+) ?X ?(\\d+) subblock commuting with each horizontal and vertical neighbor (\\d+) ?X ?(\\d+) subblock\\.?$");
  if(regex_match(name,t,rx)){ Commute c; c.m=stoi(t[4]); c.q=t[3].matched?stoi(t[3])+1:2; c.K=stoi(t[2]); if(stoi(t[1])!=c.m-1||t[4]!=t[5]||t[4]!=t[6]||t[4]!=t[7]||c.K<c.m||c.m>6||c.q>4) return false; return c.make(A); }
  static const regex ry("^Number of \\(n\\+3\\) ?X ?\\(1\\+3\\) 0\\.\\.1 arrays with no 4 ?[Xx] ?4 subblock diagonal sum (less than|not equal) the antidiagonal sum\\.?$");
  if(regex_match(name,t,ry)){ bool eq=t[1]=="not equal"; // forbidden: diagonal != antidiagonal, or diagonal < antidiagonal
    static const int W[3]={1,2,1}; // number of pairs of bits with difference -1, 0, 1
    vector<pair<int,i64>> st; for(int x=0;x<729;x++){ i64 w=1; int y=x; for(int i=0;i<6;i++){ w*=W[y%3]; y/=3; } st.push_back({x,w}); }
    // key in base 3: d,e of the oldest row, of the middle row, of the last row (each digit = value+1)
    A=build<int,hash<int>>(0,st,[&](int key,auto emit){ int v[6],y=key; for(int i=0;i<6;i++){ v[i]=y%3-1; y/=3; } int x=v[0]+v[3]-v[5]; for(int d=-1;d<=1;d++){ int z=x-d; if(eq?z!=0:z<0) continue; for(int e=-1;e<=1;e++) emit(key/9+81*(d+1)+243*(e+1),W[d+1]*W[e+1]); } },[](int)->i64{ return 1; });
    return true; }
  return false; }); }
