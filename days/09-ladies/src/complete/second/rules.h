// Independent second program for "Theorem B" (full dances of queens).  File 1: geometry and the class step.
// Everything about squares and lines is computed from sample coordinates on a big board, not typed in as a table.
#pragma once
#include <vector>
#include <string>
#include <array>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <functional>
using std::vector; using std::string; using std::pair; using std::array;

// status of a row or column of class k after class x: queens at distance <= x from its two ends
enum { E=0,   // none
       F=1,   // on end 0 only, and at least one more further inside
       S=2,   // on end 1 only, and at least one more further inside
       B=3,   // on both ends
       Z=4 }; // on one end only and nobody inside: closed for ever
// line kinds: 0 row near top, 1 row near bottom, 2 column near left, 3 column near right. ends of rows: 0 left 1 right; of columns: 0 top 1 bottom
// long diagonal types (offset s = class): 0: r-c=-s, 1: r-c=+s, 2: r+c-m=-s, 3: r+c-m=+s, 4: r-c=0, 5: r+c-m=0
// corners: 0 TL 1 TR 2 BL 3 BR

static const int MM=100000;
struct SqT{int posKind,posSide,depKind,depSide,type,corner;};
static SqT SQ[8];
static int mateType[4][2], mainType[4];
static int gKind[8][4], gSide[8][4][2], gType[8][6], gCorner[8][4];
static int EC[256][4], ET[256][4];
static int coinA=-1, coinB=-1;

static int typeOf(bool diff,int v){ if(diff) return v<0?0:v>0?1:4; return v<0?2:v>0?3:5; }
static void die(const char*s){ fprintf(stderr,"FATAL %s\n",s); exit(1); }
static void g4(int g,int&r,int&c){ if(g&1) std::swap(r,c); if(g&2) r=MM-r; if(g&4) c=MM-c; }

static void buildGeometry(){
  int id=0;
  for(int rs=0;rs<2;rs++)for(int cs=0;cs<2;cs++)for(int pc=0;pc<2;pc++){
    int y=1000,d=10, rd=pc?d:y, cd=pc?y:d;
    int r=rs?MM-rd:rd, c=cs?MM-cd:cd, dd=r-c, ss=r+c-MM; int t;
    if(abs(dd)==y-d){ t=typeOf(true,dd); if(abs(ss)!=MM-y-d) die("geo1"); }
    else { if(abs(ss)!=y-d||abs(dd)!=MM-y-d) die("geo2"); t=typeOf(false,ss); }
    SQ[id++]={pc?2+cs:rs, pc?rs:cs, pc?rs:2+cs, pc?cs:rs, t, rs*2+cs};
  }
  for(int q=0;q<4;q++){ int rs=q>>1,cs=q&1; int rd=30000,cd=40000;
    int r=rs?MM-rd:rd,c=cs?MM-cd:cd,dd=r-c,ss=r+c-MM;
    if(abs(dd)==MM-70000){ mateType[q][0]=typeOf(true,dd); mateType[q][1]=4; }
    else { if(abs(ss)!=MM-70000) die("geo3"); mateType[q][0]=typeOf(false,ss); mateType[q][1]=5; }
    r=rs?MM-700:700; c=cs?MM-700:700; if(r==c) mainType[q]=4; else { if(r+c!=MM) die("geo4"); mainType[q]=5; } }
  for(int g=0;g<8;g++){
    for(int k=0;k<4;k++)for(int s=0;s<2;s++){ int a=10,p=100,r,c;
      if(k<2){ r=k?MM-a:a; c=s?MM-p:p; } else { c=(k-2)?MM-a:a; r=s?MM-p:p; }
      g4(g,r,c);
      if(std::min(r,MM-r)==10){ gKind[g][k]=r==10?0:1; gSide[g][k][s]=c==100?0:1; }
      else { if(std::min(c,MM-c)!=10) die("geo5"); gKind[g][k]=c==10?2:3; gSide[g][k][s]=r==100?0:1; } }
    int pt[6][2]={{3000,3500},{3500,3000},{3000,MM-3500},{3500,MM-3000},{3000,3000},{3000,MM-3000}};
    for(int t=0;t<6;t++){ int r=pt[t][0],c=pt[t][1]; 
      { int dd=r-c,ss=r+c-MM; int tt= abs(dd)<=500?typeOf(true,dd):typeOf(false,ss); if(tt!=t) die("geo6"); }
      g4(g,r,c); int dd=r-c,ss=r+c-MM; gType[g][t]= abs(dd)<=500?typeOf(true,dd):typeOf(false,ss); }
    for(int q=0;q<4;q++){ int r=(q>>1)?MM-1:1,c=(q&1)?MM-1:1; g4(g,r,c); gCorner[g][q]=(r==1?0:2)+(c==1?0:1); }
  }
  for(int P=0;P<256;P++){ for(int q=0;q<4;q++) EC[P][q]=ET[P][q]=0;
    int line[4]={0,0,0,0}, edgeN[4]={0,0,0,0};
    for(int i=0;i<8;i++) if(P>>i&1){ EC[P][SQ[i].corner]++; ET[P][SQ[i].type]++; line[SQ[i].posKind]++; edgeN[SQ[i].depKind]++; }
    bool ok=true; for(int q=0;q<4;q++) if(EC[P][q]!=1||ET[P][q]!=1||line[q]!=1) ok=false;
    if(ok){ if(coinA<0) coinA=P; else if(coinB<0) coinB=P; else die("three coins"); } }
  if(coinB<0) die("coins");
}

