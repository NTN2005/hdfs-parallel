#include "parser.hpp"
#include "stats.hpp"
#include <fstream>
#include <iostream>
int main(int argc,char** argv){
    if(argc!=2) return 2;
    std::ifstream file(argv[1]);
    if(!file) return 2;
    Stats left,right;
    std::string line;
    int n=0;
    while(std::getline(file,line)) accumulate((n++%2)?right:left,parse_line(line),300);
    merge(left,right);
    const auto& s=left;
    std::cout<<"total="<<s.total_lines<<" valid="<<s.valid_lines<<" invalid="<<s.invalid_lines<<'\n';
    for(const auto& [id,count] : top_k(s,10)) std::cout<<id<<" "<<count<<'\n';
    const long long first=1226262919/300;
    return !(file.eof() && s.total_lines==5 && s.valid_lines==4 && s.invalid_lines==1 &&
      s.level_counts.at("INFO")==3 && s.level_counts.at("WARN")==1 &&
      s.block_counts.size()==2 && s.block_counts.at("blk_102")==2 && s.block_counts.at("blk_-101")==2 &&
      s.window_counts.size()==2 && s.window_counts.at(first)==3 && s.window_counts.at(first+1)==1 &&
      s.event_counts.at("E5")==2 && s.event_counts.at("E9")==1 &&
      s.event_counts.at("E4")==1);
}
