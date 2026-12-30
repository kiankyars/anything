// Slice sub22_edges: arrays (n+1) X K, (n+1) X (k+1), K X (n+1) over 0..q-1 with a local rule on the edges of all 2X2 (or 2X3 and 3X2) subblocks.
// COMMON MODEL. The array grows line by line (a line = a row for (n+1) X K, a column for K X (n+1)); the zero-step index n0=0 is an array with one line.
// Inside one step the K new cells are placed one at a time, and equal partial states are merged with their multiplicities, so M[s][t] = number of ways
// to put one more line. A block [a b; c d] has the clockwise cycle a->b->d->c->a. cw = clockwise edge increases, ccw = counterclockwise ones, eq = equal edges.
// The comments at each template say what is kept of the past. Every rule is checked exactly once, at the moment the last cell involved is placed.
// "1/f the number of": terms (and initial values in the claims) are multiplied by f; the claims are homogeneous recurrences, so they are the same for f*a(n).
#include "../tm.hpp"
struct St{ union{ unsigned char b[40]; u64 w[5]; }; St(){ memset(b,0,sizeof b);} bool operator==(const St&o)const{ return !memcmp(b,o.b,sizeof b);} };
struct StH{ size_t operator()(const St&s)const{ u64 h=1469598103934665603ull; for(int i=0;i<5;i++){ h^=s.w[i]+0x9E3779B97F4A7C15ull+(h<<6); h*=0xBF58476D1CE4E5B9ull; h^=h>>31; } return h; } };
struct Mp{ vector<pair<St,i64>> v; void add(const St&s,i64 w){ if(v.size()<8){ for(auto&e:v) if(e.first==s){ e.second+=w; return; } } v.push_back({s,w}); }
  void merge(){ if(v.size()<=8) return; sort(v.begin(),v.end(),[](const pair<St,i64>&a,const pair<St,i64>&b){ return memcmp(a.first.w,b.first.w,sizeof a.first.w)<0; }); size_t m=0; for(size_t i=0;i<v.size();i++){ if(m&&v[m-1].first==v[i].first) v[m-1].second+=v[i].second; else v[m++]=v[i]; } v.resize(m); } };
// layout: b[0..8] cells of the last line (while a line is placed: new cells before pos, old cells from pos on); b[9..17] number stored per pair of positions (j-1,j), 255 = none yet
// b[18],b[19] old cells at pos-1,pos-2; b[20] number of the left block in the new line; b[21] colours used so far; b[22] flag; b[23] tie bits / row comparison
enum{C0=0,S0=9,CO1=18,CO2=19,LEFT=20,MU=21,FL=22,TIE=23,CMP=24}; const int NONE=255,DEAD=254;
struct Shape{ int K,q,f; bool T; string rest; };
static string mulsmall(const string&s,int f){ string r; bool neg=!s.empty()&&s[0]=='-'; int c=0; for(int i=(int)s.size()-1;i>=(neg?1:0);i--){ int v=(s[i]-'0')*f+c; r+=char('0'+v%10); c=v/10; } while(c){ r+=char('0'+c%10); c/=10; } if(neg) r+='-'; reverse(r.begin(),r.end()); return r; }
static bool parseName(string n,Shape&s){ n=regex_replace(n,regex(" X "),"X"); while(!n.empty()&&(n.back()=='.'||n.back()==' ')) n.pop_back(); smatch m; s.f=1;
  if(regex_search(n,m,regex("^(?:a\\(n\\) is )?(?:[Hh]alf|1/(\\d+))(?: of)? the number of "))){ s.f=m[1].matched?stoi(m[1]):2; n="Number of "+string(m.suffix()); }
  if(!regex_search(n,m,regex("^Number of (?:\\(n\\+1\\)X(\\d+)|\\(n\\+1\\)X\\((\\d+)\\+1\\)|(\\d+)X\\(n\\+1\\)|\\((\\d+)\\+1\\)X\\(n\\+1\\)) 0\\.\\.(\\d+) arrays "))) return false;
  s.T=m[3].matched||m[4].matched; s.K=m[1].matched?stoi(m[1]):m[2].matched?stoi(m[2])+1:m[3].matched?stoi(m[3]):stoi(m[4])+1; s.q=stoi(m[5])+1; s.rest=m.suffix(); return s.K>=2&&s.K<=9&&s.q<=9; }
