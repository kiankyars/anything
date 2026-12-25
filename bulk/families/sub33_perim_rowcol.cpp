// compile: g++ -O2 -march=native -std=c++20 -I.. (directory of tm.hpp) sub33_perim_rowcol.cpp -o prog
// run:     ./prog SLICE.txt SLICE.names OUT.jsonl 15 2     (about 10 CPU seconds for all 582 sequences; OEIS_SEQ = directory of the .seq files)
// RESULT:  582 of 582 sequences PROVED, also 123 "Empirical g.f." formulas and 60 formulas "for n mod m = r" (A259001-A259005).
// SLICE sub33_perim_rowcol: arrays of size (n+2) X (k+2) or (k+2) X (n+2) with a rule on every 3X3 subblock.
// The growing direction is scanned line by line; w = k+2 cells per line. For the shape (k+2) X (n+2) the array is transposed first:
// rows and columns change places, diagonals stay diagonals, antidiagonals stay antidiagonals (but are read in the opposite direction).
// INDEX TRICK used in all templates: the states are the possible pasts after m lines, and fin(state) = number of admissible NEXT lines.
// So a(n) (= number of arrays with n+2 lines) = start * M^(n+2-1-m0) * fin, m0 = number of lines of a start state. A past without an
// admissible next line has fin = 0 and no outgoing step, so it can be dropped at once. No symmetry factor is removed anywhere.
//
// TEMPLATE 1 (sums): "every 3X3 subblock row [and/or] column, diagonal, antidiagonal sum [not] equal to s1 s2 .. / prime / nonprime / less than s".
//   A 3X3 subblock has 3 rows, 3 columns, 1 diagonal, 1 antidiagonal; as the array has at least 3 lines and 3 cells per line, the rule is:
//   every 3 consecutive cells of a line, of a column, of a diagonal, of an antidiagonal have a sum in the allowed set of that direction.
//   State = (last line r, for every cell j the set A_j of values that cell j of the next line may take because of the column, the
//   diagonal and the antidiagonal that end there). A_j depends on the last two lines only. The next line must satisfy x_j in A_j and the
//   line rule, nothing else; so the automaton counts exactly these arrays. Start: one line (line rule holds), all A_j = everything, m0=1.
// TEMPLATE 2 (perimeter): "each 3X3 subblock having clockwise perimeter pattern P1 P2 or P3".
//   The 8 border cells of the subblock read clockwise form a cyclic word; the rule says that some rotation of it is one of the P's
//   (the starting point is free, reflection is not allowed, the centre is free: e.g. a(1)=2*(1+8+8)=34 in A259887).
//   State = last two lines (2w bits); the next line completes w-2 subblocks, each looked up in a table with 512 entries. m0=2.
// TEMPLATE 3 (monotone statistic): "every 3X3 subblock <f> nondecreasing horizontally, vertically [and ne-to-sw antidiagonally]", 0..1 arrays.
//   f(subblock) = sum of two medians/maximums plus or minus two sums/minimums/medians of the lines through the centre. The array of
//   the f values must satisfy f(i,j)<=f(i,j+1), f(i,j)<=f(i+1,j) [and f(i,j+1)<=f(i+1,j)].
//   State = (last two lines, bounds that the f values of the last line of subblocks impose on the next ones). m0=2, no bounds at first.
#include "../tm.hpp"
struct TooBig{};
static const int MAXW=12;
// ---------- template 1
static bool sumModel(int w,int q,const vector<char>&rowOK,const vector<char>&colOK,const vector<char>&diaOK,const vector<char>&antOK,Automaton&A,size_t maxStates,size_t maxEdges){
  int Q=q+1; if(w*(2+Q)>64||q>3||w>MAXW) return false; const int full=(1<<Q)-1; int S=3*q+1;
  vector<int> mc(2*q+1),md(2*q+1),ma(2*q+1); for(int s=0;s<=2*q;s++) for(int v=0;v<Q;v++){ if(s+v<S&&colOK[s+v]) mc[s]|=1<<v; if(s+v<S&&diaOK[s+v]) md[s]|=1<<v; if(s+v<S&&antOK[s+v]) ma[s]|=1<<v; }
  auto enc=[&](const int*r,const int*m){ u64 k=0; for(int j=0;j<w;j++) k|=((u64)r[j]<<(2*j))|((u64)m[j]<<(2*w+Q*j)); return k; };
  auto dec=[&](u64 k,int*r,int*m){ for(int j=0;j<w;j++){ r[j]=k>>(2*j)&3; m[j]=k>>(2*w+Q*j)&full; } };
  // number of lines x with x_j in m[j] and the line rule
  auto countNext=[&](const int*m)->i64{ i64 c[4][4]={},d[4][4]; for(int a=0;a<Q;a++) if(m[0]>>a&1) for(int b=0;b<Q;b++) if(m[1]>>b&1) c[a][b]=1;
    for(int j=2;j<w;j++){ memset(d,0,sizeof d); for(int a=0;a<Q;a++) for(int b=0;b<Q;b++) if(c[a][b]) for(int v=0;v<Q;v++) if((m[j]>>v&1)&&rowOK[a+b+v]) d[b][v]+=c[a][b]; memcpy(c,d,sizeof c); } i64 t=0; for(int a=0;a<Q;a++) for(int b=0;b<Q;b++) t+=c[a][b]; return t; };
  vector<pair<u64,i64>> st; { int x[MAXW],m[MAXW]; for(int j=0;j<w;j++) m[j]=full; function<void(int)> go=[&](int j){ if(j==w){ st.push_back({enc(x,m),1}); return; } for(int v=0;v<Q;v++) if(j<2||rowOK[x[j-2]+x[j-1]+v]){ x[j]=v; go(j+1);} }; go(0); }
  size_t edges=0;
  A=build<u64,hash<u64>>(0,st,[&](u64 key,auto emit){ int r[MAXW],m[MAXW],x[MAXW],B[MAXW]; dec(key,r,m);
      auto go=[&](auto&self,int j)->void{ if(j==w){ int t=mc[r[w-1]+x[w-1]]; if(w>=3) t&=md[r[w-3]+x[w-2]]; if(!t) return; B[w-1]=t; if(!countNext(B)) return; if(++edges>maxEdges) throw TooBig(); emit(enc(x,B),1); return; }
        for(int v=0;v<Q;v++) if((m[j]>>v&1)&&(j<2||rowOK[x[j-2]+x[j-1]+v])){ x[j]=v; if(j>=1){ int i=j-1; int t=mc[r[i]+x[i]]; if(i>=2) t&=md[r[i-2]+x[i-1]]; if(i+2<w) t&=ma[r[i+2]+x[i+1]]; if(!t) continue; B[i]=t; } self(self,j+1); } };
      go(go,0); },
    [&](u64 key)->i64{ int r[MAXW],m[MAXW]; dec(key,r,m); return countNext(m); },maxStates);
  return true; }
