// SLICE ones_adjacent. One program for all templates of the slice. See tm.hpp for the engine and the proof method.
//   usage: ones_adjacent SLICE.txt SLICE.names OUT.jsonl LIMIT_SECONDS JOBS [A-numbers...]
//   (self test by brute force on small arrays: ones_adjacent --brute SLICE.txt SLICE.names [maxcells])
// CONVENTIONS. In an "n X k" array the rows are the n lines; horizontal = same row, vertical = same column, diagonal = (+1,+1), antidiagonal = (+1,-1).
//   The automaton appends lines of fixed length k along the growing side. For "k X n" the array is transposed first, i.e. every direction (dr,dc) is replaced by (dc,dr).
//   "(n+4)Xk" means n+4 lines, so one line belongs to n = 1-4 = -3 (this is n0).
#include "../tm.hpp"
typedef vector<pair<int,int>> Dirs;
// ---- MODEL 1: neighbour counts.  A cell with value v has rules (dirs, target, allowed): the number of neighbours in "dirs" whose value is "target" must lie in the set "allowed" (bit mask).
// Cells outside the array do not exist and are never counted. Used for the templates
//  T1 "each/every 1 [horizontally or vertically | king-move | ...] adjacent to A, B or C neighboring 1s"        rule (dirs, 1, {A,B,C}) for v=1
//  T2 "each 1 adjacent to exactly one x vertically and one x horizontally"                                      rules (vertical, x, {1}), (horizontal, x, {1}) for v=1
//  T3 "no 1 adjacent to c king-move neighboring 1s"                                                             rule (king, 1, all counts but c) for v=1
//  T4 "no 1 equal to more than M of its ... neighbors[, with the exception of exactly E elements]"              rule (dirs, 1, {0..M}) for v=1; exactly E (0, 1 or 2) cells break it
//  T5 "every 0 next to a 1 and every 1 next to a 2 [and every 2 next to a 3] DIRS[, no adjacent values equal]"  rule (dirs, v+1, {1,2,...}) for v=0,1(,2) and, if wanted, (dirs, v, {0}) for all v
//  T7 "each 1 adjacent to exactly two 0's / two other 1s"                                                       rule (horizontal+vertical, 0 / 1, {2}) for v=1
//  T9 "every 1 having exactly c king-move neighbors equal to 1[ but with no 2X2 blocks of 1s]"                  rule (king, 1, {c}) for v=1 [and a direct test of every 2X2 block]
// STATE = for every cell of the last line its value and, for every rule, the set of numbers of target values in the NEXT line that would satisfy the rule (what the count so far leaves over),
//         plus the number of cells that already broke a rule (T4 only; a cell is booked as an exception as soon as no continuation can satisfy it, and is free from then on).
// WHY EXACT: all directions reach at most one line up or down, so a cell's count is complete when the next line is known. At that moment the rule is tested once for each cell; the last line is
//         tested in fin() with an empty next line. Arrays correspond one to one to paths in the automaton, every step has weight 1 per admissible next line.
struct Rule{ Dirs dirs; int target; unsigned allowed; };
struct CountModel{ int k=0,q=2; vector<Rule> rules[4]; int E=0; bool no22=false; long n0=1; };
struct CountRunner{ const CountModel&m; int k; static constexpr unsigned FREE=0x1FF;
  struct Code{ int v; vector<unsigned> res; }; vector<Code> codes; map<pair<int,vector<unsigned>>,int> ids;
  CountRunner(const CountModel&mm):m(mm),k(mm.k){}
  int code(int v,const vector<unsigned>&r){ auto it=ids.find({v,r}); if(it!=ids.end()) return it->second; int i=codes.size(); if(i>=63) throw runtime_error("codes"); codes.push_back({v,r}); ids[{v,r}]=i; return i; }
  static constexpr int NONE=63;
  // enumerate all next lines; old = codes of the last line (NONE for "no line above"); ex = exceptions so far
  template<class Emit> void extend(const int*old,int ex,Emit emit){ int t[16]; int nw[16]; int ov[16]; for(int j=0;j<k;j++) ov[j]=old[j]==NONE?-1:codes[old[j]].v; vector<unsigned> r;
    function<void(int,int)> rec=[&](int j,int e){ // t[0..j-1] chosen, cells < j-1 are finished
      auto finish=[&](int c,int&e2)->bool{ // cell c of both lines: t[c-1],t[c],t[c+1] are known
        if(old[c]!=NONE){ const Code&C=codes[old[c]]; const auto&R=m.rules[C.v]; for(size_t a=0;a<R.size();a++){ if(C.res[a]==FREE) continue; int cnt=0; for(auto&d:R[a].dirs) if(d.first==1){ int jj=c+d.second; if(jj>=0&&jj<k&&t[jj]==R[a].target) cnt++; } if(!(C.res[a]>>cnt&1)) if(++e2>m.E) return false; } }
        const auto&R=m.rules[t[c]]; vector<unsigned> res(R.size()); for(size_t a=0;a<R.size();a++){ int cnt=0,fut=0; for(auto&d:R[a].dirs){ int jj=c+d.second; if(jj<0||jj>=k) continue; if(d.first==1) fut++; else if(d.first==0) cnt+=t[jj]==R[a].target; else cnt+=ov[jj]==R[a].target; }
          unsigned full=(1u<<(fut+1))-1, x=(R[a].allowed>>cnt)&full; if(x==0){ if(++e2>m.E) return false; x=FREE; } else if(x==full) x=FREE; res[a]=x; }
        nw[c]=code(t[c],res); return true; };
      if(j==k){ int e2=e; if(!finish(k-1,e2)) return; emit(nw,e2); return; }
      for(int v=0;v<m.q;v++){ t[j]=v; if(m.no22&&j>0&&v==1&&t[j-1]==1&&ov[j]==1&&ov[j-1]==1) continue; int e2=e; if(j>0&&!finish(j-1,e2)) continue; rec(j+1,e2); } };
    rec(0,ex); }
  u64 pack(const int*c,int e){ u64 x=e; for(int j=k-1;j>=0;j--) x=x<<6|(u64)c[j]; return x; }
  void unpack(u64 x,int*c,int&e){ for(int j=0;j<k;j++){ c[j]=x&63; x>>=6; } e=x; }
  Automaton run(size_t maxStates){ vector<pair<u64,i64>> st; int none[16]; fill(none,none+16,(int)NONE); extend(none,0,[&](const int*c,int e){ st.push_back({pack(c,e),1}); });
    return build<u64,hash<u64>>(m.n0,st,[&](u64 key,auto emit){ int c[16],e; unpack(key,c,e); extend(c,e,[&](const int*d,int e2){ emit(pack(d,e2),1); }); },
      [&](u64 key)->i64{ int c[16],e; unpack(key,c,e); for(int j=0;j<k;j++) for(unsigned x:codes[c[j]].res) if(!(x&1)) e++; return e==m.E; },maxStates); }
};
// ---- MODEL 2: "immediately preceded".  Conditions on a new cell x at (i,j) that look only at the cells just to the left, L=(i,j-1), LL=(i,j-2), and just above, U=(i-1,j), UU=(i-2,j):
//   p10  "every 1 immediately preceded by 0 to the left or above"      x=1 => L=0 or U=0
//   p100 "every 1 immediately preceded by 0 0 to the left or above"    x=1 => (LL,L)=(0,0) or (UU,U)=(0,0)
//   no00 "no 0 immediately preceded by a 0"                            x=0 => L!=0 and U!=0
//   p201 "every 2 immediately preceded by 0 1 to the left or above"    x=2 => (LL,L)=(0,1) or (UU,U)=(0,1)
//   p2b  "every 2 immediately preceded by both a 1 and a 0"            x=2 => {L,U}={0,1}
//   n11  "no 1 having an adjacent 1 both above and to its left"        x=1 => not (L=1 and U=1)
// STATE = per column the value of the last cell and one bit "the last two cells of the column are (0,0)" (needed for p100) or "(0,1)" (needed for p201). That is all the next line looks at.
// "Half the number of": the upper left cell has no cell above or to the left, and it is never the reason that another cell violates n11 (cells (0,1) and (1,0) lack one of the two neighbours),
//   so flipping it is a bijection on the arrays; a(n) = the number of arrays with upper left cell 0.
struct PrecModel{ int k=0,q=2; bool p10=false,p100=false,no00=false,p201=false,p2b=false,n11=false,half=false; };
inline Automaton runPrec(const PrecModel&m){ int k=m.k; // code per column: 2 bits value (3 = no cell), 1 bit flag
  auto extend=[&](const int*old,bool first,auto emit){ int t[16],nw[16]; function<void(int)> rec=[&](int j){ if(j==k){ emit(nw); return; }
      int U=old[j]&3; bool f=old[j]>>2&1; int L=j>0?t[j-1]:3,LL=j>1?t[j-2]:3;
      for(int x=0;x<m.q;x++){ if(first&&m.half&&j==0&&x==1) continue; if(x==1&&m.p10&&!(L==0||U==0)) continue; if(x==1&&m.p100&&!((LL==0&&L==0)||(U==0&&f))) continue; if(x==0&&m.no00&&(L==0||U==0)) continue;
        if(x==2&&m.p201&&!((LL==0&&L==1)||(U==1&&f))) continue; if(x==2&&m.p2b&&!((L==0&&U==1)||(L==1&&U==0))) continue; if(x==1&&m.n11&&L==1&&U==1) continue;
        bool g=(m.p100&&x==0&&U==0)||(m.p201&&x==1&&U==0); t[j]=x; nw[j]=x|(g<<2); rec(j+1); } }; rec(0); };
  auto pack=[&](const int*c){ u64 x=0; for(int j=k-1;j>=0;j--) x=x<<3|c[j]; return x; }; vector<pair<u64,i64>> st; int none[16]; fill(none,none+16,3); extend(none,true,[&](const int*c){ st.push_back({pack(c),1}); });
  return build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ int c[16]; for(int j=0;j<k;j++) c[j]=key>>(3*j)&7; extend(c,false,[&](const int*d){ emit(pack(d),1); }); },[&](u64)->i64{ return 1; },2000000); }
