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
int n, q, a[maxn];
ll pref[maxn], value[maxn], bit[maxn], ans[maxn];
vector<pii> query[maxn];
vector<int> st;

ll sumRange(int l, int r) {
	if (l > r) return 0;	
	return pref[r] - pref[l-1];
}
struct FenwickTree
{
    void update(int x, ll val) {
        for (; x<=n; x += x&-x) bit[x] += val;
    }
	void set(int x, ll val) {
		update(x, val - value[x]);
		value[x] = val;
	}
    ll get(int x) {
        ll res = 0;
        for (; x; x -= x&-x) res += bit[x];
        return res;
    }
    ll getSum(int l, int r) {
    	if (l > r) return 0;
    	return get(r) - get(l - 1);
    }
} fen;

void solve() {
	cin >> n >> q;
	for (int i=1; i<=n; i++) {
		cin >> a[i];
		pref[i] = pref[i-1] + a[i];
	}
	for (int i=1; i<=q; i++) {
		int l, r; cin >> l >> r;
		query[l].pb({r, i});
	}
	a[n + 1] = Inf;
	st.pb(n + 1);
	for (int i=n; i>=1; i--) {
		while (st.size() && a[st.back()] < a[i]) {
			fen.set((int)st.size()-1, 0);
			st.pop_back();
		}
		st.pb(i);
		int len = (int)st.size()-2 >= 1 ? st[(int)st.size()-2] - st.back() : n - st.back();
		fen.set((int)st.size()-1, 1ll * len * a[i]);

		for (auto x : query[i]) {
			int r = x.fi, id = x.se;
			int left = 1, right = (int)st.size()-1, pos = (int)st.size();
			while (left <= right) {
				int mid = left + right >> 1;
				if (st[mid] > r) {
					left = mid + 1;
				} else {
					pos = mid;
					right = mid - 1;
				}
			}
			ans[id] = fen.getSum(pos + 1, (int)st.size() - 1) - sumRange(i, r);
			ans[id] += 1ll * (r - st[pos] + 1) * a[st[pos]];
		}
	}
	for (int i=1; i<=q; i++) cout << ans[i] << el;	
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}