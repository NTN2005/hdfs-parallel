#pragma once
#include <string>
#include <vector>
struct LogEntry {
    bool valid = false;
    long long timestamp = 0;
    std::string level, event_id;
    std::vector<std::string> block_ids;
};
