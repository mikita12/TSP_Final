#include "../include/instance.h"
#include "../include/tsplib_parser.h"

#include <cmath>
#include <iostream>


int compute_cost(const TSPInstance& inst, const std::vector<int>& perm) {
    int cost = 0;
    int n = inst.n;

    for (int i = 0; i < n - 1; i++) {
        cost += inst.dist[perm[i]][perm[i + 1]];
    }

    cost += inst.dist[perm[n - 1]][perm[0]];

    return cost;
}

TSPInstance build_instance(const TSPLibData& data) {
    TSPInstance inst;

    inst.n = data.dimension;
    inst.dist.resize(inst.n, std::vector<int>(inst.n, 0));
    inst.optimum = -1;

    if (data.edge_weight_type == "EXPLICIT" && !data.edge_weights.empty()) {
        inst.dist = data.edge_weights;
        return inst;
    }

    for (int i = 0; i < inst.n; i++) {
        for (int j = 0; j < inst.n; j++) {
            double dx = data.coords[i].x - data.coords[j].x;
            double dy = data.coords[i].y - data.coords[j].y;

            inst.dist[i][j] = (int)(std::sqrt(dx * dx + dy * dy) + 0.5);
        }
    }

    return inst;
}

TSPInstance build_instance_with_opt(
    const TSPLibData& data,
    const std::vector<int>& tour
) {
    TSPInstance inst = build_instance(data);

    if (tour.size() != inst.n) {
        std::cerr << "ERROR: tour size mismatch\n";
        std::cerr << "expected: " << inst.n
                  << " got: " << tour.size() << "\n";
        exit(1);
    }

    for (int x : tour) {
        if (x < 0 || x >= inst.n) {
            std::cerr << "ERROR: bad index in tour: " << x << "\n";
            exit(1);
        }
    }

    inst.optimum = compute_cost(inst, tour);

    return inst;
}