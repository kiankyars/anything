// Independent whole-number scan for full dances (2n-2 queens on n x n, everybody sees exactly two others), class by class
// from the edge to the middle, NO limit on the depth of the queens, all n <= Nmax in one go.
//
//   g++ -O3 -march=native -std=c++17 -o numbers numbers.cpp
//   ./numbers Nmax [corners]      corners = bit mask over occupied-corner numbers 0..4 to split the work (default 31 = all)
//   Environment (tests): NOSYM no symmetry, NOR5 without rules R5-R7, LOOK=k depth of rule R7 (default 3, 1 is fastest), SLOWCLOSE try every m, NOTRIPLE see J below
//   Output: for each n the number of full dances (all placements, turned and mirrored ones counted separately) and how many have a queen of depth >= 3.
//
// NOTATION. m = n-1, squares (r,c), 0 <= r,c <= m. For a queen: a <= b her distances to the nearest horizontal / vertical side in order,
// depth d = a, position y = b. Class of a row/column = distance to its side. A diagonal has a corner distance s and a main distance l, s+l = m;
// it is short (class s) if s < m/2, long (class l) if l < m/2, middle if s = l = m/2.
// A queen with d < y < m/2 stands on one of 8 places (table below, checked with coordinates in selfcheck()). Her lines: position line
// (class y), depth line (class d), first diagonal: long, class y-d; second diagonal: corner distance y+d (short of class y+d, or middle,
// or, if y+d > m/2, long of class m-y-d). d = y: she is on a main diagonal, both row and column are position lines.
//
// STATE after class x (all lines of class <= x are settled as far as queens of position <= x go). Absolute numbers, so a class with a mere coin
// does not change the state at all.
//   ed, X, EO : empty diagonals, surplus queens on diagonals, empty rows/columns so far
//   edge lines: E (no queen yet, at least one will come) F / S (queens only at the first / second side, more will come), O (queens on both sides, perhaps
//               more), X (closed, nobody comes any more)
//   U : queens seen on a long diagonal (type, class k, hands h there) that are not placed yet, or "second balls": a queen with two long diagonals is
//       seen on both; the second one is never placed but is identified with her at the end (needs m, which is unknown during the scan)
//   V : placed queens (corner, corner distance s = y+d > x of the second diagonal, promised hands p there)
//   inner lines of class 1..x that WILL get at least one more queen (decided when the line is made / whenever a queen is put on it): status by sides.
//
// PRUNING RULES, all proved here:
// (R1) Exactly four empty lines, e diagonals and 4-e rows/columns, and surplus on diagonals = e-2 (2m difference diagonals carry 2m queens: empty-surplus = 1,
//      the same for sums). So ed+EO <= 4, X <= 2-EO always.
// (R2) System A = long r-c lines (D-,D+,D0) and short r+c lines (corners TL,BR); B = the others. A queen on a short A-line of class <= K is on a long A-line of
//      class <= K too, since |r-c| <= min(r+c,2m-r-c). So fA(K) := #(queens on long A-lines of class <= K) - #(on short ones) = number of members of U and V in A >= 0. There are 2K+1
//      long and 2K+2 short A-lines of class <= K, so fA = -1 + (empty short - surplus short) + (surplus long - empty long), all of class <= K in A.  Every later event changes
//      fA or fB by one: up for an empty short/middle line or surplus on a long one, down for the opposite. At the very end (middle diagonals counted as short lines) fA = fB = g:
//      every queen lies on one r-c line and on one r+c line. Count all A-lines and all B-lines, middle ones included as short ones, middle lines l = s = m/2:
//      #(long r-c)+#(short or middle r-c) = 2m = #(long r+c)+#(short or middle r+c); subtract: fA(end) = #(long r-c)-#(short/mid r+c) = #(long r+c)-#(short/mid r-c) = fB(end).
//      Sum: 2g = -2+Es-Xs+Xl-El with Es+El = e, Xs+Xl = e-2, so g = Xl-El. (Nothing is assumed about the sign of g.)
//      allowed() asks if some choice of the future events is consistent with this.
// (R3) If ed+EO = 4 and all four edge lines are O and nobody lands at class x (no member of V has s = x), class x is a mere coin: every short diagonal of class x is
//      non-empty and can only carry edge queens of position x; each of these has two hands on her edge line, so is alone on her other three lines; so there are exactly four,
//      on four different short diagonals, four different long diagonals and four different rows/columns of class x: all of class x is used up, one queen each. The only such
//      sets in the cube of 8 places/12 lines are the two coins. The same argument holds for the middle class except that it cannot be a "coin" there (closing is computed exactly).
//      So such states are only looked at when somebody lands; if V is empty, never again (but all closings with later coins are counted when the state appears).
// (R4) n <= Nmax: an inner line of class d that will get a queen needs one of position y = k+d <= floor(Mmax/2), k = class of her first diagonal, which is in U or > x.
//      A member of V with s > floor(Mmax/2) can only end as a queen with two long diagonals: m = s+k <= Mmax, k the class of the other one.
// (R5) If X = 2-EO, no surplus is left for later. A member of V with a promise p >= 1 will have company on her second diagonal, so that diagonal has surplus and must be settled already;
//      it is not a short one of class <= x (s > x), so it is a long one of class k = m-s <= x, and there she is a member of U: type MATE, the same hands p, m = s+k <= Mmax, and m >= 2x+1.
// (R6) Let ed+EO = 4 and all four edge lines be O ("sleeping"), nobody of U on a main diagonal, and more than 2 inner lines open. By (R3) things happen only at classes where somebody of V lands.
//      Let s1 < s2 < ... be the landing classes of V. Suppose that for no i a queen can be placed at class si, even if we allow as her first diagonal a class k of U or s1..s(i-1), and as her
//      depth line an open line of the state or one of class s1..s(i-1) (position = k + class of the depth line; for old queens and old lines the kinds must fit). Then nobody
//      is placed at s1; so nobody new enters V, new members of U and new lines have class s1; so nobody is placed at s2; and so on. So V runs empty, nothing happens any more, and all the open lines
//      (their number did not go down) need a queen on the middle row or column each. Such a queen is two members of U, but U has at most fA+fB <= 4 members: at most 2 lines. Contradiction.
//      The same if V is empty from the beginning. (J > 0: at most fA+fB <= 2(2+2J) members, 2+2J lines.)
// (R7) Looking ahead: a sleeping state with more than 2 (J > 0: 2+2J) inner lines cannot be finished by coins alone (see R6), so its next landing class s1 must come (s1 <= last class below the
//      middle for Nmax) and one of the results of the step at s1 must survive the same rules. If none does, the state is dropped at once. Done up to LOOK steps deep. No new mathematics, only an earlier look.
// Nothing else is cut. The scan allows too much in one point: if three queens stand on one diagonal, it does not check which one is in the middle. So it can
// only count too many dances, never too few.
#include <bits/stdc++.h>
using namespace std;
typedef uint64_t u64; typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8;
#ifndef DEEP
#define DEEP 3
#endif
#ifndef J
#define J 0
#endif
// J > 0 is only a test: it counts dances with 2n-2-J queens (each with exactly two hands). They have 4+3J empty lines (3N occupied ones) and, with e empty diagonals,
// surplus e-2-2J on diagonals; everything else is the same. These dances do have deep queens, so brute force can check how the program treats those (compile with -DJ=1, run with NOTRIPLE=1).
static const int TE=4+3*J, XT=2+J, FM=2+2*J; // all empty lines; surplus on diagonals + empty rows and columns; bound for fA, fB
static bool notriple=false;                  // test option: no diagonal with three or more queens
// places: 0 T(d,y) 1 T'(d,m-y) 2 B(m-d,y) 3 B'(m-d,m-y) 4 L(y,d) 5 R(y,m-d) 6 L'(m-y,d) 7 R'(m-y,m-d)
// line kinds: 0 row x (top) 1 row m-x (bottom) 2 column x (left) 3 column m-x (right); sides 0 = left/top, 1 = right/bottom
static const int PK[8]={2,3,2,3,0,0,1,1}, PS[8]={0,0,1,1,0,1,0,1}, DK[8]={0,0,1,1,2,3,2,3}, DS[8]={0,1,0,1,0,0,1,1};
static const int CO[8]={0,1,2,3,0,1,2,3};               // corner of the second diagonal: 0 TL 1 TR 2 BL 3 BR
static const int LT[8]={0,2,3,1,1,3,2,0};               // first diagonal: 0 D-(r-c=-l) 1 D+(r-c=l) 2 S-(r+c=m-l) 3 S+(r+c=m+l); 4 D0 5 S0
static const int HP[4][2]={{4,5},{6,7},{0,2},{1,3}};    // the two halves (places) of a position line of kind q
static const int EP[4][2]={{0,1},{2,3},{4,6},{5,7}};    // the two places whose depth line has kind q
static const int TP[4][2]={{0,7},{3,4},{1,6},{2,5}};    // the two places on a long diagonal of type t
static const int CP[4][2]={{0,4},{1,5},{2,6},{3,7}};    // the two places at corner c
static const int MATE[4]={2,0,1,3};                     // second diagonal beyond the middle: TL->S-, TR->D-, BL->D+, BR->S+
static const int KT[4][2]={{0,2},{3,1},{1,2},{3,0}};    // types of queens whose depth line has kind q
static inline int sysT(int t){return t==0||t==1||t==4?0:1;} static inline int sysC(int c){return c==0||c==3?0:1;}

