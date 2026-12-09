#pragma once
#include "stats.hpp"
Stats run_seq(const std::string& path, int window);
Stats run_par(const std::string& path, int window, int p);
