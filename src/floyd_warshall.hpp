#ifndef FLOYD_WARSHALL_HPP
#define FLOYD_WARSHALL_HPP

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace fw {

// Dùng MAX / 4 để tránh tràn số khi cộng dist[i][k] + dist[k][j]
constexpr long long INF = std::numeric_limits<long long>::max() / 4;

struct Edge {
    int u;
    int v;
    long long w;
};

struct Graph {
    int n = 0;
    int m = 0;
    std::vector<Edge> edges;
};

struct FloydWarshallResult {
    int n = 0;
    std::vector<std::vector<long long>> dist;
    std::vector<std::vector<int>> nextHop;
    bool hasNegativeCycle = false;
    std::vector<bool> inNegativeCycle;
    long long basicOps = 0;
    long long relaxUpdates = 0;
};

/**
 * Đọc đồ thị từ tệp văn bản chuẩn:
 * - Dòng 1: n m (số đỉnh, số cạnh)
 * - m dòng tiếp theo: u v w (0 <= u, v < n)
 */
inline Graph readGraphFromFile(const std::string& filePath) {
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        throw std::runtime_error("Khong the mo tep do thi: " + filePath);
    }

    Graph g;
    if (!(fin >> g.n >> g.m) || g.n <= 0 || g.m < 0) {
        throw std::runtime_error("Dinh dang dong dau (n m) khong hop le trong: " + filePath);
    }

    g.edges.reserve(static_cast<size_t>(g.m));
    for (int i = 0; i < g.m; ++i) {
        Edge e{};
        if (!(fin >> e.u >> e.v >> e.w)) {
            throw std::runtime_error("Thieu du lieu canh thu " + std::to_string(i) + " trong: " + filePath);
        }
        if (e.u < 0 || e.u >= g.n || e.v < 0 || e.v >= g.n) {
            throw std::runtime_error("Chi so dinh vuot pham vi [0, n-1] trong: " + filePath);
        }
        g.edges.push_back(e);
    }
    return g;
}

/**
 * Thực thi thuật toán Floyd-Warshall trên ma trận kề.
 * - Tự động xử lý đa cạnh (giữ cạnh có trọng số nhỏ nhất).
 * - Xử lý khuyên tự thân: giữ 0 nếu w >= 0, cập nhật nếu khuyên âm.
 * - Hỗ trợ đếm phép toán cơ bản và phát hiện chu trình âm.
 */
inline FloydWarshallResult runFloydWarshall(int n, const std::vector<Edge>& edges) {
    FloydWarshallResult res;
    res.n = n;
    res.dist.assign(n, std::vector<long long>(n, INF));
    res.nextHop.assign(n, std::vector<int>(n, -1));
    res.inNegativeCycle.assign(n, false);

    // 1. Khởi tạo đường chéo chính và cạnh trực tiếp
    for (int i = 0; i < n; ++i) {
        res.dist[i][i] = 0;
        res.nextHop[i][i] = i;
    }

    for (const auto& e : edges) {
        if (e.w < res.dist[e.u][e.v]) {
            res.dist[e.u][e.v] = e.w;
            res.nextHop[e.u][e.v] = e.v;
        }
    }

    // 2. Ba vòng lặp Quy hoạch động qua đỉnh trung gian k
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            ++res.basicOps;
            if (res.dist[i][k] >= INF) {
                continue;
            }
            for (int j = 0; j < n; ++j) {
                ++res.basicOps;
                if (res.dist[k][j] >= INF) {
                    continue;
                }
                const long long candidate = res.dist[i][k] + res.dist[k][j];
                if (candidate < res.dist[i][j]) {
                    res.dist[i][j] = candidate;
                    res.nextHop[i][j] = res.nextHop[i][k];
                    ++res.relaxUpdates;
                }
            }
        }
    }

    // 3. Kiểm tra chu trình âm qua đường chéo chính
    for (int i = 0; i < n; ++i) {
        if (res.dist[i][i] < 0) {
            res.hasNegativeCycle = true;
            res.inNegativeCycle[i] = true;
        }
    }

    return res;
}

/**
 * Kiểm tra cặp (u, v) có bị ảnh hưởng bởi chu trình âm (-INF) hay không.
 * Điều kiện: tồn tại đỉnh k thuộc chu trình âm sao cho u -> k và k -> v đều đi được.
 * Độ phức tạp: O(V) cho mỗi truy vấn.
 */
inline bool isAffectedByNegativeCycle(const FloydWarshallResult& res, int u, int v) {
    if (!res.hasNegativeCycle) {
        return false;
    }
    for (int k = 0; k < res.n; ++k) {
        if (res.inNegativeCycle[k] && res.dist[u][k] < INF && res.dist[k][v] < INF) {
            return true;
        }
    }
    return false;
}

/**
 * Truy vết đường đi ngắn nhất từ u đến v bằng ma trận nextHop.
 * Trả về vector rỗng nếu không tồn tại đường đi hoặc đường đi bị -INF.
 */
inline std::vector<int> reconstructPath(const FloydWarshallResult& res, int u, int v) {
    if (u < 0 || u >= res.n || v < 0 || v >= res.n) {
        return {};
    }
    if (res.nextHop[u][v] == -1 || res.dist[u][v] >= INF) {
        return {};
    }
    if (isAffectedByNegativeCycle(res, u, v)) {
        return {};
    }

    std::vector<int> path;
    int curr = u;
    path.push_back(curr);
    while (curr != v) {
        curr = res.nextHop[curr][v];
        if (curr == -1 || static_cast<int>(path.size()) > res.n) {
            return {};
        }
        path.push_back(curr);
    }
    return path;
}

} // namespace fw

#endif // FLOYD_WARSHALL_HPP