static const int NI=26; // most items in a state; the program stops with an error if a state ever needs more
static const int NB=8*(J+1)+4; // room for members of U or V during one step
struct Key{u32 h; u16 it[NI]; bool operator==(const Key&o)const{return memcmp(this,&o,sizeof(Key))==0;}};
static_assert(sizeof(Key)==4+2*NI&&sizeof(Key)%8==0,"key size");
struct Par{int ed,X,EO,deep,e[4],nu,nv,nl; struct{int t,k,h;}u[NB]; struct{int c,s,p;}v[NB]; struct{int q,k,st;}l[NI+6];};
static int Nmax,Mmax,Xm,Xlast; static bool nosym=false;
// numbers of dances are kept modulo the prime PR = 2^61-1 (exact for n <= 114); whether a deep dance exists is a separate yes/no flag, no arithmetic involved
static const u64 PR=(1ull<<61)-1; static inline u64 addm(u64 a,u64 b){a+=b;return a>=PR?a-PR:a;}
static inline u64 scale(u64 c,int w,int e){ if(e==0||w==1)return c; if(w==0)return 0; e%=61; if(!e)return c; u64 r=((c<<e)&PR)|(c>>(61-e)); return r>=PR?r-PR:r; } // c * w^e, w = 0,1,2
static u64 total[600],deepc[600]; static bool deepany[600]; static long maxitems=0;
static int GK[8][4],GF[8][4],GC[8][4],GT[8][6];

static void act(int g,int m,int r,int c,int&R,int&C){ if(g&1)c=m-c; if(g&2)r=m-r; if(g&4)swap(r,c); R=r;C=c; }
static int typeOf(int m,int r,int c,int l,bool diff){ // type of the long diagonal through (r,c), diff: r-c
  if(diff){ if(l==0)return 4; return r-c==-l?0:1; } if(l==0)return 5; return r+c==m-l?2:3; }
