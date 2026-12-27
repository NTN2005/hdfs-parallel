#include "log_runner.hpp"
#include "chunk_reader.hpp"
#include "parser.hpp"
#include <omp.h>
#include <fstream>
#include <stdexcept>
#include <exception>

Run parallel(const Options& opt){
    auto t=Clock::now();
    if(opt.threads<1 || opt.threads>256 || opt.batch<1 || opt.window<1 ||
       (opt.schedule!="static" && opt.schedule!="dynamic"))
        throw std::invalid_argument("invalid parallel options");
    Run result;
    std::ifstream file(opt.path);
    if(!file) throw std::runtime_error("cannot open "+opt.path);
    std::vector<std::string> lines;
    struct alignas(64) Local { Stats counts; std::exception_ptr error; };
    std::vector<Local> local(opt.threads);
    const bool dynamic=opt.schedule=="dynamic";
    result.init=elapsed(t);
    bool first=true;
    while(true){
        t=Clock::now();
        const bool ok=read_batch(file,lines,opt.batch);
        result.io+=elapsed(t);
        if(!ok) break;
        t=Clock::now();
        int actual=0;
        const int n=static_cast<int>(lines.size());
        #pragma omp parallel num_threads(opt.threads) default(none) shared(local,actual,opt,lines,n,dynamic)
        {
            auto& mine=local[omp_get_thread_num()];
            #pragma omp master
            actual=omp_get_num_threads();
            auto process=[&](int i){
                if(mine.error) return;
                try { accumulate(mine.counts,parse_line(lines[i]),opt.window); }
                catch(...) { mine.error=std::current_exception(); }
            };
            if(dynamic){
                #pragma omp for schedule(dynamic,64)
                for(int i=0;i<n;++i) process(i);
            } else {
                #pragma omp for schedule(static)
                for(int i=0;i<n;++i) process(i);
            }
        }
        for(auto& entry:local) if(entry.error) std::rethrow_exception(entry.error);
        if(!first && actual!=result.workers) throw std::runtime_error("thread count changed");
        first=false;
        result.workers=actual;
        result.compute+=elapsed(t);
    }
    t=Clock::now();
    // One reduction after all batches, no repeated scans of old keys.
    for(auto& part:local) merge(result.counts,part.counts);
    result.combine=elapsed(t);
    return result;
}
Stats run_par(const std::string& path,int window,int p){
    Options o; o.path=path; o.window=window; o.threads=p;
    return parallel(o).counts;
}
