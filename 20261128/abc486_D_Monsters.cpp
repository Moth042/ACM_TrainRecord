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
    vector<ll> l(n + 1), p(n + 1);
    for (int i = 1; i <= n; i++) cin >> l[i] >> p[i];
    if (n == 1)
    {
        if (l[1] == 1) cout << p[1] << '\n';
        else cout << -1 << '\n';
        return;
    }
    if (l[n] > n)
    {
        cout << -1 << '\n';
        return;
    }
    vector<vector<array<ll, 2>>> dp(n + 1, vector<array<ll, 2>>(n + 2, {(ll)1e18, (ll)1e18}));
    dp[0][1][0] = dp[0][0][0] = dp[0][0][1] = 0;
    // for (int i = 1; i <= n; i++)
    // {
    //     for (int j = 0; j <= 1; j++) dp[0][i][j] = 0;
    // }
    // for (int i = 1; i <= n; i++) dp[0][i][0] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n + 1; j++)
        {
            dp[i][j][0] = min(dp[i - 1][j][1], dp[i - 1][j][0]);
            // dp[i][j][1] = min(dp[i][j][1], dp[i][j][0] + p[i]);
            if (max(1, j - 1) >= l[i]) dp[i][j][1] = min(dp[i][j][1], dp[i - 1][j - 1][0] + p[i]);
            if (max(1, j - 1) >= l[i]) dp[i][j][1] = min(dp[i][j][1], dp[i - 1][j - 1][1] + p[i]);
            // cout << i << ' ' << j << ' ' << dp[i][j][0] << " " << dp[i][j][1] << '\n';
        }
    }
    ll ans = 1e18;
    for (int i = 1; i <= n + 1; i++) ans = min(ans, dp[n][i][1]);
    cout << (ans == 1e18 ? -1 : ans) << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}