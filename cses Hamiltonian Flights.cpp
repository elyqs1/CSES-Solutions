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
int n, m, dp[2000001][21];
int cnt[30][30];
void add(int &x, int y) {
    x += y;
    if (x >= Mod) x -= Mod;
}

void solve() {
	cin >> n >> m;
	for (int i=1; i<=m; i++) {
		int x,y; cin >> x >> y;
		cnt[x-1][y-1]++;
	}

	dp[1][0] = 1;
	for (int mask=1; mask<(1 << n); mask++) {
		for (int i=0; i<n; i++) {
			if (bit(mask, i)) {
				for (int j=0; j<n; j++) {
					if (!bit(mask, j)) {
						add(dp[mask | (1<<j)][j], 1ll * dp[mask][i] * cnt[i][j] % Mod);
					}
				}
			}
		}
	}


	cout << dp[(1 << n) - 1][n-1];
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}