static void die(const char*s){fprintf(stderr,"ERROR %s\n",s);exit(1);}
static void selfcheck(){
  int m=101;
  for(int y=2;y<50;y++)for(int d=0;d<y;d++){ int q[8][2]={{d,y},{d,m-y},{m-d,y},{m-d,m-y},{y,d},{y,m-d},{m-y,d},{m-y,m-d}};
    for(int p=0;p<8;p++){ int r=q[p][0],c=q[p][1];
      auto line=[&](int k,int cl,int side,int perp){ // is (r,c) on the line of kind k, class cl, on this side at distance perp
        int row=k==0?cl:k==1?m-cl:-1,col=k==2?cl:k==3?m-cl:-1; if(row>=0){ if(r!=row)die("row"); if(c!=(side?m-perp:perp))die("side"); } else { if(c!=col)die("col"); if(r!=(side?m-perp:perp))die("side2"); } };
      line(PK[p],y,PS[p],d); line(DK[p],d,DS[p],y);
      int l=y-d; int val[4]={r-c==-l,r-c==l,r+c==m-l,r+c==m+l}; if(!val[LT[p]])die("LT");
      int s=y+d; int cv[4]={r+c==s,r-c==-(m-s),r-c==m-s,r+c==2*m-s}; if(!cv[CO[p]])die("CO");
      if(s>50){ int k=m-s; int mv[4]={r-c==-k,r-c==k,r+c==m-k,r+c==m+k}; if(!mv[MATE[CO[p]]])die("MATE"); }
      if(HP[PK[p]][PS[p]]!=p||EP[DK[p]][DS[p]]!=p)die("HP"); if(TP[LT[p]][0]!=p&&TP[LT[p]][1]!=p)die("TP"); if(CP[CO[p]][0]!=p&&CP[CO[p]][1]!=p)die("CP");
      if(KT[DK[p]][0]!=LT[p]&&KT[DK[p]][1]!=LT[p])die("KT"); } }
  for(int g=0;g<8;g++){
    for(int k=0;k<4;k++){ int r1=k==0?5:k==1?m-5:1,c1=k==2?5:k==3?m-5:1,r2=k<2?r1:m-1,c2=k<2?m-1:c1; int a,b,c,d; act(g,m,r1,c1,a,b);act(g,m,r2,c2,c,d);
      if(a==c){GK[g][k]=a==5?0:1; GF[g][k]=b>d;} else {GK[g][k]=b==5?2:3; GF[g][k]=a>c;} }
    int cr[4]={0,0,m,m},cc[4]={0,m,0,m}; for(int i=0;i<4;i++){int a,b;act(g,m,cr[i],cc[i],a,b); GC[g][i]=(a?2:0)+(b?1:0);}
    int q[6][2]={{10,17},{17,10},{10,m-17},{m-10,17},{30,30},{30,m-30}}; // squares on D-,D+,S-,S+,D0,S0 (l=7)
    for(int t=0;t<6;t++){int a,b;act(g,m,q[t][0],q[t][1],a,b); int l=t<4?7:0; bool diff=abs(a-b)==l; GT[g][t]=typeOf(m,a,b,l,diff);} }
}
static inline u16 IU(int t,int k,int h){return u16(1<<13|t<<10|h<<8|k);} static inline u16 IV(int c,int s,int p){return u16(2<<13|c<<10|p<<8|s);}
static inline u16 IL(int q,int k,int st){return u16(3<<13|q<<10|st<<8|k);}
static inline int fst(int st){return st==1?2:st==2?1:st;}
static void parse(const Key&K,Par&S){ S.ed=K.h&15;S.X=K.h>>4&7;S.EO=K.h>>7&7;for(int i=0;i<4;i++)S.e[i]=K.h>>(10+3*i)&7;S.deep=K.h>>22&1;S.nu=S.nv=S.nl=0;
  for(int i=0;i<NI&&K.it[i];i++){int w=K.it[i],tag=w>>13,a=w>>10&7,b=w>>8&3,c=w&255; if(tag==1)S.u[S.nu++]={a,c,b};else if(tag==2)S.v[S.nv++]={a,c,b};else S.l[S.nl++]={a,c,b};} }
static Key canon(const Par&S){ Key best; bool first=true; int n=S.nu+S.nv+S.nl; if(n>NI)die("too many items"); if(n>maxitems)maxitems=n;
  for(int g=0;g<8;g++){ Key K; memset(&K,0,sizeof K); int e[4]; for(int i=0;i<4;i++)e[GK[g][i]]=GF[g][i]?fst(S.e[i]):S.e[i];
    K.h=S.ed|S.X<<4|S.EO<<7|e[0]<<10|e[1]<<13|e[2]<<16|e[3]<<19|u32(S.deep)<<22|1u<<23; if(!first&&K.h>best.h)continue;
    int j=0; auto put=[&](u16 w){int i=j++; while(i>0&&K.it[i-1]<w){K.it[i]=K.it[i-1];i--;} K.it[i]=w;};
    for(int i=0;i<S.nu;i++)put(IU(GT[g][S.u[i].t],S.u[i].k,S.u[i].h)); for(int i=0;i<S.nv;i++)put(IV(GC[g][S.v[i].c],S.v[i].s,S.v[i].p));
    for(int i=0;i<S.nl;i++)put(IL(GK[g][S.l[i].q],S.l[i].k,GF[g][S.l[i].q]?fst(S.l[i].st):S.l[i].st));
    if(first||K.h<best.h||(K.h==best.h&&memcmp(K.it,best.it,2*NI)<0)){best=K;first=false;}
    if(nosym)break; }
  return best; }

struct Slot{Key k;u64 c;u32 x0;u32 pad;};
struct Table{ vector<Slot> v; vector<u32> idx; u32 mask=0;
  static u64 hash(const Key&k){ const u64*p=(const u64*)&k; u64 h=0x9E3779B97F4A7C15ull; for(size_t i=0;i<sizeof(Key)/8;i++){h^=p[i];h*=0xff51afd7ed558ccdull;h^=h>>32;} return h; }
  void rehash(u32 n){idx.assign(n,0);mask=n-1;for(u32 i=0;i<v.size();i++){u32 j=hash(v[i].k)&mask;while(idx[j])j=(j+1)&mask;idx[j]=i+1;}}
  Slot*get(const Key&k,bool&isnew){ if(v.size()*2>=idx.size())rehash(idx.empty()?1024:idx.size()*2); u32 j=hash(k)&mask; while(idx[j]){Slot&s=v[idx[j]-1]; if(s.k==k){isnew=false;return &s;} j=(j+1)&mask;}
    v.push_back({k,0,0,0}); idx[j]=v.size(); isnew=true; return &v.back(); }
  void free(){vector<Slot>().swap(v);vector<u32>().swap(idx);mask=0;} void clear(){v.clear();if(idx.size()>(1u<<22)){vector<u32>().swap(idx);mask=0;}else fill(idx.begin(),idx.end(),0);} };

static bool ALLOW[TE+1][XT+1][XT+1][FM+1][FM+1];
static bool allowed(int ed,int X,int EO,int fA,int fB){ if(ed>TE||X>XT||EO>XT||fA>FM||fB>FM)return false; return ALLOW[ed][X][EO][fA][fB]; }
static void mkallowed(){ for(int ed=0;ed<=TE;ed++)for(int X=0;X<=XT;X++)for(int EO=0;EO<=XT;EO++)for(int a=0;a<=FM;a++)for(int b=0;b<=FM;b++){ bool ok=false; int s2=a+b+2-ed+X; // = 2 (surplus long - empty long) so far
    if((s2&1)==0){ int s=s2/2; for(int f=0;EO+f<=XT;f++){int e=TE-EO-f,rE=e-ed,rX=e-2-2*J-X; if(rE<0||rX<0)continue; for(int El=0;El<=rE;El++)for(int Xl=0;Xl<=rX;Xl++){int g=J+s+Xl-El,inc=rE-El+Xl,dec=rX-Xl+El; if(g-a<=inc&&g-a>=-dec)ok=true;}} }
    ALLOW[ed][X][EO][a][b]=ok; } }
