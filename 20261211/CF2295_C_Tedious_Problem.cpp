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
    ll n, x;
    cin >> n >> x;
    vector<ll> a(n + 2);
    a[n + 1] = 1e18;
    for (int i = 1; i <= n; i++) cin >> a[i];
    string op;
    if (n == 1)
    {
        cout << "-\n";
        return;
    }
    if (x == 1) op = "+*-";
    else op = "*+-";
    // cout << op << '\n';
    vector<char> ans(n + 1);
    for (int i = n; i >= 1; i--)
    {
        // for (int j = 0; j < 3; j++)
        // {
        //     char cur = op[j];
        //     if (cur == '*' && a[i] * x <= a[i + 1])
        //     {
        //         a[i] *= x;
        //         ans[i] = '*';
        //         break;
        //     }
        //     if (cur == '+' && a[i] + x <= a[i + 1])
        //     {
        //         a[i] += x;
        //         ans[i] = '+';
        //         break;
        //     }
        //     ans[i] = '-';
        // }
        if (a[i] > a[i + 1])
        {
            cout << -1 << '\n';
            return;
        }
        if (x == 1 || a[i] == 1)
        {
            if (a[i] + x <= a[i + 1])
            {
                a[i] += x;
                ans[i] = '+';
            }
            else if (a[i] * x <= a[i + 1])
            {
                a[i] *= x;
                ans[i] = '*';
            }
            else ans[i] = '-';
        }
        else
        {
            if (a[i] * x <= a[i + 1])
            {
                a[i] *= x;
                ans[i] = '*';
            }
            else if (a[i] + x <= a[i + 1])
            {
                a[i] += x;
                ans[i] = '+';
            }
            else ans[i] = '-';
        }
    }
    vector<pair<ll, ll>> b(n + 1);
    for (int i = 1; i <= n; i++)
    {
        b[i].first = a[i];
        b[i].second = i;
    }
    sort(b.begin() + 1, b.end());
    for (int i = 1; i <= n; i++)
    {
        if (b[i].second != i)
        {
            cout << -1 << '\n';
            return;
        }
    }
    for (int i = 1; i <= n; i++) cout << ans[i];
    cout << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}