#include "log_runner.hpp"
#include "chunk_reader.hpp"
#include "parser.hpp"
#include <fstream>
#include <stdexcept>
Run sequential(const Options& opt){
    auto t=Clock::now();
    if(opt.batch<=0 || opt.window<=0) throw std::invalid_argument("invalid batch/window");
    Run result;
    std::ifstream file(opt.path);
    if(!file) throw std::runtime_error("cannot open "+opt.path);
    std::vector<std::string> lines; //lines là một vector chứa các dòng log được đọc từ file
    result.init=elapsed(t);
    while(true){
        t=Clock::now();
        bool ok=read_batch(file,lines,opt.batch);
        result.io+=elapsed(t);
        if(!ok) break;
        t=Clock::now();
        for(const auto& line:lines) accumulate(result.counts,parse_line(line),opt.window);
        result.compute+=elapsed(t);
    }
    return result;
}
Stats run_seq(const std::string& path, int window){
    Options opt; opt.path=path; opt.window=window;
    return sequential(opt).counts;
}
