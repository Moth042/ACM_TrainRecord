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
    vector<int> a(n * 2 + 1);
    vector<vector<int>> pos(n + 1);
    for (int i = 1; i <= n * 2; i++)
    {
        cin >> a[i];
        pos[a[i]].push_back(i);
    }
    vector<int> edge(n * 2 + 1);
    for (int i = 1; i <= n; i++)
    {
        edge[pos[i][0]] = pos[i][1];
        edge[pos[i][1]] = pos[i][0];
    }
    multiset<int> s;
    for (int i = 1; i <= n * 2; i++) s.insert(i);
    vector<int> ans(n * 2 + 1);
    int st = 1;
    for (int i = 1; i < n; i++)
    {
        int y = edge[st];
        s.erase(st);
        auto it = s.find(y);
        if (it != s.begin()) it--;
        else it++;
        if (*it > y) ans[*it] = 1;
        else ans[y] = 1;
        st = *it;
        s.erase(y);
    }
    ans[edge[st]] = 1;
    for (int i = 1; i <= n * 2; i++)
    {
        if (ans[i]) cout << ")";
        else cout << "(";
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