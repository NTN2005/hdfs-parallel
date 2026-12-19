#include "stats.hpp"
#include <stdexcept>
#include <iostream>
#define CHECK(x) do { if(!(x)){std::cerr<<"Fail: "<<#x<<'\n';return 1;} } while(false)
int main(){
    Stats a,b;
    CHECK(top_k(a,3).empty());
    accumulate(a,{true,299,"INFO","E2",{"blk_1","blk_1","blk_2"}},300);
    accumulate(b,{true,300,"WARN","E1",{"blk_1"}},300);
    accumulate(b,{},300);
    merge(a,Stats{});
    merge(a,b);
    CHECK(a.total_lines==3 && a.valid_lines==2 && a.invalid_lines==1);
    CHECK(a.window_counts.at(0)==1 && a.window_counts.at(1)==1);
    CHECK(a.block_counts.at("blk_1")==2 && a.block_counts.at("blk_2")==1);
    CHECK(a.level_counts.at("WARN")==1 && a.event_counts.size()==2);
    CHECK(top_k(a,0).empty() && top_k(a,50).size()==2 && top_k(a,1).front().first=="E1");
    accumulate(a,{true,301,"INFO","E2",{}},300);
    CHECK(top_k(a,1).front().first=="E2" && top_k(a,1).front().second==2);
    try { accumulate(a,{},0); return 1; } catch(const std::invalid_argument&) {}
    CHECK(a.total_lines==4);
}
