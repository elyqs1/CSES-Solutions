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
const int  maxn  = 1e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int cnt, low[maxn], num[maxn], n, m;
vector<int> adj[maxn];
bool joint[maxn];   

void dfs(int u, int par) {
    low[u] = num[u] = ++cnt;
    int numChild = 0;
    for (int v : adj[u]) {
        if (v == par) continue;
        if (!num[v]) {
            dfs(v, u);
            minimize(low[u], low[v]);
            numChild++;
            if (u == par) {
                if (numChild > 1)
                    joint[u] = 1;
            } else 
            if (num[u] <= low[v])
                joint[u] = 1;
        } else {
            minimize(low[u], num[v]);        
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
    for (int i=1; i<=n; i++) {
        if (!num[i]) dfs(i, i);
    }
    vector<int> ans;
    for (int i=1; i<=n; i++) {
        if (joint[i]) ans.pb(i);
    }
    cout << ans.size() << el;
    for (int x : ans) cout << x << ' ';
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}
