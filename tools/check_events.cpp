#include "parser.hpp"
#include "stats.hpp"
#include <fstream>
#include <iostream>
int main(int argc,char** argv) {
    if(argc!=2) {std::cerr<<"Usage: check_events FILE\n";return 2;}
    std::ifstream file(argv[1]);
    if(!file) {std::cerr<<"Cannot open file\n";return 2;}
    Stats s;
    std::string line;
    int examples=0;
    while(std::getline(file,line)){
        auto e=parse_line(line);
        accumulate(s,e,300);
        if(e.valid && e.event_id=="UNKNOWN" && examples++<10)
            std::cout<<"UNKNOWN line "<<s.total_lines<<'\n';
    }
    if(!file.eof()) return 2;
    std::cout<<"total="<<s.total_lines<<" valid="<<s.valid_lines<<" invalid="<<s.invalid_lines<<'\n';
    if(!s.valid_lines) { std::cerr<<"No valid rows\n"; return 1; }
    const auto it=s.event_counts.find("UNKNOWN");
    auto u=it==s.event_counts.end()?0:it->second;
    std::cout<<"UNKNOWN="<<u<<" ("<<100.0*u/s.valid_lines<<"% of valid rows)\n";
    for(const auto& [id,count]:top_k(s,10)) std::cout<<id<<" "<<count<<'\n';
}
