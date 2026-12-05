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
    vector<string> a(n + 1);
    int stx = -1, sty = -1, edx = -1, edy = -1;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        a[i] = " " + a[i];
        for (int j = 1; j <= m; j++)
        {
            if (a[i][j] == 'S')
            {
                stx = i;
                sty = j;
            }
            if (a[i][j] == 'E')
            {
                edx = i;
                edy = j;
            }
        }
    }
    vector<vector<array<int, 2>>> d(n + 1, vector<array<int, 2>>(m + 1, {(int)1e9, (int)1e9}));
    d[stx][sty][0] = 0;
    queue<array<int, 3>> q;
    q.push({stx, sty, 0});
    auto check = [&](int x, int y, int s) -> bool
    {
        if (a[x][y] == '#') return 0;
        // if (a[x][y] == 'S' || a[x][y] == 'E' || a[x][y] == '.') return 1;
        if (a[x][y] == '0') return s == 0;
        if (a[x][y] == '1') return s == 1;
        return 1;
    };
    while (q.size())
    {
        auto [x, y, s] = q.front();
        // cout << x << ' ' << y << ' ' << c << '\n';
        q.pop();
        int ns = 1 - s;
        int nd = d[x][y][s] + 1;
        if (check(x, y, ns) && d[x][y][ns] > nd)
        {
            d[x][y][ns] = nd;
            q.push({x, y, ns});
        }
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
            if (check(nx, ny, ns) && nd < d[nx][ny][ns])
            {
                d[nx][ny][ns] = nd;
                q.push({nx, ny, ns});
            }
        }
    }
    int ans = min(d[edx][edy][0], d[edx][edy][1]);
    if (ans >= 1e8) ans = -1;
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