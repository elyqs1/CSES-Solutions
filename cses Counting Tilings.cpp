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
int n, m;
int dp[1002][1 << 11];

void add(int &x, int y) {
    x += y;
    if (x >= Mod) x -= Mod;
}

void fillDP(int col, int mask, int id, int nextMask) {
	if (id == n) {
		add(dp[col+1][nextMask], dp[col][mask]);
		return;
	}
	if (bit(mask, id)) {
		fillDP(col, mask, id+1, nextMask);
	} else {
		fillDP(col, mask, id+1, nextMask | (1 << id));
		if (id + 1 < n && !bit(mask, id+1)) {
			fillDP(col, mask, id+2, nextMask);
		}
	}
}

void solve() {
	cin >> n >> m;
	dp[0][0] = 1;
	for (int i=0; i<m; i++) {
		for (int mask=0; mask<(1 << n); mask++) {
			fillDP(i, mask, 0, 0);
		}
	}
	cout << dp[m][0];
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}