// put one more queen on a line, at end 'side', nearer to the middle than all queens put before; she gets h hands on this line. returns new status or -1
static inline int put(int st,int side,int h){
  switch(st){
    case E: if(h==0) return Z; if(h==1) return side?S:F; return -1;
    case F: if(side==0){ if(h==2) return F; if(h==1) return Z; return -1; } return h==1?B:-1;
    case S: if(side==1){ if(h==2) return S; if(h==1) return Z; return -1; } return h==1?B:-1;
    case B: return h==2?B:-1;
  }
  return -1;
}

struct Lab{ int ed=0,X=0,deep=0; array<int,4> edge{{0,0,0,0}}; vector<pair<int,int>> ln,U,V; int wild=0; };  // wild: bit k = lines of kind k with status B are allowed for every class (a relaxation: more states, never fewer)
struct LC{ vector<pair<int,int>> t; int k; bool eq; };   // sum coef*quantity + k  == 0  or >= 0
static inline bool sysA_type(int t){ return t==0||t==1||t==4; }
static inline bool sysA_corner(int q){ return q==0||q==3; }

struct Mode{ int edmax=4, xmax=2; bool strict=true; int onlyP=-1; const int*onlyN=nullptr; };   // onlyP, onlyN: used by the tests only
static bool okB[3][3][5][3];

// budget table: is there any list of future events (empty / surplus diagonals) that ends correctly? pure counting, both parities of m
static void buildBudget(){
  for(int fA=0;fA<3;fA++)for(int fB=0;fB<3;fB++)for(int ed=0;ed<5;ed++)for(int X=0;X<3;X++){
    bool ok=false; int w=ed-X+fA-fB; 
    if(((w%2)+2)%2==0){ int a=w/2, b=ed-X-a;   // a = empty-surplus on sum diagonals so far, b = the same for differences
      int rE=4-ed,rX=2-X;
      for(int EsA=0;EsA<=rE&&!ok;EsA++)for(int ElA=0;EsA+ElA<=rE&&!ok;ElA++)for(int EsB=0;EsA+ElA+EsB<=rE&&!ok;EsB++)for(int ElB=0;EsA+ElA+EsB+ElB<=rE&&!ok;ElB++)
      for(int XsA=0;XsA<=rX&&!ok;XsA++)for(int XlA=0;XsA+XlA<=rX&&!ok;XlA++)for(int XsB=0;XsA+XlA+XsB<=rX&&!ok;XsB++)for(int XlB=0;XsA+XlA+XsB+XlB<=rX&&!ok;XlB++){
        int A=fA+EsA-XsA+XlA-ElA, BB=fB+EsB-XsB+XlB-ElB; if(A<0||BB<0||A>2||BB>2) continue;
        int a1=a+EsA+ElB-XsA-XlB, b1=b+EsB+ElA-XsB-XlA;
        if(a1==1&&b1==1&&A==BB) ok=true;                       // m odd
        int rE1=rE-EsA-ElA-EsB-ElB, rX1=rX-XsA-XlA-XsB-XlB;     // m even: the four middle diagonals
        for(int Eq=0;Eq<=2&&Eq<=rE1&&!ok;Eq++)for(int Ed=0;Ed<=2&&Eq+Ed<=rE1&&!ok;Ed++)for(int Xq=0;Xq<=rX1&&!ok;Xq++)for(int Xd=0;Xq+Xd<=rX1&&!ok;Xd++){
          if(a1+Eq-Xq!=1||b1+Ed-Xd!=1) continue;
          for(int g=0;g<=std::min(A,BB);g++)for(int e=0;e<=4;e++) if(2-Eq+Xq==A-g+e&&2-Ed+Xd==BB-g+e) ok=true; }
      } }
    okB[fA][fB][ed][X]=ok; }
}