// the bound fA,fB <= 2 used in allowed(): fA(K) <= g + later decreasing events = Xl-El + (later El) + (later Xs) <= Xl + Xs = e-2 <= 2. (J > 0: g = J+Xl-El, bound J + e-2-2J <= 2+2J.)

static int wcoins(const int*e){ auto a=[&](int q,int side){return e[q]==3||e[q]==1+side;}; // one more queen on this side with two hands and unchanged status
  int w=0; if(a(0,0)&&a(3,0)&&a(1,1)&&a(2,1))w++; /* T R B' L' */ if(a(0,1)&&a(3,1)&&a(1,0)&&a(2,0))w++; /* T' R' B L */ return w; }

// ---------------------------------------------------------------- closing in the middle
static bool promisesOK(int n,int cnt,const int*p){ // n queens on a diagonal, cnt of them inner with promised hands p[]; the others are edge queens at its ends
  if(notriple&&n>=3)return false; int c[3]={0,0,0}; for(int i=0;i<cnt;i++)c[p[i]]++; if(cnt==0)return true; if(n==1)return c[0]==1; int ends=2-(n-cnt); return c[0]==0&&c[1]==ends; } // the two outer queens have one hand, the others two
static void closeAt(const Par&S,int m,u64 cnt){ // the state is the one after class x' = (m-1)/2, everything in V has s > x'
  int n=m+1;
  if(m&1){ if(S.nl||S.nu!=S.nv||S.ed+S.EO!=TE||S.X!=XT-S.EO)return; for(int i=0;i<4;i++)if(S.e[i]<3)return;
    u16 a[NB],b[NB]; for(int i=0;i<S.nu;i++){a[i]=IU(S.u[i].t,S.u[i].k,S.u[i].h); if(S.v[i].s>=m)return; b[i]=IU(MATE[S.v[i].c],m-S.v[i].s,S.v[i].p);} sort(a,a+S.nu);sort(b,b+S.nu); for(int i=0;i<S.nu;i++)if(a[i]!=b[i])return;
    total[n]=addm(total[n],cnt); if(S.deep){deepc[n]=addm(deepc[n],cnt);deepany[n]=true;} return; }
  int M=m/2; int nmain=0; for(int i=0;i<S.nu;i++)if(S.u[i].t>=4)nmain++; bool cen=nmain>0; if(cen){ if(nmain!=2)return; int a=0; for(int i=0;i<S.nu;i++)if(S.u[i].t>=4)a|=1<<(S.u[i].t-4); if(a!=3)return; }
  int nV=0; for(int i=0;i<S.nv;i++)if(S.v[i].s>M)nV++; if(S.nu!=nV+2*S.nl+nmain)return;
  // requirements on U: (type, class, hands or -1)
  struct Rq{int t,k,h,who;}; Rq rq[2*NI+NB+8]; int nr=0; for(int i=0;i<S.nl;i++){ if(S.l[i].k>=M)return; int q=S.l[i].q,k=M-S.l[i].k; static const int tt[4][2]={{0,2},{1,3},{1,2},{0,3}}; rq[nr++]={tt[q][0],k,-1,i}; rq[nr++]={tt[q][1],k,-1,i}; }
  for(int i=0;i<S.nv;i++)if(S.v[i].s>M){ if(S.v[i].s>=m)return; rq[nr++]={MATE[S.v[i].c],m-S.v[i].s,S.v[i].p,-1}; }
  int cenh=0; for(int i=0;i<S.nu;i++)if(S.u[i].t>=4)cenh+=S.u[i].h;
  int hsum[NI+6]; memset(hsum,0,sizeof hsum); bool used[NB]={0}; set<vector<int>> seen;
  bool deep=S.deep||(cen&&M>=DEEP); for(int i=0;i<S.nl;i++)if(S.l[i].k>=DEEP)deep=true;
  function<void(int,vector<int>&)> rec=[&](int i,vector<int>&asg){
    if(i<nr){ for(int j=0;j<S.nu;j++)if(!used[j]&&S.u[j].t==rq[i].t&&S.u[j].k==rq[i].k&&(rq[i].h<0||rq[i].h==S.u[j].h)){ bool dup=false; for(int jj=0;jj<j;jj++)if(!used[jj]&&S.u[jj].t==S.u[j].t&&S.u[jj].k==S.u[j].k&&S.u[jj].h==S.u[j].h)dup=true; if(dup)continue;
        used[j]=true; if(rq[i].who>=0)hsum[rq[i].who]+=S.u[j].h; asg.push_back(S.u[j].h); rec(i+1,asg); asg.pop_back(); if(rq[i].who>=0)hsum[rq[i].who]-=S.u[j].h; used[j]=false; } return; }
    if(!seen.insert(asg).second)return;
    for(int Q=0;Q<16;Q++){ // edge queens in the middle of the top, bottom, left, right edge
      bool ok=true; for(int q=0;q<4&&ok;q++){ if(Q>>q&1){if(S.e[q]==4)ok=false;} else if(S.e[q]<3)ok=false; } if(!ok)continue;
      int ed=S.ed,X=S.X,EO=S.EO; int hd[4]={0,0,0,0}; static const int ends[4][2]={{0,2},{0,3},{2,1},{1,3}}; // middle diagonals TL TR BL BR
      for(int c=0;c<4&&ok;c++){ int pr[NB],k=0; for(int i=0;i<S.nv;i++)if(S.v[i].s==M&&S.v[i].c==c)pr[k++]=S.v[i].p; int a=(Q>>ends[c][0]&1)+(Q>>ends[c][1]&1); int nn=a+k; if(nn==0)ed++; else X+=nn-1; if(!promisesOK(nn,k,pr))ok=false; if(nn>=2){hd[ends[c][0]]++;hd[ends[c][1]]++;} }
      if(!ok)continue;
      for(int o=0;o<2&&ok;o++){ // o=0 middle column (top q=0, bottom q=1), o=1 middle row (left q=2, right q=3)
        int q0=o*2,q1=o*2+1; int cntq=(Q>>q0&1)+(Q>>q1&1)+(cen?1:0); for(int i=0;i<S.nl;i++)if(S.l[i].q==q0||S.l[i].q==q1)cntq++; if(cntq==0)EO++;
        auto before=[&](int q,int d){ // queens nearer to the same end than depth d on side q
          int k=0; if(d>0&&(Q>>q&1))k++; for(int i=0;i<S.nl;i++)if(S.l[i].q==q&&S.l[i].k<d)k++; return k; };
        for(int s=0;s<2&&ok;s++){ int q=s?q1:q0; if(Q>>q&1){ int h=(cntq>1)+hd[q]+(S.e[q]&1)+(S.e[q]>>1&1); if(h!=2)ok=false; }
          for(int i=0;i<S.nl&&ok;i++)if(S.l[i].q==q){ int b=before(q,S.l[i].k); int h=(b>0)+(cntq-1-b>0)+(S.l[i].st&1)+(S.l[i].st>>1&1)+hsum[i]; if(h!=2)ok=false; } } }
      if(ok&&cen){ int h=cenh; for(int q=0;q<4;q++){ bool some=Q>>q&1; for(int i=0;i<S.nl;i++)if(S.l[i].q==q)some=true; h+=some; } if(h!=2)ok=false; }
      if(!ok||ed+EO!=TE||X!=XT-EO)continue;
      total[n]=addm(total[n],cnt); if(deep){deepc[n]=addm(deepc[n],cnt);deepany[n]=true;} } };
  vector<int> asg; rec(0,asg);
}
static bool slowclose=false; static long nclose=0;
static void closings(const Par&S,int x,u64 cnt){ int w=wcoins(S.e); int smin=1000; for(int i=0;i<S.nv;i++)smin=min(smin,S.v[i].s);
  int xhi=w?min(Xlast,smin-1):x; int mlo=2*x+1,mhi=min(Mmax,2*xhi+2); int cand[NI+NB+8],nc=0; bool all=false;
  if(slowclose)all=true; else if(S.nv){ cand[nc++]=2*S.v[0].s; for(int i=0;i<S.nu;i++)if(S.u[i].t==MATE[S.v[0].c])cand[nc++]=S.u[i].k+S.v[0].s; }
  else if(S.nu){ int j=-1; for(int i=0;i<S.nu;i++)if(S.u[i].t<4)j=i; if(j<0)all=true; else for(int i=0;i<S.nl;i++)cand[nc++]=2*(S.u[j].k+S.l[i].k); }
  else if(S.nl)return; else all=true;
  if(all){ for(int m=mlo;m<=mhi;m++){nclose++;closeAt(S,m,scale(cnt,w,(m-1)/2-x));} }
  else { sort(cand,cand+nc); nc=unique(cand,cand+nc)-cand; for(int i=0;i<nc;i++)if(cand[i]>=mlo&&cand[i]<=mhi){nclose++;closeAt(S,cand[i],scale(cnt,w,(cand[i]-1)/2-x));} } }

