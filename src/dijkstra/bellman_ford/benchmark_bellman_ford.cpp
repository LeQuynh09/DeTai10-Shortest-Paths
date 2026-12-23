#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

const long long INF = 100000000000000000LL;

struct Edge
{
    int u;
    int v;
    long long w;
};

struct BFResult
{
    bool has_neg_cycle;
    long long ops;
};

struct Stats
{
    double mean_time_ms;
    double std_time_ms;
    double mean_ops;
};

// Phien ban 1: Bellman-Ford chuan (co dinh n - 1 luot + 1 luot kiem tra)

template <bool COUNT_OPS>
BFResult bellman_ford_standard(int n, const vector<Edge> &edges, int src, vector<long long> &dist)
{
    dist.assign(n + 1, INF);
    dist[src] = 0;
    long long ops = 0;
    int m = static_cast<int>(edges.size());

    // Giai doan 1: n - 1 luot thu gian toan bo m canh
    for (int i = 1; i <= n - 1; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;

            if (COUNT_OPS)
                ++ops; // So sanh dist[u] != INF
            if (dist[u] != INF)
            {
                if (COUNT_OPS)
                    ++ops; // So sanh dist[u] + w < dist[v]
                if (dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                    if (COUNT_OPS)
                        ++ops; // Gan cap nhat khoang cach
                }
            }
        }
    }

    // Giai doan 2: Luot thu n kiem tra chu trinh am
    bool has_neg_cycle = false;
    for (int j = 0; j < m; ++j)
    {
        int u = edges[j].u;
        int v = edges[j].v;
        long long w = edges[j].w;

        if (COUNT_OPS)
            ++ops; // So sanh dist[u] != INF
        if (dist[u] != INF)
        {
            if (COUNT_OPS)
                ++ops; // So sanh dist[u] + w < dist[v]
            if (dist[u] + w < dist[v])
            {
                has_neg_cycle = true;
                if (COUNT_OPS)
                    ++ops; // Gan co chu trinh am
                break;
            }
        }
    }

    BFResult res;
    res.has_neg_cycle = has_neg_cycle;
    res.ops = ops;
    return res;
}

// Phien ban 2: Bellman-Ford toi uu dung som (bien co updated)

template <bool COUNT_OPS>
BFResult bellman_ford_early_exit(int n, const vector<Edge> &edges, int src, vector<long long> &dist)
{
    dist.assign(n + 1, INF);
    dist[src] = 0;
    long long ops = 0;
    int m = static_cast<int>(edges.size());
    bool stopped_early = false;

    // Giai doan 1: Toi da n - 1 luot thu gian canh
    for (int i = 1; i <= n - 1; ++i)
    {
        bool updated = false;
        for (int j = 0; j < m; ++j)
        {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;

            if (COUNT_OPS)
                ++ops; // So sanh dist[u] != INF
            if (dist[u] != INF)
            {
                if (COUNT_OPS)
                    ++ops; // So sanh dist[u] + w < dist[v]
                if (dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                    updated = true;
                    if (COUNT_OPS)
                        ++ops; // Gan cap nhat khoang cach
                }
            }
        }

        if (COUNT_OPS)
            ++ops; // So sanh dieu kien dung som
        if (!updated)
        {
            stopped_early = true;
            break;
        }
    }

    // Neu da dung som truoc luot n thi chac chan khong ton tai chu trinh am tiep can duoc tu src
    if (stopped_early)
    {
        BFResult res;
        res.has_neg_cycle = false;
        res.ops = ops;
        return res;
    }

    // Giai doan 2: Luot thu n kiem tra chu trinh am
    bool has_neg_cycle = false;
    for (int j = 0; j < m; ++j)
    {
        int u = edges[j].u;
        int v = edges[j].v;
        long long w = edges[j].w;

        if (COUNT_OPS)
            ++ops; // So sanh dist[u] != INF
        if (dist[u] != INF)
        {
            if (COUNT_OPS)
                ++ops; // So sanh dist[u] + w < dist[v]
            if (dist[u] + w < dist[v])
            {
                has_neg_cycle = true;
                if (COUNT_OPS)
                    ++ops; // Gan co chu trinh am
                break;
            }
        }
    }

    BFResult res;
    res.has_neg_cycle = has_neg_cycle;
    res.ops = ops;
    return res;
}

