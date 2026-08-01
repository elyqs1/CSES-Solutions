#include             <bits/stdc++.h>
    
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
using namespace std;  

template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int an[maxn + 2][18], h[maxn], lg2[maxn + 2], n, k, m, par[maxn], sz[maxn], q, dis[maxn][18]; 
vector<pii> adj[maxn + 2];
bool vst[maxn];

struct node
{
    int u,v,w;
};
vector<node> edge;

struct DSU
{
    int find(int v) {
        if (v == par[v]) return v; 
        return par[v] = find(par[v]); 
    }

    void build(int maxlen) {
        for (int i=1; i<=maxlen; i++) par[i] = i, sz[i] = 1;  
    }

    bool joined(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b); 
            par[b] = a;
            sz[a] += sz[b]; 
            return 0;
        } 
        return 1; 
    }
} dsu;

int cnt = 0, cc[maxn];
void dfs(int u)
{
    cc[u] = cnt;
    for (auto x :  adj[u]) 
    {
        int v = x.fi, w = x.se;
        if (an[u][0] == v) continue;
        h[v] = h[u] + 1;

        an[v][0] = u;
        dis[v][0] = w;

        for (int x=1; x<=lg2[n]; x++) {
            dis[v][x] = max(dis[v][x-1], dis[an[v][x-1]][x-1]);
            an[v][x] = an[an[v][x-1]][x-1];
        }

        dfs(v);
    }
}

int lca(int u, int v)
{
    if (h[u] < h[v]) swap(u, v);
    int diff = h[u] - h[v];
    int res = 0;

    for (int i=0; i<=lg2[diff]; i++) {
        if (bit(diff, i)) maximize(res, dis[u][i]), u = an[u][i];
    }

    if (u == v) return res;
    for (int i=lg2[h[u]]; i>=0; i--) {
        if (an[u][i] != an[v][i])  {
            maximize(res, dis[v][i]);
            maximize(res, dis[u][i]);

            v = an[v][i];
            u = an[u][i];
        }
    }

    return max({res, dis[u][0], dis[v][0]});
}

void solve() {
    cin >> n >> m >> q;
    for (int i=1; i<=m; i++) {
        int x,y; cin >> x >> y;
        edge.pb({x, y, i});
    }
    sort(all(edge), [&](node a, node b) {
        return a.w < b.w;
    });

    dsu.build(n);
    for (auto x : edge) {
        if (!dsu.joined(x.u, x.v)) {
            adj[x.u].pb({x.v, x.w});
            adj[x.v].pb({x.u, x.w});
        }
    }
    lg2[1] = 0;
    for (int i=2; i<=n; i++) lg2[i] = lg2[i/2] + 1;
    for (int i=1; i<=n; i++) {
        if (!cc[i]) ++cnt, dfs(i);
    }
    while (q--) {
        int x,y; cin >> x >> y;
        if (cc[x] != cc[y]) 
            cout << -1 << el;
        else
            cout << lca(x, y) << el;
    }

}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}