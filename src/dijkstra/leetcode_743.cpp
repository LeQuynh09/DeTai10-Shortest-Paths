#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        const int INF = 1e9;
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& e : times) {
            adj[e[0]].push_back({e[1], e[2]});
        }

        vector<int> dist(n + 1, INF);
        dist[k] = 0;

        using PII = pair<int, int>;
        priority_queue<PII, vector<PII>, greater<PII>> pq;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;

            for (const auto& [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[i] == INF) return -1;
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};

int main() {
    // Test vi du 1 tu LeetCode 743: times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2 -> Output: 2
    Solution sol;
    vector<vector<int>> times = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    int n = 4, k = 2;

    cout << "Ket qua test mau LeetCode 743: " << sol.networkDelayTime(times, n, k) << "\n";
    return 0;
}