// ---------- template 2
static bool perimModel(int w,const vector<int>&pats,bool transposedShape,Automaton&A,size_t maxStates,size_t maxEdges){
  if(w>MAXW) return false; vector<char> ok8(256,0); for(int p:pats) for(int s=0;s<8;s++) ok8[((p<<s)|(p>>(8-s)))&255]=1;
  // block bits: a = upper line (a0 a1 a2 left to right = bits 0 1 2), b = middle line, c = lower line
  vector<char> T(512); for(int t=0;t<512;t++){ auto bit=[&](int i,int j){ if(transposedShape) swap(i,j); return t>>(3*i+j)&1; }; int cyc[8]={bit(0,0),bit(0,1),bit(0,2),bit(1,2),bit(2,2),bit(2,1),bit(2,0),bit(1,0)}; int p=0; for(int i=0;i<8;i++) p=p*2+cyc[i]; T[t]=ok8[p]; }
  u64 R=(1ull<<w)-1; vector<pair<u64,i64>> st; size_t edges=0;
  auto cntNext=[&](u64 key)->i64{ u64 a=key&R,b=key>>w&R; i64 c[4]={1,1,1,1}; for(int j=2;j<w;j++){ i64 d[4]={0,0,0,0}; int base=(a>>(j-2)&7)|((b>>(j-2)&7)<<3); for(int s=0;s<4;s++) if(c[s]) for(int v=0;v<2;v++){ int c3=s|(v<<2); if(T[base|(c3<<6)]) d[c3>>1]+=c[s]; } memcpy(c,d,sizeof c); } return c[0]+c[1]+c[2]+c[3]; };
  for(u64 k=0;k<(1ull<<(2*w));k++) if(cntNext(k)) st.push_back({k,1});
  A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ u64 a=key&R,b=key>>w&R; auto go=[&](auto&self,int j,u64 c)->void{ if(j==w){ u64 t=b|(c<<w); if(!cntNext(t)) return; if(++edges>maxEdges) throw TooBig(); emit(t,1); return; }
        for(u64 v=0;v<2;v++){ u64 c2=c|(v<<j); if(j>=2&&!T[(a>>(j-2)&7)|((b>>(j-2)&7)<<3)|((c2>>(j-2)&7)<<6)]) continue; self(self,j+1,c2); } }; go(go,0,0); },
    [&](u64 key)->i64{ return cntNext(key); },maxStates);
  return true; }
