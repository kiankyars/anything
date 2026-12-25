// swan_gen W L SEA KIND          : write out EVERY island counted by swan_dp for one box / sea size / kind, one per line
// swan_gen W L SEA KIND K SEED   : write K uniformly random ones instead
// (rows separated by '/', '#' land, 'o' lake, '.' sea). A backward pass counts the completions of every state, so the walk never hits a dead end.
#define main dp_main
#include "swan_dp.cpp"
#undef main
#include <unordered_map>
#include <random>
struct H{ size_t operator()(const u128&k)const{return Map::hsh(k);} };
std::vector<std::unordered_map<u128,u64,H>> good; // good[pos]: state -> number of completions reaching the target
int TO,TK; char G[32][32]; std::mt19937_64 rng;
u64 comp(int pos,const u128&k){
  auto it=good[pos].find(k); if(it!=good[pos].end())return it->second;
  St s; dec(k,s); u64 t=0;
  if(pos==W*L){ int lab=0;bool ok=(s.kind==TK&&s.o==TO); for(int j=0;j<W&&ok;j++){int v=s.c[j]; if(v==0||v==2)ok=false; else if(v>=3){if(!lab)lab=v;else if(lab!=v)ok=false;}} t=ok&&lab; }
  else step(s,pos/W,pos%W,[&](St&u,int){ t+=comp(pos+1,enc(u)); });
  good[pos][k]=t; return t;
}
void show(){ for(int r=0;r<L;r++){ if(r)putchar('/'); fwrite(G[r],1,W,stdout);} putchar('\n'); }
void walk(int pos,const u128&k){
  if(pos==W*L){ show(); return; }
  St s; dec(k,s);
  step(s,pos/W,pos%W,[&](St&u,int ty){ u128 e=enc(u); if(comp(pos+1,e)){ G[pos/W][pos%W]=ty==2?'#':ty==1?'o':'.'; walk(pos+1,e);} });
}
void draw(u128 k,u64 total){ // one uniformly random island
  u64 x=rng()%total;
  for(int pos=0;pos<W*L;pos++){ St s; dec(k,s); bool done=false; u128 nk=0; step(s,pos/W,pos%W,[&](St&u,int ty){ if(done)return; u128 e=enc(u); u64 c=comp(pos+1,e); if(x<c){ done=true; nk=e; G[pos/W][pos%W]=ty==2?'#':ty==1?'o':'.'; } else x-=c; }); k=nk; }
  show();
}
int main(int argc,char**argv){
  W=atoi(argv[1]);L=atoi(argv[2]);OM=TO=atoi(argv[3]);TK=atoi(argv[4]);X=TK>0;
  good.resize(W*L+1); St s; memset(&s,0,sizeof s); u128 k=enc(s); u64 t=comp(0,k); fprintf(stderr,"%d %d sea %d kind %d: %llu\n",W,L,TO,TK,(unsigned long long)t);
  if(argc>6){ rng.seed(atoll(argv[6])); if(t)for(int i=0;i<atoi(argv[5]);i++)draw(k,t); } else walk(0,k);
}
