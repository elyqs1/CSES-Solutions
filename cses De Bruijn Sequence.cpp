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

template<class X, class Y> bool maximize(X &a, const Y &b) { return (a < b ? a = b, 1 : 0); }
template<class X, class Y> bool minimize(X &a, const Y &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 1e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n; 
vector<int> adj[1 << 16];

void solve() {
	cin >> n;
    if (n == 1) return void(cout << "01");
	for (int i=0; i<(1 << (n-1)); i++) {
        int v = (i << 1) % (1 << (n - 1));
        adj[i].pb(v);
        adj[i].pb(v|1);
    }
    stack<int> q;
    q.push(0);
    vector<bool> path;

    while (q.size()) {
        int u = q.top(); 
        if (adj[u].empty()) {
            path.pb(u & 1);
            q.pop();
        } else {
            q.push(adj[u].back());
            adj[u].pop_back();
        }
    }
    for (int i=0; i<n-2; i++) path.pb(0);
    for (int x : path) cout << x;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}