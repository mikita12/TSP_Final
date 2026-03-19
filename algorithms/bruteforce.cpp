#include "../include/bruteforce.h"
#include "../include/timer.h"
#include "../include/csv.h"

#include <iostream>
#include <functional>
#include <limits>
#include <vector>

void run_bruteforce(const TSPInstance& inst,
                    int time_limit_sec,
                    const std::string& output_file) {

    (void)time_limit_sec;

    const int n = inst.n;
    if (n <= 1) {
        append_csv(output_file, "BF", 0.0, 0, 0, 0.0);
        return;
    }

    int best_cost = std::numeric_limits<int>::max();
    std::vector<bool> visited(n, false);
    visited[0] = true;

    auto start = Clock::now();
    double next_checkpoint = 5000.0;

    std::function<void(int, int, int)> dfs = [&](int current, int visited_count, int cost) {
        const double t = elapsed_ms(start);

        if (t >= next_checkpoint) {
            const int logged_best = (best_cost == std::numeric_limits<int>::max()) ? -1 : best_cost;
            const int logged_optimum = (inst.optimum > 0) ? inst.optimum : logged_best;
            const double error = (logged_optimum > 0 && logged_best > 0)
                                 ? (logged_best - logged_optimum) / static_cast<double>(logged_optimum)
                                 : 0.0;

            append_csv(output_file, "BF", t, logged_best, logged_optimum, error);

            std::cout << "BF time: " << t
                      << " ms | best: " << logged_best << "\n";

            next_checkpoint += 5000.0;
        }


        if (visited_count == n) {
            const int total = cost + inst.dist[current][0];
            if (total < best_cost) {
                best_cost = total;
            }
            return;
        }

        for (int next = 1; next < n; next++) {
            if (!visited[next]) {
                visited[next] = true;
                dfs(next, visited_count + 1, cost + inst.dist[current][next]);
                visited[next] = false;
            }
        }
    };

    dfs(0, 1, 0);

    const double t = elapsed_ms(start);
    const int logged_best = (best_cost == std::numeric_limits<int>::max()) ? -1 : best_cost;
    const int logged_optimum = (inst.optimum > 0) ? inst.optimum : logged_best;
    const double error = (logged_optimum > 0 && logged_best > 0)
                         ? (logged_best - logged_optimum) / static_cast<double>(logged_optimum)
                         : 0.0;

    append_csv(output_file, "BF", t, logged_best, logged_optimum, error);
}


