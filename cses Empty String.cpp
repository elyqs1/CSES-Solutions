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
const int  maxn  = 5e2 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
string s; 
int n, c[maxn][maxn], dp[maxn][maxn];
#define dp(i, j) dp[i][j]

void add(int &x, int y) {
    x += y;
    if (x >= Mod) x -= Mod;
}

int C(int n, int k){
	return c[n][k];
}


void solve() {
	cin >> s; n = s.size(); s = ' ' + s;

	c[0][0] = 1;
	for (int i=1; i<=n; i++) {
		for (int j=0; j<=i; j++) {
			if (j) add(c[i][j], c[i-1][j-1]);
			add(c[i][j], c[i-1][j]);
		}
	}

	for (int i=1; i<n; i++) {
		dp(i, i+1) = (s[i] == s[i+1] ? 1 : 0);
	}
	for (int len=4; len<=n; len+=2) {
		for (int l=1; l<=n-len+1; l++) {
			int r = l + len - 1;
			for (int k=l+1; k<=r; k+=2) {
				if (s[l] == s[k]) {
					int ex = k+1 > r ? 1 : dp(k+1, r);
					add(dp(l, r), 1ll * (1ll * (l+1>k-1 ? 1 : dp(l+1, k-1)) * C((r-l+1)/2, (k-l+1)/2) % Mod) * ex % Mod);
				}
			} 	
		}
	}
	cout << dp(1, n);
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}