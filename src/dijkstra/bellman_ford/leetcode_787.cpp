#include <iostream>
#include <vector>
using namespace std;

class Solution
{
public:
    int findCheapestPrice(int n, vector<vector<int>> &flights, int src, int dst, int k)
    {
        const int INF = 1e9;
        vector<int> dist(n, INF);
        dist[src] = 0;

        for (int i = 0; i <= k; i++)
        {
            vector<int> temp = dist;
            bool updated = false;

            for (const auto &f : flights)
            {
                int u = f[0];
                int v = f[1];
                int w = f[2];

                if (dist[u] != INF && dist[u] + w < temp[v])
                {
                    temp[v] = dist[u] + w;
                    updated = true;
                }
            }

            dist = temp;
            if (!updated)
                break;
        }

        return (dist[dst] == INF) ? -1 : dist[dst];
    }
};

int main()
{
    int n, m, src, dst, k;
    cout << "Nhap n, m, src, dst, k: ";
    cin >> n >> m >> src >> dst >> k;

    vector<vector<int>> flights(m, vector<int>(3));
    cout << "Nhap " << m << " chuyen bay (u v w):\n";
    for (int i = 0; i < m; i++)
    {
        cin >> flights[i][0] >> flights[i][1] >> flights[i][2];
    }

    Solution sol;
    cout << "Chi phi re nhat: " << sol.findCheapestPrice(n, flights, src, dst, k) << endl;
    return 0;
}