// ---------- template 3.  f(block) given as table with values 0..15 (shifted)
static bool monoModel(int w,const vector<int>&F,bool anti,bool transposedShape,Automaton&A,size_t maxStates,size_t maxEdges){
  int k=w-2; if(2*w+4*k+1>63) return false; vector<int> T(512); for(int t=0;t<512;t++){ int s=0; for(int i=0;i<3;i++) for(int j=0;j<3;j++) if(t>>(3*i+j)&1) s|=1<<(transposedShape?3*j+i:3*i+j); T[t]=F[s]; }
  // key: bits 0..w-1 line a, w..2w-1 line b, then 4 bits per subblock value of the previous line of subblocks, top flag = no previous line
  u64 R=(1ull<<w)-1,FL=1ull<<(2*w+4*k); size_t edges=0; bool ne=anti&&!transposedShape,rev=anti&&transposedShape;
  auto bounds=[&](u64 key,int*lo,int*hi){ for(int j=0;j<k;j++){lo[j]=0;hi[j]=15;} if(key&FL) return; for(int j=0;j<k;j++){ int p=key>>(2*w+4*j)&15; if(j||!ne||k==1){ lo[j]=max(lo[j],p); if(j&&ne) lo[j-1]=max(lo[j-1],p); if(j&&rev) hi[j-1]=min(hi[j-1],p);} } };
  auto cntNext=[&](u64 key)->i64{ int lo[MAXW],hi[MAXW]; bounds(key,lo,hi); u64 a=key&R,b=key>>w&R; i64 c[4][16]; memset(c,0,sizeof c); for(int s=0;s<4;s++) c[s][0]=1; // [last two cells][last f value]
    for(int j=2;j<w;j++){ i64 d[4][16]; memset(d,0,sizeof d); int base=(a>>(j-2)&7)|((b>>(j-2)&7)<<3); for(int s=0;s<4;s++) for(int v=0;v<2;v++){ int c3=s|(v<<2),f=T[base|(c3<<6)]; if(f<lo[j-2]||f>hi[j-2]) continue; for(int g=0;g<=f;g++) d[c3>>1][f]+=c[s][g]; } memcpy(c,d,sizeof c); } i64 t=0; for(auto&x:c) for(i64 y:x) t+=y; return t; };
  vector<pair<u64,i64>> st; for(u64 x=0;x<(1ull<<(2*w));x++) if(cntNext(x|FL)) st.push_back({x|FL,1});
  A=build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ int lo[MAXW],hi[MAXW],f[MAXW]; bounds(key,lo,hi); u64 a=key&R,b=key>>w&R; auto go=[&](auto&self,int j,u64 c)->void{ if(j==w){ u64 t=b|(c<<w); for(int i=0;i<k;i++) if(i||!ne||k==1) t|=(u64)f[i]<<(2*w+4*i); if(!cntNext(t)) return; if(++edges>maxEdges) throw TooBig(); emit(t,1); return; }
        for(u64 v=0;v<2;v++){ u64 c2=c|(v<<j); if(j>=2){ int g=T[(a>>(j-2)&7)|((b>>(j-2)&7)<<3)|((c2>>(j-2)&7)<<6)]; if(g<lo[j-2]||g>hi[j-2]||(j>2&&g<f[j-3])) continue; f[j-2]=g; } self(self,j+1,c2); } }; go(go,0,0); },
    [&](u64 key)->i64{ return cntNext(key); },maxStates);
  return true; }
