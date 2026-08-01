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
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m, deg[maxn], neg[maxn];
bool vstRoad[maxn];
vector<pii> adj[maxn];
vector<int> path;

void bfs(int u) {
	stack<int> q;
	q.push(1);
	while (q.size()) {
		int u = q.top(); 
		if (adj[u].empty()) {
			path.pb(u);
			q.pop();
			continue;
		}
		if (!vstRoad[adj[u].back().se]) {
			q.push(adj[u].back().fi);
		}
		adj[u].pop_back();
	}
}
void solve() {
	cin >> n >> m;
	for (int i=1; i<=m; i++) {
		int x,y; cin >> x >> y;
		adj[x].pb({y, i});
		deg[x]++; neg[y]++;
	}

	int DeN = 0;
	for (int i=1; i<=n; i++) {
		if (deg[i] == neg[i]) {
			DeN++;
		} 
	}

	if (!(deg[1]-1 == neg[1] && deg[n] == neg[n]-1 && DeN == n-2)) return void(cout << "IMPOSSIBLE");

	bfs(1);
	reverse(all(path));
	if (path.back() != n || (int)path.size() != m + 1) return void(cout << "IMPOSSIBLE");

	for (int x : path) cout << x << ' ';
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}