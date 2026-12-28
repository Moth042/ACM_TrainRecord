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
    ll n, s;
    cin >> n >> s;
    ll l = 1, r = 1e9;
    ll ans = -1;
    while (l <= r)
    {
        ll mid = l + r >> 1;
        if ((mid + mid + n - 1) * n / 2 <= s)
        {
            ans = mid;
            l = mid + 1;
        }
        else r = mid - 1;
    }
    // cout << ans << '\n';
    if (ans == -1) cout << -1 << '\n';
    else
    {
        vector<int> sum(n + 1);
        for (int i = 1; i <= n; i++) sum[i] = ans + i - 1;

        ll cur = (ans + ans + n - 1) * n / 2;
        // cout << cur << ' ' << s << '\n';
        if (cur < s)
        {
            // cout << 2;
            for (int i = n; i >= 1; i--)
            {
                if (cur == s) break;
                cur++;
                sum[i]++;
            }
        }
        else if (cur > s)
        {
            cout << 1;
            for (int i = 1; i <= n; i++)
            {
                if (cur == s) break;
                cur--;
                sum[i]--;
            }
        }
        if (cur != s)
        {
            cout << -1 << '\n';
            return;
        }
        for (int i = 1; i <= n; i++) cout << sum[i] << " ";
        cout << '\n';
    }
    // cout << 1ll * (1000001 + 1000100) * 100 / 2 << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}