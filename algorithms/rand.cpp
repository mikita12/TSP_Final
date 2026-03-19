#include "../include/rand.h"
#include "../include/timer.h"
#include "../include/instance.h"
#include "../include/csv.h"

#include <vector>
#include <algorithm>
#include <random>
#include <iostream>
#include <limits>

void run_rand(const TSPInstance& inst,
              int time_limit_sec,
              const std::string& output_file) {

    int n = inst.n;

    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i;

    std::mt19937 rng(std::random_device{}());

    int best_cost = std::numeric_limits<int>::max();

    auto start = Clock::now();
    double next_checkpoint = 5000.0;

    while (true) {
        double t = elapsed_ms(start);

        if (t >= time_limit_sec * 1000.0)
            break;

        for (int i = 0; i < n; i++)
            perm[i] = i;

        std::shuffle(perm.begin(), perm.end(), rng);

        int cost = compute_cost(inst, perm);

        if (cost < best_cost) {
            best_cost = cost;
        }

        if (inst.optimum > 0 && best_cost == inst.optimum) {
            append_csv(output_file, "RAND", t, best_cost, inst.optimum, 0.0);

            std::cout << "OPTIMUM FOUND at time: " << t << " ms\n";
            return;
        }

        if (t >= next_checkpoint) {
            int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
            double error = (inst.optimum > 0)
                           ? (best_cost - inst.optimum) / (double)inst.optimum
                           : -1.0;

            append_csv(output_file, "RAND", t, best_cost, logged_optimum, error);

            std::cout << "time: " << t
                      << " ms | best: " << best_cost
                      << " | error: " << error
                      << "\n";

            next_checkpoint += 5000.0;
        }
    }

    double t = elapsed_ms(start);
    int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
    double error = (inst.optimum > 0)
                   ? (best_cost - inst.optimum) / (double)inst.optimum
                   : -1.0;

    append_csv(output_file, "RAND", t, best_cost, logged_optimum, error);
}