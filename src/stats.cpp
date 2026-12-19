#include "stats.hpp"
#include <algorithm>
#include <stdexcept>

void accumulate(Stats& s, const LogEntry& e, int window) {
    if (window<=0) throw std::invalid_argument("window must be positive");
    ++s.total_lines;
    if (!e.valid) { ++s.invalid_lines; return; }
    ++s.valid_lines;
    ++s.event_counts[e.event_id];
    ++s.level_counts[e.level];
    ++s.window_counts[e.timestamp/window];
    // Also support hand-built LogEntry values with duplicate IDs.
    for (auto it=e.block_ids.begin(); it!=e.block_ids.end(); ++it) {
        if (std::find(e.block_ids.begin(),it,*it)==it) ++s.block_counts[*it];
    }
}

void merge(Stats& global, const Stats& local) {
    if (&global==&local) throw std::invalid_argument("cannot merge into itself");
    global.total_lines += local.total_lines;
    global.valid_lines += local.valid_lines;
    global.invalid_lines += local.invalid_lines;
    auto add = [](auto& dst, const auto& src) {
        for (const auto& [key,count] : src) dst[key]+=count;
    };
    add(global.event_counts,local.event_counts);
    add(global.level_counts,local.level_counts);
    add(global.window_counts,local.window_counts);
    add(global.block_counts,local.block_counts);
}

std::vector<std::pair<std::string,std::uint64_t>> top_k(const Stats& s, std::size_t k) {
    std::vector<std::pair<std::string,std::uint64_t>> items(s.event_counts.begin(),s.event_counts.end());
    std::sort(items.begin(),items.end(),[](const auto& a,const auto& b){
        if (a.second!=b.second) return a.second>b.second;
        return a.first<b.first;
    });
    if (items.size()>k) items.resize(k);
    return items;
}