// ---- MODEL 3: "all 1s connected, <path condition>, and no 1 having more than two 1s adjacent" (adjacent = horizontally or vertically).
// STATE = for every cell of the last line: 0, or the number of its connected component (numbered by first appearance) and whether it has already two neighbours; plus the stage
//   (0 = no 1 seen yet, 1 = there are 1s and every component reaches the last line, 2 = the only component ended above the last line) plus two bits "a 1 was seen in the left / right column".
// WHY EXACT: a component that does not reach the new line can never be joined to anything again, so it must be the only one and no further 1 may follow. The array is good if at the end exactly one
//   component exists. As all 1s are connected, "a path of 1s from A to B" says that A and B both contain a 1. "Corner" = that cell is 1; "top row" / "bottom row" / "left column" / "right column" = contains a 1.
struct PathModel{ int k=0; bool topAny=false,topLeft=false,topRight=false,botAny=false,botRight=false,botLeft=false,leftAny=false,rightAny=false; };
inline Automaton runPath(const PathModel&m){ int k=m.k; // key: 4 bits per column (label 1..7 <<1 | full), then 2 bits stage, 2 bits left/right
  auto next=[&](u64 key,bool first,auto emit){ int lab[8],full[8]; for(int j=0;j<k;j++){ int c=key>>(4*j)&15; lab[j]=c>>1; full[j]=c&1; } int stage=key>>(4*k)&3, lr=key>>(4*k+2)&3; int nl=0; for(int j=0;j<k;j++) nl=max(nl,lab[j]);
    for(int t=0;t<(1<<k);t++){ if(first){ if(m.topAny&&t==0) continue; if(m.topLeft&&!(t&1)) continue; if(m.topRight&&!(t>>(k-1)&1)) continue; }
      if(t&&stage==2) continue; int lr2=lr|(t&1)|((t>>(k-1)&1)<<1); bool ok=true; int nf[8]; // degrees
      for(int j=0;j<k&&ok;j++) if(t>>j&1){ int d=0; if(lab[j]){ if(full[j]){ok=false;break;} d++; } if(j>0&&(t>>(j-1)&1)) d++; if(j+1<k&&(t>>(j+1)&1)) d++; if(d>2) ok=false; nf[j]=d==2; } if(!ok) continue;
      if(t==0){ if(stage==0||stage==2){ emit((u64)stage<<(4*k)|(u64)lr2<<(4*k+2)); continue; } if(nl!=1) continue; emit((u64)2<<(4*k)|(u64)lr2<<(4*k+2)); continue; }
      int p[24]; iota(p,p+24,0); auto fnd=[&](int x){ while(p[x]!=x) x=p[x]; return x; }; // nodes: 0..k-1 new cells, 8+label old components
      for(int j=0;j<k;j++) if(t>>j&1){ if(lab[j]) p[fnd(j)]=fnd(8+lab[j]); if(j>0&&(t>>(j-1)&1)) p[fnd(j)]=fnd(j-1); }
      for(int l=1;l<=nl&&ok;l++){ bool c=false; for(int j=0;j<k;j++) if((t>>j&1)&&fnd(j)==fnd(8+l)) c=true; ok=c; } if(!ok) continue; // every old component must reach the new line
      map<int,int> num; u64 key2=0; for(int j=0;j<k;j++) if(t>>j&1){ int r=fnd(j); auto it=num.emplace(r,(int)num.size()+1).first; key2|=(u64)(it->second<<1|nf[j])<<(4*j); } emit(key2|(u64)1<<(4*k)|(u64)lr2<<(4*k+2)); } };
  vector<pair<u64,i64>> st; next(0,true,[&](u64 x){ st.push_back({x,1}); });
  return build<u64,hash<u64>>(1,st,[&](u64 key,auto emit){ next(key,false,[&](u64 x){ emit(x,1); }); },[&](u64 key)->i64{ int stage=key>>(4*k)&3,lr=key>>(4*k+2)&3; if(stage==0) return 0; int nl=0; bool any=false; for(int j=0;j<k;j++){ int l=(key>>(4*j)&15)>>1; nl=max(nl,l); any|=l>0; }
      if(stage==1&&nl!=1) return 0; if(m.botAny&&!any) return 0; if(m.botLeft&&!(key&15)) return 0; if(m.botRight&&!(key>>(4*(k-1))&15)) return 0; if(m.leftAny&&!(lr&1)) return 0; if(m.rightAny&&!(lr&2)) return 0; return 1; },2000000); }