struct Placed{ int u,sq,line; };        // sq 0..7: square of SQ, depth line = remembered line; sq 8+q: corner square (x,x) at corner q
// source of a new quantity: 0 = x' ; 1..N = old quantity ; 1000+i = x' + quantity i ; 2000 = 2x' ; 3000+i = 2x' - quantity i
struct Outcome{ Lab L; vector<int> src; int P; const vector<Placed>* pl; array<int,4> starts; };

static long invariantBad=0;
static inline bool invariantOK(const Lab&L){
  int e=0,f=0,hU=0,hV=0; for(int s:L.edge){ e+=s==E; f+=(s==F||s==S);} for(auto&p:L.ln){ e+=p.second==E; f+=(p.second==F||p.second==S);} 
  for(auto&p:L.U) hU+=p.second; for(auto&p:L.V) hV+=p.second;
  return 2*e+f==2+L.ed-3*L.X+(int)L.U.size()+hU-(int)L.V.size()-hV;
}
// a promise on the second diagonal needs a partner there; if no surplus is left the partner diagonal must be a long one already scanned
static bool promisesOK(const Lab&L){
  if(L.X<2) return true; bool any=false; for(auto&v:L.V) if(v.second>0) any=true; if(!any) return true;
  vector<int> used(L.U.size(),0);
  std::function<bool(size_t)> rec=[&](size_t k)->bool{ if(k==L.V.size()) return true; if(L.V[k].second==0) return rec(k+1);
    for(size_t j=0;j<L.U.size();j++) if(!used[j]&&L.U[j].second==L.V[k].second&&(L.U[j].first==mateType[L.V[k].first][0]||L.U[j].first==mateType[L.V[k].first][1])){ used[j]=1; if(rec(k+1)) return true; used[j]=0; }
    return false; };
  return rec(0);
}

