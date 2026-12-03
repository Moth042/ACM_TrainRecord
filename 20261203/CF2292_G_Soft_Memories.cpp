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
    ll m, k;
    cin >> m >> k;
    vector<ll> a(m + 1);
    for (int i = 1; i <= m; i++) cin >> a[i];
    sort(a.begin() + 1, a.end());
    ll ans = 0;
    for (int i = 1; (1 << i) <= m; i++)
    {
        int n = 1 << i;
        vector<int> lev(n + 1);
        lev[n] = i;
        lev[n - 1] = i - 2;
        int idx = n - 2;
        for (int j = 1; j <= i - 1; j++)
        {
            for (int k = 1; k <= (1 << j); k++)
            {
                if (idx >= 1) lev[idx--] = i - j - 2;
            }
        }
        sort(lev.begin() + 1, lev.end());
        ll cur = -k * (n - 1);
        int z = 0, f = 0;
        for (int i = 1; i <= n; i++)
        {
            if (lev[i] < 0) f++;
            else z++;
        }
        for (int i = 1; i <= f; i++) cur += lev[i] * a[i];
        int idx2 = f + 1;
        for (int i = m - z + 1; i <= m; i++) cur += lev[idx2++] * a[i];
        ans = max(ans, cur);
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