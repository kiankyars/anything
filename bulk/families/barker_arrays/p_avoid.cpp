// p_avoid.cpp - the model avoid_hv_1.cpp (family avoid_hv_1) run through core.hpp
#define NO_MAIN
#include "avoid_hv_1.cpp"
#include "core.hpp"
int main(int argc,char**argv){ return runTemplates(argc,argv,"avoid",{{"avoid_hv",[](const string&name,vector<function<bool(Automaton&)>>&V,long&)->bool{ Problem P; if(!parseName(name,P)) return false; V.push_back([=](Automaton&A){ return makeAutomaton(P,A,3000000); }); return true; }}}); }