// ---------------------------------------------------------------- one class
struct Ent{int P; int h[8]; int ns[4]; int ed0,X0; bool ok0; int r0[8]; int cm,ne;}; // ed0, X0, r0: what happens on the short diagonals if nobody lands
 static vector<Ent>* ETAB[625];
static const vector<Ent>& edges(const int*e){ int id=e[0]+5*e[1]+25*e[2]+125*e[3]; if(ETAB[id])return *ETAB[id]; auto*V=new vector<Ent>(); ETAB[id]=V;
  struct Op{int p0,p1,h0,h1,ns;}; vector<Op> op[4];
  for(int q=0;q<4;q++){ int st=e[q]; op[q].push_back({0,0,0,0,st}); if(st==4)continue; int a=st&1,b=st>>1;
    for(int z=1;z<4;z++){int q1=z&1,q2=z>>1; int A=a|q1,Bb=b|q2; if(A&&Bb)op[q].push_back({q1,q2,a+1,b+1,3}); else for(int more=0;more<2;more++)op[q].push_back({q1,q2,a+more,b+more,more?(A?1:2):4});} }
  for(auto&o0:op[0])for(auto&o1:op[1])for(auto&o2:op[2])for(auto&o3:op[3]){ const Op*o[4]={&o0,&o1,&o2,&o3}; Ent E; E.P=0; memset(E.h,0,sizeof E.h); for(int q=0;q<4;q++){ if(o[q]->p0){E.P|=1<<EP[q][0];E.h[EP[q][0]]=o[q]->h0;} if(o[q]->p1){E.P|=1<<EP[q][1];E.h[EP[q][1]]=o[q]->h1;} E.ns[q]=o[q]->ns; }
    bool ok=true; for(int p=0;p<8&&ok;p++)if(E.P>>p&1&&E.h[p]==2)for(int r=0;r<8;r++)if(r!=p&&(E.P>>r&1)&&(CO[r]==CO[p]||LT[r]==LT[p]||PK[r]==PK[p]))ok=false; // two hands on the edge line: alone elsewhere
    if(!ok)continue; E.ed0=E.X0=0;E.ok0=true;E.cm=0;E.ne=__builtin_popcount(E.P); for(int p=0;p<8;p++)if(E.P>>p&1)E.cm|=1<<CO[p]; int hs[4]; for(int k=0;k<4;k++){int n=(E.P>>CP[k][0]&1)+(E.P>>CP[k][1]&1); if(n==0)E.ed0++;else E.X0+=n-1; hs[k]=n>=2;} for(int p=0;p<8;p++){E.r0[p]=0; if(E.P>>p&1){E.r0[p]=2-E.h[p]-hs[CO[p]]; if(E.r0[p]<0)E.ok0=false;}} if(E.ed0>TE||E.X0>XT)continue; V->push_back(E); }
  return *V; }
static Table NT; static long nexp=0,ngen=0;
static bool deadN(const Par&S,int x){ // rule R4
  for(int i=0;i<S.nl;i++){ int d=S.l[i].k,q=S.l[i].q; if(x+1+d<=Xm)continue; bool ok=false; for(int j=0;j<S.nu&&!ok;j++)if(S.u[j].t==KT[q][0]||S.u[j].t==KT[q][1]){int y=S.u[j].k+d; if(y>x&&y<=Xm)ok=true;} if(!ok)return true; }
  for(int i=0;i<S.nv;i++){ int s=S.v[i].s; if(s<=Xm||s+x+1<=Mmax)continue; bool ok=false; for(int j=0;j<S.nu&&!ok;j++)if(S.u[j].t==MATE[S.v[i].c]&&S.u[j].h==S.v[i].p&&S.u[j].k+s<=Mmax&&S.u[j].k+s>2*x)ok=true; if(!ok)return true; }
  return false; }
