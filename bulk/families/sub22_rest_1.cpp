#include <filesystem>
// sub22_rest_1: arrays with a rule on the values of the 2X2 subblocks (determinant, permanent, trace, sum, multiset,
// number of distinct values, number of equal (anti)diagonal pairs, edge increases) or on how these values compare between
// horizontally / vertically adjacent subblocks.   All models come from the wording of the name.
//
// The array is scanned row by row (for shape "K X (n+1)" column by column: then the block is transposed and the roles of
// "horizontal" and "vertical" neighbour are exchanged). One step of the automaton appends one row; K = row length.
// n0: shape (n+1) X K has n+1 rows, so the state after the first row belongs to n=0. Where the first row alone is counted
// more than once (engine SAME) the automaton is advanced one step, n0=1.
// "1/c the number of": the published terms and initial values are multiplied by c (function scale), the recurrence is homogeneous.
// "new values 0..m introduced in row major order": every class of arrays under renaming of the values has exactly one such
// array, so we count partitions of the cells into at most m+1 classes ("containing all values": exactly m+1 classes).
//
// USAGE (OUT = /workdir/out/mass/sub22_rest_1.jsonl, SL = ../../slices/sub22_rest_1)
//   sub22_rest_1 SL.txt SL.names OUT 3 2            first pass, 547 of the 553 sequences a(n); with 15 instead of 3: also A203825 A205213 A206219 A207297
//   sub22_rest_1 -fast SL.txt SL.names OUT 15 A205023 A205024     same proof, faster modular arithmetic (limit in CPU seconds)
//   sub22_rest_1 -tables SL.txt OUT                 the five tables T(n,k), uniform proof in METHOD.md
//   sub22_rest_1 -names < SL.names                  lists the names that are not understood;   -debug SL.names A-number: sizes
//   gf.py: exact check of the "Empirical g.f." lines against the proved recurrences
//
// ENGINES
//  LOCAL  : each subblock on its own must be allowed.  state = last row.
//  SAME   : all subblocks have the same value v (the graph of neighbouring subblocks is connected, so "equal to all neighbours" is
//           the same thing).  state = (v, last row); every array with at least one subblock has exactly one v.
//  PAIR   : relation between the values of horizontally and of vertically adjacent subblocks.
//           state = (last row, for every subblock of the last block row the set of pairs that may stand under it).
//           The sets are made smaller to the pairs that occur in some admissible next row; this does not change the possible next rows.
//  SOME/COUNT12 : every subblock value equals that of at least one / of one or two neighbours.
//           state = (last row, values of last block row, number of equal neighbours seen so far for each of them).
//  LEX    : rows and columns of the matrix of subblock values are lexicographically nondecreasing.
//           state = (last row, last row of values, for each two adjacent columns whether they are still equal).
//  REFLECT: no two adjacent subblocks are mirror images in the shared pair, i.e. no 2X3 window with first column = last column, and no
//           3X2 window with first row = last row.  state = last two rows, modulo adding a constant to all cells of the same parity class.
// For rules which use only equality of values the last row is kept up to renaming (EQ versions); colours that are not in the last
// row are interchangeable and are counted by a weight.  For the other rules, values that give the same subblock value in every
// context are merged (weight = size of the class).
#include "../tm.hpp"
typedef u128 Key;
enum Kind{LOCAL,SAME,PAIR,SOME,COUNT12,LEX,REFLECT};
struct Prob{ int K=0,q=0; bool tr=false; long factor=1; long n0=0; bool newvals=false,all=false,eq=false; Kind kind=LOCAL; function<int(int,int,int,int)> val; function<bool(int,int)> rh,rv; string tmpl; };
static string mulstr(const string&s,long f){ if(f==1) return s; string r; long c=0; bool neg=!s.empty()&&s[0]=='-'; for(int i=(int)s.size()-1;i>=(neg?1:0);i--){ long x=(s[i]-'0')*f+c; r+=char('0'+x%10); c=x/10; } while(c){ r+=char('0'+c%10); c/=10; } while(r.size()>1&&r.back()=='0') r.pop_back(); if(neg) r+='-'; reverse(r.begin(),r.end()); return r; }
static Spec scale(Spec s,long f){ for(auto&t:s.terms) t=mulstr(t,f); for(auto&c:s.claims) for(auto&v:c.vals) v.second=mulstr(v.second,f); return s; }
static Automaton advance1(const Automaton&A){ Automaton B=A; fill(B.start.begin(),B.start.end(),0); for(size_t i=0;i<A.size();i++) if(A.start[i]) for(auto&e:A.M[i]) B.start[e.first]+=A.start[i]*e.second; B.n0=A.n0+1; return B; }
static string rep(string s,const string&a,const string&b){ size_t p=0; while((p=s.find(a,p))!=string::npos){ s.replace(p,a.size(),b); p+=b.size(); } return s; }

