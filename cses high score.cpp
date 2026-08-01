#include     <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
using namespace std;  
// using namespace __gnu_pbds;
// typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;   
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 3e3 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
struct node
{
	int u, v, w;
};

ll dis[maxn];
int n, m;
vector<node> edge;

void solve()
{
	cin >> n >> m;
	for (int i=1; i<=m; i++) {
		int u, v, w; cin >> u >> v >> w;
		edge.pb({u, v, w});
	}

	dis[1] = 0;
	for (int i=2; i<=n; i++) {
		dis[i] = -Infll;
	}

	for (int i=1; i<n; i++) {
		for (auto x : edge) {
			int u = x.u, v = x.v, w = x.w; 
			if (dis[u] != -Infll) maximize(dis[v], dis[u] + w);
		}
	}

	for (int i=1; i<=n; i++) {
		for (auto x : edge) {
			int u = x.u, v = x.v, w = x.w; 
			if (dis[u] != -Infll) 
				if (maximize(dis[v], dis[u] + w)) dis[v] = Infll;
		}
	}

	if (dis[n] == Infll) cout << -1; else cout << dis[n];

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}