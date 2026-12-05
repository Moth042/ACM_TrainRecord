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
    vector<vector<int>> a(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++) cin >> a[i][j];
    }
    vector<vector<int>> d(n + 1, vector<int>(n + 1, 1e9)), vis(n + 1, vector<int>(n + 1));
    vis[1][1] = 1;
    d[1][1] = 1;
    queue<pair<int, int>> q;
    q.push({1, 1});
    while (q.size())
    {
        auto [x, y] = q.front();
        // cout << x << " " << y << '\n';
        q.pop();
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx >= 1 && nx <= n && ny >= 1 && ny <= n && !vis[nx][ny])
            {
                if ((nx + ny) % 2 && a[nx][ny] < a[x][y])
                {
                    d[nx][ny] = d[x][y] + 1;
                    vis[nx][ny] = 1;
                    q.push({nx, ny});
                }
                if ((nx + ny) % 2 == 0 && (a[nx][ny] > a[x][y]))
                {
                    d[nx][ny] = d[x][y] + 1;
                    vis[nx][ny] = 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    cout << (d[n][n] >= 1000000000 ? -1 : d[n][n]);
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}