// ------------------------------------------------------------------ reading the name
static bool parseName(const string&name,Prob&P){
  string s=name; s=rep(s," X ","X"); s=rep(s," x ","X"); s=rep(s,"2x2","2X2"); while(!s.empty()&&(s.back()=='.'||s.back()==' ')) s.pop_back();
  static const regex rx("^(Number of|Half the number of|1/(\\d+) the number of) (?:\\(n\\+(\\d+)\\)X(\\d+)|(\\d+)X\\(n\\+(\\d+)\\)|nX(\\d+)) (?:0\\.\\.(\\d+)|binary) arrays (.*)$"); smatch m; if(!regex_match(s,m,rx)) return false;
  P.factor=m[1]=="Number of"?1:m[2].matched?stol(m[2]):2;
  if(m[3].matched){ P.n0=1-stol(m[3]); P.K=stoi(m[4]); } else if(m[5].matched){ P.tr=true; P.K=stoi(m[5]); P.n0=1-stol(m[6]); } else { P.K=stoi(m[7]); P.n0=1; }
  P.q=m[8].matched?stoi(m[8])+1:2; string r=m[9]; string mm=to_string(P.q-1);
  string suf=", and new values 0.."+mm+" introduced in row major order"; if(r.size()>suf.size()&&r.substr(r.size()-suf.size())==suf){ P.newvals=true; r=r.substr(0,r.size()-suf.size()); }
  string pre="containing all values 0.."+mm+" "; if(r.substr(0,pre.size())==pre){ P.all=true; r=r.substr(pre.size()); }
  if(r.find("introduced")!=string::npos||r.find("containing all values")!=string::npos) return false;
  P.tmpl=r; int q=P.q; (void)q;
  auto det=[](int a,int b,int c,int d){ return a*d-b*c+100; }; auto per=[](int a,int b,int c,int d){ return a*d+b*c; }; auto tra=[](int a,int,int,int d){ return a+d; };
  auto sum=[](int a,int b,int c,int d){ return a+b+c+d; }; auto diag=[](int a,int b,int c,int d){ return (a==d)+(b==c); };
  auto rd=[](int a,int b,int c,int d){ return (a<b)+(c<d)+(a<c)+(b<d); }; auto cw=[](int a,int b,int c,int d){ return (a<b)+(b<d)+(d<c)+(c<a); }; // a b / c d , clockwise a->b->d->c->a
  auto dist=[](int a,int b,int c,int d){ return 1+(b!=a)+(c!=a&&c!=b)+(d!=a&&d!=b&&d!=c); };
  auto eqr=[](int x,int y){ return x==y; }; auto ner=[](int x,int y){ return x!=y; }; auto ler=[](int x,int y){ return x<=y; };
  auto local=[&](function<bool(int,int,int,int)> ok,bool eq){ P.kind=LOCAL; P.eq=eq; P.val=[ok](int a,int b,int c,int d){ return ok(a,b,c,d)?0:-1; }; return true; };
  auto pairk=[&](function<int(int,int,int,int)> v,function<bool(int,int)> h,function<bool(int,int)> w,bool eq){ P.kind=PAIR; P.eq=eq; P.val=v; P.rh=h; P.rv=w; return true; };
  auto kindk=[&](Kind k,function<int(int,int,int,int)> v,bool eq){ P.kind=k; P.eq=eq; P.val=v; P.rh=eqr; P.rv=eqr; return true; };
  const string E="with every 2X2 subblock ",T="with the ",NO="with no 2X2 subblock ";
  // --- rules for each subblock alone
  if(r==E+"having equal diagonal elements or equal antidiagonal elements") return local([](int a,int b,int c,int d){return a==d||b==c;},true);
  if(r==E+"having unequal diagonal elements or unequal antidiagonal elements") return local([](int a,int b,int c,int d){return a!=d||b!=c;},true);
  if(r==NO+"having equal diagonal elements or equal antidiagonal elements") return local([](int a,int b,int c,int d){return a!=d&&b!=c;},true);
  if(r==E+"having at least two equal elements connected horizontally or vertically") return local([](int a,int b,int c,int d){return a==b||c==d||a==c||b==d;},true);
  if(r==E+"containing exactly one value repeat") return local([dist](int a,int b,int c,int d){return dist(a,b,c,d)==3;},true); // four cells, one repeat: three distinct values
  { static const regex dr("^with every 2X2 subblock (?:having|containing) (?:exactly )?((?:one|two|three|four|, | or )+) distinct values$"); smatch k; if(regex_match(r,k,dr)){ string t=k[1]; int set=0; const char*w[]={"one","two","three","four"}; for(int i=0;i<4;i++) if(t.find(w[i])!=string::npos) set|=1<<(i+1); return local([dist,set](int a,int b,int c,int d){return set>>dist(a,b,c,d)&1;},true); } }
  if(r==E+"containing all three values"&&P.q==3) return local([dist](int a,int b,int c,int d){return dist(a,b,c,d)==3;},true);
  if(r==E+"singular") return local([det](int a,int b,int c,int d){return det(a,b,c,d)==100;},false);
  if(r==E+"nonsingular") return local([det](int a,int b,int c,int d){return det(a,b,c,d)!=100;},false);
  if(r==E+"having zero permanent") return local([per](int a,int b,int c,int d){return per(a,b,c,d)==0;},false);
  if(r==E+"summing to 4") return local([sum](int a,int b,int c,int d){return sum(a,b,c,d)==4;},false);
  if(P.q==2&&r==NO+"having exactly 2 ones") return local([sum](int a,int b,int c,int d){return sum(a,b,c,d)!=2;},false);
  if(P.q==2&&r==NO+"containing exactly one 1") return local([sum](int a,int b,int c,int d){return sum(a,b,c,d)!=1;},false);
  if(P.q==2&&(r==NO+"containing fewer than two 1s"||r==NO+"containing fewer than two 1's")) return local([sum](int a,int b,int c,int d){return sum(a,b,c,d)>=2;},false);
  const string CW=T+"number of clockwise edge increases in every 2X2 subblock ";
  if(r==CW+"equal to one") return local([cw](int a,int b,int c,int d){return cw(a,b,c,d)==1;},false);
  if(r==CW+"equal to two") return local([cw](int a,int b,int c,int d){return cw(a,b,c,d)==2;},false);
  if(r==CW+"equal to one, and every 2X2 determinant nonzero") return local([cw,det](int a,int b,int c,int d){return cw(a,b,c,d)==1&&det(a,b,c,d)!=100;},false);
  if(r==CW+"equal to two, and every 2X2 determinant nonzero") return local([cw,det](int a,int b,int c,int d){return cw(a,b,c,d)==2&&det(a,b,c,d)!=100;},false);
  // --- all subblocks the same value
  auto multiset4=[](int a,int b,int c,int d){ int x[4]={a,b,c,d}; sort(x,x+4); return x[0]*512+x[1]*64+x[2]*8+x[3]; };
  if(r=="with all 2X2 subblocks having the same four values") return kindk(SAME,multiset4,false);
  if(r=="with all 2X2 subblock sums the same") return kindk(SAME,sum,false);
  if(r=="with the permanents of all 2X2 subblocks equal and nonzero") return kindk(SAME,[per](int a,int b,int c,int d){int p=per(a,b,c,d); return p?p:-1;},false);
  if(r=="with the number of rightwards and downwards edge increases in each 2X2 subblock equal to the number in all its horizontal and vertical neighbors") return kindk(SAME,rd,false);
  if(r==CW+"the same") return kindk(SAME,cw,false);
  if(r==E+"having the same number of equal diagonal or antidiagonal elements") return kindk(SAME,diag,true);
  // --- relation between neighbours
  if(r=="with the determinants of 2X2 subblocks nondecreasing rightwards and downwards") return pairk(det,ler,ler,false);
  if(r=="with the permanents of 2X2 subblocks nondecreasing rightwards and downwards") return pairk(per,ler,ler,false);
  if(r=="with the sums of 2X2 subblocks nondecreasing rightwards and downwards") return pairk(sum,ler,ler,false);
  if(r=="with the number of clockwise edge increases in 2X2 subblocks nondecreasing rightwards and downwards") return pairk(cw,ler,ler,false);
  if(r=="with the number of rightwards and downwards edge increases in each 2X2 subblock differing from the number in all its horizontal and vertical neighbors"||r=="with the number of rightwards and downwards edge increases in each 2X2 subblock differing from the number in each of its horizontal and vertical neighbors") return pairk(rd,ner,ner,false);
  if(r==CW+"differing from each horizontal or vertical neighbor") return pairk(cw,ner,ner,false);
  if(r=="with the number of equal 2X2 subblock diagonal pairs and equal antidiagonal pairs differing from each horizontal or vertical neighbor") return pairk(diag,ner,ner,true);
  if(r==E+"in a row having an equal number of equal diagonal or equal antidiagonal elements, adjacent rows differing in this number") return pairk(diag,eqr,ner,true);
  if(r=="with no 2X2 subblock determinant equal to any horizontal or vertical neighbor 2X2 subblock determinant") return pairk(det,ner,ner,false);
  if(r=="with no 2X2 subblock trace equal to any horizontal or vertical neighbor 2X2 subblock trace") return pairk(tra,ner,ner,false);
  if(r=="with permanents of 2X2 subblocks differing from horizontal and vertical neighbor permanents"||r=="with permanents of 2X2 subblocks differing from neighboring permanents") return pairk(per,ner,ner,false);
  if(r=="with 2X2 subblock determinants differing from horizontal neighbors and permanents differing from vertical neighbors") return pairk([det,per](int a,int b,int c,int d){return det(a,b,c,d)*1000+per(a,b,c,d);},[](int x,int y){return x/1000!=y/1000;},[](int x,int y){return x%1000!=y%1000;},false);
  auto code=[](int a,int b,int c,int d){ return a*512+b*64+c*8+d; };
  auto comm=[](int x,int y){ int a=x/512,b=x/64%8,c=x/8%8,d=x%8,e=y/512,f=y/64%8,g=y/8%8,h=y%8; return a*e+b*g==e*a+f*c&&a*f+b*h==e*b+f*d&&c*e+d*g==g*a+h*c&&c*f+d*h==g*b+h*d; };
  auto ncomm=[comm](int x,int y){ return !comm(x,y); };
  if(r==E+"commuting with each of its horizontal and vertical 2X2 subblock neighbors") return pairk(code,comm,comm,false);
  if(r==NO+"commuting with any of its horizontal and vertical 2X2 subblock neighbors") return pairk(code,ncomm,ncomm,false);
  if(r==E+"having nonzero determinant and commuting with every horizontal or vertical neighbor") return pairk([det,code](int a,int b,int c,int d){return det(a,b,c,d)==100?-1:code(a,b,c,d);},comm,comm,false);
  if(r==E+"determinant equal to some horizontal or vertical neighbor 2X2 subblock determinant") return kindk(SOME,det,false);
  if(r==E+"trace equal to some horizontal or vertical neighbor 2X2 subblock trace") return kindk(SOME,tra,false);
  if(r==E+"determinant equal to exactly one or two horizontal and vertical neighbor 2X2 subblock determinants") return kindk(COUNT12,det,false);
  if(r==E+"trace equal to exactly one or two horizontal and vertical neighbor 2X2 subblock traces") return kindk(COUNT12,tra,false);
  if(r=="with rows and columns of determinants of all 2X2 subblocks lexicographically nondecreasing") return kindk(LEX,det,false);
  if(r=="with rows and columns of permanents of all 2X2 subblocks lexicographically nondecreasing") return kindk(LEX,per,false);
  if(r=="with rows and columns of permanents of all 2X2 subblocks lexicographically nondecreasing, and all 2X2 permanents nonzero") return kindk(LEX,[per](int a,int b,int c,int d){int p=per(a,b,c,d); return p?p:-1;},false);
  if(r==NO+"being a reflection across the shared element pair of any horizontal or vertical neighbor"){ P.kind=REFLECT; return true; }
  return false; }