template<class Dom,class Out> struct Stepper{
  const Lab&L; const Mode&md; bool skipPlain; Out&out;
  int nl,nu,nv; vector<int> land; vector<Placed> pl; 
  int c0[4],c1[4],c2[4];
  Stepper(const Lab&L_,const Mode&m_,bool sp,Out&o):L(L_),md(m_),skipPlain(sp),out(o){ nl=L.ln.size(); nu=L.U.size(); nv=L.V.size(); land.assign(nv,0); }
  int iL(int i){return 1+i;} int iU(int j){return 1+nl+j;} int iV(int k){return 1+nl+nu+k;}
  void run(const Dom&d0){ recV(0,d0); }
  bool landPossible(){ for(int q=0;q<4;q++) c0[q]=c1[q]=c2[q]=0;
    for(int k=0;k<nv;k++) if(land[k]){ int q=L.V[k].first,h=L.V[k].second; (h==0?c0:h==1?c1:c2)[q]++; }
    for(int q=0;q<4;q++){ int b=c0[q]+c1[q]+c2[q]; if(!b) continue; bool ok=false; for(int e=0;e<=2;e++) if(shortOK(q,e)) ok=true; if(!ok) return false; }
    return true; }
  // hands on one diagonal: N queens, e of them edge queens at its ends; the balls: 2-e end balls with one hand, the others with two
  bool shortOK(int q,int e){ int b=c0[q]+c1[q]+c2[q],N=b+e; if(N==0) return true; if(N==1) return b==0||c0[q]==1; return c0[q]==0&&c1[q]==2-e&&c2[q]==N-2; }
  void recV(int k,const Dom&d){
    if(k==nv){ if(landPossible()) recU(0,d); return; }
    { Dom e(d); if(e.add(LC{{{iV(k),1},{0,-1}},0,true})){ land[k]=1; recV(k+1,e); land[k]=0; } }
    { Dom e(d); if(e.add(LC{{{iV(k),1},{0,-1}},-1,false})){ land[k]=0; recV(k+1,e); } }
  }
  void recU(int j,const Dom&d){
    if(j==nu){ order(d); return; }
    recU(j+1,d);
    int t=L.U[j].first,hf=L.U[j].second;
    if(t<4){ for(int s=0;s<8;s++) if(SQ[s].type==t) for(int i=0;i<nl;i++) if(L.ln[i].first==SQ[s].depKind){
        int st=L.ln[i].second,mn=st==E?0:st==B?2:1; if(hf+mn>2) continue;
        bool dup=false; for(auto&p:pl) if(p.sq==s&&p.line==i) dup=true; if(dup) continue;
        Dom e(d); if(!e.add(LC{{{0,1},{iU(j),-1},{iL(i),-1}},0,true})) continue;
        pl.push_back({j,s,i}); recU(j+1,e); pl.pop_back(); }
      if(L.wild&&hf==0) for(int s=0;s<8;s++) if(SQ[s].type==t&&(L.wild>>SQ[s].depKind&1)){ bool dup=false; for(auto&p:pl) if(p.sq==s) dup=true; if(dup){ // two balls on the same half: different depths
            Dom e(d); }
          pl.push_back({j,s,-2}); recU(j+1,d); pl.pop_back(); } }
    else for(int q=0;q<4;q++) if(mainType[q]==t){ bool dup=false; for(auto&p:pl) if(p.sq==8+q) dup=true; if(dup) continue;
        pl.push_back({j,8+q,-1}); recU(j+1,d); pl.pop_back(); }
  }
  // order the balls on the same half of the same position line by depth (all orders)
  void order(const Dom&d){
    vector<vector<Placed>> gr; vector<Placed> last;
    for(auto&p:pl){ if(p.sq>=8){ last.push_back(p); continue; } bool f=false; for(auto&g:gr) if(g[0].sq==p.sq){ g.push_back(p); f=true; } if(!f) gr.push_back({p}); }
    vector<Placed> cur; ordRec(0,gr,last,cur,d);
  }
  void ordRec(size_t i,vector<vector<Placed>>&gr,vector<Placed>&last,vector<Placed>&cur,const Dom&d){
    if(i==gr.size()){ vector<Placed> all=cur; for(auto&p:last) all.push_back(p); deepSplit(0,all,L.deep,d); return; }
    vector<int> pm(gr[i].size()); for(size_t a=0;a<pm.size();a++) pm[a]=a;
    do{ Dom e(d); bool ok=true; for(size_t a=0;a+1<pm.size()&&ok;a++) ok=e.add(LC{{{iU(gr[i][pm[a]].u),1},{iU(gr[i][pm[a+1]].u),-1}},-1,false});
      if(ok){ size_t n0=cur.size(); for(int a:pm) cur.push_back(gr[i][a]); ordRec(i+1,gr,last,cur,e); cur.resize(n0); }
    }while(std::next_permutation(pm.begin(),pm.end()));
  }
  void deepSplit(size_t i,vector<Placed>&all,int deep,const Dom&d){
    if(i==all.size()||deep){ outcomes(all,deep,d); return; }
    // depth = x' - s for a ball on a depth line, x' for a ball on a main diagonal
    LC lo,hi; if(all[i].sq>=8){ lo=LC{{{0,-1}},DEEPAT-1,false}; hi=LC{{{0,1}},-DEEPAT,false}; } else { int u=iU(all[i].u); lo=LC{{{0,-1},{u,1}},DEEPAT-1,false}; hi=LC{{{0,1},{u,-1}},-DEEPAT,false}; }
    { Dom e(d); if(e.add(lo)) deepSplit(i+1,all,0,e); }
    { Dom e(d); if(e.add(hi)) outcomes(all,1,e); }
  }
  static int DEEPAT; long nCh=0;
  // ---- label part
  void outcomes(vector<Placed>&all,int deep,const Dom&d){
    int nb=all.size(); vector<int> gone(nu,0); for(auto&p:all) gone[p.u]=1;
    int fA0=0,fB0=0; for(int j=0;j<nu;j++) if(!gone[j]) (sysA_type(L.U[j].first)?fA0:fB0)++;
    for(int k=0;k<nv;k++) if(!land[k]) (sysA_corner(L.V[k].first)?fA0:fB0)++;
    for(auto&p:all) (sysA_corner(p.sq>=8?p.sq-8:SQ[p.sq].corner)?fA0:fB0)++;
    if(md.strict&&(fA0>2||fB0>2)) return;
    typename Out::Ctx ctx(d);
    bool anyLand=false; for(int k=0;k<nv;k++) if(land[k]) anyLand=true;
    for(int P=0;P<256;P++){
      if(md.onlyP>=0&&P!=md.onlyP) continue;
      int ed=L.ed,X=L.X; bool ok=true; int Nc[4];
      for(int q=0;q<4&&ok;q++){ int e=EC[P][q]; if(!shortOK(q,e)){ ok=false; break; } Nc[q]=c0[q]+c1[q]+c2[q]+e; if(Nc[q]==0) ed++; else X+=Nc[q]-1; }
      if(!ok||ed>md.edmax||X>md.xmax) continue;
      int n[4],Nt[4];
      std::function<void(int,int,int,int,int)> startRec=[&](int t,int ed2,int X2,int fA,int fB){
        if(t<4){ for(n[t]=0;n[t]<=md.xmax+1;n[t]++){ Nt[t]=n[t]+ET[P][t]; int X3=X2+(Nt[t]>1?Nt[t]-1:0), ed3=ed2+(Nt[t]==0); if(X3>md.xmax) break; if(md.onlyN&&n[t]!=md.onlyN[t]) continue;
            int a=fA,b=fB; (t<2?a:b)+=n[t]; if(md.strict&&(a>2||b>2)) break; if(ed3>md.edmax) continue; startRec(t+1,ed3,X3,a,b); } return; }
        if(md.strict&&!okB[fA][fB][ed2][X2]) return;
        Work w; w.edge=L.edge; w.pos={{E,E,E,E}}; w.ln.resize(nl); for(int i=0;i<nl;i++) w.ln[i]=L.ln[i].second; w.prom.assign(nb,0);
        int need[8]; for(int i=0;i<8;i++) if(P>>i&1) need[i]=2-(Nc[SQ[i].corner]>=2)-(Nt[SQ[i].type]>=2);
        puts(0,P,need,all,w,[&](const Work&w2){
          bool starts=n[0]||n[1]||n[2]||n[3];
          if(skipPlain&&!anyLand&&nb==0&&!starts&&ed2==L.ed&&X2==L.X&&(P==coinA||P==coinB)&&w2.edge==L.edge&&w2.pos==array<int,4>{{Z,Z,Z,Z}}) return;
          Outcome o; Lab&N=o.L; N.ed=ed2; N.X=X2; N.deep=deep; N.edge=w2.edge; N.wild=L.wild; o.P=P; o.pl=&all; for(int t=0;t<4;t++) o.starts[t]=n[t];
          o.src.push_back(0);
          for(int i=0;i<nl;i++) if(w2.ln[i]!=Z){ N.ln.push_back({L.ln[i].first,w2.ln[i]}); o.src.push_back(iL(i)); }
          for(int k=0;k<4;k++) if(w2.pos[k]!=Z){ N.ln.push_back({k,w2.pos[k]}); o.src.push_back(0); }
          for(int j=0;j<nu;j++) if(!gone[j]){ N.U.push_back(L.U[j]); o.src.push_back(iU(j)); }
          for(int t=0;t<4;t++){ int e=ET[P][t],Nn=Nt[t]; for(int a=0;a<n[t];a++){ int h; if(Nn==1) h=0; else h=a<2-e?1:2; N.U.push_back({t,h}); o.src.push_back(0); } }
          for(int k=0;k<nv;k++) if(!land[k]){ N.V.push_back(L.V[k]); o.src.push_back(iV(k)); }
          for(int b=0;b<nb;b++){ auto&p=all[b]; N.V.push_back({p.sq>=8?p.sq-8:SQ[p.sq].corner,w2.prom[b]}); o.src.push_back(p.sq>=8?2000:p.line==-2?3000+iU(p.u):1000+iL(p.line)); }
          if(!invariantOK(N)) invariantBad++;
          if(md.strict&&!promisesOK(N)) return;
          out.emit(o,ctx);
        });
      };
      startRec(0,ed,X,fA0,fB0);
    }
  }
  struct Work{ array<int,4> edge,pos; vector<int> ln,prom; };
  template<class G> void puts(int i,int P,int*need,vector<Placed>&all,Work&w,G&&done){
    if(i<8){ if(!(P>>i&1)){ puts(i+1,P,need,all,w,done); return; }
      const SqT&q=SQ[i];
      for(int h1=0;h1<=2;h1++){ int h2=need[i]-h1; if(h2<0||h2>2) continue; int o1=w.edge[q.depKind],o2=w.pos[q.posKind];
        int s1=put(o1,q.depSide,h1),s2=put(o2,q.posSide,h2); if(s1<0||s2<0) continue;
        w.edge[q.depKind]=s1; w.pos[q.posKind]=s2; puts(i+1,P,need,all,w,done); w.edge[q.depKind]=o1; w.pos[q.posKind]=o2; }
      return; }
    int b=i-8; if(b==(int)all.size()){ done(w); return; }
    auto&p=all[b]; int hf=L.U[p.u].second; int*a1,*a2; int d1,d2; int wB=B;
    if(p.sq>=8){ int rs=(p.sq-8)>>1,cs=(p.sq-8)&1; a1=&w.pos[rs]; d1=cs; a2=&w.pos[2+cs]; d2=rs; }
    else { a1=&w.pos[SQ[p.sq].posKind]; d1=SQ[p.sq].posSide; a2=p.line==-2?&wB:&w.ln[p.line]; d2=SQ[p.sq].depSide; }
    for(int h1=0;h1<=2;h1++)for(int h2=0;h1+h2+hf<=2;h2++){ int o1=*a1,o2=*a2; int s1=put(o1,d1,h1),s2=put(o2,d2,h2); if(s1<0||s2<0) continue;
      *a1=s1; *a2=s2; w.prom[b]=2-hf-h1-h2; puts(i+1,P,need,all,w,done); *a1=o1; *a2=o2; }
  }
};
template<class Dom,class Out> int Stepper<Dom,Out>::DEEPAT=3;