// place(st, pos, v, first): puts value v at position pos, returns false if a rule is broken. endline(st): normalizes after the last cell.
template<class Place,class End> static Automaton lines(int K,int q,bool colour,Place place,End endline,size_t maxStates,function<i64(const St&)> fin=[](const St&){return (i64)1;}){
  // colour=true: the rule depends only on equality of cells and only partitions into at most q classes are counted (new values introduced in order, any fixed scanning order gives the
  // same number). Cells are then renamed by first occurrence in the kept cells, b[MU]=number of values used so far; a value that is used but not kept is one of MU-dp interchangeable ones.
  auto canon=[=](St&s){ int mp[16],c=0; fill(mp,mp+16,-1); for(int i=0;i<K;i++){ int&x=mp[s.b[i]]; if(x<0) x=c++; s.b[i]=x; } for(int i:{(int)CO1,(int)CO2}) if(s.b[i]!=NONE){ int&x=mp[s.b[i]]; if(x<0) x=c++; s.b[i]=x; } };
  auto line=[=](const St&from,bool first,Mp&out){ Mp cur,nx; { St s=from; s.b[CO1]=s.b[CO2]=NONE; s.b[LEFT]=NONE; cur.add(s,1); }
    for(int pos=0;pos<K;pos++){ nx.v.clear(); for(auto&e:cur.v){ if(!colour){ for(int v=0;v<q;v++){ St s=e.first; if(place(s,pos,v,first)) nx.add(s,e.second); } }
        else { const St&o=e.first; int seen=0; if(first){ for(int i=0;i<pos;i++) seen=max(seen,o.b[i]+1); } else { for(int i=0;i<K;i++) seen=max(seen,o.b[i]+1); for(int i:{(int)CO1,(int)CO2}) if(o.b[i]!=NONE) seen=max(seen,o.b[i]+1); }
          for(int v=0;v<=seen;v++){ i64 w=1; int mu=o.b[MU]; if(v==seen){ i64 w1=mu-seen; if(w1>0){ St s=o; if(place(s,pos,v,first)){ if(!first) canon(s); nx.add(s,e.second*w1); } } if(mu>=q) continue; mu++; } St s=o; s.b[MU]=mu; if(place(s,pos,v,first)){ if(!first) canon(s); nx.add(s,e.second*w); } } } }
      nx.merge(); swap(cur.v,nx.v); }
    for(auto&e:cur.v){ St s=e.first; s.b[CO1]=s.b[CO2]=0; s.b[LEFT]=0; endline(s); if(colour) canon(s); out.add(s,e.second); } out.merge(); };
  Mp st; St z; for(int j=0;j<9;j++) z.b[S0+j]=NONE; line(z,true,st); vector<pair<St,i64>> starts=st.v;
  return build<St,StH>(0,starts,[&](const St&k,auto emit){ Mp o; line(k,false,o); for(auto&e:o.v) emit(e.first,e.second); },fin,maxStates); }
