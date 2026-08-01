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
int n, q, a[maxn], st[maxn << 2], lz[maxn << 2], ans[maxn], L[maxn];
stack<int> ST;
vector<pii> query[maxn];

struct SegmentTree
{
	void down(int id, int l, int r) {
		int mid = l + r >> 1;
		st[id<<1] += 1ll * (mid-l+1) * lz[id];
		st[id<<1|1] += 1ll * (r-mid) * lz[id];

		lz[id<<1] += lz[id];
		lz[id<<1|1] += lz[id];

		lz[id] = 0;
	}
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (u <= l && r <= v) {
            st[id] += 1ll * (r - l + 1) * val;
            lz[id] += val;
            return;
        }

        int mid = l + r >> 1; 
        down(id, l, r);
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);

        st[id] = st[id << 1] + st[id << 1|1];
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return 0; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        down(id, l, r);
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return get1 + get2; 
    }
} seg;

void solve() {
	cin >> n >> q;
	for (int i=1; i<=n; i++) cin >> a[i];
	for (int i=1; i<=q; i++) {
		int l, r; cin >> l >> r;
		query[r].pb({l, i});
	}
	for (int i=1; i<=n; i++) {
		while (ST.size() && a[ST.top()] < a[i]) ST.pop();
		if (ST.size()) 
			L[i] = ST.top() + 1;
		else
			L[i] = 1;
		ST.push(i);
	} 
	for (int r=1; r<=n; r++) {
		seg.update(1, 1, n, L[r], r, 1);
		for (auto x : query[r]) {
			ans[x.se] = seg.get(1, 1, n, x.fi, x.fi);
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