// ------------------------------------------------------------------ engines
static size_t MAXST=3000000;
struct Tab{ int q,K; vector<int> v; vector<int> values; vector<i64> wt; int at(int a,int b,int c,int d)const{ return v[((a*q+b)*q+c)*q+d]; } }; // v = index into values, or -1; scan orientation: a b = upper row, c d = lower row
static Tab makeTab(const Prob&P){ int q0=P.q; auto sv=[&](int a,int b,int c,int d){ return P.tr?P.val(a,c,b,d):P.val(a,b,c,d); };
  // merge values x,y that behave the same in every context
  vector<int> cls(q0,-1),repv; vector<i64> wt; for(int x=0;x<q0;x++){ for(size_t i=0;i<repv.size()&&cls[x]<0;i++){ int y=repv[i]; bool same=true; for(int a=0;a<q0&&same;a++)for(int b=0;b<q0&&same;b++)for(int c=0;c<q0&&same;c++) same=sv(x,a,b,c)==sv(y,a,b,c)&&sv(a,x,b,c)==sv(a,y,b,c)&&sv(a,b,x,c)==sv(a,b,y,c)&&sv(a,b,c,x)==sv(a,b,c,y); if(same){cls[x]=i;wt[i]++;} } if(cls[x]<0){cls[x]=repv.size();repv.push_back(x);wt.push_back(1);} }
  // "same in every context" with y inside the context: the test above uses all contexts a,b,c in 0..q0-1, so replacing cell after cell is exact
  if(P.eq){ repv.clear(); wt.clear(); for(int x=0;x<q0;x++){repv.push_back(x);wt.push_back(1);} }
  Tab T; T.q=repv.size(); T.K=P.K; T.wt=wt; int q=T.q; set<int> vs; T.v.assign(q*q*q*q,-1); for(int i=0;i<q*q*q*q;i++){ int a=repv[i/(q*q*q)],b=repv[i/(q*q)%q],c=repv[i/q%q],d=repv[i%q]; int x=sv(a,b,c,d); T.v[i]=x; if(x>=0) vs.insert(x); }
  T.values.assign(vs.begin(),vs.end()); for(auto&x:T.v) if(x>=0) x=lower_bound(T.values.begin(),T.values.end(),x)-T.values.begin(); return T; }

// LOCAL and SAME, values as they are. key = parameter<<32 | cells (3 bits each)
static Automaton engLocal(const Prob&P){ Tab T=makeTab(P); int K=P.K,q=T.q; bool same=P.kind==SAME; int np=T.values.size();
  // nx[p][a][b][c] = list of d
  auto ok=[&](int p,int a,int b,int c,int d){ int x=T.at(a,b,c,d); return x>=0&&(!same||x==p); };
  vector<vector<char>> can(np,vector<char>(q*q,0)); for(int p=0;p<np;p++) for(int a=0;a<q;a++)for(int b=0;b<q;b++)for(int c=0;c<q;c++)for(int d=0;d<q;d++) if(ok(p,a,b,c,d)) can[p][a*q+b]=1;
  vector<pair<u64,i64>> st; for(int p=0;p<(same?np:1);p++){ function<void(int,int,u64,i64)> go=[&](int j,int last,u64 k,i64 w){ if(j==K){ st.push_back({k|(u64)p<<32,w}); return; } for(int e=0;e<q;e++) if(j==0||!same||can[p][last*q+e]) go(j+1,e,k|(u64)e<<(3*j),w*T.wt[e]); }; go(0,0,0,1); }
  Automaton A=build<u64,hash<u64>>(P.n0,st,[&](u64 key,auto emit){ int p=key>>32; int o[12]; for(int j=0;j<K;j++) o[j]=key>>(3*j)&7; auto go=[&](auto&self,int j,int last,u64 k,i64 w)->void{ if(j==K){ emit(k|(u64)p<<32,w); return; } for(int e=0;e<q;e++) if(j==0||ok(p,o[j-1],o[j],last,e)) self(self,j+1,e,k|(u64)e<<(3*j),w*T.wt[e]); }; go(go,0,0,0,1); },[](u64)->i64{return 1;},MAXST);
  return same&&!A.overflow?advance1(A):A; }

