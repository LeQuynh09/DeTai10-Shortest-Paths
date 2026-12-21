#include "floyd_warshall.hpp"

#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

struct BenchmarkRow {
    std::string algorithm;
    std::string problemScope;
    std::string dataset;
    std::string graphType;
    int V = 0;
    int E = 0;
    int runs = 5;
    double meanTimeMs = 0.0;
    double stdTimeMs = 0.0;
    double meanBasicOps = 0.0;
    double meanRelaxUpdates = 0.0;
    bool hasNegativeCycle = false;
};

static std::string extractFilename(const std::string& path) {
    const size_t pos = path.find_last_of("/\\");
    return (pos == std::string::npos) ? path : path.substr(pos + 1);
}

static std::string inferGraphType(const std::string& filename) {
    if (filename.find("01_sparse") != std::string::npos) return "sparse";
    if (filename.find("02_dense") != std::string::npos) return "dense";
    if (filename.find("03_random") != std::string::npos) return "random";
    if (filename.find("04_negative") != std::string::npos) return "negative";
    if (filename.find("05_mixed_neg_cycle") != std::string::npos) return "mixed_neg_cycle";
    return "unknown";
}

static std::vector<std::string> defaultBenchmarkFiles() {
    const std::vector<int> sizes = {50, 100, 150, 200, 250, 300, 400, 500};
    const std::vector<std::string> suffixes = {
        "01_sparse",
        "02_dense",
        "03_random",
        "04_negative",
        "05_mixed_neg_cycle"
    };
    std::vector<std::string> files;
    for (int v : sizes) {
        std::ostringstream oss;
        oss << "tests/benchmark/V" << std::setw(3) << std::setfill('0') << v << "_";
        const std::string prefix = oss.str();
        for (const auto& suf : suffixes) {
            files.push_back(prefix + suf + ".txt");
        }
    }
    return files;
}

static BenchmarkRow benchmarkSingleFile(const std::string& filePath, int runs) {
    const fw::Graph g = fw::readGraphFromFile(filePath);
    std::vector<double> timesMs;
    timesMs.reserve(static_cast<size_t>(runs));

    double sumBasicOps = 0.0;
    double sumRelaxUpdates = 0.0;
    bool negCycle = false;

    // Warm-up 1 lần để ổn định bộ nhớ đệm CPU
    (void)fw::runFloydWarshall(g.n, g.edges);

    for (int r = 0; r < runs; ++r) {
        const auto tStart = std::chrono::steady_clock::now();
        const fw::FloydWarshallResult res = fw::runFloydWarshall(g.n, g.edges);
        const auto tEnd = std::chrono::steady_clock::now();

        const double elapsedMs =
            std::chrono::duration<double, std::milli>(tEnd - tStart).count();
        timesMs.push_back(elapsedMs);
        sumBasicOps += static_cast<double>(res.basicOps);
        sumRelaxUpdates += static_cast<double>(res.relaxUpdates);
        negCycle = res.hasNegativeCycle;
    }

    const double meanTime =
        std::accumulate(timesMs.begin(), timesMs.end(), 0.0) / static_cast<double>(runs);

    double sqDiffSum = 0.0;
    for (double t : timesMs) {
        const double diff = t - meanTime;
        sqDiffSum += diff * diff;
    }
    const double stdTime =
        (runs > 1) ? std::sqrt(sqDiffSum / static_cast<double>(runs - 1)) : 0.0;

    BenchmarkRow row;
    row.algorithm = "Floyd-Warshall";
    row.problemScope = "APSP";
    row.dataset = extractFilename(filePath);
    row.graphType = inferGraphType(row.dataset);
    row.V = g.n;
    row.E = g.m;
    row.runs = runs;
    row.meanTimeMs = meanTime;
    row.stdTimeMs = stdTime;
    row.meanBasicOps = sumBasicOps / static_cast<double>(runs);
    row.meanRelaxUpdates = sumRelaxUpdates / static_cast<double>(runs);
    row.hasNegativeCycle = negCycle;
    return row;
}

int main(int argc, char* argv[]) {
    int runs = 5;
    std::string outCsv = "results/floyd_warshall_summary.csv";
    std::vector<std::string> inputFiles;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--runs" && i + 1 < argc) {
            runs = std::stoi(argv[++i]);
        } else if (arg == "--out" && i + 1 < argc) {
            outCsv = argv[++i];
        } else {
            inputFiles.push_back(arg);
        }
    }

    if (inputFiles.empty()) {
        inputFiles = defaultBenchmarkFiles();
    }

    std::ofstream fout(outCsv);
    if (!fout.is_open()) {
        std::cerr << "Khong the ghi tep CSV: " << outCsv << "\n";
        return 1;
    }

    fout << "algorithm,problem_scope,dataset,graph_type,V,E,runs,"
            "mean_time_ms,std_time_ms,mean_basic_ops,mean_relax_updates,has_negative_cycle\n";

    std::cout << "Bat dau benchmark " << inputFiles.size()
              << " bo du lieu (runs=" << runs << ")...\n";

    for (const auto& file : inputFiles) {
        try {
            const BenchmarkRow row = benchmarkSingleFile(file, runs);
            fout << row.algorithm << ","
                 << row.problemScope << ","
                 << row.dataset << ","
                 << row.graphType << ","
                 << row.V << ","
                 << row.E << ","
                 << row.runs << ","
                 << std::fixed << std::setprecision(4) << row.meanTimeMs << ","
                 << std::fixed << std::setprecision(4) << row.stdTimeMs << ","
                 << std::fixed << std::setprecision(1) << row.meanBasicOps << ","
                 << std::fixed << std::setprecision(1) << row.meanRelaxUpdates << ","
                 << (row.hasNegativeCycle ? "true" : "false") << "\n";

            std::cout << "  [OK] " << row.dataset
                      << " (V=" << row.V << ", E=" << row.E << "): "
                      << std::fixed << std::setprecision(3) << row.meanTimeMs
                      << " +/- " << row.stdTimeMs << " ms\n";
        } catch (const std::exception& ex) {
            std::cerr << "  [LOI] " << file << ": " << ex.what() << "\n";
            return 1;
        }
    }

    std::cout << "Da xuat ket qua ra: " << outCsv << "\n";
    return 0;
}
