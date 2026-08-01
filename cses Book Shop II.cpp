#include             <bits/stdc++.h>
    
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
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
int cost[maxn], val[maxn], num[maxn], n, maxPrice, dp[maxn];

void solve() {
	cin >> n >> maxPrice;
	for (int i=1; i<=n; i++) cin >> cost[i];
	for (int i=1; i<=n; i++) cin >> val[i];
	for (int i=1; i<=n; i++) cin >> num[i];

	for (int i=1; i<=n; i++) {
		int bit = 0, cur = 0;
		while (cur + (1 << bit) <= num[i]) {
			cur += (1 << bit);
			for (int j=maxPrice; j>=(1 << bit)*cost[i]; j--) {
				maximize(dp[j], dp[j-(1 << bit)*cost[i]] + (1 << bit) * val[i]);
			}
			bit++;
		}
		if (cur < num[i]) {
			int rem = num[i] - cur;
			for (int j=maxPrice; j>=rem*cost[i]; j--) {
				maximize(dp[j], dp[j-rem*cost[i]] + rem * val[i]);
			}
		}
	}
	cout << dp[maxPrice];
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}