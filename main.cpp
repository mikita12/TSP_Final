#include "include/instance.h"
#include "include/tsplib_parser.h"
#include "include/tour_parser.h"
#include "include/rand.h"
#include "include/nn.h"
#include "include/rnn.h"
#include "include/bruteforce.h"

#include <iostream>

int main(int argc, char** argv) {

    if (argc < 5) {
        std::cout << "Usage:\n";
        std::cout << "./TSP_Final rand file.tsp [file.tour] time_sec output.csv\n";
        std::cout << "./TSP_Final nn file.tsp [file.tour] time_sec output.csv\n";
        std::cout << "./TSP_Final rnn file.tsp [file.tour] time_sec output.csv\n";
        std::cout << "./TSP_Final bf generated_instances/.../file.tsp time_sec output.csv\n";
        return 1;
    }

    std::string algorithm = argv[1];
    std::string tsp_file = argv[2];

    if (algorithm == "bf" || algorithm == "bruteforce") {

        if (tsp_file.find("generated_instances") == std::string::npos) {
            std::cout << "Bruteforce supports only files from generated_instances folder\n";
            return 1;
        }

        int time_sec = std::stoi(argv[3]);
        std::string output_file = argv[4];

        TSPLibData data = parse_tsplib(tsp_file);
        TSPInstance inst = build_instance(data);
        run_bruteforce(inst, time_sec, output_file);
        return 0;
    }

    TSPLibData data = parse_tsplib(tsp_file);
    TSPInstance inst;
    int time_sec = 0;
    std::string output_file;

    if (argc >= 6) {
        std::string tour_file = argv[3];
        time_sec = std::stoi(argv[4]);
        output_file = argv[5];

        auto tour = parse_tour(tour_file);
        inst = build_instance_with_opt(data, tour);
    } else {
        time_sec = std::stoi(argv[3]);
        output_file = argv[4];
        inst = build_instance(data);
    }

    if (algorithm == "rand") {
        run_rand(inst, time_sec, output_file);
    }
    else if (algorithm == "nn") {
        run_nn(inst, time_sec, output_file);
    } else if (algorithm == "rnn") {
        run_rnn(inst, time_sec, output_file);
    } else {
        std::cout << "Unknown algorithm\n";
    }

    return 0;
}