// Sinh do thi co huong lien thong manh, CO canh am, KHONG chu trinh am
// Su dung the nang Johnson: w(u, v) = w0(u, v) + h[u] - h[v]

vector<Edge> generate_graph_no_neg_cycle(int n, int m, mt19937 &rng)
{
    long long max_m = 1LL * n * (n - 1);
    if (m < n)
        m = n;
    if (m > max_m)
        m = static_cast<int>(max_m);

    // Tao the nang ngau nhien h[1..n] va trong so goc duong w0
    uniform_int_distribution<int> pot_dist(0, 500);
    uniform_int_distribution<int> w0_dist(1, 100);
    vector<int> h(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        h[i] = pot_dist(rng);
    }

    auto make_weight = [&](int u, int v) -> long long
    {
        return static_cast<long long>(w0_dist(rng) + h[u] - h[v]);
    };

    // Buoc 1: Tao chu trinh Hamilton ngau nhien de dam bao lien thong manh
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end(), rng);

    vector<Edge> edges;
    edges.reserve(static_cast<size_t>(m));

    if (m < max_m / 4)
    {
        // Do thi thua: dung unordered_set tranh canh trung
        unordered_set<long long> used;
        used.reserve(static_cast<size_t>(m) * 2);

        for (int i = 0; i < n; ++i)
        {
            int u = perm[i];
            int v = perm[(i + 1) % n];
            long long key = 1LL * u * (n + 1) + v;
            used.insert(key);
            Edge e;
            e.u = u;
            e.v = v;
            e.w = make_weight(u, v);
            edges.push_back(e);
        }

        uniform_int_distribution<int> node_dist(1, n);
        while (static_cast<int>(edges.size()) < m)
        {
            int u = node_dist(rng);
            int v = node_dist(rng);
            if (u == v)
                continue;
            long long key = 1LL * u * (n + 1) + v;
            if (used.insert(key).second)
            {
                Edge e;
                e.u = u;
                e.v = v;
                e.w = make_weight(u, v);
                edges.push_back(e);
            }
        }
    }
    else
    {
        // Do thi day: liet ke cac canh con lai, xao tron va lay m - n canh
        size_t stride = static_cast<size_t>(n + 1);
        vector<char> used_mat(stride * stride, 0);

        for (int i = 0; i < n; ++i)
        {
            int u = perm[i];
            int v = perm[(i + 1) % n];
            used_mat[static_cast<size_t>(u) * stride + static_cast<size_t>(v)] = 1;
            Edge e;
            e.u = u;
            e.v = v;
            e.w = make_weight(u, v);
            edges.push_back(e);
        }

        vector<pair<int, int>> candidates;
        candidates.reserve(static_cast<size_t>(max_m - n));
        for (int u = 1; u <= n; ++u)
        {
            for (int v = 1; v <= n; ++v)
            {
                if (u != v && !used_mat[static_cast<size_t>(u) * stride + static_cast<size_t>(v)])
                {
                    candidates.push_back(make_pair(u, v));
                }
            }
        }

        shuffle(candidates.begin(), candidates.end(), rng);
        int need = m - n;
        for (int i = 0; i < need; ++i)
        {
            int u = candidates[i].first;
            int v = candidates[i].second;
            Edge e;
            e.u = u;
            e.v = v;
            e.w = make_weight(u, v);
            edges.push_back(e);
        }
    }

    // Xao tron ngau nhien thu tu danh sach canh
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

// ============================================================
// Sinh do thi co chu trinh am (dung cho 5 test cuoi cua Stress Test)
// ============================================================
vector<Edge> generate_graph_with_neg_cycle(int n, int m, mt19937 &rng)
{
    vector<Edge> edges = generate_graph_no_neg_cycle(n, m, rng);
    // Ep canh (edges[0].v -> edges[0].u) co trong so rat am de tao chu trinh 2 dinh tong am
    int a = edges[0].u;
    int b = edges[0].v;
    bool updated = false;
    for (size_t i = 0; i < edges.size(); ++i)
    {
        if (edges[i].u == b && edges[i].v == a)
        {
            edges[i].w = -100000;
            updated = true;
            break;
        }
    }
    if (!updated)
    {
        Edge e;
        e.u = b;
        e.v = a;
        e.w = -100000;
        edges.push_back(e);
    }
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}

