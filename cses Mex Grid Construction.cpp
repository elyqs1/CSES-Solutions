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
const int  maxn  = 1e2 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, res[maxn][maxn], col[maxn][maxn << 1], row[maxn][maxn << 1];

void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) res[1][i] = res[i][1] = i - 1, col[i][i-1] = row[i][i-1] = 1;

	for (int i=2; i<=n; i++) {
		for (int j=2; j<=n; j++) {
			for (int mex=0; mex<=i+j-1; mex++) {
				if (row[i][mex] + col[j][mex] == 0) {
					row[i][mex]++;
					col[j][mex]++;
					res[i][j] = mex;
					break;
				}
			}
		}
	}
	for (int i=1; i<=n; i++) {
		for (int j=1; j<=n; j++) cout << res[i][j] << ' '; cout << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}