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
    ll a, b, c;
    cin >> a >> b >> c;
    vector<ll> num(n + 1);
    for (int i = 1; i <= n; i++) cin >> num[i];
    vector<vector<ll>> dp(m + 1, vector<ll>(m + 1, 1e18));
    vector<ll> h(m + 1, 1e18);
    dp[0][0] = h[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        auto nh = h;
        ll cur = num[i];
        // nh[cur] = 1e18;
        for (int j = 0; j <= m; j++)
        {
            if (j == cur) continue;
            ll x1 = min(dp[cur][j], dp[j][cur]) + b - a;
            ll x2 = h[j] + c - a;
            dp[cur][j] = min(dp[cur][j], min(x1, x2));

            // ndp[cur][j] = min(ndp[cur][j], dp[cur][j]);
            // ndp[cur][j] = min(ndp[cur][j], min(dp[cur][j], dp[j][cur]) + b - a);
            // ndp[cur][j] = min(ndp[cur][j], h[j] + c - a);
            nh[cur] = min(nh[cur], dp[cur][j]);
        }
        h.swap(nh);
    }
    ll ans = a * n + *min_element(h.begin(), h.end());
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