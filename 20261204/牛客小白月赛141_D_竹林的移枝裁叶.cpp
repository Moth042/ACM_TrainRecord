#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
const int N = 1e5 + 9;
const int mod = 1e9 + 7;
const int MOD = 998244353;
int dx[] = {-1, 0, 1, 0}; // 上右下左
int dy[] = {0, 1, 0, -1};
int ddx[] = {-1, -1, 0, 1, 1, 1, 0, -1};
int ddy[] = {0, 1, 1, 1, 0, -1, -1, -1};
// 快读
inline i128 read()
{
    char c = getchar();
    i128 x = 0, s = 1;
    while (c < '0' || c > '9')
    {
        if (c == '-') s = -1;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
    {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * s;
}
// 快写
void write(i128 x)
{
    if (x < 0)
    {
        putchar('-');
        x = -x;
    }
    if (x > 9) write(x / 10);
    putchar(x % 10 | 48);
}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
int randint(int l, int r)
{
    return uniform_int_distribution{l, r}(rnd);
}
void moth()
{
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1);
    vector<pair<int, int>> edge(n);
    for (int i = 1; i <= n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        edge[i] = {u, v};
        g[u].push_back(v);
        g[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    int ans = 0;
    vector<int> num2(n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (deg[i] == 1) ans++;
        // if (deg[i] >= 2) num2[i]++;
        for (auto j : g[i])
        {
            if (deg[j] >= 2) num2[i]++;
        }
    }
    int df = 0;
    for (int i = 1; i < n; i++)
    {
        int cur = 0;
        if (deg[edge[i].first] != 2 && deg[edge[i].second] != 2) continue;
        auto [u, v] = edge[i];
        int l2u = num2[u] - (deg[v] >= 2), l2v = num2[v] - (deg[u] >= 2);
        // cout << u << ' ' << v << '\n';
        if (deg[u] == 2 && l2u) cur++;
        if (deg[v] == 2 && l2v) cur++;
        df = max(cur, df);
        // cout << cur << '\n';
    }
    ans += df;
    cout << ans << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}