// rules that use only equality: LOCAL, SAME, PAIR. key: cells 3 bits (0..26), used colours u (27..30), parameter (31..35), sets (36.., 3 bits each)
static Automaton engEq(const Prob&P){ Tab T=makeTab(P); int K=P.K,q=P.q; bool same=P.kind==SAME,pr=P.kind==PAIR,trk=P.newvals; int np=T.values.size(); auto sH=P.tr?P.rv:P.rh,sV=P.tr?P.rh:P.rv; if(pr&&np>3) return Automaton();
  auto ok=[&](int p,int x){ return x>=0&&(!same||x==p); };
  auto pack=[&](const int*c,int u,int p,const int*sets){ int m[16]; fill(m,m+16,-1); int n=0; u64 k=0; for(int j=0;j<K;j++){ if(m[c[j]]<0) m[c[j]]=n++; k|=(u64)m[c[j]]<<(3*j); } if(trk) k|=(u64)u<<27; k|=(u64)p<<31; if(pr) for(int j=0;j+1<K;j++) k|=(u64)sets[j]<<(36+3*j); return k; };
  vector<int> below(np,0); if(pr) for(int x=0;x<np;x++) for(int y=0;y<np;y++) if(sV(T.values[x],T.values[y])) below[x]|=1<<y; int full[12]; fill(full,full+12,(1<<np)-1);
  vector<pair<u64,i64>> st; for(int p=0;p<(same?np:1);p++){ int c[12]; function<void(int,int,i64)> go=[&](int j,int n,i64 w){ if(j==K){ st.push_back({pack(c,n,p,full),w}); return; } for(int e=0;e<n;e++){ c[j]=e; go(j+1,n,w);} if(n<q){ c[j]=n; go(j+1,n+1,trk?w:w*(q-n)); } }; go(0,0,1); }
  Automaton A=build<u64,hash<u64>>(P.n0,st,[&](u64 key,auto emit){ int o[12],c[12],set[12],vv[12],ns[12]; int np0=0; for(int j=0;j<K;j++){ o[j]=key>>(3*j)&7; np0=max(np0,o[j]+1); } int u0=trk?(key>>27&15):0,p=key>>31&31; for(int j=0;j+1<K;j++) set[j]=pr?(key>>(36+3*j)&7):0;
      auto go=[&](auto&self,int j,int lab,int absn,int u,i64 w)->void{ if(j==K){ emit(pack(c,u,p,ns),w); return; }
        auto tryc=[&](int e,int lab2,int abs2,int u2,i64 w2){ if(w2<=0) return; c[j]=e; if(j>0){ int x=T.v[0]; { // labels may reach 2K-1: evaluate the rule on labels directly
                int a=o[j-1],b=o[j],cc=c[j-1],d=e; int y=P.tr?P.val(a,cc,b,d):P.val(a,b,cc,d); x=y<0?-1:(int)(lower_bound(T.values.begin(),T.values.end(),y)-T.values.begin()); }
              if(!ok(p,x)) return; if(pr){ if(!(set[j-1]>>x&1)) return; if(j>1&&!sH(T.values[vv[j-2]],T.values[x])) return; vv[j-1]=x; ns[j-1]=below[x]; } } self(self,j+1,lab2,abs2,u2,w2); };
        for(int e=0;e<lab;e++) tryc(e,lab,absn,u,w);
        if(trk){ tryc(lab,lab+1,absn+1,u,w*(u0-np0-absn)); if(u<q) tryc(lab,lab+1,absn,u+1,w); } else tryc(lab,lab+1,absn+1,u,w*(q-np0-absn)); };
      go(go,0,np0,0,u0,1); },[&](u64 key)->i64{ return P.all?((int)(key>>27&15)==q):1; },MAXST);
  return same&&!A.overflow?advance1(A):A; }

// PAIR with values as they are. key: cells 3 bits (0..29), set numbers 11 bits each from bit 32 (at most 8 blocks); all ones = dead end
static Automaton engPair(const Prob&P){ Tab T=makeTab(P); int K=P.K,q=T.q,np=T.values.size(),B=K-1,qq=q*q; if(K>9||qq>25) return Automaton(); auto sH=P.tr?P.rv:P.rh,sV=P.tr?P.rh:P.rv;
  vector<vector<char>> H(np,vector<char>(np)),V=H; for(int x=0;x<np;x++)for(int y=0;y<np;y++){ H[x][y]=sH(T.values[x],T.values[y]); V[x][y]=sV(T.values[x],T.values[y]); }
  vector<unsigned> F(qq,0); vector<vector<unsigned>> U(np,vector<unsigned>(qq,0)); for(int cd=0;cd<qq;cd++) for(int ef=0;ef<qq;ef++){ int x=T.at(cd/q,cd%q,ef/q,ef%q); if(x<0) continue; F[cd]|=1u<<ef; for(int up=0;up<np;up++) if(V[up][x]) U[up][cd]|=1u<<ef; }
  // R[c d g][e f] = set of h such that the blocks (c d/e f),(d g/f h) are both allowed and in relation H
  vector<unsigned> R(qq*q*qq,0); for(int c=0;c<q;c++)for(int d=0;d<q;d++)for(int g=0;g<q;g++)for(int e=0;e<q;e++)for(int f=0;f<q;f++){ int x=T.at(c,d,e,f); if(x<0) continue; unsigned m=0; for(int h=0;h<q;h++){ int y=T.at(d,g,f,h); if(y>=0&&H[x][y]) m|=1u<<h; } R[((c*q+d)*q+g)*qq+e*q+f]=m; }
  unordered_map<unsigned,int> sid; vector<unsigned> sets; auto idOf=[&](unsigned m){ auto it=sid.emplace(m,(int)sets.size()); if(it.second) sets.push_back(m); return it.first->second; };
  unsigned hm=(1u<<q)-1; const Key DEAD=~(Key)0; unordered_map<Key,Key,U128Hash> memo;
  auto finish=[&](const int*c,const unsigned*S0)->Key{ // reduce the sets to pairs that occur in some admissible next row
    Key raw=0; for(int j=0;j<K;j++) raw|=(Key)c[j]<<(3*j); Key r2=raw; for(int j=0;j<B;j++) raw|=(Key)idOf(S0[j])<<(32+11*j); auto it=memo.find(raw); if(it!=memo.end()) return it->second;
    unsigned S[12]; for(int j=0;j<B;j++) S[j]=S0[j]; bool dead=false;
    for(int j=B-2;j>=0&&!dead;j--){ unsigned n=0; int t=((c[j]*q+c[j+1])*q+c[j+2])*qq; for(unsigned m=S[j];m;m&=m-1){ int ef=__builtin_ctz(m); if(R[t+ef]&(S[j+1]>>(ef%q*q))&hm) n|=1u<<ef; } S[j]=n; }
    for(int j=0;j+1<B;j++){ unsigned n=0; int t=((c[j]*q+c[j+1])*q+c[j+2])*qq; for(unsigned m=S[j];m;m&=m-1){ int ef=__builtin_ctz(m); n|=(R[t+ef]&(S[j+1]>>(ef%q*q))&hm)<<(ef%q*q); } S[j+1]=n; }
    for(int j=0;j<B;j++) if(!S[j]) dead=true; Key k=DEAD; if(!dead){ k=r2; for(int j=0;j<B;j++) k|=(Key)idOf(S[j])<<(32+11*j); } if(memo.size()<6000000) memo.emplace(raw,k); return k; };
  vector<pair<Key,i64>> st; { int c[12]; unsigned S[12]; function<void(int,i64)> go=[&](int j,i64 w){ if(j==K){ for(int i=0;i<B;i++) S[i]=F[c[i]*q+c[i+1]]; st.push_back({finish(c,S),w}); return; } for(int e=0;e<q;e++){ c[j]=e; go(j+1,w*T.wt[e]); } }; go(0,1); }
  Automaton A=build<Key,U128Hash>(P.n0,st,[&](Key key,auto emit){ if(key==DEAD) return; int o[12],c[12]; unsigned S[12],N[12]; for(int j=0;j<K;j++) o[j]=(int)(key>>(3*j))&7; for(int j=0;j<B;j++) S[j]=sets[(int)(key>>(32+11*j))&2047];
      if(sets.size()>2000) throw 1;
      auto go=[&](auto&self,int j,unsigned hs,i64 w)->void{ if(j==K){ emit(finish(c,N),w); return; } unsigned m=(S[j-1]>>(c[j-1]*q))&hm&hs; for(;m;m&=m-1){ int f=__builtin_ctz(m); c[j]=f; int x=T.at(o[j-1],o[j],c[j-1],f); N[j-1]=U[x][c[j-1]*q+f]; unsigned h2=j+1<K?R[((o[j-1]*q+o[j])*q+o[j+1])*qq+c[j-1]*q+f]:hm; self(self,j+1,h2,w*T.wt[f]); } };
      for(int e=0;e<q;e++){ c[0]=e; go(go,1,hm,T.wt[e]); } },[](Key)->i64{return 1;},MAXST);
  return A; }

