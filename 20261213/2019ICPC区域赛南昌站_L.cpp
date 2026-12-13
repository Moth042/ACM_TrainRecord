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
    vector<vector<int>> a(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++) cin >> a[i][j];
    }
    if (n == 1)
    {
        cout << 1 << '\n';
        return;
    }
    vector<int> s(n + 1), df(n + 1);
    for (int i = 1; i <= n; i++)
    {
        for (int j = i + 1; j <= n; j++)
        {
            df[i] += a[i][j], df[i] -= a[j][i];
            df[j] += a[j][i], df[j] -= a[i][j];
            if (a[i][j] > a[j][i]) s[i] += 3;
            else if (a[i][j] == a[j][i])
            {
                s[i]++;
                s[j]++;
            }
            else s[j] += 3;
        }
    }
    int mxs = -1e9, mxdf = -1e9, mxi = 0;
    for (int i = 1; i <= n; i++)
    {
        if (s[i] > mxs)
        {
            mxs = s[i];
            mxdf = df[i];
            mxi = i;
        }
        else if (s[i] == mxs && df[i] > mxdf)
        {
            mxdf = df[i];
            mxi = i;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (i != mxi && s[i] == mxs && df[i] == mxdf)
        {
            cout << "play-offs\n";
            return;
        }
    }
    cout << mxi << '\n';
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}