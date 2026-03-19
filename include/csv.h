#pragma once
#include <string>

void append_csv(const std::string& filename,
                const std::string& algorithm,
                double time_ms,
                int best,
                int optimum,
                double error);