// all states after class 0, for a given set C of occupied corners (bit q). calls f(Lab)
template<class G> void initialStates(int C,const Mode&md,G&&f){
  for(int nD=0;nD<=md.xmax+1;nD++)for(int nS=0;nS<=md.xmax+1;nS++){
    Lab L; int e[2]={0,0}; for(int q=0;q<4;q++){ if(C>>q&1) e[mainType[q]-4]++; else L.ed++; }
    int n[2]={nD,nS},N[2]; for(int t=0;t<2;t++){ N[t]=n[t]+e[t]; if(N[t]==0) L.ed++; else L.X+=N[t]-1; }
    if(L.ed>md.edmax||L.X>md.xmax) continue;
    if(md.strict&&(nD>2||nS>2||!okB[nD][nS][L.ed][L.X])) continue;
    for(int t=0;t<2;t++) for(int a=0;a<n[t];a++) L.U.push_back({4+t,N[t]==1?0:(a<2-e[t]?1:2)});
    std::function<void(int,Lab&)> rec=[&](int q,Lab&K){ if(q==4){ if(!invariantOK(K)) invariantBad++; f(K); return; }
      if(!(C>>q&1)){ rec(q+1,K); return; }
      int need=2-(N[mainType[q]-4]>=2),rs=q>>1,cs=q&1;
      for(int h1=0;h1<=2;h1++){ int h2=need-h1; if(h2<0||h2>2) continue; int o1=K.edge[rs],o2=K.edge[2+cs]; int s1=put(o1,cs,h1),s2=put(o2,rs,h2); if(s1<0||s2<0) continue;
        K.edge[rs]=s1; K.edge[2+cs]=s2; rec(q+1,K); K.edge[rs]=o1; K.edge[2+cs]=o2; } };
    rec(0,L);
  }
}
static bool coinPossible(const Lab&L){ // can all four queens of one coin have both hands on their edge lines, statuses unchanged?
  for(int P:{coinA,coinB}){ auto e=L.edge; bool ok=true; for(int i=0;i<8&&ok;i++) if(P>>i&1){ int s=put(e[SQ[i].depKind],SQ[i].depSide,2); if(s!=e[SQ[i].depKind]) ok=false; } if(ok) return true; }
  return false; }

