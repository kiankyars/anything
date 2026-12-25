// Slice n_by_n_alphabet.  PART A: transfer matrices (fixed width or alphabet, length n).  PART B: see ehrhart() below and METHOD.md.
#include "../tm.hpp"
#include "partb.hpp"
// ---- PART A
// A1 "(n+s-1) X K 0..m matrices with each s X s subblock idempotent".  Edges = all s X K matrices in which every s X s window W satisfies W*W=W (over the integers),
//    state = last s-1 rows; appending a row means choosing an edge whose first s-1 rows are the state. n0=1: one edge (s rows).
struct Idem{ int s,K,m,off; vector<vector<unsigned char>> M; vector<u128> out; size_t cap=6000000; bool over=false;
  typedef array<array<unsigned char,8>,8> Blk; vector<vector<vector<Blk>>> P; // P[depth][offset]
  void go(int r,int c,int depth){ if(over) return; if(r==s){ u128 k=0; for(int i=0;i<s;i++) for(int j=0;j<K;j++) k=k*(m+1)+M[i][j]; out.push_back(k); if(out.size()>cap) over=true; return; }
    int nr=r,nc=c+1; if(nc==K){nr=r+1;nc=0;}
    for(int v=0;v<=m;v++){ M[r][c]=v; bool ok=true; auto&Q=P[depth+1]; Q=P[depth];
      for(int o=max(0,c-s+1);o<off&&o<=c&&ok;o++){ int jc=c-o; Blk&B=Q[o];
        if(v){ // second factor: k=r, j=jc, for i with M[i][o+r] assigned before this cell
          for(int i=0;i<=r&&ok;i++){ int cc=o+r; if(i==r&&cc>=c) continue; int w=M[i][cc]; if(w){ int t=B[i][jc]+w*v; if(t>m){ok=false;break;} B[i][jc]=t; } }
          // first factor: i=r, k=jc, for j with M[jc][o+j] assigned (including this very cell if jc==r)
          if(ok&&jc<=r) for(int j=0;j<s;j++){ if(jc==r&&o+j>c) break; int w=M[jc][o+j]; if(w){ int t=B[r][j]+v*w; if(t>m){ok=false;break;} B[r][j]=t; } } }
        if(!ok) break; for(int i=0;i<=r&&ok;i++) for(int j=0;j<s;j++){ if(i==r&&o+j>c) break; if(B[i][j]>M[i][o+j]){ok=false;break;} } }
      if(ok&&c==K-1){ for(int o=0;o<off&&ok;o++) for(int i=0;i<=r&&ok;i++){ bool full=true; for(int k=r+1;k<s;k++) if(M[i][o+k]) full=false; if(full) for(int j=0;j<s;j++) if(Q[o][i][j]!=M[i][o+j]){ok=false;break;} } }
      if(ok) go(nr,nc,depth+1); } M[r][c]=0; }
  void run(){ off=K-s+1; M.assign(s,vector<unsigned char>(K,0)); Blk z; for(auto&a:z) a.fill(0); P.assign(s*K+1,vector<vector<Blk>>()); PP(z); go(0,0,0); }
  void PP(const Blk&z){ P2.assign(s*K+2,vector<Blk>(off,z)); }
  vector<vector<Blk>> P2; };
