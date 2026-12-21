#include "floyd_warshall.hpp"

#include <cassert>
#include <iostream>
#include <vector>

static void testExample4Nodes() {
    const fw::Graph g = fw::readGraphFromFile("tests/edge_cases/01_example_4nodes.txt");
    const auto res = fw::runFloydWarshall(g.n, g.edges);

    assert(!res.hasNegativeCycle);
    const std::vector<std::vector<long long>> expected = {
        {0, 3, 5, 6},
        {5, 0, 2, 3},
        {3, 6, 0, 1},
        {2, 5, 7, 0}
    };
    assert(res.dist == expected);

    const auto path1to0 = fw::reconstructPath(res, 1, 0);
    const std::vector<int> expectedPath = {1, 2, 3, 0};
    assert(path1to0 == expectedPath);
    std::cout << "[PASS] Test 1: Vi du 4 dinh (ma tran D^(4) & truy vet 1->2->3->0)\n";
}

static void testSparseAndDense() {
    const fw::Graph sparse = fw::readGraphFromFile("tests/edge_cases/02_sparse_nonneg.txt");
    const auto resSparse = fw::runFloydWarshall(sparse.n, sparse.edges);
    assert(!resSparse.hasNegativeCycle);
    assert(resSparse.dist[0][5] == 7);
    assert(fw::reconstructPath(resSparse, 0, 5) == (std::vector<int>{0, 1, 2, 5}));

    const fw::Graph dense = fw::readGraphFromFile("tests/edge_cases/03_dense_graph.txt");
    const auto resDense = fw::runFloydWarshall(dense.n, dense.edges);
    assert(!resDense.hasNegativeCycle);
    for (int i = 0; i < dense.n; ++i) {
        for (int j = 0; j < dense.n; ++j) {
            assert(resDense.dist[i][j] < fw::INF);
        }
    }
    std::cout << "[PASS] Test 2: Do thi thua & do thi day du\n";
}

static void testNegativeEdgesNoCycle() {
    const fw::Graph g = fw::readGraphFromFile("tests/edge_cases/04_negative_edges_no_cycle.txt");
    const auto res = fw::runFloydWarshall(g.n, g.edges);

    assert(!res.hasNegativeCycle);
    assert(res.dist[0][3] == 2);
    assert(fw::reconstructPath(res, 0, 3) == (std::vector<int>{0, 1, 2, 3}));
    std::cout << "[PASS] Test 3: Do thi co canh am nhung khong co chu trinh am\n";
}

static void testNegativeCycleDetection() {
    const fw::Graph g = fw::readGraphFromFile("tests/edge_cases/05_negative_cycle.txt");
    const auto res = fw::runFloydWarshall(g.n, g.edges);

    assert(res.hasNegativeCycle);
    assert(res.dist[1][1] < 0);
    assert(res.dist[2][2] < 0);
    assert(!res.inNegativeCycle[0]);
    assert(!res.inNegativeCycle[3]);
    assert(fw::isAffectedByNegativeCycle(res, 0, 3));
    assert(fw::reconstructPath(res, 0, 3).empty());
    assert(!fw::isAffectedByNegativeCycle(res, 4, 5));
    std::cout << "[PASS] Test 4: Phat hien chu trinh am & cap (0, 3) bi anh huong -INF\n";
}

static void testUnreachableAndMultiedgeSelfLoop() {
    const fw::Graph disc = fw::readGraphFromFile("tests/edge_cases/06_disconnected_unreachable.txt");
    const auto resDisc = fw::runFloydWarshall(disc.n, disc.edges);
    assert(!resDisc.hasNegativeCycle);
    assert(resDisc.dist[0][3] >= fw::INF);
    assert(fw::reconstructPath(resDisc, 0, 3).empty());

    const fw::Graph multi = fw::readGraphFromFile("tests/edge_cases/07_multiedge_selfloop.txt");
    const auto resMulti = fw::runFloydWarshall(multi.n, multi.edges);
    assert(!resMulti.hasNegativeCycle);
    assert(resMulti.dist[0][1] == 4);  // Giữ cạnh nhỏ nhất giữa 10 và 4
    assert(resMulti.dist[0][0] == 0);  // Bỏ qua khuyên dương
    std::cout << "[PASS] Test 5: Khong lien thong (INF), da canh & khuyen duong\n";
}

int main() {
    std::cout << "=== CHAY UNIT TEST FLOYD-WARSHALL ===\n";
    testExample4Nodes();
    testSparseAndDense();
    testNegativeEdgesNoCycle();
    testNegativeCycleDetection();
    testUnreachableAndMultiedgeSelfLoop();
    std::cout << "Tat ca 5 bo unit test (7 tep edge_cases) da PASS!\n";
    return 0;
}
