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
int n, numCycle, numType[maxn], nearCycle[maxn], typeCycle[maxn], par[maxn], dis[maxn], pos[maxn];
queue<int> q;
int vst[maxn];
bool realCycle[maxn];
vector<int> adj[maxn], B[maxn];

void dfs(int u) {
	vst[u] = 1;
	for (int v : adj[u]) {
		if (vst[v] == 2) continue;
		if (vst[v] == 1) {
			int s = u;
			++numCycle;
			int cnt = 0;

			while (1) {
				cnt++;
				typeCycle[s] = numCycle;
				realCycle[s] = 1;
				if (s == v) break;
				s = par[s];
			}

			numType[numCycle] = cnt;
			nearCycle[numCycle] = numCycle;
		} else
		if (!vst[v]) {
			par[v] = u;
			dfs(v);
		}
	}
	vst[u] = 2;
}

void bfs() {
	while (q.size()) {
		int u = q.front(); q.pop();
		for (int v : B[u]) {
			if (dis[v] != Inf) continue;
			nearCycle[v] = nearCycle[u];
			dis[v] = dis[u] + 1;
			q.push(v);
		}
	}
}

void solve() {
	cin >> n;	
	for (int i=1; i<=n; i++) {
		int x; cin >> x;
		adj[i].pb(x);
	}

	for (int i=1; i<=n; i++) {
		if (!vst[i]) dfs(i);
	}

	for (int i=1; i<=numCycle; i++) {
		q.push(i);
	}

	for (int i=1; i<=n; i++) {
		if (!typeCycle[i]) {
			typeCycle[i] = ++numCycle;
			pos[i] = numCycle;
			dis[numCycle] = Inf;
		}
	}

	for (int u=1; u<=n; u++) {
		for (int v : adj[u]) {
			if (typeCycle[u] != typeCycle[v]) {
				B[typeCycle[v]].pb(typeCycle[u]);
			}
		}
	}

	
	bfs();


	for (int i=1; i<=n; i++) {
		if (typeCycle[i] && realCycle[i]) 
			cout << numType[typeCycle[i]] << ' ';
		else
			cout << dis[pos[i]] + numType[nearCycle[pos[i]]] << ' ';
	}

}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}