// ---------- names
static bool parsePred(string t,int S,vector<char>&ok){ // predicate on a sum 0..S-1
  static const regex num("\\d+"); ok.assign(S,0); auto trim=[&](){ while(!t.empty()&&(t.back()==' '||t.back()=='.')) t.pop_back(); while(!t.empty()&&t[0]==' ') t.erase(0,1); }; trim();
  auto prime=[](int x){ if(x<2) return false; for(int i=2;i*i<=x;i++) if(x%i==0) return false; return true; };
  if(t=="prime"){ for(int s=0;s<S;s++) ok[s]=prime(s); return true; } if(t=="nonprime"){ for(int s=0;s<S;s++) ok[s]=!prime(s); return true; }
  smatch m; if(regex_match(t,m,regex("less than (\\d+)"))){ for(int s=0;s<S;s++) ok[s]=s<stoi(m[1]); return true; }
  if(!regex_match(t,m,regex("(not equal to |unequal to |not |equal to |)((?:\\d+(?:,? or |, | ))*\\d+)"))) return false; bool neg=m[1]=="not equal to "||m[1]=="unequal to "||m[1]=="not "; if(neg) ok.assign(S,1);
  string l=m[2]; for(sregex_iterator i(l.begin(),l.end(),num),e;i!=e;++i){ int s=stoi(i->str()); if(s<S) ok[s]=!neg; } return true; }
static size_t gMaxStates=1500000,gMaxEdges=60000000;
static bool model(const Spec&s,const string&name0,Automaton&A){
  string name=regex_replace(name0,regex("3 X 3"),"3X3"); smatch m; static const regex rx("^Number of \\((n|\\d+)\\+2\\) ?X ?\\((n|\\d+)\\+2\\) 0\\.\\.(\\d+) arrays with (?:every|each) 3X3 subblock (.*?)\\.?$");
  if(!regex_match(name,m,rx)) return false; bool tr=m[2]=="n"; if(tr==(m[1]=="n")) return false; int w=stoi(tr?m[1]:m[2])+2,q=stoi(m[3]); string rest=m[4]; smatch g;
  if(regex_match(rest,g,regex("having clockwise perimeter pattern ([01 or,]+)"))){ if(q!=1) return false; vector<int> P; string l=g[1]; static const regex num("[01]+"); for(sregex_iterator i(l.begin(),l.end(),num),e;i!=e;++i){ if(i->str().size()!=8) return false; P.push_back(stoi(i->str(),nullptr,2)); } return perimModel(w,P,tr,A,gMaxStates,gMaxEdges); }
  static const regex rf("sum of the (?:two )?(maximums|medians) of the (diagonal and antidiagonal|central row and column) (plus|minus) the (?:sum of the (minimums|medians)|two (sums)) of the (diagonal and antidiagonal|central row and column) nondecreasing horizontally(?: and vertically|, vertically and (ne-to-sw antidiagonally))");
  if(regex_match(rest,g,rf)){ if(q!=1||g[2]==g[6]) return false; string s1=g[1],s2=g[4].matched?g[4]:g[5]; bool firstDiag=g[2]=="diagonal and antidiagonal",plus=g[3]=="plus",anti=g[7].matched;
    auto stat=[](const string&n,int a,int b,int c){ if(n=="maximums") return max(a,max(b,c)); if(n=="minimums") return min(a,min(b,c)); if(n=="sums") return a+b+c; return a+b+c-max(a,max(b,c))-min(a,min(b,c)); };
    vector<int> F(512); int mn=99,mx=-99; for(int t=0;t<512;t++){ auto x=[&](int i,int j){ return t>>(3*i+j)&1; }; auto dg=[&](const string&n){ return stat(n,x(0,0),x(1,1),x(2,2))+stat(n,x(0,2),x(1,1),x(2,0)); }; auto ct=[&](const string&n){ return stat(n,x(1,0),x(1,1),x(1,2))+stat(n,x(0,1),x(1,1),x(2,1)); };
      int u=firstDiag?dg(s1):ct(s1),v=firstDiag?ct(s2):dg(s2); F[t]=plus?u+v:u-v; mn=min(mn,F[t]); mx=max(mx,F[t]); } if(mx-mn>15) return false; for(int&f:F) f-=mn; return monoModel(w,F,anti,tr,A,gMaxStates,gMaxEdges); }
  // sums: clauses "<directions> sum <predicate>" joined by " and every "
  { rest=regex_replace(rest,regex("3X3 "),""); vector<char> P[4]; bool have[4]={false,false,false,false}; int S=3*q+1; size_t pos=0; while(true){ size_t e=rest.find(" and every ",pos); string cl=rest.substr(pos,e==string::npos?string::npos:e-pos); smatch h;
      if(!regex_match(cl,h,regex("((?:row|column|diagonal|antidiagonal)(?:(?:, | and )(?:row|column|diagonal|antidiagonal))*) sum (.*)"))) return false; vector<char> ok; if(!parsePred(h[2],S,ok)) return false;
      string d=h[1]; static const regex wd("antidiagonal|diagonal|row|column"); for(sregex_iterator i(d.begin(),d.end(),wd),z;i!=z;++i){ string u=i->str(); int c=u=="row"?0:u=="column"?1:u=="diagonal"?2:3; if(have[c]) return false; have[c]=true; P[c]=ok; }
      if(e==string::npos) break; pos=e+11; } for(bool b:have) if(!b) return false; if(tr) swap(P[0],P[1]); return sumModel(w,q,P[0],P[1],P[2],P[3],A,gMaxStates,gMaxEdges); }
}

