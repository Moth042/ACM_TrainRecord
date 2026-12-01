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
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n), G(n * 2);
    vector<int> deg(n * 2), vis(n * 2);
    for (int i = 1; i <= m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        --u;
        --v;
        --c;
        g[u].push_back(v);
        g[v].push_back(u);
        G[u * 2 + c].push_back(v * 2 + 1 - c);
        deg[v * 2 + 1 - c]++;
        G[v * 2 + c].push_back(u * 2 + 1 - c);
        deg[u * 2 + 1 - c]++;
    }
    vector<int> id(n, -1);
    int cnt = 0;
    auto dfs = [&](auto &&self, int x) -> void
    {
        id[x] = cnt;
        for (auto y : g[x])
        {
            if (id[y] != -1) continue;
            self(self, y);
        }
    };
    for (int i = 0; i < n; i++)
    {
        if (id[i] == -1) dfs(dfs, i);
        cnt++;
    }
    queue<int> q;
    for (int i = 0; i < n * 2; i++)
    {
        if (deg[i] == 0) q.push(i);
    }
    while (q.size())
    {
        int x = q.front();
        q.pop();
        // if (vis[x]) continue;
        // vis[x] = 1;
        for (auto y : G[x])
        {
            if (--deg[y] == 0) q.push(y);
        }
    }
    int ans = 0;
    vector<int> ok(cnt);
    for (int i = 0; i < n * 2; i++)
    {
        if (deg[i] > 0) ok[id[i / 2]] = 1;
    }
    for (int i = 0; i < cnt; i++)
    {
        if (ok[i]) ans++;
    }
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