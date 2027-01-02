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
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<>> pq;
    ll df = 0;
    vector<pair<ll, ll>> dff;
    for (int t = 1; t <= n; t++)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            ll x;
            cin >> x;
            pq.push({x - df, t});
        }
        else if (op == 2)
        {
            ll x;
            cin >> x;
            df += x;
            // ll add = 0;
            // if (dff.size()) add = dff.back().first;
            // dff.push_back({x + add, t});
        }
        else
        {
            auto [x, T] = pq.top();
            // cout << x << " " << T << '\n';
            pq.pop();
            // int l = 0, r = dff.size() - 1;
            // int ans = -1;
            // while (l <= r)
            // {
            //     int mid = l + r >> 1;
            //     if (dff[mid].second >= T)
            //     {
            //         ans = mid;
            //         r = mid - 1;
            //     }
            //     else l = mid + 1;
            // }
            // for (auto [x, y] : dff) cout << x << " " << y << '\n';
            // cout << ans << '\n';
            cout << x + df << '\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}