// SOME, COUNT12. key: cells 3 bits (0..29), values 6 bits, counts 2 bits
static Automaton engCount(const Prob&P){ Tab T=makeTab(P); int K=P.K,q=T.q,B=K-1; bool some=P.kind==SOME; int cap=some?1:3; auto good=[&](int c){ return some?c>=1:(c==1||c==2); }; if(K>8||T.values.size()>63) return Automaton(); const Key FIRST=(Key)1<<127;
  vector<pair<Key,i64>> st; { function<void(int,Key,i64)> go=[&](int j,Key k,i64 w){ if(j==K){ st.push_back({k|FIRST,w}); return; } for(int e=0;e<q;e++) go(j+1,k|(Key)e<<(3*j),w*T.wt[e]); }; go(0,0,1); }
  return build<Key,U128Hash>(P.n0,st,[&](Key key,auto emit){ bool first=key>>127&1; int o[12],c[12],v[12],n[12],w2[12],m[12]; for(int j=0;j<K;j++) o[j]=(int)(key>>(3*j))&7; for(int j=0;j<B;j++){ v[j]=first?-1:(int)(key>>(30+6*j))&63; n[j]=first?1:(int)(key>>(80+2*j))&3; }
      auto go=[&](auto&self,int j,i64 w)->void{ if(j==K){ Key k=0; for(int i=0;i<K;i++) k|=(Key)c[i]<<(3*i); for(int i=0;i<B;i++){ k|=(Key)w2[i]<<(30+6*i); k|=(Key)min(m[i],cap)<<(80+2*i); } emit(k,w); return; }
        for(int e=0;e<q;e++){ c[j]=e; if(j>0){ int x=T.at(o[j-1],o[j],c[j-1],e); if(x<0) continue; int i=j-1; w2[i]=x; int up=!first&&x==v[i]; if(!first&&!good(min(n[i]+up,cap))) continue; int left=i>0&&w2[i-1]==x; m[i]=up+left; if(left) m[i-1]++; self(self,j+1,w*T.wt[e]); if(left) m[i-1]--; } else self(self,j+1,w*T.wt[e]); } };
      go(go,0,1); },[&](Key key)->i64{ if(key>>127&1) return 1; for(int j=0;j<B;j++) if(!good((int)(key>>(80+2*j))&3)) return 0; return 1; },MAXST); }

// LEX. key: cells 3 bits (0..29), values 6 bits from 30, equal flags from 90
static Automaton engLex(const Prob&P){ Tab T=makeTab(P); int K=P.K,q=T.q,B=K-1; if(K>9||T.values.size()>63) return Automaton(); const Key FIRST=(Key)1<<127;
  vector<pair<Key,i64>> st; { function<void(int,Key,i64)> go=[&](int j,Key k,i64 w){ if(j==K){ st.push_back({k|FIRST,w}); return; } for(int e=0;e<q;e++) go(j+1,k|(Key)e<<(3*j),w*T.wt[e]); }; go(0,0,1); }
  return build<Key,U128Hash>(P.n0,st,[&](Key key,auto emit){ bool first=key>>127&1; int o[12],c[12],v[12],x2[12]; for(int j=0;j<K;j++) o[j]=(int)(key>>(3*j))&7; for(int j=0;j<B;j++) v[j]=first?0:(int)(key>>(30+6*j))&63; int eq0=first?(1<<B)-1:(int)(key>>90)&1023;
      auto go=[&](auto&self,int j,bool tie,int eq,Key k,i64 w)->void{ if(j==K){ emit(k|(Key)(eq&((1<<(B-1))-1))<<90,w); return; }
        for(int e=0;e<q;e++){ c[j]=e; Key k2=k|(Key)e<<(3*j); if(j==0){ self(self,1,tie,eq,k2,w*T.wt[e]); continue; } int i=j-1; int x=T.at(o[i],o[j],c[i],e); if(x<0) continue; if(tie&&x<v[i]) continue; bool t2=tie&&x==v[i]; int eq2=eq; if(i>0&&(eq>>(i-1)&1)){ if(x2[i-1]>x) continue; if(x2[i-1]<x) eq2&=~(1<<(i-1)); } x2[i]=x; self(self,j+1,t2,eq2,k2|(Key)x<<(30+6*i),w*T.wt[e]); } };
      go(go,0,!first,eq0,0,1); },[](Key)->i64{return 1;},MAXST); }

