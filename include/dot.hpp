#pragma once
#include <vector>
double dot_seq(const std::vector<double>& a, const std::vector<double>& b);
double dot_par(const std::vector<double>& a, const std::vector<double>& b, int p);
double dot_local(const std::vector<double>&, const std::vector<double>&, int);
int actual_threads();
