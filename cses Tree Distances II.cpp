#include     		<bits/stdc++.h>
	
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
ll sumChild[maxn];
int sz[maxn], n;
ll res[maxn];
vector<int> adj[maxn];

void dfs(int u, int par) {
	sz[u] = 1;
	for (int v : adj[u]) {
		if (v == par) continue;
		dfs(v, u);
		sz[u] += sz[v];
		sumChild[u] += sumChild[v] + sz[v];
	}
}

void reroot(int u, int par, ll sum) {
	res[u] = sum;
	for (int v : adj[u]) {
		if (v == par) continue;
		reroot(v, u, sum - sz[v] + (n - sz[v]));
	}
}

void solve()
{
	cin >> n;
	for (int i=1; i<n; i++) {
		int x,y; cin >> x >> y;
		adj[x].pb(y);
		adj[y].pb(x);
	}

	dfs(1, 1);
	reroot(1, 1, sumChild[1]);
	for (int i=1; i<=n; i++) cout << res[i] << ' ';

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}