static bool has(const string&s,const char*t){ return s.find(t)!=string::npos; }
static int cwOf(int a,int b,int c,int d){ return (b>a)+(d>b)+(c>d)+(a>c); } static int eqOf(int a,int b,int c,int d){ return (a==b)+(b==d)+(d==c)+(c==a); }
static int distinct4(int w,int x,int y,int z){ set<int> s{w,x,y,z}; return s.size(); }
static int word(const string&w){ static const map<string,int> m{{"one",1},{"two",2},{"three",3},{"four",4},{"five",5},{"six",6}}; auto i=m.find(w); return i==m.end()?-1:i->second; }
static const string TAG="sub22_edges";
static const size_t MAXS=1500000;
// ---------- templates on 2X2 subblocks: a predicate for each block, and relations between neighbouring blocks.
// State: cells of the last line, and for each block of the last block line the number that the next block line must be compared with (only when there is such a rule).
struct Rule{ function<int(int,int,int,int)> stat; function<bool(int,int)> okH,okV; function<int(int)> redH,redV; bool colour=false; bool relG=false,relP=false; int flag=0; };
static bool rule22(const Shape&S,Rule&R){ const string&r=S.rest; smatch m; auto cw=[](int s){return s&3;}; auto ccw=[](int s){return s>>2&3;}; auto eq=[](int s){return s>>4&7;};
  auto st=[](int a,int b,int c,int d){ int e=eqOf(a,b,c,d),w=cwOf(a,b,c,d); return w|(4-e-w)<<2|e<<4; }; auto pred=[&](function<bool(int,int,int,int)> p){ R.stat=[p](int a,int b,int c,int d){ return p(a,b,c,d)?0:-1; }; return true; };
  static const string B="2X2 subblock";
  // 1 all six differences of a block bounded
  if(regex_match(r,m,regex("with every 2X2 subblock having the absolute values of all six edge and diagonal differences no larger than (\\d+)"))){ int D=stoi(m[1]); return pred([D](int a,int b,int c,int d){ return max({a,b,c,d})-min({a,b,c,d})<=D; }); }
  // 2 the word read clockwise is, up to rotation, one of the listed words
  if(regex_match(r,m,regex("with each 2X2 subblock having clockwise pattern ([0-9 or]+)"))){ set<string> P; string t=m[1]; static const regex d4("\\d{4}"); for(sregex_iterator i(t.begin(),t.end(),d4),e;i!=e;++i){ string w=i->str(); for(int k=0;k<4;k++){ rotate(w.begin(),w.begin()+1,w.end()); P.insert(w);} } return pred([P](int a,int b,int c,int d){ string w{char('0'+a),char('0'+b),char('0'+d),char('0'+c)}; return P.count(w)>0; }); }
  // 3 one 1, or two 1s on an edge (or on the main diagonal)
  if(regex_match(r,m,regex("with every 2X2 subblock having a single 1 or two 1s on the same edge( or main diagonally)?"))){ bool dg=m[1].matched; return pred([dg](int a,int b,int c,int d){ int s=a+b+c+d; if(s==1) return true; if(s!=2) return false; if(a&&d) return dg; if(b&&c) return false; return true; }); }
  // 4 diagonal (a,d) against antidiagonal (b,c)
  if(regex_match(r,m,regex("with no 2X2 subblock having the (maximum|minimum) of its diagonal elements (greater|less) than the absolute difference of its antidiagonal elements"))){ bool mx=m[1]=="maximum",gr=m[2]=="greater"; return pred([=](int a,int b,int c,int d){ int x=mx?max(a,d):min(a,d),y=abs(b-c); return !(gr?x>y:x<y); }); }
  if(r=="with no 2X2 subblock having its maximum diagonal element less than the absolute difference of its antidiagonal elements") return pred([](int a,int b,int c,int d){ return !(max(a,d)<abs(b-c)); });
  if(r=="with no 2X2 subblock having a diagonal absolute difference less than its antidiagonal absolute difference") return pred([](int a,int b,int c,int d){ return !(abs(a-d)<abs(b-c)); });
  // 5 cw against ccw inside a block
  if(r=="with each 2X2 subblock having the number of clockwise edge increases less than or equal to the number of counterclockwise edge increases") return pred([](int a,int b,int c,int d){ return cwOf(a,b,c,d)<=cwOf(a,c,b,d); });
  if(r=="with no adjacent elements equal and with each 2X2 subblock having the number of clockwise edge increases equal to the number of counterclockwise edge increases") return pred([](int a,int b,int c,int d){ return eqOf(a,b,c,d)==0&&cwOf(a,b,c,d)==cwOf(a,c,b,d); });
  if(regex_match(r,m,regex("with the number of clockwise edge increases in every 2X2 subblock (un)?equal to the number of counterclockwise edge increases"))){ bool un=m[1].matched; return pred([un](int a,int b,int c,int d){ return (cwOf(a,b,c,d)==cwOf(a,c,b,d))!=un; }); }
  // 6 number of distinct values among the four clockwise differences b-a, d-b, c-d, a-c
  if(regex_match(r,m,regex("with every 2X2 subblock having (?:(exactly )?([a-z, ]+) )?distinct clockwise edge differences"))){ unsigned A=0; if(!m[2].matched) A=1u<<4; else { string t=m[2]; static const regex w("[a-z]+"); for(sregex_iterator i(t.begin(),t.end(),w),e;i!=e;++i){ if(i->str()=="or") continue; int k=word(i->str()); if(k<0) return false; A|=1u<<k; } } return pred([A](int a,int b,int c,int d){ return A>>distinct4(b-a,d-b,c-d,a-c)&1; }); }
  if(regex_match(r,m,regex("with every 2X2 subblock having (exactly|at most) one duplicate clockwise edge difference"))){ unsigned A=m[1]=="exactly"?1u<<3:(1u<<3|1u<<4); return pred([A](int a,int b,int c,int d){ return A>>distinct4(b-a,d-b,c-d,a-c)&1; }); }
  // 7 the four edge sums distinct
  if(r=="with every 2X2 subblock having distinct edge sums") return pred([](int a,int b,int c,int d){ return distinct4(a+b,b+d,d+c,c+a)==4; });
  // 8 cyclically increasing in one of the two directions; flag=1: count arrays in which some two adjacent blocks have the same direction
  if(r=="with every 2X2 subblock strictly increasing clockwise or counterclockwise with one decrease"||r=="with every 2X2 subblock strictly increasing clockwise or counterclockwise with one decrease, and at least two adjacent blocks having the same increasing direction"){
    R.stat=[](int a,int b,int c,int d){ if(eqOf(a,b,c,d)) return -1; int w=cwOf(a,b,c,d); return w==3?0:w==1?1:-1; }; R.flag=has(r,"at least two"); return true; }
  // 9..11 equal edges, compared with neighbours; new values introduced in order
  if(regex_search(r,m,regex(", and new values 0\\.\\.(\\d+) introduced in row major order$"))){ if(stoi(m[1])!=S.q-1) return false; string t=m.prefix(); R.stat=st; auto id=[eq](int s){return eq(s);}; R.redH=R.redV=id; R.relG=R.relP=true; R.colour=true;
    if(t=="with every 2X2 subblock having the same number of equal edges"){ R.okH=R.okV=[eq](int o,int s){ return o==eq(s); }; return true; }
    if(t=="with every 2X2 subblock having the same number of equal edges as its horizontal neighbors and a different number from its vertical neighbors"){ R.okH=[eq](int o,int s){ return o==eq(s); }; R.okV=[eq](int o,int s){ return o!=eq(s); }; return true; }
    if(t=="with no 2X2 subblock having the same number of equal edges as its horizontal or vertical neighbors"){ R.okH=R.okV=[eq](int o,int s){ return o!=eq(s); }; return true; }
    return false; }
  // 12..19 cw / ccw compared with neighbours (o = number kept from the left or upper block)
  R.relG=R.relP=true; R.stat=st;
  if(r=="with every 2X2 subblock having the number of clockwise edge increases equal to the number of counterclockwise edge increases in its adjacent leftward and upward neighbors"){ R.redH=R.redV=ccw; R.okH=R.okV=[cw](int o,int s){ return cw(s)==o; }; return true; }
  if(r=="with no 2X2 subblock having the number of clockwise edge increases equal to the number of counterclockwise edge increases in its adjacent leftward or upward neighbors"){ R.redH=R.redV=ccw; R.okH=R.okV=[cw](int o,int s){ return cw(s)!=o; }; return true; }
  if(r=="with the number of clockwise edge increases in 2X2 subblocks nondecreasing, and counterclockwise edge increases nonincreasing, rightwards and downwards"){ R.redH=R.redV=[](int s){ return s&15; }; R.okH=R.okV=[cw,ccw](int o,int s){ return cw(s)>=cw(o)&&ccw(s)<=ccw(o); }; return true; }
  if(r=="with every 2X2 subblock having the same number of clockwise edge increases as its horizontal neighbors and the same number of counterclockwise edge increases as its vertical neighbors"){ R.redH=cw; R.redV=ccw; R.okH=[cw](int o,int s){ return cw(s)==o; }; R.okV=[ccw](int o,int s){ return ccw(s)==o; }; return true; }
  if(r=="with every 2X2 subblock having the same number of clockwise edge increases as its horizontal neighbors and no 2X2 subblock having the same number of counterclockwise edge increases as its vertical neighbors"){ R.redH=cw; R.redV=ccw; R.okH=[cw](int o,int s){ return cw(s)==o; }; R.okV=[ccw](int o,int s){ return ccw(s)!=o; }; return true; }
  if(r=="with no 2X2 subblock having the same number of clockwise edge increases as its horizontal neighbors or the same number of counterclockwise edge increases as its vertical neighbors"){ R.redH=cw; R.redV=ccw; R.okH=[cw](int o,int s){ return cw(s)!=o; }; R.okV=[ccw](int o,int s){ return ccw(s)!=o; }; return true; }
  if(r=="with every 2X2 subblock having nonzero determinant and having the same number of clockwise edge increases as its horizontal and vertical neighbors"){ R.stat=[st](int a,int b,int c,int d){ return a*d==b*c?-1:st(a,b,c,d); }; R.redH=R.redV=cw; R.okH=R.okV=[cw](int o,int s){ return cw(s)==o; }; return true; }
  if(r=="where every 2X2 subblock has the same number of clockwise edge increases"){ R.redH=R.redV=cw; R.okH=R.okV=[cw](int o,int s){ return cw(s)==o; }; return true; }
  return false; }
