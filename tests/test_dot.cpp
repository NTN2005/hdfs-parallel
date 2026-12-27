#include "dot.hpp"
#include <cmath>
#include <stdexcept>
int main(){
    for(auto fn:{dot_par,dot_local}){
        for(int n:{0,1,3,107}){
            std::vector<double> a(n,-0.25),b(n,2.0);
            if(fn(a,b,4)!=-0.5*n || fn(a,b,2)!=dot_seq(a,b)) return 1;
        }
        if(fn({1,2,3},{4,5,6},3)!=32) return 1;
        try { fn({1},{},2); return 1;} catch(const std::invalid_argument&) {}
        try { fn({},{},0); return 1;} catch(const std::invalid_argument&) {}
    }
    try {dot_seq({1},{});return 1;} catch(const std::invalid_argument&){}
}
