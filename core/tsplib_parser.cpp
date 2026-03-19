
#include "../include/tsplib_parser.h"

#include <fstream>
#include <iostream>
#include <sstream>

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == std::string::npos) return "";
    return s.substr(start, end - start + 1);
}

TSPLibData parse_tsplib(const std::string& filename) {
    TSPLibData data;

    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error opening file " << filename << std::endl;
        return data;
    }
    std::string line;
    bool in_coord_section = false;
    bool in_edge_weight_section = false;
    std::vector<int> flat_weights;

    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        if (!in_coord_section && !in_edge_weight_section) {
            if (line == "NODE_COORD_SECTION") {
                in_coord_section = true;
                data.coords.reserve(data.dimension);
                continue;
            }

            if (line == "EDGE_WEIGHT_SECTION") {
                in_edge_weight_section = true;
                flat_weights.reserve(data.dimension * data.dimension);
                continue;
            }

            const size_t colon_pos = line.find(':');
            if (colon_pos == std::string::npos) {
                continue;
            }

            const std::string key = trim(line.substr(0, colon_pos));
            const std::string value = trim(line.substr(colon_pos + 1));

            if (key == "NAME") {
                data.name = value;
            } else if (key == "TYPE") {
                data.type = value;
            } else if (key == "DIMENSION") {
                data.dimension = std::stoi(value);
            } else if (key == "EDGE_WEIGHT_TYPE") {
                data.edge_weight_type = value;
            } else if (key == "EDGE_WEIGHT_FORMAT") {
                data.edge_weight_format = value;
            }
        }

        else if (in_coord_section) {
            if (line.find("EOF") != std::string::npos) break;

            std::stringstream ss(line);

            int id;
            double x,y;

            if (!(ss >> id >> x >> y)) continue;

            data.coords.push_back({x, y});
        } else {
            if (line.find("EOF") != std::string::npos) {
                break;
            }

            std::stringstream ss(line);
            int w;
            while (ss >> w) {
                flat_weights.push_back(w);
            }
        }
    }

    const size_t expected_count = static_cast<size_t>(data.dimension) * static_cast<size_t>(data.dimension);
    if (data.edge_weight_type == "EXPLICIT"
        && data.edge_weight_format == "FULL_MATRIX"
        && data.dimension > 0
        && flat_weights.size() == expected_count) {

        data.edge_weights.assign(data.dimension, std::vector<int>(data.dimension, 0));

        size_t idx = 0;
        for (int i = 0; i < data.dimension; i++) {
            for (int j = 0; j < data.dimension; j++) {
                data.edge_weights[i][j] = flat_weights[idx++];
            }
        }
    }

    return data;

}