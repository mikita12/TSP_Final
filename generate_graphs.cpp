//
// Created by mikita on 19.03.2026.
//

#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
std::vector<std::vector<int>> make_symmetric_matrix(int n, std::mt19937 &rng,
                                                    int min_w = 1,
                                                    int max_w = 100) {
  std::uniform_int_distribution<int> dist(min_w, max_w);
  std::vector<std::vector<int>> m(n, std::vector<int>(n, 0));

  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      int w = dist(rng);
      m[i][j] = w;
      m[j][i] = w;
    }
  }

  return m;
}

std::vector<std::vector<int>> make_asymmetric_matrix(int n, std::mt19937 &rng,
                                                     int min_w = 1,
                                                     int max_w = 100) {
  std::uniform_int_distribution<int> dist(min_w, max_w);
  std::vector<std::vector<int>> m(n, std::vector<int>(n, 0));

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      if (i == j) {
        m[i][j] = 0;
      } else {
        m[i][j] = dist(rng);
      }
    }
  }

  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      if (m[i][j] == m[j][i]) {
        m[j][i] = (m[j][i] % max_w) + 1;
      }
    }
  }

  return m;
}

void write_tsplib_matrix(const fs::path &file_path,
                         const std::vector<std::vector<int>> &matrix,
                         bool symmetric) {
  std::ofstream out(file_path);
  if (!out) {
    throw std::runtime_error("Cannot open output file: " + file_path.string());
  }

  const int n = static_cast<int>(matrix.size());
  out << "NAME : " << file_path.stem().string() << "\n";
  out << "TYPE : " << (symmetric ? "TSP" : "ATSP") << "\n";
  out << "DIMENSION : " << n << "\n";
  out << "EDGE_WEIGHT_TYPE : EXPLICIT\n";
  out << "EDGE_WEIGHT_FORMAT : FULL_MATRIX\n";
  out << "EDGE_WEIGHT_SECTION\n";

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      out << matrix[i][j];
      if (j + 1 < n) {
        out << ' ';
      }
    }
    out << '\n';
  }

  out << "EOF\n";
}

void generate_family(const fs::path &base_dir, bool symmetric,
                     std::mt19937 &rng) {
  fs::create_directories(base_dir);

  for (int idx = 0; idx < 10; ++idx) {
    int n = 6 + idx;
    std::vector<std::vector<int>> matrix = symmetric
                                               ? make_symmetric_matrix(n, rng)
                                               : make_asymmetric_matrix(n, rng);

    fs::path out = base_dir / ("graph_" + std::to_string(n) + "_" +
                               std::to_string(idx + 1) + ".tsp");
    write_tsplib_matrix(out, matrix, symmetric);
  }
}
} // namespace

int main(int argc, char **argv) {
  fs::path out_root = "generated_instances";
  unsigned int seed = std::random_device{}();

  if (argc >= 2) {
    out_root = argv[1];
  }
  if (argc >= 3) {
    seed = static_cast<unsigned int>(std::stoul(argv[2]));
  }

  std::mt19937 rng(seed);

  try {
    generate_family(out_root / "symmetric", true, rng);
    generate_family(out_root / "asymmetric", false, rng);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  std::cout << "Generated 10 symmetric and 10 asymmetric complete graphs in: "
            << out_root.string() << "\n";
  return 0;
}