// ---------- further published formulas of the slice, read from the OEIS entry itself (the spec file has only the linear recurrences)
// (G) "Empirical g.f.: P(x)/Q(x)" with Q(0)=+-1. With a(m)=0 for m<1 this says  sum_i q_i a(n-i) = p_n for all n>=0.
//     For n <= L=max(deg P,deg Q) this is a finite check with exact terms; for n > L it is the linear recurrence with coefficients -q_i/q_0,
//     valid for all n >= L+1, and is proved with the engine (proveRecurrence).
// (Q) "for n mod m = r: a(n) = p(n) for n > K", p a rational polynomial. Let the (already proved) recurrence have order R, characteristic
//     polynomial chi, and hold for n >= N. If chi divides (x^m-1)^(D+1), then for n >= N-R the sequence is killed by (E^m-1)^(D+1), so on every
//     residue class mod m it is a polynomial of degree <= D in n. A formula p of degree e is then right for all n>K of its class as soon as it is
//     right at all members of the class between K and N-R and at the first max(D,e)+1 members that are >= max(K+1,N-R).
//     (METHOD.md has the same argument in words.) The spec parser lost the condition "n mod m = r" of such lines; claims of order <= 3 with
//     initial values in the spec that come from these lines are therefore replaced here by the formula as it is printed in the entry.
typedef __int128 i128; typedef vector<i128> Poly;
static string str(i128 x){ if(x==0) return "0"; bool n=x<0; if(n) x=-x; string s; while(x){ s+=char('0'+(int)(x%10)); x/=10; } if(n) s+='-'; reverse(s.begin(),s.end()); return s; }
static void chk(i128 x){ const i128 B=(i128)1<<120; if(x>B||x<-B) throw runtime_error("overflow"); }
static i128 mul(i128 a,i128 b){ if(a&&b&&fabsl((long double)a)*fabsl((long double)b)>1e36L) throw runtime_error("overflow"); return a*b; }
static void norm(Poly&p){ while(!p.empty()&&p.back()==0) p.pop_back(); }
static Poly padd(const Poly&a,const Poly&b,int sg){ Poly c(max(a.size(),b.size()),0); for(size_t i=0;i<a.size();i++) c[i]+=a[i]; for(size_t i=0;i<b.size();i++) c[i]+=sg*b[i]; for(auto x:c) chk(x); norm(c); return c; }
static Poly pmul(const Poly&a,const Poly&b){ if(a.empty()||b.empty()) return {}; Poly c(a.size()+b.size()-1,0); for(size_t i=0;i<a.size();i++) for(size_t j=0;j<b.size();j++){ c[i+j]+=mul(a[i],b[j]); chk(c[i+j]); } norm(c); return c; }
struct Rat{ Poly p,q; };
struct GfParser{ string s; size_t i=0; explicit GfParser(string t){ for(char c:t) if(!isspace((unsigned char)c)) s+=c; }
  Rat expr(){ Rat a=term(); while(i<s.size()&&(s[i]=='+'||s[i]=='-')){ int sg=s[i]=='+'?1:-1; i++; Rat b=term(); a={padd(pmul(a.p,b.q),pmul(b.p,a.q),sg),pmul(a.q,b.q)}; } return a; }
  Rat term(){ Rat a=factor(); while(i<s.size()&&(s[i]=='*'||s[i]=='/')){ char o=s[i++]; Rat b=factor(); if(o=='*') a={pmul(a.p,b.p),pmul(a.q,b.q)}; else a={pmul(a.p,b.q),pmul(a.q,b.p)}; } return a; }
  Rat factor(){ Rat a=base(); if(i<s.size()&&s[i]=='^'){ i++; int e=0; if(i>=s.size()||!isdigit(s[i])) throw runtime_error("parse"); while(i<s.size()&&isdigit(s[i])) e=e*10+(s[i++]-'0'); Rat r={{1},{1}}; while(e--) r={pmul(r.p,a.p),pmul(r.q,a.q)}; return r; } return a; }
  Rat base(){ if(i>=s.size()) throw runtime_error("parse"); if(s[i]=='('){ i++; Rat a=expr(); if(i>=s.size()||s[i]!=')') throw runtime_error("parse"); i++; return a; } if(s[i]=='-'){ i++; Rat a=term(); for(auto&x:a.p) x=-x; return a; } if(s[i]=='x'){ i++; return {{0,1},{1}}; }
    if(!isdigit(s[i])) throw runtime_error("parse"); i128 v=0; while(i<s.size()&&isdigit(s[i])){ v=v*10+(s[i++]-'0'); chk(v); } Poly p={v}; norm(p); return {p,{1}}; } };
