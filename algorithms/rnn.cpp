#include "../include/rnn.h"
#include "../include/instance.h"
#include "../include/timer.h"
#include "../include/csv.h"

#include <vector>
#include <limits>
#include <iostream>

static const int K = 3;

static void get_k_best(int current,
                       const std::vector<bool>& visited,
                       const TSPInstance& inst,
                       std::vector<int>& out_nodes) {

    out_nodes.clear();

    for (int k = 0; k < K; k++) {
        int best = -1;
        int best_dist = std::numeric_limits<int>::max();

        for (int i = 0; i < inst.n; i++) {
            if (!visited[i]) {

                bool used = false;
                for (int x : out_nodes) {
                    if (x == i) {
                        used = true;
                        break;
                    }
                }

                if (!used && inst.dist[current][i] < best_dist) {
                    best_dist = inst.dist[current][i];
                    best = i;
                }
            }
        }

        if (best == -1) break;
        out_nodes.push_back(best);
    }
}

static void dfs(int current,
                std::vector<bool>& visited,
                int visited_count,
                int cost,
                int start_node,
                int& best_cost,
                const TSPInstance& inst,
                const Clock::time_point& start_time,
                int time_limit_ms,
                double& next_checkpoint,
                const std::string& output_file) {

    double t = elapsed_ms(start_time);

    if (t >= next_checkpoint) {
        int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
        double error = (inst.optimum > 0)
                       ? (best_cost - inst.optimum) / (double)inst.optimum
                       : -1.0;

        append_csv(output_file, "RNN", t, best_cost, logged_optimum, error);

        std::cout << "RNN time: " << t
                  << " ms | best: " << best_cost
                  << " | error: " << error << "\n";

        next_checkpoint += 5000.0;
    }

    if (t >= time_limit_ms)
        return;

    if (cost >= best_cost)
        return;

    if (visited_count == inst.n) {
        cost += inst.dist[current][start_node];
        if (cost < best_cost)
            best_cost = cost;
        return;
    }

    std::vector<int> next_nodes;
    get_k_best(current, visited, inst, next_nodes);

    for (int next : next_nodes) {

        visited[next] = true;

        dfs(next,
            visited,
            visited_count + 1,
            cost + inst.dist[current][next],
            start_node,
            best_cost,
            inst,
            start_time,
            time_limit_ms,
            next_checkpoint,
            output_file);

        visited[next] = false;
    }
}

void run_rnn(const TSPInstance& inst,
             int time_limit_sec,
             const std::string& output_file) {

    int n = inst.n;
    int best_cost = std::numeric_limits<int>::max();

    auto start = Clock::now();
    int time_limit_ms = time_limit_sec * 1000;

    double next_checkpoint = 5000.0;

    int start_node = 0;

    while (elapsed_ms(start) < time_limit_ms) {

        std::vector<bool> visited(n, false);
        visited[start_node] = true;

        dfs(start_node,
            visited,
            1,
            0,
            start_node,
            best_cost,
            inst,
            start,
            time_limit_ms,
            next_checkpoint,
            output_file);

        start_node = (start_node + 1) % n;

        double t = elapsed_ms(start);

        if (inst.optimum > 0 && best_cost == inst.optimum) {
            append_csv(output_file, "RNN", t, best_cost, inst.optimum, 0.0);
            std::cout << "RNN OPTIMUM FOUND at time: " << t << " ms\n";
            return;
        }
    }

    double t = elapsed_ms(start);
    int logged_optimum = (inst.optimum > 0) ? inst.optimum : -1;
    double error = (inst.optimum > 0)
                   ? (best_cost - inst.optimum) / (double)inst.optimum
                   : -1.0;

    append_csv(output_file, "RNN", t, best_cost, logged_optimum, error);
}