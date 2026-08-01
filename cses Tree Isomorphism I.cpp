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
vector<int> adj[2][maxn];
int idType, name[2][maxn], n;
map<vector<int>, int> mp;

void dfs(int type, int u, int par) {
	vector<int> nameChilds;
	for (int v : adj[type][u]) {
		if (v == par) continue;	
		dfs(type, v, u);
		nameChilds.pb(name[type][v]);
	}
	sort(all(nameChilds));
	if (!mp[nameChilds]) mp[nameChilds] = ++idType;
	name[type][u] = mp[nameChilds];
}
void solve() {
	cin >> n;
	for (int type=0; type<2; type++) {
		for (int i=1; i<=n; i++) adj[type][i].clear();

		for (int i=1; i<n; i++) {
			int x,y; cin >> x >> y;
			adj[type][x].pb(y);
			adj[type][y].pb(x);
		}
		dfs(type, 1, 1);
	}
	if (name[0][1] == name[1][1]) cout << "YES" << el; else cout << "NO" << el;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    int t; cin >> t;
    while (t--)
    solve();
    
    return (0 ^ 0);
}