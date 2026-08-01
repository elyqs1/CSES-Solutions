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

int dx[8] = { 1, 1,-1,-1, 2,-2, 2,-2};
int dy[8] = { 2,-2, 2,-2, 1, 1,-1,-1};
const int  maxn  = 1e3 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, dis[maxn][maxn];
queue<pii> q;

void solve() {
	cin >> n;
	mem(dis, 0x3f);
	dis[1][1] = 0;
	q.push({1, 1});
	while (q.size()) {
		int x = q.front().fi, y = q.front().se; q.pop();
		for (int z=0; z<8; z++) {
			int curx = x + dx[z], cury = y + dy[z];
			if (curx < 1 || cury < 1 || curx > n || cury > n || dis[curx][cury] != 0x3f3f3f3f) continue;
			dis[curx][cury] = dis[x][y] + 1;
			q.push({curx, cury});
		}
	}
	for (int i=1; i<=n; i++) {
		for (int j=1; j<=n; j++) cout << dis[i][j] << ' '; cout << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}