static bool model22(const Shape&S,Automaton&A){ Rule R; if(!rule22(S,R)) return false; int q=S.q,K=S.K; bool T=S.T; int Q=max(q,2*K+3); if(!R.colour) Q=q; // colour names can exceed q only by the auxiliary name of "another value"
  vector<short> tab(Q*Q*Q*Q); for(int x=0;x<Q;x++)for(int y=0;y<Q;y++)for(int z=0;z<Q;z++)for(int w=0;w<Q;w++) tab[((x*Q+y)*Q+z)*Q+w]=T?R.stat(x,z,y,w):R.stat(x,y,z,w); // x=old left,y=old right,z=new left,w=new right (positions pos-1,pos)
  static bool okG[256][256],okP[256][256]; static int redG[256],redP[256]; if(R.relG) for(int s=0;s<128;s++){ redG[s]=T?R.redH(s):R.redV(s); redP[s]=T?R.redV(s):R.redH(s); for(int o=0;o<128;o++){ okG[o][s]=T?R.okH(o,s):R.okV(o,s); okP[o][s]=T?R.okV(o,s):R.okH(o,s); } }
  bool rel=R.relG; int flag=R.flag;
  A=lines(K,q,R.colour,[&,Q](St&s,int pos,int v,bool first)->bool{ if(first){ s.b[pos]=v; return true; } int old=s.b[pos]; if(pos){ int t=tab[((s.b[CO1]*Q+old)*Q+s.b[pos-1])*Q+v]; if(t<0) return false;
      if(rel){ int g=s.b[S0+pos],l=s.b[LEFT]; if(g!=NONE&&!okG[g][t]) return false; if(l!=NONE&&!okP[l][t]) return false; s.b[S0+pos]=redG[t]; s.b[LEFT]=redP[t]; }
      if(flag&&!s.b[FL]){ int g=s.b[S0+pos],l=s.b[LEFT]; if((g!=NONE&&g==t)||(l!=NONE&&l==t)){ s.b[FL]=1; for(int j=0;j<9;j++) s.b[S0+j]=NONE; s.b[LEFT]=NONE; } else { s.b[S0+pos]=t; s.b[LEFT]=t; } } }
    s.b[CO1]=old; s.b[pos]=v; return true; },[](St&){},MAXS,flag?function<i64(const St&)>([](const St&s){return (i64)s.b[FL];}):function<i64(const St&)>([](const St&){return (i64)1;}));
  return true; }
