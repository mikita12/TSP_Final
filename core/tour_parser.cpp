#include "tour_parser.h"

#include <fstream>
#include <sstream>
#include <iostream>

std::vector<int> parse_tour(const std::string filename) {
    std::vector<int> tour;

    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error when reading from " << filename << "\n";
        return tour;
    }

    std::string line;
    bool in_section = false;

    while (std::getline(file, line)) {

        if (line.find("TOUR_SECTION") != std::string::npos) {
            in_section = true;
            continue;
        }

        if (!in_section) continue;

        std::stringstream ss(line);
        int city;
        while (ss >> city) {

            if (city == -1) {
                return tour;
            }

            tour.push_back(city - 1);
        }
    }

    return tour;
}