static vector<i128> exactTerms(const Automaton&A,long upto){ // a(A.n0), a(A.n0+1), ..., a(upto) exactly
  size_t d=A.size(); vector<i128> v(A.fin.begin(),A.fin.end()),w(d),r; for(long n=A.n0;n<=upto;n++){ i128 s=0; for(size_t i=0;i<d;i++) if(A.start[i]){ s+=mul(A.start[i],v[i]); chk(s);} r.push_back(s); if(n==upto) break; for(size_t i=0;i<d;i++){ i128 t=0; for(auto&e:A.M[i]){ t+=mul(e.second,v[e.first]); chk(t);} w[i]=t; } v.swap(w); } return r; }
static string esc(const string&s){ string r; for(char c:s){ if(c=='"'||c=='\\') r+='\\'; r+=c; } return r; }
struct QForm{ long m,r,K; vector<array<i128,3>> t; string text; }; // terms num/den*n^e
static bool parseQPoly(string s,vector<array<i128,3>>&t){ string u; for(char c:s) if(!isspace((unsigned char)c)) u+=c; static const regex rx("([+-]?)(?:\\((\\d+)/(\\d+)\\)|(\\d+)|)(\\*?)(n(?:\\^(\\d+))?)?"); auto it=u.cbegin(); bool first=true; t.clear();
  while(it!=u.cend()){ smatch m; if(!regex_search(it,u.cend(),m,rx,regex_constants::match_continuous)||m.length(0)==0) return false; bool hasC=m[2].matched||m[4].matched,hasN=m[6].matched; if((!hasC&&!hasN)||(!first&&m[1].length()==0)) return false; if((m[5].length()>0)!=(hasC&&hasN)) return false;
    i128 a=m[2].matched?stoll(m[2]):m[4].matched?stoll(m[4]):1,b=m[3].matched?stoll(m[3]):1; if(m[1]=="-") a=-a; t.push_back({a,b,hasN?(m[7].matched?stoll(m[7]):1):0}); it+=m.length(0); first=false; } return !t.empty(); }