// ---------- templates on 2X3 and 3X2 subblocks: numbers of cw, ccw, equal edges on the boundary (6 edges) of every 2X3 and every 3X2 subblock.
// State: cells of the last line, and for each pair of neighbouring positions the partial count (reduced to what the rule needs) over the far edge and the two side edges of the block
// that will be completed by the next line. If no completion by 3 more edges can satisfy the rule, the array can end here but not go on: all such arrays share one final state (b[FL]=2, no successors).
static bool model23(const Shape&S,Automaton&A){ const string&r=S.rest; smatch m; static const string P="with every 2X3 or 3X2 subblock having "; if(r.compare(0,P.size(),P)) return false; string t=r.substr(P.size()); bool colour=false; int K=S.K,q=S.q; bool T=S.T;
  function<bool(int,int,int)> ok; function<int(int,int,int)> red; int sym=0; // sym&1: reflection of the line together with complement of the values keeps cw and ccw; sym&2: reflection alone exchanges cw and ccw (used when the rule is symmetric)

  if(regex_search(t,m,regex(", and new values 0\\.\\.(\\d+) introduced in row major order$"))){ if(stoi(m[1])!=q-1) return false; colour=true; t=m.prefix(); }
  if(regex_match(t,m,regex("exactly (one|two|three) clockwise edge increases"))){ int k=word(m[1]); sym=1; ok=[k](int w,int c,int e){ return w==k; }; red=[](int w,int c,int e){ return w; }; }
  else if(regex_match(t,m,regex("exactly (one|two|three) counterclockwise and (one|two|three) clockwise edge increases"))){ int k=word(m[1]),l=word(m[2]); sym=k==l?3:1; ok=[k,l](int w,int c,int e){ return w==l&&c==k; }; red=[](int w,int c,int e){ return w*8+c; }; }
  else if(regex_match(t,m,regex("an (un)?equal number of clockwise and counterclockwise edge increases"))){ bool un=m[1].matched; ok=[un](int w,int c,int e){ return (w==c)!=un; }; red=[](int w,int c,int e){ return w-c+8; }; }
  else if(regex_match(t,m,regex("(exactly|no more than) (one|two|three|four) equal edges"))){ bool ex=m[1]=="exactly"; int k=word(m[2]); ok=[ex,k](int w,int c,int e){ return ex?e==k:e<=k; }; red=[](int w,int c,int e){ return e; }; }
  else return false;
  // tables indexed by (w,c,e) with w+c+e = 3 or 6; rep[] gives for a reduced partial value the list of completions allowed
  static bool full[256][4][4]; memset(full,0,sizeof full); static bool alive[256]; memset(alive,0,sizeof alive); for(int w=0;w<=3;w++)for(int c=0;w+c<=3;c++){ int e=3-w-c; int u=red(w,c,e); for(int w2=0;w2<=3;w2++)for(int c2=0;w2+c2<=3;c2++) if(ok(w+w2,c+c2,e+3-w2-c2)){ full[u][w2][c2]=true; alive[u]=true; } }
  // directions: for the shape (n+1) X K clockwise = far line left to right, right side downwards, new line right to left, left side upwards; for K X (n+1) the picture is reflected: cw and ccw change places.
  A=lines(K,q,colour,[&](St&s,int pos,int v,bool first)->bool{ if(first){ s.b[pos]=v; return true; } if(s.b[FL]==2) return false; int old=s.b[pos]; if(pos){ int ol=s.b[CO1],nl=s.b[pos-1];
      { int u=s.b[S0+pos]; if(u!=NONE){ int w=(v>old)+(nl>v)+(ol>nl),c=(old>v)+(v>nl)+(nl>ol); if(T) swap(w,c); if(!full[u][w][c]) return false; } } // block of 3 lines X 2 positions finished: new sides and new edge
      { int w=(old>ol)+(v>old)+(ol>nl),c=(ol>old)+(old>v)+(nl>ol); if(T) swap(w,c); int u=red(w,c,3-w-c); s.b[S0+pos]=alive[u]?u:DEAD; }
      if(pos>=2){ int o2=s.b[CO2],n2=s.b[pos-2]; int w=(ol>o2)+(old>ol)+(v>old)+(nl>v)+(n2>nl)+(o2>n2),c=(o2>ol)+(ol>old)+(old>v)+(v>nl)+(nl>n2)+(n2>o2); if(T) swap(w,c); if(!ok(w,c,6-w-c)) return false; } }
    s.b[CO2]=s.b[CO1]; s.b[CO1]=old; s.b[pos]=v; return true; },[K,q,sym](St&s){ bool dead=false; for(int j=1;j<K;j++) dead|=s.b[S0+j]==DEAD; if(dead){ s=St(); s.b[FL]=2; return; }
    if(sym){ // states that are images of each other under a symmetry of the rule have the same number of continuations: keep the smallest image
      St best=s; for(int g=1;g<4;g++){ if((g&1)&&!(sym&1)) continue; if((g&2)&&!(sym&2)) continue; St t=s; if(g&1){ St o=t; for(int j=0;j<K;j++) t.b[j]=q-1-o.b[K-1-j]; for(int j=1;j<K;j++) t.b[S0+j]=o.b[S0+K-j]; }
        if(g&2){ St o=t; for(int j=0;j<K;j++) t.b[j]=o.b[K-1-j]; for(int j=1;j<K;j++){ int u=o.b[S0+K-j]; t.b[S0+j]=u==NONE?NONE:(u%8)*8+u/8; } } if(memcmp(t.b,best.b,sizeof t.b)<0) best=t; } s=best; } },MAXS);
  return true; }
