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
const int  maxval = 1e6;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, q, jump[maxval + 2][22];

void solve() {
	cin >> n >> q;
	mem(jump, 0x3f);
	for (int i=1; i<=n; i++) {
		int l, r; cin >> l >> r;
		minimize(jump[l][0], r);
	}
	for (int i=maxval; i>=1; i--) {
		minimize(jump[i][0], jump[i+1][0]);
	}
	for (int x=1; (1 << x) <= maxval; x++) {
		for (int i=1; i<=maxval; i++) {
			if (jump[i][x-1] == 0x3f3f3f3f) {
				jump[i][x] = 0x3f3f3f3f;
			} else
				jump[i][x] = jump[jump[i][x-1]][x-1];
		}
	}
	while (q--) {
		int l, r; cin >> l >> r;
		int res = 0;
		for (int i=20; i>=0; i--) {
			if (jump[l][i] <= r) {
				l = jump[l][i];
				res += 1 << i;
			}
		}		
		cout << res << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}	