#include <iostream>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include "optimized.hpp"
using Clock=std::chrono::steady_clock;
struct Timing{double median,iqr;};
template<class F> Timing measure(F fn,int reps=5){fn();std::vector<double> t;for(int i=0;i<reps;++i){auto a=Clock::now();fn();auto b=Clock::now();t.push_back(std::chrono::duration<double,std::milli>(b-a).count());}std::sort(t.begin(),t.end());auto q=[&](double p){double x=p*(t.size()-1);auto lo=(std::size_t)x;auto hi=std::min(lo+1,t.size()-1);return t[lo]+(t[hi]-t[lo])*(x-lo);};return {t[t.size()/2],q(.75)-q(.25)};}
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"usage: ./benchmark GRAPH_FILE\n";return 2;}
 try{
  Graph g=load_graph(argv[1]); auto c=kcore_bucket(g); auto truth=triangles_edge_iterator(g);
  std::cout<<"algorithm,ordering,orientation_median_ms,orientation_iqr_ms,count_median_ms,count_iqr_ms,total_median_ms,n,m,triangles,degeneracy\n";
  for(auto ord:{"id","random","degasc","degdesc","degeneracy"}){
   ForwardGraph f; Timing orient=measure([&](){f=orient_forward(g,ord);});
   for(auto ker:{"merge","gallop","bitmap","hybrid"}){
    std::uint64_t got=0; auto run=[&](){if(std::string(ker)=="merge")got=forward_merge(f);else if(std::string(ker)=="gallop")got=forward_gallop(f);else if(std::string(ker)=="bitmap")got=forward_bitmap(f);else got=forward_hybrid(f);};
    Timing count=measure(run); if(got!=truth)throw std::runtime_error("triangle-count mismatch");
    std::cout<<ker<<","<<ord<<","<<std::fixed<<std::setprecision(3)<<orient.median<<","<<orient.iqr<<","<<count.median<<","<<count.iqr<<","<<(orient.median+count.median)<<","<<g.n()<<","<<g.m()<<","<<got<<","<<c.degeneracy<<"\n";
   }
  }
  Timing bucket=measure([&](){(void)kcore_bucket(g);}); Timing heap=measure([&](){(void)kcore_heap(g);});
  std::cout<<"kcore_bucket,id,0,0,"<<bucket.median<<","<<bucket.iqr<<","<<bucket.median<<","<<g.n()<<","<<g.m()<<",0,"<<c.degeneracy<<"\n";
  std::cout<<"kcore_heap,id,0,0,"<<heap.median<<","<<heap.iqr<<","<<heap.median<<","<<g.n()<<","<<g.m()<<",0,"<<c.degeneracy<<"\n";
 }catch(const std::exception&e){std::cerr<<e.what()<<"\n";return 1;}
}
