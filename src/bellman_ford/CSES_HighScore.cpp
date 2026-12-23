#include <iostream>
#include <vector>
using namespace std;

const long long INF = 1e17;

// tao kieu dl edge de gom 3 kieu thong tin cua 1 canh chung 1 goi
struct Edge
{
    int u;       // dinh xuat phat
    int v;       // dinh ket thuc
    long long w; // trong so cua canh
};
int main()
{
    int n, m;
    cin >> n >> m; // nhap so dinh n & so canh m

    // 1. Tao ds (vector) chua m canh & nhap dl
    vector<Edge> edges(m);
    for (int j = 0; j < m; j++)
    {
        int a, b;
        long long x;
        cin >> a >> b >> x;

        // gan tung gtri vao canh thu j (doi dau x thanh -x de chuyen bai toan tim mã thanh min)
        edges[j].u = a;
        edges[j].v = b;
        edges[j].w = -x;
    }

    // 2. Tao ds dist gom n+1 ô, tat ac deu dc gan san gtri INF
    vector<long long> dist(n + 1, INF);
    dist[1] = 0;

    // 3. Giai doan 1: chay beelman ford chuan (lăp n-1 lan)
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;

            if (dist[u] != INF && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w; // cap nhat dg di tot hon
            }
        }
    }
    // 4. Giai doan 2: chay them n luot de phat hien va lan truyen chu trinh am
    for (int i = 0; i <= n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            int u = edges[j].u;
            int v = edges[j].v;
            long long w = edges[j].w;

            if (dist[u] != INF)
            {
                if (dist[u] == -INF || dist[u] + w < dist[v])
                {
                    dist[v] = -INF; // danh dau dinh v chiu anh huong chu trinh am
                }
            }
        }
    }

    // 5. In kq tai dinh dich n
    if (dist[n] == -INF)
    {
        cout << -1;
    }
    else
    {
        cout << -dist[n]; // doi dau lai de tra ve trong so lon nhat
    }
    return 0;
}