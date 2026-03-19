#pragma once
#include <chrono>

using Clock = std::chrono::high_resolution_clock;

double elapsed_ms(const Clock::time_point& start);