#pragma once
#include <istream>
#include <vector>
#include <string>
bool read_batch(std::istream&, std::vector<std::string>&, std::size_t limit);