// REFLECT: key = last two rows, 3 bits per cell. Starts with two rows (n=1 for n+1 rows).
static Automaton engReflect(const Prob&P){ int K=P.K,q=P.q; if(K>10) return Automaton(); auto canon=[&](const int*a,const int*b){ u64 k=0; for(int j=0;j<K;j++){ k|=(u64)((a[j]-a[j&1]+q)%q)<<(3*j); k|=(u64)((b[j]-b[j&1]+q)%q)<<(3*j+30); } return k; };
  map<u64,i64> sm; { int a[12],b[12]; function<void(int)> go=[&](int j){ if(j==K){ sm[canon(a,b)]++; return; } for(int e=0;e<q;e++)for(int f=0;f<q;f++){ if(j>1&&a[j-2]==e&&b[j-2]==f) continue; a[j]=e;b[j]=f; go(j+1); } }; go(0); }
  vector<pair<u64,i64>> st(sm.begin(),sm.end());
  return build<u64,hash<u64>>(P.n0+1,st,[&](u64 key,auto emit){ int a[12],b[12],c[12]; for(int j=0;j<K;j++){ a[j]=key>>(3*j)&7; b[j]=key>>(3*j+30)&7; }
      auto go=[&](auto&self,int j)->void{ if(j==K){ emit(canon(b,c),1); return; } for(int e=0;e<q;e++){ if(j>0&&c[j-1]==a[j-1]&&e==a[j]) continue; if(j>1&&b[j-2]==b[j]&&c[j-2]==e) continue; c[j]=e; self(self,j+1); } }; go(go,0); },[](u64)->i64{return 1;},MAXST); }

static bool modelOf(const Prob&P,Automaton&A){ switch(P.kind){ case LOCAL: case SAME: A=P.eq?engEq(P):engLocal(P); break; case PAIR: A=P.eq?engEq(P):engPair(P); break; case SOME: case COUNT12: A=engCount(P); break; case LEX: A=engLex(P); break; case REFLECT: A=engReflect(P); break; } return A.overflow||A.size()>0; }

// ------------------------------------------------------------------ tables T(n,k), "for every row and column" (proof of the uniform statement: METHOD.md)
// Theorem used: for fixed k>=1 the count is sum over 1<=r1,r2<=R of N(r1,r2) r1^(floor(n/2)+1) r2^floor((n+1)/2), n>=1, with R=z+1 for equal sums
// and R=2 for equal multisets. So the product of the different factors x-1, x+1, x^2-m below annihilates every column (and row, by transposition).
static vector<long long> uniformPoly(int R){ set<pair<int,int>> f; // (1,r): x-r ; (2,m): x^2-m with m not a square ; squares m=s^2 split into (x-s)(x+s)
  for(int a=1;a<=R;a++) for(int b=1;b<=R;b++){ if(a==b){ f.insert({1,a}); continue; } int m=a*b,s=0; while(s*s<m) s++; if(s*s==m){ f.insert({1,s}); f.insert({1,-s}); } else f.insert({2,m}); }
  vector<long long> p{1}; for(auto&g:f){ vector<long long> q(p.size()+g.first,0); for(size_t i=0;i<p.size();i++){ q[i]+=p[i]; q[i+g.first]-=p[i]*g.second; } p=q; } return p; } // coefficients from x^deg down
static int tables(const char*spec,const char*out){ auto specs=loadSpecs(spec); struct TT{const char*id;const char*name;int R;}; vector<TT> L={{"A183986","1/4 the number of (n+1)X# binary arrays with all 2X2 subblock sums the same",2},{"A184003","Number of (n+1)X# 0..2 arrays with all 2X2 subblock sums the same",3},{"A184029","1/8 the number of (n+1)X# 0..3 arrays with all 2X2 subblock sums the same",4},{"A184039","1/16 the number of (n+1)X# 0..3 arrays with all 2X2 subblocks having the same four values",2},{"A184048","1/9 the number of (n+1)X# 0..2 arrays with all 2X2 subblocks having the same four values",2}};
  for(auto&t:L){ if(!specs.count(t.id)) continue; const Spec&s=specs[t.id]; auto p=uniformPoly(t.R); vector<string> rec; for(size_t i=1;i<p.size();i++) rec.push_back(to_string(-p[i])); bool same=s.claims.size()==1&&s.claims[0].c==rec;
    int D=0; while((D+1)*(D+2)/2<=(int)s.terms.size()) D++; int left=s.terms.size()-D*(D+1)/2; int maxd=D+(left?1:0); const auto P=primes(2); int kmax=(maxd+1)/2; vector<vector<u64>> v1(kmax+1),v2(kmax+1); Prob Q; bool colsok=true; string cols;
    for(int k=1;k<=kmax;k++){ if(!parseName(rep(t.name,"#",to_string(k+1)),Q)) return 1; Automaton A; if(!modelOf(Q,A)||A.overflow) return 1; A=reduced(A); v1[k]=termsmod(A,maxd+2,P[0]); v2[k]=termsmod(A,maxd+2,P[1]); Verdict v=proveRecurrence(A,rec,1+(long)rec.size()); if(v.status!="PROVED") colsok=false; cols+=(k>1?",":"")+to_string(k); }
    int matched=0,cnt=0,idx=0; for(int d=1;d<=maxd;d++) for(int i=1;i<=d&&idx<(int)s.terms.size();i++,idx++){ int a=i,b=d+1-i; int k=min(a,b),n=max(a,b); string x=mulstr(s.terms[idx],Q.factor); cnt++; if(v1[k][n-1]==strmod(x,P[0])&&v2[k][n-1]==strmod(x,P[1])) matched++; }
    bool ok=same&&colsok&&matched==cnt; ofstream f(out,ios::app); ostringstream os; os<<"{\"id\":\""<<t.id<<"\",\"family\":\"sub22_rest_1\",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<matched<<",\"method\":\"uniform proof for all rows and columns, METHOD.md section 1; columns "<<cols<<" also proved one by one with the automaton\",\"claims\":[{\"claim\":0,\"order\":"<<rec.size()<<",\"from\":"<<1+rec.size()<<",\"status\":\""<<(ok?"PROVED":"UNDECIDED")<<"\",\"how\":\"characteristic polynomial of the claim equals the annihilating polynomial of METHOD.md\"}],\"status\":\""<<(ok?"PROVED":"PARTIAL")<<"\"}\n"; f<<os.str(); cout<<os.str()<<"same poly "<<same<<" cols "<<colsok<<"\n"; }
  return 0; }
static int debugOne(const char*names,const char*id){ ifstream f(names); string l; while(getline(f,l)) if(l.substr(0,7)==id){ Prob P; if(!parseName(l.substr(8),P)) return 1; auto t0=chrono::steady_clock::now(); auto el=[&](){ return chrono::duration<double>(chrono::steady_clock::now()-t0).count(); }; Automaton A; modelOf(P,A); size_t e=0; for(auto&r:A.M) e+=r.size(); cout<<id<<" raw "<<A.size()<<" edges "<<e<<" overflow "<<A.overflow<<" t="<<el()<<endl; if(A.overflow) return 0; A=reduced(A); e=0; for(auto&r:A.M) e+=r.size(); cout<<"reduced "<<A.size()<<" edges "<<e<<" t="<<el()<<endl; } return 0; }

