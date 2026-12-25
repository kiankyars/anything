// EXAMPLE of a family: "Number of nXk 0..1 arrays with every element equal to a, b or c king-move adjacent elements, with upper left element zero."
#include "../tm.hpp"
int main(int argc,char**argv){ return runAll(argc,argv,"equal_neighbours",[](const Spec&s,const string&name,Automaton&A)->bool{
  static const regex rx("^Number of (?:(\\d+) ?X ?n|n ?X ?(\\d+)) 0\\.\\.1 arrays with every element (equal|unequal) to ([0-9, or]+) (king-move|horizontally, vertically or antidiagonally|horizontally, diagonally or antidiagonally|horizontally or vertically|horizontally or antidiagonally|horizontally or diagonally|horizontally, diagonally or vertically|horizontally, vertically or diagonally) adjacent elements, with upper left element zero\\.?$");
  smatch m; if(!regex_search(name,m,rx)) return false; bool transposedShape=m[1].matched; int k=stoi(transposedShape?m[1]:m[2]); bool eq=m[3]=="equal"; if(k>8) return false;
  unsigned allowed=0; { string t=m[4]; static const regex d("\\d+"); for(sregex_iterator i(t.begin(),t.end(),d),e;i!=e;++i) allowed|=1u<<stoi(i->str()); }
  string adj=m[5]; vector<pair<int,int>> nb; auto add=[&](int a,int b){ if(transposedShape) swap(a,b); nb.push_back({a,b}); nb.push_back({-a,-b}); }; bool king=adj=="king-move";
  if(king||adj.find("horizontally")!=string::npos) add(0,1); if(king||adj.find("vertically")!=string::npos) add(1,0);
  if(king||regex_search(adj,regex("(^|[ ,])diagonally"))) add(1,1); if(king||adj.find("antidiagonally")!=string::npos) add(1,-1);
  // state = (row above, current row), k bits each; when a new row comes, every element of the current row can be checked.
  u64 R=1ull<<k; auto okrow=[&](u64 up,u64 cur,u64 dn,bool hasUp,bool hasDn){ for(int j=0;j<k;j++){ int v=cur>>j&1,c=0; for(auto&d:nb){ int jj=j+d.second; if(jj<0||jj>=k) continue; u64 row; if(d.first==0) row=cur; else if(d.first<0){ if(!hasUp) continue; row=up; } else { if(!hasDn) continue; row=dn; } int w=row>>jj&1; c+=eq?(w==v):(w!=v); } if(!(allowed>>c&1)) return false; } return true; };
  vector<pair<u64,i64>> st; for(u64 r=0;r<R;r++) if(!(r&1)) st.push_back({r|(1ull<<40),1}); // first row, no row above (flag bit 40), upper left element = bit 0 = 0
  A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ bool first=key>>40&1; u64 cur=key&(R-1),up=(key>>k)&(R-1); for(u64 dn=0;dn<R;dn++) if(okrow(up,cur,dn,!first,true)) emit((cur<<k)|dn,1); },
    [&](u64 key)->i64{ bool first=key>>40&1; return okrow((key>>k)&(R-1),key&(R-1),0,!first,false); },400000);
  return true; }); }