static bool nor5=false; // switch rules R5, R6 off (test)
static bool deadS(const Par&S,int x){ // rules R5, R6
  if(S.X==XT-S.EO)for(int i=0;i<S.nv;i++)if(S.v[i].p>0){ bool ok=false; for(int j=0;j<S.nu&&!ok;j++)if(S.u[j].t==MATE[S.v[i].c]&&S.u[j].h==S.v[i].p&&S.u[j].k+S.v[i].s<=Mmax&&S.u[j].k+S.v[i].s>2*x)ok=true; if(!ok)return true; }
  if(S.nl<=FM||S.ed+S.EO!=TE||S.e[0]!=3||S.e[1]!=3||S.e[2]!=3||S.e[3]!=3)return false;
  for(int j=0;j<S.nu;j++)if(S.u[j].t>=4)return false;
  int s[NB],r=0; for(int i=0;i<S.nv;i++)s[r++]=S.v[i].s; sort(s,s+r); r=unique(s,s+r)-s;
  for(int i=0;i<r;i++){ for(int j=0;j<S.nu;j++)for(int l=0;l<S.nl;l++)if(S.u[j].k+S.l[l].k==s[i]&&(KT[S.l[l].q][0]==S.u[j].t||KT[S.l[l].q][1]==S.u[j].t))return false;
    for(int a=0;a<i;a++){ for(int l=0;l<S.nl;l++)if(s[a]+S.l[l].k==s[i])return false; for(int j=0;j<S.nu;j++)if(s[a]+S.u[j].k==s[i])return false; for(int b=0;b<i;b++)if(s[a]+s[b]==s[i])return false; } }
  return true; }
