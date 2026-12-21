#include "floyd_warshall.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

static void printUsage(const char* prog) {
    std::cout << "Cach dung: " << prog << " <duong_dan_tep_do_thi> [u v]\n"
              << "  - In ma tran khoang cach ngan nhat va trang thai chu trinh am.\n"
              << "  - Neu truyen them cap dinh (u v), in lo trinh truy vet tu u den v.\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    try {
        const std::string filePath = argv[1];
        const fw::Graph g = fw::readGraphFromFile(filePath);
        const fw::FloydWarshallResult res = fw::runFloydWarshall(g.n, g.edges);

        std::cout << "=== KET QUA FLOYD-WARSHALL ===\n";
        std::cout << "Tep du lieu : " << filePath << "\n";
        std::cout << "So dinh (V) : " << g.n << " | So canh (E) : " << g.m << "\n";
        std::cout << "Chu trinh am: " << (res.hasNegativeCycle ? "CO" : "KHONG") << "\n";
        std::cout << "Phep toan co ban: " << res.basicOps
                  << " | So lan noi long: " << res.relaxUpdates << "\n\n";

        std::cout << "Ma tran khoang cach ngan nhat:\n";
        for (int i = 0; i < res.n; ++i) {
            for (int j = 0; j < res.n; ++j) {
                if (fw::isAffectedByNegativeCycle(res, i, j)) {
                    std::cout << std::setw(8) << "-INF";
                } else if (res.dist[i][j] >= fw::INF) {
                    std::cout << std::setw(8) << "INF";
                } else {
                    std::cout << std::setw(8) << res.dist[i][j];
                }
            }
            std::cout << "\n";
        }

        if (argc >= 4) {
            const int u = std::stoi(argv[2]);
            const int v = std::stoi(argv[3]);
            std::cout << "\nTruy vet tu " << u << " den " << v << ": ";
            if (fw::isAffectedByNegativeCycle(res, u, v)) {
                std::cout << "Bi anh huong boi chu trinh am (-INF)\n";
            } else if (res.dist[u][v] >= fw::INF) {
                std::cout << "Khong ton tai duong di (INF)\n";
            } else {
                const auto path = fw::reconstructPath(res, u, v);
                for (size_t idx = 0; idx < path.size(); ++idx) {
                    std::cout << path[idx] << (idx + 1 < path.size() ? " -> " : "");
                }
                std::cout << " (tong trong so = " << res.dist[u][v] << ")\n";
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "Loi: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
