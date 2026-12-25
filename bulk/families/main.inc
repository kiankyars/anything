int main(int argc,char**argv){ return runAll2(argc,argv,[](const Spec&s,const string&name,ostream&os)->int{ Automaton A; string fam; if(modelA(s,name,A,fam)) return report(s,A,"length_n/"+fam,os)?0:1;
  Bounded B; long R=0; int r=modelB(s,name,B,fam); if(r==2) r=modelB2(name,B,fam); if(r==2) r=modelC(s,name,B,fam,R,false); if(r==0) return reportBounded(s,B,"length_n/"+fam,os); if(r==2) return 2;
  os<<"{\"id\":\""<<s.id<<"\",\"family\":\"length_n/"<<fam<<"\",\"order_bound\":"<<R<<",\"status\":\""<<(r==3?"TOO_BIG":"MODEL_ERROR")<<"\"}\n"; return 1; }); }