static int LOOK=3; struct Exp; static bool alive(int level,const Par&N,int s);
struct Exp{ int level=0; bool found=false; const Par*S; int x; u64 cnt; int nla[4]; int lp[4][NB]; int nR; int R[NB]; int opt[NB];
  struct Sv{const Ent*E; int ed,X; const int*r; int rr[8];}; vector<Sv> sv;
  void go(const Par&s,int xx,u64 c){ S=&s;x=xx;cnt=c;found=false; if(!level)nexp++; memset(nla,0,sizeof nla);nR=0; for(int i=0;i<s.nv;i++){ if(s.v[i].s==x){int k=s.v[i].c;lp[k][nla[k]++]=s.v[i].p;} else R[nR++]=i; }
    sv.clear(); if(nR==s.nv){ int a=TE-s.EO-s.ed,b=XT-s.EO-s.X; for(const Ent&E:edges(s.e))if(E.ed0<=a&&E.X0<=b&&E.ok0){sv.emplace_back();Sv&z=sv.back();z.E=&E;z.ed=s.ed+E.ed0;z.X=s.X+E.X0;z.r=E.r0;} if(!sv.empty())place(0); return; }
    int lm=0,nl0=s.nv-nR; for(int k=0;k<4;k++)if(nla[k])lm|=1<<k; int fe=TE-s.EO-s.ed,fx=XT-s.EO-s.X;
    for(const Ent&E:edges(s.e)){ int cov=__builtin_popcount(E.cm|lm); if(4-cov>fe||E.ne+nl0-cov>fx)continue; Sv z;z.E=&E;z.ed=s.ed;z.X=s.X;bool ok=true; int hs[4];
      for(int k=0;k<4&&ok;k++){int n=nla[k]+(E.P>>CP[k][0]&1)+(E.P>>CP[k][1]&1); if(n==0)z.ed++;else z.X+=n-1; hs[k]=n>=2; if(!promisesOK(n,nla[k],lp[k]))ok=false;}
      if(!ok||z.ed+s.EO>TE||z.X>XT-s.EO)continue; for(int p=0;p<8;p++)if(E.P>>p&1){z.rr[p]=2-E.h[p]-hs[CO[p]]; if(z.rr[p]<0)ok=false;} if(ok){z.r=nullptr;sv.push_back(z);} } for(Sv&z:sv)z.r=z.rr;
    if(!sv.empty())place(0); }
  // which waiting queens are placed, and where
  struct Pl{int p,c,d,h,li;}; Pl pl[NB]; // ball index -> place (or corner c for a main ball), depth, hands so far, depth line
  void place(int i){ if(found)return; const Par&s=*S; if(i==s.nu){lines();return;} opt[i]=0; bool same=i>0&&s.u[i].t==s.u[i-1].t&&s.u[i].k==s.u[i-1].k&&s.u[i].h==s.u[i-1].h; if(!same||opt[i-1]==0)place(i+1);
    int t=s.u[i].t,d=x-s.u[i].k; if(d<1)return;
    for(int o=1;o<=2;o++){ if(same&&opt[i-1]>o)continue; bool clash=false; for(int j=0;j<i;j++)if(opt[j]==o&&s.u[j].t==t&&s.u[j].k==s.u[i].k)clash=true; if(clash)continue;
      if(t<4){ int p=TP[t][o-1],li=-1; for(int j=0;j<s.nl;j++)if(s.l[j].q==DK[p]&&s.l[j].k==d)li=j; if(li<0)continue; pl[i]={p,CO[p],d,s.u[i].h,li}; }
      else { int c=t==4?(o==1?0:3):(o==1?1:2); pl[i]={-1,c,d,s.u[i].h,-1}; }
      opt[i]=o; place(i+1); } opt[i]=0; }
  int nst[NI+6]; // new status of the old inner lines, -1 closed
  int half[8][NB],nh[8]; int tot[NB];
  void lines(){ const Par&s=*S; int tl[NI+6],nt=0; for(int j=0;j<s.nl;j++)nst[j]=s.l[j].st; int on[NI+6][2]; for(int j=0;j<s.nl;j++)on[j][0]=on[j][1]=-1;
    for(int p=0;p<8;p++)nh[p]=0; bool any=false;
    for(int i=0;i<s.nu;i++)if(opt[i]){any=true; if(pl[i].li>=0){int j=pl[i].li; if(on[j][0]<0&&on[j][1]<0)tl[nt++]=j; if(on[j][DS[pl[i].p]]>=0)return; on[j][DS[pl[i].p]]=i; int p=pl[i].p; half[p][nh[p]++]=i;} }
    for(int p=0;p<8;p++)sort(half[p],half[p]+nh[p],[&](int a,int b){return pl[a].d<pl[b].d;});
    for(int i=0;i<s.nu;i++)if(opt[i]&&pl[i].li<0)for(int z=0;z<2;z++){int p=CP[pl[i].c][z];half[p][nh[p]++]=i;}
    for(int mask=0;mask<1<<nt;mask++){ bool ok=true; for(int i=0;i<s.nu;i++)tot[i]=s.u[i].h;
      for(int z=0;z<nt;z++){int j=tl[z],more=mask>>z&1,a=s.l[j].st&1,b=s.l[j].st>>1; int q1=on[j][0],q2=on[j][1]; if(q1>=0)tot[q1]+=a+(more||b||q2>=0); if(q2>=0)tot[q2]+=b+(more||a||q1>=0); nst[j]=more?((a||q1>=0)|(b||q2>=0)<<1):-1;}
      for(int i=0;i<s.nu;i++)if(opt[i]&&tot[i]>2)ok=false; if(!ok)continue;
      for(auto&z:sv){pos(z,0,z.ed,z.X,s.EO,any); if(found)return;} } }
  int needL[8]; int insm; int nwl[4];
  void pos(const Sv&z,int q,int ed,int X,int EO,bool any){ if(found)return; if(q==4){starts(z,0,ed,X,EO,any,0);return;}
    int f=HP[q][0],g=HP[q][1],ef=z.E->P>>f&1,eg=z.E->P>>g&1,n1=nh[f]+ef,n2=nh[g]+eg;
    for(int ins=0;ins<2;ins++){ if(ins&&x+1>Xm)break;
      if(n1+n2==0){ if(ins==0){ if(EO+1>XT||ed+EO+1>TE||X>XT-1-EO)continue; nwl[q]=-1; pos(z,q+1,ed,X,EO+1,any);} else {nwl[q]=0;pos(z,q+1,ed,X,EO,any);} continue; }
      bool ok=true; if(ef){int h=n1>1||n2>0||ins; needL[f]=z.r[f]-h; if(needL[f]<0||needL[f]>1)ok=false;} if(eg){int h=n2>1||n1>0||ins; needL[g]=z.r[g]-h; if(needL[g]<0||needL[g]>1)ok=false;} if(!ok)continue;
      int sv0[NB]; memcpy(sv0,tot,sizeof tot);
      for(int i=0;i<nh[f];i++){int rk=i+ef; int b=half[f][i]; tot[b]+=(rk>0)+(rk<n1-1||n2>0||ins); if(tot[b]>2)ok=false;} for(int i=0;i<nh[g];i++){int rk=i+eg; int b=half[g][i]; tot[b]+=(rk>0)+(rk<n2-1||n1>0||ins); if(tot[b]>2)ok=false;}
      if(ok){ nwl[q]=ins?((n1>0)|(n2>0)<<1):-1; pos(z,q+1,ed,X,EO,any); } memcpy(tot,sv0,sizeof tot); } }
  int st[4];
  void starts(const Sv&z,int t,int ed,int X,int EO,bool any,int ns){ if(found)return; if(ed+EO>TE||X>XT-EO)return; if(t==4){finish(z,ed,X,EO,any,ns);return;}
    int a=TP[t][0],b=TP[t][1],ea=z.E->P>>a&1,eb=z.E->P>>b&1;
    if(ea+eb==0){ for(int j=0;j<=XT+1;j++){if(notriple&&j>2)break; st[t]=j; starts(z,t+1,ed+(j==0),X+(j>1?j-1:0),EO,any,ns+j);} return; }
    int nd=ea?needL[a]:needL[b]; if(ea&&eb&&needL[b]!=nd)return;
    if(ea+eb==2){ if(nd!=1)return; for(int j=0;j<=XT-1;j++){if(notriple&&j>0)break;st[t]=j;starts(z,t+1,ed,X+1+j,EO,any,ns+j);} }
    else if(nd==0){st[t]=0;starts(z,t+1,ed,X,EO,any,ns);} else for(int j=1;j<=XT;j++){if(notriple&&j>1)break;st[t]=j;starts(z,t+1,ed,X+j,EO,any,ns+j);} }
  void finish(const Sv&z,int ed,int X,int EO,bool any,int ns){ const Par&s=*S; Par N; 
    int fA=0,fB=0; N.ed=ed;N.X=X;N.EO=EO;N.deep=s.deep;for(int q=0;q<4;q++)N.e[q]=z.E->ns[q]; N.nu=N.nv=N.nl=0;
    for(int i=0;i<nR;i++){N.v[N.nv++]=s.v[R[i]]; (sysC(s.v[R[i]].c)?fB:fA)++;}
    for(int i=0;i<s.nu;i++){ if(!opt[i]){N.u[N.nu++]=s.u[i];(sysT(s.u[i].t)?fB:fA)++;} else {N.v[N.nv].c=pl[i].c;N.v[N.nv].s=x+pl[i].d;N.v[N.nv].p=2-tot[i];N.nv++;(sysC(pl[i].c)?fB:fA)++; if(pl[i].d>=DEEP)N.deep=1;} }
    for(int t=0;t<4;t++)(sysT(t)?fB:fA)+=st[t]; if(fA>FM||fB>FM)return; if(!allowed(ed,X,EO,fA,fB))return;
    for(int t=0;t<4;t++)if(st[t]){ int e=(z.E->P>>TP[t][0]&1)+(z.E->P>>TP[t][1]&1),n=e+st[t]; for(int j=0;j<st[t];j++){int h=n==1?0:j<2-e?1:2; N.u[N.nu].t=t;N.u[N.nu].k=x;N.u[N.nu].h=h;N.nu++;} }
    for(int j=0;j<s.nl;j++)if(nst[j]>=0){N.l[N.nl]=s.l[j];N.l[N.nl].st=nst[j];N.nl++;} for(int q=0;q<4;q++)if(nwl[q]>=0){N.l[N.nl].q=q;N.l[N.nl].k=x;N.l[N.nl].st=nwl[q];N.nl++;}
    if(!any&&nR==s.nv&&ns==0&&N.nl==s.nl&&ed==s.ed&&X==s.X&&EO==s.EO&&!memcmp(N.e,s.e,sizeof N.e)){ bool sameL=true; for(int q=0;q<4;q++)if(nwl[q]>=0)sameL=false; if(sameL)return; } // a mere coin: state unchanged, counted by wcoins
#ifdef CHECK
    { int hu=0,hv=0,E2=2*EO; for(int i=0;i<N.nu;i++)hu+=N.u[i].h; for(int i=0;i<N.nv;i++)hv+=N.v[i].p; for(int q=0;q<4;q++)E2+=N.e[q]==0?2:N.e[q]<3?1:0; for(int i=0;i<N.nl;i++)E2+=N.l[i].st==0?2:N.l[i].st<3?1:0;
      if(E2!=N.nu-N.nv+2+ed-3*X+hu-hv)die("hand identity"); if((fA+fB+2-ed+X)&1)die("parity"); }
#endif
    if(deadN(N,x)||(!nor5&&deadS(N,x)))return;
    if(level<LOOK&&N.nl>FM&&N.nv&&ed+EO==TE&&N.e[0]==3&&N.e[1]==3&&N.e[2]==3&&N.e[3]==3){ int s1=N.v[0].s; for(int i=1;i<N.nv;i++)s1=min(s1,N.v[i].s); if(s1>Xlast||!alive(level+1,N,s1))return; }
    if(level){found=true;return;}
    ngen++; Key K=canon(N); bool nw; Slot*p=NT.get(K,nw); p->c=addm(p->c,cnt); }
};
static Exp EX; static Exp LA[8];
static bool alive(int level,const Par&N,int s){ Exp&E=LA[level]; E.level=level; E.go(N,s,1); return E.found; }
static void start(int cm){ // class 0
  for(int C=0;C<16;C++){ if(!(cm>>__builtin_popcount(C)&1))continue; int c[4]; for(int i=0;i<4;i++)c[i]=C>>i&1;
    for(int j1=0;j1<=XT+1;j1++)for(int j2=0;j2<=XT+1;j2++){ int n1=c[0]+c[3]+j1,n2=c[1]+c[2]+j2; int ed=4-__builtin_popcount(C)+(n1==0)+(n2==0),X=max(0,n1-1)+max(0,n2-1); if(ed>TE||X>XT||(notriple&&(n1>2||n2>2)))continue;
      // edge lines: kind 0 row 0 (TL,TR), 1 row m (BL,BR), 2 col 0 (TL,BL), 3 col m (TR,BR)
      static const int ec[4][2]={{0,1},{2,3},{0,2},{1,3}};
      for(int ch=0;ch<16;ch++){ Par N; memset(&N,0,sizeof N); int hc[4]={0,0,0,0}; bool ok=true; int EO=0; for(int q=0;q<4;q++){ int a=c[ec[q][0]],b=c[ec[q][1]],more=ch>>q&1; if(a&&b){ if(more){ok=false;break;} N.e[q]=3;hc[ec[q][0]]++;hc[ec[q][1]]++; } else if(a||b){ N.e[q]=more?(a?1:2):4; if(more)hc[a?ec[q][0]:ec[q][1]]++; } else { if(more)N.e[q]=0; else {N.e[q]=4;EO++;} } }
        if(!ok||ed+EO>TE||X>XT-EO)continue; for(int i=0;i<4;i++)if(c[i]){int n=(i==0||i==3)?n1:n2; if(hc[i]+(n>=2)!=2)ok=false;} if(!ok)continue;
        N.ed=ed;N.X=X;N.EO=EO; for(int j=0;j<j1;j++){int h=n1==1?0:j<2-(n1-j1)?1:2; N.u[N.nu++]={4,0,h};} for(int j=0;j<j2;j++){int h=n2==1?0:j<2-(n2-j2)?1:2; N.u[N.nu++]={5,0,h};}
        if(!allowed(ed,X,EO,j1,j2))continue; Key K=canon(N); bool nw; NT.get(K,nw)->c+=1; } } } }
