#include "chunk_reader.hpp"
#include <stdexcept>
bool read_batch(std::istream& in, std::vector<std::string>& lines, std::size_t limit) {
    if (!limit) throw std::invalid_argument("batch must be positive");
    lines.clear();
    std::string line;
    while (lines.size()<limit && std::getline(in,line)) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        lines.emplace_back(std::move(line));
    }
    if (in.bad() || (in.fail() && !in.eof())) throw std::runtime_error("read failed");
    return !lines.empty();
}
