#include "stats.hpp"
#include <stdexcept>
void accumulate(Stats& s, const LogEntry& e, int window) { throw std::logic_error("TODO: accumulate"); }
void merge(Stats& global, const Stats& local) { throw std::logic_error("TODO: merge"); }
std::vector<std::pair<std::string,std::uint64_t>> top_k(const Stats& s, std::size_t k) { throw std::logic_error("TODO: top_k"); }
