#include <bits/stdc++.h>
using namespace std;
#define int long long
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
inline int read()
{
    char c = getchar();
    int x = 0, s = 1;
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
void write(int x)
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
    n = read();
    vector<int> L(4);
    for (int i = 1; i <= 3; i++) L[i] = read();

    vector<vector<int>> pq(4);

    vector<int> sum(4);
    for (int i = 1; i <= n; i++)
    {
        int p, val;
        // cin>>p>>val;
        p = read();
        val = read();
        pq[p].push_back(val);
        sum[p] += val;
    }
    for (int i = 1; i <= 3; i++) sort(pq[i].begin(), pq[i].end(), greater());
    int t;
    // cin>>t;
    t = read();
    vector<int> id(4);
    int cur = 0;
    iota(id.begin(), id.end(), 0);
    sort(id.begin() + 1, id.end(), [&](int x, int y) { return L[x] < L[y]; });

    // id[1]
    if (cur + sum[id[1]] > L[id[1]])
    {
        // cout<<"NO";
        puts("NO");
        return;
    }

    while (pq[id[2]].size() && pq[id[3]].size())
    {
        int mn2 = pq[id[2]].back(), mn3 = pq[id[3]].back();
        if (cur + sum[id[1]] + min(mn2, mn3) > L[id[1]]) break;
        if (mn2 <= mn3)
        {
            if (cur + sum[id[1]] + mn2 <= L[id[1]])
            {
                sum[id[1]] += mn2;
                sum[id[2]] -= mn2;
                pq[id[1]].push_back(mn2);
                pq[id[2]].pop_back();
            }
            else break;
        }
        else
        {
            if (cur + sum[id[1]] + mn3 <= L[id[1]] && cur + sum[id[1]] + mn3 + sum[id[2]] <= L[id[2]])
            {
                sum[id[1]] += mn3;
                sum[id[3]] -= mn3;
                pq[id[1]].push_back(mn3);
                pq[id[3]].pop_back();
            }
            else break;
        }
    }

    while (pq[id[2]].size())
    {
        int mn2 = pq[id[2]].back();
        if (cur + sum[id[1]] + mn2 > L[id[1]]) break;

        if (cur + sum[id[1]] + mn2 <= L[id[1]])
        {
            sum[id[1]] += mn2;
            sum[id[2]] -= mn2;
            pq[id[1]].push_back(mn2);
            pq[id[2]].pop_back();
        }
        else break;
    }
    while (pq[id[3]].size())
    {
        int mn3 = pq[id[3]].back();
        if (cur + sum[id[1]] + mn3 > L[id[1]]) break;

        if (cur + sum[id[1]] + mn3 <= L[id[1]] && cur + sum[id[1]] + mn3 + sum[id[2]] <= L[id[2]])
        {
            sum[id[1]] += mn3;
            sum[id[3]] -= mn3;
            pq[id[1]].push_back(mn3);
            pq[id[3]].pop_back();
        }
        else break;
    }
    cur += sum[id[1]];
    int ans = 0;
    int ss = 0;
    sort(pq[id[1]].begin(), pq[id[1]].end(), greater());
    while (pq[id[1]].size())
    {
        ss += pq[id[1]].back();
        pq[id[1]].pop_back();
        ans += ss;
    }

    if (cur + sum[id[2]] > L[id[2]])
    {
        puts("NO");
        return;
    }
    while (pq[id[3]].size())
    {
        int mn3 = pq[id[3]].back();
        if (cur + sum[id[2]] + mn3 > L[id[2]]) break;

        if (cur + mn3 + sum[id[2]] <= L[id[2]])
        {
            sum[id[2]] += mn3;
            sum[id[3]] -= mn3;
            pq[id[2]].push_back(mn3);
            pq[id[3]].pop_back();
        }
        else break;
    }
    cur += sum[id[2]];
    sort(pq[id[2]].begin(), pq[id[2]].end(), greater());
    while (pq[id[2]].size())
    {
        ss += pq[id[2]].back();
        pq[id[2]].pop_back();
        ans += ss;
    }

    if (cur + sum[id[3]] > L[id[3]])
    {
        puts("NO");
        return;
    }
    sort(pq[id[3]].begin(), pq[id[3]].end(), greater());
    while (pq[id[3]].size())
    {
        ss += pq[id[3]].back();
        pq[id[3]].pop_back();
        ans += ss;
    }
    if (ans < t) puts("YES");
    else puts("NO");
    return;
}
signed main()
{
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) moth();
    return 0;
}