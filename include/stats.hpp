#pragma once
#include "log_entry.hpp"
#include <unordered_map>
#include <utility>
#include <cstdint>
struct Stats {
    std::uint64_t total_lines=0, valid_lines=0, invalid_lines=0;
    std::unordered_map<std::string, std::uint64_t> event_counts, block_counts, level_counts;
    std::unordered_map<long long, std::uint64_t> window_counts;
};
void accumulate(Stats& s, const LogEntry& e, int window);
void merge(Stats& global, const Stats& local);
std::vector<std::pair<std::string,std::uint64_t>> top_k(const Stats& s, std::size_t k);