// ------------------------------------------------------------------ the same proof as proveRecurrence/report in tm.hpp, with one reduction per row of M
// (sum of the weights of a row < 2^62, vector entries < 2^61: no overflow of 128 bits). Used for the automata where the many primes make tm.hpp slow.
static Verdict fastProve(const Automaton&A,const vector<string>&c,long N){ Verdict V; size_t d=A.size(); V.states=d; int r=c.size(); long t0=max(0L,N-r-A.n0); if(d==0){V.status="PROVED";V.how="no states: a(n)=0";return V;}
  vector<int> ptr(1,0),col; vector<u64> w; for(size_t i=0;i<d;i++){ u128 sw=0; for(auto&e:A.M[i]){ col.push_back(e.first); w.push_back(e.second); sw+=(u64)e.second; } if(sw>>62){V.status="UNDECIDED";V.how="weights too large";return V;} ptr.push_back(col.size()); }
  long T=t0+(long)d-1; // d zero defects in a row (Cayley-Hamilton), or a zero vector earlier
  auto run=[&](u64 p,long upto,long&zeroAt,long&badAt){ vector<u64> x(d),y(d),cm(r),f(d); for(int i=0;i<r;i++) cm[i]=strmod(c[i],p); for(size_t i=0;i<d;i++) f[i]=(u64)A.fin[i]%p; x=f;
    auto step=[&](){ for(size_t i=0;i<d;i++){ u128 t=0; for(int k=ptr[i];k<ptr[i+1];k++) t+=(u128)w[k]*x[col[k]]; y[i]=(u64)(t%p); } x.swap(y); };
    for(int i=0;i<r;i++){ step(); if(cm[i]) for(size_t j=0;j<d;j++) x[j]=(u64)(((u128)x[j]+(u128)(p-cm[i])*f[j])%p); }
    zeroAt=badAt=-1; for(long t=0;t<=upto;t++){ bool z=true; for(size_t i=0;i<d&&z;i++) if(x[i]) z=false; if(z){zeroAt=t;return;} if(t>=t0){ u128 s=0; for(size_t i=0;i<d;i++) if(A.start[i]) s=(s+(u128)(u64)A.start[i]*x[i])%p; if(s){badAt=t;return;} } if(t<upto) step(); } };
  long z,b; run(primes(1)[0],T,z,b); if(b>=0){V.status="FALSE";V.failsAt=b+r+A.n0;V.how="defect is not 0";V.primesUsed=1;return V;}
  long last=z>=0?max(z,t0):T;
  // bound: |entries of M^(r+t) fin - sum c_i M^(r-i+t) fin| <= g^(r+t) F + sum |c_i| g^(r-i+t) F with g = largest row sum of M, F = largest entry of fin
  long double g=1,F=1,ss=0; for(size_t i=0;i<d;i++){ long double t=0; for(int k=ptr[i];k<ptr[i+1];k++) t+=(long double)w[k]; g=max(g,t); F=max(F,(long double)A.fin[i]); ss+=(long double)A.start[i]; }
  long double lg=log2l(g),best=(r+last)*lg; for(int i=0;i<r;i++){ long double lc=strlog2(c[i]); if(lc>-1e17L) best=max(best,lc+(r-1-i+last)*lg); } long double bits=best+log2l((long double)r+1)+log2l(F)+log2l(max(1.0L,ss))+8;
  int K=max(2,(int)ceill(bits/60.99L)+1); V.primesUsed=K; const vector<u64> P=primes(K); for(int k=1;k<K;k++){ long z2,b2; run(P[k],last,z2,b2); if(b2>=0){V.status="FALSE";V.failsAt=b2+r+A.n0;V.how="defect is not 0";return V;} if(z>=0&&(z2<0||z2>last)){V.status="UNDECIDED";V.how="vanishing modulo one prime only";return V;} }
  V.status="PROVED"; V.how=z>=0?("defect vector is 0 after "+to_string(z)+" steps"):("Cayley-Hamilton: "+to_string(d)+" zero defects in a row"); return V; }
// ------------------------------------------------------------------ the same proof once more, four primes at a time in double arithmetic (all numbers are integers < 2^53, so exact).
// Primes p < 2^b with (largest row sum of M)*2^b <= 2^52. bits = proved bound for log2 of the entries, computed as in tm.hpp with the true growth.
typedef double v4 __attribute__((vector_size(32)));
static inline v4 floor4(v4 a){ for(int i=0;i<4;i++) a[i]=__builtin_floor(a[i]); return a; }
static Verdict laneProve(const Automaton&A,const vector<string>&c,long N){ Verdict V; size_t d=A.size(); V.states=d; int r=c.size(); long t0=max(0L,N-r-A.n0); if(d==0) return fastProve(A,c,N);
  vector<int> ptr(1,0),col; vector<double> w; u128 g=1; for(size_t i=0;i<d;i++){ u128 sw=0; for(auto&e:A.M[i]){ col.push_back(e.first); w.push_back((double)e.second); sw+=(u64)e.second; } g=max(g,sw); ptr.push_back(col.size()); }
  int b=52; while(b>20&&((u128)g<<b)>((u128)1<<52)) b--; if(b<24) return fastProve(A,c,N); b=min(b,45); static vector<u64> pr; { u64 x=(1ull<<b)-1; pr.clear(); while(pr.size()<4096){ if(isprime(x)) pr.push_back(x); x-=2; if(x<(1ull<<(b-1))) break; } }
  long T=t0+(long)d-1;
  auto run=[&](const u64*P,long upto,long&zeroAt,long&badAt){ vector<v4> x(d),y(d); v4 pv,inv; for(int l=0;l<4;l++){ pv[l]=(double)P[l]; inv[l]=1.0/(double)P[l]; } const v4 zero={0,0,0,0};
    for(size_t j=0;j<d;j++) for(int l=0;l<4;l++) x[j][l]=(double)((u64)A.fin[j]%P[l]);
    auto step=[&](){ for(size_t i=0;i<d;i++){ v4 t=zero; for(int k=ptr[i];k<ptr[i+1];k++) t+=w[k]*x[col[k]]; v4 q=floor4(t*inv); v4 u=t-q*pv; u=u<zero?u+pv:u; u=u>=pv?u-pv:u; y[i]=u; } x.swap(y); };
    for(int i=0;i<r;i++){ step(); for(int l=0;l<4;l++){ u64 cm=strmod(c[i],P[l]); if(cm) for(size_t j=0;j<d;j++) x[j][l]=(double)(u64)(((u128)(u64)x[j][l]+(u128)(P[l]-cm)*((u64)A.fin[j]%P[l]))%P[l]); } }
    zeroAt=badAt=-1; for(long t=0;t<=upto;t++){ bool z=true; for(size_t i=0;i<d&&z;i++) for(int l=0;l<4;l++) if(x[i][l]!=0) z=false; if(z){zeroAt=t;return;} if(t>=t0) for(int l=0;l<4;l++){ u128 s=0; for(size_t i=0;i<d;i++) if(A.start[i]) s+=(u128)((u64)A.start[i]%P[l])*(u64)x[i][l]; if(s%P[l]){badAt=t;return;} } if(t<upto) step(); } };
  long z,bad; run(&pr[0],T,z,bad); if(bad>=0){V.status="FALSE";V.failsAt=bad+r+A.n0;V.how="defect is not 0";V.primesUsed=4;return V;} long last=z>=0?max(z,t0):T;
  long double bits; { vector<long double> x(d),y(d),f(d); long ex=0; for(size_t i=0;i<d;i++) f[i]=(long double)A.fin[i]; x=f; auto step=[&](){ long double m=0; for(size_t i=0;i<d;i++){ long double t=0; for(int k=ptr[i];k<ptr[i+1];k++) t+=(long double)w[k]*x[col[k]]; y[i]=t; m=max(m,t);} x.swap(y); if(m>1e1000L){ for(auto&q:x) q=ldexpl(q,-3000); ex+=3000; } };
    auto mx=[&](){ long double m=0; for(auto q:x) m=max(m,q); return m>0?log2l(m)+(long double)ex:0.0L; }; long double best=0; for(int i=0;i<r;i++){ step(); long double lc=strlog2(c[i]); if(lc>-1e17L) for(size_t j=0;j<d;j++) if(f[j]!=0) x[j]+=expl(min((long double)11000,(log2l(f[j])+lc-(long double)ex))*logl(2.0L)); } best=mx(); for(long t=0;t<last;t++){ step(); best=max(best,mx()); } long double ss=0; for(auto q:A.start) ss+=(long double)q; bits=best+log2l(max(1.0L,ss))+8; }
  int K=max(4,(int)ceill(bits/(b-1.0L))+1); K=(K+3)/4*4; if(K>(int)pr.size()) return fastProve(A,c,N); V.primesUsed=K;
  for(int k=4;k<K;k+=4){ long z2,b2; run(&pr[k],last,z2,b2); if(b2>=0){V.status="FALSE";V.failsAt=b2+r+A.n0;V.how="defect is not 0";return V;} if(z>=0&&(z2<0||z2>last)){V.status="UNDECIDED";V.how="vanishing modulo some primes only";return V;} }
  V.status="PROVED"; V.how=(z>=0?("defect vector is 0 after "+to_string(z)+" steps"):("Cayley-Hamilton: "+to_string(d)+" zero defects in a row"))+", primes below 2^"+to_string(b); return V; }
