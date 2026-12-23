#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <cmath>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

const long long INF = 1e15;

struct Edge {
    int u, v;
    long long w;
};

struct Result {
    vector<long long> dist;
    long long ops = 0;
};

Result dijkstra_array(int n, const vector<vector<pair<int, long long>>>& adj, int src) {
    Result res;
    res.dist.assign(n, INF);
    vector<bool> visited(n, false);
    res.dist[src] = 0;

    for (int i = 0; i < n; ++i) {
        int u = -1;
        long long best = INF;
        for (int v = 0; v < n; ++v) {
            res.ops++;
            if (!visited[v] && res.dist[v] < best) {
                best = res.dist[v];
                u = v;
                res.ops++;
            }
        }
        if (u == -1) break;
        visited[u] = true;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            res.ops++;
            if (res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                res.ops++;
            }
        }
    }
    return res;
}

Result dijkstra_heap(int n, const vector<vector<pair<int, long long>>>& adj, int src) {
    Result res;
    res.dist.assign(n, INF);
    res.dist[src] = 0;

    using PII = pair<long long, int>;
    priority_queue<PII, vector<PII>, greater<PII>> pq;
    pq.push({0, src});
    res.ops++;

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        res.ops++;

        if (d > res.dist[u]) continue;

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second;
            res.ops++;
            if (res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                pq.push({res.dist[v], v});
                res.ops += 2;
            }
        }
    }
    return res;
}

long long n_times_dijkstra_array(int n, const vector<vector<pair<int, long long>>>& adj) {
    long long total_ops = 0;
    for (int i = 0; i < n; ++i) total_ops += dijkstra_array(n, adj, i).ops;
    return total_ops;
}

long long n_times_dijkstra_heap(int n, const vector<vector<pair<int, long long>>>& adj) {
    long long total_ops = 0;
    for (int i = 0; i < n; ++i) total_ops += dijkstra_heap(n, adj, i).ops;
    return total_ops;
}

vector<vector<pair<int, long long>>> generate_adj(int n, long long target_m, mt19937& rng) {
    vector<Edge> edges;
    uniform_int_distribution<long long> weight_dist(1, 100);
    uniform_int_distribution<int> node_dist(0, n - 1);

    for (int i = 0; i < n - 1; ++i) {
        edges.push_back({i, i + 1, weight_dist(rng)});
    }

    long long max_edges = 1LL * n * (n - 1);
    target_m = min(target_m, max_edges);

    if (target_m > max_edges / 2) {
        edges.clear();
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (u != v) edges.push_back({u, v, weight_dist(rng)});
        shuffle(edges.begin(), edges.end(), rng);
        edges.resize(target_m);
    } else {
        while ((long long)edges.size() < target_m) {
            int u = node_dist(rng), v = node_dist(rng);
            if (u != v) edges.push_back({u, v, weight_dist(rng)});
        }
    }

    vector<vector<pair<int, long long>>> adj(n);
    for (const auto& e : edges) adj[e.u].push_back({e.v, e.w});
    return adj;
}

void run_stress_test() {
    mt19937 rng(42);
    for (int t = 0; t < 20; ++t) {
        auto adj = generate_adj(40, 200, rng);
        auto r_arr = dijkstra_array(40, adj, 0);
        auto r_heap = dijkstra_heap(40, adj, 0);
        if (r_arr.dist != r_heap.dist) {
            cerr << "[LOI] Sai lech giua Dijkstra Array va Dijkstra Heap!\n";
            exit(1);
        }
    }
    cout << "[OK] Vuot qua 20 bo Stress Test (Dijkstra Array == Dijkstra Heap)!\n";
}

struct Stats {
    double mean_ms;
    double std_ms;
    double mean_ops;
};

template <typename Func>
Stats measure(Func f, int trials = 5) {
    vector<double> times;
    double total_ops = 0;
    for (int i = 0; i < trials; ++i) {
        auto start = chrono::high_resolution_clock::now();
        long long ops = f();
        auto end = chrono::high_resolution_clock::now();
        times.push_back(chrono::duration<double, milli>(end - start).count());
        total_ops += ops;
    }
    double mean = 0;
    for (double x : times) mean += x;
    mean /= trials;

    double sq_sum = 0;
    for (double x : times) sq_sum += (x - mean) * (x - mean);
    return {mean, sqrt(sq_sum / trials), total_ops / trials};
}

int main() {
    run_stress_test();

    ofstream csv("ket_qua_dijkstra.csv");
    csv << "Scenario,Algorithm,n,m,Mean_Time_ms,Std_Time_ms,Mean_Ops\n";

    mt19937 rng(2026);
    vector<int> sizes = {100, 200, 400, 600, 800, 1000, 1500, 2000};

    for (const string& sc : {"Sparse", "Dense"}) {
        cout << "Dang do kich ban: " << sc << "...\n";
        for (int n : sizes) {
            long long m = (sc == "Sparse") ? (3LL * n) : (1LL * n * (n - 1) / 2);
            auto adj = generate_adj(n, m, rng);

            auto s_arr = measure([&]() { return dijkstra_array(n, adj, 0).ops; });
            auto s_heap = measure([&]() { return dijkstra_heap(n, adj, 0).ops; });

            csv << sc << ",Dijkstra_Array," << n << "," << m << "," << s_arr.mean_ms << "," << s_arr.std_ms << "," << (long long)s_arr.mean_ops << "\n";
            csv << sc << ",Dijkstra_Heap," << n << "," << m << "," << s_heap.mean_ms << "," << s_heap.std_ms << "," << (long long)s_heap.mean_ops << "\n";
        }
    }

    int fixed_n = 300;
    long long max_m = 1LL * fixed_n * (fixed_n - 1);
    for (int pct = 5; pct <= 95; pct += 10) {
        long long m = max_m * pct / 100;
        auto adj = generate_adj(fixed_n, m, rng);

        auto s_narr = measure([&]() { return n_times_dijkstra_array(fixed_n, adj); });
        auto s_nheap = measure([&]() { return n_times_dijkstra_heap(fixed_n, adj); });

        csv << "Density_Sweep_" << pct << "pct,N_Times_Dijkstra_Array," << fixed_n << "," << m << "," << s_narr.mean_ms << "," << s_narr.std_ms << "," << (long long)s_narr.mean_ops << "\n";
        csv << "Density_Sweep_" << pct << "pct,N_Times_Dijkstra_Heap," << fixed_n << "," << m << "," << s_nheap.mean_ms << "," << s_nheap.std_ms << "," << (long long)s_nheap.mean_ops << "\n";
    }

    csv.close();
    cout << "[HOAN TAT] Da xuat so lieu ra file 'ket_qua_dijkstra.csv'!\n";
    return 0;
}
