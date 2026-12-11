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
    vector<ll> a(n);

    for (auto &x : a) cin >> x;
    int m;
    cin >> m;
    vector<pair<int, ll>> q(m + 1);
    for (int i = 1; i <= m; i++) cin >> q[i].first >> q[i].second;
    // for (auto i : a) cout << i << '\n';
    int ans = 10;
    for (int i = 1; i < (1 << n); i++)
    {
        vector<ll> cur;
        for (int j = 0; j < n; j++)
        {
            if (i >> j & 1) cur.push_back(a[j]);
        }
        // cout<<cur.size();
        // return;
        bool ok = 1;
        // if (i == 7)
        // {
        //     cout << cur.size() << '\n';
        //     cout << accumulate(cur.begin(), cur.end(), 0ll) << '\n';
        // }
        for (int j = 1; j <= m; j++)
        {
            ll sum = q[j].second;
            if (q[j].first == 1)
            {
                if (accumulate(cur.begin(), cur.end(), 0ll) < sum) ok = 0;
            }
            else
            {
                if (*min_element(cur.begin(), cur.end()) > sum) ok = 0;
            }
        }

        if (ok)
        {
            ans = min(ans, __builtin_popcount(i));
            // cout << i << '\n';
        }
    }
    if (ans == 10) ans = -1;
    cout << ans;
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}