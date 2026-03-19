#include "../include/nn.h"
#include "../include/instance.h"
#include "../include/timer.h"
#include "../include/csv.h"

#include <vector>
#include <limits>
#include <iostream>

void run_nn(const TSPInstance& inst,
            int time_limit_sec,
            const std::string& output_file) {

    int n = inst.n;
    int best_cost = std::numeric_limits<int>::max();

    auto start = Clock::now();
    double next_checkpoint = 5000.0;

    for (int start_node = 0; start_node < n; start_node++) {

        double t = elapsed_ms(start);
        if (t >= time_limit_sec * 1000.0) break;

        std::vector<bool> visited(n, false);

        int current = start_node;
        visited[current] = true;

        int cost = 0;

        for (int step = 1; step < n; step++) {

            int next = -1;
            int best_dist = std::numeric_limits<int>::max();

            for (int i = 0; i < n; i++) {
                if (!visited[i] && inst.dist[current][i] < best_dist) {
                    best_dist = inst.dist[current][i];
                    next = i;
                }
            }

            if (next == -1) break;

            visited[next] = true;
            cost += best_dist;
            current = next;
        }

        cost += inst.dist[current][start_node];

        if (cost < best_cost)
            best_cost = cost;

        if (inst.optimum > 0 && best_cost == inst.optimum) {
            append_csv(output_file, "NN", t, best_cost, inst.optimum, 0.0);
            std::cout << "NN OPTIMUM FOUND\n";
            return;
        }

        if (t >= next_checkpoint) {
            int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
            double error = (inst.optimum > 0)
                           ? (best_cost - inst.optimum) / (double)inst.optimum
                           : -1.0;

            append_csv(output_file, "NN", t, best_cost, logged_optimum, error);

            std::cout << "NN time: " << t
                      << " | best: " << best_cost
                      << " | error: " << error << "\n";

            next_checkpoint += 5000.0;
        }
    }

    double t = elapsed_ms(start);
    int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
    double error = (inst.optimum > 0)
                   ? (best_cost - inst.optimum) / (double)inst.optimum
                   : -1.0;

    append_csv(output_file, "NN", t, best_cost, logged_optimum, error);
}