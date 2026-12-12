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
struct Node
{
    int x, y;
    bool operator<(const Node &o) const
    {
        if (x == o.x) return y < o.y;
        return x < o.x;
        // return x < o.x && y < o.y;
    }
};
void moth()
{
    int n;
    cin >> n;
    vector<Node> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i].x >> a[i].y;
    sort(a.begin() + 1, a.end());
    vector<Node> dp(n + 1, {0, 0});
    int ans = 0;
    for (int i = 1; i <= n; i++)
    {
        int idx = ans;
        int l = 0, r = ans;
        while (l <= r)
        {
            int mid = (l + r) >> 1;
            if (dp[mid].x > a[i].x || dp[mid].y > a[i].y)
            {
                idx = mid;
                r = mid - 1;
            }
            else l = mid + 1;
        }
        if (idx - 1 >= 0)
        {
            if (a[i].x >= dp[idx - 1].x && a[i].y >= dp[idx - 1].y)
            {
                dp[idx] = a[i];
                // cout << idx << '\n';
                if (ans == idx) ans++;
            }
        }
        else
        {
            dp[idx] = a[i];
            if (ans == idx) ans++;
        }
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