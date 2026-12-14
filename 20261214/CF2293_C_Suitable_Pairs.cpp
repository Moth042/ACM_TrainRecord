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
// struct fenwick
// {
//     vector<ll> t;
//     int n;
//     void init(int len)
//     {
//         n = len;
//         t.assign(n + 1, 0);
//     }
//     int lowbit(int x)
//     {
//         return x & (-x);
//     }
//     void add(int x, ll k)
//     {
//         for (int i = x; i <= n; i += lowbit(i)) t[i] += k;
//     }
//     ll query(int x)
//     {
//         ll res = 0;
//         for (int i = x; i >= 1; i -= lowbit(i)) res += t[i];
//         return res;
//     }
//     ll query(int l, int r)
//     {
//         return query(r) - query(l - 1);
//     }
// };
void moth()
{
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    // fenwick f;
    // f.init(n);

    // map<int, int> lst;
    // for (int i = 1; i <= n; i++)
    // {
    //     if (!lst.count(a[i])) f.add(i, 1);
    //     else
    //     {
    //         f.add(i, 1);
    //         f.add(lst[a[i]], -1);
    //     }
    //     lst[a[i]] = i;
    // }
    // cout << f.query(1, 5) << '\n';
    map<ll, ll> mp;
    map<ll, vector<int>> id;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        id[a[i]].push_back(i);
    }
    vector<int> vis(n + 1);
    // for (auto i : id[268]) cout << i << " ";
    //  cout << '\n';
    ll ans = 0;
    int j = 1;
    int cnt = 0;
    vector<pair<int, int>> v;
    for (int i = 1; i <= n;)
    {
        // int j = i;
        while (j <= n && !mp.count(a[j]))
        {
            mp[a[j]] = j;
            j++;
            // cnt++;
            // cout << i << ' ' << j << '\n';
            // if (cnt >= 10) break;
        }
        // if (j == 5)
        // {
        //     cout << i << '\n';
        //     return;
        // }
        // cout << mp[a[j]] << '\n';
        // return;

        if (j > n) break;
        vis[mp[a[j]]] = vis[j] = 1;
        // ans++;
        int t = lower_bound(id[a[j]].begin(), id[a[j]].end(), j) - id[a[j]].begin();
        // if (t >= 2 && vis[id[a[j]][t - 2]])
        // {
        //     ans++;
        //     cout << t << ' ' << i << ' ' << j << ' ' << a[j] << '\n';
        // }
        // cout << mp[a[j]] << ' ' << j << '\n';
        v.push_back({mp[a[j]], j});
        while (i <= mp[a[j]])
        {
            mp.erase(a[i]);
            i++;
        }
        mp[a[j]] = j;
        // cout << i << ' ' << j << ' ' << mp[a[i]] << '\n';
        j++;
        // return;
        // if (++cnt > 2) break;
    }
    // if (n >= 3)
    // {
    //     for (int i = 1; i <= n - 2; i++)
    //     {
    //         if (a[i] == a[i + 1] && a[i + 1] == a[i + 2]) ans++;
    //     }
    // }
    vector<pair<int, int>> vv;
    for (auto [l, r] : v)
    {
        ans++;
        // cout << l << ' ' << r << '\n';
        int t = lower_bound(id[a[r]].begin(), id[a[r]].end(), r) - id[a[r]].begin();
        if (t >= 2 && vis[id[a[r]][t - 2]]) vv.push_back({id[a[r]][t - 2], r});
    }
    sort(v.begin(), v.end());
    // for (auto [l, r] : vv)
    // {
    //     cout << l << ' ' << r << '\n';
    // }
    for (auto i : vv)
    {
        auto it = upper_bound(v.begin(), v.end(), i);
        if (it == v.end())
        {
            ans++;
            continue;
        }
        if (it->second < i.second) continue;
        ans++;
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