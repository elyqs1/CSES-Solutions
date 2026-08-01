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
const int  maxn  = 2e5 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
ll pref[32][maxn];
int st[32][maxn];
int n, q;

void update(int type, int id, int l, int r, int u, int v, int val) 
{
    if (l > v || r < u) return;
    if (l == r) {
        st[type][id] = val;
        return;
    }

    int mid = l + r >> 1; 
    update(type, id << 1, l, mid, u, v, val);
    update(type, id << 1|1, mid + 1, r, u, v, val);

    st[type][id] = min(st[type][id << 1], st[type][id << 1|1]);
}

int get(int type, int id, int l, int r, int u, int v) 
{
    if (l > v || r < u) return Inf; 
    if (l >= u && r <= v) return st[type][id];

    int mid = l + r >> 1; 
    int get1 = get(type, id << 1, l, mid, u, v);
    int get2 = get(type, id << 1|1, mid + 1, r, u, v);

    return min(get1, get2); 
}

void solve() {
	cin >> n >> q;
	int maxbit = 0;

	for (int i=0; i<=30; i++) 
		for (int j=1; j<=n*4; j++) {
			st[i][j] = Inf;
		}

	for (int i=1; i<=n; i++) {
		int x; cin >> x;
		pref[__lg(x)][i] = x;
		for (int j=0; j<=30; j++) pref[j][i] += pref[j][i-1];
		update(__lg(x), 1, 1, n, i, i, x);
		maximize(maxbit, __lg(x));
	}


	while (q--) {
		int l, r; cin >> l >> r;
		int ans = -1, sum = 0;
		for (int i=0; i<=maxbit; i++) {
			int minn = get(i, 1, 1, n, l, r);
			if (sum < (1 << (i + 1)) - 1 && sum + 1 < minn) {
				ans = sum + 1;
				break;
			}
			sum += pref[i][r] - pref[i][l-1];
		}
		if (ans == -1) ans = sum + 1;
		cout << ans << el;
	}
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}