int main(int argc,char**argv){
  Nmax=argc>1?atoi(argv[1]):13; int cm=argc>2?atoi(argv[2]):31; nosym=getenv("NOSYM")!=0; slowclose=getenv("SLOWCLOSE")!=0; notriple=getenv("NOTRIPLE")!=0; nor5=getenv("NOR5")!=0; if(getenv("LOOK"))LOOK=min(7,atoi(getenv("LOOK"))); if(nor5)LOOK=0; if(Nmax>250)die("Nmax"); Mmax=Nmax-1; Xm=Mmax/2; Xlast=(Mmax-1)/2; selfcheck(); mkallowed();
  vector<Table> aw(2*Xm+3),sl(2*Xm+3); vector<Slot> Z,Z2; double t0=clock();
  auto arrive=[&](int x){ size_t sleeping=0,awake=0; Z2.clear(); for(Slot&s:NT.v){ Par S; parse(s.k,S); closings(S,x,s.c); if(x>=Xlast)continue; int w=wcoins(S.e); s.x0=x; if(!w){Z2.push_back(s);continue;} int smin=0; for(int i=0;i<S.nv;i++)smin=smin?min(smin,S.v[i].s):S.v[i].s;
      bool sleep=S.ed+S.EO==TE&&S.e[0]==3&&S.e[1]==3&&S.e[2]==3&&S.e[3]==3; if(sleep&&(smin==0||smin>Xlast))continue; Table&T=sleep?sl[smin]:aw[smin]; bool nw; Slot*p=T.get(s.k,nw); if(nw){p->c=s.c;p->x0=x;} else {p->c=addm(scale(p->c,w,x-p->x0),s.c);p->x0=x;} }
    Z.swap(Z2); for(auto&T:aw)awake+=T.v.size(); for(auto&T:sl)sleeping+=T.v.size(); size_t mem=0; for(auto&T:aw)mem+=T.v.capacity()*sizeof(Slot)+T.idx.size()*4; for(auto&T:sl)mem+=T.v.capacity()*sizeof(Slot)+T.idx.size()*4;
    fprintf(stderr,"class %d: new %zu, one-shot %zu, awake %zu, sleeping %zu, mem %zu MB, expanded %ld, generated %ld, closings tried %ld, %.1f s\n",x,NT.v.size(),Z.size(),awake,sleeping,mem>>20,nexp,ngen,nclose,(clock()-t0)/CLOCKS_PER_SEC); NT.clear(); };
  start(cm); arrive(0);
  for(int x=1;x<=Xlast;x++){ auto run=[&](Slot&s){ Par S; parse(s.k,S); u64 c=scale(s.c,wcoins(S.e),x-1-s.x0); EX.go(S,x,c); };
    for(auto&s:Z)run(s); for(auto&T:aw)for(auto&s:T.v)run(s); if(x<(int)sl.size()){for(auto&s:sl[x].v)run(s); sl[x].free();} if(x<(int)aw.size())aw[x].free();
    arrive(x); }
  printf("Nmax %d, corner sets %d, most items in a state %ld\n",Nmax,cm,maxitems);
  for(int n=3;n<=Nmax;n++){ u64 rec=PR; if(n>=5&&n%2)rec=(scale(24,2,(n-3)/2)+PR-8*n)%PR; else if(n>=8)rec=addm(scale(8,2,(n-8)/2),8); bool big=n>=115; printf("n %d placements %llu%s%s with a queen of depth >= %d: %llu%s\n",n,(unsigned long long)total[n],big?" (mod 2^61-1)":"",cm==31&&rec!=PR?(rec==total[n]?" = recipe,":" DIFFERENT FROM THE RECIPE,"):"",DEEP,(unsigned long long)deepc[n],deepany[n]?"  <<<<<< FOUND":""); }
}