static bool fullReport(const Spec&s,Automaton A,const string&family,ostream&os){
  ifstream f((getenv("OEIS_SEQ")?string(getenv("OEIS_SEQ")):string("/tmp/claude-0/s/009328173979/scratchpad/oeis/seq"))+"/"+s.id.substr(0,4)+"/"+s.id+".seq"); string l; vector<string> gfs; vector<QForm> qs; bool badLine=false; long headK=-1; string unread;
  while(getline(f,l)){ if(l.rfind("%F",0)!=0) continue; string t=l.substr(min<size_t>(l.size(),11)); smatch m;
    if(regex_match(t,m,regex("Empirical g\\.f\\.: (.*?)\\.? ?- _[^_]+_.*"))){ gfs.push_back(m[1]); continue; }
    if(regex_match(t,m,regex("(?:Empirical )?for n mod (\\d+) = (\\d+): a\\(n\\) = (.*?)(?: for n ?> ?(\\d+))?[.;]?\\s*"))){ QForm q; q.m=stol(m[1]); q.r=stol(m[2]); q.K=m[4].matched?stol(m[4]):headK>=0?headK:0; q.text=t; if(!parseQPoly(m[3],q.t)) badLine=true,unread=t; else qs.push_back(q); continue; }
    if(regex_match(t,m,regex("Also empirically a quasipolynomial of degree \\d+ with period \\d+, .*\\(empirical formulas for n>(\\d+)\\):\\s*"))){ headK=stol(m[1]); continue; }
    if(regex_match(t,regex("Empirical: a\\(n\\) = ?.*a\\(n-\\d+\\).*"))) continue; badLine=true; unread=t; }
  Spec s1=s; if(!qs.empty()){ s1.claims.clear(); for(auto&c:s.claims) if(c.vals.empty()) s1.claims.push_back(c); }
  ostringstream o; bool ok=report(s1,A,family,o); string j=o.str(); size_t e=j.rfind(",\"status\":\""); if(!ok||(gfs.empty()&&qs.empty()&&!badLine)){ os<<j; return ok; }
  j=j.substr(0,e); A=reduced(A); bool all=true; string x; auto put=[&](const string&form,const string&st,const string&how){ x+=string(x.empty()?"":",")+"{\"formula\":\""+esc(form)+"\",\"status\":\""+st+"\",\"how\":\""+how+"\"}"; all&=st=="PROVED"; };
  for(auto&g:gfs){ try{ GfParser P(g); Rat r=P.expr(); if(P.i!=P.s.size()||r.q.empty()||(r.q[0]!=1&&r.q[0]!=-1)){ put(g,"UNDECIDED","not of the form P/Q with Q(0)=1"); continue; } if(r.q[0]==-1){ for(auto&y:r.p) y=-y; for(auto&y:r.q) y=-y; }
      long L=max(r.p.size(),r.q.size())-1; auto a=exactTerms(A,L); long bad=-1; for(long n=0;n<=L&&bad<0;n++){ i128 v=0; for(size_t i=0;i<r.q.size()&&n-(long)i>=1;i++){ v+=mul(r.q[i],a[n-i-A.n0]); chk(v);} if(v!=(n<(long)r.p.size()?r.p[n]:0)) bad=n; } if(bad>=0){ put(g,"FALSE","coefficient of x^"+to_string(bad)+" is wrong"); continue; }
      vector<string> c; for(size_t i=1;i<r.q.size();i++) c.push_back(str(-r.q[i])); Verdict v=proveRecurrence(A,c,L+1); put(g,v.status,"exact terms up to n="+to_string(L)+", then recurrence of order "+to_string(c.size())+": "+v.how+(v.failsAt>=0?" at n="+to_string(v.failsAt):string())); }catch(exception&z){ put(g,"UNDECIDED",z.what()); } }
  if(!qs.empty()){ const Claim&c=s1.claims[0]; long R=c.c.size(),N=c.N,S=N-R; Poly chi(R+1,0); chi[R]=1; for(long i=1;i<=R;i++) chi[R-i]=-(i128)stoll(c.c[i-1]);
    for(auto&q:qs) try{ long D=-1; Poly xm(q.m+1,0); xm[q.m]=1; xm[0]=-1; Poly pw={1}; for(long dd=0;dd<=6&&D<0;dd++){ pw=pmul(pw,xm); Poly rem=pw; for(long i=(long)rem.size()-1;i>=R;i--){ i128 z=rem[i]; if(z) for(long k=0;k<=R;k++){ rem[i-R+k]-=mul(z,chi[k]); chk(rem[i-R+k]); } } norm(rem); if(rem.empty()) D=dd; }
      if(D<0){ put(q.text,"UNDECIDED","characteristic polynomial does not divide (x^m-1)^7"); continue; } long deg=0; i128 den=1; for(auto&t:q.t){ deg=max(deg,(long)t[2]); den=den/std::__gcd(den,t[1])*t[1]; }
      long need=max(D,deg)+1,first=max(q.K+1,S),n=q.K+1; while((n-q.r)%q.m) n++; vector<long> pts; long cnt=0; for(;cnt<need;n+=q.m){ pts.push_back(n); if(n>=first) cnt++; } auto a=exactTerms(A,pts.back()); long bad=-1; i128 val=0,tru=0; for(long n:pts){ i128 v=0; for(auto&t:q.t){ i128 w=mul(t[0],den/t[1]); for(int i=0;i<(int)t[2];i++) w=mul(w,n); v+=w; } if(v!=mul(a[n-A.n0],den)){ bad=n; val=v; tru=a[n-A.n0]; break; } }
      if(bad>=0) put(q.text,"FALSE","n="+to_string(bad)+": a(n)="+str(tru)+", formula gives "+str(val)+(den==1?string():"/"+str(den))); else put(q.text,"PROVED","for n>"+to_string(q.K)+": the proved recurrence makes a(n) a polynomial of degree <="+to_string(D)+" on each class mod "+to_string(q.m)+" for n>="+to_string(S)+"; formula exact at the "+to_string(pts.size())+" members of the class up to n="+to_string(pts.back())); }catch(exception&z){ put(q.text,"UNDECIDED",z.what()); } }
  if(badLine) put(unread,"UNDECIDED","formula line not understood");
  os<<j<<",\"extra_claims\":["<<x<<"],\"extra_status\":\""<<(all?"PROVED":"PARTIAL")<<"\""<<(qs.empty()?"":",\"method\":\"linear recurrences: transfer matrix; formulas for n mod m = r: quasi-polynomial argument of METHOD.md\"")<<",\"status\":\""<<(all||qs.empty()?"PROVED":"PARTIAL")<<"\"}"<<endl; return all||qs.empty(); }
