#include "dot.hpp"
#include <omp.h>
#include <stdexcept>
namespace {
thread_local int workers=1;
void validate(const std::vector<double>& a,const std::vector<double>& b,int p){
    if(a.size()!=b.size() || p<1 || p>256) throw std::invalid_argument("invalid vectors or p");
}
}
int actual_threads(){return workers;}
double dot_par(const std::vector<double>& a,const std::vector<double>& b,int p){
    validate(a,b,p);
    double sum=0;
    #pragma omp parallel num_threads(p) reduction(+:sum)
    {
        #pragma omp master
        workers=omp_get_num_threads();
        #pragma omp for schedule(static)
        for(long long i=0;i<static_cast<long long>(a.size());++i) sum+=a[i]*b[i];
    }
    return sum;
}
double dot_local(const std::vector<double>& a,const std::vector<double>& b,int p){
    validate(a,b,p);
    std::vector<double> partial(p,0.0);
    #pragma omp parallel num_threads(p)
    {
        #pragma omp master
        workers=omp_get_num_threads();
        double subtotal=0;
        #pragma omp for schedule(static) nowait
        for(long long i=0;i<static_cast<long long>(a.size());++i) subtotal+=a[i]*b[i];
        partial[omp_get_thread_num()]=subtotal;
    }
    double sum=0;
    for(double v:partial) sum+=v;
    return sum;
}