// ---- reading the names
inline int word(const string&w){ if(w=="one")return 1; if(w=="two")return 2; if(w=="three")return 3; if(w=="four")return 4; return stoi(w); }
inline Dirs dirsOf(const string&adj,bool tr){ Dirs d; auto add=[&](int a,int b){ if(tr) swap(a,b); d.push_back({a,b}); d.push_back({-a,-b}); }; bool king=adj.find("king")!=string::npos;
  if(king||adj.find("horizontal")!=string::npos) add(0,1); if(king||adj.find("vertical")!=string::npos) add(1,0); if(king||regex_search(adj,regex("(^|[ ,])diagonal"))) add(1,1); if(king||adj.find("antidiagonal")!=string::npos) add(1,-1); return d; }
enum Kind{ NOMODEL, COUNT, PREC, PATH };
inline Kind readName(const string&name0,CountModel&C,PrecModel&P,PathModel&W,bool&tr,int&k,int&extra,string&err){
  string name=name0; if(!name.empty()&&name.back()=='.') name.pop_back(); smatch m; bool half=false; string rest; int q=2; extra=0; tr=false;
  static const regex shape("^(Number of|Half the number of) (?:(\\d+) ?X ?n|n ?X ?(\\d+)|\\(n\\+(\\d+)\\) ?X ?(\\d+)) (?:0\\.\\.(\\d)|binary) arrays with (.*)$");
  if(!regex_match(name,m,shape)) return NOMODEL; half=m[1]=="Half the number of"; tr=m[2].matched; if(m[4].matched){ extra=stoi(m[4]); k=stoi(m[5]); } else k=stoi(tr?m[2]:m[3]); if(m[6].matched) q=stoi(m[6])+1; rest=m[7];
  static const string ADJ="((?:horizontally|vertically|diagonally|antidiagonally)(?:(?:, | or |, or )(?:horizontally|vertically|diagonally|antidiagonally))*)";
  static const string ADJN="(king-move|(?:horizontal|vertical|diagonal|antidiagonal)(?:(?:, | and |, and )(?:horizontal|vertical|diagonal|antidiagonal))*)";
  static const regex r1("^(?:each|every) 1 (?:"+ADJ+" )?adjacent to (\\d(?:(?:, | or )\\d)*) (king-move neighboring |neighboring )?1(?:'?s)?$");
  static const regex r2("^each 1 adjacent to exactly one ([01]) vertically and one ([01]) horizontally$");
  static const regex r3("^no 1 adjacent to (\\d) king-move neighboring 1(?:'?s)?$");
  static const regex r4("^no 1 equal to more than (one|two|three|four) of its "+ADJN+" neighbors(?:, with the exception of exactly (one|two) elements?)?$");
  static const regex r5("^every 0 next to a 1 and every 1 next to a 2 "+ADJ+"(, with no adjacent (?:values|elements) equal)?$");
  static const regex r6("^every 0 next to a 1, every 1 next to a 2 and every 2 next to a 3 "+ADJ+"(, and no adjacent values equal)?$");
  static const regex r7("^each 1 adjacent to exactly (one|two|three|four) (0's|0s|other 1s|other 1's)$");
  static const regex r9("^every 1 having exactly (one|two|three|four) king-move neighbors? equal to 1( but with no 2X2 blocks of 1s)?$");
  C=CountModel(); C.k=k; C.q=q; C.n0=1-extra;
  if(!half&&regex_match(rest,m,r1)&&q==2){ bool king=m[3].matched&&string(m[3]).find("king")!=string::npos; if(king==m[1].matched) return NOMODEL; unsigned a=0; for(char c:string(m[2])) if(isdigit(c)) a|=1u<<(c-'0'); C.rules[1].push_back({dirsOf(king?"king":string(m[1]),tr),1,a}); return COUNT; }
  if(!half&&regex_match(rest,m,r2)&&q==2){ C.rules[1].push_back({dirsOf("vertical",tr),stoi(m[1]),2u}); C.rules[1].push_back({dirsOf("horizontal",tr),stoi(m[2]),2u}); return COUNT; }
  if(!half&&regex_match(rest,m,r3)&&q==2){ C.rules[1].push_back({dirsOf("king",tr),1,0x1FFu&~(1u<<stoi(m[1]))}); return COUNT; }
  if(!half&&regex_match(rest,m,r4)&&q==2){ int M=word(m[1]); string a=m[2]; C.rules[1].push_back({dirsOf(a,tr),1,(1u<<(M+1))-1}); C.E=m[3].matched?word(m[3]):0; return COUNT; }
  if(!half&&regex_match(rest,m,r5)&&q==3){ Dirs d=dirsOf(m[1],tr); for(int v=0;v<2;v++) C.rules[v].push_back({d,v+1,0x1FEu}); if(m[2].matched) for(int v=0;v<3;v++) C.rules[v].push_back({d,v,1u}); return COUNT; }
  if(!half&&regex_match(rest,m,r6)&&q==4){ Dirs d=dirsOf(m[1],tr); for(int v=0;v<3;v++) C.rules[v].push_back({d,v+1,0x1FEu}); if(m[2].matched) for(int v=0;v<4;v++) C.rules[v].push_back({d,v,1u}); return COUNT; }
  if(!half&&regex_match(rest,m,r7)&&q==2){ C.rules[1].push_back({dirsOf("horizontal vertical",tr),string(m[2])[0]=='0'?0:1,1u<<word(m[1])}); return COUNT; }
  if(!half&&regex_match(rest,m,r9)&&q==2){ C.rules[1].push_back({dirsOf("king",tr),1,1u<<word(m[1])}); C.no22=m[2].matched; return COUNT; }
  if(tr||extra) return NOMODEL; // the remaining templates occur only as n X k
  P=PrecModel(); P.k=k; P.q=q; P.half=half;
  if(half){ if(q==2&&rest=="no 1 having an adjacent 1 both above and to its left"){ P.n11=true; return PREC; } return NOMODEL; }
  if(q==2&&rest=="every 1 immediately preceded by 0 to the left or above"){ P.p10=true; return PREC; }
  if(q==2&&rest=="every 1 immediately preceded by 0 0 to the left or above"){ P.p100=true; return PREC; }
  if(q==3&&rest=="every 1 immediately preceded by 0 to the left or above, no 0 immediately preceded by a 0, and every 2 immediately preceded by 0 1 to the left or above"){ P.p10=P.no00=P.p201=true; return PREC; }
  if(q==3&&rest=="every 1 immediately preceded by 0 to the left or above, and every 2 immediately preceded by 0 1 to the left or above"){ P.p10=P.p201=true; return PREC; }
  if(q==3&&rest=="every 1 immediately preceded by 0 to the left or above, and every 2 immediately preceded by both a 1 and a 0"){ P.p10=P.p2b=true; return PREC; }
  static const regex rp("^all 1'?s connected, (all corners 1|a path of 1s from (upper left corner|left column|top row) to (lower right corner|right column|bottom row)), and no 1 having more than two 1'?s adjacent$");
  W=PathModel(); W.k=k; if(q==2&&k<=7&&regex_match(rest,m,rp)){ if(m[1]=="all corners 1") W.topLeft=W.topRight=W.botLeft=W.botRight=true; else { string a=m[2],b=m[3]; if(a=="upper left corner") W.topLeft=true; if(a=="left column") W.leftAny=true; if(a=="top row") W.topAny=true; if(b=="lower right corner") W.botRight=true; if(b=="right column") W.rightAny=true; if(b=="bottom row") W.botAny=true; } return PATH; }
  return NOMODEL; }