static int fastMode(int argc,char**argv){ // -fast slice.txt slice.names out limit ids...
  auto specs=loadSpecs(argv[2]); ifstream f(argv[3]); string l; map<string,string> nm; while(getline(f,l)) nm[l.substr(0,7)]=l.substr(8);
  for(int a=6;a<argc;a++){ pid_t pid=fork(); if(pid){ int st; waitpid(pid,&st,0); if(st) cout<<argv[a]<<" status "<<st<<endl; continue; } { rlimit rl{(rlim_t)atoi(argv[5]),(rlim_t)atoi(argv[5])}; setrlimit(RLIMIT_CPU,&rl); rlimit rm{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&rm); } Prob P; string id=argv[a]; /* limit in CPU seconds */ if(!specs.count(id)||!parseName(nm[id],P)) _exit(2); Spec s=scale(specs[id],P.factor); Automaton A; if(!modelOf(P,A)||A.overflow) _exit(3); size_t raw=A.size(); A=reduced(A);
    long upto=s.offset+(long)s.terms.size()-A.n0; const auto Q=primes(2); auto t1=termsmod(A,upto,Q[0]),t2=termsmod(A,upto,Q[1]); int cnt=0,ok=0; for(size_t i=0;i<s.terms.size();i++){ long j=s.offset+(long)i-A.n0; if(j<0) continue; cnt++; ok+=t1[j]==strmod(s.terms[i],Q[0])&&t2[j]==strmod(s.terms[i],Q[1]); }
    ostringstream os; os<<"{\"id\":\""<<id<<"\",\"family\":\"sub22_rest_1\",\"states_raw\":"<<raw<<",\"states\":"<<A.size()<<",\"terms_checked\":"<<cnt<<",\"terms_matched\":"<<ok; if(ok!=cnt||cnt<4){ os<<",\"status\":\"MODEL_MISMATCH\"}\n"; cout<<os.str(); _exit(4); }
    bool all=true; os<<",\"claims\":["; for(size_t k=0;k<s.claims.size();k++){ auto&c=s.claims[k]; long r=c.c.size(); if(c.N<A.n0+r||!c.vals.empty()) _exit(5); Verdict v=laneProve(A,c.c,c.N); all&=v.status=="PROVED"; os<<(k?",":"")<<"{\"claim\":"<<k<<",\"order\":"<<r<<",\"from\":"<<c.N<<",\"status\":\""<<v.status<<"\",\"how\":\""<<v.how<<"\",\"primes\":"<<v.primesUsed; if(v.failsAt>=0) os<<",\"fails_at\":"<<v.failsAt; os<<"}"; }
    os<<"],\"status\":\""<<(all?"PROVED":"PARTIAL")<<"\"}\n"; ofstream(argv[4],ios::app)<<os.str(); cout<<os.str()<<flush; _exit(0); } return 0; }

int main(int argc,char**argv){
  if(argc==2&&string(argv[1])=="-names"){ string l; int y=0,n=0; while(getline(cin,l)){ auto t=l.find('\t'); Prob P; if(parseName(l.substr(t+1),P)) y++; else { n++; cout<<l<<"\n"; } } cerr<<y<<" understood, "<<n<<" not\n"; return 0; }
  if(argc==4&&string(argv[1])=="-tables") return tables(argv[2],argv[3]);
  if(argc>6&&string(argv[1])=="-fast") return fastMode(argc,argv);
  if(argc==4&&string(argv[1])=="-debug") return debugOne(argv[2],argv[3]);
  auto specs=loadSpecs(argc>1?argv[1]:"/dev/null");
  // the engine's report() needs the scaled terms, so runAll gets a copy of the specs file in which "1/c the number of" is multiplied out
  if(argc>=6){ map<string,string> nm; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); nm[l.substr(0,t)]=l.substr(t+1); } }
    static string tmp=(filesystem::temp_directory_path()/"scaled_").string()+to_string(getpid())+".txt"; { ofstream f(tmp); for(auto&x:specs){ Prob P; if(!nm.count(x.first)||!parseName(nm[x.first],P)) continue; Spec s=scale(x.second,P.factor); f<<s.id<<'|'<<s.offset<<'|'; for(size_t i=0;i<s.terms.size();i++) f<<(i?",":"")<<s.terms[i]; f<<'|'; for(size_t i=0;i<s.claims.size();i++){ auto&c=s.claims[i]; f<<(i?";":"")<<c.N<<':'; for(size_t j=0;j<c.c.size();j++) f<<(j?",":"")<<c.c[j]; if(!c.vals.empty()){ f<<'@'; for(size_t j=0;j<c.vals.size();j++) f<<(j?",":"")<<c.vals[j].first<<'='<<c.vals[j].second; } } f<<"\n"; } }
    argv[1]=(char*)tmp.c_str(); int rc=runAll(argc,argv,"sub22_rest_1",[](const Spec&,const string&name,Automaton&A)->bool{ Prob P; if(!parseName(name,P)) return false; return modelOf(P,A); }); unlink(tmp.c_str()); return rc; }
  return runAll(argc,argv,"sub22_rest_1",[](const Spec&,const string&,Automaton&){return false;}); }
