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
    vector<int> d(n + 1);
    map<pair<int, int>, int> id;
    vector<vector<int>> g(n + 1);
    for (int i = 1, u, v; i < n; i++)
    {
        cin >> u >> v;
        d[u]++;
        d[v]++;
        g[u].push_back(v);
        g[v].push_back(u);
        if (u > v) swap(u, v);
        id[{u, v}] = i;
    }
    bool ok = 0;
    for (int i = 1; i <= n; i++)
    {
        if (d[i] % 2 == 0) ok = 1;
    }
    cout << 1 + ok << '\n';
    vector<int> ans(n);
    vector<array<int, 2>> vis(n + 1);
    vis[1][0] = 1;
    queue<int> q;
    // q.push(1);
    vector<int> vis2(n + 1);
    vis2[1] = 1;
    if (d[1] % 2)
    {
        for (auto y : g[1])
        {
            ans[id[{1, y}]] = 0;
            vis[y][0] = 1;
            q.push(y);
            vis2[y] = 1;
        }
    }
    else
    {
        vis[g[1][0]][0] = 1;
        q.push({g[1][0]});
        vis2[g[1][0]] = 1;
        ans[id[{1, g[1][0]}]] = 0;
        for (int i = 1; i < d[1]; i++)
        {
            ans[id[{1, g[1][i]}]] = 1;
            vis[g[1][i]][1] = 1;
            q.push(g[1][i]);
            vis2[g[1][i]] = 1;
        }
    }
    while (q.size())
    {
        int x = q.front();
        q.pop();
        int c;
        if (d[x] % 2)
        {
            if (vis[x][0]) c = 0;
            else c = 1;
        }
        else
        {
            if (vis[x][0]) c = 1;
            else c = 0;
        }
        for (auto y : g[x])
        {
            if (vis2[y]) continue;
            vis[y][c] = 1;
            vis2[y] = 1;
            q.push(y);
            int nx = x, ny = y;
            if (nx > ny) swap(nx, ny);
            ans[id[{nx, ny}]] = c;
        }
    }
    for (int i = 1; i < n; i++) cout << ans[i] + 1 << " ";
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}