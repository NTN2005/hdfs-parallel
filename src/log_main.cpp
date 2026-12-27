#include "log_runner.hpp"
#include <omp.h>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <charconv>
#include <map>
#include <set>
#include <filesystem>
namespace fs=std::filesystem;

int number(const std::string& s,int low,int high){
    int n=0;
    auto r=std::from_chars(s.data(),s.data()+s.size(),n);
    if(r.ec!=std::errc{} || r.ptr!=s.data()+s.size() || n<low || n>high)
        throw std::invalid_argument("invalid argument: "+s);
    return n;
}
template<class Map> void dump(const fs::path& path,const Map& m,int scale=1){
    std::ofstream f;
    f.exceptions(std::ios::failbit|std::ios::badbit);
    f.open(path);
    f<<"key,count\n";
    std::map<typename Map::key_type,std::uint64_t> sorted(m.begin(),m.end());
    for(const auto& [key,count]:sorted){
        if constexpr(std::is_integral_v<typename Map::key_type>) f<<key*scale;
        else f<<key;
        f<<','<<count<<'\n';
    }
    f.close();
}
int main(int argc,char**argv) try {
    Options o;
    std::string out;
    std::set<std::string> seen;
    for(int i=1;i<argc;++i){
        std::string key=argv[i];
        if(key=="--help"){
            std::cout<<"log_stats --input FILE [--mode seq|par] [--threads 1..256] "
              "[--variant static|dynamic] [--batch N] [--window SECONDS] [--top-k K] [--out NEW_DIR]\n";
            return 0;
        }
        if(!seen.insert(key).second || ++i>=argc) throw std::invalid_argument("duplicate/missing "+key);
        std::string v=argv[i];
        if(key=="--input") o.path=v;
        else if(key=="--mode") o.mode=v;
        else if(key=="--threads") o.threads=number(v,1,256);
        else if(key=="--variant") o.schedule=v;
        else if(key=="--window") o.window=number(v,1,2147483647);
        else if(key=="--batch") o.batch=number(v,1,10000000);
        else if(key=="--top-k") o.k=number(v,0,1000000);
        else if(key=="--out") out=v;
        else throw std::invalid_argument("unknown argument "+key);
    }
    if(!fs::is_regular_file(o.path) || (o.mode!="seq" && o.mode!="par") ||
       (o.mode=="seq" && (o.threads!=1 || seen.count("--variant"))))
        throw std::invalid_argument("check input file or mode; use --help");
    omp_set_dynamic(0);
    auto start=Clock::now();
    Run run=o.mode=="seq"? sequential(o):parallel(o);
    const auto& s=run.counts;
    auto t=Clock::now();
    auto top=top_k(s,o.k);
    double rank=elapsed(t), total=elapsed(start);
    auto unknown=s.event_counts.find("UNKNOWN");
    auto u=unknown==s.event_counts.end()?0:unknown->second;
    std::cout<<std::fixed<<std::setprecision(6)
        <<"total="<<s.total_lines<<" valid="<<s.valid_lines<<" invalid="<<s.invalid_lines
        <<" unknown="<<u<<" blocks="<<s.block_counts.size()<<" windows="<<s.window_counts.size()
        <<" workers="<<run.workers<<" openmp="<<_OPENMP<<"\n"
        <<"total_ms="<<total<<" init_ms="<<run.init<<" io_ms="<<run.io
        <<" compute_ms="<<run.compute<<" merge_ms="<<run.combine<<" top_ms="<<rank<<"\n";
    for(const auto& [id,count]:top) std::cout<<"TOP "<<id<<" "<<count<<"\n";
    if(!out.empty()){
        fs::path dir(out);
        if(!fs::create_directories(dir)) throw std::runtime_error("choose a new output directory");
        dump(dir/"events.csv",s.event_counts);
        dump(dir/"levels.csv",s.level_counts);
        dump(dir/"windows.csv",s.window_counts,o.window);
        dump(dir/"blocks.csv",s.block_counts);
        std::ofstream f(dir/"top.csv"); f.exceptions(std::ios::failbit|std::ios::badbit);
        f<<"event,count\n";
        for(auto& [id,count]:top) f<<id<<','<<count<<'\n';
        f.close();
    }
    return 0;
} catch(const std::exception& e){std::cerr<<"Error: "<<e.what()<<'\n';return 2;}