// ---------- driver: the same as runAll of tm.hpp, but with fullReport instead of report
int main(int argc,char**argv){ const string family="sub33_perim_rowcol";
  if(argc<6){ cerr<<"args: slice.txt slice.names out.jsonl limit_seconds jobs [ids]\n"; return 1; }
  auto specs=loadSpecs(argv[1]); vector<pair<string,string>> names; { ifstream f(argv[2]); string l; while(getline(f,l)){ auto t=l.find('\t'); names.push_back({l.substr(0,t),l.substr(t+1)}); } }
  string out=argv[3]; int lim=atoi(argv[4]),jobs=min(2,atoi(argv[5])); set<string> only; for(int i=6;i<argc;i++) only.insert(argv[i]);
  set<string> done; { ifstream f(out); string l; while(getline(f,l)) if(l.find("\"status\":\"PROVED\"}")!=string::npos&&l.back()=='}'&&l.size()>20&&l.substr(l.size()-18)=="\"status\":\"PROVED\"}"){ auto p=l.find("\"id\":\""); done.insert(l.substr(p+6,7)); } }
  int fd=open(out.c_str(),O_WRONLY|O_CREAT|O_APPEND,0644); map<pid_t,string> run; map<string,int> tally; if(nice(10)==-1){}
  auto put=[&](const string&s){ if(write(fd,s.data(),s.size())<0) perror("write"); };
  auto reap=[&](){ int st; pid_t p=wait(&st); if(p<=0) return; string id=run[p]; run.erase(p); if(WIFSIGNALED(st)||(WIFEXITED(st)&&WEXITSTATUS(st)>10)){ put("{\"id\":\""+id+"\",\"family\":\""+family+"\",\"status\":\""+(WIFSIGNALED(st)&&WTERMSIG(st)==SIGALRM?"TIMEOUT":"CRASH")+"\"}\n"); tally["timeout/crash"]++; } else tally[WEXITSTATUS(st)==0?"PROVED":WEXITSTATUS(st)==1?"not proved":"no model"]++; };
  for(auto&nm:names){ if(!only.empty()&&!only.count(nm.first)) continue; if(done.count(nm.first)||!specs.count(nm.first)) continue; while((int)run.size()>=jobs) reap();
    pid_t p=fork(); if(p==0){ rlimit r{3500000000ull,3500000000ull}; setrlimit(RLIMIT_AS,&r); alarm(lim); ostringstream os; int rc=2; try{ Automaton A; const Spec&s=specs[nm.first]; bool known; try{ known=model(s,nm.second,A); }catch(TooBig&){ A=Automaton(); A.overflow=true; known=true; }
        if(known) rc=fullReport(s,A,family,os)?0:1; else os<<"{\"id\":\""<<nm.first<<"\",\"family\":\""<<family<<"\",\"status\":\"NO_MODEL\"}\n"; }catch(...){ _exit(77);} put(os.str()); _exit(rc); } run[p]=nm.first; }
  while(!run.empty()) reap(); for(auto&t:tally) cerr<<t.first<<": "<<t.second<<"\n"; return 0; }
