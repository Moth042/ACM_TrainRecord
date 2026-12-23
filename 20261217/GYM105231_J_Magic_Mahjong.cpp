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
    string s;
    cin >> s;
    vector<string> a(15);
    string cur;
    for (int i = 0; i < 28; i++)
    {
        if (i % 2 == 0)
        {
            a[i / 2] = cur;
            cur.clear();
        }
        cur += s[i];
    }
    a[14] = cur;
    vector<string> h = {"", "1s", "9s", "1p", "9p", "1m", "9m", "1z", "2z", "3z", "4z", "5z", "6z", "7z"};
    vector<int> cnt(14);
    map<string, int> mp;
    for (int i = 1; i <= 14; i++)
    {
        mp[a[i]]++;
        for (int j = 1; j <= 13; j++)
        {
            if (a[i] == h[j])
            {
                cnt[j]++;
                break;
            }
        }
    }
    bool ok1 = 1;
    for (int i = 1; i <= 13; i++)
    {
        if (cnt[i] < 1 || cnt[i] > 2)
        {
            ok1 = 0;
            break;
        }
    }
    int ct2 = 0;
    for (int i = 1; i <= 13; i++)
    {
        if (cnt[i] == 2) ct2++;
    }
    if (ct2 != 1) ok1 = 0;
    if (ok1)
    {
        cout << "Thirteen Orphans\n";
        return;
    }
    if (mp.size() == 7)
    {
        bool ok2 = 1;
        for (auto [k, v] : mp)
        {
            if (v != 2)
            {
                ok2 = 0;
                break;
            }
        }
        if (ok2)
        {
            cout << "7 Pairs\n";
            return;
        }
    }
    cout << "Otherwise\n";
    return;
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}