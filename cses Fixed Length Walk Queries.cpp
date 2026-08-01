#include             <bits/stdc++.h>
    
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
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
const int  maxn  = 3e3 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m, q;
vector<int> adj[maxn];
vector<vector<vector<int>>> dis;

void bfs(int root, vector<vector<int>> &dis) {
	dis.resize(n + 1);
	for (int i=1; i<=n; i++) dis[i].resize(2), fill(all(dis[i]), Inf);

	dis[root][0] = 0;
	queue<pair<int, bool>> q;
	q.push({root, 0});
	while (q.size()) {
		int u = q.front().fi;
		bool parity = q.front().se;
		q.pop();
		for (int v : adj[u]) {
			if (dis[v][parity^1] == Inf) {
				q.push({v, parity^1});
				dis[v][parity^1] = dis[u][parity] + 1;
			}
		}
	}
}
void solve() {
	cin >> n >> m >> q;
	for (int i=1; i<=m; i++) {
		int x,y; cin >> x >> y;
		adj[x].pb(y);
		adj[y].pb(x);
	}
	dis.resize(n + 1);
	for (int i=1; i<=n; i++) bfs(i, dis[i]);
	while (q--) {
		int a, b, x; cin >> a >> b >> x;
		if (dis[a][b][x&1] <= x) {
			cout << "YES" << el;
		} else
			cout << "NO" << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}