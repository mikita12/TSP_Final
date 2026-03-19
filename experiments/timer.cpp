#include "../include/timer.h"

double elapsed_ms(const Clock::time_point& start) {
    auto now = Clock::now();
    return std::chrono::duration<double, std::milli>(now - start).count();
}