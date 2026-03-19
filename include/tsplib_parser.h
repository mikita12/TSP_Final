
#pragma once

#include <string>
#include <vector>

struct Point {
    double x;
    double y;
};

struct TSPLibData {
    std::vector<Point> coords;
    std::vector<std::vector<int>> edge_weights;
    std::string name;
    std::string type;
    int dimension = 0;
    std::string edge_weight_type;
    std::string edge_weight_format;
};

TSPLibData parse_tsplib(const std::string& filename);