// Tinh trung binh va do lech chuan mau (sample std)

Stats compute_stats(const vector<double> &times, const vector<double> &ops_list)
{
    int k = static_cast<int>(times.size());
    double sum_t = 0.0;
    double sum_o = 0.0;
    for (int i = 0; i < k; ++i)
    {
        sum_t += times[i];
        sum_o += ops_list[i];
    }
    double mean_t = sum_t / k;
    double mean_o = sum_o / k;

    double var_t = 0.0;
    if (k > 1)
    {
        for (int i = 0; i < k; ++i)
        {
            double diff = times[i] - mean_t;
            var_t += diff * diff;
        }
        var_t /= (k - 1);
    }

    Stats st;
    st.mean_time_ms = mean_t;
    st.std_time_ms = sqrt(var_t);
    st.mean_ops = mean_o;
    return st;
}

void write_csv_row(ofstream &csv, const string &scenario, const string &algo, int n, int m, const Stats &st)
{
    csv << scenario << ","
        << algo << ","
        << n << ","
        << m << ","
        << fixed << setprecision(6) << st.mean_time_ms << ","
        << fixed << setprecision(6) << st.std_time_ms << ","
        << fixed << setprecision(2) << st.mean_ops << "\n";
}

// Stress Test: Doi chieu 20 bo do thi ngau nhien truoc khi do
// (15 bo khong co chu trinh am + 5 bo co chu trinh am)

bool run_stress_test(mt19937 &rng)
{
    cout << "=== BAT DAU STRESS TEST (20 BO DO THI NGAU NHIEN) ===\n";
    uniform_int_distribution<int> n_no_cyc(5, 60);
    uniform_int_distribution<int> n_with_cyc(5, 30);

    vector<long long> dist_std, dist_early;

    for (int t = 1; t <= 20; ++t)
    {
        bool expect_neg_cycle = (t > 15);
        int n = expect_neg_cycle ? n_with_cyc(rng) : n_no_cyc(rng);
        int max_m = n * (n - 1);
        uniform_int_distribution<int> m_dist(n, min(max_m, 6 * n));
        int m = m_dist(rng);

        vector<Edge> edges = expect_neg_cycle
                                 ? generate_graph_with_neg_cycle(n, m, rng)
                                 : generate_graph_no_neg_cycle(n, m, rng);

        uniform_int_distribution<int> src_dist(1, n);
        int src = src_dist(rng);

        BFResult r_std = bellman_ford_standard<true>(n, edges, src, dist_std);
        BFResult r_early = bellman_ford_early_exit<true>(n, edges, src, dist_early);

        if (r_std.has_neg_cycle != expect_neg_cycle || r_early.has_neg_cycle != expect_neg_cycle)
        {
            cout << "[FAIL] Test " << t << ": sai ket qua phat hien chu trinh am!\n";
            return false;
        }
        if (!expect_neg_cycle && dist_std != dist_early)
        {
            cout << "[FAIL] Test " << t << ": mang khoang cach khong trung khop!\n";
            return false;
        }
    }

    cout << "[PASS] Ca 20/20 bo Stress Test trung khop 100% (15 khong chu trinh am + 5 co chu trinh am).\n\n";
    return true;
}

