#pragma once
#include "stats.hpp"
Stats run_seq(const std::string& path, int window);
Stats run_par(const std::string& path, int window, int p);

#include <chrono>
using Clock = std::chrono::steady_clock;
inline double elapsed(Clock::time_point start) {
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
struct Options {
    std::string path, mode="seq", schedule="static";
    int threads=1, window=300, batch=50000, k=10;
};
struct Run {
    Stats counts;
    int workers=1;
    double init=0, io=0, compute=0, combine=0;
};
Run sequential(const Options&);
Run parallel(const Options&);
