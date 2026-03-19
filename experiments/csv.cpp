#include "../include/csv.h"

#include <fstream>

void append_csv(const std::string& filename,
                const std::string& algorithm,
                double time_ms,
                int best,
                int optimum,
                double error) {

    std::ofstream file(filename, std::ios::app);

    file << algorithm << ";"
         << time_ms << ";"
         << best << ";"
         << optimum << ";"
         << error << "\n";
}