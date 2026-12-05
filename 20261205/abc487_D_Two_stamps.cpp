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
    vector<pair<int, int>> s(n + 1), t(m + 1);
    for (int i = 1; i <= n; i++) cin >> s[i].first >> s[i].second;
    for (int i = 1; i <= m; i++) cin >> t[i].first >> t[i].second;
    if (n > m) cout << -1 << '\n';
    else if (n == m)
    {
        sort(s.begin() + 1, s.end());
        sort(t.begin() + 1, t.end());
        int tx = t[1].first - s[1].first;
        int ty = t[1].second - s[1].second;
        for (int i = 2; i <= n; i++)
        {
            if (t[i].first - s[i].first != tx || t[i].second - s[i].second != ty)
            {
                cout << -1 << '\n';
                return;
            }
        }
        cout << 1 << '\n' << tx << ' ' << ty << '\n';
    }
    else
    {
        sort(s.begin() + 1, s.end());
        sort(t.begin() + 1, t.end());
        // for (int i = 1; i <= m; i++) cout << t[i].first << ' ' << t[i].second << '\n';
        int tx1 = t[1].first - s[1].first, ty1 = t[1].second - s[1].second;
        int tx2 = t[m].first - s[n].first, ty2 = t[m].second - s[n].second;
        // cout << tx1 << ' ' << ty1 << ' ' << tx2 << ' ' << ty2 << '\n';
        map<pair<int, int>, int> pos;
        for (int i = 1; i <= m; i++) pos[t[i]] = i;
        // cout << pos[{3, 1}];
        vector<int> vis(m + 1);
        set<pair<int, int>> st;
        for (int i = 1; i <= n; i++)
        {
            int nx1 = s[i].first + tx1, ny1 = s[i].second + ty1;
            int nx2 = s[i].first + tx2, ny2 = s[i].second + ty2;
            st.insert({nx1, ny1});
            st.insert({nx2, ny2});
            // cout << nx1 << ' ' << ny1 << ' ' << nx2 << ' ' << ny2 << '\n';
            if (pos.count({nx1, ny1})) vis[pos[{nx1, ny1}]] = 1;
            if (pos.count({nx2, ny2})) vis[pos[{nx2, ny2}]] = 1;
        }
        for (int i = 1; i <= m; i++)
        {
            if (!vis[i])
            {
                cout << -1 << '\n';
                return;
            }
        }
        if (st.size() != m)
        {
            cout << -1 << '\n';
            return;
        }
        cout << 2 << '\n' << tx1 << ' ' << ty1 << '\n' << tx2 << ' ' << ty2 << '\n';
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