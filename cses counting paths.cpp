#include     <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
using namespace std;  
// using namespace __gnu_pbds;
// typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;   
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int path[maxn], an[maxn][21], n, m, h[maxn];
vector<int> adj[maxn];

void dfs(int u, int par)
{
    for (int v : adj[u]) {
        if (v == par) continue;
        h[v] = h[u] + 1;
        an[v][0] = u;
        for (int i=1; (1 << i) <= n; i++) {
            an[v][i] = an[an[v][i-1]][i-1];
        }
        dfs(v, u);
    }
}

void dfs2(int u, int par)
{
    for (int v : adj[u]) {
        if (v == par) continue;
        dfs2(v, u);
        path[u] += path[v];
    }
}

int lca(int u, int v)
{
    if (h[u] < h[v]) swap(u, v);
    int diff = h[u] - h[v];
    for (int i=0; (1 << i) <= diff; i++) {
        if (bit(diff, i)) u = an[u][i];
    }
    if (u == v) return u;
    for (int i=__lg(n); i>=0; i--) {
        if (an[u][i] != an[v][i]) {
            u = an[u][i];
            v = an[v][i];
        }
    }
    return an[u][0];
}

void solve()
{
    cin >> n >> m;
    for (int i=1; i<n; i++) {
        int x,y; cin >> x >> y;
        adj[x].pb(y);
        adj[y].pb(x);
    }

    dfs(1, 1);

    for (int i=1; i<=m; i++) {
        int u,v; cin >> u >> v;
        int LCA = lca(u, v);
        path[LCA]--;
        path[u]++;
        path[v]++;
        if (LCA != 1) path[an[LCA][0]]--;
    }

    dfs2(1, 1);
    for (int i=1; i<=n; i++) cout << path[i] << ' ';

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}