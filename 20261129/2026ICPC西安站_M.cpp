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
    vector<string> s(5);
    vector<int> die(5), cb(5);
    cin >> n;
    for (int i = 1; i <= 4; i++) cin >> s[i], s[i] = " " + s[i];
    vector<int> sum(5, 2000);
    for (int i = 1; i <= n; i++)
    {
        vector<int> add(5);
        for (int j = 1; j <= 4; j++)
        {
            if (s[j][i] == 'H')
            {
                cb[j]++;
                if (cb[j] == 100)
                {
                    cb[j] = 0;
                    for (int k = 1; k <= 4; k++)
                    {
                        if (k != j) add[k] += 30;
                    }
                }
            }
            else if (s[j][i] == 'C') cb[j] = 0;
            else if (s[j][i] == 'J')
            {
                cb[j] = 0;
                add[j] -= 50;
                // if (sum[j] <= 0) die[j] = 1;
            }
            else if (s[j][i] == 'A')
            {
                cb[j] = 0;
                add[j] -= 100;
                // if (sum[j] <= 0) die[j] = 1;
            }
            else if (s[j][i] == 'M')
            {
                cb[j] = 0;
                add[j] -= 200;
                // if (sum[j] <= 0) die[j] = 1;
            }
        }
        for (int j = 1; j <= 4; j++)
        {
            sum[j] += add[j];
            sum[j] = min(sum[j], 2000);
            if (sum[j] <= 0) die[j] = 1;
        }
    }
    for (int i = 1; i <= 4; i++)
    {
        if (die[i]) cout << 0 << ' ';
        else cout << sum[i] << " ";
    }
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