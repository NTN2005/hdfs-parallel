#include "log_runner.hpp"
#include "chunk_reader.hpp"
#include <sstream>
#include <iostream>
#include <stdexcept>

bool same(const Stats& a,const Stats& b){
    return a.total_lines==b.total_lines && a.valid_lines==b.valid_lines &&
        a.invalid_lines==b.invalid_lines && a.event_counts==b.event_counts &&
        a.window_counts==b.window_counts && a.level_counts==b.level_counts &&
        a.block_counts==b.block_counts;
}
int main(int argc,char**argv){
    if(argc<2) return 2;
    std::istringstream in("a\r\nb\nc");
    std::vector<std::string> lines;
    if(!read_batch(in,lines,2)||lines.size()!=2||lines[0]!="a" ||
       !read_batch(in,lines,2)||lines.size()!=1||lines[0]!="c"||read_batch(in,lines,2)) return 1;
    Options o; o.path=argv[1];
    auto ref=run_seq(o.path,300);
    for(int batch:{1,2,3,50000}) for(int p:{1,2,4}) for(auto schedule:{"static","dynamic"}){
        o.batch=batch; o.threads=p; o.schedule=schedule;
        if(!same(ref,parallel(o).counts)) return 1;
    }
    try {run_seq("",300); return 1;} catch(const std::runtime_error&) {}
    std::cout<<"PASS: 24 combinations and batch boundaries\n";
}