// ---- brute force over all arrays, written independently of the automata (direct reading of the rule on the full array in the orientation of the name)
inline long bruteCount(Kind kd,const CountModel&C,const PrecModel&P,const PathModel&W,bool tr,int k,int lines){ int R=tr?k:lines,S=tr?lines:k; int q=kd==PATH?2:kd==PREC?P.q:C.q; int N=R*S; vector<int> a(N,0); long cnt=0; auto at=[&](int i,int j){ return i<0||j<0||i>=R||j>=S?-1:a[i*S+j]; };
  while(true){ bool ok=true;
    if(kd==COUNT){ int ex=0; for(int i=0;i<R;i++) for(int j=0;j<S;j++) for(auto&r:C.rules[at(i,j)]){ int c=0; for(auto d:r.dirs){ if(tr) swap(d.first,d.second); c+=at(i+d.first,j+d.second)==r.target; } if(!(r.allowed>>c&1)) ex++; } ok=ex==C.E; if(C.no22) for(int i=0;i+1<R;i++) for(int j=0;j+1<S;j++) if(at(i,j)==1&&at(i+1,j)==1&&at(i,j+1)==1&&at(i+1,j+1)==1) ok=false; }
    if(kd==PREC){ for(int i=0;i<R&&ok;i++) for(int j=0;j<S&&ok;j++){ int x=at(i,j),L=at(i,j-1),LL=at(i,j-2),U=at(i-1,j),UU=at(i-2,j); if(P.p10&&x==1&&L!=0&&U!=0) ok=false; if(P.p100&&x==1&&!(LL==0&&L==0)&&!(UU==0&&U==0)) ok=false; if(P.no00&&x==0&&(L==0||U==0)) ok=false; if(P.p201&&x==2&&!(LL==0&&L==1)&&!(UU==0&&U==1)) ok=false; if(P.p2b&&x==2&&!(L+U==1&&L>=0&&U>=0)) ok=false; if(P.n11&&x==1&&L==1&&U==1) ok=false; } }
    if(kd==PATH){ int s=-1,ones=0; for(int i=0;i<N;i++) if(a[i]){ s=i; ones++; } if(s<0) ok=false; else { vector<int> st{s}; vector<char> seen(N,0); seen[s]=1; int c=0; while(!st.empty()){ int x=st.back(); st.pop_back(); c++; int deg=0; int i=x/S,j=x%S; for(auto d:Dirs{{0,1},{1,0},{0,-1},{-1,0}}) if(at(i+d.first,j+d.second)==1){ deg++; int y=(i+d.first)*S+j+d.second; if(!seen[y]){seen[y]=1;st.push_back(y);} } if(deg>2) ok=false; } if(c!=ones) ok=false; }
      auto anyRow=[&](int i){ for(int j=0;j<S;j++) if(at(i,j)==1) return true; return false; }; auto anyCol=[&](int j){ for(int i=0;i<R;i++) if(at(i,j)==1) return true; return false; };
      if(W.topAny&&!anyRow(0)) ok=false; if(W.botAny&&!anyRow(R-1)) ok=false; if(W.leftAny&&!anyCol(0)) ok=false; if(W.rightAny&&!anyCol(S-1)) ok=false; if(W.topLeft&&at(0,0)!=1) ok=false; if(W.topRight&&at(0,S-1)!=1) ok=false; if(W.botLeft&&at(R-1,0)!=1) ok=false; if(W.botRight&&at(R-1,S-1)!=1) ok=false; }
    cnt+=ok; int p=0; while(p<N&&a[p]==q-1) a[p++]=0; if(p==N) break; a[p]++; }
  if(kd==PREC&&P.half){ if(cnt%2) return -1; cnt/=2; } return cnt; }
