#pragma once

#include "tsplib_parser.h"

#include <vector>

struct TSPInstance {
    int n;
    std::vector<std::vector<int>> dist;
    int optimum;
};

int compute_cost(const TSPInstance& inst, const std::vector<int>& perm);
TSPInstance build_instance(const TSPLibData& data);
TSPInstance build_instance_with_opt(const TSPLibData& data, const std::vector<int>& tour);