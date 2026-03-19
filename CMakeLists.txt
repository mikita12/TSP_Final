cmake_minimum_required(VERSION 3.20)
project(TSP_Final)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(TSP_Final_RNN
        main.cpp
        algorithms/rand.cpp
        core/instance.cpp
        experiments/timer.cpp
        experiments/csv.cpp
        core/tsplib_parser.cpp
        core/tour_parser.cpp
        algorithms/nn.cpp
        algorithms/rnn.cpp
        algorithms/bruteforce.cpp
        generate_graphs.cpp
)