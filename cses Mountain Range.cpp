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
int st[maxn << 2], n, R[maxn], L[maxn], res;
pii a[maxn];
stack<int> ST;

struct SegmentTree
{
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (l == r) {
            maximize(st[id], val);
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);
        st[id] = max(st[id << 1], st[id << 1|1]);
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return 0; 
        if (l >= u && r <= v) return st[id];

        int mid = 	l + r >> 1; 
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);
        return max(get1, get2); 
    }
} seg;
void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) cin >> a[i].fi, a[i].se = i;

	for (int i=1; i<=n; i++) {
		while (ST.size() && a[ST.top()].fi < a[i].fi) {
			ST.pop();
		}
		if (!ST.size()) L[i] = 1; else L[i] = ST.top()+1;
		ST.push(i);
	}
	while (ST.size()) ST.pop();
	for (int i=n; i>0; i--) {
		while (ST.size() && a[ST.top()].fi < a[i].fi) {
			ST.pop();
		}
		if (!ST.size()) R[i] = n; else R[i] = ST.top()-1;
		ST.push(i);
	}

	sort(a + 1, a + n + 1);
	for (int i=1; i<=n; i++) {
		int opti = max(seg.get(1, 1, n, L[a[i].se], a[i].se - 1), 
						seg.get(1, 1, n, a[i].se + 1, R[a[i].se]));
		opti++;
		seg.update(1, 1, n, a[i].se, a[i].se, opti);
	}
	cout << st[1];
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}