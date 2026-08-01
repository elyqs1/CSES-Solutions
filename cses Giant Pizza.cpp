#include             <bits/stdc++.h>
    
#define             ll   long long
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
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
int n, m, low[maxn], num[maxn], id[maxn], cnt, cc;
stack<int> st;
vector<int> adj[maxn];

int NOT(int u) {
	return (u > m ? u - m : u + m);
}
void tarjan(int u) {
	num[u] = low[u] = ++cnt;
	st.push(u);
	for (int v : adj[u]) {
		if (id[v]) continue;
		if (!num[v]) {
			tarjan(v);
			minimize(low[u], low[v]);
		} else
			minimize(low[u], num[v]);
	}
	if (num[u] == low[u]) {
		++cc;
		while (true) {
			int v = st.top(); st.pop();
			id[v] = cc; 
			if (v == u) break;
		}
	}
}
void solve() {
	cin >> n >> m;
	for (int i=1; i<=n; i++) {
		char c1, c2;
		int x1, x2;
		cin >> c1 >> x1 >> c2 >> x2;
		int u = (c1 == '+' ? x1 : NOT(x1));
		int v = (c2 == '+' ? x2 : NOT(x2));
		adj[NOT(u)].push_back(v);
		adj[NOT(v)].push_back(u);
	}

	for (int i=1; i<=2*m; i++) {
		if (!num[i]) tarjan(i);
	}
	for (int i=1; i<=m; i++) {
		if (id[i] == id[NOT(i)]) return void(cout << "IMPOSSIBLE");
	}
	for (int i=1; i<=m; i++)
		cout << (id[i] < id[NOT(i)] ? '+' : '-') << ' ';
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}