// ---------- lexicographic templates: F(i,j) = a statistic of the 2X2 subblock (i,j); the rows of F and the columns of F are in lexicographic order.
// State: cells of the last line, the last line of F, and for neighbouring positions one bit "the two lines of F in growth direction are equal so far".
static bool modelLex(const Shape&S,Automaton&A){ const string&r=S.rest; smatch m; int K=S.K,q=S.q; bool T=S.T; string t=r; int colDir,rowDir; // +1 nondecreasing, -1 nonincreasing
  if(regex_match(r,m,regex("with (.*?) (?:in )?lexicographically nondecreasing (?:order )?columnwise and nonincreasing rowwise"))){ colDir=1; rowDir=-1; t=m[1]; } else if(regex_match(r,m,regex("with (.*) lexicographically nondecreasing rowwise and nonincreasing columnwise"))){ colDir=-1; rowDir=1; t=m[1]; } else return false;
  function<int(int,int,int,int)> f; // x sorted
  if(t=="the difference between each 2X2 subblock maximum and minimum") f=[](int a,int b,int c,int d){ return d-a; }; else if(t=="the sum of each 2X2 subblock maximum and minimum") f=[](int a,int b,int c,int d){ return a+d; };
  else if(t=="the sum of each 2X2 subblock two median terms") f=[](int a,int b,int c,int d){ return b+c; }; else if(t=="the sum of each 2X2 subblock two extreme terms minus its two median terms") f=[](int a,int b,int c,int d){ return a+d-b-c+40; };
  else if(t=="the difference of the upper median and minimum value of each 2X2 subblock") f=[](int a,int b,int c,int d){ return c-a; }; else if(t=="the difference of the upper and lower median value of each 2X2 subblock") f=[](int a,int b,int c,int d){ return c-b; };
  else if(t=="2X2 subblock sums") f=[](int a,int b,int c,int d){ return a+b+c+d; }; else return false;
  static bool swapReading=getenv("LEXSWAP")!=nullptr; if(swapReading) swap(colDir,rowDir);
  int gDir=T?colDir:rowDir,pDir=T?rowDir:colDir; // gDir: order between consecutive lines of F in growth direction; pDir: order between lines of F at neighbouring positions
  A=lines(K,q,false,[&](St&s,int pos,int v,bool first)->bool{ if(first){ s.b[pos]=v; s.b[TIE]=0; for(int j=2;j<K;j++) s.b[TIE]|=1<<(j-2); return true; } int old=s.b[pos]; if(pos==0) s.b[CMP]=0; if(pos){ int x[4]={s.b[CO1],old,s.b[pos-1],v}; sort(x,x+4); int F=f(x[0],x[1],x[2],x[3]); int g=s.b[S0+pos],l=s.b[LEFT];
      if(g==NONE) s.b[CMP]=1; if(!s.b[CMP]&&F!=g){ if((F>g?1:-1)!=gDir) return false; s.b[CMP]=1; }
      if(pos>=2&&(s.b[TIE]>>(pos-2)&1)&&F!=l){ if((F>l?1:-1)!=pDir) return false; s.b[TIE]&=~(1<<(pos-2)); }
      s.b[S0+pos]=F; s.b[LEFT]=F; }
    s.b[CO1]=old; s.b[pos]=v; return true; },[](St&s){ s.b[CMP]=0; },MAXS);
  return true; }