// ---- the middle.  quantity 0 is here x'' (the last class below m/2).  out(deep, dom, middle queens (kind k, U index of a ball or -1 for the edge queen, 4 = centre))
template<class Dom,class Out> void closeEven(const Lab&L,const Mode&md,const Dom&d0,Out&&out){ // m = 2x''+1
  int nl=L.ln.size(),nu=L.U.size(),nv=L.V.size(); if(nu!=nv) return; int e=L.ed;
  for(int s:L.edge){ if(s==F||s==S) return; e+=s==E; } for(auto&p:L.ln){ if(p.second==F||p.second==S) return; e+=p.second==E; }
  if(md.strict&&e!=4) return;
  vector<int> used(nu,0);
  std::function<void(int,const Dom&)> rec=[&](int k,const Dom&d){ if(k==nv){ out(L.deep,d,vector<pair<int,int>>()); return; }
    for(int j=0;j<nu;j++) if(!used[j]&&L.U[j].second==L.V[k].second){ int t=L.U[j].first,q=L.V[k].first; if(t!=mateType[q][0]&&t!=mateType[q][1]) continue;
      Dom f(d); if(!f.add(LC{{{1+nl+j,1},{1+nl+nu+k,1},{0,-2}},-1,true})) continue; used[j]=1; rec(k+1,f); used[j]=0; } };
  rec(0,d0);
}
template<class Dom,class Out> void closeOdd(const Lab&L,const Mode&md,const Dom&d0,int DEEPAT,Out&&out){ // m = 2M, M = x''+1
  int nl=L.ln.size(),nu=L.U.size(),nv=L.V.size();
  auto iU=[&](int j){return 1+nl+j;}; auto iV=[&](int k){return 1+nl+nu+k;};
  vector<int> used(nu,0); vector<int> atMid; struct Pr{int k,a,b,line;}; vector<Pr> prs;
  // final test for fixed lists
  auto finish=[&](const Dom&d){
    // orders of two balls-pairs on the same half
    int np=prs.size(); vector<int> ord(np); for(int i=0;i<np;i++) ord[i]=i;
    do{ // ord = order of increasing depth; only orders that are canonical for different halves
      bool canon=true; for(int i=0;i+1<np;i++) if(prs[ord[i]].k!=prs[ord[i+1]].k&&prs[ord[i]].k>prs[ord[i+1]].k) canon=false; if(!canon) continue;
      Dom e(d); bool ok=true; for(int i=0;i+1<np&&ok;i++) if(prs[ord[i]].k==prs[ord[i+1]].k){ if(prs[ord[i]].k==4) ok=false; else ok=e.add(LC{{{iU(prs[ord[i]].a),1},{iU(prs[ord[i+1]].a),-1}},-1,false}); }
      if(!ok) continue;
      for(int Q=0;Q<16;Q++){
        // the four middle diagonals: corner q has the ends (row side rs) -> edge queen k=rs on the middle column and k=2+cs on the middle row
        bool good=true; int N[4],em=L.ed; 
        for(int q=0;q<4&&good;q++){ int en=(Q>>(q>>1)&1)+(Q>>(2+(q&1))&1),z=0,o=0,t=0; for(int k:atMid) if(L.V[k].first==q){ int h=L.V[k].second; (h==0?z:h==1?o:t)++; }
          int b=z+o+t; N[q]=b+en; if(N[q]==0) em++; else if(N[q]==1){ if(b&&z!=1) good=false; } else if(z||o!=2-en||t!=N[q]-2) good=false; }
        if(!good) continue;
        int cnt[2]={0,0}; for(int k=0;k<4;k++) if(Q>>k&1) cnt[k>>1]++; for(auto&p:prs){ if(p.k==4){cnt[0]++;cnt[1]++;} else cnt[p.k>>1]++; }
        // hands on a middle line: outermost queens 1, others 2, a single one 0
        auto isEnd=[&](int k,int rank)->bool{ // rank = number of queens further out on the same half; k half
          if(rank>0) return false; return true; };
        auto midHands=[&](int axis,int before,int after){ (void)axis; return (before>0)+(after>0); };
        (void)isEnd;
        // count on halves
        int half[4]={0,0,0,0}; for(int k=0;k<4;k++) half[k]+=(Q>>k&1); for(auto&p:prs) if(p.k<4) half[p.k]++;
        int centre=0; for(auto&p:prs) if(p.k==4) centre++; if(centre>1) continue;
        vector<int> usedLine(nl,0);
        for(int k=0;k<4&&good;k++) if(Q>>k&1){ int s=L.edge[k]; if(s==Z){ good=false; break; } int h=s==E?0:s==B?2:1; int ax=k>>1,oth=k^1;
            int after=half[k]-1+centre+half[oth]; h+=midHands(ax,0,after);
            for(int q=0;q<4;q++) if((k<2&&(q>>1)==k)||(k>=2&&(q&1)==k-2)) h+=N[q]>=2;
            if(h!=2) good=false; }
        if(!good) continue;
        int rank[4]={0,0,0,0};
        for(int i=0;i<np&&good;i++){ auto&p=prs[ord[i]]; int h=L.U[p.a].second+L.U[p.b].second;
            if(p.k==4){ for(int ax=0;ax<2;ax++) h+=midHands(ax,half[2*ax],half[2*ax+1]); }
            else { int before=(Q>>p.k&1)+rank[p.k]; rank[p.k]++; int after=half[p.k]-1-before+centre+half[p.k^1]; h+=midHands(p.k>>1,before,after);
              if(p.line==-2) h+=2; else { int s=L.ln[p.line].second; h+=s==E?0:s==B?2:1; if(usedLine[p.line]) good=false; usedLine[p.line]=1; } }
            if(h!=2) good=false; }
        if(!good) continue;
        for(int k=0;k<4;k++){ int s=L.edge[k]; if((s==F||s==S)&&!(Q>>k&1)) good=false; if(s==E&&!(Q>>k&1)) em++; }
        for(int i=0;i<nl;i++){ int s=L.ln[i].second; if((s==F||s==S)&&!usedLine[i]) good=false; if(s==E&&!usedLine[i]) em++; }
        if(cnt[0]==0) em++; if(cnt[1]==0) em++;
        if(!good||(md.strict&&em!=4)) continue;
        vector<pair<int,int>> mq; for(int k=0;k<4;k++) if(Q>>k&1) mq.push_back({k,-1}); for(auto&p:prs) mq.push_back({p.k,iU(p.a)});
        // deep or not
        if(L.deep) out(1,e,mq);
        else { std::function<void(int,const Dom&)> ds=[&](int i,const Dom&dd){ if(i==np){ out(0,dd,mq); return; }
              LC lo,hi; if(prs[i].k==4){ lo=LC{{{0,-1}},DEEPAT-2,false}; hi=LC{{{0,1}},1-DEEPAT,false}; }  // depth M = x''+1
              else { lo=LC{{{0,-1},{iU(prs[i].a),1}},DEEPAT-2,false}; hi=LC{{{0,1},{iU(prs[i].a),-1}},1-DEEPAT,false}; } // depth M-s
              { Dom g(dd); if(g.add(lo)) ds(i+1,g); } { Dom g(dd); if(g.add(hi)) out(1,g,mq); } };
          ds(0,e); }
      }
    }while(std::next_permutation(ord.begin(),ord.end()));
  };
  std::function<void(const Dom&)> pairUp=[&](const Dom&d){ int j=0; while(j<nu&&used[j]) j++; if(j==nu){ finish(d); return; }
    used[j]=1; for(int i=j+1;i<nu;i++) if(!used[i]){ int a=j,b=i; if(!sysA_type(L.U[a].first)) std::swap(a,b); int ta=L.U[a].first,tb=L.U[b].first; if(!sysA_type(ta)||sysA_type(tb)) continue;
        if((ta==4)!=(tb==5)) continue; used[i]=1;
        if(ta==4){ prs.push_back({4,a,b,-1}); pairUp(d); prs.pop_back(); }
        else { // which square of the middle cross has these two diagonals?  sample: M=500,d=200 on a board with m=1000
          int k=-1; int pt[4][2]={{200,500},{800,500},{500,200},{500,800}}; for(int c=0;c<4;c++) if(typeOf(true,pt[c][0]-pt[c][1])==ta&&typeOf(false,pt[c][0]+pt[c][1]-1000)==tb) k=c; if(k<0) die("mid");
          Dom e(d); if(e.add(LC{{{iU(a),1},{iU(b),-1}},0,true})) for(int l=0;l<nl;l++) if(L.ln[l].first==k){ Dom f(e); if(!f.add(LC{{{0,1},{iU(a),-1},{1+l,-1}},1,true})) continue; prs.push_back({k,a,b,l}); pairUp(f); prs.pop_back(); } if(L.wild>>k&1){ Dom e2(d); if(e2.add(LC{{{iU(a),1},{iU(b),-1}},0,true})){ prs.push_back({k,a,b,-2}); pairUp(e2); prs.pop_back(); } } }
        used[i]=0; }
    used[j]=0; };
  std::function<void(int,const Dom&)> recV=[&](int k,const Dom&d){ if(k==nv){ pairUp(d); return; }
    { Dom e(d); if(e.add(LC{{{iV(k),1},{0,-1}},-1,true})){ atMid.push_back(k); recV(k+1,e); atMid.pop_back(); } }
    for(int j=0;j<nu;j++) if(!used[j]&&L.U[j].second==L.V[k].second){ int t=L.U[j].first,q=L.V[k].first; if(t!=mateType[q][0]&&t!=mateType[q][1]) continue;
      Dom f(d); if(!f.add(LC{{{iU(j),1},{iV(k),1},{0,-2}},-2,true})) continue; if(!f.add(LC{{{iV(k),1},{0,-1}},-2,false})) continue; used[j]=1; recV(k+1,f); used[j]=0; } };
  recV(0,d0);
}
