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
const int  maxn  = 3e3 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m, dis[maxn], dis2[maxn], par[maxn], res = Inf;
vector<int> adj[maxn];

void calc(int root) {
    queue<int> q;
    for (int i=1; i<=n; i++) dis[i] = Inf, par[i] = 0;
    q.push(root);   
    dis[root] = 0;
    while (q.size()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dis[v] == Inf) {
                dis[v] = dis[u] + 1;
                par[v] = u;
                q.push(v);
            } else
            if (v != par[u]) {
                minimize(res, dis[v] + dis[u] + 1);
            }
        }
    }    
}

void solve() {
    cin >> n >> m;
    for (int i=1; i<=m; i++) {
        int x,y; cin >> x >> y;
        adj[x].pb(y);
        adj[y].pb(x);
    }

    for (int root=1; root<=n; root++) {
        calc(root);
    }
    if (res == Inf)  cout << -1; else cout << res;

}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}