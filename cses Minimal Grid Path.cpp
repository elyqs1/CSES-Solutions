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
const int  maxn  = 3e3 + 1;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
pii trace[maxn][maxn];
bool vst[maxn][maxn];
char a[maxn][maxn];
int n;

void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) {
		for (int j=1; j<=n; j++) cin >> a[i][j];
	}
	vector<pii> q;
	q.pb({1, 1});
	while (q.size() && (q.back().fi != n || q.back().se != n)) {
		int minChar = Inf;
		for (auto e : q) {
			if (e.se + 1 <= n) 
				minimize(minChar, a[e.fi][e.se+1] - 'a');
			if (e.fi + 1 <= n) 
				minimize(minChar, a[e.fi+1][e.se] - 'a');
		}
		vector<pii> temp;
		for (auto e : q) {
			if (e.se + 1 <= n && minChar == a[e.fi][e.se+1] - 'a') {
				if (!vst[e.fi][e.se+1]) {
					vst[e.fi][e.se+1] = true;
					trace[e.fi][e.se+1] = {e.fi, e.se};
					temp.pb({e.fi, e.se+1});
				}
			}
			if (e.fi + 1 <= n && minChar == a[e.fi+1][e.se] - 'a') {
				if (!vst[e.fi+1][e.se]) {
					vst[e.fi+1][e.se] = true;
					trace[e.fi+1][e.se] = {e.fi, e.se};
					temp.pb({e.fi+1, e.se});
				}
			}
		}
		q = temp;
	}
	int i = n, j = n;
	vector<char> ans;
	while (i>0 && j>0) {
		ans.pb(a[i][j]);
		pii cur = trace[i][j];
		i = cur.fi;
		j = cur.se;
	}
	reverse(all(ans)); for (char x : ans) cout << x;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}