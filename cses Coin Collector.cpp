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
const int  maxn  = 1e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int num[maxn], low[maxn], cnt, c[maxn], n, m, scc[maxn], numScc;
bool vst[maxn];
stack<int> st;
ll coin[maxn], res, dp[maxn];
vector<int> adj[maxn], Tadj[maxn], topo;

void dfs(int u) {
	num[u] = low[u] = ++cnt;
	st.push(u);
	for (int v : adj[u]) {
		if (scc[v]) continue;
		if (!num[v]) {
			dfs(v);
			minimize(low[u], low[v]);
		} else
			minimize(low[u], num[v]);
	}
	if (num[u] == low[u]) {
		numScc++;
		while (1) {
			int v = st.top(); st.pop();
			scc[v] = numScc;
			coin[numScc] += c[v];
			if (v == u) break;
		}
	}
}

void Topo(int u) {
	vst[u] = 1;
	for (int v : Tadj[u]) {
		if (!vst[v]) Topo(v);
	}
	topo.pb(u);
}

void solve() {
	cin >> n >> m;
	for (int i=1; i<=n; i++) cin >> c[i];
	for (int i=1; i<=m; i++) {
		int x,y; cin >> x >> y;
		adj[x].pb(y);
	}

	for (int i=1; i<=n; i++) {
		if (!num[i]) dfs(i);
	}

	for (int i=1; i<=n; i++) {
		for (int v : adj[i]) {
			if (scc[v] != scc[i]) Tadj[scc[i]].pb(scc[v]);
		}
	}

	for (int i=1; i<=numScc; i++) {
		if (!vst[i]) Topo(i);
	}

	reverse(all(topo));
	for (int u : topo) {
		maximize(dp[u], coin[u]);
		for (int v : Tadj[u]) {
			maximize(dp[v], dp[u] + coin[v]);
		}
	}
	for (int i=1; i<=numScc; i++) maximize(res, dp[i]);
	cout << res;

}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}