int main()
{
    mt19937 rng(20261217);
    const int REPEATS = 5;
    volatile long long sink = 0; // Ngan trinh bien dich -O2 toi uu mat vong lap do

    if (!run_stress_test(rng))
    {
        return 1;
    }

    ofstream csv("ket_qua_bellman_ford.csv");
    if (!csv.is_open())
    {
        cerr << "Loi: Khong the tao file ket_qua_bellman_ford.csv!\n";
        return 1;
    }
    csv << "Scenario,Algorithm,n,m,Mean_Time_ms,Std_Time_ms,Mean_Ops\n";

    vector<long long> dist;

    // 1.1: SSSP tren DO THI THUA (m = 3n)

    vector<int> sparse_ns = {100, 200, 400, 600, 800, 1000, 1500, 2000};
    cout << "=== KICH BAN 1A: SSSP DO THI THUA (m = 3n) ===\n";
    for (size_t idx = 0; idx < sparse_ns.size(); ++idx)
    {
        int n = sparse_ns[idx];
        int m = 3 * n;
        vector<double> t_std, o_std, t_early, o_early;

        for (int r = 0; r < REPEATS; ++r)
        {
            vector<Edge> edges = generate_graph_no_neg_cycle(n, m, rng);

            // Dem ops + lam nong cache truoc khi bam gio cho BF_Standard
            BFResult ops_r1 = bellman_ford_standard<true>(n, edges, 1, dist);
            o_std.push_back(static_cast<double>(ops_r1.ops));

            chrono::high_resolution_clock::time_point t0 = chrono::high_resolution_clock::now();
            BFResult run_r1 = bellman_ford_standard<false>(n, edges, 1, dist);
            chrono::high_resolution_clock::time_point t1 = chrono::high_resolution_clock::now();
            sink += dist[n] + (run_r1.has_neg_cycle ? 1 : 0);
            t_std.push_back(chrono::duration<double, milli>(t1 - t0).count());

            // Dem ops + lam nong cache truoc khi bam gio cho BF_EarlyExit
            BFResult ops_r2 = bellman_ford_early_exit<true>(n, edges, 1, dist);
            o_early.push_back(static_cast<double>(ops_r2.ops));

            chrono::high_resolution_clock::time_point t2 = chrono::high_resolution_clock::now();
            BFResult run_r2 = bellman_ford_early_exit<false>(n, edges, 1, dist);
            chrono::high_resolution_clock::time_point t3 = chrono::high_resolution_clock::now();
            sink += dist[n] + (run_r2.has_neg_cycle ? 1 : 0);
            t_early.push_back(chrono::duration<double, milli>(t3 - t2).count());
        }

        Stats s_std = compute_stats(t_std, o_std);
        Stats s_early = compute_stats(t_early, o_early);
        write_csv_row(csv, "SSSP_Sparse", "BF_Standard", n, m, s_std);
        write_csv_row(csv, "SSSP_Sparse", "BF_EarlyExit", n, m, s_early);

        cout << "n=" << setw(4) << n << ", m=" << setw(5) << m
             << " | Std: " << fixed << setprecision(3) << s_std.mean_time_ms << " ms"
             << " | EarlyExit: " << s_early.mean_time_ms << " ms\n"
             << flush;
    }

    // 1.2: SSSP tren DO THI DAY (m = n(n-1)/2)

    vector<int> dense_ns = {100, 150, 200, 300, 400, 500, 600, 700};
    cout << "\n=== KICH BAN 1B: SSSP DO THI DAY (m = n(n-1)/2) ===\n";
    for (size_t idx = 0; idx < dense_ns.size(); ++idx)
    {
        int n = dense_ns[idx];
        int m = n * (n - 1) / 2;
        vector<double> t_std, o_std, t_early, o_early;

        for (int r = 0; r < REPEATS; ++r)
        {
            vector<Edge> edges = generate_graph_no_neg_cycle(n, m, rng);

            BFResult ops_r1 = bellman_ford_standard<true>(n, edges, 1, dist);
            o_std.push_back(static_cast<double>(ops_r1.ops));

            chrono::high_resolution_clock::time_point t0 = chrono::high_resolution_clock::now();
            BFResult run_r1 = bellman_ford_standard<false>(n, edges, 1, dist);
            chrono::high_resolution_clock::time_point t1 = chrono::high_resolution_clock::now();
            sink += dist[n] + (run_r1.has_neg_cycle ? 1 : 0);
            t_std.push_back(chrono::duration<double, milli>(t1 - t0).count());

            BFResult ops_r2 = bellman_ford_early_exit<true>(n, edges, 1, dist);
            o_early.push_back(static_cast<double>(ops_r2.ops));

            chrono::high_resolution_clock::time_point t2 = chrono::high_resolution_clock::now();
            BFResult run_r2 = bellman_ford_early_exit<false>(n, edges, 1, dist);
            chrono::high_resolution_clock::time_point t3 = chrono::high_resolution_clock::now();
            sink += dist[n] + (run_r2.has_neg_cycle ? 1 : 0);
            t_early.push_back(chrono::duration<double, milli>(t3 - t2).count());
        }

        Stats s_std = compute_stats(t_std, o_std);
        Stats s_early = compute_stats(t_early, o_early);
        write_csv_row(csv, "SSSP_Dense", "BF_Standard", n, m, s_std);
        write_csv_row(csv, "SSSP_Dense", "BF_EarlyExit", n, m, s_early);

        cout << "n=" << setw(3) << n << ", m=" << setw(6) << m
             << " | Std: " << fixed << setprecision(3) << s_std.mean_time_ms << " ms"
             << " | EarlyExit: " << s_early.mean_time_ms << " ms\n"
             << flush;
    }

    // 2: APSP (chay n lan Bellman-Ford), n = 150, mat do 5% -> 95%

    const int n_apsp = 150;
    const long long max_m_apsp = 1LL * n_apsp * (n_apsp - 1);
    cout << "\n=== KICH BAN 2: APSP (n = " << n_apsp << ", mat do 5% -> 95%, buoc 10%) ===\n";

    for (int pct = 5; pct <= 95; pct += 10)
    {
        int m = static_cast<int>((max_m_apsp * pct + 50) / 100);
        if (m < n_apsp)
            m = n_apsp;
        if (m > max_m_apsp)
            m = static_cast<int>(max_m_apsp);

        vector<double> t_std, o_std, t_early, o_early;

        for (int r = 0; r < REPEATS; ++r)
        {
            vector<Edge> edges = generate_graph_no_neg_cycle(n_apsp, m, rng);

            // BF_Standard: dem tong ops cho n lan chay
            long long total_ops_1 = 0;
            for (int s = 1; s <= n_apsp; ++s)
            {
                BFResult op_r = bellman_ford_standard<true>(n_apsp, edges, s, dist);
                total_ops_1 += op_r.ops;
            }
            o_std.push_back(static_cast<double>(total_ops_1));

            long long local_sum_1 = 0;
            chrono::high_resolution_clock::time_point t0 = chrono::high_resolution_clock::now();
            for (int s = 1; s <= n_apsp; ++s)
            {
                BFResult run_r = bellman_ford_standard<false>(n_apsp, edges, s, dist);
                local_sum_1 += dist[(s % n_apsp) + 1] + (run_r.has_neg_cycle ? 1 : 0);
            }
            chrono::high_resolution_clock::time_point t1 = chrono::high_resolution_clock::now();
            sink += local_sum_1;
            t_std.push_back(chrono::duration<double, milli>(t1 - t0).count());

            // BF_EarlyExit: dem tong ops cho n lan chay
            long long total_ops_2 = 0;
            for (int s = 1; s <= n_apsp; ++s)
            {
                BFResult op_r = bellman_ford_early_exit<true>(n_apsp, edges, s, dist);
                total_ops_2 += op_r.ops;
            }
            o_early.push_back(static_cast<double>(total_ops_2));

            long long local_sum_2 = 0;
            chrono::high_resolution_clock::time_point t2 = chrono::high_resolution_clock::now();
            for (int s = 1; s <= n_apsp; ++s)
            {
                BFResult run_r = bellman_ford_early_exit<false>(n_apsp, edges, s, dist);
                local_sum_2 += dist[(s % n_apsp) + 1] + (run_r.has_neg_cycle ? 1 : 0);
            }
            chrono::high_resolution_clock::time_point t3 = chrono::high_resolution_clock::now();
            sink += local_sum_2;
            t_early.push_back(chrono::duration<double, milli>(t3 - t2).count());
        }

        Stats s_std = compute_stats(t_std, o_std);
        Stats s_early = compute_stats(t_early, o_early);
        write_csv_row(csv, "APSP_Density", "BF_Standard", n_apsp, m, s_std);
        write_csv_row(csv, "APSP_Density", "BF_EarlyExit", n_apsp, m, s_early);

        cout << "Mat do=" << setw(2) << pct << "%, m=" << setw(5) << m
             << " | Std: " << fixed << setprecision(3) << s_std.mean_time_ms << " ms"
             << " | EarlyExit: " << s_early.mean_time_ms << " ms\n"
             << flush;
    }

    csv.close();
    cout << "\nHoan tat! Da xuat toan bo ket qua ra file: ket_qua_bellman_ford.csv (sink=" << sink << ")\n";
    return 0;
}