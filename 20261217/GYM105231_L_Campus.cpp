#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int long long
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
    int x;
    ll w;
    bool operator<(const Node &v) const
    {
        return w > v.w;
    }
};
void moth()
{
    int n, m, k, t;
    cin >> n >> m >> k >> t;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<vector<ll>> d(k + 1, vector<ll>(n + 1, 1e18));
    vector<vector<Node>> g(n + 1);
    vector<array<int, 3>> gate(k + 1);
    map<int, int> mid;
    for (int i = 1; i <= k; i++) cin >> gate[i][0] >> gate[i][1] >> gate[i][2], mid[gate[i][0]] = i;
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    // cout<<1;
    // return;
    auto dijkstra = [&](int st) -> void
    {
        vector<int> vis(n + 1);
        // int men=gate[st][0];
        priority_queue<Node> pq;
        d[mid[st]][st] = 0;
        pq.push({st, 0});
        while (pq.size())
        {
            auto [x, w] = pq.top();
            // cout<<x<<' '<<w<<'\n';
            // return;
            pq.pop();
            if (vis[x]) continue;
            vis[x] = 1;
            for (auto [y, w2] : g[x])
            {
                if (!vis[y] && d[mid[st]][y] > d[mid[st]][x] + w2)
                {
                    d[mid[st]][y] = d[mid[st]][x] + w2;
                    pq.push({y, d[mid[st]][y]});
                }
            }
        }
    };
    // cout<<mid[4]<<' '<<mid[5]<<" "<<mid[6];
    // return;
    // dijkstra(4);
    // return;
    for (int i = 1; i <= k; i++) dijkstra(gate[i][0]);
    // for(int i=1;i<=k;i++)
    // {
    //     for(int j=1;j<=n;j++)cout<<d[i][j]<<" ";
    //     cout<<'\n';
    // }
    // dijkstra(gate[1][0]);
    // cout<<1;
    // return;
    // vector<array<int,3>>tt; // time id,1/-1
    // for(int i=1;i<=k;i++)
    // {
    //     tt.push_back({gate[i][1],gate[i][0],1});
    //     tt.push_back({gate[i][2]+1,gate[i][0],-1});
    // }
    map<int, vector<array<int, 2>>> tt;
    // sort(tt.begin(),tt.end());
    // int sz=tt.size();
    // set<int>st;
    // vector<set<int>>jihe(sz);
    // for(int i=0;i<sz;i++)
    // {
    //     auto [tm,id,op]=tt[i];
    //     if(op==1)st.insert(id);
    //     else st.erase(id);
    //     jihe[i]=st;
    // }
    // vector<int>ans(sz);
    // for(int i=0;i<sz;i++)
    // {

    // }
    for (int i = 1; i <= k; i++)
    {
        auto [id, l, r] = gate[i];
        tt[l].push_back({mid[id], 1});
        tt[r + 1].push_back({mid[id], -1});
    }
    // cout<<1;
    // return;
    int sz = tt.size();
    set<int> st;
    vector<set<int>> jihe(sz);
    int idx = 0;
    vector<int> T;
    for (auto [k, v] : tt)
    {
        T.push_back(k);
        for (auto [id, op] : v)
        {
            if (op == 1) st.insert(id);
            else st.erase(id);
        }
        jihe[idx] = st;
        idx++;
    }
    // for(int i=0;i<sz;i++)
    // {
    //     cout<<T[i]<<":\n";
    //     for(auto j:jihe[i])cout<<j<<' ';
    //     cout<<'\n';
    // }
    vector<int> ans(sz, 0);
    for (int i = 0; i < sz; i++)
    {
        bool ok = 1;
        for (int j = 1; j <= n; j++)
        {
            ll dis = 1e18;
            for (auto men : jihe[i]) dis = min(dis, d[men][j]);
            // cout<<dis<<'\n';
            // ans[i]=dis;
            // if(ans[i]==1e18)ans[i]=-1;
            if (dis == 1e18)
            {
                ok = 0;
                break;
            }
            ans[i] += dis * a[j];
        }
        if (!ok) ans[i] = -1;
        // cout<<ans[i]<<'\n';
    }
    // for(int i=1;i<=n;i++)
    // {

    // }
    for (int i = 1; i <= t; i++)
    {
        auto it = upper_bound(T.begin(), T.end(), i);
        if (it == T.begin()) cout << -1 << '\n';
        else
        {
            it--;
            int idxx = it - T.begin();
            cout << ans[idxx] << '\n';
        }
    }
    return;
}
signed main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int _ = 1;
    // cin >> _;
    while (_--) moth();
    return 0;
}