static Automaton makeAutomaton(Kind kd,const CountModel&C,const PrecModel&P,const PathModel&W){ if(kd==COUNT){ CountRunner r(C); return r.run(3000000); } if(kd==PREC) return runPrec(P); return runPath(W); }
int main(int argc,char**argv){
  if(argc>3&&string(argv[1])=="--brute"){ auto specs=loadSpecs(argv[2]); ifstream f(argv[3]); string l; double lim=argc>4?atof(argv[4]):16; int good=0,bad=0; while(getline(f,l)){ auto t=l.find('\t'); string id=l.substr(0,t),nm=l.substr(t+1); CountModel C; PrecModel P; PathModel W; bool tr; int k,extra; string err; Kind kd=readName(nm,C,P,W,tr,k,extra,err); if(kd==NOMODEL||!specs.count(id)) continue; auto&s=specs[id]; int q=kd==PATH?2:kd==PREC?P.q:C.q;
      for(int lines=1+extra;;lines++){ if(lines*k*log2(q)>lim) break; long n=lines-extra; long i=n-s.offset; if(i<0||i>=(long)s.terms.size()) continue; long c=bruteCount(kd,C,P,W,tr,k,lines); if(to_string(c)==s.terms[i]) good++; else { bad++; cout<<"BRUTE MISMATCH "<<id<<" n="<<n<<" brute="<<c<<" OEIS="<<s.terms[i]<<" "<<nm<<endl; } } } cout<<"brute force: "<<good<<" terms agree, "<<bad<<" differ"<<endl; return 0; }
  return runAll(argc,argv,"ones_adjacent",[](const Spec&s,const string&name,Automaton&A)->bool{ CountModel C; PrecModel P; PathModel W; bool tr; int k,extra; string err; Kind kd=readName(name,C,P,W,tr,k,extra,err); if(kd==NOMODEL||k>9) return false; A=makeAutomaton(kd,C,P,W); return true; }); }
