#include "dot.hpp"
#include <stdexcept>
double dot_seq(const std::vector<double>& a,const std::vector<double>& b){
    if(a.size()!=b.size()) throw std::invalid_argument("size mismatch");
    double sum=0;
    for(std::size_t i=0;i<a.size();++i) sum+=a[i]*b[i];
    return sum;
}
