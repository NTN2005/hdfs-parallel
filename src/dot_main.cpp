#include "dot.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <omp.h>
#include <stdexcept>
#include <string>
int main(int argc,char**argv) try {
    int n=1000000,p=1,seed=42;
    std::string mode="seq",variant="reduction";
    for(int i=1;i<argc;++i){
        std::string key=argv[i];
        if(key=="--help"){
            std::cout<<"--size N --seed S --mode seq|par --threads P --variant reduction|local\n";
            return 0;
        }
        if(++i>=argc) throw std::invalid_argument(key);
        std::string v=argv[i];
        if(key=="--mode") mode=v;
        else if(key=="--variant") variant=v;
        else {
            std::size_t end=0;
            int x=std::stoi(v,&end);
            if(end!=v.size()) throw std::invalid_argument(v);
            if(key=="--size") n=x;
            else if(key=="--seed") seed=x;
            else if(key=="--threads") p=x;
            else throw std::invalid_argument(key);
        }
    }
    if(n<0 || p<1 || p>256 || (mode!="seq" && mode!="par") || (mode=="seq" && p!=1)
       || (variant!="reduction" && variant!="local")) throw std::invalid_argument("check parameters");
    omp_set_dynamic(0);
    using clock=std::chrono::steady_clock;
    auto t=clock::now();
    std::mt19937 rng(seed);
    std::vector<double> a(n),b(n);
    for(int i=0;i<n;++i){
        a[i]=double(rng())/rng.max();
        b[i]=double(rng())/rng.max();
    }
    auto start=clock::now();
    double value=mode=="seq"?dot_seq(a,b):(variant=="local"?dot_local(a,b,p):dot_par(a,b,p));
    auto end=clock::now();
    using ms=std::chrono::duration<double,std::milli>;
    std::cout<<std::setprecision(17)<<"total="<<n<<" workers="<<actual_threads()
        <<" openmp="<<_OPENMP<<" value="<<value<<"\ntotal_ms="<<ms(end-t).count()
        <<" init_ms="<<ms(start-t).count()<<" compute_ms="<<ms(end-start).count()
        <<" io_ms=0 merge_ms=0 top_ms=0\n";
} catch(const std::exception& ex){std::cerr<<ex.what()<<'\n'; return 2;}
