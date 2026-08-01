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
const int  maxn  = 1e4 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m, a[maxn], b[maxn], dp[maxn][maxn];

void solve() {
	cin >> n >> m;
	for (int i=1; i<=n; i++) cin >> a[i];
	for (int i=1; i<=m; i++) cin >> b[i];

	for (int i=1; i<=n; i++) {
		for (int j=1; j<=m; j++) {
			if (a[i] == b[j]) {
				dp[i][j] = dp[i-1][j-1] + 1;
			} else
				dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
		}
	}
	vector<int> ans;
	while (n > 0 && m > 0) {
		if (a[n] == b[m]) {
			ans.pb(a[n]);
			n--; m--;
		}
		else
		if (dp[n-1][m] == dp[n][m]) {
			n--;
		} else
			m--;
	}
	cout << ans.size() << el;
	reverse(all(ans)); for (int x : ans) cout << x << ' ';
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}