#pragma once

#include "instance.h"
#include <string>

void run_rnn(const TSPInstance& inst,
             int time_limit_sec,
             const std::string& output_file);