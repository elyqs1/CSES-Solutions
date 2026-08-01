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
const int  maxn  = 5e2 + 1;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, k, dp[2][maxn * (maxn - 1) / 2];

void add(int &x, int y) {
    x += y;
    if (x >= Mod) x -= Mod;
}
void sub(int &x, int y) {
    x -= y;
    if (x < 0) x += Mod;
}

void solve() {
	cin >> n >> k;
	vector<int> dp(k + 1, 0);
	dp[0] = 1;

	for (int i=2; i<=n; i++) {
		vector<int> newDp(k + 1, 0);
		for (int j=0; j<=min(1ll*i*(i-1)/2, 1ll*k); j++) {
			newDp[j] = dp[j];
			if (j > 0) 
				add(newDp[j], newDp[j-1]);
			if (j >= i)
				sub(newDp[j], dp[j-i]);
		}
		dp = newDp;
	}
	cout << dp[k];
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}