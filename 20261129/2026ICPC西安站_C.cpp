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
    ll n, m, x, y, z;
    cin >> n >> m >> x >> y >> z;
    vector<ll> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    vector<ll> dp(n + 1, 4e18);
    for (int i = 1; i <= n; i++) dp[i] = x + y * abs(b[1] - a[i]) + z * (i - 1);
    for (int i = 2; i <= m; i++)
    {
        vector<ll> p(n + 2, 4e18), s(n + 2, 4e18);
        for (int j = 1; j <= n; j++) p[j] = min(p[j - 1], dp[j] - z * j);
        for (int j = n; j >= 1; j--) s[j] = min(s[j + 1], dp[j] - z * j);
        vector<ll> ndp(n + 1, 4e18);
        for (int j = 1; j <= n; j++)
        {
            if (j != 1) ndp[j] = min(ndp[j], p[j - 1] + y * abs(b[i] - a[j]) + z * (j - 1));
            ndp[j] = min(ndp[j], s[j] + x + z * (j - 1 + n) + y * abs(b[i] - a[j]));
        }
        dp.swap(ndp);
    }
    ll ans = 4e18;
    for (int i = 1; i <= n; i++) ans = min(ans, dp[i] + z * (n - i));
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