// ---------- images: n X K binary arrays I with I(i,j)=1 iff the 2X2 subblock (i,j) of some (n+1) X (K+1) binary array Y has strictly increasing rows and columns (lexicographically),
// where the rows and the columns of Y are in lexicographically nondecreasing order. Different Y can give the same I, so the automaton must be made deterministic:
// state = the set of all pairs (last row of Y, set of neighbouring columns of Y that are equal so far) that are possible for the rows of I seen so far. a(n) = number of paths; n0=0 (no row of I).
static bool modelImage(const string&name,const Spec&s,Automaton&A){ smatch m; string n=regex_replace(name,regex(" X "),"X"); if(!regex_search(n,m,regex("^Number of nX(\\d+) binary arrays indicating whether each 2X2 subblock of a larger binary array has lexicographically increasing rows and columns, for some larger \\(n\\+1\\)X(\\d+) binary array with rows and columns of the latter in lexicographically nondecreasing order\\.?$"))) return false;
  int K=stoi(m[1]),W=K+1; if(stoi(m[2])!=W||K>5) return false; typedef vector<int> V; auto bit=[&](int row,int j){ return row>>(W-1-j)&1; }; // column 0 = most significant bit, so row order = order of numbers
  auto tie1=[&](int row,int tie,int&out){ out=0; for(int j=0;j<K;j++) if(tie>>j&1){ int a=bit(row,j),b=bit(row,j+1); if(a>b) return false; if(a==b) out|=1<<j; } return true; };
  V st; for(int r=0;r<1<<W;r++){ int t; if(tie1(r,(1<<K)-1,t)) st.push_back(r<<K|t); } sort(st.begin(),st.end()); vector<pair<V,i64>> starts{{st,1}};
  A=build<V,VecHash>(0,starts,[&](const V&S,auto emit){ map<int,V> to; for(int x:S){ int r=x>>K,tie=x&((1<<K)-1); for(int r2=r;r2<1<<W;r2++){ int t; if(!tie1(r2,tie,t)) continue; int I=0; for(int j=0;j<K;j++){ int a=bit(r,j),b=bit(r,j+1),c=bit(r2,j),d=bit(r2,j+1); if(2*a+b<2*c+d&&2*a+c<2*b+d) I|=1<<j; } to[I].push_back(r2<<K|t); } }
    for(auto&e:to){ V&v=e.second; sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end()); emit(v,1); } },[](const V&){ return (i64)1; },400000);
  // a polynomial of degree 23 is fixed by 24 values, the data of A227087 have 23: the next value is computed here from the automaton (exactly, in 128 bits) and added to this private copy of the terms.
  for(auto&c:s.claims) for(auto&v:c.vals) if(v.first==s.offset+(long)s.terms.size()&&A.size()){ vector<u128> x(A.size(),1),y(A.size()); for(long k=0;k<v.first;k++){ for(size_t i=0;i<A.size();i++){ y[i]=0; for(auto&e:A.M[i]) y[i]+=(u128)(u64)e.second*x[e.first]; } x.swap(y); } u128 z=0; for(size_t i=0;i<A.size();i++) z+=(u128)(u64)A.start[i]*x[i]; string t; do{ t+=char('0'+(int)(z%10)); z/=10; }while(z); reverse(t.begin(),t.end()); const_cast<Spec&>(s).terms.push_back(t); break; }
  return true; }
int main(int argc,char**argv){ return runAll(argc,argv,TAG,[](const Spec&s,const string&name,Automaton&A)->bool{ if(modelImage(name,s,A)) return true; Shape S; if(!parseName(name,S)) return false;
  if(S.f>1){ Spec&w=const_cast<Spec&>(s); for(auto&t:w.terms) t=mulsmall(t,S.f); for(auto&c:w.claims) for(auto&v:c.vals) v.second=mulsmall(v.second,S.f); } // forked child: private copy
  return model22(S,A)||model23(S,A)||modelLex(S,A); }); }
